# H18 `src/engine/asd_file.cpp` Naked Functions Contract

Reconnaissance of the 7 remaining `__attribute__((naked))` functions in `src/engine/asd_file.cpp` against `extracted/exefs/code.bin` (base `0x00100000`) and `config/functions.csv`.

All 7 naked `asm volatile` blocks in `src/engine/asd_file.cpp` match `extracted/exefs/code.bin` byte-for-byte over their `config/functions.csv` spans.

## Summary

| Function | Address | Ledger Size | True Body + Pool/Str | End (Ledger) | Callers | Existing Draft in `asd_file.cpp` | Readiness |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `AsdFile_func_00113d58` | `0x00113d58` | 1564 B (`0x61c`) | 1564 B (`0x00113d58..0x00114374`) | `0x00114374` | 0 direct (`0x0010d170` literal ref) | `#if 0` draft (lines 262–526) | Ready with care (complex thread loop, vtable calls, Thumb `Mbs*`, `Seek` r1 padding) |
| `AsdFile_func_002b0434` | `0x002b0434` | 480 B (`0x1e0`) | 480 B (`0x002b0434..0x002b0614`) | `0x002b0614` | 4 (`BL`) | `AsdFile_func_002b0434_Decompiled` (lines 671–737) | Ready |
| `AsdLoadFile_func_002ae6c8` | `0x002ae6c8` | 336 B (`0x150`) | 336 B (`0x002ae6c8..0x002ae818`) | `0x002ae818` | 5 (`BL`) | `AsdLoadFile_func_002ae6c8_Decompiled` (lines 763–811) | Ready (note soft-float stack `f32` arg at `[sp_entry+0]`) |
| `AsdMemory_func_0010376c` | `0x0010376c` | 820 B (`0x334`) | 820 B (`0x0010376c..0x00103aa0`) | `0x00103aa0` | 1 (`BL`) | `AsdMemory_func_0010376c_Decompiled` (lines 847–962) | Ready (note `AsdGpu_SetRegions` raw word copy via `vldmia`) |
| `AsdMemory_func_00144978` | `0x00144978` | 320 B (`0x140`) | 320 B (`0x00144978..0x00144ab8`) | `0x00144ab8` | 2 (`BL`) | `AsdMemory_func_00144978_Decompiled` (lines 1025–1087) | Ready |
| `AsdMemory_func_002c684c` | `0x002c684c` | 112 B (`0x70`) | **104 B** (`0x002c684c..0x002c68b4`) + 8 B veneer | `0x002c68bc` | 4 (`BL`) | None (trivial 1-liner, like `AsdMemory_func_00262ac0`) | **Compound-span hazard**: trailing 8 B veneer at `0x002c68b4` has 3 `B` callers |
| `AsdSaveCommon_func_002104e8` | `0x002104e8` | 268 B (`0x10c`) | **200 B** (`0x002104e8..0x002105b0`) + 68 B helper | `0x002105f4` | 1 (`BL`) | `AsdSaveCommon_func_002104e8_Decompiled` (lines 1196–1206) | **Compound-span hazard**: trailing 68 B helper at `0x002105b0` has 1 `B` caller |

---

## 1. `AsdFile_func_00113d58` (`0x00113d58`)

- **Bounds**: `0x00113d58..0x00114374` (1564 B / `0x61c`).
  - Main code: `0x00113d58..0x001142e8` (1424 B).
  - Literal pool & string `"c:\SMT4\XRD686\AsdSDK\Source\Sys\File\AsdFile.cpp\0"`: `0x001142e8..0x00114340` (88 B).
  - Idle sleep/exit tail & trailing literal `0x002dc6c0`: `0x00114340..0x00114374` (52 B).
  - No trailing foreign helpers or veneers.
- **Signature / ABI**: `void AsdFile_func_00113d58()` (ARM).
  - Entry saves `{r4-r8, sb, sl, fp, lr}` and allocates `0x224` bytes of stack (`wide_path[0x100]` at `sp+0x000`, `open_desc` at `sp+0x20c`, `open_out` at `sp+0x214`, `convert_state[2]` at `sp+0x218`).
  - Note: `lock_key` (`sp+0x008`) and `lock_out` (`sp+0x00c`) overlap `wide_path`, and `AsdKernel_ReleaseMutex` is passed `sp` as its dead `out` pointer (`0x00113dc0`).
