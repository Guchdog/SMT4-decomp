# H18 Candidate: `3dEventOpening_func_002f62d0` (`0x002F62D0..0x002F64F8`)

## Scope and Artifacts

- **Target function:** `3dEventOpening_func_002f62d0` / `EventOpening3d_func_002f62d0` (`0x002F62D0..0x002F64F8`, 552 B)
- **Candidate source:** `experiments/semantic_equivalence/h18_002f62d0_candidate.cpp` (`h18_002f62d0_candidate`, compiled ARMv6K size 528 B, `.rodata` 111 B)
- **Differential runner:** `tools/h18_002f62d0_experiment.py`
- **Tests:** `tests/test_h18_002f62d0_experiment.py`

## Recovered Contract

- **Signature & ABI:** `void* h18_002f62d0_candidate()` (ARM AAPCS; preserves `{r4-r11}` and `{d8-d9}`; returns `work->calc_task` in `r0`).
- **Singleton & Allocation:** Checks `*(EventOpeningWork**)0x0043DF98`. When non-null, skips initialization and returns `work->calc_task`. When null, allocates `0x574` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x574, 1)` (`0x002C4B84`), stores the pointer at `0x0043DF98`, and zeroes it via `AsdMem_Zero` (`0x002C4B30`).
- **Camera Setup:** Initializes `work->projection` (`+0x004`, size `0x508`) via `AsdCamera_InitProjection(&work->projection, 1)` (`0x002C2210`), populates `eye = {0, 0, 0}` (`+0x50C`), `target = {0, 0, 5}` (`+0x518`), `up = {0, 1, 0}` (`+0x524`), `perspective = {30, 1, 10000, 5/3}` (`+0x530`), and `field_550 = 5.0f` (`+0x550`), then calls:
  - `AsdCamera_SetClipRange(&work->projection, 5.0f, 1.0f)` (`0x002C1774`, `aapcs-vfp` `s0..s1`)
  - `AsdCamera_LookAt(&work->projection, work->eye, work->target, work->up)` (`0x002C20A8`)
  - `AsdCamera_SetPerspective(&work->projection, 1, 30.0f, 1.0f, 10000.0f, 5.0f / 3.0f)` (`0x002C1FFC`, `aapcs-vfp` `s0..s3`)
  - `AsdCamera_BindProjection(&work->projection)` (`0x00298FEC`)
- **Task & Event Assets:** Creates `"3dEventOpening Calc"` via `AsdProcess_CreateSimple` (`0x002C5978`, args `(name, 2, 0, 0, 0x00205020, 0x002EFF30, work)`) into `work->calc_task` (`+0x000`), calls and discards `AsdScene_LoadMode()` (`0x002C1F28`), sets `field_564 = 1` and `field_568 = 0`, calls `engine_func_002a0c54("event/oc/oc_loop.bcenv", 0)` (`0x002A0C54`), sets `field_558 = 0`, loads `"event/oc/oc_loop.bccam"` (`+0x55C`) and `"event/oc/oc_start.bccam"` (`+0x560`) via `camp_func_00263e48` (`0x00263E48`), loads `"event/oc/oc_loop.bam"` with `0x38` (`+0x554`) via `engine_func_0029a2d0` (`0x0029A2D0`), and sets `field_570 = 1`.

## Validation

- `python -m pytest -p no:faulthandler -q tests/test_h18_002f62d0_experiment.py`: 3 passed (`test_h18_002f62d0_differential_and_negative_controls`, `test_h18_002f62d0_overwrite_guard`, `test_h18_002f62d0_cli_help`).
- `python tools/h18_002f62d0_experiment.py --output build/agent-work/h18-002f62d0/self --overwrite`: `passed: true` across 5 differential cases (`cold_default`, `cold_load_mode_nonzero`, `warm_singleton_reuse`, and 2 randomized cold cases) and 5 compiled negative-control mutants (`wrong_alloc_size`, `wrong_clip_range`, `wrong_perspective_aspect`, `wrong_proc_name`, `wrong_model_size_arg`).
- **Limitations:** All 12 extern callees are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/VFP/string tracing; caller-level execution at `0x002F5FD4` was not run.
