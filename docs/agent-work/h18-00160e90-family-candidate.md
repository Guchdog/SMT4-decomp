# H18 Candidate Report: `PlaneFilterImpl<stride>` Family (`0x00160E90`, `0x00164C08`, `0x00168980`)

## Target & Artifacts
- **Original functions** (`extracted/exefs/code.bin`, 3,776 bytes each, pure leaf):
  - `func_00160e90` (`0x00160E90..0x00161D50`, stride `0x400`)
  - `func_00164c08` (`0x00164C08..0x00165AC8`, stride `0x100`)
  - `func_00168980` (`0x00168980..0x00169840`, stride `0x200`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00160e90_family_candidate.cpp`
  - Shared `PlaneFilterImpl<u32 kPlaneStride>(PlaneFilterState* state)` template instantiated for `0x400u`, `0x100u`, and `0x200u`.
  - Exports `h18_00160e90_candidate`, `h18_00164c08_candidate`, and `h18_00168980_candidate` with `extern "C"` linkage.
- **Compiled ARMv6K size**: `18,092` bytes `.text` per symbol (`0` relocations, `0` `.rodata` dependencies).
- **Differential runner**: `tools/h18_00160e90_family_experiment.py`
- **Tests**: `tests/test_h18_00160e90_family_experiment.py`

## Semantics & Contract Notes
- Reads `PlaneFilterState` (`0x18` bytes): `data` (`+0x04`), `cols` (`+0x08`), `rows` (`+0x0C`), `threshold_a` (`+0x10`), `threshold_b` (`+0x14`); `+0x00` is unused.
- Replicates `threshold_a` and `threshold_b` across 4 byte lanes (`v | (v << 8)` then `| (<< 16)`).
- Processes 4 planes (`+0`, `+stride`, `+2*stride`, `+3*stride`) in 4-row strips (`rows -= 4` until `0`) and 8-byte column groups:
  - `cols == 0x20` takes the 3-group fast path (`+0x00`, `+0x08`, `+0x10`).
  - `cols > 0x20` multiples of 32 run 4-group `0x20`-byte chunks while `(counter -= 0x20) > 0`, then `counter += 0x18` single-group `0x08`-byte chunks while `(counter -= 0x08) > 0`.
- Each 8-byte group loads `[base + p*stride + 0x04..0x0B]` for `p in 0..3`, runs the ARMv6 SIMD transpose + edge-weighted blend (`uhadd8`, `uqsub8`, `uqadd8`, `uadd8`, `usub8`/`sel`), and writes 4 filtered bytes to `[base + p*stride + 0x06..0x09]`.
- **ABI observation**: The compiled C++ candidates strictly preserve `r4..r11`, `d8..d15`, and `sp`. The original `code.bin` assembly routines only push `{r0, lr}` and clobber `r4..r11` (relying on callers `0x001634CC`, `0x00167244`, `0x0016AFBC` to preserve them), while preserving `d8..d15` and `sp`.

## Validation Results
- `python tools/h18_00160e90_family_experiment.py --overwrite`: **passed** (`9/9` scenarios per variant = `27/27` total across `cols32_rows4_gradient`, `cols32_rows8_edges`, `cols64_rows4_multi_group`, `cols96_rows8_multi_strip`, `cols32_rows4_thresholds_zero`, `cols64_rows4_thresholds_max`, and 3 randomized cases per variant; `100%` plane buffer parity, guard-band integrity, `PlaneFilterState` invariance, and `r4..r11`/`d8..d15`/`sp`/`pc` ABI preservation).
- **Negative controls (3/3 detected)**:
  - `wrong_stride_00160e90` (`PlaneFilterImpl<0x400u>` -> `PlaneFilterImpl<0x200u>`)
  - `wrong_cols32_fast_path` (`if (cols == 0x20u)` -> `if (cols == 0x40u)`)
  - `wrong_threshold_replicate` (`value | (value << 8)` -> `value`)
- `python -m pytest -q tests/test_h18_00160e90_family_experiment.py`: **3 passed**.

## Limitations
- Assumes `cols` is a positive multiple of `32` (`>= 32`) and `rows` is a positive multiple of `4`, matching the original ARM loop termination conditions.
