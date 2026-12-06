# H18 `engine_func_002e4b10` (`0x002E4B10`) Candidate Report

## Summary

- **Symbol**: `engine_func_002e4b10`
- **Address Range**: `0x002E4B10..0x002E5B24` (4116 B)
- **`.rodata` Table Entry**: `0x0047361C` -> `0x002E4B10`
- **Candidate File**: `experiments/semantic_equivalence/h18_002e4b10_candidate.cpp`
- **Compiled Size**: 4072 B (ARMv6K hardfp, zero external relocations)
- **Differential Runner**: `tools/h18_002e4b10_experiment.py`
- **Tests**: `tests/test_h18_002e4b10_experiment.py`

## Contract & Corrections Over `#if 0` Draft

Differential testing against the pinned `extracted/exefs/code.bin` bytes (`SHA-256: 21269e9941894f03d262f4532268377855d517e947595aefe21d66e9de690a4a`) uncovered several divergences in the `#if 0` draft in `src/engine/asd_runtime.cpp` that are corrected in `h18_002e4b10_candidate.cpp`:

1. **Expiration state (`0x002E4CA0..0x002E4CAC`)**: `field_20 != 0` sets `instance->life = -2` (`mvnne r0, #1`) and `field_20 == 0` sets `instance->life = -1` (`mvneq r0, #0`), whereas the draft had `-1` / `0`.
2. **Spawn basis & anchor computation (`0x002E53CC..0x002E5718`)**: Computes `(delta x g_TrailScratchA) x delta` (unnormalized), transforms `rs.scratch * radial` and `rs.scratch * life_scale` by the 4x3 scene matrix `rs.matrix`, and stores `part->anchor[0..2]` and `part->anchor[3..5]`.
3. **Mode 2 angle scale (`0x002E578C..0x002E5790`)**: Sets `part->angle_offset = 0.0f` and `part->angle_scale = 1.0f` (`s26`), not `0.0f`.
4. **Spawn interpolate path (`0x002E5814..0x002E5A80`)**: Calls `ui_func_002c6c10(rand_u32(0), source->field_b8)` (`__aeabi_uidivmod`) and reads the remainder in `r1`, evaluates cubic `bezier3(p0, anchor[0..2], anchor[3..5], p3, t)`, and applies `build_rot_matrix(delta, b)` + `transform3x4` into `rs.color`/`rs.vector`.
5. **Matrix multiply (`0x002E4FE0..0x002E5018`, `0x002E5538..0x002E55A0`, `0x002E59F0..0x002E5A50`)**: Multiplies `in[0..2]` against the first 3 columns of `rs.matrix` (`transform3x4`).

## Validation Results

- **12/12 differential cases passed** across early return (`field_b8 == 0`), live path (`b == 0` and `b != 0`), monotonic progress clamp, expiration (`field_20 == 0`), `-2` skip, spawn `frame == 0` skip, `field_9c` modes `0/1/2`, `interpolate == true`, and multi-instance mixed states (`count = 3`).
- **ABI preservation**: `r4..r11`, `d8..d15`, and `sp` preserved in all 12 cases.
- **Negative controls**: 2/2 compiled mutants detected (`mutant_wrong_mode2_angle_scale` at `spawn_mode2_zero_angles`, `mutant_wrong_time_scale` at `spawn_interpolate_full`).
