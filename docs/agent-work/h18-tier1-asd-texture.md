# H18 Tier 1 Batch P: `src/engine/asd_texture.cpp`

## Summary

- **Batch**: `h18_tier1_asd_texture`
- **Source module**: `src/engine/asd_texture.cpp` (`10` `non_matching` functions, `4,804` B total)
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_asd_texture.cpp`](../../experiments/semantic_equivalence/h18_tier1_asd_texture.cpp)
- **Differential runner**: [`tools/h18_tier1_asd_texture_experiment.py`](../../tools/h18_tier1_asd_texture_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_asd_texture_experiment.py`](../../tests/test_h18_tier1_asd_texture_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-asd-texture/self/report.json`

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `6c15857bb44432c5e55418e033f8c6ba494a135d08502a19d08d880132e274f9` |
| Compiled object SHA-256 | `d44ee81cb5a2d0ae51298be5d7b7ca01114015332f464f09f156814a22c37018` |
| Compiled `.text` SHA-256 | `c6300e486a015e36d87136ee1afb27d795d4cee8cc5209e77ee4bf5a1e216bf8` |
| Total `.text` / `.rodata` | `3,636` B / `94` B (`10` symbols, `27` stubs, `1` Thumb stub `AsdString_Char` `0x0010024C`) |
| Verified functions original bytes (`5` funcs) | `1,612` B |
| Verified functions compiled ARMv6K bytes (`5` funcs) | `1,028` B |

## Validation results

- **Differential pass**: `5` / `10` passed (`AsdPrim_func_001042c8`, `AsdTMSpr_func_00144fbc`, `AsdTexTGA_func_00257e6c`, `AsdTexture_func_002bd730`, `AsdMemory_func_002c23f8`), `5` honestly deferred
- **Differential cases**: `40` total (`4` cases per function with `seed=18`)
- **ABI checks**: `sp`, callee-saved GPRs (`r4–r11`), and VFP callee-saved regs (`d8–d11`) verified on every passing function
- **Global mapped to pinned `code.bin` VA**: `g_AsdPrimState` (`0x004DAEC0`)
- **Pytest**: `3 passed in 36.38s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_asd_texture_experiment.py`)

## Negative controls

All `5` / `5` executable mutants were detected against the pinned original:

| Mutant | Target | Detected |
| --- | --- | --- |
| `wrong_asdprim_loop_count` | `AsdPrim_func_001042c8` | `true` |
| `wrong_asdtmspr_early_return` | `AsdTMSpr_func_00144fbc` | `true` |
| `mutate_AsdPrim_func_001042c8_2_to_3` | `AsdPrim_func_001042c8` | `true` |
| `mutate_AsdTexTGA_func_00257e6c_0x12_to_0x13` | `AsdTexTGA_func_00257e6c` | `true` |
| `mutate_AsdMemory_func_002c23f8_0x100_to_0x101` | `AsdMemory_func_002c23f8` | `true` |

## Limitations and notable diffs (deferred `5` / `10`)

- `AsdTexTMX_func_0019fb58` (`0x0019fb58`, `756` B): under synthetic seeding, `orig` calls `AsdMem_Free(128)` whereas `cand` calls `AsdMem_Free(0)` — warrants review against original TMX palette-expansion path.
- `AsdTexture_func_002bd940` (`0x002bd940`, `172` B): `cand` writes `1` to allocated offset `+0` (`0x20070000`) whereas `orig` leaves the seeded pattern word `0xC49F7A56` (`24` writes total in both) — warrants field-offset/store review.
- `AsdPrimRenderData_func_00346db0` (`0x00346db0`, `992` B): write-count diff (`3,312` orig vs `6,632` cand) under synthetic seeding.
- `AsdTMTexTable_func_002c4e28` (`0x002c4e28`, `620` B) and `AsdTMTexTable_func_002c5b04` (`0x002c5b04`, `652` B): `UC_ERR_READ_UNMAPPED` under generic seeding (`g_AsdTMTexTable` path struct not yet seeded).
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged and compiled bytes (`1,028` B vs `1,612` B for the 5 verified functions) are not claimed as byte-matching.
