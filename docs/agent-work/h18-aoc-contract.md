# H18 Contract: Remaining `naked` Functions in `src/engine/aoc.cpp`

This document covers the 2 remaining `__attribute__((naked))` functions in `src/engine/aoc.cpp`, verified directly against `extracted/exefs/code.bin` (image base `0x00100000`) and `config/functions.csv`.

---

## Function 1: `aocFileLoad_func_0015c728` (`0x0015C728`)

### 1.1 Identity & Bounds

- **Symbol**: `smt4::engine::aocFileLoad_func_0015c728(AocLoadContext*, AocFileLoadJob*)` (`aocFileLoad_func_0015c728` in `config/functions.csv`)
- **Virtual Address Range**: `0x0015C728` – `0x0015CFD4` (exclusive)
- **Size**: `2220` bytes (`0x8AC` bytes, `555` 32-bit ARM words)
- **`extracted/exefs/code.bin` File Offset**: `0x0005C728` – `0x0005CFD4`
- **`src/engine/aoc.cpp` Location**:
  - Active `__attribute__((naked))` implementation: lines `442`–`583` (all `555` `.word`s match `code.bin` byte-for-byte)
  - Existing `#if 0` C++ draft: lines `143`–`439`
- **Embedded Literal Pool**:
  - `0x0015CD58` – `0x0015CDB4` (`0x5C` bytes / 23 words; preceded by `pop {r4-r11, pc}` at `0x0015CD54`):
    - `0x0015CD58`: `0x00432FC8` (`&g_AocAppletState`)
    - `0x0015CD5C`: `0x00433158` (`&g_CampMessageBundle`)
    - `0x0015CD60`: `0x00420870` (`kAocFileVTableTable`)
    - `0x0015CD64`: `0x00000105` (max UTF-8 bytes for `MbrLen`)
    - `0x0015CD68`, `0x0015CDA4`, `0x0015CDA8`: `0x000001AA`, `0x000001A1`, `0x000001A6` (source line numbers)
    - `0x0015CD6C` – `0x0015CDA3`: `"c:\\SMT4\\XRD686\\sdds4\\program\\addon\\sys\\aoc\\aocFileLoad.cpp"`
    - `0x0015CDAC`: `0xD9004586` (empty-read `nn::Result` code)
    - `0x0015CDB0`: `0xC9413891` (non-retryable `nn::Result` code)

### 1.2 ABI, Signature, and Callers

- **Calling Convention**: ARM AAPCS, ARM mode (`push {r0, r1, r4-r11, lr}; sub sp, sp, #0x294`; `0x29C`-byte local frame + saved `r0, r1` = `668` bytes).
- **Signature**: `void aocFileLoad_func_0015c728(AocLoadContext* context, AocFileLoadJob* job)`
  - `r0` (`context`): `AocLoadContext*`, read at `context + 0x450C` (`u8 initialized`) via `[sp, #0x294]` at `0x0015CBE4`.
  - `r1` (`job`): `AocFileLoadJob*` (`0xB8`-byte struct, kept in `r4`).
  - **Return value**: `void`.
- **Callers / References in `code.bin`**:
  - **1 direct `bl` caller**: `0x00158B74` inside `engine_func_00158ac0` (`0x00158AC0`–`0x00158C18`, `src/engine/leaf_batch28_a.cpp`), which iterates over `0xB8`-byte job slots (`base + 0x0C + i * 0xB8`), passing `r0 = base` (`AocLoadContext*`) and `r1 = &slot`.
  - Zero pointer references.

### 1.3 Control Flow & Struct/Memory Effects

Dispatches on `job->state` (`*(u8*)(job + 0x08)`):

1. **`state == 2` (`0x0015C7A8`–`0x0015C7B4`)**:
   - Sets `job->state = 3` and returns.
2. **`state > 2` (`0x0015C7B0`)**:
   - Returns immediately without side effects.
3. **`state == 1` (`0x0015CDB4`–`0x0015CE54`, deferred/async phase)**:
   - If `(job->flags & 2) == 0`: sets `job->state = 3`, sets `g_AocAppletState->flags_754 |= 0x40`, returns.
   - Else if `(job->flags & 1) == 0`: calls `job->buffer = AsdFile_LoadSync(job->name, &job->size, job->mode, job->user)`, sets `job->state = 3`, returns.
   - Else if `job->callback != nullptr`: calls `AsdLoadFile_func_002ae6c8(job->name, job->out, job->mode, job->callback, job->callback_arg0, job->user)`, sets `job->state = 2`, returns.
   - Else: calls `AsdLoadFile_Immediate(job->name, job->out, job->mode, job->user)`, sets `job->state = 2`, returns.
