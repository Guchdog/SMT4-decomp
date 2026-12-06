# H18 Candidate: `Camp_Calc` (`0x0028ab8c`)

## Summary
- **Target:** `Camp_Calc` at `0x0028ab8c` (`3796` bytes in `extracted/exefs/code.bin`)
- **Candidate:** `h18_0028ab8c_candidate(u32 mode, s32 param1, s32 param2)` in `experiments/semantic_equivalence/h18_0028ab8c_candidate.cpp`
- **Compiled size:** `3020` bytes (ARMv6K `clang++ -O2`)
- **Contract:** `docs/agent-work/h18-camp-contract.md` (17-way jump table on `mode` `0..16`, out-of-range `>= 17` bypass, `PartyPanelWork*` at `0x0043DCF0`, conditional tail-call to `script_vm_func_002935ec(work->0x20, 1)` when `work->0x1C == 0x17`)

## Implementation Notes
- **Preamble:** Stores `(u8)mode` at `work + 0x66C`, fills `work + 0x678..0x67B` via `camp_func_002c4450(..., 4, 1)`, sets `*(u16*)(work + 0x73C + i*8) = 1` for `i = 0..23`, and clears `+0x25..+0x27` + calls `script_vm_func_00292e88(slot, 0, 0)` on the 4 active slots (`work + 0x6C8`) and 24 stock slots (`work + 0x6D8`).
- **17-way `mode` switch:**
  - `0`, `1`: Sets `work->0x20 = 1` and calls `ui_func_0029eb14(0)` (`mode == 1` clears `work->0x678` and all 24 stock flags first).
  - `2`, `4`, `15`: Sets `work->0x38 = -1`, `work[0x678] = 0`, filters 24 stock slots by `camp_func_002a89e4(id)+0x44` (`0x0406` for `2, 4`; `0x0404` for `15`, keeping bit `2`), clears active party stock matches, sets `work->0x20 = 8`.
  - `3`: Sets `work->0x670 = param1`, `work->0x38 = (s16)param2`, filters stock by `0x0406`, clears stock slots matching active party `+0x46` group (excluding `param1 - 1`), calls `camp_func_002eff60(1)` and `camp_func_001d12b0()`, sets `work->0x20 = 6`, and skips post-switch panel update.
  - `5..9`: Sets `work->0x36` / `work->0x38`, clears active party & `0x0404`-flagged stock slots, resolves item-to-skill via `camp_func_002b4854(param1)` for `8, 9` (falling back to `script_vm_func_0026c97c` + `camp_func_0020592c` / `0026d64c` when `item->0x62 == 0`), and handles skill flags (`+0x35 & 8`, `+0x28` bitfield `[8:5]`, `+0x23 == 7` vs `script_vm_func_0026c8c0`).
  - `10`: Resets `0x38, 0xB34, 0xB38, 0xB40, 0xB41, 0xB3C`, calls `script_vm_func_0026cc2c()`, sets `work->0x20 = 8`.
  - `11`: Sets `0x36, 0x38 = -1`, calls `camp_func_002e3684()`, `script_vm_func_002b8b78(work[0x42] ? 0xC5 : 0xC4)`, sets `work->0x20 = 8`.
  - `12`, `13`, `14`: Sets `work->0x20 = 8` and enters post-switch panel update.
  - `16`: Clears `work[0x678] = 0`, filters active party (`0..2`) and stock (`0..23`) by `0x0402`, sets `work->0x20 = 8`.
- **Post-update & Epilogue:** When `work->0x20 == 8`, checks `func_001a7c38` on `work + 0xA6C` (`work[0x42] != 0`) or `work + 0xA08` (`work[0x42] == 0`) and updates cursor/page + sprite pages (`camp_func_0029eb58`, `camp_func_0029edfc`, `camp_func_002bdac0`, `script_vm_func_00293a30`). Always calls `script_vm_func_0026cad4()`, then tail-calls `script_vm_func_002935ec(work->0x20, 1)` if `work->0x1C == 0x17`.

## Validation
- **Differential runner:** `python tools/h18_0028ab8c_experiment.py` (`22` scenarios covering `mode 0..16`, out-of-range `17` & `99`, `work->0x1C == 0x17` tail-call vs normal return, `work[0x42]`, page toggling, item/skill branches, `PartyPanelWork` + slot byte parity, call-log parity, and `r4..r11`/`sp` ABI preservation).
- **Negative controls:** `3` compiled mutants (`mutant_skip_tail_call`, `mutant_wrong_case15_flag`, `mutant_wrong_mode11_id`) all detected.
- **Pytest:** `pytest tests/test_h18_0028ab8c_experiment.py` (4/4 passing).
