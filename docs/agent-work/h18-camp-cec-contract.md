# H18 Contract: `src/camp/camp_cec.cpp` Naked Functions

Reconnaissance of the 4 remaining `__attribute__((naked))` functions in `src/camp/camp_cec.cpp`, verified directly against `extracted/exefs/code.bin` (image base `0x00100000`) and `config/functions.csv`.

---

## Summary Table

| Symbol | Address Range | Size (B) | `code.bin` Offset | `src/camp/camp_cec.cpp` Lines | Existing `*_Decompiled` Draft? |
|---|---|---:|---|---|---|
| `CampCec_func_001ffaf4` | `0x001FFAF4`–`0x001FFF20` | 1068 | `0x000FFAF4`–`0x000FFF20` | 424–461 | Yes (lines 294–420; **has 1 bug**, see §2.5) |
| `CampCecEdit_func_002d678c` | `0x002D678C`–`0x002D6CD8` | 1356 | `0x001D678C`–`0x001D6CD8` | 241–287 | Yes (lines 86–237) |
| `CampCecView_func_002d7410` | `0x002D7410`–`0x002D7804` | 1012 | `0x001D7410`–`0x001D7804` | 571–606 | Yes (lines 468–567) |
| `CampCecSetting_func_002f5bc0` | `0x002F5BC0`–`0x002F5DC0` | 512 | `0x001F5BC0`–`0x001F5DC0` | 615–713 | No (inline `.arm` asm only) |

All 4 functions are 32-bit ARM (no Thumb, no `blx`). All callees and callback pointers are 32-bit ARM.

---

## 1. `CampCecEdit_func_002d678c` (`0x002D678C`)

### 1.1 Identity & Bounds
- **Symbol**: `smt4::camp::CampCecEdit_func_002d678c(void* arg)` (`CampCecEdit_func_002d678c` in `config/functions.csv`, line 6153, `matching`, `camp`).
- **Virtual Address Range**: `0x002D678C` – `0x002D6CD8` (exclusive), `1356` bytes (`0x54C`, `339` ARM words).
- **`extracted/exefs/code.bin` Offset**: `0x001D678C` – `0x001D6CD8`.
- **Inline Literal Pool / Embedded Data**: `0x002D6B5C` – `0x002D6CB8` (contains `0x0043DAD0` [`g_CecEditWork`], source path `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\CampCec\\CampCecEdit.cpp"`, task names, 9 handler pointers, `"camp/CecEdit_scr.bf"`, `"camp/CecEdit_msg.mbm"`, `"camp/CecEdit_one_msg.mbm"`, `0.0f`, `0x646464FF`, `0x0000014A`). Code resumes at `0x002D6CB8`–`0x002D6CD4` for the loop increment and epilogue.

### 1.2 ABI, Signature, and Callers
- **Calling Convention**: ARM AAPCS (`push {r4, r5, r6, r7, r8, lr}; sub sp, sp, #0x10`, 16-byte stack frame).
- **Signature**: `void CampCecEdit_func_002d678c(void* arg)` (effectively `u8 arg`, since `r0` is saved to `r5` and only its low byte is stored via `strb r5, [r4, #0x129]`).
- **Return Value**: `void` (`pop {r4, r5, r6, r7, r8, pc}`).
- **Direct Callers in `code.bin`** (2):
  1. `0x001DBE1C` (inside `camp_func_001dbdb0` + `0x6C`): passes `r0 = 0` (`mov r0, #0`).
  2. `0x00200394` (inside `camp_func_00200064` + `0x330`): passes `r0 = 1` (`mov r0, #1`).