4. **`state == 0` (`0x0015C7B8`–`0x0015CD54`, start phase)**:
   - If `AocApplet_IsFlag10000(g_AocAppletState) == 0`:
     - If `(job->flags & 2) == 0`: sets `job->state = 3`, `g_AocAppletState->flags_754 |= 0x40`, returns.
     - Else: sets `job->state = 1`, `g_AocAppletState->flags_754 |= 0x20`, returns.
   - Else (`flag 0x10000` set):
     - Checks `AocApplet_Check98(&g_AocAppletState->field_98)`; if non-zero, clears `flags_754 &= ~0x10000`, sets `path_object.status = 0xC8`, jumps to `cleanup_result`.
     - Calls `AocPath_Build(&built, g_CampMessageBundle, job->path)` and copies `built` (20 bytes) to `path_object` (`sp + 0x20`). If `Result_IsReady(&path_object) != 0`, jumps to `cleanup_result`.
     - Initializes `AocFileObject` (`sp + 0x08`, `0x18` bytes) using `0x00420870` (`vtable` and virtual-base `self` at `vtable[-0x30]`).
     - Converts `job->path` (UTF-8) to UTF-16 (`sp + 0x34`, `0x108` `u16`s) via `MbsInit`, `MbrLen(..., 0x105, ...)`, `MbrToWc`.
     - Opens file with `AsdFile_Open(&file.handle, wide_path, 1)` -> `Result_Construct(&result, open_res)` (`result` is at `sp + 0x24`, i.e., `path_object + 4`). On negative `Result_Value(&result)`, closes file and jumps to `cleanup_result`.
     - Queries `AsdFile_GetSize(&file.handle, &stream_size)` -> stores `job->size = (u32)stream_size`. On negative result, closes file and jumps to `cleanup_result`.
     - If `job->buffer == nullptr`, allocates via `AsdWork_Alloc2`:
       - `mode == 0x10`: `(0x100, 0x100, 0, size, user, 0)`
       - `mode == 1`: `(0x10000, 0x100, 0, size, user, 1)`
       - `mode == 0x11`: `(0x10000, 0x100, 0, size, user, 0)`
       - `else`: `(0x100, 0x100, 0, size, user, 1)`
     - Reads via `AsdFile_Read(&file.handle, &read_count, job->buffer, job->size)`. If `read_count == 0`, sets `result = 0xD9004586`. On negative `Result_Value(&result)`, closes file and jumps to `cleanup_result`.
     - Closes `file.handle`. If `context->initialized == 1`, goes to `success`; else calls `AocPath_BuildLocal(&built, g_CampMessageBundle)` into `path_object` and goes to `success` if `Result_IsReady(&path_object) == 0`, else `cleanup_result`.
5. **`success` (`0x0015CCD4`–`0x0015CD54`)**:
   - If `(job->flags & 1) != 0 && job->out != nullptr`: `*job->out = (u32)job->buffer`.
   - If `job->callback != nullptr`: `job->callback(job->buffer, job->callback_arg0, job->size)`.
   - Sets `job->state = 3`.
   - If `job->notify != nullptr`: sets `job->notify->ready = 1` (`+0x0D`) and `job->notify->size = job->size` (`+0x08`).
   - Closes `file.handle` if still open and returns.
