# H18 Candidate: `Btl_ActionCalc` (`0x003CCCD8..0x003CF0C0`)

## Summary
- **Target:** `Btl_ActionCalc` (`0x003CCCD8..0x003CF0C0`, 9192 B in `extracted/exefs/code.bin`)
- **Candidate:** `experiments/semantic_equivalence/h18_003cccd8_candidate.cpp` (compiled ARMv6K size: 10236 B, `.rodata`: 0 B)
- **Runner:** `tools/h18_003cccd8_experiment.py`
- **Tests:** `tests/test_h18_003cccd8_experiment.py`

## Recovered ABI & Signature
Verified directly against `code.bin` prologue (`0x003CCCD8`), body, and epilogue (`0x003CEFE4..0x003CF0B4`):
- **Calling Convention:** `aapcs-vfp` (`--target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard`)
- **Signature:**
  ```cpp
  extern "C" s32 Btl_ActionCalc(
      void* action,   // r0
      void* btl_ctx,  // r1
      s32 mode,       // r2
      s32 a3,         // r3
      f32 s0_f,       // s0 (VFP)
      s32 arg_s0,     // [sp+0x00]
      s32 arg_s1,     // [sp+0x04]
      s32 arg_s2,     // [sp+0x08]
      s32 arg_s3,     // [sp+0x0C]
      s32 arg_s4,     // [sp+0x10] (hit_count)
      s32 arg_s5,     // [sp+0x14] (initial delay)
      s32 arg_s6,     // [sp+0x18] (loop_idx)
      s32* arg_s7);   // [sp+0x1C] (out time ptr)
  ```
- **Return & Preservation:** Returns `s32` in `r0` (and writes it to `*(s32*)(btl_ctx + 0x10)` on `mode` 0..3 / `hit_res < 5`); preserves `{r4..r11, sp, lr}` and `{d8, d9}`.

## Callees & Memory Effects
- Exercises and traces all **56** external callees at their pinned `code.bin` VAs, including `aapcs-vfp` callees (`func_00228b14`, `ui_func_00228b30`, `ui_func_003bce98`, `func_003bcfc8`, `ui_func_003bd400`, `ui_func_003bd508`, `camp_func_003bdcd8`, `ui_func_003be55c`, `ui_func_003beaf0`, `ui_func_003bed80`) and 21-stack-word / 9-stack-word battle effect dispatchers (`battle_func_002553ec`, `battle_func_0027e1a0`).
- Reads/updates `btl_ctx` (`+0x10`, `+0x1C`, `+0x584`, `+0x588`, `+0x58C`, `+0x59C`, slot `+0x900 + idx*10 + 0xD4`), `action` (`*action + 0x88`, `0x1E98`, `0x1FC0`, `0x44A0`, `0x44A8`, `0x44AC`, `0x48B8`, `0x4A50`), `ui_func_00282b94` unit flags, and `script_vm_func_0027eb98` VM slot table.

## Verification
- `python -m pytest -p no:faulthandler -q tests/test_h18_003cccd8_experiment.py` — 3 passed (differential + 5 negative controls, overwrite guard, `--help` non-creation).
- `python tools/h18_003cccd8_experiment.py --output build/agent-work/h18-003cccd8/self --overwrite` — `"passed": true` across all 7 Unicorn ARMv6K differential cases and all 5 negative-control compiled mutants.
