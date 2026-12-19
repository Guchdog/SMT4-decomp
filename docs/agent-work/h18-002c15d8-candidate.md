# `engine_func_002c15d8` (`0x002c15d8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c15d8..0x002c1740` (`360` bytes ARM code, no literal pool)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c15d8*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch32_c.cpp`).

## ABI & Signature
```cpp
extern "C" u32 h18_002c15d8_candidate(
    const ArchiveTable* table, LookupResult* out, const char* query);
```
- AAPCS ARM; takes `table` in `r0`, `out` in `r1`, `query` in `r2`, preserves `r4..r11`, `d8..d11`, `sp`, and returns `1u` on match + bank check or `0u` otherwise.
- `static_assert`s enforce `ArchiveItem` (`8` B), `ArchiveEntry` (`+0x30 items_off`, `+0x34 count`, `+0x38 strings_off`), `ArchiveTable` (`+0x00 default_idx`, `+0x04 alt_idx`, `+0x0C entries[]`), and `LookupResult` (`+0x00 kind`, `+0x01 expected_bank`, `+0x02 start_id`, `+0x03 end_id`, `+0x04 matched_name`).

## Semantics
1. Selects `entry = table->entries[(out->kind == 1) ? table->alt_idx : table->default_idx]`.
2. Calls `len = strlen_002c3290(query)` and scans `entry->count` 8-byte items at `entry + entry->items_off`, resolving `name = (entry + entry->strings_off) + items[i].name_off`.
3. Matches when `strncmp_002b45f8(query, name, len) == 0` AND `name[len]` is `'\0'` or `'.'`.
4. Writes `out->matched_name = name`, `start = items[i].range & 0xFF`, `end = (items[i].range >> 16) & 0xFF`, `out->start_id = start`, `out->end_id = end`.
5. Maps `start` to expected bank and normalizes both IDs:
   - `>= 0x88`: returns `0u`.
   - `[0x78, 0x88)`: subtracts `0x78`, returns `(out->expected_bank == 4) ? 1u : 0u`.
   - `[0x70, 0x78)`: subtracts `0x70`, returns `(out->expected_bank == 3) ? 1u : 0u`.
   - `[0x10, 0x70)`: subtracts `0x10`, returns `(out->expected_bank == 2) ? 1u : 0u`.
   - `< 0x10`: returns `(out->expected_bank == 1) ? 1u : 0u`.
6. Returns `0u` when no item matches.

## Validation Results
- **Candidate compiled size**: `328` bytes (`.rodata`: `0` bytes; smaller than original `360` B)
- **Candidate SHA-256**: `bf8e82e4b555c7861aeb38aff7123b1c9a40c15ca0dbb3ee3d5a8624907900e1`
- **Differential runner**: `python tools/h18_002c15d8_experiment.py --output build/agent-work/h18-002c15d8/self --overwrite` -> `passed: true` (`13/13` cases: `8` targeted + `5` randomized; all `abi_ok`, `parity_ok`, full `LookupResult` bytes & callee trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c15d8_experiment.py` -> `3 passed in 5.31s` (`13/13` differential cases with `--seed 29 --cases 5`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `wrong_alt_idx_cond` (`out->kind == 1u` -> `out->kind == 0u`)
2. `drop_dot_terminator` (drops `&& term != '.'`)
3. `wrong_upper_bound_89` (`start >= 0x88u` -> `0x89u`)
4. `wrong_bank3_subtract` (`start - 0x70u` -> `0x60u`)
5. `wrong_bank4_expected` (`expected_bank == 4u` -> `3u`)

## Limitations
- Both direct callees (`0x002C3290 strlen`, `0x002B45F8 strncmp`) are stubbed with deterministic ASCII implementations and argument tracing.
- Null pointers are unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
