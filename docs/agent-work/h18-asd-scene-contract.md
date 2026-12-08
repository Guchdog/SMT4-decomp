# H18 `src/engine/asd_scene.cpp` Naked-Function Reconstruction Contract

This document records the exact addresses, byte bounds, ABIs, arguments, return values, memory/struct effects, callers, callees, and C++ implementation readiness for the **9 remaining `__attribute__((naked))` functions** in `src/engine/asd_scene.cpp`, verified against `extracted/exefs/code.bin` (base `0x00100000`) and `config/functions.csv`.

> **Build ABI Note**: `CMakeLists.txt` compiles with `-mfloat-abi=hard` (`aapcs-vfp`). Any function whose original `code.bin` ABI passes or returns `f32` in integer registers / stack slots (`aapcs`) **must** be annotated with `__attribute__((pcs("aapcs")))` on both its declaration (`include/engine/asd_scene.h`) and definition (`src/engine/asd_scene.cpp`).

---

## Summary Table

| # | Function | Address Range | Size | `asd_scene.cpp` Line | ABI | Callers | Existing `#if 0` Draft | Readiness |
|---|---|---|---:|---:|---|---:|:---:|---|
| 1 | `AsdProcess_func_00102e80` | `0x00102e80 .. 0x00102f18` | 152 B | 744 | `aapcs` (no floats) | 1 | No | Ready |
| 2 | `AsdCamera_func_00105c50` | `0x00105c50 .. 0x00105da4` | 340 B | 151 | `aapcs` (no floats) | 1 | No | Ready (needs `0x002c5978` decl) |
| 3 | `AsdScene_func_0010bd34` | `0x0010bd34 .. 0x0010be60` | 300 B | 422 | `aapcs` (void) | 1 | No | Ready |
| 4 | `AsdScene_func_0010e5f0` | `0x0010e5f0 .. 0x0010e7cc` | 476 B | 479 | `aapcs` (void) | 1 | No | Ready |
| 5 | `AsdScene_func_001186b4` | `0x001186b4 .. 0x00118838` | 388 B | 560 | `aapcs` (no floats) | 1 | No | Ready |
| 6 | `AsdScene_func_00118c7c` | `0x00118c7c .. 0x00118e3c` | 448 B | 628 | `aapcs` (no floats) | 1 | No | Ready |
| 7 | `Task_func_002861f8` | `0x002861f8 .. 0x002863f4` | 508 B | 1066 | **`pcs("aapcs")`** (soft-FP `f32` args) | 8 | Yes (L980-1060) | Ready (must add `pcs("aapcs")` + `0x002c3b48` decl) |
| 8 | `AsdSequence_func_002c59b8` | `0x002c59b8 .. 0x002c5a6c` | 180 B | 925 | `aapcs` (no floats) | 54 | No | Ready |
| 9 | `AsdCamera_func_00310124` | `0x00310124 .. 0x00310448` | 804 B | 352 | `aapcs` (no floats) | 2 | Yes (L218-347) | Ready |

---

## 1. `AsdProcess_func_00102e80`

- **Address / Bounds**: `0x00102e80 .. 0x00102f18` (152 bytes; 38 words; `functions.csv` line 41)
- **Source**: `src/engine/asd_scene.cpp:744` (original TU: `AsdProcess.cpp`, line `0x6b7`)
- **Signature / ABI**: `void* AsdProcess_func_00102e80(u32 count)` — standard AAPCS (no float args/returns).
- **Arguments**:
  - `r0` (`u32 count`): number of hash/bucket slots to allocate.
- **Return Value**:
  - `r0` (`void*`): pointer to the allocated `count * 8` byte bucket array (`g_AsdProcessPool.buckets`).
- **Callers (1)**:
  - `crt_func_00101308+0x2f4` (`0x001015fc`)
- **Callees**:
  - `0x002c4450` (`camp_func_002c4450` / `AsdMem_FillBytes(void* dst, u32 size, u8 val)`)
  - `0x002c4b84` (`AsdMem_Alloc(0x100, 0x100, 0, count * 8, 1)`)
