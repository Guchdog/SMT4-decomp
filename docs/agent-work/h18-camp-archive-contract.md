# `0x00114374` (`Camp_DemonicaArchiveLoad` / `"MESS_C"` Calc Callback) Contract

## Readiness & Recommendation

**Not ready for a direct drop-in C++ replacement without header/signature reconciliation and staged verification.**

1. **Identity & signature mismatch:** `src/camp/camp_archive.cpp` (lines 7-17) and `include/camp/camp_archive.h` (lines 11-23) misattribute `0x00114374` as `void Camp_DemonicaArchiveLoad(CampArchiveWork*, const char*)` with an unused `Camp_DemonicaArchiveLoad_Decompiled` stub (`work->load_state = 2`). In `extracted/exefs/code.bin`, `0x00114374` is actually the **`"MESS_C"` `AsdTask_CreateCalc` callback** from `c:\SMT4\XRD686\sdds4\program\font\message.cpp`, registered by `message_func_002c4c2c` (`0x002C4C2C`, `src/engine/asd_text.cpp`).
2. **Scale & dependencies:** The function is `6,144` bytes (`1,536` 32-bit words), has `3` ARM jump tables, `19` literal-pool constants (including VFP `f32` values), and `41` unique external `BL` callees (`20` `matching`, `21` `non_matching`).
3. **Recommended path:** Before converting to C++, reconcile the `extern "C"` ABI (`u32 fn(u32 task_handle)` returning `0u`, not `(CampArchiveWork*, const char*)`) or wrap via a thin ABI-preserving adapter, and validate against `extracted/exefs/code.bin` (`0x00114374..0x00115B73`) with mocked/stubbed `41` callees or staged bottom-up caller integration.

No compiler, build, or emulator run was performed in this recon pass.

---

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x00114374` (ARM state).
- **Exact bounds:** `0x00114374..0x00115B73` (`6,144` bytes = `0x1800` bytes = `1,536` 32-bit words).
- **Source state:** In `src/camp/camp_archive.cpp` (lines 21-216), `Camp_DemonicaArchiveLoad` is an `__attribute__((naked))` `asm volatile(...)` block of `1,536` `.word` directives (`6,144` bytes) that matches `extracted/exefs/code.bin` (`0x00014374..0x00015B73`) **byte-for-byte**.
- **Neighbors (`config/functions.csv`):**
  - Preceding: `AsdFile_func_00113d58` (`0x00113D58..0x00114373`, `1,564` B, `matching`, `src/engine/asd_file.cpp`).
  - Following: `func_00115b74` (`0x00115B74..0x00115BCF`, `92` B, `matching`, `src/engine/leaf_batch25_a.cpp`).

---

## ABI, Arguments, Return Value, and Register Usage

- **Effective ARM ABI:** `extern "C" u32 Camp_DemonicaArchiveLoad(u32 task_handle);`
  - `r0` (`task_handle`): Passed immediately at `0x00114380` to `ui_func_002c0ac8(task_handle)` (`0x002C0AC8`, `84` B, `matching`), which looks up the task's user context pointer (`Message*`, stored in `r4`).
  - `r1..r3`: Unused on entry (overwritten before any read).
  - Return (`r0`): Always `0u` via the single exit at `0x00115B64..0x00115B70` (`mov r0, #0`).
- **Prologue (`0x00114374..0x0011437C`):**
  - `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}`
  - `vpush {d8}`
  - `sub sp, sp, #0xc` (`12` bytes local stack scratch at `[sp, #0]` and `[sp, #4]`).
- **Epilogue (`0x00115B64..0x00115B70`):**
  - `add sp, sp, #0xc`
  - `mov r0, #0`
  - `vpop {d8}`
  - `pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`
- **Preserved state:** All callee-saved GPRs (`r4..r11`, `sp`) and `d8` (`s16..s17`).
- **Clobbered state:** `r0..r3`, `r12`, `lr`, `CPSR`, caller-saved VFP registers (`s0..s15`), plus memory effects on `Message` (`r4`), global table `0x0043E188`, and BSS state `0x0049381C`.

---

## Internal Control Flow, Jump Tables, and Struct Effects

### 1. Jump Tables (`3` tables)

| Switch PC | Index Register / Field | Bound | Table Range | Targets |
| :--- | :--- | :--- | :--- | :--- |
| `0x00114438` | `r0 = *(u8*)(r4 + 0x7C)` | `< 5` | `0x00114440..0x00114450` | `0->0x1145F8`, `1->0x114454`, `2->0x1145F8`, `3->0x1144A0`, `4->0x114484` |
| `0x00114608` | `r0 = *(u8*)(r5 + 0x88)` | `< 5` | `0x00114610..0x00114620` | `0->0x114704`, `1->0x114624`, `2->0x114704`, `3->0x11466C`, `4->0x1146EC` |
| `0x0011471C` | `r0 = *(u8*)(r4 + 0x08)` | `< 9` | `0x00114724..0x00114744` | `0->0x1158D4`, `1->0x114748`, `2->0x114EC8`, `3->0x115400`, `4->0x1156B4`, `5->0x1158D4`, `6->0x114E94`, `7->0x115804`, `8->0x115850` |

