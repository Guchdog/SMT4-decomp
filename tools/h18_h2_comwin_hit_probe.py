#!/usr/bin/env python3
"""Offline-testable RSP breakpoint probe for paired ComWin_Calc observation.

Import and ``--offline-only`` never launch Azahar. The paired CLI launches only
the private runtime paths explicitly supplied/configured for runtime capture.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import socket
import subprocess
import struct
import sys
import time
from typing import Iterable

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h2_calc_code_patch import apply_ips, encode_ips
from tools import h2_autonomous_gdb_verify as base
from tools.h2_azahar_rsp_probe import Rsp, listener_owner, reserve_port

IMAGE_BASE = 0x00100000
COMWIN_ENTRY = 0x0011B094
COMWIN_END = 0x0011B128
ADDR_LOGICAL_QUERY = 0x002C1830
LOGICAL_QUERY_SIZE = 20
PINNED_CODE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
ADDR_G_COMWIN_WORK = 0x0043E0F8
ADDR_COMWIN_DEFAULT_PTR = 0x0043E18C
ADDR_COMWIN_SPECIAL_PTR = 0x0043E190


class ProbeError(RuntimeError):
    pass


class UnexpectedStop(ProbeError):
    pass


class PairImageError(ProbeError):
    pass


class QueryMutationError(ProbeError):
    pass


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def decode_u32_hex(raw: bytes) -> int:
    if len(raw) != 8:
        raise ProbeError(f"expected 32-bit RSP value, got {raw!r}")
    try:
        return struct.unpack("<I", bytes.fromhex(raw.decode("ascii")))[0]
    except (ValueError, UnicodeDecodeError) as exc:
        raise ProbeError(f"invalid RSP register value {raw!r}") from exc


def breakpoint_for_code_pointer(pointer: int) -> tuple[int, int]:
    """Return normalized instruction address and RSP swbreak kind from a code ptr."""
    pointer &= 0xFFFFFFFF
    if pointer == 0:
        raise ProbeError("null LR cannot be used as a callback return breakpoint")
    if pointer & 1:
        address, kind = pointer & ~1, 2
    else:
        address, kind = pointer, 4
    if address % kind:
        raise ProbeError(f"unaligned code pointer {pointer:#x} for breakpoint kind {kind}")
    return address, kind


def verify_pair_images(original: bytes, patched: bytes, ips: bytes, *,
                       expected_original_sha256: str | None = None) -> dict:
    """Check IPS replay and confine all modified bytes to the callback subentry."""
    if len(original) != len(patched):
        raise PairImageError("original and patched code images have different lengths")
    original_hash = sha256(original)
    if expected_original_sha256 is not None and original_hash != expected_original_sha256:
        raise PairImageError(
            f"original image SHA-256 mismatch: {original_hash} != {expected_original_sha256}"
        )
    try:
        replay = apply_ips(original, ips)
    except Exception as exc:
        raise PairImageError(f"could not replay IPS: {exc}") from exc
    if replay != patched:
        raise PairImageError("IPS replay does not reproduce the supplied patched image")
    start = COMWIN_ENTRY - IMAGE_BASE
    end = COMWIN_END - IMAGE_BASE
    changed = [i for i, (before, after) in enumerate(zip(original, patched))
               if before != after]
    if not changed:
        raise PairImageError("patched image contains no changed callback bytes")
    escaped = [i for i in changed if not start <= i < end]
    if escaped:
        raise PairImageError(
            f"{len(escaped)} changed byte(s) escape ComWin subentry; first file offset {escaped[0]:#x}"
        )
    return {
        "original_sha256": original_hash,
        "patched_sha256": sha256(patched),
        "ips_sha256": sha256(ips),
        "changed_bytes": len(changed),
        "slot_start": COMWIN_ENTRY,
        "slot_end_exclusive": COMWIN_END,
        "ips_roundtrip": True,
        "changes_within_callback_subentry": True,
        "callback_entry_bit0": COMWIN_ENTRY & 1,
        "callback_entry_arm_aligned": COMWIN_ENTRY % 4 == 0,
    }


class BreakpointRegistry:
    """Reference-counted ownership for RSP software breakpoints in one scope."""

    def __init__(self, rsp):
        self.rsp = rsp
        self._points: dict[int, dict[str, int]] = {}
        self.transcript: list[dict] = []

    def acquire(self, address: int, kind: int) -> None:
        if address < 0 or kind not in (2, 4) or address % kind:
            raise ProbeError(f"invalid software breakpoint {address:#x}/{kind}")
        current = self._points.get(address)
        if current is not None:
            if current["kind"] != kind:
                raise ProbeError(
                    f"breakpoint collision at {address:#x}: kind {current['kind']} versus {kind}"
                )
            current["refs"] += 1
            self.transcript.append({"op": "retain", "address": address,
                                    "kind": kind, "refs": current["refs"]})
            return
        reply = self.rsp.request(f"Z0,{address:x},{kind:x}".encode("ascii"))
        self.transcript.append({"op": "set", "address": address, "kind": kind,
                                "reply": reply.decode("ascii", "replace")})
        if reply != b"OK":
            raise ProbeError(f"could not set breakpoint at {address:#x}/{kind}: {reply!r}")
        self._points[address] = {"kind": kind, "refs": 1}

    def release(self, address: int) -> None:
        current = self._points.get(address)
        if current is None:
            raise ProbeError(f"release of unowned breakpoint {address:#x}")
        current["refs"] -= 1
        if current["refs"] > 0:
            self.transcript.append({"op": "release_ref", "address": address,
                                    "kind": current["kind"], "refs": current["refs"]})
            return
        reply = self.rsp.request(
            f"z0,{address:x},{current['kind']:x}".encode("ascii"))
        self.transcript.append({"op": "clear", "address": address,
                                "kind": current["kind"],
                                "reply": reply.decode("ascii", "replace")})
        if reply != b"OK":
            raise ProbeError(f"could not clear breakpoint at {address:#x}: {reply!r}")
        del self._points[address]

    def close(self) -> None:
        errors = []
        for address, current in list(self._points.items()):
            reply = self.rsp.request(
                f"z0,{address:x},{current['kind']:x}".encode("ascii"))
            self.transcript.append({"op": "clear", "address": address,
                                    "kind": current["kind"],
                                    "reply": reply.decode("ascii", "replace"),
                                    "cleanup": True})
            if reply != b"OK":
                errors.append(f"{address:#x}: {reply!r}")
            else:
                del self._points[address]
        if errors:
            raise ProbeError("failed to clear owned breakpoints: " + ", ".join(errors))


def _read_mem(rsp, address: int, size: int) -> bytes:
    raw = rsp.request(f"m{address:x},{size:x}".encode("ascii"))
    if raw.startswith(b"E") or len(raw) != size * 2:
        raise ProbeError(f"memory read failed at {address:#x}+{size:#x}: {raw!r}")
    try:
        return bytes.fromhex(raw.decode("ascii"))
    except (ValueError, UnicodeDecodeError) as exc:
        raise ProbeError(f"invalid memory response at {address:#x}: {raw!r}") from exc


def _read_u32(rsp, address: int) -> int:
    return struct.unpack("<I", _read_mem(rsp, address, 4))[0]


def _read_register(rsp, index: int) -> int:
    return decode_u32_hex(rsp.request(f"p{index:02x}".encode("ascii")))


def _classify_stop_reply(reply: bytes) -> str:
    """Classify only explicit RSP breakpoint metadata; otherwise stay agnostic."""
    fields = reply.decode("ascii", "replace").split(";")
    if any(field.startswith("swbreak:") for field in fields):
        return "software-breakpoint"
    if any(field.startswith("hwbreak:") for field in fields):
        return "hardware-breakpoint"
    return "unclassified-T-stop"


def _capture_snapshot(rsp) -> dict:
    regs = {f"r{i}": _read_register(rsp, i) for i in range(13)}
    sp, lr, pc = (_read_register(rsp, i) for i in (13, 14, 15))
    work = _read_u32(rsp, ADDR_G_COMWIN_WORK)
    defaults = _read_u32(rsp, ADDR_COMWIN_DEFAULT_PTR)
    special = _read_u32(rsp, ADDR_COMWIN_SPECIAL_PTR)
    snap = {
        "registers": regs,
        "r0": regs["r0"],
        "sp": sp,
        "lr": lr,
        "pc": pc,
        "work_ptr": work,
        "work_state": _read_u32(rsp, work + 8) if work else None,
        "work_counter": _read_u32(rsp, work + 0xC) if work else None,
        "widget_3c": _read_u32(rsp, work + 0x3C) if work else None,
        "widget_c8": _read_u32(rsp, work + 0xC8) if work else None,
        "default_object": defaults,
        "default_object_state": _read_mem(rsp, defaults + 8, 1)[0] if defaults else None,
        "special_object": special,
        "special_object_state": _read_mem(rsp, special + 8, 1)[0] if special else None,
    }
    return snap


def _target_map(targets: Iterable[int | tuple[int, int]]) -> dict[int, int]:
    result: dict[int, int] = {}
    for target in targets:
        address, kind = (target if isinstance(target, tuple)
                         else breakpoint_for_code_pointer(target))
        if address in result and result[address] != kind:
            raise ProbeError(f"target address {address:#x} has conflicting breakpoint kinds")
        result[address] = kind
    if not result:
        raise ValueError("at least one expected target is required")
    return result


def observe_until(rsp, targets: Iterable[int | tuple[int, int]], *,
                  max_callback_hits: int, max_stops: int,
                  phase: str = "unspecified", poll_index: int | None = None,
                  query_addr: int = ADDR_LOGICAL_QUERY,
                  query_size: int = LOGICAL_QUERY_SIZE) -> dict:
    """Continue to expected breakpoint while recording natural ComWin entry/return.

    All stop points created here are removed before return/raise. This method
    never writes guest memory; the query code bytes are checked unchanged.
    ``max_stops`` counts every RSP stop, including entry and dynamic return.
    """
    if max_callback_hits < 0 or max_stops < 0:
        raise ValueError("hit and stop bounds must be nonnegative")
    target_points = _target_map(targets)
    registry = BreakpointRegistry(rsp)
    query_before = _read_mem(rsp, query_addr, query_size) if query_size else b""
    events: list[dict] = []
    stop_count = 0
    limit_reason = None
    target_pc = None
    stop_trace: list[dict] = []
    error = None
    entry_addr, entry_kind = breakpoint_for_code_pointer(COMWIN_ENTRY)
    owned_query_hash = sha256(query_before)
    try:
        for address, kind in target_points.items():
            registry.acquire(address, kind)
        registry.acquire(entry_addr, entry_kind)

        while True:
            if stop_count >= max_stops:
                limit_reason = "max_stops"
                break
            reply = rsp.continue_to_stop()
            stop_count += 1
            pc = _read_register(rsp, 15) & ~1
            stop_trace.append({"pc": pc, "reply": reply.decode("ascii", "replace"),
                               "stop_reason": _classify_stop_reply(reply)})
            if pc in target_points and pc != entry_addr:
                target_pc = pc
                break
            if pc != entry_addr:
                raise UnexpectedStop(
                    f"unexpected RSP stop at {pc:#x}; expected {entry_addr:#x} or "
                    f"{sorted(target_points)}; reply={reply!r}"
                )
            if len(events) >= max_callback_hits:
                limit_reason = "max_callback_hits"
                break

            entry = _capture_snapshot(rsp)
            lr_raw = entry["lr"]
            return_addr, return_kind = breakpoint_for_code_pointer(lr_raw)
            event_row = {
                "phase": phase,
                "poll_index": poll_index,
                "entry": entry,
                "lr_raw": lr_raw,
                "return_address": return_addr,
                "return_kind": return_kind,
                "return": None,
            }
            events.append(event_row)

            # The entry stop has software-breakpoint semantics; remove it before
            # continuing the callback. A return that aliases an expected target
            # shares one physical breakpoint with a reference count of two.
            registry.release(entry_addr)
            registry.acquire(return_addr, return_kind)
            returned = False
            while not returned:
                if stop_count >= max_stops:
                    limit_reason = "max_stops"
                    break
                return_reply = rsp.continue_to_stop()
                stop_count += 1
                return_pc = _read_register(rsp, 15) & ~1
                stop_trace.append({"pc": return_pc,
                                   "reply": return_reply.decode("ascii", "replace"),
                                   "stop_reason": _classify_stop_reply(return_reply)})
                if return_pc != return_addr:
                    raise UnexpectedStop(
                        f"unexpected stop inside callback at {return_pc:#x}; expected "
                        f"LR return {return_addr:#x}; reply={return_reply!r}"
                    )
                event_row["return"] = _capture_snapshot(rsp)
                returned = True
            registry.release(return_addr)
            if not returned:
                break
            if return_addr in target_points:
                target_pc = return_addr
                break
            registry.acquire(entry_addr, entry_kind)
    except Exception as exc:
        error = exc
    finally:
        cleanup_error = None
        try:
            registry.close()
        except Exception as exc:
            cleanup_error = exc
        query_after = _read_mem(rsp, query_addr, query_size) if query_size else b""
        if query_after != query_before:
            mutation_error = QueryMutationError(
                f"logical-query bytes changed during probe: {owned_query_hash} -> {sha256(query_after)}"
            )
            if error is None:
                error = mutation_error
        if cleanup_error is not None and error is None:
            error = cleanup_error
    if error is not None and cleanup_error is not None:
        raise ProbeError(f"probe failed: {error}; breakpoint cleanup also failed: {cleanup_error}") from error
    if error is not None:
        raise error
    if cleanup_error is not None:
        raise cleanup_error

    return {
        "stop_reason": limit_reason or "target",
        "target_pc": target_pc,
        "phase": phase,
        "poll_index": poll_index,
        "callback_hits": len(events),
        "stop_count": stop_count,
        "events": events,
        "stop_trace": stop_trace,
        "breakpoint_transcript": registry.transcript,
        "logical_query_sha256_before": owned_query_hash,
        "logical_query_sha256_after": sha256(query_after),
        "logical_query_unchanged": query_before == query_after,
    }


def _read_ready_result(rsp) -> int:
    return decode_u32_hex(rsp.request(b"p00"))


def _run_natural_wait(rsp, max_ready_polls: int,
                      max_callback_hits: int, max_stops: int) -> dict:
    """Observe bounded post-confirm readiness calls with original query bytes."""
    if max_ready_polls <= 0 or max_callback_hits <= 0 or max_stops <= 0:
        raise ValueError("natural-wait poll, callback-hit, and stop bounds must be positive")
    query_before = base.rsp_read_mem(rsp, ADDR_LOGICAL_QUERY, LOGICAL_QUERY_SIZE)
    events: list[dict] = []
    polls: list[dict] = []
    stop_trace: list[dict] = []
    total_stops = 0
    completion = "max_ready_polls"
    for poll in range(max_ready_polls):
        left_hits = max_callback_hits - len(events)
        left_stops = max_stops - total_stops
        entry = observe_until(
            rsp, [base.ADDR_TITLE_CONFIG_READY],
            max_callback_hits=left_hits, max_stops=left_stops,
            phase="natural-post-confirm-wait", poll_index=poll,
        )
        events.extend(entry["events"])
        stop_trace.extend(entry["stop_trace"])
        total_stops += entry["stop_count"]
        if entry["stop_reason"] != "target":
            completion = entry["stop_reason"]
            break

        work_ptr = base.rsp_read_u32(rsp, base.ADDR_G_TITLE_CONFIG_WORK)
        work_state = base.rsp_read_u32(rsp, work_ptr + 8) if work_ptr else None
        return_lr = base.decode_r0(rsp.request(b"p0e"))
        return_probe = observe_until(
            rsp, [return_lr],
            max_callback_hits=max_callback_hits - len(events),
            max_stops=max_stops - total_stops,
            phase="natural-post-confirm-ready-return", poll_index=poll,
        )
        events.extend(return_probe["events"])
        stop_trace.extend(return_probe["stop_trace"])
        total_stops += return_probe["stop_count"]
        if return_probe["stop_reason"] != "target":
            completion = return_probe["stop_reason"]
            break
        ready = _read_ready_result(rsp)
        polls.append({"poll_index": poll, "work_state": work_state,
                      "ready_return": ready, "ready_lr_raw": return_lr})
        if ready == 1:
            completion = "ready"
            break
    query_after = base.rsp_read_mem(rsp, ADDR_LOGICAL_QUERY, LOGICAL_QUERY_SIZE)
    if query_after != query_before:
        raise QueryMutationError("logical query body changed during natural wait window")
    return {
        "completion_reason": completion,
        "ready": completion == "ready",
        "ready_polls": polls,
        "callback_events": events,
        "callback_hits": len(events),
        "rsp_stops": total_stops,
        "stop_trace": stop_trace,
        "logical_query_sha256_before": sha256(query_before),
        "logical_query_sha256_after": sha256(query_after),
        "logical_query_unchanged": True,
    }


def _launch_and_capture(executable: Path, staged_cci: Path, output: Path,
                        port: int, max_ready_polls: int,
                        max_callback_hits: int, max_stops: int,
                        packet_timeout: float) -> dict:
    reserve_port(port)
    stdout_path = output / "azahar.stdout.log"
    stderr_path = output / "azahar.stderr.log"
    command = [str(executable), "-g", str(port), str(staged_cci)]
    with stdout_path.open("w", encoding="utf-8") as stdout, stderr_path.open(
            "w", encoding="utf-8") as stderr:
        proc = subprocess.Popen(command, cwd=executable.parent,
                                stdin=subprocess.DEVNULL, stdout=stdout,
                                stderr=stderr, shell=False)
        sock = None
        result = None
        try:
            sock, rsp, pid_hex = base.attach_to_staged_child(proc, port, packet_timeout)
            # Use the same deterministic title-to-TitleConfig setup as the H2
            # lifecycle runner. Its stubs end before the natural observation.
            trigger_addr = base.ADDR_UI_INPUT_TRIGGER2
            old_trigger = base.rsp_read_mem(rsp, trigger_addr, 8)
            stub_trigger = bytes([1, 0, 0xA0, 0xE3, 0x1E, 0xFF, 0x2F, 0xE1])
            base.rsp_write_mem(rsp, trigger_addr, stub_trigger)
            try:
                base.run_to_bp(rsp, base.ADDR_TITLE_MAIN_INIT)
            finally:
                base.rsp_write_mem(rsp, trigger_addr, old_trigger)

            original_query = base.enter_audio_settings_from_title(rsp)
            setup = base.step_calc_with_query(
                rsp, original_query, 0, 1, "paired_probe_confirm_setup", 2, None
            )
            query_before_wait = base.rsp_read_mem(
                rsp, ADDR_LOGICAL_QUERY, LOGICAL_QUERY_SIZE)
            if query_before_wait != original_query:
                raise QueryMutationError(
                    "confirm setup did not restore original logical-query bytes"
                )
            natural_wait = _run_natural_wait(
                rsp, max_ready_polls, max_callback_hits, max_stops)
            result = {
                "emulated_pid_hex": pid_hex,
                "argv": command,
                "setup_state": setup.get("state_08"),
                "setup_query": setup.get("scripted_query"),
                "natural_wait": natural_wait,
            }
        finally:
            if sock is not None:
                sock.close()
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    proc.kill()
                    proc.wait(timeout=5)
        assert result is not None
        result.update({
            "stdout_sha256": sha256(stdout_path.read_bytes()),
            "stderr_sha256": sha256(stderr_path.read_bytes()),
            "exit_code_after_cleanup": proc.returncode,
            "listener_owner_after_cleanup": listener_owner(port),
        })
        if result["listener_owner_after_cleanup"] is not None:
            raise ProbeError(
                f"GDB loopback listener remained after child cleanup: "
                f"{result['listener_owner_after_cleanup']}"
            )
        return result


def run_paired(args: argparse.Namespace) -> dict:
    """Stage both profiles and run the bounded RSP probe in original and patch."""
    if args.max_ready_polls <= 0 or args.max_callback_hits <= 0 or args.max_stops <= 0:
        raise ValueError("max-ready-polls, max-callback-hits, and max-stops must be positive")
    if not 1024 <= args.base_port <= 65534:
        raise ValueError("base-port must leave two valid, unprivileged TCP ports")
    if args.packet_timeout <= 0:
        raise ValueError("packet-timeout must be positive")
    out = args.output_dir.resolve()
    if out.exists():
        raise ProbeError(f"output directory already exists: {out}")
    out.mkdir(parents=True)
    original = args.original_image.read_bytes()
    patched = args.patched_image.read_bytes()
    ips = args.ips.read_bytes()
    pair = verify_pair_images(original, patched, ips,
                              expected_original_sha256=PINNED_CODE_SHA256)
    exe = args.azahar.resolve(strict=True)
    dll = args.dll_source.resolve(strict=True)
    game = args.game.resolve(strict=True)
    seed = args.profile_seed.resolve(strict=True)
    pair["private_azahar_sha256"] = sha256(exe.read_bytes())
    pair["dll_source_sha256"] = sha256(dll.read_bytes())
    pair["game_sha256"] = sha256(game.read_bytes())
    pair["profile_seed_path"] = str(seed)

    original_exe, original_cci = base.stage_portable_dir(
        exe, dll, game, seed, out / "original", ips_bytes=None)
    patched_exe, patched_cci = base.stage_portable_dir(
        exe, dll, game, seed, out / "patched", ips_bytes=ips)
    original_run = _launch_and_capture(
        original_exe, original_cci, out / "original", args.base_port,
        args.max_ready_polls, args.max_callback_hits, args.max_stops,
        args.packet_timeout)
    patched_run = _launch_and_capture(
        patched_exe, patched_cci, out / "patched", args.base_port + 1,
        args.max_ready_polls, args.max_callback_hits, args.max_stops,
        args.packet_timeout)

    def behavioral_event(event: dict) -> dict:
        entry, returned = event["entry"], event["return"] or {}
        return {
            "phase": event["phase"],
            "poll_index": event["poll_index"],
            "lr_raw": event["lr_raw"],
            "return_address": event["return_address"],
            "return_kind": event["return_kind"],
            "entry_state": entry["work_state"],
            "entry_counter": entry["work_counter"],
            "entry_widget_3c": entry["widget_3c"],
            "entry_widget_c8": entry["widget_c8"],
            "return_r0": returned.get("r0"),
            "return_state": returned.get("work_state"),
            "return_counter": returned.get("work_counter"),
        }

    original_events = [behavioral_event(x) for x in
                       original_run["natural_wait"]["callback_events"]]
    patched_events = [behavioral_event(x) for x in
                      patched_run["natural_wait"]["callback_events"]]
    report = {
        "schema_version": 1,
        "pair_images": pair,
        "original_run": original_run,
        "patched_run": patched_run,
        "callback_behavior_traces_equal": original_events == patched_events,
        "original_callback_behavior_trace": original_events,
        "patched_callback_behavior_trace": patched_events,
        "natural_readiness_completed_both": all(
            x["natural_wait"]["ready"] for x in (original_run, patched_run)),
        "forced_query_used_during_observation": False,
        "runtime_launched": True,
        "runner_sha256": sha256(Path(__file__).read_bytes()),
    }
    report_path = out / "comwin-hit-probe-report.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--original-image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument("--patched-image", type=Path, required=True)
    parser.add_argument("--ips", type=Path, required=True)
    parser.add_argument("--azahar", type=Path, default=base.DEFAULT_PRIVATE_EXE)
    parser.add_argument("--dll-source", type=Path, default=base.DEFAULT_DLL_SOURCE)
    parser.add_argument("--game", type=Path, default=base.DEFAULT_CCI)
    parser.add_argument("--profile-seed", type=Path, default=base.DEFAULT_SEED)
    parser.add_argument("--output-dir", type=Path, required=True)
    parser.add_argument("--base-port", type=int, default=60240)
    parser.add_argument("--max-ready-polls", type=int, default=120)
    parser.add_argument("--max-callback-hits", type=int, default=64)
    parser.add_argument("--max-stops", type=int, default=4096)
    parser.add_argument("--packet-timeout", type=float, default=240.0)
    parser.add_argument("--offline-only", action="store_true",
                        help="verify paired artifacts only; do not launch Azahar")
    args = parser.parse_args(argv)
    if args.offline_only:
        pair = verify_pair_images(
            args.original_image.read_bytes(), args.patched_image.read_bytes(),
            args.ips.read_bytes(), expected_original_sha256=PINNED_CODE_SHA256)
        pair["runtime_probe"] = "not_run"
        pair["runtime_launched"] = False
        pair["runner_sha256"] = sha256(Path(__file__).read_bytes())
        args.output_dir.mkdir(parents=True, exist_ok=False)
        report_path = args.output_dir / "pair-preflight.json"
        report_path.write_text(json.dumps(pair, indent=2) + "\n", encoding="utf-8")
        report = pair
    else:
        report = run_paired(args)
        report_path = args.output_dir / "comwin-hit-probe-report.json"
    print(json.dumps({"pair_images_valid": True,
                      "changed_bytes": report["pair_images"]["changed_bytes"]
                      if "pair_images" in report else report["changed_bytes"],
                      "runtime_launched": report["runtime_launched"],
                      "report": str(report_path)}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
