# H18 Battle Extras Contract Recon (`src/battle/battle_extras.cpp`)

Ground-truth disassembly and contract recovery for the 4 remaining `__attribute__((naked))` functions in `src/battle/battle_extras.cpp` against `extracted/exefs/code.bin` (ARMv6K / ARM-state, AAPCS hard-float `-mfloat-abi=hard`).

## Summary Table

| Symbol | Address Span | Size | File Offset (`code.bin`) | Callers / Refs | Draft Status & Readiness |
|---|---|---|---|---|---|
| `titleDbgBg_func_00117ca4` | `[0x00117CA4, 0x001181B0)` | 1292 B | `0x017CA4` | 2 `bl` callers (`0x00108154`, `0x001081C0`) + 1 ptr ref to internal `0x00118070` (`0x00104EF0`) | **Needs draft fixes + span-split handling**: 2 trailing subfunctions (`0x00118070`/`0x0011807C`, `0x00118198`) live inside the 1292 B span; draft has `AsdGpuList_Push` vs in-place overwrite bug on `0x12AC`, and spurious `nullptr` check |
| `EftLoadFile_func_00249fac` | `[0x00249FAC, 0x0024A80C)` | 2144 B | `0x149FAC` | 14 `bl` callers | **Ready after minor fixes**: `color_scale` literal is `0x41039DB2` (`8.226f`, draft has `8.225806f`); `scratch0..3` are not zero-init at entry |
| `EnemyDraw_func_0033eadc` | `[0x0033EADC, 0x0033F3AC)` | 2256 B | `0x23EADC` | 1 `bl` (`0x00295284`), 1 `b` tail-call (`0x0033DF20`) | **Needs draft fixes (3 bugs)**: `50.0f` (`0x42480000`) written as `75.0f`; `vnmls` sign bug on `offset[0/1]`; `unit` pointer must advance per `j` (`units[sl]`) |
| `FilterXPoly_func_00348548` | `[0x00348548, 0x00348950)` | 1032 B | `0x248548` | 1 `bl` (`0x00348450`) | **Needs draft fixes (3 bugs)**: `s0/s1/s2` `(x,y,z)` are loop-carried (not updated in draft); `s6` sign in `vnmls`; `Filter_Submit` takes `&self->field_18` (`self + 0x18`), not `self->field_18` |

---

## 1. `titleDbgBg_func_00117ca4`

### Identity & Bounds
- **Address span in `config/functions.csv`**: `[0x00117CA4, 0x001181B0)` (1292 bytes, ARM, `code.bin` offset `0x017CA4`).
- **Internal layout of the 1292-byte span**:
  - `0x00117CA4..0x0011804C` (940 B): `titleDbgBg_func_00117ca4` body.
  - `0x00118050..0x0011806C` (32 B): literal pool (`0x0043E278`, `240.0f`, `400.0f`, `480.0f`, `1.0f`, `2.0f`, `0x0044EA00`, `0.0f`).
  - `0x00118070..0x00118078` (12 B): thunk `mov r1, #0; mov r0, r1; mov r0, r0`, falling through into `0x0011807C`.
  - `0x0011807C..0x00118130` (184 B): `titleDbgBg` init/create function (allocates `0x90`-byte work struct via `0x002C4B84`, stores to `[0x0044E2E8]`, initializes string `"c:\\SMT4\\XRD686\\sdds4\\program\\title\\titleDbgBg.cpp"` / `"TitleBG"`, registers calc/draw tasks `0x00126344`/`0x001250FC` via `0x002C5978` and `0x00125D88` via `0x002C4C00`).
  - `0x00118134..0x00118194` (100 B): embedded string & literal pool + `nop`.
  - `0x00118198..0x001181AC` (24 B): cleanup tail-call (`ldr r0, [0x0044E2E8]; mov r1, #0; ldr r0, [r0]; ldr r0, [r0]; b battle_func_002c45b8`).

### ABI & Signature
- `void titleDbgBg_func_00117ca4(s32 mode)`
- **Arguments**: `r0 = mode` (`s32`). Tested via `movs r7, r0` (`0x00117CAC`).
- **Return**: `void`.
- **Frame / Preserved**: `push {r4-r8, lr}`, `vpush {d8}`, `sub sp, sp, #0x10`.

### Callers & Callees
- **Callers of `0x00117CA4`**:
  - `0x001081B0` (`bl`) in `ui_func_00108154` (`0x00108154`)
  - `0x00108234` (`bl`) in `ui_func_001081C0` (`0x001081C0`)
- **References to internal `0x00118070`**:
  - `0x00104EF0` (literal pool / table pointer in `.text`).
