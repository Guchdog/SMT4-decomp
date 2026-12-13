# H18 Contract: `src/camp/` Subsystems (`camp_archive.cpp`, `camp_inventory.cpp`, `camp_party.cpp`, `compendium_search.cpp`, `unite.cpp`, `app_store.cpp`)

**Status:** Recon complete (verified against `extracted/exefs/code.bin` at image base `0x00100000` and `config/functions.csv`).

---

## 1. Skipped Functions (Existing `h18_<addr>_candidate.cpp`)

Four of the six `__attribute__((naked))` functions across the assigned `src/camp/` files already have candidate files in `experiments/semantic_equivalence/` and are skipped per assignment:

| File | Symbol | Address Span | Size | Candidate File |
|---|---|---|---|---|
| `src/camp/camp_inventory.cpp` | `Camp_ItemInventorySort` | `[0x002D966C, 0x002DAB44)` | 5,336 B | `experiments/semantic_equivalence/h18_002d966c_candidate.cpp` |
| `src/camp/compendium_search.cpp` | `Ui_DemonCompendiumSearch` | `[0x003B4BC0, 0x003B6150)` | 5,520 B | `experiments/semantic_equivalence/h18_003b4bc0_candidate.cpp` |
| `src/camp/unite.cpp` | `Unite_DrawAndCalc` | `[0x001DE238, 0x001DF5D4)` | 5,020 B | `experiments/semantic_equivalence/h18_001de238_candidate.cpp` |
| `src/camp/app_store.cpp` | `Ui_DemonicaAppStore` | `[0x00325478, 0x00326848)` | 5,072 B | `experiments/semantic_equivalence/h18_00325478_candidate.cpp` |

---

## 2. Remaining Naked Functions Summary

| File | Symbol | Address Span | Size | `code.bin` Offset | Callers / Refs | Readiness |
|---|---|---|---|---|---|---|
| `src/camp/camp_archive.cpp` | `Camp_DemonicaArchiveLoad` | `[0x00114374, 0x00115B74)` | 6,144 B | `0x014374` | 1 ptr ref (`0x002C4DF8` in `message_func_002c4c2c`), 0 `bl`/`b` | **Not ready** (signature/identity mismatch + 21 `non_matching` callees) |
| `src/camp/camp_party.cpp` | `Camp_SubModeProcess` | `[0x0032CB08, 0x0032FC54)` | 12,620 B | `0x22CB08` | 1 ptr ref (`0x0028AA3C` in `Camp_Init`), 0 `bl`/`b` | **Not ready** (monolithic 55-case dispatcher + 38 `non_matching` callees) |

---

## 3. `Camp_DemonicaArchiveLoad` (`0x00114374`, `src/camp/camp_archive.cpp:21`)

Full detailed contract is documented in [h18-camp-archive-contract.md](h18-camp-archive-contract.md). Key points:

- **Address Range:** `[0x00114374, 0x00115B74)` (`6,144` bytes = `0x1800`, `1,536` ARM words; `code.bin` offset `0x014374..0x015B74`).
- **Inline Data / Jump Tables:**
  - `3` ARM jump tables: `0x00114440..0x00114450` (5 cases on `*(u8*)(r4 + 0x7C)`), `0x00114610..0x00114620` (5 cases on `*(u8*)(r5 + 0x88)`), and `0x00114724..0x00114744` (9 cases on `*(u8*)(r4 + 0x08)`).
  - `19` literal-pool constants (`0x001149D4..0x001149F4` and `0x00115AA0..0x00115AC4`).
- **ABI & Signature Mismatch:**
  - `camp_archive.h` / `camp_archive.cpp` declare `void Camp_DemonicaArchiveLoad(CampArchiveWork*, const char*)` (with an unused placeholder `Camp_DemonicaArchiveLoad_Decompiled`).
  - Actual binary ABI is `extern "C" u32 fn(u32 task_handle)` — it is the **`"MESS_C"` `AsdTask_CreateCalc` callback** (`message.cpp`), looking up `Message* r4` via `ui_func_002c0ac8(task_handle)` (`0x002C0AC8`) and always returning `0u` (`mov r0, #0`).
  - Prologue: `push {r4-fp, lr}; vpush {d8}; sub sp, sp, #0xc`. Single epilogue at `0x00115B64..0x00115B70`.
- **Callers & Callees:**
  - `1` pointer ref at `0x002C4DF8` (`message_func_002c4c2c`, `src/engine/asd_text.cpp`).
  - `41` unique external `BL` callees (`20` `matching`, `21` `non_matching`).
- **Memory Effects:** Updates `Message` (`r4`), global `kCampPanelObjectTable` (`0x0043E188`), and BSS state `0x0049381C` when `*(u8*)(r4 + 0x08) == 1`.
- **Readiness:** **Not ready for direct drop-in C++ replacement** without reconciling the `(u32 task_handle) -> u32` ABI and staging/mocking its `21` `non_matching` callees.

---

## 4. `Camp_SubModeProcess` (`0x0032CB08`, `src/camp/camp_party.cpp:30`)

Full detailed contract is documented in [h18-camp-party-contract.md](h18-camp-party-contract.md). Key points:

- **Address Range:** `[0x0032CB08, 0x0032FC54)` (`12,620` bytes = `0x314C`, `3,155` ARM words; `code.bin` offset `0x22CB08..0x22FC54`).
- **Inline Data / Jump Tables:**
  - `55`-case jump table (`*(u32*)(r4 + 0x18) < 0x37`) at `0x0032CC7C..0x0032CD54` (`220` bytes).
  - Three inline literal pools (`0x0032DA38..0x0032DA48`, `0x0032EC4C..0x0032EC6C`, `0x0032FC48..0x0032FC50`).
- **ABI & Signature:**
  - `extern "C" u32 Camp_SubModeProcess(void* task_ctx)`: `r0` (`task_ctx`) is unused (overwritten by `g_CampWork = *(CampWork**)0x0043DA90`). Always returns `0u` (`mov r0, #0` at `0x0032FC40`).
  - Prologue: `push {r4-r12, lr}; sub sp, sp, #0x630` (`1,584`-byte frame). `0` VFP instructions, `0` `bx`/`blx` calls.
  - Note `Camp_SubModeProcess_Decompiled` (`camp_party.cpp:7-25`) is a placeholder that does not match `0x0032CB08`.
- **Callers & Callees:**
  - `1` pointer ref at `0x0028AA3C` inside `Camp_Init` (`0x0028A688`, registered as `"TMD CALC"` task).
  - `177` unique external `BL` callees (`139` `matching`, `38` `non_matching`).
- **Memory Effects:** Per-frame camp sub-mode state machine operating on `g_CampWork` (`0x0043DA90`), plus globals `0x00493784` (case `0x36`) and `0x0049F91C` (`g_MapRuntimeState`, case `0x2F`).
- **Readiness:** **Not ready for single-shot leaf conversion**; keep as a tracked non-leaf milestone target and decompose by sub-mode case groups once its `38` `non_matching` callees and `CampWork` layout are stabilized.