### 1.3 Memory & Struct Effects
Operates on `g_CecEditWork` (`0x0043DAD0`, `CecEditWork` in `include/camp/camp_cec.h`, size `0x160`):
1. If `g_CecEditWork == nullptr`, allocates `0x160` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x160, 1)` and stores to `g_CecEditWork`; zeroes `0x160` bytes via `AsdMem_Zero(work, 0x160)`.
2. Creates calc task (`work->calc_task` at `+0x000`) `"CampCecEdit Calc"` (prio `1`, cb `0x001C0DFC` [`CampCecEdit_Calc`]) and 5 draw tasks parented to `work->calc_task` (return values discarded):
   - `"CampCecEdit DrawUpLeft_b"` (`0x65`, cb `0x001EBCCC`)
   - `"CampCecEdit DrawUpRight_b"` (`0xCC`, cb `0x001EBCCC`)
   - `"CampCecEdit DrawUpLeft"` (`0x7D`, cb `0x001C0D9C`)
   - `"CampCecEdit DrawUpRight"` (`0xDB`, cb `0x001C0D9C`)
   - `"CampCecEdit DrawDown"` (`0xE6`, cb `0x00210D3C`)
3. Initializes scalar fields: `field_100 = -1`, `field_104 = 0`, `field_108 = -1`, `field_10c = 0`, `field_110 = -1`, `field_114 = -1`, `field_118 = 0`, `flag_128 = 1`, `arg_129 = (u8)arg`, `field_12a = 0`, `field_12c = 0`, `field_134 = 0`, `field_138 = 0x10`, `field_13c = 0`, `flag_141 = 0`, `field_144 = -0x38`, `field_148 = 0`, `field_150 = 0`, `field_154 = 0`, `field_158 = 0`, `field_15c = -1`.
4. Populates `handlers[0..8]` (`+0xB4..+0xD4`) and index table `field_d8..field_fc` (`+0xD8..+0xFC = {0, 1, 2, 9, 4, 5, 6, 7, 8, 3}`).
5. Binds `panel_base` (`+0x004` = `camp_func_0024abfc()`), `menu_root` (`+0x008` = `camp_func_0025487c()`), `text_block` (`+0x00C` = `CampCecDraw_func_00309db8()`), `list_block` (`+0x010` = `CampCecDraw_func_0031b9ac()`), calls `camp_func_0026f174(text_block, menu_root)` and `camp_func_0026f474(list_block, menu_root, work->one_msg_mbm)`.
6. Loads 3 tables via `script_vm_func_00297704`: `"camp/CecEdit_scr.bf"` -> `+0xA4`, `"camp/CecEdit_msg.mbm"` -> `+0xA8`, `"camp/CecEdit_one_msg.mbm"` -> `+0xAC`.
7. Creates `text_handle` (`+0xB0` = `AsdText_func_002bda1c(0)`), sets alpha `0xFF` (`0x002BDA10`), color `0x646464FF` and scale `0.0f` (`0x002BDA00`), plays SE `0xB1` (`0x002B8B78`).
8. Zeroes `rows[0..2]` (`+0x3C`, setting `field_04 = 0x14A`), `grid[0..1]` (`+0x14`), and `single` (`+0x8C`, setting `field_04 = 0x14A`) via `camp_func_002c3b44`.
9. Calls `camp_func_0026f084(camp_func_0024abfc(), script_vm_func_002b66ec())` and `camp_func_0026f018(camp_func_0024abfc())`.
10. Scans `0x18` slots at `camp_func_002a8a08() + 0x90F0` (`s8`), counting entries where `slot >= 0` and `camp_func_0029ee4c(camp_func_002a89e4(slot), 0xA) == 0` and `camp_func_0029ee4c(entry, 1) == 0` into `work->available_count` (`+0x11C`).

### 1.4 Callees (22 unique)
- `0x0024ABFC` `camp_func_0024abfc` (`matching`), `0x0025487C` `camp_func_0025487c` (`matching`), `0x0026F018` `camp_func_0026f018` (`matching`), `0x0026F084` `camp_func_0026f084` (`matching`), `0x0026F174` `camp_func_0026f174` (`matching`), `0x0026F474` `camp_func_0026f474` (`matching`), `0x00297704` `script_vm_func_00297704` (`non_matching`), `0x0029EE4C` `camp_func_0029ee4c` (`matching`), `0x002A89E4` `camp_func_002a89e4` (`matching`), `0x002A8A08` `camp_func_002a8a08` (`matching`), `0x002B66EC` `script_vm_func_002b66ec` (`matching`), `0x002B8B78` `script_vm_func_002b8b78` (`non_matching`), `0x002BDA00` `ui_func_002bda00` (`matching`), `0x002BDA10` `script_vm_func_002bda10` (`matching`), `0x002BDA1C` `AsdText_func_002bda1c` (`matching`), `0x002C3B44` `camp_func_002c3b44` (`matching`, falls through to `0x002C3B48` `engine_func_002c3b48`), `0x002C4B30` `engine_func_002c4b30` (`matching`), `0x002C4B84` `engine_func_002c4b84` (`matching`), `0x002C4C00` `camp_func_002c4c00` (`matching`), `0x002C5978` `engine_func_002c5978` (`matching`), `0x00309DB8` `CampCecDraw_func_00309db8` (`matching`), `0x0031B9AC` `CampCecDraw_func_0031b9ac` (`matching`).

---

## 2. `CampCec_func_001ffaf4` (`0x001FFAF4`)

### 2.1 Identity & Bounds
- **Symbol**: `smt4::camp::CampCec_func_001ffaf4(void* arg)` (`CampCec_func_001ffaf4` in `config/functions.csv`, line 2666, `matching`, `camp`).
- **Virtual Address Range**: `0x001FFAF4` – `0x001FFF20` (exclusive), `1068` bytes (`0x42C`, `267` ARM words).
- **`extracted/exefs/code.bin` Offset**: `0x000FFAF4` – `0x000FFF20`.
- **Inline Literal Pool / Embedded Data**: `0x001FFE24` – `0x001FFF20` (`0x0043DAA8` [`g_CecWork`], `0x00000D7C`, `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\CampCec\\CampCec.cpp"`, task names, 14 handler pointers + `0x00220EAC`, `"camp/CecMain_scr.bf"`, `"camp/CecMain_msg.mbm"`, `0x01000062`, `0x0000023D`, `0x001EC5F4`, `0x003F70E0`, `0x003F721C`, `0x003F71A0`).

