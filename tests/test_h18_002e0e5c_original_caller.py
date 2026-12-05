"""Focused original-only caller composition test for 0x002e0e5c."""
import json
import subprocess
import sys
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
RUNNER=ROOT/'tools/h18_002e0e5c_original_caller.py'

def test_original_ui_caller_through_wrapper_and_target(tmp_path:Path):
    output_dir=tmp_path/'run-001'
    result=subprocess.run([sys.executable,str(RUNNER),'--output-dir',str(output_dir)],cwd=ROOT,capture_output=True,text=True)
    assert result.returncode==0,result.stdout+result.stderr
    report=json.loads((output_dir/'original-caller-report.json').read_text())
    assert report['passed']
    assert len(report['results'])==2
    assert all(r['trace']['wrapper'][0]['r0']==r['trace']['entry'][0]['r0'] for r in report['results'])
    assert all(r['groups_match_formula'] for r in report['results'])

def test_original_caller_help_and_existing_dir(tmp_path:Path):
    help_target=tmp_path/'should-not-exist'
    help_res=subprocess.run([sys.executable,str(RUNNER),'--help','--output-dir',str(help_target)],cwd=ROOT,capture_output=True,text=True)
    assert help_res.returncode==0,help_res.stdout+help_res.stderr
    assert '--output-dir' in help_res.stdout
    assert not help_target.exists()

    existing=tmp_path/'existing'
    existing.mkdir()
    dup_res=subprocess.run([sys.executable,str(RUNNER),'--output-dir',str(existing)],cwd=ROOT,capture_output=True,text=True)
    assert dup_res.returncode!=0
    assert 'already exists' in dup_res.stderr
