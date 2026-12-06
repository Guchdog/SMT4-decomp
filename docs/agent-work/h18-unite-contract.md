# H18 Contract: `Unite_DrawAndCalc` (`0x001DE238`)

## 1. Identity & Bounds

- **Symbol**: `smt4::camp::Unite_DrawAndCalc(void*)` (`Unite_DrawAndCalc` in `config/functions.csv`)
- **Virtual Address Range**: `0x001DE238` – `0x001DF5D4` (exclusive)
- **Size**: `5020` bytes (`0x139C` bytes, `1255` 32-bit ARM words)
- **`extracted/exefs/code.bin` File Offset**: `0x000DE238` – `0x000DF5D4` (image base `0x00100000`)
- **`src/camp/unite.cpp` Location**: Lines `712`–`1029` (`__attribute__((naked)) void Unite_DrawAndCalc(void*)`)
  - **Note on existing stub**: `Unite_DrawAndCalc_Decompiled(void* arg)` at `src/camp/unite.cpp:69–108` is an unrelated placeholder stub (it references `ui::UiGpu_BeginPass` / `UiSprite_DrawPanelDirect`) and does **not** correspond to `0x001DE238`.
- **Inline Literal Pools / Embedded Data**:
  - `0x001DED80` – `0x001DEDC4` (includes `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\Unite\\Unite.cpp"` at `0x001DED90`, `0x0040333C`, `0x00989680`, `0x0043DD68`, `0x000006D9`, `0x00009464`)
  - `0x001DF59C` – `0x001DF5D4` (line numbers `0x894`, `0x8DB`, comparator function pointers, mask `0x0001FFFC`, offset `0x00006670`)

## 2. ABI, Signature, and Callers

- **Calling Convention**: ARM AAPCS (`push {r4-r11, lr}; sub sp, sp, #0xAC`, 172-byte stack frame; ARM mode).
- **Signature**: `void Unite_DrawAndCalc(void* arg)`
  - `r0` (`arg`): `UniteWork* work` (passed via `cb_arg = work` when `Unite_Setup` spawns the thread).
  - **Return value**: `void` (returns only when `*(volatile u8*)(work + 0x95E0) != 0`).
- **Callers / References in `code.bin`**:
  - Zero direct `bl`/`blx` callers.
  - **1 pointer reference**: `0x001F3390` in `Unite_Setup` (`0x001F2F58 + 0x438`), loaded at `0x001F30F0` and passed as the thread entry function to `func_002bce50(work + 0x95E8, desc, 0x001DE238, &cb_arg, end_addr, 0x11, -2, 0)` (stack `0x1000`, priority `0x11`, core `-2`).
  - `Unite_DrawAndCalc` is therefore a **background worker thread** for Cathedral of Shadows fusion search/calculation, not a per-frame `AsdTask` callback.

## 3. Control Flow & Semantics

The thread runs a `while (*(volatile u8*)(work + 0x95E0) == 0)` loop, sleeping `10 ms` (`camp_func_002bb490(0x00989680ULL)`) on each idle/waiting iteration:

1. **Active-work check**:
   - Reads `cfg = camp_func_002a0fac()` (`filter = cfg + 0x1C`).
   - Requires `work->mode` (`*(u32*)(work + 0x400)`) to be `2`, `5`, or `6` **and** `work->search_pending` (`*(volatile u8*)(work + 0x9450)`) `!= 0`. Otherwise sleeps `10 ms` and loops.