### 2. Literal Pool Constants (`19` entries)

- `0x001149D4..0x001149F4`: `0x66666667` (div-by-10 magic), `0x0043E188` (`kCampPanelObjectTable`), `0x01000170`, `0x3B9AC9FF` (`999,999,999`), `0x0000CCCD` (div-by-10/fixpoint magic), `0x3F800000` (`1.0f`), `0x00000000` (`0.0f`), `0x0049381C` (BSS state), `0x0100016C`.
- `0x00115AA0..0x00115AC4`: `0x0100016D`, `0x0100016E`, `0x0000FFFF`, `0x0000051F`, `0x01000183`, `0x41200000` (`10.0f`), `0x41A00000` (`20.0f`), `0x41200000` (`10.0f`), `0xC0000000` (`-2.0f`), `0x0049381C`.

### 3. Memory & Struct Effects

- **Global `0x0043E188` (`kCampPanelObjectTable`):**
  - Reads `*(void**)(0x0043E188 + 0x04)` and `r5 = *(u8**)(0x0043E188 + 0x08)`.
  - Pre-switch block (`0x001143A4..0x00114700`) runs **only if `r5 == r4`**:
    - Updates `r4 + 0x7E0` (`ui_func_002bf9f0`) and `r4 + 0x82` (`s8`).
    - Updates `r5 + 0xA0` based on `*(s8*)(r5 + 0x754 + 0x8A)`? (specifically `r5 + 0x754 + 0x8A` at `0x00114418..0x0011442C`? Wait: `r5 + 0x400 + 0x354 + 0x8A` = `r5 + 0x7DE`).
    - Runs `r4 + 0x7C` jump table (5 states: numeric counter/value tweening on `r4 + 0x64..+0x78` and sub-object `r4 + 0x754`).
    - Runs `r5 + 0x88` jump table (5 states: float/u16 tweening on `r5 + 0x84..+0x98` and sub-object `r5 + 0x984`).
- **Main `Message` object (`r4`) in `r4 + 0x08` jump table (`0x00114704..0x001159D8`):**
  - Reads/writes fields at `+0x04` (sub-object pointer), `+0x08` (state `u8`), `+0x09` (mode/kind `u8`), `+0x0C` (flags `u32`), `+0x18`, `+0x1C`, `+0x20`, `+0x24`, `+0x28`, `+0x2C`, `+0x2F..+0x33`, `+0x35`, `+0x36`, `+0x56..+0x5C` (`u16`/`s16`), `+0x5E`, `+0x5F`, `+0x60`, `+0x83`, `+0xA12`, `+0xA26`.
  - Also operates on array/sub-object entries indexed by `r4 + 0x24` (`+0x37`, `+0x41`, `+0x198`, etc.) and `r4 + 0xA12`..`+0xA26`.
- **Global BSS `0x0049381C` (`0x00115A00..0x00115B60`, when `r4 != nullptr && *(u8*)(r4 + 0x08) == 1`):**
  - Reads/writes `+0x00` (`u32` counter), `+0x04` (`s32` timer `0..0x3C`), `+0x08` (`f32` via `func_002c55e4`), `+0x0C` (`u8`), `+0x0D` (`u8`), `+0x0E` (`u8`).

---

## Callers and Callees

### Callers (aligned scan of `extracted/exefs/code.bin`)

- **Indirect callback registration:** `0x002C4DF8` inside `message_func_002c4c2c` (`0x002C4C2C`, `src/engine/asd_text.cpp`) holds `.word 0x00114374` and passes it to `AsdTask_CreateCalc("MESS_C", ...)` (`0x002C5978`).
- **Direct branches:** Zero `BL` or `B` instructions in `extracted/exefs/code.bin` target `0x00114374`.

### Callees (`41` unique external `BL` targets)