- **Callers**:
  - `0x0010d170` in `AsdFile_func_0010d070+0x100` (literal pool address passed as thread entry point to `AsdThread_Create` at `0x002bce50`).
- **Callees**:
  - `0x002c3628` (`AsdSync_Wait`), `0x00138f5c` (`AsdSync_Lock`), `0x002bb490` (`AsdThread_Sleep`)
  - `0x002c42fc` (`AsdKernel_WaitProcessWideKey`), `0x002c5450` (`AsdKernel_ReleaseMutex`), `0x002c5468` (`AsdKernel_AbortOnFailure`)
  - `0x002c23f8` (`AsdMemory_func_002c23f8`), `0x002bf798` (`AsdWork_Alloc2`), `0x002c4360` (`AsdMem_Free`)
  - `0x002b9426` (`MbsInit`, Thumb `blx`), `0x002b9408` (`MbrLen`, Thumb `blx`), `0x002c6388` (`MbrToWc`, Thumb `blx`)
  - `0x002bb8e4` (`AsdFile_Open`), `0x002bce48` (`AsdFile_NotifyClose`), `0x002b93f0` (`AsdFile_ReleaseHandle`)
  - `0x002c3aa8` (`AsdMemLock_Acquire`), `0x002c3a24` (`AsdMemLock_Release`)
  - Indirect calls via `AsdFileRequest`: `cancel_callback` (`+0x138`, `blx r1`), `callback` (`+0x130`, `blx r1`), and `AsdFileObject::vtable` (`+0x04` dtor, `+0x0c` seek, `+0x24` size, `+0x28` read).
- **Memory / Struct Effects**:
  - Reads/writes `g_AsdFile` (`0x00465000`): waits on `sync` (`+0x24`), checks `field_00` (`+0x00`), traverses/unlinks `head` (`+0x0c`) under `mutex` (`+0x10`), sets `field_04` (`+0x04`) to `1`/`0` around synchronous read under `*0x00465124`.
  - Drives `AsdFileRequest` (`0x144` bytes) state machine (`state` `0..5` at `+0x00`, `pending`/`completed` at `+0x04`/`+0x08`, `buffer` at `+0x0c`, `file_size` at `+0x18`, `file` at `+0x12c`).
  - Allocates/initializes `AsdFileObject` (`0x18` bytes, vtable table `0x00420870`).
- **Implementation Notes**:
  - `#if 0` draft exists in `src/engine/asd_file.cpp` (lines 262–526).
  - At `0x00113f74..0x00113f8c`, `vtable[0x0c/4]` (`Seek`) is called with `r0 = file`, `r2 = 0`, `r3 = 0`, `[sp] = 0`, while `r1` is left holding the function pointer (ARM EABI 64-bit alignment padding for `u64 offset` in `r2:r3`).

---

## 2. `AsdFile_func_002b0434` (`0x002b0434`)

- **Bounds**: `0x002b0434..0x002b0614` (480 B / `0x1e0`).
  - Code: `0x002b0434..0x002b05d0` (412 B).
  - Literal pool & strings (`"c:\SMT4\XRD686\AsdSDK\Source\Sys\File\AsdFile.cpp\0"`, `"rom:/%s\0"`): `0x002b05d0..0x002b0614` (68 B).
  - No trailing foreign helpers or veneers.
- **Signature / ABI**: `AsdFileRequest* AsdFile_func_002b0434(const char* name, u8 mode)` (ARM).
  - `r0 = name`, `r1 = mode` (stored as `u8` at `+0x20`). Returns `AsdFileRequest*` in `r0`.
- **Callers** (4):
  - `0x00155bc8` (`engine_func_00155bbc+0xc` / `AsdFile_CreateRequestWithCallback`)
  - `0x0029a2f4` (`engine_func_0029a2d0+0x24`)
  - `0x0029be00` (`engine_func_0029bddc+0x24`)
  - `0x002c5eb4` (`engine_func_002c5e3c+0x78`)
- **Callees**:
  - `0x002c42fc` (`AsdKernel_WaitProcessWideKey`), `0x002c5450` (`AsdKernel_ReleaseMutex`), `0x002c5468` (`AsdKernel_AbortOnFailure`)
  - `0x002c4b84` (`AsdMem_Alloc`), `0x002c4b30` (`AsdMem_Zero`)
  - `0x002c3290` (`AsdString_Length`), `0x002bf86c` (`AsdString_Strcpy`), `0x002be7fc` (`UiText_Format`, Thumb `blx`)