2. **Filter & Capacity Setup**:
   - Calls `camp_func_003c9180(work->calc)` (`*(void**)work`).
   - Sets `work->max_results` (`*(u32*)(work + 0x5B0)`) = `0x12C` (`300`).
   - **If `mode == 5`**: configures fusion calculator filters from `cfg + 0x1C`:
     - `camp_func_003c8fc8` (slot 0 demon id `s16` at `+0x00`), `camp_func_003c9314` (slot 1 demon id `s16` at `+0x02`), `camp_func_003c91dc` (`s16` at `+0x08`), `camp_func_003c8de0` (`u16` at `+0x0A`), `camp_func_003c996c` (`s8` at `+0x15` via `u32` table `0x0040333C[idx]`), bytes `calc + 0x142`, `calc + 0x17C`, `calc + 0x17D` from `+0x14`, `+0x16`, `+0x17`, `camp_func_003c9328` (`s16` at `+0x0E` with `(val & 0x3FF) | 0x1400`), `camp_func_003c91f0` (`u16` at `+0x0C`).
   - **Else if `mode == 2`**: clears all calculator filters to defaults (`-1`/`0`/`false`) and sets `work->max_results = 0x7D0` (`2000`).
   - Clears `work->result_count` (`*(u32*)(work + 0x5B4) = 0`), `work->unique_count` (`*(u32*)(work + 0x6670) = 0`), zeroes `work + 0x1390` (`0x3E80` bytes = `2000 * 8` bytes via `engine_func_002c4b30`), and clears `work->progress` (`*(u32*)(work + 0x5B8) = 0`).
3. **Fusion Pair Enumeration** (stores 8-byte entries in `work + 0x1390` while `result_count < max_results` and `search_pending != 0`):
   - **Branch A (`filter[+0x13] == 0 || mode == 2`)**: Double loop over stock/party demon indices `i, j` (`0 .. camp_func_002a8a1c() - 1`, `j = i + 1 ..`), looking up `camp_func_002a8a08()` + `0x90F0`, `camp_func_002a89e4`, skipping flags `0xA` and `2` via `camp_func_0029ee4c`, calling `camp_func_00269e28`, `camp_func_002629a8` for slots `0` and `1`, setting bitfields in `work + 0x1390[result_count]`, and calling `camp_func_002626fc(calc, id1, id2, &entry)`. Increments `result_count` on non-zero return. Throttles with `camp_func_002bb490(0x989680)` while `*(volatile u32*)(work + 0x5BC) < 0x1E`.
   - **Branch B (`filter[+0x13] != 0 && mode != 2 && filter[+0x00] >= 0`)**: Fixes demon 1 (`filter[+0x00]`), computes level window `[max(1, min_lv - 10), min(76, max_lv - 10)]` using `camp_func_0029e080()` and `work + 0x9464`, and loops `demon2` over `0 .. 0x4B0` (`camp_func_0029ed08`, `camp_func_002b0824`, `camp_func_002883bc` level check if `filter[+0x17] > 0`, `camp_func_002626fc`).
   - **Branch C (`filter[+0x13] != 0 && mode != 2 && filter[+0x00] < 0`)**: Sets `max_results = 0x7D0` if `calc[0x118] != 0` or `filter[+0x17] > 0`; allocates a `0xA00`-byte temporary `u16` buffer (`engine_func_002c54f0`), queries matching compendium demons via `camp_func_003c97b8`, enumerates pairs `(i, j)` within level bounds (`ui_func_002c0b94()` + `0xC170 + id * 0x34`), writes `work + 0x1390`, increments `work + 0x5B8`, frees buffer (`engine_func_002c4360`), and waits for `*(volatile u32*)(work + 0x5BC) >= 0x1E`.
4. **Post-Enumeration Filtering & Sorting** (if `search_pending != 0` and `0 < result_count < max_results`):
   - **If `mode == 2`**: Calls `script_vm_func_002899c4(0x461, 0, 1)`, sorts `work + 0x1390` with `camp_func_002b7f08(..., count, 8, 0x002DCF34)`, and copies up to `3` distinct demon IDs (matching `(hi & 0x1FFFC) != 0`) into `work + 0x9438` (`u64[3]`).
   - **Else if `filter[+0x17] > 0`**: Compacts `work + 0x1390` in-place (allocating temporary `result_count * 8` bytes) keeping entries where `Battle_GetTalkEntry(result_id)[3] > player_lv - 10` (`script_vm_func_002b66ec()` + `0x76`), then sorts with `0x002DCF34`.
   - **Else**: Sorts `work + 0x1390` with `0x002D0498`.
