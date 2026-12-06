from __future__ import annotations

import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_small_batch_00235df4 import audit_batch


def test_cli_help() -> None:
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_small_batch_00235df4.py"), "--help"],
        capture_output=True,
        text=True,
        check=True,
    )
    assert "--output-dir" in proc.stdout
    assert "--code-bin" in proc.stdout


def test_audit_batch_blocks_all_three_non_standalone_entries(tmp_path: Path) -> None:
    report = audit_batch(ROOT / "extracted/exefs/code.bin", tmp_path)
    report_file = tmp_path / "h18_small_batch_00235df4_report.json"
    assert report_file.exists()
    loaded = json.loads(report_file.read_text(encoding="utf-8"))

    assert loaded["standalone_leaf_count"] == 0
    assert loaded["blocked_count"] == 3
    assert loaded["cpp_candidates_generated"] == 0

    by_addr = {item["address"]: item for item in loaded["functions"]}
    assert set(by_addr) == {"0x00235df4", "0x0023de14", "0x0024df10"}

    for item in by_addr.values():
        assert item["standalone_returning_leaf"] is False
        assert item["returns_to_lr"] is False
        assert item["classification"] == "blocked_not_standalone"

    assert by_addr["0x00235df4"]["disassembly"] == "mov r0, r0"
    assert by_addr["0x00235df4"]["unicorn_next_pc"] == "0x00235df8"
    assert by_addr["0x00235df4"]["pointer_refs"] == ["0x0037d854", "0x00421974"]

    assert by_addr["0x0023de14"]["disassembly"] == "mov r0, r0"
    assert by_addr["0x0023de14"]["unicorn_next_pc"] == "0x0023de18"
    assert len(by_addr["0x0023de14"]["direct_callers"]) == 9

    assert by_addr["0x0024df10"]["disassembly"] == "b #0x2c4360"
    assert by_addr["0x0024df10"]["unicorn_next_pc"] == "0x002c4360"
    assert len(by_addr["0x0024df10"]["direct_callers"]) == 4


def test_cli_output_dir(tmp_path: Path) -> None:
    proc = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/h18_small_batch_00235df4.py"),
            "--output-dir",
            str(tmp_path),
        ],
        capture_output=True,
        text=True,
        check=True,
    )
    payload = json.loads(proc.stdout)
    assert payload["blocked_count"] == 3
    assert (tmp_path / "h18_small_batch_00235df4_report.json").exists()
