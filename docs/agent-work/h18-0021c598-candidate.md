# Candidate Report: `0x0021C598` (`Btl_StatusEffectCalc`)

## Summary

- **Target:** `0x0021C598` (`5420` bytes in `extracted/exefs/code.bin` at `[0x0011C598, 0x0011DAC4)`)
- **Candidate C++:** `experiments/semantic_equivalence/h18_0021c598_candidate.cpp` (`h18_0021c598_candidate`, compiled `.text` size: `4568` bytes under Clang ARMv6K `-O2`)
- **Differential Runner:** `tools/h18_0021c598_experiment.py`
- **Tests:** `tests/test_h18_0021c598_experiment.py` (`2 passed in 3.83s`)

## Implemented Contract & Disassembly-Verified Details

1. **Slot Allocation & Globals:**
   - Reads `slot_idx = *(volatile u32*)0x00447A28`, stores `work_plus_5c` into `((void**)0x004A0FE4)[slot_idx]`, populates `((SlotRecord*)0x004A1264)[slot_idx]` (`0x178` bytes), increments `*(volatile u32*)0x00447A28` by `1`, and returns `slot_idx`.
2. **Rotation & LUT (`0x00407FC0`):**
   - Scales `pos_data->rot_deg` by `0.71111113f` (`256.0f / 360.0f`), wraps `|scaled|` modulo `65536.0f`, interpolates `(sin, cos)` from the 256-entry `0x00407FC0` LUT (negating `sin` when `scaled < 0.0f`), and builds a 3x4 Y-axis rotation matrix `R_y(rot_deg)`.
3. **`shape_type == 1` (Quad + Extruded Side Walls):**
   - Transforms 4 corners `(-w/2, h, 0), (+w/2, h, 0), (-w/2, 0, 0), (+w/2, 0, 0)` via `0x002AD6D8`, shifts by `pos`, writes `forward = R_y * (0, 0, 1)`, `rot_deg`, and `pos`.
   - Computes face 0 plane `(v0, v1, v2)` via `0x0024F5EC` with `plane_d[0] = dot(n0, v0)` and `centroids[0] = (v0 + v1 + v2 + v3) * 0.25f`.
   - Dominant-axis dispatch on `(|n0.x|, |n0.y|, |n0.z|)`:
     - `|n0.x|` strictly largest: `quad_tag = 0`, projects onto YZ (`x = 0`) and extrudes `+10.0f` along X for edges `(v0,v1), (v0,v2), (v1,v3), (v3,v2)`, flipping wall normals if `dot(n_wall, interior) - d_wall < 0`.
     - `|n0.y|` strictly largest: `quad_tag = 1`, returns without building side walls (note: unreachable under pure `R_y` with `v0.y == v1.y == height`).
     - Otherwise (`|n0.z|` largest or tied): `quad_tag = 2`, projects onto XY (`z = 0`) and extrudes `+10.0f` along Z for the same 4 edges.
4. **`shape_type == 2` (8-Vertex Box + 6 Inward Face Planes):**
   - Transforms 8 corners `(±w/2, {h, 0}, ±d/2)` via `0x002AD6D8`, shifts by `pos`, and computes 6 negated (inward) face planes via `0x0024F5EC` with `plane_d[i] = dot(n_i, a_i)` and 4-vertex face centroids.
5. **Default / Other `shape_type`:**
   - Only writes `0x004A0FE4[slot_idx] = work_plus_5c`, increments `0x00447A28`, and returns `slot_idx`.

## Verification

- **Unicorn ARMv6K Differential (`python tools/h18_0021c598_experiment.py --overwrite`):**
  - `10/10` cases passed (`quad_z_dominant_zero_deg`, `quad_z_dominant_40deg`, `quad_x_dominant_90deg`, `quad_x_dominant_neg90deg`, `quad_wrap_angle_450deg`, `box_zero_deg`, `box_37_5deg`, `box_neg_120deg`, `default_shape_0`, `default_shape_3`).
  - `max_float_err = 0.0` across all 10 cases.
  - ABI preservation verified on both original and candidate: `sp_restored`, `callee_saved_restored` (`r4..r11`), and `vfp_callee_saved_restored` (`d8..d15`).
  - Callees `0x002AD6D8` and `0x0024F5EC` stubbed at their pinned addresses with matching call counts (`5/5` for `shape_type==1`, `9/6` for `shape_type==2`, `0/0` for `default`).
- **Compiled Mutant Negative Controls:**
  - `H18_MUTANT_NO_NEGATE_BOX`: detected (`3` box cases failed).
  - `H18_MUTANT_SWAP_DOMINANT_TAG`: detected (`3` X-dominant quad cases failed).
- **Pytest (`python -m pytest tests/test_h18_0021c598_experiment.py -v`):**
  - `2 passed in 3.83s`.