5. **Unique Result ID Extraction, Secondary Sort, & UI List Refresh**:
   - Deduplicates result demon IDs (`u16`) from `work + 0x1390` into `work + 0x6278` and updates `work + 0x6670` (capped at `0xA` if `filter[+0x17] > 0`).
   - Updates cursor/list panels at `work + 0x61B0` and `work + 0x6214` via `camp_func_0029fae8`.
   - If `mode != 2`, calls `camp_func_0029e19c(*(s16*)(work + 0x6278), 0)` and `camp_func_0029d924(1)`.
   - Sorts `work + 0x6278` (`u16` elements, size `2`) using `camp_func_002a0fac()` sort byte (`+0x12` if `work[0x420] == 1`, else `+0x11`), selecting ascending/descending (`bit 7`) and comparator (`1`: `0x00207280`/`0x002E4ABC`; `2`: `0x001D1C78`/`0x002C6E04`; `0x31`: `0x00219624`/`0x002F2878`; `3`: `0x001F643C`/`0x002DCEAC`).
   - If `mode == 5 && search_pending != 0`: writes `*(u32*)(work + 0x9460) = (result_count >= max_results) ? 0xC : 2`.
   - Clears `*(volatile u8*)(work + 0x9450) = 0` and sleeps `10 ms`.

## 4. Callees (33 unique functions)

- **System / Memory / Threading**: `camp_func_002bb490` (`nn::os::Thread::Sleep`), `engine_func_002c54f0` (`AsdMem_Alloc`), `engine_func_002c4360` (`AsdMem_Free`), `engine_func_002c4b30` (`AsdMem_Zero`), `camp_func_002b7f08` (`qsort`, Thumb).
- **Camp / Fusion Core**: `camp_func_002a0fac`, `camp_func_002a89e4`, `camp_func_002a8a08`, `camp_func_002a8a1c`, `camp_func_0029ee4c`, `camp_func_0029e080`, `camp_func_0029ed08`, `camp_func_002b0824`, `camp_func_002883bc`, `camp_func_002b9364` (`Battle_GetTalkEntry`), `camp_func_00269e28`, `camp_func_002629a8`, `camp_func_002626fc`, `camp_func_0029fae8`, `camp_func_0029e19c`, `camp_func_0029d924`.
- **Fusion Calculator (`work[0]`)**: `camp_func_003c9180`, `camp_func_003c8fc8`, `camp_func_003c9314`, `camp_func_003c91dc`, `camp_func_003c8de0`, `camp_func_003c996c`, `camp_func_003c9328`, `camp_func_003c91f0`, `camp_func_003c97b8`.
- **Script / UI**: `script_vm_func_002899c4`, `script_vm_func_002b66ec`, `ui_func_002c0b94`.
- **Qsort Comparators (function pointers)**: `0x002DCF34`, `0x002D0498`, `0x00207280`, `0x002E4ABC`, `0x001D1C78`, `0x002C6E04`, `0x00219624`, `0x002F2878`, `0x001F643C`, `0x002DCEAC`.

## 5. Readiness for C++ Implementation

**Ready for C++ reconstruction**, with the following notes:
1. All 33 callees and all 10 qsort comparator addresses are identified; `camp_func_002b7f08` is Thumb (`0x002B7F08`) and requires proper ARM/Thumb interworking when called.
2. `work + 0x95E0` (stop flag), `work + 0x9450` (search pending flag), and `work + 0x5BC` (progress/throttle counter) are read across threads and should be accessed via `volatile` (or atomic loads/stores) in C++ to prevent compiler hoisting out of polling loops.
3. The existing `Unite_DrawAndCalc_Decompiled` stub (`src/camp/unite.cpp:69–108`) is unrelated and should not be used as a starting point.
4. For differential/unit testing, the 10 ms sleep (`camp_func_002bb490`) and infinite loop (`work + 0x95E0`) can be exercised with a mock/controlled `UniteWork` where `work + 0x95E0` is set after one pass or via a bounded test harness.