### 2.2 ABI, Signature, and Callers
- **Calling Convention**: ARM AAPCS (`push {r4, r5, r6, r7, r8, lr}; sub sp, sp, #0x28`, 40-byte stack frame).
- **Signature**: `void CampCec_func_001ffaf4(void* arg)` (takes **0** actual arguments; `r0` is immediately overwritten at `0x001FFB08` by `ldr r0, [r8]`).
- **Return Value**: `void` (`pop {r4, r5, r6, r7, r8, pc}`).
- **Callers in `code.bin`**: Zero direct `b`/`bl`/`blx` callers or 32-bit word-aligned pointer references found in `extracted/exefs/code.bin` (likely invoked via a dispatch table or computed offset).

### 2.3 Memory & Struct Effects
Operates on `g_CecWork` (`0x0043DAA8`, `CecWork` in `include/camp/camp_cec.h`, size `0xD7C`):
1. If `g_CecWork == nullptr`, allocates `0xD7C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0xD7C, 1)` and stores to `g_CecWork`; zeroes `0xD7C` bytes via `AsdMem_Zero(work, 0xD7C)`.
2. Creates calc task (`work->calc_task` at `+0x000`) `"CampCec Calc"` (prio `1`, cb `0x0018B10C`) and 2 draw tasks parented to `work->calc_task`: `"CampCec DrawUpLeft"` (`0x7D`, cb `0x0018AF6C`) and `"CampCec DrawUpRight"` (`0xDB`, cb `0x0018AF6C`).
3. Sets `field_d24 = -1`, `state_d28 = 0`, `field_d2c = -1`, `field_d30 = -1`, `field_d34 = 0`.
4. Populates `handlers[0..13]` (`+0x008..+0x03C`) and `field_44 = 0x00220EAC` (`+0x044`). Note: `handlers[7..9]` are `camp_func_001dbdb0` (calls `CampCecEdit_func_002d678c`), `camp_func_001dc500` (calls `CampCecView_func_002d7410`), and `camp_func_00211400` (calls `CampCecSetting_func_002f5bc0`).
5. Selects `work->mode` (`+0xD5C`): `0` default, `1` if `camp_func_0035a238() != 0`, else `2` if `camp_func_0035a1a0() == 0`. Clears `flag_d64 = 0` (`+0xD64`).
6. **If `mode != 0`**: loads `"camp/CecMain_scr.bf"` -> `+0xCF4`, `"camp/CecMain_msg.mbm"` -> `+0xCF8`, sets `state_d28 = 0x0D`, and returns.
7. **If `mode == 0`**:
   - Plays SE `0x03`, sets `flag_d61 = 0`, `flag_d62 = 1`, `flag_d63 = 0`, plays SE `0xB9`.
   - Calls `camp_func_00257bf0(0)`, `ui_func_002d72c4(g_CecWork + 0xA0)`, `camp_func_001a7f30(0)`, `camp_func_002a0640(0x01000062, 0, 0x3C)`, `RunWin_Init()`, `camp_func_0032fef4()`, `ui_func_0026b7ec(2)`, `camp_func_002594cc(2)`.
   - Clears `flag_d65 = 0`, `field_d68 = 0`.
   - Allocates `0x1000`-byte `thread_buffer` (`+0xD78`) via `engine_func_002c34a4(0x100, 0x100, 0, 0x1000, 0x1000, 1)`.
   - Allocates `0x18`-byte `heap` (`+0xD6C`) via `AsdMemory_func_002c23f8(0x18)`, zeroes `0x11` bytes (`words[0..3] = 0`, `byte[0x10] = 0`), and calls `nn_sdk_func_002bcf34(heap, thread_buffer, 0x1000)`.
   - Spawns worker thread via `nn_sdk_func_002bce50(&work->thread_result, &desc, 0x001EC5F4, &thread_arg, heap[2] + heap[3], 0x11, -2, 0)` where `desc = {4, 0x003F70E0, 0x003F721C, 0x003F71A0}` and `thread_arg = work`.
   - If `(result & 0x7E00000) != 0x600000 && result < 0`, calls `engine_func_002c5468(result)`.