| Address | Name | Module | Status | Size | Source |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0x00124248` | `engine_func_00124248` | `engine` | `non_matching` | 624 B | `src/engine/leaf_batch46_a.cpp` |
| `0x001244B8` | `func_001244b8` | `unknown` | `matching` | 48 B | `src/engine/leaf_batch22_a.cpp` |
| `0x00125F7C` | `func_00125f7c` | `unknown` | `matching` | 88 B | `src/engine/leaf_batch25_a.cpp` |
| `0x00126430` | `func_00126430` | `unknown` | `matching` | 20 B | `src/engine/leaf_matching.cpp` |
| `0x00126920` | `ui_func_00126920` | `ui` | `non_matching` | 792 B | `src/engine/leaf_batch45_a.cpp` |
| `0x002B8574` | `func_002b8574` | `unknown` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002B8584` | `engine_func_002b8584` | `engine` | `matching` | 56 B | `src/engine/leaf_batch39_b.cpp` |
| `0x002B85BC` | `ui_func_002b85bc` | `ui` | `non_matching` | 472 B | `src/engine/leaf_batch44_c.cpp` |
| `0x002B8794` | `camp_func_002b8794` | `camp` | `non_matching` | 304 B | `src/engine/leaf_batch41_a.cpp` |
| `0x002B88C4` | `camp_func_002b88c4` | `camp` | `non_matching` | 220 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002B89A0` | `camp_func_002b89a0` | `camp` | `non_matching` | 52 B | `src/engine/leaf_batch26_b.cpp` |
| `0x002B89D4` | `script_vm_func_002b89d4` | `script_vm` | `matching` | 40 B | `src/engine/leaf_batch26_b.cpp` |
| `0x002B89FC` | `battle_func_002b89fc` | `battle` | `non_matching` | 132 B | `src/engine/leaf_batch30_c.cpp` |
| `0x002B8A80` | `battle_func_002b8a80` | `battle` | `matching` | 92 B | `src/engine/leaf_batch29_b.cpp` |
| `0x002B8ADC` | `ui_func_002b8adc` | `ui` | `non_matching` | 104 B | `src/engine/leaf_batch30_b.cpp` |
| `0x002B8B44` | `battle_func_002b8b44` | `battle` | `matching` | 16 B | `src/engine/leaf_batch38_a.cpp` |
| `0x002B8B78` | `script_vm_func_002b8b78` | `script_vm` | `non_matching` | 340 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002B8CCC` | `camp_func_002b8ccc` | `camp` | `matching` | 24 B | `src/engine/leaf_batch22_b.cpp` |
| `0x002B8CE4` | `camp_func_002b8ce4` | `camp` | `non_matching` | 64 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002B8D24` | `battle_func_002b8d24` | `battle` | `non_matching` | 360 B | `src/engine/leaf_batch46_a.cpp` |
| `0x002B8E8C` | `camp_func_002b8e8c` | `camp` | `matching` | 380 B | `src/engine/leaf_batch41_c.cpp` |
| `0x002B9008` | `camp_func_002b9008` | `camp` | `non_matching` | 36 B | `src/engine/leaf_batch23_b.cpp` |
| `0x002B902C` | `ui_func_002b902c` | `ui` | `non_matching` | 104 B | `src/engine/leaf_batch30_b.cpp` |
| `0x002B9094` | `camp_func_002b9094` | `camp` | `matching` | 20 B | `src/engine/leaf_batch21_b.cpp` |
| `0x002B90A8` | `camp_func_002b90a8` | `camp` | `matching` | 24 B | `src/engine/leaf_batch22_b.cpp` |
| `0x002B90C0` | `func_002b90c0` | `unknown` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002B90D0` | `func_002b90d0` | `unknown` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002B90E0` | `script_vm_func_002b90e0` | `script_vm` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002B90F0` | `func_002b90f0` | `unknown` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002B9100` | `camp_func_002b9100` | `camp` | `matching` | 196 B | `src/engine/leaf_batch42_c.cpp` |
| `0x002B91C4` | `script_vm_func_002b91c4` | `script_vm` | `non_matching` | 92 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002B9220` | `camp_func_002b9220` | `camp` | `non_matching` | 252 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002BC200` | `camp_func_002bc200` | `camp` | `matching` | 16 B | `src/engine/leaf_batch34_b.cpp` |
| `0x002BC210` | `script_vm_func_002bc210` | `script_vm` | `matching` | 92 B | `src/engine/leaf_batch29_b.cpp` |
| `0x002BC26C` | `camp_func_002bc26c` | `camp` | `matching` | 88 B | `src/engine/leaf_batch29_b.cpp` |
| `0x002BF9F0` | `ui_func_002bf9f0` | `ui` | `non_matching` | 664 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002C0AC8` | `ui_func_002c0ac8` | `ui` | `matching` | 84 B | `src/engine/leaf_batch28_b.cpp` |
| `0x002C17D4` | `ui_func_002c17d4` | `ui` | `non_matching` | 92 B | `src/engine/leaf_batch32_c.cpp` |
| `0x002C1830` | `camp_func_002c1830` | `camp` | `non_matching` | 504 B | `src/engine/leaf_batch40_a.cpp` |
| `0x002C4BF0` | `ui_func_002c4bf0` | `ui` | `matching` | 16 B | `src/engine/leaf_matching.cpp` |
| `0x002C55E4` | `func_002c55e4` | `unknown` | `matching` | 64 B | `src/engine/leaf_batch16_a.cpp` |