- **Memory / Struct Effects**:
  - Acquires/releases `g_AsdFile.mutex` (`0x00465010`).
  - Allocates and zeroes `0x144`-byte `AsdFileRequest`, appends it to `g_AsdFile.head` (`+0x0c` / `next` `+0x13c` / `prev` `+0x140`).
  - Scans up to `min(strlen(name), 8)` bytes for `':'`; copies `name` or formats `"rom:/%s"` into `request->path` (`+0x2c`).
  - Initializes `state=0`, `mode`, `buffer=0`, `field_10=0`, `field_14=0`, `file_size=0`, `request_size=0x80`, `file=0`, `pending=1`, `completed=0`.
- **Implementation Notes**:
  - `AsdFile_func_002b0434_Decompiled` (lines 671–737) matches the disassembly and is ready for promotion.

---

## 3. `AsdLoadFile_func_002ae6c8` (`0x002ae6c8`)

- **Bounds**: `0x002ae6c8..0x002ae818` (336 B / `0x150`).
  - Code: `0x002ae6c8..0x002ae7d0` (264 B).
  - Literal pool & string `"c:\SMT4\XRD686\AsdSDK\Source\Sys\File\AsdLoadFile.cpp\0"`: `0x002ae7d0..0x002ae818` (72 B).
  - No trailing foreign helpers or veneers.
- **Signature / ABI**: `u32 AsdLoadFile_func_002ae6c8(const char* name, u32* out_status, u32 flags, void* owner, f32 scale, u32 size)` (ARM, soft-float AAPCS).
  - `r0 = name`, `r1 = out_status`, `r2 = flags`, `r3 = owner`, `[sp_entry+0] = scale` (loaded via `vldr s16, [sp, #0x130]`), `[sp_entry+4] = size` (loaded via `ldr r7, [sp, #0x134]`).
  - Returns `u32` status from `AsdFile_SetRequestSize` in `r0`.
- **Callers** (5):
  - `0x0015cdec` (`aocFileLoad_func_0015c728+0x6c4`)
  - `0x00297718` (`script_vm_func_00297704+0x14`)
  - `0x002a1500` (`engine_func_002a14e8+0x18`)
  - `0x002a6584` (`engine_func_002a6444+0x140`)
  - `0x002b67d4` (`engine_func_002b67c0+0x14`)
- **Callees**:
  - `0x002c4b30` (`AsdMem_Zero`), `0x002b0614` (`AsdFile_HasScheme`), `0x002be7fc` (`UiText_Format`, Thumb `blx`)
  - `0x002c4b84` (`AsdMem_Alloc`), `0x00155bbc` (`AsdFile_CreateRequestWithCallback`)
  - `0x002b0418` (`AsdFile_SetReadMode`), `0x0014e744` (`AsdFile_SetRequestSize`)
- **Memory / Struct Effects**:
  - Checks `g_AsdLoadFileRawPath` (`0x00465040`) and `AsdFile_HasScheme(name)` to format `path` (`char[0x100]`) as `name` or `"rom:/%s"`.
  - Allocates `0x18`-byte `AsdLoadFileContext`, stores `field_14=out_status`, `field_04=owner`, `scale`, `field_0c=flags`, `field_10=size`.
  - Zeroes `*out_status` if non-null.
  - Creates request with callback `0x00155b30` and `context`, maps `flags & 3` to `read_mode` (`1 -> 1`, `2 -> 0x10`), and sets request size.
- **Implementation Notes**:
  - `AsdLoadFile_func_002ae6c8_Decompiled` (lines 763–811) matches the disassembly and is ready for promotion.

---

## 4. `AsdMemory_func_0010376c` (`0x0010376c`)

- **Bounds**: `0x0010376c..0x00103aa0` (820 B / `0x334`).
  - Code: `0x0010376c..0x00103a7c` (784 B).
  - Literal pool: `0x00103a7c..0x00103aa0` (36 B).
  - No trailing foreign helpers or veneers.
- **Signature / ABI**: `void AsdMemory_func_0010376c()` (ARM).
  - 0 arguments, `void` return.
- **Callers** (1):
  - `0x00101324` (`crt_func_00101308+0x1c`).