6. **`cleanup_result` & Retry/Error Paths (`0x0015CC58`–`0x0015CCCD`, `0x0015CE58`–`0x0015CFD4`)**:
   - Calls `AsdSound_GetTableEntry(0)` (`0x002C583C`), `AocPath_BuildLocal(&built, g_CampMessageBundle)`, updates `g_AocAppletState->flags_754 = (flags_754 & ~0x10000) | 0x10`.
   - Frees `job->buffer` if non-null (`AsdMem_Free`) and sets `job->buffer = nullptr`; zeroes `*job->out` if non-null.
   - If `Result_Value(&result) == 0xC9413891`, calls `AsdSound_GetTableEntry(0)` and returns.
   - Otherwise (`retry_dispatch`), checks `AocApplet_Check98(&g_AocAppletState->field_98)` (clearing `0x10000` if non-zero) or `path_object.status == 0xC8`; if triggered, re-commits (`AocPath_Commit`, code `0x66` if `flags_754 & 0x100` else `0x65`, `job->state = 1`, `did_reinit = 1`).
   - Calls `AocPath_Dispatch(g_AocAppletState, &built, result.words[0], result.words[1])`, then inspects `Result_IsClassA(&result)` / `Result_IsClassB(&result)` and `AocNormaliseResultCode(Result_Value(&result))` for `-4` / `-5` to call `AsdFile_NotifyClose()` (`0x002BCE48`) when `< 0`.

### 1.4 Callees (26 unique targets)

- **Memory**: `engine_func_002bf798` (`AsdWork_Alloc2`), `engine_func_002c4360` (`AsdMem_Free`).
- **Result / Applet / Path**: `engine_func_002bad80` (`Result_Construct`), `engine_func_002a1578` (`Result_Value`), `engine_func_002a17c0` (`Result_IsReady`), `engine_func_002a14a0` (`Result_IsClassA`), `engine_func_002a140c` (`Result_IsClassB`), `engine_func_002a17d4` (`AocApplet_IsFlag10000`), `engine_func_002ad46c` (`AocApplet_Check98`), `engine_func_0015db38` (`AocPath_Build`), `engine_func_002a150c` (`AocPath_BuildLocal`), `engine_func_0015dc64` (`AocPath_Dispatch`), `engine_func_002baca8` (`AocPath_Commit`).
- **File / Load**: `engine_func_002bb09c` (`AsdFile_Pair_Init`), `engine_func_002bb8e4` (`AsdFile_Open`), `engine_func_002bb88c` (`AsdFile_GetSize`), `engine_func_002bb804` (`AsdFile_Read`), `engine_func_002b93f0` (`AsdFile_ReleaseHandle`), `engine_func_002bce48` (`AsdFile_NotifyClose`), `AsdLoadFile_func_002ae6c8`, `engine_func_002a14e8` (`AsdLoadFile_Immediate`), `engine_func_002c5e3c` (`AsdFile_LoadSync`), `engine_func_002c583c` (`AsdSound_GetTableEntry`).
- **String / Locale (Thumb targets via `blx`)**: `0x002B9426` (`MbsInit`, inside `engine_func_002b9408` block), `engine_func_002b9408` (`MbrLen`), `engine_func_002c6388` (`MbrToWc`).
- **Indirect**: `job->callback(job->buffer, job->callback_arg0, job->size)` via `blx r3` at `0x0015CD04`.

---

## Function 2: `aocTexCtrl_func_002a465c` (`0x002A465C`)

### 2.1 Identity & Bounds

- **Symbol**: `smt4::engine::aocTexCtrl_func_002a465c(AocTMSpr*, u32, u32)` (`aocTexCtrl_func_002a465c` in `config/functions.csv`)
- **Virtual Address Range**: `0x002A465C` – `0x002A4828` (exclusive)
- **Size**: `460` bytes (`0x1CC` bytes, `115` 32-bit ARM words)
- **`extracted/exefs/code.bin` File Offset**: `0x001A465C` – `0x001A4828`
- **`src/engine/aoc.cpp` Location**:
  - Active `__attribute__((naked))` implementation: lines `856`–`888` (all `115` `.word`s match `code.bin` byte-for-byte)
  - Existing `#if 0` C++ draft: lines `796`–`848`
- **Embedded Literal Pool / Tail Data**:
  - `0x002A47E8` – `0x002A4828` (`0x40` bytes / 16 words):
    - `0x002A47E8` – `0x002A481E`: `"c:\\SMT4\\XRD686\\sdds4\\program\\addon\\sys\\aoc\\aocTexCtrl.cpp"` (followed by `0x00000070` / `0x70` padding)
    - `0x002A4820`: `0x000001F7` (`503`, source line number)
    - `0x002A4824`: `0x000001FB` (`507`, source line number)

### 2.2 ABI, Signature, and Callers