- **Callees**:
  - `0x002BFC88` (`func_002bfc88` / `Title_UpdateTextureSize(AsdTexture* src, AsdTexture* dst)`)
  - `0x002B9CF8` (`camp_func_002b9cf8` / `Camp_GetAspectScale(f32 a, f32 b)` -> `f32` in `s0`)
  - `0x002C5F7C` (`ui_func_002c5f7c` / `UiGpu_SetViewportParams(u32 a, u32 b)` -> `void*`)
  - `0x002C5FA4` (`battle_func_002c5fa4` / `UiGpu_SetRenderMode(u32 a, u32 b, u32 c)` -> `void*`)
  - `0x002C1D3C` (`ui_func_002c1d3c` / `Ui_DrawModel(void* gpu_state, AsdTexture* tex)`)
  - `0x002BA520` (`func_002ba520` / `Title_DrawQuad(void* a, void* b, void* c, void* d, f32 s0..s15, f32 t0..t3)`)
  - Indirect `blx r1` via `[gpu_list + 0x1C]` on `g_AsdGpuState` (`0x0044EA00`) lists at `+0x124C` and `+0x12AC`.

### Behavior & Draft Discrepancies
1. **Mode branch (`0x00117CAC..0x00117D8C`)**: `movs r7, r0` sets Z flag (`add r5, r5, #0x3DC` does **not** set flags). If `mode != 0`, selects `work->overlay_textures[0]` (`+0xF20`); if `mode == 0`, selects `work->overlay_textures[1]` (`+0xF24`). **Unconditionally** sets `tex->width = 0x200`, `tex->height = 0x200`, copies them to `work->field_fdc` (`+0xFDC`), calls `0x002BFC88(tex, work->field_fdc)`, and halves `work->field_fdc->width` and `height` (`asr #1`). (The `#if 0` draft has a spurious `if (texture != nullptr)` guard and a wrong comment about `0x00117CC8`.)
2. **Scale & enable (`0x00117D90..0x00117E08`)**: `width_scale = (work->field_ee4 == 0 && mode != 0) ? 480.0f : 240.0f`; `height_scale = 400.0f`. Calls `ratio = 0x002B9CF8(2.0f, 1.0f)`. Computes `inv_w = (width_scale / ratio) / (f32)target->width`, `inv_h = (height_scale / ratio) / (f32)target->height`. Sets `target->field_3c` and `target->field_40` to `(work->field_f1c != 0) ? 1 : 0`.
3. **GPU list `+0x124C` vs `+0x12AC` (CRITICAL BUG in draft)**:
   - List `+0x124C` (`0x00117E10`): **pushes** (`index = header[0]; header[0] = index + 1; table[index + 1] = val`), and at `0x00118000` **pops** (`header[0] = index - 1`).
   - List `+0x12AC` (`0x00117E84`, `0x00117EC4`, `0x00117F04`, `0x00117FCC`): **overwrites in place** (`index = header[0]; previous = table[index]; table[index] = val`) **without** incrementing `header[0]`. The `#if 0` draft erroneously calls `AsdGpuList_Push` on `0x12AC`.
4. **Render mode & draw (`0x00117E50..0x00118000`)**:
   - `work->field_f18` (`+0xF18`): `0 -> (6,7,0)`, `1 -> (6,1,0)`, `2 -> (6,1,2)`, else skips `0x12AC` update.
   - Calls `0x002C1D3C(g_AsdGpuState, target)`.
   - Calls `0x002BA520` with `r0=r1=r2=r3=work->field_f10`, `s0..s15` and `[sp+0..0xC]` matching the draft's 20 float arguments.
   - If `work->field_f18 != 0`, resets `0x12AC` with `0x002C5FA4(6, 7, 0)`.
5. **Span split requirement**: Because `0x00118070`/`0x0011807C` and `0x00118198` are inside `[0x00117CA4, 0x001181B0)` and `0x00104EF0` references `0x00118070`, replacing `titleDbgBg_func_00117ca4` in C++ requires either keeping/splitting those subfunctions in `functions.csv` / `battle_extras.cpp` so `0x00118070` remains defined.

---

## 2. `EftLoadFile_func_00249fac`

### Identity & Bounds
- **Address span**: `[0x00249FAC, 0x0024A80C)` (2144 bytes, ARM, `code.bin` offset `0x149FAC`).
- Embedded string/literal pool at `0x0024A3A8..0x0024A3E0` (`"c:\\SMT4\\XRD686\\sdds4\\program\\battle\\Effect\\EftLoadFile.c"`) and `0x0024A790..0x0024A7A0` (`"_35"`, `"_53"`, `0x13F`, `0x41039DB2`, `0x39800000`).