- **Memory / Struct Effects**:
  - Fills `g_AsdProcessPool.id_table` (`0x004e3d0c`, 0x200 bytes) with `0x01`.
  - Sets `g_AsdProcessPool.bucket_count = count` (`0x004e3cf4 + 0x04`).
  - Allocates `count * 8` bytes via `AsdMem_Alloc`, stores at `g_AsdProcessPool.buckets` (`+0x00`), and sets `g_AsdProcessPool.next_id = 1` (`+0x14`).
- **Readiness**: Ready for direct C++ conversion. Unused diagnostic literals (`AsdProcess.cpp` / `0x6b7`) are overwritten before `AsdMem_Alloc` and can be omitted. Need `AsdMem_FillBytes` (`0x002c4450`) extern declaration.

---

## 2. `AsdCamera_func_00105c50`

- **Address / Bounds**: `0x00105c50 .. 0x00105da4` (340 bytes; 85 words; `functions.csv` line 104)
- **Source**: `src/engine/asd_scene.cpp:151` (original TU: `AsdCamera.cpp`, line `0x27b`)
- **Signature / ABI**: `void* AsdCamera_func_00105c50(void* arg0)` — standard AAPCS (no float args/returns on this function; internal `AsdCamera_SetPerspective` call uses `aapcs-vfp`).
- **Arguments**:
  - `r0` (`void* arg0`): bucket/owner argument forwarded as `r1` to `0x002c5978` (`crt_func_00101308` passes `3`).
- **Return Value**:
  - `r0` (`void*`): `CamManagerProc` process handle returned by `0x002c5978` (also stored in `g_AsdCameraManager.proc`).
- **Callers (1)**:
  - `crt_func_00101308+0x7c8` (`0x00101ad0`)
- **Callees**:
  - `0x002c4b84` (`AsdMem_Alloc(0x100, 0x100, 0, 0xA98, 1)`)
  - `0x002c4b30` (`AsdMem_Zero(cam, 0xA98)`)
  - `0x002c2210` (`AsdCamera_InitProjection(proj, 1)`)
  - `0x002c20a8` (`AsdCamera_LookAt(proj, g_AsdCameraDefaults.eye, g_AsdCameraDefaults.target, g_AsdCameraDefaults.up)`)
  - `0x002c1ffc` (`AsdCamera_SetPerspective(proj, 1, 30.0f, 20.0f, 25600.0f, aspect)` — `aapcs-vfp` hard-FP)
  - `0x002c5978` (`engine_func_002c5978`: wrapper around `AsdProcess_func_00118488`, takes `("CamManagerProc", arg0, 0, 0, 0x0010e508, 0x0010e9cc, cam)`)
- **Memory / Struct Effects**:
  - Allocates and zeroes `AsdCamera` (`0xA98` bytes), stores in `g_AsdCameraManager.camera` (`0x0044ea58 + 0x04`).
  - Initializes `cam->projection_data[0]` (`+0x88`) with aspect `1.6666666f` (`0x3fd55555`) and `cam->projection_data[1]` (`+0x590`) with aspect `1.3333334f` (`0x3faaaaab`); stores both pointers at `cam->projections[0..1]` (`+0x80`, `+0x84`).
  - Creates `"CamManagerProc"` process and stores its handle in `g_AsdCameraManager.proc` (`0x0044ea58 + 0x00`).
- **Readiness**: Ready for C++ conversion. Needs an `extern "C"` declaration for `0x002c5978` (`AsdProcess_CreateSimple` or `engine_func_002c5978`) and references to `0x0010e508` / `0x0010e9cc` (either declared functions or address constants).

---

## 3. `AsdScene_func_0010bd34`

