# H18 Tier 1 Batch L: `src/engine/leaf_batch31_c.cpp`

## Summary

- **Batch**: `h18_tier1_leaf_batch31_c`
- **Source module**: `src/engine/leaf_batch31_c.cpp` (`100` `non_matching` functions, `17,056` B total)
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_leaf_batch31_c.cpp`](../../experiments/semantic_equivalence/h18_tier1_leaf_batch31_c.cpp)
- **Differential runner**: [`tools/h18_tier1_leaf_batch31_c_experiment.py`](../../tools/h18_tier1_leaf_batch31_c_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_leaf_batch31_c_experiment.py`](../../tests/test_h18_tier1_leaf_batch31_c_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-leaf-batch31-c/self/report.json`

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `5cb94dd86a8e5489e53c7ad824cd7a1fa6b20eec54b1d16d38ab6690e9eb26f5` |
| Compiled object SHA-256 | `0421cc7c6bf5f76300e1e366911bcfe7bfa5f3cdd722c36d69c1f00e0d0ab0e9` |
| Compiled `.text` SHA-256 | `b7340bcb7147f39bdfb071d8a1d5407339ea0d1cd4649cea8a3f2c8e4ba71b8c` |
| Total `.text` / `.rodata` | `19,128` B / `18` B (`103` symbols, `188` stubs, `0` Thumb stubs) |
| Verified functions original bytes (`47` funcs) | `8,136` B |
| Verified functions compiled ARMv6K bytes (`47` funcs) | `8,008` B |

## Validation results

- **Differential pass**: `47` / `100` passed, `53` honestly deferred
- **Differential cases**: `400` total (`4` cases per function: boundary, nominal, negative/flag, randomized with `seed=18`)
- **ABI checks**: `sp`, callee-saved GPRs (`r4–r11`), and VFP callee-saved regs (`d8–d11`) verified on every passing function
- **Named externs resolved**: `Tbb_GetSubTable` (`0x002AC2F4`), `Tbb_GetGlobalSubTable` (`0x002C0EC4`), `Tbb_GetPayloadData` (`0x002C0E9C`), `Tbb_GetRowCount` (`0x002C0E4C`)
- **Pytest**: `3 passed in 20.07s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch31_c_experiment.py`)

## Negative controls

All `5` / `5` executable mutants (complete constant/offset tokens) were detected against the pinned original:

| Mutant | Target | Detected |
| --- | --- | --- |
| `mutate_engine_func_0021a0a8_0x40_to_0x41` | `engine_func_0021a0a8` | `true` |
| `mutate_script_vm_func_0021de1c_1_to_2` | `script_vm_func_0021de1c` | `true` |
| `mutate_script_vm_func_0021dec0_0x17_to_0x18` | `script_vm_func_0021dec0` | `true` |
| `mutate_battle_func_00221c60_0x5C_to_0x5d` | `battle_func_00221c60` | `true` |
| `mutate_script_vm_func_0022a210_0x754_to_0x755` | `script_vm_func_0022a210` | `true` |

## Limitations and deferred breakdown

- `53` / `100` functions are honestly deferred under generic synthetic seeding (`bx lr` stubs returning `0x20070000` and `count=10000` instruction cap):
  - `26` hit unmapped memory (`20` `UC_ERR_READ_UNMAPPED`, `6` `UC_ERR_WRITE_UNMAPPED`) when dereferencing nested struct pointers
  - `13` call diffs, `6` write/ABI diffs, `5` return diffs, `2` write-count diffs, `1` `s0` diff (including loops whose synthetic garbage count field exceeds the `10000` instruction limit, e.g., `battle_func_00201040`, `camp_func_002010e8`, `unite_func_00233804`)
- `14` functions in `leaf_batch31_c.cpp` already have individual `h18_*` candidate files (`0x0022a76c`, `0x0022b858`, `0x0022cc38`, `0x00238b30`, `0x0023963c`, `0x0023abd4`, `0x0023c4c4`, `0x00243234`, `0x002a0de8`, `0x002c1abc`, `0x002c1d3c`, `0x002c31e8`, `0x002d65fc`, `0x002df484`).
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged and compiled bytes (`8,008` B vs `8,136` B for the 47 verified functions) are not claimed as byte-matching.
