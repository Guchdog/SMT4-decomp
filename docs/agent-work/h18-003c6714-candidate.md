# `0x003c6714` (`h18_003c6714_candidate` / Battle Debug Menu) Semantic Candidate

## Summary

- **Target span:** `0x003c6714..0x003c7988` (`4724` bytes in `extracted/exefs/code.bin`)
- **Contract reference:** `docs/agent-work/h18-battle-scout-contract.md`
- **Candidate source:** `experiments/semantic_equivalence/h18_003c6714_candidate.cpp`
- **Entrypoint:** `extern "C" s32 h18_003c6714_candidate(void* work_ptr, u32 arg1)` (2-argument AAPCS ARM ABI)
- **Compiled size (ARMv6K):** `3772` bytes `.text` + `88` bytes `.rodata` (vs. `4724` bytes original)

## Implemented Behavior

1. **Top-level state machine (`work->state` in `0x00..0x1a` + default):**
   - `0x00`: Transitions to `1` when `work->flag == 0`, else `2`; returns `0`.
   - `0x01`: 15-case sub-switch on `0x002564cc(work->list_box)` updating `0x00434388`, `0x00435dc0`, `0x00435dd8`, `ctx+0xc0/c4/13c/140/14c/2f28/44a8/44ac`, TBB table `0x1c` subtable `2` lookups, and confirm (`0x002bffbc(0)` -> `0x003c3588`, `state = 0x1a`) / cancel (`0x002bffbc(1)` -> `ctx+0x68 = 0x16`, `state = 0x1a`).
   - `0x02`: 11-case sub-switch on `0x002564cc(work->list_box)` dispatching to states `{9, 3, 7, 0xb, 0xd, 0xf, 0x11, 0x13, 0x15, 0x17, 0x1a}` on confirm (with `mode = 1` on `sel == 1`, list-box teardown for `sel < 10`, and unconditional cancel check `0x002bffbc(1)` -> `0x1a`).
   - `0x03`, `0x0b`, `0x0d`, `0x11`, `0x17`, `0x19`: Menu setup helpers (`0x0025c7c4`, `0x0025c550`, `0x0025c524`, `0x00262b40`) for Camera, Param, Bad, Talk, Result, and Debug menus.
   - `0x04..0x06`: Camera sub-menu mode/sub_id handling (`0x003c5c24`, `0x003c60d8`, `0x003c6224`, `0x003c65d0`).
   - `0x07`, `0x09..0x0a`, `0x0c`, `0x0e..0x10`, `0x12..0x16`: Sub-handler delegation (`0x003c3fcc`, `0x003c3c24`, `0x003c42d4`, `0x003c4cec`, `0x003c35f0`, `0x003c4970`, `0x003c5160`, `0x003c474c`, `0x003c481c`, `0x003c4be4`, `0x003c55ac`, `0x003c5900`).
   - `0x08`: 22-case sub-switch updating `0x00439ce0..0x00439cf8`, `0x00439a50` (`s16[12]`), and the 109-element `ctx+0x1e98` unit color slots.
   - `0x18`: Result menu toggle for bits `3` and `4` of `ctx+0x44ac`.
   - `0x1a`: Returns `-1`.
   - `default` (`>= 0x1b`): Returns `0`.

## Verification

- **Runner:** `tools/h18_003c6714_experiment.py` (Unicorn `UC_CPU_ARM_11MPCORE` differential harness against `extracted/exefs/code.bin` `[0x003c6714, 0x003c7988)` with 36 stubbed external callees).
- **Coverage:** `25/25` differential cases matched on return value, `work`/`ctx`/global memory outputs, ordered callee trace with exact argument arity, and `r4..r11` / `sp` / `d8..d15` ABI preservation.
- **Negative controls (`3/3` detected):**
  - `MUTANT_STATE_1A_RETURNS_ZERO`
  - `MUTANT_STATE_0_WRONG_FLAG_BRANCH`
  - `MUTANT_SKIP_CTX_CANCEL_0x16`
- **Tests:** `tests/test_h18_003c6714_experiment.py` (`python -m pytest tests/test_h18_003c6714_experiment.py`).
