# `AsdModel_func_0010495c` (`0x0010495c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0010495c..0x00104db0` (`1108` bytes, including literal/string pool at `0x00104d04..0x00104db0`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_model.cpp` (`AsdModel_func_0010495c`)
- **Existing candidate check**: Only referenced as a callee stub in `h18_00101308` and as `FUNC_END` in `h18_00104378`; no prior `h18_*` candidate covers it.
- **Literal / string pool highlights**:
  - `0x00104d04`: `0x00464af0` (`AsdModelMgr` global base)
  - `0x00104d08`: `"ShadowModel.bcmdl"`
  - `0x00104d1c`: `"ShadowModel"`
  - `0x00104d28`: `0x0044e858` (RTTI type A)
  - `0x00104d2c`: `0x00472180` (RTTI type B)
  - `0x00104d30`: `"nwgfx_ShadowShader.bcsdr"`
  - `0x00104d4c`: `0.0f`
  - `0x00104d54`: `c:\SMT4\XRD686\AsdSDK\Source\Gfx\Model\AsdModel.cpp` (dead debug file arg)
  - `0x00104d88`: `0x004dae60` (`ShadowCtx` global base)
  - Vtables: `0x004205c8` (`ShadowObj0`), `0x00420558` (`ShadowObj1`), `0x004204f0` (`ShadowObj2`)
  - Output globals: `0x00472950`, `0x00472954`, `0x00472958`, and read-only `0x00464bbc`

## ABI & Signature
```cpp
extern "C" void h18_0010495c_candidate();
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce `ShadowModelDesc` offsets (`target` `+0x00`, `flag_04` `+0x04`, `field_08` `+0x08`, `field_0c` `+0x0C`, `field_1c` `+0x1C`, `flag_24` `+0x24`), `ShadowObj0` (`0x18`), `ShadowObj1` (`0x0C`), `ShadowObj2` (`0x10`), `AsdModelMgr` (`flag_01` `+0x01`, `shadow_node` `+0x54`, `shadow_res` `+0x6C`), and `ShadowCtx` (`ptr_04` `+0x04`).

## Semantics
1. Sets `g_model_mgr->flag_01 = 1` and calls `0x0010bb08()`.
2. Loads `"ShadowModel.bcmdl"` via `0x002c32f0(name, 0, 1)` into `g_model_mgr->shadow_res`.
3. Resolves relative word at `shadow_res + 0x20`; if non-null, calls `0x002c3290("ShadowModel")` and `0x002c31e8(&dict, "ShadowModel", len)`, then resolves relative word at `entry + 0x0C` into `target`.
4. Calls `0x001208b8(&target, 0x002c31d8(), shadow_res)`.
5. Builds `ShadowModelDesc` (`target`, `flag_04=1`, `field_08=8`, `field_0c=4`, `field_10=0`, `field_14=0`, `field_18=0`, `field_1c=4`, `field_20=0`, `flag_24=1`), calls `0x002c3188(&desc, 0x002c31bc(), 0x002c31d8())`, and performs two RTTI vtable-slot-2 walks (`0x0044e858` then `0x00472180`), storing the result at `g_model_mgr->shadow_node`.
6. Loads `"nwgfx_ShadowShader.bcsdr"`, binds via `0x002c2cf0(&shader_res, 0x002c31bc(), shader_res)`, walks relative words `+0x40 -> +0x28 -> +0x2C -> +0x00`, writes the resulting shader pointer to `(*(*(shadow_node+0x164)))+0x20`, and clears `*(sub+0x2A4) = 0`.
7. Repeats the `0x00472180` RTTI walk on `cast_a`, ORs `3` into `*(sub+0x140)`, zeroes `f32[4]` at `sub+0x44..+0x54`, and stores `0x002c2be8(vec, vec)` into `*(sub+0xDC)`.
8. Reads `saved_param = **(f32**)(shadow_node+0x164)` and allocates three nullable objects via `0x002c54f0(0x10000, 0x100, 0, size, 1)` (`0x18`, `0x0C`, `0x10`), initializing each if non-null and storing pointers to `0x00472950`, `0x00472954`, and `0x00472958`.

## Validation Results
- **Candidate compiled size**: `944` bytes (+`55` B `.rodata`, vs `1108` B orig)
- **Candidate SHA-256**: `05ed1767849123c9e804422abbc251fe00d6ce1405ebdb957af1a80cb575c90e`
- **Differential runner**: `python tools/h18_0010495c_experiment.py --output build/agent-work/h18-0010495c/self --overwrite` -> `passed: true` (`10/10` cases: 6 targeted + 4 random; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0010495c_experiment.py` -> `3 passed in 7.15s` (9 differential cases with `seed=29, cases=3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_sub_140_mask` (`|= 3u` -> `|= 1u`)
2. `wrong_obj0_field_08` (`2u` -> `3u`)
3. `wrong_desc_field_08` (`8u` -> `4u`)
4. `skip_sub_2a4_clear`
5. `wrong_obj2_vtable` (`0x004204F0u` -> `0x00420558u`)
6. `wrong_shader_name` (`".bcsdr"` -> `".bcres"`)

## Limitations
- 11 extern callees and the RTTI vtable slot-2 getter are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument/string tracing.
- In `execute_case`, `SHADOW_INNER_PTR_ADDR` holds `SHADOW_INNER_ADDR` so the same word is read both as a pointer (`ldr r1, [r1]`) and as raw float bits (`vldr s16, [r0]`); both original and candidate observe the exact same bits.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
