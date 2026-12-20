"""Smoke tests for tools/h18_test_leaf_aggregator.py."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/h18_test_leaf_aggregator.py"


def test_cli_help() -> None:
    proc = subprocess.run([sys.executable, str(SCRIPT), "--help"], capture_output=True, text=True, check=False)
    assert proc.returncode == 0
    assert "--src-file" in proc.stdout
    assert "--jobs" in proc.stdout
    assert "--overwrite" in proc.stdout


def test_overwrite_guard(tmp_path: Path) -> None:
    out_file = tmp_path / "existing.json"
    out_file.write_text("{}\n", encoding="utf-8")
    proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--src-file", "src/engine/leaf_batch41_c.cpp", "--limit", "1", "--output", str(out_file)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode != 0
    assert "overwrite" in (proc.stderr + proc.stdout).lower()


def test_smoke_limit_2(tmp_path: Path) -> None:
    out_file = tmp_path / "audit.json"
    proc = subprocess.run(
        [
            sys.executable,
            str(SCRIPT),
            "--src-file",
            "src/engine/leaf_batch41_c.cpp",
            "--jobs",
            "2",
            "--timeout",
            "120",
            "--limit",
            "2",
            "--output",
            str(out_file),
            "--overwrite",
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr + proc.stdout
    report = json.loads(out_file.read_text(encoding="utf-8"))
    assert report["total_targets"] == 2
    assert sum(report["counts"].values()) == 2
    assert len(report["results"]) == 2
    assert report["reference_sha256"] == "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
