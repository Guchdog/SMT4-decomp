# H18 Tier 1 Batch D: `leaf_batch20_b.cpp` (63 Pure-Leaf Functions)

## Scope & Ground Truth
- **Source reference**: `src/engine/leaf_batch20_b.cpp` (`63` `non_matching` pure-leaf functions, `1,824` B total in `config/functions.csv`; all 63 already readable C++, `0` `__attribute__((naked))`, `0` inline asm — the 37 naked entries noted in the scout are in the `matching` half of the file)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Batch TU**: `experiments/semantic_equivalence/h18_tier1_leaf_batch20_b.cpp` (compiled in a **single** ARMv6K Clang invocation with `extern "C"` linkage; `0` undefined symbols, `0` `.text` relocations, `0` B `.rodata`)
- **Runner**: `tools/h18_tier1_leaf_batch20_b_experiment.py` (unique `.text` offsets per function, non-uniform position-dependent memory seeding, `s0` VFP return-value parity for `float`-returning functions, `r0` parity for int/ptr functions, synthetic valid pointers for pointer args including `func_00229c68`'s double pointer)
- **Pytest**: `tests/test_h18_tier1_leaf_batch20_b_experiment.py`

## Validation Results
- **Covered / Passed**: **`63 / 63`** (`0` skipped)
- **Differential cases**: **`252 / 252`** (`4` cases per function across boundary/mixed integer args, VFP `s0` inputs, and non-uniform position-dependent memory fills; exact byte-write map + `r0`/`s0` return parity + callee-saved `r4..r11`, `d8..d11`, `sp` ABI checks)
- **Compiled size**: `1,808` B (`.rodata`: `0` B) vs `1,824` B original (`-16` B)
- **Batch SHA-256s**:
  - `source_sha256`: `faff428498374ebf15931cdc0ab754d60880e639323ea462b2e5738776d868e1`
  - `text_sha256`: `8b182e19ed84bfda2531bfd5e367cdce196e03465ff8888fe6eb17a85a6c5225`
- **Runner command**: `python tools/h18_tier1_leaf_batch20_b_experiment.py --output build/agent-work/h18-tier1-leaf-batch20-b/self --overwrite` -> `passed: true`
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch20_b_experiment.py` -> `3 passed in 7.65s`

## Negative Controls (`6 / 6` detected)
1. `flip_camp_bool` (`camp_func_002003f8`: `!= 0 ? 1 : 0` -> `0 : 1`)
2. `wrong_store_3` (`func_00200860`: `= 3` -> `= 4`)
3. `wrong_bound_0e` (`func_00200b1c`: `a0 >= 0x0e` -> `0x0f`)
4. `wrong_byte_off_25` (`camp_func_002013d4`: `[0x25]` -> `[0x26]`)
5. `wrong_script_off_10` (`script_vm_func_00201458`: `p + 0x10` -> `p + 0x14`)
6. `wrong_fallback_30` (`script_vm_func_0020fdc8`: `0x30` -> `0x31`)

## Limitations
- Global pointer slots in `0x00430000..0x004FFFFF` are seeded with valid synthetic buffers inside `0x20000000..0x20040000`, and pointer args point to synthetic buffers (`0x20050000` -> `0x20070000` for `func_00229c68`). Null pointer dereferences are unguarded matching the original binary.
- Standalone batch TU is not yet promoted in `config/functions.csv` or runtime-verified in Azahar.