- **Address / Bounds**: `0x0010bd34 .. 0x0010be60` (300 bytes; 75 words; `functions.csv` line 214)
- **Source**: `src/engine/asd_scene.cpp:422` (original TU: `AsdScene.cpp`, line `0x5c5`)
- **Signature / ABI**: `void AsdScene_func_0010bd34()` — standard AAPCS.
- **Arguments / Return Value**: None (`void`).
- **Callers (1)**:
  - `engine_func_001051f8+0x30` (`0x00105228`)
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1)`)
  - `0x002c31bc` (`AsdRes_GetContext()`)
  - `0x001203d8` (`AsdScene_CreateFogObject(&desc, ctx)`)
- **Memory / Struct Effects**:
  - Loops `i = 0, 1`:
    - Allocates 0x10-byte `AsdSceneFog`, zeroes all 4 words (`field_00`..`params`, clearing bytes 0..1).
    - Builds `AsdSceneCreateDesc{1, 1, 0, 0, 1}` on stack, calls `AsdScene_CreateFogObject`, stores `fog->object` (`+0x04`) and `fog->data = obj->data` (`+0x08`).
    - Writes `data + 0xB4..+0xC0`: `{0.3f, 0.3f, 0.5f, 1.0f}`.
    - Resolves relative pointer `data + 0xC8` into `fog->params` (`+0x0C`).
    - Writes `params`: `kind = 3` (`+0x00`), `near_distance = 100.0f` (`+0x04`), `far_distance = 5000.0f` (`+0x08`), `density = 10.0f` (`+0x0C`).
    - Stores `g_AsdScene.fogs[i] = fog` (`0x00464c00 + 0x04`).
- **Readiness**: Ready for direct C++ conversion using existing `AsdSceneFog`, `AsdSceneFogData`, `AsdSceneFogParams`, `MakeSceneCreateDesc()`, and `AsdRelPtr()` in `asd_scene.h`/`asd_scene.cpp`.

---

## 4. `AsdScene_func_0010e5f0`

- **Address / Bounds**: `0x0010e5f0 .. 0x0010e7cc` (476 bytes; 119 words; `functions.csv` line 252)
- **Source**: `src/engine/asd_scene.cpp:479` (original TU: `AsdScene.cpp`, line `0x321`)
- **Signature / ABI**: `void AsdScene_func_0010e5f0()` — standard AAPCS.
- **Arguments / Return Value**: None (`void`).
- **Callers (1)**:
  - `engine_func_001051f8+0x2c` (`0x00105224`)
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1)`)
  - `0x002c31bc` (`AsdRes_GetContext()`)
  - `0x0011d8e4` (`AsdScene_CreateNodeObject(&desc, ctx)`)
  - `0x002c2be8` (`AsdRes_BuildKey(void*)`)
  - `0x0011ff20` (`AsdScene_CreateEffectObject(&desc, ctx)`)
  - `0x001186b4` (`AsdScene_func_001186b4()`)
  - `0x00118c7c` (`AsdScene_func_00118c7c()`)
- **Memory / Struct Effects**:
  - Loops `i = 0, 1`:
    - **Node**: allocates `AsdSceneObject` (`0x0C` B, `index = -1`), creates node object, sets `data + 0xB8..+0xC4` = `{0.2f, 0.2f, 0.2f, 1.0f}`, `data->key = AsdRes_BuildKey(data + 0xB8)`, stores in `g_AsdScene.slot->nodes[i]`.
    - **Effect**: allocates `AsdSceneObject` (`0x0C` B, `index = -1`), creates effect object, sets `data + 0xC8..+0xD4` = `{0.9f, 0.9f, 1.0f, 1.0f}`, `data + 0xB8..+0xC4` = `{0.1f, 0.0f, 0.0f, 1.0f}`, `data + 0xD8..+0xE4` = `{0.0f, 1.0f, 0.0f, 0.5f}`, stores in `g_AsdScene.slot->effects[i]`.
    - **Light**: calls `AsdScene_func_001186b4()`, stores in `g_AsdScene.slot->lights[i]`.
    - **Environment**: calls `AsdScene_func_00118c7c()`, stores in `g_AsdScene.slot->environments[i]`.
- **Readiness**: Ready for direct C++ conversion using existing `AsdSceneObject`, `AsdSceneNodeData`, `AsdSceneEffectData`, and `g_AsdScene.slot`.

---

## 5. `AsdScene_func_001186b4`