### 2.4 Callees (21 unique)
- `0x001A7F30` `camp_func_001a7f30` (`matching`), `0x002027DC` `RunWin_Init` (`non_matching`), `0x00257BF0` `camp_func_00257bf0` (`matching`), `0x002594CC` `camp_func_002594cc` (`matching`), `0x0026B7EC` `ui_func_0026b7ec` (`matching`), `0x00297704` `script_vm_func_00297704` (`non_matching`), `0x002A0640` `camp_func_002a0640` (`matching`), `0x002B8B78` `script_vm_func_002b8b78` (`non_matching`), `0x002BCE50` `nn_sdk_func_002bce50` (`matching`), `0x002BCF34` `nn_sdk_func_002bcf34` (`matching`), `0x002C23F8` `AsdMemory_func_002c23f8` (`non_matching`), `0x002C34A4` `engine_func_002c34a4` (`non_matching`), `0x002C4B30` `engine_func_002c4b30` (`matching`), `0x002C4B84` `engine_func_002c4b84` (`matching`), `0x002C4C00` `camp_func_002c4c00` (`matching`), `0x002C5468` `engine_func_002c5468` (`matching`), `0x002C5978` `engine_func_002c5978` (`matching`), `0x002D72C4` `ui_func_002d72c4` (`matching`), `0x0032FEF4` `camp_func_0032fef4` (`matching`), `0x0035A1A0` `camp_func_0035a1a0` (`matching`), `0x0035A238` `camp_func_0035a238` (`non_matching`).

