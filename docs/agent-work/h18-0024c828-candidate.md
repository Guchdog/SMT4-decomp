# H18 Candidate: `script_vm_func_0024c828` (`0x0024C828`)

## Scope & Files
- **Target:** `script_vm_func_0024c828` (`[0x0024C828, 0x0024D648)`, 3,616 bytes in `extracted/exefs/code.bin`)
- **Contract:** `docs/agent-work/h18-script-blocks-contract.md`
- **Candidate:** `experiments/semantic_equivalence/h18_0024c828_candidate.cpp` (`extern "C" void h18_0024c828_candidate(void* ctx, s32 mode, s32 param)`)
- **Runner:** `tools/h18_0024c828_experiment.py`
- **Tests:** `tests/test_h18_0024c828_experiment.py`

## Implementation Summary
- Reconstructs `script_vm_func_0024c828` in ARMv6K C++ (`-mfloat-abi=hard`) with stubbed `extern "C"` declarations for the 12 external callees (`0x00229B2C`, `0x0023EC3C`, `0x002475E4`, `0x0027EB98`, `0x00293C98`, `0x002B4854`, `0x003C8608`, `0x003CF3D4`, `0x003CFA28`, `0x003D038C`, `0x003D0E18`, `0x003D11F8`).
- Implements:
  - Command-ID dispatch (`1`, `2`, `3`, `8`, `11`, and default) resolving `out_flag` and `out_result`.
  - `0x6D` (`109`) battle-actor flag sweep setting `0x400` (`kActorSelected`).
  - Early exit to `script_vm_func_003d11f8` when `out_result == 1 || out_result == 2`.
  - All 28 `mode` cases (`0..27`) plus out-of-range (`>= 28`) no-op return.
- Compiled candidate size: **2,108 bytes** `.text` + **0 bytes** `.rodata` (vs. 3,616 bytes original).

## Validation
- **Unicorn ARMv6K Differential Runner (`python tools/h18_0024c828_experiment.py --overwrite`):**
  - **40/40** cases matched across `command_id` paths, actor sweep polarity/flags, early exit, all 28 modes + out-of-range, VFP `d0..d15` / `FPSCR` parity, and ABI preservation (`r4..r11`, `d8..d15`, `sp`).
  - **3/3** compiled mutant negative controls detected:
    - `MUTANT_INVERT_CASE1_POLARITY`
    - `MUTANT_SKIP_EARLY_OUT_RESULT_2`
    - `MUTANT_MODE1_WRONG_PANEL_THRESHOLD`
- **Pytest (`pytest tests/test_h18_0024c828_experiment.py -v`):**
  - Verifies differential report, negative controls, `--help`, `--output` alias, and `--overwrite` guard using `tmp_path`.
