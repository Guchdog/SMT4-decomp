# `WhisperEffect_func_002f6734` (`0x002f6734`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002f6734..0x002f6a3c` (`776` bytes, including literal pool at `0x002f698c..0x002f6a3c`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_render_ui.cpp` (`WhisperEffect_func_002f6734_Decompiled` at line 1197)
- **Existing candidate check**: No prior `h18_*` candidate covered `0x002f6734..0x002f6a3c`.
- **Literal pool**:
  - `0x002f698c`: `0x000002ab` (dead debug line arg)
  - `0x002f6990`: `"c:\\SMT4\\XRD686\\sdds4\\program\\result\\WhisperEffect.cpp"` (dead debug file arg)
  - `0x002f69c8`: `0x0044dc50` (`g_WhisperEffect`)
  - `0x002f69cc`: `0x3f800000` (`1.0f`)
  - `0x002f69d0`: `0x00000bb8` (`3000`)
  - `0x002f69d4`: `0x3e29e87d`
  - `0x002f69d8`: `0x3dda740e`
  - `0x002f69dc`: `0x3dc7ce0c`
  - `0x002f69e0`: `0x0044dc68` (`g_WhisperEffectBlock`)
  - `0x002f69e4`: `0x002dacfc` (calc task context)
  - `0x002f69e8`: `0x00203b98` (calc task callback)
  - `0x002f69ec`: `"WhisperEffect CALC"`
  - `0x002f6a00`: `0x0022404c` (draw task callback)
  - `0x002f6a04`: `"WhisperEffect DrawUpLeft"`
  - `0x002f6a20`: `"WhisperEffect DrawUpRight"`

## ABI & Signature
```cpp
extern "C" void h18_002f6734_candidate(u32 id);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `WhisperEffectEntry`: `+0x00 ptr_00`, `+0x04 ptr_04`, `+0x10 ptr_10`, `+0x14 count`, `+0x18 rand_value`, size `0x34`.
  - `WhisperEffectWork`: `+0x00 task`, `+0x0C event_id`, `+0x10 field_10`, `+0x20 rand_f32_0`, `+0x24 field_24`, `+0x28 field_28`, `+0x40 rand_f32_1`, `+0x44 field_44`, `+0x48 field_48`, `+0x70 field_70`, `+0x90 field_90`, `+0xA0 field_a0`, `+0xB0 field_b0`, `+0xC4 entries[5]`. (Allocation size is `0x1B8`, covering through `+0x1AC + 4 = 0x1B0`.)

## Semantics
1. Allocates `0x1B8` bytes via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x1B8, 1)` (`0x002C54F0`), stores the pointer in `g_WhisperEffect` (`0x0044DC50`), and zeroes the allocation via `AsdMem_Zero(work, 0x1B8)` (`0x002C4B30`).
2. Initializes texture table `(0x37, 0)` (`0x002C5B04`) and requests resources `(0x37, 0..4)` (`0x002A6214`).
3. Writes float/integer timing constants and initializes 5 `WhisperEffectEntry` records at `+0xC4` (stride `0x34`):
   - Counts: `[0x0E, 0x0E, 0x0A, 0x0A, 0x0E]`.
   - Block pointers relative to `0x0044DC68`: bases `[0x000, 0x05C, 0x0B8, 0x10C, 0x160]` with `ptr_00 = base + 0x00`, `ptr_04 = base + 0x30`, `ptr_10 = base + 0x40`.
4. Draws two floats from `Ui_RandomRange(0, 0xFF)` (`0x00297004`) stored at `+0x20` and `+0x40`, then one `u32` per entry from `Ui_RandomRange(0, count - 1)` stored at `entry.rand_value`.
5. Looks up `Battle_GetTalkEntry(id & 0xFFFF)` (`0x002B9364`), sets `work->event_id = u32(row[0x32]) + 0x0100008A`.
6. Creates tasks:
   - `AsdTask_CreateCalc("WhisperEffect CALC", 2, 0, 0, 0x00203B98, 0x002DACFC, work)` (`0x002C5978`) -> `work->task`.
   - `AsdTask_CreateDraw("WhisperEffect DrawUpLeft", 0x7D, 0, 0, 0x0022404C, 0, work, work->task)` (`0x002C4C00`).
   - `AsdTask_CreateDraw("WhisperEffect DrawUpRight", 0xDB, 0, 0, 0x0022404C, 0, work, work->task)` (`0x002C4C00`).
7. Calls `ScriptVm_Notify(0)` (`0x0029C650`) and `Sound_RequestBgm(work->event_id, 0, 0x3C)` (`0x002A0640`).

## Validation Results
- **Candidate compiled size**: `784` bytes (`.rodata`: `70` bytes for the 3 task label strings; original `776` B including literal pool)
- **Candidate SHA-256**: `e074232c992669c9a8e878d1931d3772ec72464c802b6933a3a8628cd2c3921b`
- **Differential runner**: `python tools/h18_002f6734_experiment.py --output build/agent-work/h18-002f6734/self --overwrite` -> `passed: true` (`8/8` cases: 4 targeted + 4 randomized; all `abi_ok`, `parity_ok`, full `0x1B8`-byte memory & 21-call trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002f6734_experiment.py` -> `3 passed in 5.82s` (`8/8` differential cases with `--seed 29 --cases 4`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_work_alloc_size` (`kWorkSize = 0x1B8u` -> `0x1B4u`)
2. `wrong_block_offset` (`0x10Cu` -> `0x110u`)
3. `wrong_event_id_base` (`0x0100008Au` -> `0x0100008Bu`)
4. `missing_id_uxth_mask` (`id & 0xFFFFu` -> `id`)
5. `wrong_entry_count_2` (`0x0Au` -> `0x0Eu`)
6. `wrong_bgm_fade_frames` (`0x3Cu` -> `0x3Du`)

## Limitations
- All 10 extern callees are stubbed at their `code.bin` VAs with deterministic outputs and full argument/string tracing.
- Original ends with a tail call `b #0x2a0640` to `Sound_RequestBgm`; the candidate emits a normal call or tail call with identical observable state on return.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