- **Address / Bounds**: `0x001186b4 .. 0x00118838` (388 bytes; 97 words; `functions.csv` line 370)
- **Source**: `src/engine/asd_scene.cpp:560` (original TU: `AsdScene.cpp`, line `0x3d0`)
- **Signature / ABI**: `void* AsdScene_func_001186b4()` — standard AAPCS.
- **Arguments**: None.
- **Return Value**: `r0` (`void*` / `AsdSceneObject*`): allocated `0x0C`-byte light record.
- **Callers (1)**:
  - `AsdScene_func_0010e5f0+0x184` (`0x0010e774`)
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1)`)
  - `0x002c31bc` (`AsdRes_GetContext()`)
  - `0x0012aaf4` (`AsdScene_CreateLightObject(&desc, ctx)`)
- **Memory / Struct Effects**:
  - Allocates `AsdSceneObject` (`0x0C` B, `index = -1`, `object = nullptr`, `data = nullptr`).
  - Creates light object via `AsdScene_CreateLightObject(&desc, ctx)`, stores `object` and `data`.
  - Populates `AsdSceneLightData`:
    - `kind` (`+0xB8`) = `2`
    - `field_48..+0x50` = `{0.0f, 15.0f, 5.0f}`
    - `color_r..color_a` (`+0xBC..+0xC8`) = `{0.2f, 0.2f, 0.2f, 1.0f}`
    - `field_cc..+0xD8` = `{1.0f, 1.0f, 1.0f, 1.0f}`
    - `field_e8..+0xF0` = `{0.01f, 0.001f, 0.0001f}`
    - `field_f4..+0xFC` = `{1.0f, 1.0f, 1.5707964f}` (`pi/2`, `0x3fc90fdb`)
    - `field_dc..+0xE4` = `{0.0f, 0.0f, -1.0f}`
- **Readiness**: Ready for direct C++ conversion using `AsdSceneObject` and `AsdSceneLightData`.

---

## 6. `AsdScene_func_00118c7c`

- **Address / Bounds**: `0x00118c7c .. 0x00118e3c` (448 bytes; 112 words; `functions.csv` line 375)
- **Source**: `src/engine/asd_scene.cpp:628` (original TU: `AsdScene.cpp`, line `0x4bf`)
- **Signature / ABI**: `void* AsdScene_func_00118c7c()` — standard AAPCS.
- **Arguments**: None.
- **Return Value**: `r0` (`void*` / `AsdSceneObject*`): allocated `0x0C`-byte environment-light record.
- **Callers (1)**:
  - `AsdScene_func_0010e5f0+0x194` (`0x0010e784`)
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1)`)
  - `0x002c31bc` (`AsdRes_GetContext()`)
  - `0x0012b3b0` (`AsdScene_CreateEnvObject(&desc, ctx)`)
  - `0x002c2be8` (`AsdRes_BuildKey(void*)`, called 4 times)
- **Memory / Struct Effects**:
  - Allocates `AsdSceneObject` (`0x0C` B, `index = -1`, `object = nullptr`, `data = nullptr`).
  - Creates env object via `AsdScene_CreateEnvObject(&desc, ctx)`, stores `object` and `data`.
  - Populates `AsdSceneEnvData`:
    - `kind` (`+0xB8`) = `0`
    - `field_10c..+0x114` = `{-0.40824828f, -0.81649655f, -0.40824828f}` (`0xbed105eb`, `0xbf5105eb`, `0xbed105eb`)
    - `color` (`+0xBC..+0xC8`) = `{0.2f, 0.2f, 0.2f, 1.0f}`, `field_fc` = `AsdRes_BuildKey(+0xBC)`
    - `field_cc..+0xD8` = `{1.0f, 1.0f, 1.0f, 1.0f}`, `field_100` = `AsdRes_BuildKey(+0xCC)`
    - `field_dc..+0xE8` = `{0.8f, 0.8f, 0.8f, 1.0f}`, `field_104` = `AsdRes_BuildKey(+0xDC)`
    - `field_ec..+0xF8` = `{0.8f, 0.8f, 0.8f, 1.0f}`, `field_108` = `AsdRes_BuildKey(+0xEC)`
- **Readiness**: Ready for direct C++ conversion using `AsdSceneObject` and `AsdSceneEnvData`.

---

## 7. `Task_func_002861f8`

