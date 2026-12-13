# H18 Contract: `src/camp/` Extras (`camp.cpp`, `camp_main.cpp`, `camp_cec.cpp`)

**Status:** Recon complete (verified against `extracted/exefs/code.bin` at image base `0x00100000` and `config/functions.csv`).

---

## 1. Skipped Functions (Existing `h18_<addr>_candidate.cpp`)

All remaining `__attribute__((naked))` functions in `src/camp/camp.cpp`, `src/camp/camp_cec.cpp`, and `Camp_DrawStereoViews` in `src/camp/camp_main.cpp` already have candidate files in `experiments/semantic_equivalence/` and are skipped per assignment:

- **`src/camp/camp.cpp`** (see [h18-camp-contract.md](h18-camp-contract.md)):
  - `Camp_Init` (`0x0028a688`, `1284` B) — `h18_0028a688_candidate.cpp`
  - `Camp_Calc` (`0x0028ab8c`, `3796` B) — `h18_0028ab8c_candidate.cpp`
  - `PartyPanel_DrawAndCalc` (`0x0028ba60`, `1608` B) — `h18_0028ba60_candidate.cpp`
- **`src/camp/camp_cec.cpp`** (see [h18-camp-cec-contract.md](h18-camp-cec-contract.md)):
  - `CampCec_func_001ffaf4` (`0x001ffaf4`, `1068` B) — `h18_001ffaf4_candidate.cpp`
  - `CampCecEdit_func_002d678c` (`0x002d678c`, `1356` B) — `h18_002d678c_candidate.cpp`
  - `CampCecView_func_002d7410` (`0x002d7410`, `1012` B) — `h18_002d7410_candidate.cpp`
  - `CampCecSetting_func_002f5bc0` (`0x002f5bc0`, `512` B) — `h18_002f5bc0_candidate.cpp`
- **`src/camp/camp_main.cpp`** (partial):
  - `Camp_DrawStereoViews` (`0x0019a3ec`, `12900` B) — `h18_0019a3ec_candidate.cpp`

---

## 2. Remaining Naked Function: `Camp_MainProc` (`0x0017fe9c`, `src/camp/camp_main.cpp:39`)

Full detailed contract is already documented in [h18-camp-main-contract.md](h18-camp-main-contract.md) §1. Summary for Wave 2:

- **Address Range:** `0x0017fe9c` – `0x00186948` (`27308` bytes = `0x6aac`, `6827` ARM words; `code.bin` offset `0x0007fe9c`–`0x00086948`).
- **Inline Data / Jump Tables:**
  - Primary 36-case jump table (`mode = *(u32*)(work + 0x400)`, `0x00..0x23`): `0x001801f8`–`0x00180288`.
  - Sub-switch jump tables: `0x00180e70`–`0x00180e90` (8 cases) and `0x00181558`–`0x00181570` (6 cases).
  - Asset strings: `"camp/jakyou.bcenv"` (`0x001803e8`), `"camp/jakyou_all.bam"` (`0x00184c0c`), `"camp/jakyou_all_mido.bam"` (`0x0018630c`).
- **ABI & Signature:** `pcs("aapcs")` at function boundary (`push {r4-r12, lr}; vpush {d8}; sub sp, sp, #0x1240`).
  - `int Camp_MainProc(void* arg)`: `r0` (`arg`) is ignored; loads `work = *(UniteWork**)0x0043DD68`. Both epilogues (`0x001801e0`, `0x00186938`) return `0` in `r0`.
- **Callers (`1` pointer ref, `0` direct `bl`):** `Unite_Setup` (`0x001f2f58+0x410` at `0x001f3368`, registered as `"Unite Calc"` task).
- **Callees:** `162` unique ARM direct callees, `1` Thumb callee (`camp_func_002b7f08` / `qsort` at `0x002b7f08` via `blx #0x2b7f0a` at `0x0018180c` and `0x00183dec`), and `3` indirect `blx r1` VFP camera-tween callbacks (`float (*)(void*, float, float, float)` at `0x00180140`, `0x00185ff8`, `0x0018625c`).
- **Memory Effects:** Cathedral of Shadows (Unite) per-frame state machine (`work = *(UniteWork**)0x0043DD68`), updating UI panels (`work+0x24`, `0xB0`, `0x13C`, `0x254`), handling fusion/compendium/skill-inherit/Mido dialog states (`0x00..0x23`), and advancing frame counter `work+0x3FC`.
- **Readiness:** **Ready for C++ reconstruction** (note `Camp_MainProc_Decompiled` stub at `camp_main.cpp:7-20` is a placeholder and does not match the binary). Must preserve Thumb interworking for `qsort` (`0x002b7f08`) and the 3 `aapcs-vfp` indirect camera-tween callbacks.