### ABI & Signature
- `s32 EftLoadFile_func_00249fac(s32 effect_id, const u8* path)`
- **Arguments**: `r0 = effect_id` (`s32`, saved at `[sp, #0xBC]`), `r1 = path` (`const u8*`, moved to `r7`).
- **Return**: `s32` — `0xFF` on invalid `"VER"` magic, otherwise `effect_id`.
- **Frame / Preserved**: `push {r0, r1, r4-fp, lr}`, `sub sp, sp, #0xBC` (total `0xC4` bytes above `r4..fp` pop).

### Callers & Callees
- **Callers (14 `bl` sites)**: `0x00240790` (`0x00240744`), `0x0024583C` (`0x00245678`), `0x002468EC` (`0x0024689C`), `0x00247118` (`0x00247084`), `0x002D8494` (`0x002D8424`), `0x003DA298` (`0x003DA23C`), `0x003DA524` & `0x003DA59C` (`0x003DA318`), `0x003DB77C` (`0x003db5d0`), `0x003DC064` (`0x003DBE48`), `0x003DC0E4` (`0x003DC094`), `0x003DC6B0` (`0x003DC504`), `0x003DC718` (`0x003DC6DC`), `0x003DD120` (`0x003DCF3C`).
- **Callees**:
  - `0x002C4B84` (`AsdMem_Alloc`), `0x002C4B30` (`AsdMem_Zero`), `0x002C4360` (`AsdMem_Free`), `0x002C5FF4` (`AsdMem_Copy`), `0x002BCF58` (`AsdMem_CopyLarge`).
  - `0x002C3290` (`AsdString_Length`), `0x002AA7F4` (`AsdString_Compare`).
  - `0x002216C0` (`EftItem_Setup`).
  - `0x002FDEF8` (`Eft_AttachRecords`), `0x0031BC30` (`Eft_AttachItems`), `0x00215938` (`Eft_AttachHeader`).
  - `0x001AD19C` (`Eft_SetNameA`), `0x001AD380` (`Eft_SetNameB`), `0x001AD124` (`Eft_SetNameC`), `0x001AD160` (`Eft_SetNameD`).

### Behavior & Draft Discrepancies
The `#if 0` draft matches the control flow and offsets closely, with two minor notes:
1. **Color scale constant (`0x0024A79C`)**: Exact bit-pattern is `0x41039DB2` (`8.225999832f`, i.e., `8.226f`), whereas the draft uses `8.225806f` (`0x41039CEF`). Use `8.226f` (`0x41039DB2`) for exact float behavior.
2. **Stack scratch buffers (`scratch0..3`)**: Not zero-initialized at function entry; only `scratch1..3` are initialized in the `else if (has_names == 0)` path (`0x0024A1D0..0x0024A258`).
3. **Header counts**: `header->effect_count` (`[r8, #8]`) and `header->item_count` (`[r8, #4]`) are signed `s32` (`ble`/`bgt` comparisons).

---

## 3. `EnemyDraw_func_0033eadc`

### Identity & Bounds
- **Address span**: `[0x0033EADC, 0x0033F3AC)` (2256 bytes, ARM, `code.bin` offset `0x23EADC`).
- Embedded string/literal pool at `0x0033EE00..0x0033EE68` (`0x00433D98`, `"c:\\SMT4\\XRD686\\sdds4\\program\\battle\\EnemyDraw\\EnemyDraw.cpp"`, float constants) and `0x0033F3A0..0x0033F3A8` (`0x00476634`, `0x004EFD6C`, `64.0f`).

### ABI & Signature
- `void EnemyDraw_func_0033eadc(EnemyDrawWork* work)`
- **Arguments**: `r0 = work` (`EnemyDrawWork*`, saved in `sb`).
- **Return**: `void`.
- **Frame / Preserved**: `push {r4-fp, lr}`, `vpush {d8-d15}`, `sub sp, sp, #0x114`.

### Callers & Callees
- **Callers**:
  - `0x002952F4` (`bl`) in `ui_func_00295284` (`0x00295284`)
  - `0x0033E294` (`b` tail-call) in `engine_func_0033df20` (`0x0033DF20`)
- **Callees**:
  - `0x002B8B44`, `0x001A0EA4`, `0x002B8ADC`, `0x002B8A80`, `0x002B89FC`, `0x002B89D4`, `0x002B89A0` (mode/state queries).
  - `0x002C54F0` (`AsdMem_AllocAlign`).
  - `0x002C00D4` (`Gpu_CheckDrawFlag`), `0x002C00B4` (`Battle_LoadMatrix`), `0x0023E4E4` (`Matrix_Translate`), `0x00292C7C` (`Matrix_FromEuler`), `0x002A5078` (`Matrix_Multiply`), `0x0015F6D4` (`Matrix_AddTranslation`), `0x002AD6D8` (`Matrix_TransformPoint`).
  - `0x002C5FA4` (`UiGpu_SetRenderMode`).