### 2.5 Discrepancy in Existing Draft (`CampCec_func_001ffaf4_Decompiled`)
- At `0x001FFDC8`, `mvn r3, #1` sets `r3 = -2` (`0xFFFFFFFE`), and `stm r5, {r3, r6}` (`r5 = sp + 8`, `r6 = 0`) passes **8** arguments to `AsdThread_Create` (`0x002BCE50`): `(..., stack_size, 0x11, -2, 0)`. The existing draft at `src/camp/camp_cec.cpp:414–416` passes 7 arguments with `-1`, which must be updated to `(..., stack_size, 0x11, -2, 0)` (matching `AsdThread_Create`'s 8-arg signature).

---

## 3. `CampCecView_func_002d7410` (`0x002D7410`)

### 3.1 Identity & Bounds
- **Symbol**: `smt4::camp::CampCecView_func_002d7410(void* arg)` (`CampCecView_func_002d7410` in `config/functions.csv`, line 6157, `matching`, `camp`).
- **Virtual Address Range**: `0x002D7410` – `0x002D7804` (exclusive), `1012` bytes (`0x3F4`, `253` ARM words).
- **`extracted/exefs/code.bin` Offset**: `0x001D7410` – `0x001D7804`.
- **Inline Literal Pool / Embedded Data**: `0x002D7700` – `0x002D7804` (`0x0043DB10` [`g_CecViewWork`], `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\CampCec\\CampCecView.cpp"`, task names/callbacks, `"camp/CecEdit_one_msg.mbm"`, `0x0000014A`).

### 3.2 ABI, Signature, and Callers
- **Calling Convention**: ARM AAPCS (`push {r4, r5, r6, r7, lr}; sub sp, sp, #0x8c`, 140-byte stack frame for `u8 row_template[0x8C]`).
- **Signature**: `void CampCecView_func_002d7410(void* arg)` (takes **0** actual arguments; `r0` is immediately overwritten at `0x002D741C`).
- **Return Value**: `void` (tail-calls `Sound_PlaySE(0xB2)` via `b 0x002b8b78`).
- **Direct Callers in `code.bin`** (1):
  1. `0x001DC56C` (inside `camp_func_001dc500` + `0x6C`): `bl 0x002d7410` with no argument setup.

### 3.3 Memory & Struct Effects
Operates on `g_CecViewWork` (`0x0043DB10`, `CecViewWork` in `include/camp/camp_cec.h`, size `0x16C`):
1. If `g_CecViewWork == nullptr`, allocates `0x16C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x16C, 1)` and stores to `g_CecViewWork`; zeroes `0x16C` bytes via `AsdMem_Zero(work, 0x16C)`.
2. Creates calc task (`work->calc_task` at `+0x000`) `"CampCecView Calc"` (prio `1`, cb `0x001C0F14`) and 5 draw tasks parented to `work->calc_task`:
   - `"CampCecView DrawUpLeft_b"` (`0x65`, cb `0x001EC8C0`)
   - `"CampCecView DrawUpRight_b"` (`0xCC`, cb `0x001EC8C0`)
   - `"CampCecView DrawUpLeft"` (`0x81`, cb `0x001C0EB0`)
   - `"CampCecView DrawUpRight"` (`0xDF`, cb `0x001C0EB0`)
   - `"CampCecView DrawDown"` (`0xE6`, cb `0x00211484`)
3. Clears `field_13c`, `field_140`, `field_144`, `visible_count` (`+0x148`), `field_150`, `flag_164`, `flag_165`, `field_168` to `0`.
4. Loops `i = 0..11`, calling `camp_func_0026f25c(i)` and incrementing `visible_count` (`+0x148`) when `*(u16*)(row + 0x48) != 0`.
5. Loads `"camp/CecEdit_one_msg.mbm"` into `work->one_msg_mbm` (`+0x160`), sets `panel_base` (`+0x008` = `camp_func_0024abfc()`), `current_row` (`+0x00C` = `camp_func_0026f25c(field_13c)`).
6. Creates 3 `text_blocks[0..2]` (`+0x12C..+0x134` = `CampCecDraw_func_00309db8()`) and `list_block` (`+0x138` = `CampCecDraw_func_0031b9ac()`).
7. Binds `text_blocks[i]` to `camp_func_0026f25c(field_140 + i)` via `camp_func_0026f174` when `row->field_48 != 0` (`i = 0..2`).
8. Refreshes `current_row`, calls `camp_func_0026f474(list_block, current_row, one_msg_mbm)` and `camp_func_0030a818(current_row, row_template)`.
9. If `camp_func_0026f9f4(panel_base) != 0`, calls `camp_func_0026f084(panel_base, row_template)`, `camp_func_0026f018(panel_base)`, `camp_func_0026fa70(panel_base, 0)`, and sets `field_14c = field_13c`.
10. Zeroes `grid_a[0..1]` (`+0x0A0`) and `grid_b[0..4]` (`+0x0C8`, setting `field_04 = 0x14A`) via `camp_func_002c3b44`, then tail-calls `Sound_PlaySE(0xB2)`.

### 3.4 Callees (18 unique)
- `0x0024ABFC` `camp_func_0024abfc` (`matching`), `0x0026F018` `camp_func_0026f018` (`matching`), `0x0026F084` `camp_func_0026f084` (`matching`), `0x0026F174` `camp_func_0026f174` (`matching`), `0x0026F25C` `camp_func_0026f25c` (`matching`), `0x0026F474` `camp_func_0026f474` (`matching`), `0x0026F9F4` `camp_func_0026f9f4` (`matching`), `0x0026FA70` `camp_func_0026fa70` (`matching`), `0x00297704` `script_vm_func_00297704` (`non_matching`), `0x002B8B78` `script_vm_func_002b8b78` (`non_matching`), `0x002C3B44` `camp_func_002c3b44` (`matching`), `0x002C4B30` `engine_func_002c4b30` (`matching`), `0x002C4B84` `engine_func_002c4b84` (`matching`), `0x002C4C00` `camp_func_002c4c00` (`matching`), `0x002C5978` `engine_func_002c5978` (`matching`), `0x00309DB8` `CampCecDraw_func_00309db8` (`matching`), `0x0030A818` `camp_func_0030a818` (`matching`), `0x0031B9AC` `CampCecDraw_func_0031b9ac` (`matching`).

---

## 4. `CampCecSetting_func_002f5bc0` (`0x002F5BC0`)

### 4.1 Identity & Bounds
- **Symbol**: `smt4::camp::CampCecSetting_func_002f5bc0(void*)` (`CampCecSetting_func_002f5bc0` in `config/functions.csv`, line 6674, `matching`, `camp`).
- **Virtual Address Range**: `0x002F5BC0` – `0x002F5DC0` (exclusive), `512` bytes (`0x200`, `128` ARM words).
- **`extracted/exefs/code.bin` Offset**: `0x001F5BC0` – `0x001F5DC0`.
- **Inline Literal Pool / Embedded Data**: `0x002F5CF8` – `0x002F5DC0` (`0x0043DAF8` [`g_CecSettingWork`], `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\CampCec\\CampCecSetting.cpp"`, `0x001FFF64`, `"CampCecSetting Calc"`, `0x001FFF48`, `"CampCecSetting DrawUpLeft"`, `"CampCecSetting DrawUpRight"`, `"camp/CecSetting_scr.bf"`, `"camp/CecSetting_msg.mbm"`).

### 4.2 ABI, Signature, and Callers
- **Calling Convention**: ARM AAPCS (`push {r4, r5, r6, r7, r8, sb, lr}; sub sp, sp, #0x14`, 20-byte stack frame).
- **Signature**: `void CampCecSetting_func_002f5bc0(void* arg)` (takes **0** actual arguments; `r0` is immediately overwritten at `0x002F5BD0`).
- **Return Value**: `void` (tail-calls `Sound_PlaySE(0xE2)` via `b 0x002b8b78`).
- **Direct Callers in `code.bin`** (1):
  1. `0x00211474` (inside `camp_func_00211400` + `0x74`): `bl 0x002f5bc0` with no argument setup.

### 4.3 Memory & Struct Effects
Operates on `g_CecSettingWork` (`0x0043DAF8`, `CecSettingWork` in `include/camp/camp_cec.h`, size `0x44`):
1. If `g_CecSettingWork == nullptr`, allocates `0x44` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x44, 1)` and stores to `g_CecSettingWork`; zeroes `0x44` bytes via `AsdMem_Zero(work, 0x44)`.
2. Creates calc task (`work->calc_task` at `+0x000`) `"CampCecSetting Calc"` (prio `1`, cb `0x001FFF64` [`CampCecSetting_Calc`]) and 2 draw tasks parented to `work->calc_task`:
   - `"CampCecSetting DrawUpLeft"` (`0x81`, cb `0x001FFF48` [`CampCecSetting_DrawUp`])
   - `"CampCecSetting DrawUpRight"` (`0xDF`, cb `0x001FFF48` [`CampCecSetting_DrawUp`])
3. Loads 2 tables via `script_vm_func_00297704`:
   - `"camp/CecSetting_scr.bf"` -> `work->script_bf` (`+0x08`)
   - `"camp/CecSetting_msg.mbm"` -> `work->msg_mbm` (`+0x0C`)
4. Initializes fields:
   - `work->field_10 = 0`, `work->field_14 = 1`
   - `work->table_a[0..4] = {2, 3, 4, 5, 6}` (`+0x18..+0x28`)
   - `work->field_2c = 10` (`0xA`), `work->field_30 = 7`, `work->field_34 = 11` (`0xB`)
   - `work->field_38 = 0`, `work->field_3c = 2` (`u8`)
5. Tail-calls `Sound_PlaySE(0xE2)`.

### 4.4 Callees (6 unique)
- `0x00297704` `script_vm_func_00297704` (`non_matching`), `0x002B8B78` `script_vm_func_002b8b78` (`non_matching`), `0x002C4B30` `engine_func_002c4b30` (`matching`), `0x002C4B84` `engine_func_002c4b84` (`matching`), `0x002C4C00` `camp_func_002c4c00` (`matching`), `0x002C5978` `engine_func_002c5978` (`matching`).

---

## 5. Readiness for C++ Implementation

**All 4 functions are ready for C++ reconstruction** in `src/camp/camp_cec.cpp`:
1. **`CampCecSetting_func_002f5bc0`** (512 B) is the simplest (6 callees, no loops, linear initialization + tail call) and needs a C++ body written from scratch.
2. **`CampCecEdit_func_002d678c`** (1356 B) and **`CampCecView_func_002d7410`** (1012 B) already have accurate `*_Decompiled` drafts in `src/camp/camp_cec.cpp` ready for promotion/validation. (Note: `AsdWork_Zero` is called at `0x002C3B44`, which is a 4-byte `nop` falling through to `0x002C3B48`.)
3. **`CampCec_func_001ffaf4`** (1068 B) already has a `*_Decompiled` draft in `src/camp/camp_cec.cpp`, **except** `AsdThread_Create` (`0x002BCE50`) must pass 8 arguments `(..., stack_size, 0x11, -2, 0)` instead of 7 arguments with `-1`.
4. All 4 functions and all of their callees/callbacks are 32-bit ARM (no Thumb interworking hazards).
5. All `Cec*Work` struct layouts in `include/camp/camp_cec.h` match the observed offsets and sizes (`0x160`, `0xD7C`, `0x16C`, `0x44`).
