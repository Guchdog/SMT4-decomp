#!/usr/bin/env python3
"""Bounded Unicorn differential for the setter at 0x003AC688."""
from __future__ import annotations
import argparse, hashlib, json, random, struct, sys
from pathlib import Path
import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment import arm_branch

FUNC, GLOBAL, TEXT, TEXT_SIZE = 0x003AC688, 0x0043D9E4, 0x00100000, 0x00400000
DATA, DATA_SIZE, OBJECT, INJECT = 0x02000000, 0x1000, 0x02000200, 0x01000000
STACK, STACK_SIZE, SP, RETURN = 0x08000000, 0x2000, 0x08001000, 0x01001000
REFERENCE = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
SOURCE = ROOT / "experiments/semantic_equivalence/h18_003ac688_candidate.cpp"

def compile_candidate(out: Path, source=SOURCE, name="candidate"):
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    item = extract_elf_functions_detailed(obj).get("h18_003ac688_candidate")
    if item is None:
        raise ValueError("candidate symbol missing")
    code, relocs = item
    if relocs:
        raise ValueError(f"unresolved candidate relocations: {relocs}")
    return code, {"source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
                  "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
                  "candidate_sha256": hashlib.sha256(code).hexdigest(), "candidate_size": len(code)}

def execute(image, code, initial, ptr):
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
    uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL); uc.mem_write(TEXT, image)
    uc.mem_map(INJECT, 0x1000, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(DATA, bytes(initial)); uc.mem_write(GLOBAL, struct.pack("<I", ptr))
    if code is not None:
        uc.mem_write(INJECT, code); uc.mem_write(FUNC, arm_branch(FUNC, INJECT))
    regs = [((i + 3) * 0x1020304) & 0xffffffff for i in range(13)]
    uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
    for i, v in enumerate(regs): uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), v)
    uc.reg_write(arm.UC_ARM_REG_SP, SP); uc.reg_write(arm.UC_ARM_REG_LR, RETURN)
    uc.emu_start(FUNC, RETURN, count=100)
    state = [uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xffffffff for i in range(13)]
    return {"r0": state[0], "r4_r11": state[4:12], "sp": uc.reg_read(arm.UC_ARM_REG_SP),
            "pc": uc.reg_read(arm.UC_ARM_REG_PC), "data": bytes(uc.mem_read(DATA, DATA_SIZE))}

def run(image_path: Path, output: Path, seed=7, cases=32):
    output.mkdir(parents=True, exist_ok=True)
    image = image_path.read_bytes()
    if hashlib.sha256(image).hexdigest() != REFERENCE: raise ValueError("pinned image hash mismatch")
    code, info = compile_candidate(output)
    rng = random.Random(seed); direct=[]
    for i in range(cases):
        initial = bytearray(rng.randbytes(DATA_SIZE))
        ptr = OBJECT + (i % 32)
        old = execute(image, None, initial, ptr); new = execute(image, code, initial, ptr)
        expected = bytearray(initial); expected[ptr-DATA+0x1d] = 5
        ok = (old == new and old["r0"] == ptr and old["data"] == bytes(expected)
              and old["sp"] == SP and old["pc"] == RETURN)
        direct.append({"case": i, "initial_target": initial[ptr-DATA+0x1d], "passed": ok,
                       "reason": None if ok else "observable state differs from original/contract"})
    source_text = SOURCE.read_text(encoding="utf-8")
    controls=[]
    for name, before, after in [
        ("wrong_stored_value", "object[0x1D] = 5;", "object[0x1D] = 4;"),
        ("wrong_field_offset", "object[0x1D] = 5;", "object[0x1C] = 5;"),
    ]:
        mutant=output/f"{name}.cpp"
        mutant.write_text(source_text.replace(before, after), encoding="utf-8")
        bad, _ = compile_candidate(output, mutant, name)
        initial=bytearray(rng.randbytes(DATA_SIZE)); ptr=OBJECT+0x13
        old=execute(image,None,initial,ptr); changed=execute(image,bad,initial,ptr)
        controls.append({"name":name,"detected":old != changed})
    report={"schema":1,"address":hex(FUNC),"seed":seed,"reference_sha256":REFERENCE,**info,
            "passed":all(x["passed"] for x in direct) and all(x["detected"] for x in controls),
            "direct":{"passed":all(x["passed"] for x in direct),"cases":len(direct),"results":direct},
            "negative_controls":controls,"caller":{"status":"not_run","reason":"No direct BL references or in-tree callers were found in prior contract audit; indirect/data references and runtime dispatch remain unresolved."},
            "limitations":["Fixtures use aligned mapped RAM and a valid object pointer; null/invalid pointers, object lifetime, aliasing, MMIO, and concurrent mutation are outside scope.","Only entry 0x003AC688 is covered; no caller-composition, integration build, or runtime scenario was tested."]}
    (output/"report.json").write_text(json.dumps(report,indent=2)+"\n",encoding="utf-8")
    return report

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument("--image",type=Path,default=ROOT/"extracted/exefs/code.bin")
    p.add_argument("--output",type=Path,required=True); p.add_argument("--seed",type=int,default=7); p.add_argument("--cases",type=int,default=32)
    a=p.parse_args(); result=run(a.image,a.output,a.seed,a.cases)
    print(json.dumps({"passed":result["passed"],"report":str(a.output/"report.json")})); return 0 if result["passed"] else 1
if __name__ == "__main__": raise SystemExit(main())
