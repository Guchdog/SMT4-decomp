# H18 Candidate: `PartyPanel_DrawAndCalc` (`0x0028ba60`)

## Summary

- **Pinned symbol:** `PartyPanel_DrawAndCalc` (`0x0028ba60`, `1608` bytes in `extracted/exefs/code.bin`)
- **Candidate:** `h18_0028ba60_candidate(u32 flag)` in [`experiments/semantic_equivalence/h18_0028ba60_candidate.cpp`](../../experiments/semantic_equivalence/h18_0028ba60_candidate.cpp) (`1736` bytes compiled with `clang++ --target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -Oz`)
- **Differential runner:** [`tools/h18_0028ba60_experiment.py`](../../tools/h18_0028ba60_experiment.py)
- **Tests:** [`tests/test_h18_0028ba60_experiment.py`](../../tests/test_h18_0028ba60_experiment.py) (`3 passed`)

## Implemented Behavior

Following [`docs/agent-work/h18-camp-contract.md`](h18-camp-contract.md):

1. Allocates `PartyPanelWork` (`0x17F8` bytes) at `g_PartyPanelWork_0043dcf0` (`0x0043DCF0`) via `engine_func_002c4b84(0x100, 0x100, 0, 0x17F8, 1)` when null, then zeroes it with `engine_func_002c4b30`.
2. Copies `camp_func_002a0fac()[0x40]` to `work[0x42]`, creates `"TMD CALC"` (`engine_func_002c5978`) and `"TMD DDRAW"` (`camp_func_002c4c00`) tasks, loads `"camp/partypanel.mbm"` and `"camp/partypanel.bf"` (`script_vm_func_00297704`), and calls `Status_Init()`.
3. Branches on `flag`: nonzero calls `ui_func_0029eb14(1)` and `camp_func_0029ea28()`; zero calls `ui_func_0029eb14(0)`.
4. Allocates and constructs the `0x180`-byte `UniteCtrl_func_003c9ebc` object at `work + 0x115C` (`obj[0x142] = 1`), then allocates `28` `0x54`-byte slot objects (`work + 0x6C8`, `3` at `work + 0x6CC`, `24` at `work + 0x6D8`) and calls `camp_func_0026bed8()`.
5. Initializes sprite group `work + 0x48` (`camp_func_002c3344`, `camp_func_002c32f8`), registers `11` sprites (`camp_func_002bdb2c` with `f32 scale = 1.0f` in `s0`, plus `camp_func_002bf030` / `camp_func_002bdac0`), initializes `6` scroll/list widgets (`camp_func_0029fae8`) using `party[0x910B]` and `work + 0x2C`, and clears `work + 0x670`, `work + 0x674`, `work + 0x6BC`, and `work[0x44]`.

## Offline Validation & Negative Controls

`tools/h18_0028ba60_experiment.py` runs `0x0028ba60` vs `h18_0028ba60_candidate` in Unicorn (`UC_CPU_ARM_11MPCORE`, VFPv2 enabled) with all 21 external callees hooked and stubbed:

- **Vectors (4/4 matched):**
  - `flag=0, camp_ctx[0x40]=0, party_count=5, preallocated_work=False` (74 callee calls)
  - `flag=1, camp_ctx[0x40]=1, party_count=12, preallocated_work=False` (75 callee calls)
  - `flag=0xFFFFFFFF, camp_ctx[0x40]=0, party_count=16, preallocated_work=True` (74 callee calls)
  - `flag=1, camp_ctx[0x40]=0, party_count=0, preallocated_work=False` (75 callee calls)
- **Checks per vector:** exact callee sequence + ABI arguments (including stack arguments, `s0`, and C strings), `0x17F8`-byte `PartyPanelWork` memory parity, `0x0043DCF0` pointer parity, all `29` heap-allocated object snapshots, and `r4..r11` / `sp` ABI preservation.
- **Compiled mutant negative controls (2/2 detected):**
  - `h18_0028ba60_mutant_flag_invert` (`1736` B): inverts `flag != 0` branch; detected via callee trace divergence.
  - `h18_0028ba60_mutant_slot_count` (`1724` B): allocates `23` instead of `24` stock slots; detected via callee trace and `PartyPanelWork` memory divergence.

## Verification Commands

- `python tools/h18_0028ba60_experiment.py --overwrite` -> `[PASS] h18_0028ba60 PartyPanel_DrawAndCalc: 4 vectors matched, cand=1736 B, 2 mutants detected`
- `python -m pytest tests/test_h18_0028ba60_experiment.py -v` -> `3 passed`