- **Callees** (14):
  - `0x002c3b98` (`AsdGpu_HeapStart`), `0x002c3b88` (`AsdGpu_HeapSize`), `0x002c3b48` (`AsdWork_Zero`)
  - `0x002c3b1c` (`AsdMemBlock_Init`), `0x002c3b00` (`AsdMemBlock_InitLock`)
  - `0x002c3aa8` (`AsdMemLock_Acquire`), `0x002c3a44` (`AsdMemBlock_Alloc`), `0x002c3a24` (`AsdMemLock_Release`), `0x0011bf0c` (`AsdMemBlock_Release`)
  - `0x002c39a4` (`AsdGpu_BankStart`), `0x002c3968` (`AsdGpu_BankEnd`), `0x0010a10c` (`AsdGpu_SetRegions`)
  - `0x002c54f0` (`AsdMem_AllocAlign`), `0x002c38d4` (`AsdMemBlockTree_Insert`)
- **Memory / Struct Effects**:
  - Initializes `g_AsdMemory` (`0x00465170`) and `g_AsdMemory.heap` (`+0x04`): publishes/zeroes GPU heap (`+0x80/+0x84`), initializes `block_pool` (`+0x88`) and `lock` (`+0xe0`), optionally reserves high block if `heap_size > 0x02000100`, publishes VRAM `0x20000`/`0x30000` bank windows (`+0xec..+0x100`), calls `AsdGpu_SetRegions`.
  - Initializes `AsdMemoryRegion` descriptors at `0x004e4100` (`region2`) and `0x004e411c` (`region3`) with initial `0x10`-byte `AsdMemoryBlock` nodes.
  - Allocates three 4-byte pool objects (`pool_100` vtable `0x00420580`, `pool_20000` vtable `0x00420440`, `pool_30000` vtable `0x004204b8`) and clears `g_AsdMemory.field_00`.
- **Implementation Notes**:
  - `AsdMemory_func_0010376c_Decompiled` (lines 847–962) matches the disassembly and is ready for promotion.

---

## 5. `AsdMemory_func_00144978` (`0x00144978`)

- **Bounds**: `0x00144978..0x00144ab8` (320 B / `0x140`).
  - Code: `0x00144978..0x00144ab4` (316 B).
  - Literal pool (`0x00409b24`): `0x00144ab4..0x00144ab8` (4 B).
  - No trailing foreign helpers or veneers.
- **Signature / ABI**: `void* AsdMemory_func_00144978(AsdMemBlockHeap* heap, u32 size)` (ARM).
  - `r0 = heap`, `r1 = size`. Returns `void*` (`block->start` or `nullptr`) in `r0`.
- **Callers** (2):
  - `0x002b27d4` (`engine_func_002b2690+0x144`)
  - `0x002b27e8` (`engine_func_002b2690+0x158`)
- **Callees** (2):
  - `0x002c54f0` (`AsdMem_AllocAlign`)
  - `0x002c38d4` (`AsdMemBlockTree_Insert`)
- **Memory / Struct Effects**:
  - First-fit scan over `heap->free_head` (`+0x0c`) for `block->size >= size`. Returns `nullptr` if none found.
  - Rounds `size` up to a multiple of `0x80`.
  - Exact fit (`block->size == size`): subtracts `block->size` from `heap->free_bytes` (`+0x18`), unlinks `block` from `free_head`/`free_tail` (`+0x0c`/`+0x10`), decrements `heap->free_count` (`+0x14`), inserts `block` into `heap->tree` (`+0x00`), returns `block->start`.
  - Split: allocates a new `0x10`-byte `AsdMemoryBlock` via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1)`, carves `size` from the front of `block`, updates `heap->free_bytes`, inserts new node into `heap->tree`, returns `node->start`.
- **Implementation Notes**:
  - `AsdMemory_func_00144978_Decompiled` (lines 1025–1087) matches the disassembly and is ready for promotion.

---

## 6. `AsdMemory_func_002c684c` (`0x002c684c`) — Compound Span

- **Bounds**:
  - Ledger span (`config/functions.csv`): `0x002c684c..0x002c68bc` (112 B / `0x70`).
  - **True function span**: `0x002c684c..0x002c68b4` (104 B):
    - Code: `0x002c684c..0x002c6880` (52 B).
    - Embedded string `"c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp\0"`: `0x002c6880..0x002c68b4` (52 B).
  - **Trailing foreign veneer**: `0x002c68b4..0x002c68bc` (8 B: `add ip, pc, #1; bx ip` -> `0x002c68bc` Thumb `func_002c68bc`).
