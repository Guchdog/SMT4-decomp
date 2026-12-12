# H18 `src/nn/mobiclip.cpp` Naked-Function Recon & ABI Contracts

Date: 2026-12-12  
Owner: `recon-remaining`  
Sources verified:
- `src/nn/mobiclip.cpp`
- `include/nn/mobiclip.h`
- `config/functions.csv`
- `config/game_info.json`
- `extracted/exefs/code.bin` (`.text` base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

---

## 1. Byte-Level Inventory

All 5 `__attribute__((naked))` functions in `src/nn/mobiclip.cpp` match `extracted/exefs/code.bin` byte-for-byte. None of the 5 spans pack multiple functions; each contains a single function followed by inline string data (where present) and a trailing literal pool.

| `functions.csv` Name | `mobiclip.cpp` Line | Address Range | Total Size | Byte Match vs `code.bin` | Internal Layout | ABI / VFP | Readiness |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `MobiclipCtrl_func_0017fb6c` | 128 | `0x0017FB6C..0x0017FDB4` | 584 (`0x248`) | Exact | Code (`0x0017FB6C..0x0017FD38`, 460 B) + path string + literal pool (`0x0017FD38..0x0017FDB4`, 124 B) | ARM AAPCS, no VFP | **Ready** |
| `MobiclipCtrlProcess_func_002ef664` | 287 | `0x002EF664..0x002EF814` | 432 (`0x1B0`) | Exact | Code (`0x002EF664..0x002EF7E8`, 388 B) + literal pool (`0x002EF7E8..0x002EF814`, 44 B) | ARM AAPCS; 2 VFP insns (`field_6c = 0.0f` store only) | **Ready** (needs `g_MobiclipMovieNames` `.data` table) |
| `helper_S4FsReader_func_0034e028` | 408 | `0x0034E028..0x0034E230` | 520 (`0x208`) | Exact | Code (`0x0034E028..0x0034E214`, 492 B) + literal pool (`0x0034E214..0x0034E230`, 28 B) | ARM AAPCS, no VFP; inline `svc #0x18` | **Ready** |
| `helper_S4AudioDevice_func_0034e64c` | 551 | `0x0034E64C..0x0034E828` | 476 (`0x1DC`) | Exact | Code (`0x0034E64C..0x0034E800`, 436 B) + literal pool (`0x0034E800..0x0034E828`, 40 B) | ARM AAPCS; calls `0x002BCE38(1.0f)` via `s0` (`aapcs-vfp`) | **Ready** |
| `helper_S4Player_func_003516a8` | 683 | `0x003516A8..0x003518D0` | 552 (`0x228`) | Exact | Code (`0x003516A8..0x00351878`, 464 B) + path string + literal pool (`0x00351878..0x003518D0`, 88 B) | ARM AAPCS (6 args), no VFP | **Ready** |

---

## 2. Per-Function Contracts

### 2.1 `MobiclipCtrl_func_0017fb6c` (`0x0017FB6C..0x0017FDB4`, 584 B)
- **ABI & Signature:** `void MobiclipCtrl_func_0017fb6c()` (ARM AAPCS; tail-calls `helper_S4AudioDevice_func_0034e64c(g_MobiclipAudioBuffer, 1, nullptr, 0)`, which returns `u32` in `r0`). Preserves `{r4, r5, lr}`.
- **Callers:** `engine_func_001dd178+0x3cc` (`0x001DD544`).
- **Callees:**
  - `engine_func_002c54f0` / `AsdMem_AllocAlign` (`0x002C54F0`) — 6 calls (`0x10000`, `0x100`, `0`, size, `1`) for `0x240000`, `0x80000`, `0x400000`, `0x100000`, `0x8000`, `0x90000` bytes.
  - `nn_sdk_func_002c3b1c` / `AsdMemBlock_Init` (`0x002C3B1C`) — initializes `g_MobiclipArena0..5` (`0x004C3828`, `0x004C3880`, `0x004C39E0`, `0x004C38D8`, `0x004C3930`, `0x004C3988`) with alignments `0x100` (first 3) and `0` (last 3).
  - `nn_sdk_func_003f61f0`, `003f674c`, `003f6318`, `003f5a3c`, `003f5e08`, `003f6c40` — register 6 callback pairs from `MobiclipCtrl_Callbacks`.
  - `nn_sdk_func_00351b7c` (`0x00351B7C`).
  - `helper_S4AudioDevice_func_0034e64c` (`0x0034E64C`) — tail-called with `(g_MobiclipAudioBuffer, 1, nullptr, 0)`.
- **Memory Effects:** Initializes the 6 `g_MobiclipArena*` blocks, clears `g_MobiclipControlFlag` (`0x0044D020`), publishes 6 nn SDK callback pairs, and starts `g_S4AudioDevice` via `g_MobiclipAudioBuffer` (`0x004C3A38`).
- **Readiness:** **Ready.**

### 2.2 `MobiclipCtrlProcess_func_002ef664` (`0x002EF664..0x002EF814`, 432 B)
- **ABI & Signature:** `MobiclipMoveNode* MobiclipCtrlProcess_func_002ef664(s32 movie_index, u8 flag)` (ARM AAPCS; returns `ctrl->move` in `r0`). Preserves `{r4-r8, sb, lr}`. Uses `s0` internally only to store `0.0f` into `ctrl->field_6c`.
- **Callers:** `nn_sdk_func_001ed3f4+0x44` (`0x001ED438`), `nn_sdk_func_0023f2f0+0x9c` (`0x0023F38C`).
- **Callees:**
  - `engine_func_002c4b84` / `AsdMem_Alloc` (`0x002C4B84`) — allocates `0x74`-byte `MobiclipCtrlProcess`.
  - `engine_func_002c4b30` / `AsdMem_Zero` (`0x002C4B30`).
  - `engine_func_002c5978` (`0x002C5978`) — creates `"Move"` node (`ctrl->move`).
  - `camp_func_002c4c00` (`0x002C4C00`) — creates `"Move NCL"` (`ctrl->move_ncl`) and `"Move NCR"` (`ctrl->move_ncr`).
  - `script_vm_func_0025b978` / `AsdNode_HasState` (`0x0025B978`).
  - `ui_func_002be7fc` / `UiText_Format` (`0x002BE7FC`) — formats movie path using `g_MobiclipMovieNames[movie_index]`.
  - `engine_func_002bf86c` (`0x002BF86C`) — copies formatted path to `ctrl->path` (`+0x1B`).
- **Memory Effects:** Allocates and zeroes `MobiclipCtrlProcess` (`0x74` B), stores pointer into `g_MobiclipProcess.process` (`0x0044D04C`), initializes `move`/`move_ncl`/`move_ncr`, sets `state` (`9` if `AsdNode_HasState() != 0`, `0` if `movie_index == -1`, else `2`), `flag_18`/`flag_19`/`flag_5b`/`field_6c`/`field_70`, and `flag_1a = flag`.
- **Readiness:** **Ready**, pending linkage/extraction of `g_MobiclipMovieNames` (`0x0044D060`, `.data`).

### 2.3 `helper_S4FsReader_func_0034e028` (`0x0034E028..0x0034E230`, 520 B)
- **ABI & Signature:** `u32 helper_S4FsReader_func_0034e028(S4FsReader* reader, void* file, void* sink)` (ARM AAPCS; returns `1` in `r0`). Preserves `{r4, r5, r7, r8, sb, lr}`.
- **Callers:** `nn_sdk_func_0032b5f8+0xac` (`0x0032B6A4`).
- **Callees:**
  - `file->vtable[9]` (`+0x24`, `u32 (*)(void* file)`), `sink->vtable[0]` (`+0x00`, `void* (*)(void* sink, u32 0x40000, u32 4)`).
  - `ui_func_002c3b00` (`0x002C3B00`), `nn_sdk_func_002b5a04` (`0x002B5A04`, x2), `engine_func_002c5468` (`0x002C5468`, abort on `< 0`).
  - `engine_func_002c34a4` (`0x002C34A4`, `0x1000` B), `AsdMemory_func_002c23f8` (`0x002C23F8`, `0x18` B), `nn_sdk_func_002bcf34` (`0x002BCF34`).
  - `nn_sdk_func_002bce50` (`0x002BCE50`, thread create with entry `0x0034E230`).
  - Inline `svc #0x18` (`SignalEvent(reader->event_a)`).
- **Memory Effects:** Populates `S4FsReader` (`+0x00..+0x58`), allocates `g_S4FsReader.work_buffer` (`0x1000` B) and `g_S4FsReader.heap` (`0x18` B) at `0x0044D130`, creates two events (`+0x4C`, `+0x50`) and reader thread (`+0x30`), signals `event_a`.
- **Readiness:** **Ready** (needs `svc #0x18` intrinsic/inline asm).

### 2.4 `helper_S4AudioDevice_func_0034e64c` (`0x0034E64C..0x0034E828`, 476 B)
- **ABI & Signature:** `u32 helper_S4AudioDevice_func_0034e64c(void* device, u32 count, void* data, u32 size)` (ARM AAPCS; returns `1` on success, `0` on early exit or allocation failure). Preserves `{r4-r7, lr}`. Calls `engine_func_002bce38(1.0f)` with `1.0f` in `s0` (`aapcs-vfp`).
- **Callers:** `MobiclipCtrl_func_0017fb6c+0x1c8` (`0x0017FD34`, tail call).
- **Callees:**
  - `engine_func_0011bd78` (`0x0011BD78`), `nn_sdk_func_0035a52c` (`0x0035A52C`, if `data && size`), `engine_func_0011be44` (`0x0011BE44`, else), `engine_func_0011cb3c` (`0x0011CB3C`), `engine_func_002bce38` (`0x002BCE38`, `s0 = 1.0f`).
  - `device->vtable[0]` (`(device, count * 0x70, 4)`), `engine_func_002c4b30` (`0x002C4B30`).
  - `ui_func_002c3b00` (`0x002C3B00`, on `0x004C40F8`), `engine_func_002c34a4` (`0x002C34A4`, `0x1000` B), `AsdMemory_func_002c23f8` (`0x002C23F8`, `0x18` B), `nn_sdk_func_002bcf34` (`0x002BCF34`), `nn_sdk_func_002bce50` (`0x002BCE50`, thread `g_S4AudioThread` at `0x0044D128`, entry `0x0034E928`), `engine_func_002c5468` (`0x002C5468`).
- **Memory Effects:** Populates `g_S4AudioDevice` (`0x0044D0F8`, `+0x04..+0x1C`), initializes `g_MobiclipLock` (`0x004C40F8`), creates `g_S4AudioThread` (`0x0044D128`).
- **Readiness:** **Ready.**

### 2.5 `helper_S4Player_func_003516a8` (`0x003516A8..0x003518D0`, 552 B)
- **ABI & Signature:** `u32 helper_S4Player_func_003516a8(S4Player* player, u32 source, void* data, void* frame, void* arg4, void* arg5)` (ARM AAPCS; 6 args, `arg4`/`arg5` on stack; returns `1` on success, `0` if `source == 0`, `data == nullptr`, `frame == nullptr`, or `arg4 == nullptr`). Preserves `{r4, r6-r8, sb, lr}`.
- **Callers:** `nn_sdk_func_0032b5f8+0xe8` (`0x0032B6E0`).
- **Callees:**
  - `nn_sdk_func_0034ef48` / `AsdDecoder_Reset` (`0x0034EF48`, on `player->decoder` at `+0x158`).
  - `engine_func_002c541c` (`0x002C541C`, `(&player->sync, 1)`), `ui_func_002c3b00` (`0x002C3B00`, `player`), `nn_sdk_func_002c4244` (`0x002C4244`, `&player->sync`).
  - `engine_func_002c34a4` (`0x002C34A4`, `0x2000` B), `AsdMemory_func_002c23f8` (`0x002C23F8`, `0x18` B), `nn_sdk_func_002bcf34` (`0x002BCF34`).
  - `nn_sdk_func_002bce50` (`0x002BCE50`, thread `&player->thread` at `+0x28`, entry `0x0034FDA4`, priority `0x11`), `engine_func_002c5468` (`0x002C5468`).
- **Memory Effects:** Resets `S4Player` (`0x55C` B), allocates `g_S4Player.work_buffer` (`0x2000` B) and `g_S4Player.heap` (`0x18` B) at `0x0044D158`, creates player thread.
- **Readiness:** **Ready.**
