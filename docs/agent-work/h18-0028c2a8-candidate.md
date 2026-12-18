# `Status_Init` (`0x0028c2a8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0028c2a8..0x0028c850` (`1448` bytes, including literal pool at `0x0028c68c..0x0028c744`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/ui/status.cpp` (`Status_Init_Draft` at line 802)
- **Existing candidate check**: No prior `h18_*` candidate covered `0x0028c2a8..0x0028c850` (only referenced as an extern callee in `h18_0019e034` and `h18_0028ba60`).

## ABI & Signature
```cpp
extern "C" void h18_0028c2a8_candidate();
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Calls `Widget_Setup` (`0x002BDB2C`) with `f32 scale = 1.0f` in VFP `s0` and stack flag `1`.
- Layout `static_assert`s enforce `StatusManager` (`0x0044E140`): `+0x00 ref_count` (`s8`), `+0x02 flag_02` (`u8`), `+0x04 work` (`u8*`, size `0x1EBC`).

## Semantics
1. If `g_StatusManager.ref_count > 0` (`s8`), wraps-increments `ref_count` (`u8`) and returns immediately.
2. Allocates `0x1EBC` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x1EBC, 1)` (`0x002C4B84`) if `work == nullptr`, stores it in `g_StatusManager.work`, and zeroes the entire buffer via `AsdMem_Zero(work, 0x1EBC)` (`0x002C4B30`).
3. Creates calc task `"Status Calc"` (`0x002C5978`, prio `2`, cb `0x0018F560`) and 4 draw tasks (`0x002C4C00`): `"Status DrawBackUpLeft"` (`0x65`, `0x001CDDF8`), `"Status DrawBackUpRight"` (`0xCC`, `0x001CDDF8`), `"Status DrawUpLeft"` (`0x7D`, `0x001A310C`), `"Status DrawUpRight"` (`0xDB`, `0x001A310C`).
4. Calls `StatusDown_Init()` (`0x002D931C`), reloads `work`, initializes scalar flags/fields (`+0x12FC = 0`, `+0x12FE = 0xFFFF`, `+0x12EF = 0xFF`, `+0x12F4 = 0`, `+0x12DC = 1`, `+0x1EB8 = +0x1EB9 = +0x1E61 = 1`, `+0x1E60 = +0x1E63 = +0x1E7C = +0x1E7D = 0`, `mgr.flag_02 = 0`).
5. Calls `StatusOwner_Init0(work + 0x24)` (`0x002C3344`) and 11-arg `StatusOwner_Init1(work + 0x24, 0x00407818, 0xB4, 0x004078CC, 0x90, 0, 0, 0, 0, 0x0040795C, 0x348)` (`0x002C32F8`).
6. Sets up and binds all 34 widgets (`Widget_Setup` `0x002BDB2C` + `Widget_BindA` `0x002BDAC0` / `Widget_BindB` `0x002BF030` / `Widget_BindC` `0x002AF854`), including the 10-iteration loop at stride `0x8C` for `+0x7EC` and `+0xD64`.
7. Wraps-increments `g_StatusManager.ref_count`.

## Validation Results
- **Candidate compiled size**: `1428` bytes (`.rodata`: `94` bytes; smaller than original `1448` B including literal pool)
- **Candidate SHA-256**: `5682b05fdf2d602fe78e18b35c9de3084df2804e51f4887c2781bd3a4cd5d76a`
- **Differential runner**: `python tools/h18_0028c2a8_experiment.py --output build/agent-work/h18-0028c2a8/self --overwrite` -> `passed: true` (`8/8` cases: 5 targeted + 3 randomized; all `abi_ok`, `parity_ok`, full `0x1EBC`-byte work struct & 78-call trace parity on cold init).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0028c2a8_experiment.py` -> `3 passed in 5.98s` (`8/8` differential cases with `--seed 29 --cases 3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_ref_guard_skip_zero` (`mgr.ref_count > 0` -> `>= 0`)
2. `wrong_work_size` (`0x1EBCu` -> `0x1EB8u`)
3. `wrong_flag_offset_1e61` (`0x1E61u` -> `0x1E62u`)
4. `wrong_widget_stride` (`0x8Cu` -> `0x88u`)
5. `wrong_loop_count_9` (`10u` -> `9u`)
6. `wrong_owner_init1_const` (`0x348u` -> `0x344u`)

## Limitations
- All 11 extern callees are stubbed at their `code.bin` VAs with deterministic outputs and full argument/string/VFP-`s0` tracing.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
