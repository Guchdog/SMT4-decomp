# Contract: `Btl_StatusEffectCalc` (`0x0021C598`)

## 1. Identity, Address, and Binary Bounds

- **Symbol:** `smt4::battle::Btl_StatusEffectCalc` (misnomer from early symbol naming)
- **Address / Size:** `0x0021C598`, `5420` bytes (`0x152C` bytes, `[0x0021C598, 0x0021DAC4)`, `1355` ARM words)
- **Source:** `src/battle/battle_ailment.cpp` (currently `#if 0` speculative C++ draft + `__attribute__((naked))` ARM `.word` transcription)
- **Binary Verification:** The `1355` `.word` entries in `src/battle/battle_ailment.cpp` match `extracted/exefs/code.bin` at file offset `0x0011C598..0x0011DAC4` (`VA - 0x00100000`) byte-for-byte.
- **Why the `#if 0` draft is disabled:** The `#if 0` draft in `src/battle/battle_ailment.cpp` (`lines 10-34`) is an unrelated placeholder ("Status Ailment Affliction & Recovery Engine" decrementing `remaining_turns` and setting `ailment_mask`). The actual `0x0021C598` function has nothing to do with status ailments: it is a **3D quad / oriented-box geometry & plane-equation slot builder** for script/UI/battle effect regions.

---

## 2. ABI, Arguments, and Return Value

- **Effective Signature:**
  ```cpp
  s32 Btl_StatusEffectCalc(void* work_plus_5c);
  // Existing 3-arg declaration in include/battle/battle_ailment.h:
  // s32 Btl_StatusEffectCalc(StatusAilmentWork* work, u32 incoming_ailment, u32 luck_stat);
  ```
- **Core Registers:**
  - `r0`: Pointer to `work + 0x5C` (inside a `0x8C`-byte `WorkRecord` at `0x004AFD64 + 0x8C * index`).
  - `r1`, `r2`, `r3`: **Not read.** Overwritten at `0x0021C5A4..0x0021C5AC` (`ldr r1, ...`, `ldr r3, ...`, `ldr r2, ...`) before any read. Caller `0x00263ee4` passes `work+0x08` and `work+0x24` in `r1, r2` for register-image fidelity; caller `0x0024f460` only sets `r0 = fp + 0x5c`.
- **VFP Registers:** No VFP arguments are read. `d8..d15` (`s16..s31`) are saved in the prologue (`vpush {d8-d15}`) and restored in the epilogue (`vpop {d8-d15}`).
- **Return Value (`r0`):** `s32` — the pre-increment slot index `*(u32*)0x00447A28`.
  - Epilogue (`0x0021DAA8..0x0021DAC0`): reads `*(u32*)0x00447A28`, increments it by `1`, stores it back to `0x00447A28`, and returns `new_count - 1` (the allocated slot index).

---

## 3. Global State & Callees / Callers

### Globals Touched
| Address | Role | Access |
|---|---|---|
| `0x00447A28` | Slot count / next free slot index (`kEffectTable[0]`) | Read at entry (`r4`), incremented by `1` at epilogue |
| `0x004A0FE4` | `void*[160]` pointer table (`0x280` bytes immediately before `0x004A1264`) | Writes `table[slot_idx] = r0` (`0x0021C5D4`) |
| `0x004A1264` | `SlotRecord[...]` array, stride `0x178` (`376` bytes = `47 * 8`) | Writes geometry, normals, plane `d`s, centroids, and orientation tag |
| `0x00407FC0` | 256-entry interpolated `sin`/`cos` LUT (`16` bytes/entry) | Read-only angle lookup (angle scaled by `256.0f / 360.0f = 0x3F360B61`, wrapped mod `65536.0f`) |

### Direct Callers in `code.bin`
1. `0x0024F52C` inside `script_vm_func_0024f460` (`0x0024F460`, 396 B, `src/engine/leaf_batch41_c.cpp`) — 6-float `WorkRecord` setup.
2. `0x00263FB8` inside `script_vm_func_00263ee4` (`0x00263EE4`, 408 B, `src/engine/leaf_batch41_c.cpp`) — 7-float `WorkRecord` setup.

### Direct Callees
1. `0x002AD6D8` (`battle_func_002ad6d8`, 60 B, `src/engine/leaf_batch11_b.cpp`):
   `void battle_func_002ad6d8(f32* out_vec3, const f32* mat3x4, const f32* in_vec3)` — transforms `in_vec3` by a 3x4 row-major matrix.
2. `0x0024F5EC` (`func_0024f5ec`, 248 B, `src/engine/leaf_batch40_b.cpp`):
   `void func_0024f5ec(f32* out_nx, f32* out_ny, f32* out_nz, f32* out_d, f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz, f32 cx, f32 cy, f32 cz)` — computes normalized plane `(nx, ny, nz, d)` from 3 points `(A, B, C)` via `(B - A) x (C - B)`, clamping `|n_i| < 1e-4f` to `0.0f` and `d = -(n . C)`.

---

## 4. Input & Output Struct Effects

### Input Indirection from `r0` (`work + 0x5C`)
- `pos_data = *(f32**)(r0 + 0x0C)` -> `work + 0x44`:
  - `pos_data[0..2]` (`+0x44..+0x4C`): world position `(px, py, pz)`
  - `pos_data[4]` (`+0x54`): Z-axis rotation in degrees (`rot_z_deg`, `s6` in `0x00263ee4`)
