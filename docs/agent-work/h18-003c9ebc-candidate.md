# H18 Candidate Report: `UniteCtrl_func_003c9ebc` (`0x003C9EBC`)

## Target & Artifacts
- **Original function**: `smt4::camp::UniteCtrl_func_003c9ebc(UniteCtrlRoster*)` (`0x003C9EBC..0x003CA154`, 664 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_003c9ebc_candidate.cpp` (`extern "C" void* h18_003c9ebc_candidate(void* dst)`)
- **Compiled ARMv6K size**: 560 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_003c9ebc_experiment.py`
- **Tests**: `tests/test_h18_003c9ebc_experiment.py`

## Semantics & Contract Notes
- Fetches the TBB subtable via `Tbb_GetGlobalSubTable(0, 0)` (`0x002C0EC4`), calls `Tbb_GetPayloadData(table)` (`0x002C0E9C`, result unused), and reads `row_count = Tbb_GetRowCount(table)` (`0x002C0E4C`).
- Zeroes `local_counts[0x38]` and `roster->counts[0x38]` (`+0x000..+0x038`), counts eligible rows (`row->race < 0x38` and `(row->flags & 1) != 0`) via `Battle_GetTalkEntry(i)` (`0x002B9364`).
- Allocates `counts[i] * 4` bytes per non-empty race bucket via `AsdMem_Alloc(0x100, 0x100, 0, count << 2, 1)` (`0x002C4B84`), leaving empty buckets `nullptr`.
- Populates `{demon_id = row->id, field_02 = row->field_03}` in table order, then sorts each non-empty bucket via Thumb `qsort` at `0x002B7F0A` (`blx` target `0x002B7F0B`) with comparator `0x00219600`.
- Clears tail fields `+0x118..+0x17C` (`field_134 &= 0x03FF`, `field_138 = 0xFFFF`, `field_13a = 0xFFFF`) and **returns `roster` in `r0`** as required by both `code.bin` callers (`0x001F3024`, `0x0028BB9C`).

## Validation Results
- `python tools/h18_003c9ebc_experiment.py --overwrite`: **passed** (`560` B `.text`, `0` B `.rodata`, `8/8` scenarios across `zero_rows`, `zero_eligible_buckets`, `single_race_bucket_sorted`, `multi_race_buckets`, and 4 randomized multi-race cases with `r0` return parity, full `0x180`-byte `UniteCtrlRoster` + sorted heap buffer parity, ordered callee trace parity, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_return_null` (`return nullptr;`)
  - `wrong_field_02_source` (`entries[index].field_02 = row->race;`)
  - `wrong_tail_field_138` (`roster->field_138 = 0x0000u;`)
  - `wrong_comparator_addr` (`0x00219604u` instead of `0x00219600u`)
- `python -m pytest -q tests/test_h18_003c9ebc_experiment.py`: **3 passed**.

## Limitations
- All 5 ARM extern callees (`Tbb_GetGlobalSubTable`, `Tbb_GetPayloadData`, `Tbb_GetRowCount`, `Battle_GetTalkEntry`, `AsdMem_Alloc`) and Thumb `qsort` (`0x002B7F0A`) are stubbed at their `code.bin` VAs with deterministic behavior.
- Comparator `0x00219600` is modeled inside the Thumb `qsort` stub as ascending `(field_02, demon_id)`.
