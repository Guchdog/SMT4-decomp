# `titleDbgBg_func_00117ca4` Semantic Candidate (`0x00117CA4..0x001181B0`)

## Summary

- **Symbol**: `titleDbgBg_func_00117ca4` (`[0x00117CA4, 0x001181B0)`, `1292` bytes total span in `extracted/exefs/code.bin`; `940`-byte main body `0x00117CA4..0x0011804C`, plus internal `0x00118070`/`0x0011807C` init and `0x00118198` cleanup helpers)
- **Candidate**: `experiments/semantic_equivalence/h18_00117ca4_candidate.cpp`
- **Compiled ARMv6K sizes**:
  - `titleDbgBg_func_00117ca4`: `800` bytes (`8` relocations: `Title_UpdateTextureSize`, `Camp_GetAspectScale`, `UiGpu_SetViewportParams`, `UiGpu_SetRenderMode` x3, `Ui_DrawModel`, `Title_DrawQuad`)
  - `titleDbgBg_init_00118070`: `200` bytes (`4` call relocations + `3` `.rodata` string relocations, `18` bytes `.rodata`)
  - `titleDbgBg_cleanup_00118198`: `24` bytes (`1` tail-call relocation: `battle_func_002c45b8`)
- **Runner**: `tools/h18_00117ca4_experiment.py`
- **Tests**: `tests/test_h18_00117ca4_experiment.py`

## Contract Fixes Applied

Following `docs/agent-work/h18-battle-extras-contract.md` and direct disassembly of `0x00117CA4..0x001181B0`:
1. **In-place overwrite on GPU list `+0x12AC`**: Replaced `AsdGpuList_Push` on `+0x12AC` with `AsdGpuList_Overwrite`, which overwrites `table[index]` in place without incrementing `header[0]`, while `+0x124C` continues to use `AsdGpuList_Push` / `AsdGpuList_Pop`.
2. **Removed spurious `nullptr` guard**: Removed the `if (texture != nullptr)` check around the `0x200 x 0x200` setup, `Title_UpdateTextureSize`, and `field_fdc` width/height halving.
3. **Split internal init/cleanup helpers**: Implemented `titleDbgBg_init_00118070` (`0x00118070`/`0x0011807C`) and `titleDbgBg_cleanup_00118198` (`0x00118198`) as separate C++ functions so `0x00104EF0`'s pointer reference to `0x00118070` can be preserved when integrating.

## Offline Differential Verification

Executed in Unicorn `UC_CPU_ARM_11MPCORE` with VFPv2 enabled (`CPACR = 0x00F00000`, `FPEXC = 0x40000000`) against pinned `extracted/exefs/code.bin` (`SHA-256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`):

- **Main Cases (`5/5` passed)**:
  - `mode_1_ee4_0_f18_0_f1c_1`: `mode=1`, `field_ee4=0` (`480.0f` width scale), `field_f18=0`, `field_f1c=1`. Exact match on calls, `Title_DrawQuad` VFP bit patterns, texture dimensions, and `+0x124C`/`+0x12AC` GPU lists.
  - `mode_0_ee4_0_f18_1_f1c_0`: `mode=0` (`overlay_textures[1]`, `240.0f` width scale), `field_f18=1` (`6,1,0` + post-draw `6,7,0` reset), `field_f1c=0`.
  - `mode_1_ee4_1_f18_2_dirty`: `mode=1`, `field_ee4=1` (`240.0f` width scale), `field_f18=2` (`6,1,2` + post-draw `6,7,0` reset), dirty flags set.
  - `mode_0_f18_3_default_skip`: `mode=0`, `field_f18=3` (default skips pre-draw `0x12AC` update; post-draw still resets `0x12AC`).
  - `mode_1_clean_unchanged_skip_cb`: `dirty=0` and matching previous values -> both `cb_124c` and `cb_12ac` callbacks skipped as expected.
- **Split Helper Checks (`2/2` passed)**:
  - `titleDbgBg_init_00118070`: exact match on `AsdMem_AllocAlign`, `AsdString_Format`, `AsdTask_Create`, `AsdTask_Register`, and `0x0044E2E8` global store.
  - `titleDbgBg_cleanup_00118198`: exact match on `battle_func_002c45b8(work->task, 0)` tail-call.
- **ABI Preservation**: Verified `sp == ENTRY_SP`, `r4..r11`, and `d8..d15` preserved across all cases and helpers.
- **Compiled Mutant Negative Controls (`3/3` detected)**:
  - `push_instead_of_overwrite_12ac`: detected on `mode_1_ee4_0_f18_0_f1c_1` (`list_12ac` index/table mismatch).
  - `wrong_width_scale_480`: detected on `mode_1_ee4_0_f18_0_f1c_1` (`Title_DrawQuad` `inv_w` bit mismatch).
  - `missing_post_draw_reset`: detected on `mode_0_ee4_0_f18_1_f1c_0` (missing `UiGpu_SetRenderMode(6,7,0)` / `list_12ac` mismatch).

## Caveats

- External callees (`Title_UpdateTextureSize`, `Camp_GetAspectScale`, `UiGpu_SetViewportParams`, `UiGpu_SetRenderMode`, `Ui_DrawModel`, `Title_DrawQuad`, `AsdMem_AllocAlign`, `AsdString_Format`, `AsdTask_Create`, `AsdTask_Register`, `battle_func_002c45b8`) and GPU list callbacks (`+0x124C`/`+0x12AC`) are stubbed in the offline Unicorn harness.
