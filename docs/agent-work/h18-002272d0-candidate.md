# H18 Candidate Report: `AsdListBox_func_002272d0` (`0x002272d0`)

## Target & Artifacts
- **Original function**: `AsdListBox_func_002272d0(void* handle, const char* name)` (`0x002272D0..0x0022737C`, 172 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002272d0_candidate.cpp` (`extern "C" u32 h18_002272d0_candidate(void* handle, const char* name)`)
- **Compiled ARMv6K size**: 152 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_002272d0_experiment.py`
- **Tests**: `tests/test_h18_002272d0_experiment.py`

## Semantics & Contract Notes
- Resolves `box = (AsdListBox*)AsdRef_Get(handle)` (`0x002C0AC8`).
- Allocates `0x220`-byte `AsdListBoxItem` via `AsdMem_Alloc(0x100, 0x100, 0, 0x220, 1)` (`0x002C4B84`).
- Copies `name` into `item->name` (`+0x06`) with max length `0x100` via `AsdString_Copy` (`0x00262B60`).
- Sets `item->type = 0` (`+0x04`), `item->id = box->item_count++` (`+0x00` / `box + 0x70`).
- Appends `item` to `box` via `AsdList_func_002b2814(box, item, (void*)0x002E117C)` (`0x002B2814`).
- Calls `AsdListBox_Relayout(handle)` (`0x00259D88`) and `AsdListBox_AdvanceCounter((u8*)box + 0x0C)` (`0x002D567C`).
- Updates `box->field_6c = box->field_28` (`+0x6C = +0x28`), returns `item->id` in `r0`, and preserves `r4..r11` and `sp`.

## Validation Results
- `python tools/h18_002272d0_experiment.py --overwrite`: **passed** (`152` B `.text`, `0` B `.rodata`, `8/8` scenarios across `null_name`, `empty_name`, `normal_name`, `long_name_300`, and 4 randomized cases with `r0` id return parity, `0x220`-byte `AsdListBoxItem` row parity, `AsdListBox` struct parity, ordered 6-callee trace parity, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_item_size` (`0x220u` changed to `0x21Cu`)
  - `wrong_item_type` (`item->type = 0u` changed to `1u`)
  - `wrong_name_max_len` (`0x100u` changed to `0x80u`)
  - `wrong_callback_addr` (`0x002E117Cu` changed to `0x002E1180u`)
- `pytest tests/test_h18_002272d0_experiment.py -v`: **3 passed in 7.11s**.

## Limitations
- All 6 extern callees (`AsdRef_Get` at `0x002C0AC8`, `AsdMem_Alloc` at `0x002C4B84`, `AsdString_Copy` at `0x00262B60`, `AsdList_func_002b2814` at `0x002B2814`, `AsdListBox_Relayout` at `0x00259D88`, `AsdListBox_AdvanceCounter` at `0x002D567C`) are stubbed at their `code.bin` VAs with deterministic return/state effects and argument/order tracing.
