#!/usr/bin/env python3
"""Original-only Unicorn composition for UI caller 0x0034801c.

This deliberately does not import, read, build, or execute the changing C++ candidate.
It starts at the audited caller seed boundary, executes real setup instructions,
the original wrapper and original VFP body, and observes helper 0x002a9414.
"""
from __future__ import annotations
import argparse, hashlib, json, struct
from pathlib import Path
import unicorn
from unicorn import arm_const as A

ROOT=Path(__file__).resolve().parents[1]
IMAGE=ROOT/'extracted/exefs/code.bin'
DEFAULT_OUT=ROOT/'build/agent-work/batch-h18-001/h18-002e0e5c-original-caller-harness/run-001'
CALLER=0x00348000
WRAPPER=0x00241e74
TARGET=0x002e0e5c
HELPER=0x002a9414
STOP=0x00348020
TABLE=0x004e31a0
MEM=0x20000000
SP=MEM+0x8000
CTX=MEM+0x1000
FLOATS_A=MEM+0x2000
FLOATS_B=MEM+0x3000
TRAP=0x001f0000

def synthetic_table(seed:int)->list[int]:
    return [((seed*0x9e3779b9+i*0x01020409)^(i<<19))&0xffffffff for i in range(256)]

def convert(bits:int,table:list[int])->int:
    sign=((bits>>31)&1)<<23
    if bits&0x7fffffff==0: return sign
    index=(((bits<<1)&0xffffffff)>>24)&255
    mantissa=((bits<<9)&0xffffffff)>>16
    return (table[index]|mantissa|sign)&0xffffffff

def packed_words(input_words:list[int],float_words:list[int],table:list[int])->list[int]:
    x=[convert(v,table) for v in float_words+input_words]
    return [(x[0]|(x[1]<<24))&0xffffffff,
            ((x[2]<<16)|(x[1]>>8))&0xffffffff,
            ((table[127]<<8)|(x[2]>>16))&0xffffffff,
            (x[5]|(x[6]<<24))&0xffffffff,
            ((x[7]<<16)|(x[6]>>8))&0xffffffff,
            ((x[8]<<8)|(x[7]>>16))&0xffffffff,
            (x[3]|(x[4]<<24))&0xffffffff,
            (x[4]>>8)&0xffffffff]

def run(seed:int,*,patch_pointer:bool=False,swap_vfp_lanes:bool=False)->dict:
    raw=IMAGE.read_bytes()
    u=unicorn.Uc(unicorn.UC_ARCH_ARM,unicorn.UC_MODE_ARM)
    u.mem_map(0x00100000,0x00400000)
    u.mem_write(0x00100000,raw)
    u.mem_map(MEM,0x10000)
    table=synthetic_table(seed)
    u.mem_write(TABLE,struct.pack('<256I',*table))
    # Context fields read by the actual call setup: [r4+0x64] and [r4+4].
    context=bytearray(0x80)
    struct.pack_into('<I',context,4,FLOATS_B)
    struct.pack_into('<I',context,0x64,FLOATS_A)
    u.mem_write(CTX,bytes(context))
    float_words_a=[0x3f800000,0xbf200000,0x40200000]  # s0-s2: 1.0, -0.625, 2.5
    float_words_b=[0x3e800000,0xc0100000,0x7fc12345,0xff800000,0x3f400000]
    if swap_vfp_lanes: float_words_b[3],float_words_b[4]=float_words_b[4],float_words_b[3]
    u.mem_write(FLOATS_A,struct.pack('<3I',*float_words_a))
    u.mem_write(FLOATS_B,struct.pack('<5I',*float_words_b))
    input_words=[0x3e800000,0x80000000,0x7fc54321,0xff800000]
    u.mem_write(SP+0x10,struct.pack('<5I',*(input_words+[0x3f000000])))
    if patch_pointer:
        # Corrupt only the caller's real `add r0,sp,#0x10` into #0x14.
        u.mem_write(CALLER+0x18,struct.pack('<I',0xe28d0014))
    # The original function wrapper only needs r4, SP, and the pointers above
    # from this post-prologue seed boundary.
    u.reg_write(A.UC_ARM_REG_SP,SP)
    u.reg_write(A.UC_ARM_REG_R4,CTX)
    u.reg_write(A.UC_ARM_REG_LR,TRAP)
    u.reg_write(A.UC_ARM_REG_FPEXC,0x40000000)
    for i in range(16,18): u.reg_write(getattr(A,f'UC_ARM_REG_S{i}'),0x3f000000)
    trace={'wrapper':[],'entry':[],'helper':[]}
    def on_code(uc,addr,size,user_data):
        if addr==WRAPPER:
            ptr=uc.reg_read(A.UC_ARM_REG_R0)
            trace['wrapper'].append({'r0':ptr,'s0_s4':[uc.reg_read(getattr(A,f'UC_ARM_REG_S{i}')) for i in range(5)]})
        elif addr==TARGET:
            ptr=uc.reg_read(A.UC_ARM_REG_R0)
            words=list(struct.unpack('<4I',uc.mem_read(ptr,16)))
            trace['entry'].append({'r0':ptr,'input_words':words,'s0_s4':[uc.reg_read(getattr(A,f'UC_ARM_REG_S{i}')) for i in range(5)],'sp':uc.reg_read(A.UC_ARM_REG_SP)})
        elif addr==HELPER:
            ptrs=[uc.reg_read(A.UC_ARM_REG_R0),uc.reg_read(A.UC_ARM_REG_R1),uc.reg_read(A.UC_ARM_REG_R2)]
            trace['helper'].append({'pointers':ptrs,'groups':[list(struct.unpack('<3I',uc.mem_read(ptrs[0],12))),list(struct.unpack('<3I',uc.mem_read(ptrs[1],12))),list(struct.unpack('<2I',uc.mem_read(ptrs[2],8)))]})
            uc.reg_write(A.UC_ARM_REG_PC,uc.reg_read(A.UC_ARM_REG_LR))
        elif addr==STOP:
            uc.emu_stop()
    hook=u.hook_add(unicorn.UC_HOOK_CODE,on_code)
    sp_before=u.reg_read(A.UC_ARM_REG_SP)
    input_before=bytes(u.mem_read(SP+0x10,20))
    try: u.emu_start(CALLER,TRAP,count=5000)
    finally: u.hook_del(hook)
    sp_after=u.reg_read(A.UC_ARM_REG_SP)
    observed=[*trace['helper'][0]['groups'][0],*trace['helper'][0]['groups'][1],*trace['helper'][0]['groups'][2]]
    expected=packed_words(trace['entry'][0]['input_words'],trace['entry'][0]['s0_s4'],table)
    return {'seed':seed,'caller':CALLER,'wrapper':WRAPPER,'target':TARGET,'helper':HELPER,'stop_pc':u.reg_read(A.UC_ARM_REG_PC),
            'trace':trace,'expected_groups':expected,'observed_groups':observed,'groups_match_formula':observed==expected,
            'input_unchanged':bytes(u.mem_read(SP+0x10,20))==input_before,'sp_preserved':sp_after==sp_before,
            'callee_saved_r4_preserved':u.reg_read(A.UC_ARM_REG_R4)==CTX,'table_sha256':hashlib.sha256(struct.pack('<256I',*table)).hexdigest()}

