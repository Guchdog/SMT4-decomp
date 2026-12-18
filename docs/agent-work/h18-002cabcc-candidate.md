# `StaffRollMain_func_002cabcc` (`0x002cabcc`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002cabcc..0x002caeec` (`800` bytes, including literal/string pool at `0x002cae28..0x002caeec`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_render_ui.cpp` (`StaffRollMain_func_002cabcc`)
- **Existing candidate check**: No prior `h18_*` file matched `0x002cabcc..0x002caeec`.
- **Literal / string pool highlights**:
  - `0x002cae28`: `c:\SMT4\XRD686\sdds4\program\StaffRoll\StaffRollMain.cpp` (dead debug file arg)
  - `0x002cae64`: `0x00000764` (`sizeof(StaffRollWork)`)
  - `0x002cae68`: `0x00432cc8` (global `StaffRollWork*` pointer)
  - Float constants: `0.0f`, `0.5f`, `200.0f`, `520.0f`, `160.0f`, `240.0f`, `1.0f`
  - Function pointers stored at `+0x12C..+0x144`: `0x00309440`, `0x00317068`, `0x0030947C`, `0x0031008C`, `0x00321B78`, `0x002EB6F4`, `0x0031B978`
  - Task names: `"STAFFROLL C"`, `"STAFFROLL U"`, `"STAFFROLL UR"`, `"STAFFROLL DD"`

## ABI & Signature
```cpp
extern "C" void h18_002cabcc_candidate(u32 is_alt_mode);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce `StaffRollWork` size `0x764` and exact field offsets (`task` `+0x000`, `flag_zero` `+0x004`, `byte_05` `+0x005`, `pos_a[12]` `+0x008`, `pos_b[12]` `+0x068`, `size[12]` `+0x0C8`, `byte_128` `+0x128`, `fn_12c..fn_144` `+0x12C..+0x144`, `neg_last_h` `+0x148`, `field_14c` `+0x14C`, `field_150` `+0x150`, `field_758` `+0x758`, `byte_75c` `+0x75C`, `field_760` `+0x760`).

## Semantics
1. Allocates `0x764` bytes via `0x002c4b84(0x10000, 0x100, 0, 0x764, 1)` and stores the pointer into `*(0x00432cc8)`.
2. Clears `byte_05`, `byte_128`, and sets `field_150 = 0.0f`.
3. Calls `0x002c5b04(0x34, 0)` and `0x002c5ab8(0x34, i)` for `i = 0..11`.
4. For `i = 0..11`, calls `0x0024c3f8(0x34, i * 1000, &out_w, &out_h)` and computes:
   - `size[i] = {f32(out_w), f32(out_h)}`
   - `pos_a[i] = {200.0f - f32(out_w) * 0.5f, f32(s32(i * out_h)) + 520.0f}`
5. For `i = 0..11` (with `row_index` starting at `0.0f` and incrementing by `1.0f`):
   - `pos_b[i] = {160.0f - size[i].x * 0.5f, 240.0f + row_index * size[i].y}`
6. Sets `neg_last_h = -size[11].y`, `field_150 = 1.0f`, `field_758 = 0`, `byte_75c = 0`, `field_760 = 0xA5`, `field_14c = 0`, populates the 7 function pointers at `+0x12C..+0x144`, sets `flag_zero = (is_alt_mode == 0) ? 1 : 0`, and clears `byte_05`.
7. Creates the root task via `0x002c5978("STAFFROLL C", 2, 0, 0, 0x002CA6B4, 0x002F4AF0, 0)`, stores it at `work->task`, and spawns three child tasks via `0x002c4c00`:
   - `("STAFFROLL U",  0x7A, 0, 0, 0x002E07AC, 0, 0, root_task)`
   - `("STAFFROLL UR", 0xD8, 0, 0, 0x002E07AC, 0, 0, root_task)`
   - `("STAFFROLL DD", 0xE8, 0, 0, 0x002F4B78, 0, 0, root_task)`

## Validation Results
- **Candidate compiled size**: `884` bytes (+`50` B `.rodata`, vs `800` B orig including inline string pool)
- **Candidate SHA-256**: `819ae96b56d2773b7c030974d4354673abb3dee8953c24d33f6a6507e03a2fc2`
- **Differential runner**: `python tools/h18_002cabcc_experiment.py --output build/agent-work/h18-002cabcc/self --overwrite` -> `passed: true` (`10/10` cases: 6 targeted + 4 random; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002cabcc_experiment.py` -> `3 passed in 6.65s` (9 differential cases with `seed=29, cases=3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `invert_mode_flag`
2. `wrong_pos_a_center_x` (`200.0f` -> `160.0f`)
3. `wrong_pos_b_start_y` (`240.0f` -> `200.0f`)
4. `drop_neg_on_last_h`
5. `wrong_child_priority` (`0xD8` -> `0xD9`)
6. `wrong_field_760` (`0xA5` -> `0xA4`)

## Limitations
- 6 extern callees (`0x002c4b84`, `0x002c5b04`, `0x002c5ab8`, `0x0024c3f8`, `0x002c5978`, `0x002c4c00`) are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument tracing (task names compared by C-string contents rather than literal-pool address).
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
