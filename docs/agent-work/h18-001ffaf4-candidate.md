# H18 Candidate Report: `CampCec_func_001ffaf4` (`0x001FFAF4`)

## Summary

- **Target**: `smt4::camp::CampCec_func_001ffaf4` (`0x001FFAF4..0x001FFF20`, `1068` B in `extracted/exefs/code.bin`)
- **Original SHA-256**: `452ec390029f662e6ff0f781cc191ac1886a00f203173ee130c2217117ffd894`
- **Candidate Symbol**: `extern "C" void h18_001ffaf4_candidate(void)`
- **Compiled Size**: `1028` B code + `112` B `.rodata` (`5` `.rodata` relocations, `fits_slot=true`, `size_delta=-40` B)
- **Status**: All 6 differential cases and 4/4 compiled mutant negative controls passed.

## Files

- Candidate C++: `experiments/semantic_equivalence/h18_001ffaf4_candidate.cpp`
- Offline Unicorn ARMv6K runner: `tools/h18_001ffaf4_experiment.py`
- Pytest suite: `tests/test_h18_001ffaf4_experiment.py`
- Default report artifact: `build/agent-work/batch-h18/h18-001ffaf4-candidate/run-001/differential.json`

## Implemented Contract

1. Checks `g_CecWork` (`0x0043DAA8`); if `nullptr`, allocates `0xD7C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0xD7C, 1)` (`0x002C4B84`) and stores the pointer.
2. Zeroes `0xD7C` bytes via `AsdMem_Zero(work, 0xD7C)` (`0x002C4B30`).
3. Creates calc task `"CampCec Calc"` (prio `1`, callback `0x0018B10C`) via `AsdTask_CreateCalc` (`0x002C5978`) into `work->calc_task`.
4. Creates two draw tasks parented to `work->calc_task` via `AsdTask_CreateDraw` (`0x002C4C00`):
   - `"CampCec DrawUpLeft"` (`0x7D`, callback `0x0018AF6C`)
   - `"CampCec DrawUpRight"` (`0xDB`, callback `0x0018AF6C`)
5. Initializes `field_d24 = -1`, `state_d28 = 0`, `field_d2c = -1`, `field_d30 = -1`, `field_d34 = 0`, populates `handlers[0..13]` (`+0x008..+0x03C`) and `field_44 = 0x00220EAC`.
6. Selects `work->mode` (`0` default, `1` if `0x0035A238() != 0`, else `2` if `0x0035A1A0() == 0`) and clears `flag_d64 = 0`.
7. **If `mode != 0`**: loads `"camp/CecMain_scr.bf"` -> `work->script_bf` (`+0xCF4`) and `"camp/CecMain_msg.mbm"` -> `work->msg_mbm` (`+0xCF8`) via `ScriptVm_LoadTable` (`0x00297704`), sets `state_d28 = 0x0D`, and returns.
8. **If `mode == 0`**:
   - Plays SE `0x03`, sets `flag_d61 = 0`, `flag_d62 = 1`, `flag_d63 = 0`, plays SE `0xB9`.
   - Calls `0x00257BF0(0)`, `0x002D72C4(*g_work + 0xA0)`, `0x001A7F30(0)`, `0x002A0640(0x01000062, 0, 0x3C)`, `0x002027DC()`, `0x0032FEF4()`, `0x0026B7EC(2)`, `0x002594CC(2)`.
   - Clears `flag_d65 = 0`, `field_d68 = 0`.
   - Allocates `0x1000`-byte `thread_buffer` (`+0xD78`) via `AsdWork_Alloc(0x100, 0x100, 0, 0x1000, 0x1000, 1)` (`0x002C34A4`), allocates `0x18`-byte `heap` (`+0xD6C`) via `0x002C23F8(0x18)`, zeroes `0x11` bytes, and initializes via `AsdHeap_Init(heap, thread_buffer, 0x1000)` (`0x002BCF34`).
   - Spawns worker thread via the 8-argument `AsdThread_Create` (`0x002BCE50`) call: `(&work->thread_result, &desc, 0x001EC5F4, &thread_arg, heap[2] + heap[3], 0x11, -2, 0)` where `desc = {4, 0x003F70E0, 0x003F721C, 0x003F71A0}` and `thread_arg = work` (fixing the 7-arg `-1` draft discrepancy in `docs/agent-work/h18-camp-cec-contract.md` §2.5).
   - Calls `AsdKernel_AbortOnFailure(result)` (`0x002C5468`) when `(result & 0x7E00000) != 0x600000 && result < 0`.

## Verification

- `pytest -v tests/test_h18_001ffaf4_experiment.py`: **2 passed** (`test_h18_001ffaf4_arm_differential`, `test_h18_001ffaf4_cli_help_and_existing_dir`).
- Differential cases (`6/6` passed):
  - `cold_mode0_thread_ok` (`g_CecWork == nullptr`, `mode == 0`, `AsdThread_Create` returns `0`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=21`.
  - `warm_mode0_prefilled_work` (`g_CecWork != nullptr`, `0x5A` prefill, `mode == 0`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=20`.
  - `cold_mode0_thread_masked_neg` (`mode == 0`, `AsdThread_Create` returns `0x80600001`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=21`.
  - `cold_mode0_thread_abort` (`mode == 0`, `AsdThread_Create` returns `0x80000001`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=22`.
  - `cold_mode1_tables` (`g_CecWork == nullptr`, `mode == 1`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=8`.
  - `warm_mode2_tables` (`g_CecWork != nullptr`, `0xA5` prefill, `mode == 2`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=8`.
- Compiled mutant negative controls (`4/4` detected):
  - `MUTANT_WRONG_THREAD_AFFINITY` (`-1` instead of `-2` in `AsdThread_Create`): detected (`trace_ok=false`).
  - `MUTANT_WRONG_ALLOC_SIZE` (`0xD78` instead of `0xD7C`): detected (`trace_ok=false`).
  - `MUTANT_WRONG_MODE1_STATE` (`state_d28 = 0x0C` instead of `0x0D`): detected (`memory_ok=false`).
  - `MUTANT_WRONG_ABORT_MASK` (omits `(result & 0x7E00000) != 0x600000` check): detected (`trace_ok=false`).