- **Signature / ABI**: `void* AsdMemory_func_002c684c(u32 size)` (ARM).
  - `r0 = size`. Returns `void*` from `AsdMem_AllocAlign` in `r0`.
- **Callers**:
  - `AsdMemory_func_002c684c` (`0x002c684c`, 4 `BL` callers):
    - `0x00214284` (`ui_func_00213b24+0x760`)
    - `0x0023e964` (`engine_func_0023e688+0x2dc`)
    - `0x003cf244` (`engine_func_003cf20c+0x38`)
    - `0x003d0fc4` (`engine_func_003d0f48+0x7c`)
  - Trailing veneer (`0x002c68b4`, 3 `B` callers):
    - `0x00138324`, `0x0017f5dc`, `0x0017f618` (all tail-call `func_002c68bc` via `0x002c68b4`).
- **Callees** (1):
  - `0x002c54f0` (`AsdMem_AllocAlign`)
- **Memory / Struct Effects**:
  - Tail/wrapper call: `return AsdMem_AllocAlign(0x100, 0x100, 0, size, 1);` (body identical in semantics to `AsdMemory_func_00262ac0`).
- **Implementation Notes**:
  - No `*_Decompiled` draft in `src/engine/asd_file.cpp` yet, though the C++ body is a 1-liner.
  - **Hazard**: Do NOT overwrite `0x002c68b4..0x002c68bc` when promoting/patching `AsdMemory_func_002c684c`; either patch only the 104 B true span (`0x002c684c..0x002c68b4`) or preserve the 8 B veneer at `0x002c68b4`.

---

## 7. `AsdSaveCommon_func_002104e8` (`0x002104e8`) — Compound Span

- **Bounds**:
  - Ledger span (`config/functions.csv`): `0x002104e8..0x002105f4` (268 B / `0x10c`).
  - **True function span**: `0x002104e8..0x002105b0` (200 B):
    - Code: `0x002104e8..0x00210578` (144 B).
    - Embedded string `"c:\SMT4\XRD686\AsdSDK\Source\Sys\Save\AsdSaveCommon.cpp\0"`: `0x00210578..0x002105b0` (56 B).
  - **Trailing foreign helper**: `0x002105b0..0x002105f4` (68 B), a separate function that loads `0x004e2f68`, checks `r0 < 8` and `*(u32*)(*0x004e2f68 + 0x204) != 0`, and calls `0x002bdc08` if `*(u32*)(base + r0*4 + 0x20) != 0`, returning `0` or `1`.
- **Signature / ABI**: `u32 AsdSaveCommon_func_002104e8(u32 device, u32 file, const void* header, const void* payload, u32 payload_size)` (ARM).
  - `r0 = device`, `r1 = file`, `r2 = header`, `r3 = payload`, `[sp_entry+0] = payload_size`.
  - Returns `u32` result of `AsdSave_Write` in `r0`.
- **Callers**:
  - `AsdSaveCommon_func_002104e8` (`0x002104e8`, 1 `BL` caller):
    - `0x002d8f4c` (`engine_func_002d8ed4+0x78`)
  - Trailing helper (`0x002105b0`, 1 `B` caller):
    - `0x00296014` (`B 0x002105b0`)
- **Callees**:
  - `AsdSaveCommon_func_002104e8`: `0x002c54f0` (`AsdMem_AllocAlign`), `0x002bd610` (`AsdMem_CopyFrom`), `0x002f5584` (`AsdSave_Write`), `0x002c4360` (`AsdMem_Free`).
  - Trailing helper `0x002105b0`: `0x002bdc08`.
- **Memory / Struct Effects**:
  - Allocates `payload_size + 0x80` bytes via `AsdMem_AllocAlign(0x100, 0x100, 0, total, 1)`.
  - Copies `0x80` bytes from `header` to `buffer` and `payload_size` bytes from `payload` to `buffer + 0x80`.
  - Calls `AsdSave_Write(device, file, buffer, total)`, frees `buffer`, returns write result.
- **Implementation Notes**:
  - `AsdSaveCommon_func_002104e8_Decompiled` (lines 1196–1206) matches the body and is ready for promotion.
  - **Hazard**: Do NOT overwrite `0x002105b0..0x002105f4` when promoting/patching `AsdSaveCommon_func_002104e8`; either patch only the 200 B true span (`0x002104e8..0x002105b0`) or split/preserve the 68 B helper at `0x002105b0`.