def parse_args(argv:list[str]|None=None)->argparse.Namespace:
    parser=argparse.ArgumentParser(description='Original-only Unicorn composition for UI caller 0x0034801c.')
    parser.add_argument('--output-dir','--output',dest='output_dir',type=Path,default=DEFAULT_OUT,
                        help='Directory to write original caller report (fails if it already exists unless --overwrite is passed).')
    parser.add_argument('--overwrite',action='store_true',help='Allow writing into an existing output directory.')
    return parser.parse_args(argv)

def main(argv:list[str]|None=None)->int:
    args=parse_args(argv)
    out_dir=args.output_dir
    if out_dir.exists() and not args.overwrite:
        raise SystemExit(f'error: output directory already exists: {out_dir}')
    out_dir.mkdir(parents=True,exist_ok=True)
    results=[run(seed) for seed in (0x13,0xa7)]
    # Corruption controls are deliberately independent of the emulator execution:
    # each checks that the observed trace is sensitive to the named contract error.
    first=results[0]; entry=first['trace']['entry'][0]; t=synthetic_table(0x13)
    pointer_corrupt=run(0x13,patch_pointer=True)
    lanes_corrupt=run(0x13,swap_vfp_lanes=True)
    signed_zero=convert(0x80000000,t)!=convert(0,t)
    swapped=lanes_corrupt['observed_groups']!=first['observed_groups'] and lanes_corrupt['trace']['entry'][0]['s0_s4']!=entry['s0_s4']
    shifted=pointer_corrupt['observed_groups']!=first['observed_groups'] and pointer_corrupt['trace']['entry'][0]['r0']==entry['r0']+4
    table_sensitive=results[0]['observed_groups']!=results[1]['observed_groups']
    controls={'drop_negative_zero_sign_detected':signed_zero,'swap_s3_s4_fixture_detected':swapped,
              'caller_r0_plus_four_instruction_detected':shifted,'different_table_fixture_detected':table_sensitive}
    report={'reference_sha256':hashlib.sha256(IMAGE.read_bytes()).hexdigest(),'results':results,
            'corruption_runs':{'r0_plus_four':pointer_corrupt,'swap_s3_s4_fixture':lanes_corrupt},'negative_controls':controls,
            'passed':all(r['stop_pc']==STOP and r['groups_match_formula'] and r['input_unchanged'] and r['sp_preserved'] and r['callee_saved_r4_preserved'] for r in results+[pointer_corrupt,lanes_corrupt]) and all(controls.values()),
            'scope':'Original-only caller execution; no candidate source/object imported, compiled or run.'}
    path=out_dir/'original-caller-report.json'; path.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({'passed':report['passed'],'seeds':[r['seed'] for r in results],'stop_pcs':[r['stop_pc'] for r in results],'controls':controls,'report':str(path)}))
    return 0 if report['passed'] else 1
if __name__=='__main__': raise SystemExit(main())