- **Address / Bounds**: `0x002861f8 .. 0x002863f4` (508 bytes; 127 words; `functions.csv` line 4548)
- **Source**: `src/engine/asd_scene.cpp:1066` (with `#if 0` draft at lines 980-1060; original TU: `Task.c`, line `0x15a`)
- **Signature / ABI**:
  ```cpp
  __attribute__((pcs("aapcs"))) void* Task_func_002861f8(
      void* arg0, void* arg1, void* arg2, f32 arg3, f32 arg4,
      u32 payload_size, u32 type, u16 priority, u32 init_payload);
  ```
  **CRITICAL**: Must use `__attribute__((pcs("aapcs")))` in both `include/engine/asd_scene.h` and `src/engine/asd_scene.cpp`. The ROM pushes `r0..r3`, reads `arg3` via `vldr s0, [sp, #0x20]` (the saved `r3` slot), `arg4` via `vldr s16, [sp, #0x48]` (caller `[sp+0]`), and `payload_size`, `type`, `priority`, `init_payload` from caller `[sp+4..+0x10]`.
- **Return Value**:
  - `r0` (`void*`): `block + 0x34` (payload pointer), or `nullptr` if `AsdMem_AllocAlign` returns `nullptr`.
- **Callers (8)**:
  - `ui_func_001ab5f0+0x58` (`0x001ab648`), `ui_func_001ab6d8+0x58` (`0x001ab730`), `ui_func_001ed17c+0x58` (`0x001ed1d4`), `battle_func_00221ab0+0x38` (`0x00221ae8`), `engine_func_00244f88+0x58` (`0x00244fe0`), and `ui_func_002d81d0` at `+0xa0`, `+0xd4`, `+0x108` (`0x002d8270`, `0x002d82a4`, `0x002d82d8`).
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, payload_size + 0x34, 1)`)
  - `0x002c3b48` (`AsdWork_Zero(payload, payload_size)`)
- **Memory / Struct Effects**:
  - Allocates `payload_size + 0x34` bytes, populates `AsdTaskNode` header (`+0x00..+0x30`).
  - Inserts `node` into `g_AsdTaskLists[type]` (`0x004c5830 + type * 0x10`) in ascending `priority` order (stable for equal priorities: before head if `head->priority > priority`, after tail if `tail->priority <= priority`, else before first node with `current->priority > priority`).
  - Increments `list->count`. If `init_payload != 0`, zeroes `payload` via `0x002c3b48`.
- **Readiness**: `#if 0` draft at lines 980-1060 already matches the disassembly; needs `__attribute__((pcs("aapcs")))` on header & definition and `extern "C" void AsdWork_Zero(void*, u32);` (`0x002c3b48`).

---

## 8. `AsdSequence_func_002c59b8`

- **Address / Bounds**: `0x002c59b8 .. 0x002c5a6c` (180 bytes; 45 words; `functions.csv` line 5900)
- **Source**: `src/engine/asd_scene.cpp:925` (original TU: `AsdSequence.cpp`)
- **Signature / ABI**: `void AsdSequence_func_002c59b8(u32 index, const void* data, u32 size)` — standard AAPCS (no float args/returns).
- **Arguments**:
  - `r0` (`u32 index`), `r1` (`const void* data`), `r2` (`u32 size`).
- **Return Value**: `void` (tail-calls `table[current].callback()` via `bx r0` when `current >= 0`).
- **Callers (54)**:
  - `crt_func_00101308+0x424` (`0x0010172c`), `engine_func_0019203c+0x18` (`0x00192054`), `script_vm_func_0019416c` (3 sites), `script_vm_func_0019f2d8` (5 sites), `btlMain_Calc` (2 sites), `FlowScript_DispatchNativeCommands` (2 sites), `FlowScript_ExecuteOpcode`, and 39 other sites.
- **Callees**:
  - `0x002c4b84` (`AsdMem_Alloc(0x100, 0x100, 0, size, 1)`)
  - `0x002c5ff4` (`AsdMem_Copy(buf, data, size)`)
  - Indirect tail-call: `table[g_AsdSequence.current].callback()` (no arguments).