- `shape_ptr = *(u32**)(*(u32*)(r0 + 0x14) + 0x1C)` -> `*(work + 0x40)` -> `work + 0x08`:
  - `shape_type = shape_ptr[0]` (`work + 0x08`): `1` = Quad, `2` = Oriented Box, any other value = no-op (only records `0x004A0FE4[slot_idx] = r0` and increments `0x00447A28`).
  - `height = *(f32*)(shape_ptr + 1)` (`work + 0x0C`)
  - `width = *(f32*)(shape_ptr + 2)` (`work + 0x10`)
  - `depth = *(f32*)(shape_ptr + 3)` (`work + 0x14`, read only when `shape_type == 2`)

### Common Processing (`shape_type == 1` or `2`)
1. Builds a 3x4 rotation matrix `R_z(rot_z_deg)` (with `rot_x = 0`, `rot_y = 0`, zero translation) using the `0x00407FC0` LUT (`angle * 0.71111113f` wrapped mod `65536.0f`).
2. Transforms local vertices via `0x002AD6D8`, adds `(px, py, pz)`, and stores them at `slot + 0x00..`.
3. Stores `pos` at `slot + 0x60..+0x6B` (written at `0x0021C9BC` in `type == 1`, and at `0x0021DAA4` in `type == 2`).
4. Transforms `(0, 0, 1)` by `R_z` into `slot + 0x6C..+0x77` (forward vector).
5. Stores `rot_z_deg` at `slot + 0x78`.

### `shape_type == 1` (4-Vertex Quad + Optional Side Walls, `0x0021C604..0x0021D258`)
- Local corners:
  - `v0 = (-0.5*width, height, 0)`, `v1 = (+0.5*width, height, 0)`, `v2 = (-0.5*width, 0, 0)`, `v3 = (+0.5*width, 0, 0)` -> stored at `slot + 0x00..+0x2F`.
- Face 0 plane from `(v0, v1, v2)` via `0x0024F5EC` (normal **not** negated):
  - Normal `n0` at `slot + 0x7C..+0x84`, `d0 = dot(n0, v0)` at `slot + 0xC4`, quad centroid `(v0+v1+v2+v3)*0.25f` at `slot + 0xDC..+0xE4`.
- Dominant-axis check on `(|n0.x|, |n0.y|, |n0.z|)`:
  - `|n0.y| > |n0.x| && |n0.y| > |n0.z|`: sets `*(u16*)(slot + 0x174) = 0`, builds 4 side wall planes extruded by `+10.0f` along Y (`0x0021C9DC..0x0021CE00`), storing normals at `+0x88..+0xB7`, `d`s at `+0xC8..+0xD7`, edge midpoints at `+0xE8..+0x117`, flipping each wall normal if `dot(n_wall, v_opp) - d_wall < 0`.
  - Else if `|n0.x| > |n0.y| && |n0.x| > |n0.z|`: sets `*(u16*)(slot + 0x174) = 1` and returns immediately.
  - Else (`|n0.z|` largest or tied): sets `*(u16*)(slot + 0x174) = 2`, builds 4 side wall planes extruded by `+10.0f` along Z (`0x0021CE28..0x0021D258`) with the same inward-flip check.

### `shape_type == 2` (8-Vertex Oriented Box + 6 Inward Face Planes, `0x0021D260..0x0021DAA4`)
- Local corners: `x = ±0.5*width`, `y in {height, 0}`, `z = ±0.5*depth` -> 8 vertices `v0..v7` stored at `slot + 0x00..+0x5F`.
- Computes 6 face planes via `0x0024F5EC`, **negates** every face normal (`n = -n`, so all 6 normals point **inward**), computes `d_i = dot(n_i, v_face)` and 4-vertex face centroid:
  - Face 0 (`+0x7C`, `+0xC4`, `+0xDC`): `(v0, v1, v2)`, centroid `{v0,v1,v2,v3}`
  - Face 1 (`+0x88`, `+0xC8`, `+0xE8`): `(v1, v0, v5)`, centroid `{v0,v1,v4,v5}`
  - Face 2 (`+0x94`, `+0xCC`, `+0xF4`): `(v0, v2, v4)`, centroid `{v0,v2,v4,v6}`
  - Face 3 (`+0xA0`, `+0xD0`, `+0x100`): `(v3, v1, v7)`, centroid `{v1,v3,v5,v7}`
  - Face 4 (`+0xAC`, `+0xD4`, `+0x10C`): `(v2, v3, v6)`, centroid `{v2,v3,v6,v7}`
  - Face 5 (`+0xB8`, `+0xD8`, `+0x118`): `(v6, v7, v4)`, centroid `{v4,v5,v6,v7}`

---

## 5. Readiness for C++ Implementation

- **Ready for semantic C++ reconstruction.** All branches, constants (`0x00407FC0` LUT, `0.71111113f`, `65536.0f`, `10.0f`, `0.5f`, `0.25f`), callees (`0x002AD6D8`, `0x0024F5EC`), and struct writes are completely recovered with zero unresolved calls.
- **Note for implementer/integrator:** Keep the 3-argument signature `Btl_StatusEffectCalc(StatusAilmentWork*, u32, u32)` (ignoring the unused 2nd/3rd args) or update callers `script_vm_func_00263ee4` / `script_vm_func_0024f460` together if changing the signature. Validate with differential tests covering `shape_type == 0/1/2` (and all 3 dominant-axis sub-branches of `shape_type == 1`).
