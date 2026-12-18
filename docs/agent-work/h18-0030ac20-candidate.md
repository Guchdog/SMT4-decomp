# `BustupTex_func_0030ac20` (`0x0030ac20`) Semantic Candidate

## Target Bounds & Reference
- **Original symbol / TU**: `BustupTex_func_0030ac20` (`src/engine/asd_render_ui.cpp`)
- **Address range**: `0x0030AC20..0x0030ADBC` (`412` bytes, ARMv6K)
- **Reference image**: `extracted/exefs/code.bin` (base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Candidate source**: [h18_0030ac20_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_0030ac20_candidate.cpp) (`420` bytes code, `14` bytes `.rodata`)
- **Runner / tests**:
  - [h18_0030ac20_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_0030ac20_experiment.py)
  - [test_h18_0030ac20_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_0030ac20_experiment.py)

## ABI & Signature
```cpp
extern "C" void h18_0030ac20_candidate(u32 request_id, u32 mode);
```
- `r0`: `request_id` (`u32`)
- `r1`: `mode` (`u32`)
- Return: `void`
- Preserves `r4..r11`, `d8..d9`, `sp`, and returns cleanly to `lr`.

## Recovered Semantics
1. **Event-bit gate**: Calls `Flag_CheckEventBit(0x522)` (`0x002C0BA8`). If non-zero, looks up `gate_row = AsdTable_FindNpcRow(request_id)` (`0x00245B44`) and checks `AsdTable_GetRowEntry(gate_row, 1)` (`0x002AEF6C`); returns immediately if `nullptr`.
2. **Work allocation & initialization**:
   - Allocates `0x90`-byte `BustupTexWork` via `AsdMem_Alloc(0x100, 0x100, 0, 0x90, 1)` (`0x002C4B84`) and zeroes it with `AsdMem_Zero(work, 0x90)` (`0x002C4B30`).
   - Writes `request_id` (`+0x00`), `field_84 = -1` (`+0x84`), `field_18 = -1` (`+0x18`), and `row = AsdTable_FindNpcRow(request_id)` (`+0x04`).
   - When `mode == 0`: sets `key = 0x20` (`+0x10`), `sub = -1` (`+0x14`), performs the ROM's unused byte read `row[0x2B]` (preserved as `volatile`), and sets `field_1c = 25.0f` (`+0x1C`) and `field_20 = 25.0f` (`+0x20`).
3. **Scene-load / row-data dispatch**:
   - Calls `AsdScene_LoadMode()` (`0x002C1F28`).
   - If non-zero (busy): sets `field_7c = 1` (`+0x7C`).
   - If zero (idle): if `work->sub != -1`, reads `*g_CampMessageBundle` (`0x00433158`), calls `AsdRow_Has(bundle, work->key, work->sub, 1)` (`0x002AEC20`), and calls either `AsdRow_Request(bundle, work->key, work->sub, 0x10000)` (`0x002AEB78`) on hit or `AsdRow_LoadNow(work->key, work->sub)` (`0x002C5AB8`) on miss, storing the result into `row_data` (`+0x0C`). Sets `field_7c = 0` (`+0x7C`).
4. **Task creation**: Sets `field_28 = 0.0f` (`+0x28`), `field_2c = 1.0f` (`+0x2C`), `field_30 = 0` (`+0x30`), `field_31 = 1` (`+0x31`), then calls `AsdTask_CreateCalc("EVE_BustupTex", 2, 0, 0, 0x001CE3A4, 0x002CFABC, work)` (`0x002C5978`).

### Discrepancies Noted vs. Existing Stub Comments
- The stub doc comment in `src/engine/asd_render_ui.cpp` stated `+0x7C` is always zero, but the actual instruction at `0x0030ACC4` is `strbne r7, [r4, #0x7c]` with `r7 = 1` (sets `+0x7C = 1` on the busy path).
- The literal pool slots at `0x0030ADB0` (`0x002CFABC`) and `0x0030ADB4` (`0x001CE3A4`) map to `draw_cb` (`[sp, #4]`) and `calc_cb` (`[sp]`), respectively; the inline asm comments in `asd_render_ui.cpp` had `0x002CFABC` and `"EVE_BustupTex"` swapped.

## Validation Results
- Runner output: `build/agent-work/h18-0030ac20/self/report.json` (`passed: true`)
  - Candidate SHA-256: `0bad019045c3692d7d6fb9239f331983c6125309f92bd1db4d61fe04066fc605`
  - Compiled size: `420` B code, `14` B `.rodata`
  - Direct differential cases: **10 / 10 passed** (6 targeted branch cases + 4 randomized cases; `abi_ok`, `parity_ok`, `layout_ok` all `true`)
- Pytest: `python -m pytest -p no:faulthandler -q tests/test_h18_0030ac20_experiment.py` -> **3 passed in 5.24s**
- Negative-control mutants: **6 / 6 detected**
  1. `wrong_alloc_size`
  2. `wrong_gate_bit`
  3. `wrong_busy_field_7c`
  4. `wrong_default_scale`
  5. `wrong_request_flags`
  6. `wrong_task_name`

## Limitations
- All ten extern callees are stubbed at their `code.bin` VAs with deterministic memory/return effects and full argument/string tracing.
- Dead loads of `0x484` and the `BustupTex.cpp` path string at `0x0030AC58..0x0030AC5C` are immediately overwritten before `AsdMem_Alloc` and have no observable effect.
- The `mode == 0` unused read of `row[0x2B]` is preserved via a `volatile u8` load.
- Caller composition / emulator runtime check has not been run yet.