- **Memory / Struct Effects**:
  - Checks `g_AsdSequence.table[index].selector != 0` (`table + index * 12`). If 0, returns immediately.
  - Sets `g_AsdSequence.requested = index` (`+0x0C`).
  - If `data != nullptr`: allocates `size` bytes, stores `buffer` (`+0x10`) and `buffer_size = size` (`+0x14`), copies `data` into `buffer`.
  - Else: sets `buffer = nullptr` (`+0x10`) and `buffer_size = 0` (`+0x14`).
  - If `g_AsdSequence.current >= 0`, invokes `reinterpret_cast<void(*)()>(g_AsdSequence.table[g_AsdSequence.current].callback)()`.
- **Readiness**: Ready for direct C++ conversion using `g_AsdSequence` (`AsdSequenceState`) and `AsdSequenceEntry`.

---

## 9. `AsdCamera_func_00310124`

- **Address / Bounds**: `0x00310124 .. 0x00310448` (804 bytes; 201 words; `functions.csv` line 7058)
- **Source**: `src/engine/asd_scene.cpp:352` (with `#if 0` draft at lines 218-347; original TU: `AsdCamera.cpp`, line `0x481`)
- **Signature / ABI**: `AsdCameraAnim* AsdCamera_func_00310124(AsdCameraScene* scene)` — standard AAPCS (no float args/returns on this function; internal `track->evaluate(...)` call uses `aapcs-vfp` hard-FP, matching `-mfloat-abi=hard`).
- **Arguments**:
  - `r0` (`AsdCameraScene* scene`)
- **Return Value**:
  - `r0` (`AsdCameraAnim*`): `0x18`-byte binding record (`field_14` left untouched for caller).
- **Callers (2)**:
  - `camp_func_00263e48+0xc` (`0x00263e54`, writes `r0->field_14`)
  - `engine_func_003d6d74+0x1c` (`0x003d6d90`, stores `r0` at `[r4, #0x730]` and writes `r0->field_14`)
- **Callees**:
  - `0x002c54f0` (`AsdMem_AllocAlign(0x100, 0x100, 0, 0x18, 1)`)
  - `0x002c31bc` (`AsdRes_GetContext()`), `0x002c31d8` (`AsdRes_GetDevice()`), `0x002c3188` (`AsdRes_Create(...)`)
  - Virtual `vtable[2](obj)` (`AsdVtableType`) for type-chain checks against `0x0044e858` and `0x0044e820`
  - `context->vtable[2](context, 0x74, 4)` (`AsdRes_AllocObject`)
  - `0x002a6108` (`AsdAnim_CreateTrack(mem, ctx)`)
  - `0x002a5ca4` (`AsdAnim_SetupTrack(track, &track_desc, raw_time_u32, 0x40, 1)`)
  - `track->vtable[3](track, anim_source)`
  - `track->evaluate(track->evaluate_arg, track->param_a, track->param_b, 0.0f)` (`aapcs-vfp`)
  - `0x00245478` (`AsdScene_MatchTrack(anim->object_44E820, track)`)
- **Memory / Struct Effects**:
  - Allocates `AsdCameraAnim` (`0x18` B), sets `anim->scene = scene` (`+0x10`).
  - Walks outer entry list at `AsdRelPtr(scene, 0x48) + 0x1C` (`entry_count` entries of 0x10 B):
    - Creates resource from `AsdRelPtr(entry, 0x0C)` with `AsdCameraCreateDesc`, matches types `0x0044E858` (`+0x0C`) and `0x0044E820` (`+0x08`).
    - Reads `anim_source = owner->source` (`+0x268`, no null check on `owner`); if non-null, reads `duration = anim_source->clip->duration` (`+0x10`) and loops `0 .. scene->node_count - 1`:
      - Resolves node at `AsdRelPtr(AsdRelPtr(scene, 0x80) + index * 0x10, 0x28)`.
      - Allocates/creates/sets up/binds/evaluates `AsdCameraTrack` (`0x74` B), shifts `current` -> `previous`, sets `field_58 = 1`, stores `anim->track = track` (`+0x04`).
      - If `AsdScene_MatchTrack(owner, track) != 0`, writes `grid->cells[0] = track` when `count > 0 && rows > 0`.
- **Readiness**: `#if 0` draft at lines 218-347 already matches the disassembly and is ready to promote directly.
