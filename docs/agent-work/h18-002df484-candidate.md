# `ui_func_002df484` (`0x002df484`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002df484..0x002df524` (`160` bytes: `156` B ARM code at `0x002df484..0x002df51c` + `4` B literal pool `0x004474F0` at `0x002df520`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002df484*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch31_c.cpp`).

## ABI & Signature
```cpp
extern "C" void h18_002df484_candidate();
```
- AAPCS ARM; takes no arguments, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `TransformBlock` (`0x18` B), `UiWork` (`+0x034 block_a`, `+0x04C block_b`, `+0x2B0 flag_2b0`, `+0x2B4 handle_2b4`), and `UiMgr` (`+0x04 work`).

## Semantics
1. Reads `mgr = (const UiMgr*)0x004474F0` and queries `0x002AE18C(tmp, mgr->work->handle_2b4)` into a `0x48`-byte stack buffer.
2. Copies the 6-float (`0x18`-byte) `TransformBlock` at `tmp+0x00..0x17` to both `mgr->work->block_a` (`+0x034`) and `mgr->work->block_b` (`+0x04C`).
3. Calls `0x0029C56C(work->handle_2b4, 0)` and `0x002637B4(mgr->work->handle_2b4)`.
4. Clears `work->handle_2b4 = 0` and `work->flag_2b0 = 0`, then calls `0x00276CAC(work)`.

## Validation Results
- **Candidate compiled size**: `152` bytes (`.rodata`: `0` bytes; smaller than original `160` B including literal pool)
- **Candidate SHA-256**: `06383bfb79ea5f152aefe9b7193200e58d8d5819cc034afd8cc45e57fee28104`
- **Differential runner**: `python tools/h18_002df484_experiment.py --output build/agent-work/h18-002df484/self --overwrite` -> `passed: true` (`8/8` cases: `2` targeted + `6` randomized; all `abi_ok`, `parity_ok`, full `0x2C0`-byte `UiWork` SHA-256 & 4-call trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002df484_experiment.py` -> `3 passed in 5.08s` (`8/8` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `skip_block_a_copy` (omits `work->block_a = *src;`)
2. `skip_block_b_copy` (omits `work->block_b = *src;`)
3. `wrong_reset_mode` (`0u` -> `1u` in `0x0029C56C` call)
4. `skip_clear_handle` (omits `work->handle_2b4 = 0u;`)
5. `skip_clear_flag_2b0` (omits `work->flag_2b0 = 0u;`)

## Limitations
- All 4 direct callees (`0x002AE18C`, `0x0029C56C`, `0x002637B4`, `0x00276CAC`) are stubbed with deterministic output and full argument tracing.
- Null `mgr->work` pointer is unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