- **Calling Convention**: ARM AAPCS, ARM mode (`push {r4-r10, lr}; sub sp, sp, #8`).
- **Signature**: `void* aocTexCtrl_func_002a465c(AocTMSpr* sprite, u32 flags, u32 size)`
  - `r0` (`sprite`): `AocTMSpr*` (header byte at `+0x00` holds format/type nibble).
  - `r1` (`flags`): bitmask (`bit 0`: selects `0x10000` vs `0x100` arena; `bit 1`: selects `0` vs `1` allocator flag).
  - `r2` (`size`): `u32` user/tag parameter passed to `AsdWork_Alloc2` (`[sp, #0]`).
  - **Return value**: `void*` — returns `sprite` unchanged if `(sprite->type & 0xF0)` is not `0x10`/`0x20`/`0x30` or if `UiTMSpr_func_0014f3fc(sprite) == 0`; otherwise returns the newly allocated & uploaded texture buffer (after freeing `sprite`).
- **Callers / References in `code.bin`**:
  - **3 direct `bl` callers**:
    1. `0x0014CC1C` inside `engine_func_0014cae4` (`src/engine/leaf_batch45_a.cpp`, already C++): passes `(data, base_mode, kBufferSize)` where `base_mode` is `1` or `3`.
    2. `0x00151C1C` inside `engine_func_00151be4` (`src/engine/leaf_batch44_a.cpp`): passes `(r5, (flags & 0x10000) ? 3 : 1, 0x80)`.
    3. `0x003941FC` inside `engine_func_003941c0` (`src/engine/leaf_batch38_b.cpp`): passes `(r5, (flags & 0x10000) ? 3 : 1, 0x80)`.
  - Zero pointer references.

### 2.3 Control Flow & Struct/Memory Effects

1. Reads `type = *(u8*)sprite & 0xF0`. If `type != 0x10 && type != 0x20 && type != 0x30`, returns `sprite`.
2. Calls `work_size = UiTMSpr_func_0014f3fc(sprite)`. If `work_size == 0`, returns `sprite`.
3. Allocates `buffer = AsdWork_Alloc2((flags & 1) ? 0x10000 : 0x100, 0x100, 0, work_size, size, (flags & 2) ? 0 : 1)`.
4. Dispatches upload by `type`:
   - `0x10`: `UiTMSpr_func_0014f070(sprite, buffer)`
   - `0x20`: `UiTMSpr_func_0014f30c(sprite, buffer)`
   - `0x30`: `UiTMSpr_func_0014f1cc(sprite, buffer)`
5. Frees `sprite` via `AsdMem_Free(sprite)` and returns `buffer`.

### 2.4 Callees (6 unique targets)

- `ui_func_0014f3fc` (`UiTMSpr_func_0014f3fc`)
- `engine_func_002bf798` (`AsdWork_Alloc2`)
- `ui_func_0014f070` (`UiTMSpr_func_0014f070`)
- `ui_func_0014f30c` (`UiTMSpr_func_0014f30c`)
- `ui_func_0014f1cc` (`UiTMSpr_func_0014f1cc`)
- `engine_func_002c4360` (`AsdMem_Free`)

---

## Readiness for C++ Implementation

1. **`aocTexCtrl_func_002a465c` (`0x002A465C`)**: **Immediately ready.** The existing `#if 0` draft at `src/engine/aoc.cpp:796–848` matches the `code.bin` disassembly 1:1 in all branches, arguments, struct accesses, and callees.
2. **`aocFileLoad_func_0015c728` (`0x0015C728`)**: **Ready with one required fix to the `#if 0` draft.**
   - **Bug in `#if 0` draft (`src/engine/aoc.cpp:394–415`)**: The draft passes `&file.handle` (`sp + 0x0C`) to `Result_IsClassA`, `Result_IsClassB`, and `Result_Value` in the retry-classification block. In `code.bin` (`0x0015CCA0` sets `r6 = sp + 0x20`), `0x0015CF14`–`0x0015CFBC` pass `r6 + 4` = `sp + 0x24`, which is `&result` (`path_object + 4`), **not** `&file.handle`. That must be fixed to `&result` when enabling the C++ implementation.
   - **ARM/Thumb interworking**: `MbsInit` (`0x002B9426`), `MbrLen` (`0x002B9408`), and `MbrToWc` (`0x002C6388`) are Thumb functions; ensure linker/symbol declarations preserve Thumb bit (`+1`) for `blx` interworking.