### Behavior & Draft Discrepancies (3 Bugs in `#if 0` Draft)
1. **BUG 1 — `scale` constant (`0x0033EB1C`)**: Literal `[0x0033EE08]` is `0x42480000` = **`50.0f`**, NOT `75.0f` (draft line 179). Also `0x0033EB0C` compares `s23` bits as signed `s32` against `0x3F800000` (`1.0f`).
2. **BUG 2 — Inner loop `unit` indexing (`0x0033ED4C..0x0033EDD0`)**:
   - `sl = index_array[unit_index * 2]` (start index in `work->units`), `ip = index_array[unit_index * 2 + 1] + sl - 1` (inclusive end index).
   - Each inner iteration accesses `work->units[sl]` (`r6 = work->units + sl * 0x28`) and increments `sl`. The `#if 0` draft erroneously kept `unit = &work->units[unit_index]` fixed outside the `j` loop!
3. **BUG 3 — `vnmls.f32` sign in rotation & billboard offsets (`0x0033EFCC`, `0x0033F08C`)**:
   - ARM `vnmls.f32 Sd, Sn, Sm` computes `-Sd + Sn * Sm`. With `s1 = -0.5f`:
     - `offset[0] = -(unit->x + 0.5f * unit->width)` (draft had `0.5f * unit->width - unit->x`).
     - `offset[1] = -(unit->y + 0.5f * unit->height)` (draft had `0.5f * unit->height - unit->y`).
   - Same fix applies at `0x0033F08C` (`offset[0] = -(unit->x + 0.5f * unit->width)`).

---

## 4. `FilterXPoly_func_00348548`

### Identity & Bounds
- **Address span**: `[0x00348548, 0x00348950)` (1032 bytes, ARM, `code.bin` offset `0x248548`).
- Embedded string/literal pool at `0x003488F0..0x0034894C` (`"c:\\SMT4\\XRD686\\sdds4\\program\\battle\\Filter\\FilterXPoly.cpp"`, `360.0f`, `0.711111128f`, `0.0f`, `65536.0f`, `0x00407FC0`, `1.0f`, `0x00476638`, `0x004EFD9C`).

### ABI & Signature
- `void FilterXPoly_func_00348548(FilterXPolyWork* self, void* source, s32 arg)`
- **Arguments**: `r0 = self` (`FilterXPolyWork*`, saved in `r4`), `r1 = source` (`FilterXData*`), `r2 = arg` (`s32`).
- **Return**: `void` (tail-calls `0x002C0000` at `0x003488EC`).
- **Frame / Preserved**: `push {r4, r5, lr}`, `vpush {d8}`, `sub sp, sp, #4`.

### Callers & Callees
- **Callers**: `0x00348508` (`bl`) in `engine_func_00348450` (`0x00348450`).
- **Callees**:
  - `0x0023B5F8` (`Filter_Prepare(self, arg, data->field_2C)`)
  - `0x002C54F0` (`AsdMem_AllocAlign`)
  - `0x00262AC0` (`AsdMemory_AllocLinear(u32 size)`) — takes 1 arg (`r0`); `mov r1, r5` at `0x003485B0` is dead/ignored.
  - `0x002C00D4` (`Gpu_CheckDrawFlag`)
  - `0x002C0000` (`Filter_Submit(void* block, const void* matrix)`) — tail-call.

### Behavior & Draft Discrepancies (3 Bugs in `#if 0` Draft)
1. **BUG 1 — `vnmls.f32 s6, s13, s0` sign (`0x0034873C`)**:
   - `vnmls.f32 s6, s13, s0` computes `s6 = s13 * s0 - s6` (NOT `s6 - s13 * s0` as in draft line 964).
2. **BUG 2 — Loop-carried `(x, y, z)` state (`0x003487B8..0x00348808`)**:
   - Before the `i = 2..count` loop: `s2 = uv_scale`, `s0 = 0.0f`, `s1 = 0.0f`.
   - Each iteration transforms `(s2, s0, s1)` by the 3x3 matrix and **updates** `s2 = new_x`, `s0 = new_y`, `s1 = new_z` before storing `vertex->x/y/z`. The `#if 0` draft did not update `s2, s0, s1` across iterations, leaving every vertex `2..count` identical!
3. **BUG 3 — `Filter_Submit` first argument (`0x003488DC`)**:
   - `add r0, r4, #0x18` passes `&self->field_18` (`self + 0x18`), NOT `self->field_18` (draft line 1018).
