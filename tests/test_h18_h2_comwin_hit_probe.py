import importlib.util
import pathlib
import struct
import unittest
import tempfile
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
MODULE_PATH = ROOT / "tools" / "h18_h2_comwin_hit_probe.py"
SPEC = (importlib.util.spec_from_file_location("h18_h2_comwin_hit_probe", MODULE_PATH)
        if MODULE_PATH.exists() else None)
RUNNER = importlib.util.module_from_spec(SPEC) if SPEC else None
if SPEC:
    SPEC.loader.exec_module(RUNNER)


class FakeRsp:
    def __init__(self, stops, query_addr=0x2C1830, query=b"q" * 20):
        self.stops = list(stops)
        self.regs = {i: 0 for i in range(16)}
        self.memory = {}
        self.query_addr = query_addr
        self.write(query_addr, query)
        self.write_u32(0x0043E0F8, 0x00500000)
        self.write_u32(0x00500008, 2)
        self.write_u32(0x0050000C, 7)
        self.write_u32(0x0050003C, 0x00510000)
        self.write_u32(0x005000C8, 0x00520000)
        self.write_u32(0x0043E18C, 0)
        self.write_u32(0x0043E190, 0)
        self.commands = []
        self.breakpoints = {}

    def write(self, addr, data):
        for off, value in enumerate(data):
            self.memory[addr + off] = value

    def read(self, addr, size):
        return bytes(self.memory.get(addr + off, 0) for off in range(size))

    def write_u32(self, addr, value):
        self.write(addr, struct.pack("<I", value))

    def set_stop(self, stop):
        self.regs[15] = stop["pc"]
        for reg, value in stop.get("regs", {}).items():
            self.regs[reg] = value

    def request(self, payload):
        self.commands.append(payload)
        text = payload.decode("ascii")
        if text.startswith("Z0,"):
            _, addr, kind = text.split(",")
            key = (int(addr, 16), int(kind, 16))
            if key in self.breakpoints:
                raise AssertionError(f"duplicate physical breakpoint set: {key!r}")
            self.breakpoints[key] = 1
            return b"OK"
        if text.startswith("z0,"):
            _, addr, kind = text.split(",")
            key = (int(addr, 16), int(kind, 16))
            if self.breakpoints.get(key, 0) != 1:
                raise AssertionError(f"unmatched breakpoint clear: {key!r}")
            del self.breakpoints[key]
            return b"OK"
        if text.startswith("p"):
            reg = int(text[1:], 16)
            return struct.pack("<I", self.regs[reg]).hex().encode("ascii")
        if text.startswith("m"):
            loc, size = text[1:].split(",")
            return self.read(int(loc, 16), int(size, 16)).hex().encode("ascii")
        raise AssertionError(f"unexpected RSP request {payload!r}")

    def continue_to_stop(self):
        if not self.stops:
            raise AssertionError("mock stop script exhausted")
        self.set_stop(self.stops.pop(0))
        return b"T05thread:1;"


class ComWinHitProbeTests(unittest.TestCase):
    def require_runner(self):
        self.assertIsNotNone(RUNNER, f"runner module missing: {MODULE_PATH}")

    def test_target_stop_reply_is_preserved_and_unclassified(self):
        self.require_runner()
        rsp = FakeRsp([{"pc": 0x002FC0EC}])
        result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=2,
                                      max_stops=2)
        self.assertEqual(result["stop_trace"][0]["reply"], "T05thread:1;")
        self.assertEqual(result["stop_trace"][0]["stop_reason"], "unclassified-T-stop")

    def test_breakpoint_set_error_is_reported_without_leaked_owned_points(self):
        self.require_runner()
        class RejectSet(FakeRsp):
            def request(self, payload):
                if payload.startswith(b"Z0,"):
                    return b"E01"
                return super().request(payload)
        rsp = RejectSet([])
        with self.assertRaises(RUNNER.ProbeError):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=2)
        self.assertEqual(rsp.breakpoints, {})

    def test_snapshot_failure_cleans_all_exactly_owned_breakpoints(self):
        self.require_runner()
        class BadSnapshot(FakeRsp):
            def request(self, payload):
                if payload == b"p00":
                    return b"E01"
                return super().request(payload)
        rsp = BadSnapshot([{"pc": 0x0011B094, "regs": {14: 0x00601000}}])
        with self.assertRaises(RUNNER.ProbeError):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=4)
        self.assertEqual(rsp.breakpoints, {})

    def test_clear_error_is_reported_and_cleanup_retries_then_clears(self):
        self.require_runner()
        class FailOneClear(FakeRsp):
            failed = False
            def request(self, payload):
                if payload.startswith(b"z0,") and not self.failed:
                    self.failed = True
                    return b"E02"
                return super().request(payload)
        rsp = FailOneClear([
            {"pc": 0x0011B094, "regs": {14: 0x00601000}},
            {"pc": 0x00601000, "regs": {0: 0}},
            {"pc": 0x002FC0EC},
        ])
        with self.assertRaises(RUNNER.ProbeError):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=4)
        self.assertEqual(rsp.breakpoints, {})

    def test_persistent_cleanup_error_is_reported_without_claiming_clear(self):
        self.require_runner()
        class RejectClear(FakeRsp):
            def request(self, payload):
                if payload.startswith(b"z0,"):
                    return b"E03"
                return super().request(payload)
        rsp = RejectClear([{"pc": 0x002FC0EC}])
        with self.assertRaisesRegex(RUNNER.ProbeError, "cleanup"):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=2)
        self.assertTrue(any(count == 1 for count in rsp.breakpoints.values()))

    def test_primary_and_cleanup_errors_are_both_reported(self):
        self.require_runner()
        class RejectClear(FakeRsp):
            def request(self, payload):
                if payload.startswith(b"z0,"):
                    return b"E03"
                return super().request(payload)
        rsp = RejectClear([{"pc": 0x00400000}])
        with self.assertRaisesRegex(RUNNER.ProbeError, "unexpected RSP stop.*cleanup"):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=2)

    def test_paired_runner_rejects_nonpositive_bounds_before_output_creation(self):
        self.require_runner()
        with tempfile.TemporaryDirectory() as td:
            out = pathlib.Path(td) / "must-not-exist"
            args = type("Args", (), {"max_ready_polls": 0, "max_callback_hits": 1,
                "max_stops": 1, "base_port": 60240, "packet_timeout": 1,
                "output_dir": out, "original_image": out, "patched_image": out,
                "ips": out})()
            with self.assertRaises(ValueError):
                RUNNER.run_paired(args)
            self.assertFalse(out.exists())
            args.max_ready_polls = 1
            args.base_port = 65535
            with self.assertRaises(ValueError):
                RUNNER.run_paired(args)
            self.assertFalse(out.exists())

    def test_entry_capture_resumes_until_arm_return_and_expected_stop(self):
        self.require_runner()
        rsp = FakeRsp([
            {"pc": 0x0011B094, "regs": {14: 0x00601000, 0: 0xAA}},
            {"pc": 0x00601000, "regs": {0: 0}},
            {"pc": 0x002FC0EC, "regs": {14: 0x002FC100}},
        ])
        result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=4,
                                      max_stops=8, phase="natural-wait", poll_index=3)
        self.assertEqual(result["stop_reason"], "target")
        self.assertEqual(result["target_pc"], 0x002FC0EC)
        self.assertEqual(len(result["events"]), 1)
        event = result["events"][0]
        self.assertEqual(event["lr_raw"], 0x00601000)
        self.assertEqual(event["return_kind"], 4)
        self.assertEqual(event["entry"]["work_state"], 2)
        self.assertEqual(event["entry"]["work_counter"], 7)
        self.assertEqual(event["return"]["r0"], 0)
        self.assertIn((0x00601000, 4), rsp.commands_seen if hasattr(rsp, "commands_seen") else
                      [(int(x.decode().split(",")[1], 16), int(x.decode().split(",")[2], 16))
                       for x in rsp.commands if x.startswith(b"Z0,")])
        self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))

    def test_thumb_lr_return_uses_aligned_address_and_halfword_kind(self):
        self.require_runner()
        rsp = FakeRsp([
            {"pc": 0x0011B094, "regs": {14: 0x00601001}},
            {"pc": 0x00601000, "regs": {0: 0}},
            {"pc": 0x002FC0EC},
        ])
        result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=2,
                                      max_stops=6)
        self.assertEqual(result["events"][0]["return_kind"], 2)
        self.assertIn(b"Z0,601000,2", rsp.commands)
        self.assertIn(b"z0,601000,2", rsp.commands)
        self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))

    def test_dynamic_return_colliding_with_expected_stop_is_registered_once(self):
        self.require_runner()
        rsp = FakeRsp([
            {"pc": 0x0011B094, "regs": {14: 0x002FC0EC}},
            {"pc": 0x002FC0EC, "regs": {0: 0}},
        ])
        result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=2,
                                      max_stops=4)
        self.assertEqual(result["stop_reason"], "target")
        self.assertEqual(len(result["events"]), 1)
        self.assertEqual(rsp.commands.count(b"Z0,2fc0ec,4"), 1)
        self.assertEqual(rsp.commands.count(b"z0,2fc0ec,4"), 1)

    def test_unexpected_stop_and_hit_limit_cleanup_all_owned_breakpoints(self):
        self.require_runner()
        for max_hits, stops in [
            (3, [{"pc": 0x00400000}]),
            (0, [{"pc": 0x0011B094, "regs": {14: 0x00601000}}]),
        ]:
            rsp = FakeRsp(stops)
            original_query = rsp.read(rsp.query_addr, 20)
            if max_hits:
                with self.assertRaises(RUNNER.UnexpectedStop):
                    RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=max_hits,
                                         max_stops=4)
            else:
                result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=0,
                                              max_stops=4)
                self.assertEqual(result["stop_reason"], "max_callback_hits")
            self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))
            self.assertEqual(rsp.read(rsp.query_addr, 20), original_query)

    def test_stop_limit_is_bounded_and_cleanup_runs(self):
        self.require_runner()
        rsp = FakeRsp([{"pc": 0x0011B094, "regs": {14: 0x00601000}}])
        result = RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=3,
                                      max_stops=0)
        self.assertEqual(result["stop_reason"], "max_stops")
        self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))

    def test_query_byte_change_is_reported_after_breakpoint_cleanup(self):
        self.require_runner()

        class MutatingRsp(FakeRsp):
            def continue_to_stop(self):
                result = super().continue_to_stop()
                self.write(self.query_addr, b"x")
                return result

        rsp = MutatingRsp([{"pc": 0x002FC0EC}])
        with self.assertRaises(RUNNER.QueryMutationError):
            RUNNER.observe_until(rsp, [0x002FC0EC], max_callback_hits=1,
                                 max_stops=2)
        self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))

    def test_natural_wait_multiplexes_callback_between_ready_polls_without_query_writes(self):
        self.require_runner()
        rsp = FakeRsp([
            {"pc": 0x002FC0EC, "regs": {14: 0x002FC100}},
            {"pc": 0x002FC100, "regs": {0: 0}},
            {"pc": 0x0011B094, "regs": {14: 0x00601000}},
            {"pc": 0x00601000, "regs": {0: 0}},
            {"pc": 0x002FC0EC, "regs": {14: 0x002FC100}},
            {"pc": 0x002FC100, "regs": {0: 1}},
        ])
        original_query = rsp.read(rsp.query_addr, 20)
        result = RUNNER._run_natural_wait(rsp, max_ready_polls=3,
                                          max_callback_hits=4, max_stops=20)
        self.assertTrue(result["ready"])
        self.assertEqual(result["callback_hits"], 1)
        self.assertEqual(result["callback_events"][0]["poll_index"], 1)
        self.assertEqual(len(result["stop_trace"]), 6)
        self.assertTrue(all("reply" in stop and "stop_reason" in stop
                            for stop in result["stop_trace"]))
        self.assertTrue(result["logical_query_unchanged"])
        self.assertEqual(rsp.read(rsp.query_addr, 20), original_query)
        self.assertFalse(any(count > 0 for count in rsp.breakpoints.values()))

    def test_pair_image_verification_accepts_only_callback_subentry_changes(self):
        self.require_runner()
        original = bytes(0x200000)
        slot_offset = RUNNER.COMWIN_ENTRY - RUNNER.IMAGE_BASE
        patch = b"\x01\x02\x03\x04"
        patched = bytearray(original)
        patched[slot_offset:slot_offset + len(patch)] = patch
        ips = RUNNER.encode_ips([(slot_offset, patch)], len(original))
        report = RUNNER.verify_pair_images(original, bytes(patched), ips)
        self.assertEqual(report["changed_bytes"], 4)
        self.assertEqual(report["slot_start"], RUNNER.COMWIN_ENTRY)

        outside = bytearray(patched)
        outside[slot_offset - 1] = 0x99
        bad_ips = RUNNER.encode_ips([(slot_offset, patch), (slot_offset - 1, b"\x99")],
                                    len(original))
        with self.assertRaises(RUNNER.PairImageError):
            RUNNER.verify_pair_images(original, bytes(outside), bad_ips)


if __name__ == "__main__":
    unittest.main()


