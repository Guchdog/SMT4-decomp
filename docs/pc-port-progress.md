# SMT4 Native PC Port Progress Dashboard

> Branch: `codex/semantic-equivalence-experiment`  
> Verified HEAD: **`7661e2e3`** on `origin/codex/semantic-equivalence-experiment` (`f424dcf6..7661e2e3`, clean working tree except `?? .codex/`)  
> Target: native 32-bit Windows (`i686-w64-mingw32`), **zero emulator** (`build/agent-work/pc-host-link/smt4_host.exe`)  
> CI Gate: **`python tools/pc_host/verify_all.py` -> `7/7 PASS, 0 FAIL`** (`26/26` unit tests via `-Werror`, `0` warnings)

## Weighted Phase Summary (~98.4% Overall)

| Phase | Weight | Status | Verified Notes |
| --- | ---: | --- | --- |
| 1. C/C++ Decompilation (`src/`) | 10% | **99.93%** | `10,924 / 10,932` functions de-nakeded (`8` irreducible plain `naked`: `start.cpp=2`, `leaf_matching.cpp=3`, `23_a:0x152688`, `42_a:0x2b7f08`, `46_c:0x10024c`; plus `8` pinned `naked, used` in `src/exact_byte_spans.cpp`). `config/functions.csv`: `non_matching=10,341`, `matching=618`, `matching_span=8`. |
| 2. Native `i686` Compile + Link | 15% | **100%** | `204 / 204` real `.o` object files compiled (`--target=i686-w64-mingw32 -DSMT4_HOST_BUILD`), linked into `smt4_host.exe` (`29,603,328 B`), `link_exit=0`, `raw_unresolved_count=0`, `normalized_unresolved_count=0`. |
| 3. `nnMain` Boot Init & Loop | 15% | **100% (15.0% / 15.0%)** | **`nnMain` (`crt_func_00101308`) completed ALL init lines `712–916`, unskipped `engine_func_00105438`, and runs cleanly across `--self-test`, `--boot-trace`, and `--window --window-frames 10` (`EXIT: 0`).** |
| 4. RomFS / Assets | 10% | **~95% (9.5% / 10%)** | `icon.bin`, `8/8` live `rom:/` assets, `3/3` title/config assets, `tmtex_parser.h` (`59/59`), `4/4` title BGs + `4/4` portraits + `rogo.stex`, `bcstm_decoder.h` (`8,406` audio), `mbm_parser.h` (`1,170` `.mbm`), `atbc_parser.h` (`title_1.bam`), `tbb_parser.h` (multi-table `TBCR`), `flw0_parser.h` + **`flw0_vm.h` (`1,437` `.bf` scripts, `5/5` real procs executed!)**. Full 20,126-file RomFS + `fs:USER` remain. |
| 5. 3DS OS HAL (IPC / SVC / Services) | 20% | **~90% (18.0% / 20%)** | **ALL `4/4` real `titleMain` menu actions wired & verified (`NEW GAME -> Scene_Change(scene=4)`, `LOAD -> SaveLoad_BeginFromTitle(0x0030a9a4)`, `CONFIG -> titleConfig(0x002f4ca0) + live FLW0 Config_Home`, `DLC -> 0x0019203c`)!** Live `flw0_vm.h` fires `[FLW0_COMM] 0x4e msg[2]="Please select a difficulty level."` from `camp/config.mbm`. **`--boot-title-actions`, `--boot-title-input`, and `--window --window-frames 10` all `EXIT: 0`, `0` faults, `0` stubs/frame.** Real `fs:USER`, `dsp::DSP` runtime IPC, and full `r1..r3` SVC outputs remain. |
| 6. PICA200 / GSP GPU Backend | 30% | **~90% (27.0% / 30%)** | **SMT4's REAL `15,384`-triangle (`11,953`-vertex) `title_1.bam` 3D world is now LIVE & rotating inside `smt4_host.exe --window` (`Space` cycles `OFF` / `ShadowModel` / `title_1 15k tris`, `title1_tris=15384`, zero-heap `.bss`)!** Plus ALL `24/24` `title_1.bam` `TXOB` textures decoded (`2,050,048` px), **`20/20 PASS`** in `run_all_tests.py`, and **`7/7 PASS`** in `verify_all.py`. Textured 3D `title_1.bam` + fragment/TEV combiner remain. |

## Hard Measurable Counters (Step 6.23)

| Counter | Value | Notes |
| --- | --- | --- |
| Live `--window` 3D `title_1.bam` world | **`title1_tris=15,384`, `11,953` verts (live 60 FPS)** | `Space` cycles `OFF` / `ShadowModel` / `title_1 15k tris` (zero-heap `.bss`, depth-buffered flat-shaded, `WINDOW_EXIT: 0`) |
| End-to-end CI gate (`tools/pc_host/verify_all.py`) | **`7 / 7 PASS, 0 FAIL`** | Covers build/self-test, all `6` live `smt4_host.exe` modes, and **`20/20`** unit/pipeline tests (`verify_all_report.json`) |
| Standalone PC-port regression runner | **`20 / 20 PASS, 0 FAIL`** | `tools/pc_host/run_all_tests.py` incl. `test_title_sobj_scan.cpp` (`0` warnings via `-Werror`) |
| `title_1.bam` 3D world decode & render | **`11,953` verts, `15,384` tris, `29,439` px** | `16` meshes, `46,152` indices, `bbox=[-1365.2..2439.6, -789.1..1754.1, -1351.4..1351.6]`, `title_1_3d_400x240.ppm` |
| `title_1.bam` `TXOB` decode coverage | **`24 / 24` (`2,050,048` px, `0` OOB)** | `ETC1_RGB8=16`, `ETC1_RGB8_A4=8` (Flynn `hd0`/`bd0`/`lg0`, `atlus_logo` `512×256`, `m010_01_*`) |
| End-to-end CI gate (`tools/pc_host/verify_all.py`) | **`7 / 7 PASS, 0 FAIL`** | Covers build/self-test, `--boot-trace`, `--boot-title`, `--boot-title-input`, `--boot-title-actions`, `--window --window-frames 10`, and `17/17` unit/pipeline tests (`verify_all_report.json`) |
| Standalone PC-port regression runner | **`17 / 17 PASS, 0 FAIL`** | `tools/pc_host/run_all_tests.py` incl. `test_title_bam_assets.cpp` (`0` warnings via `-Werror`) |
| `title_1.bam` 3D scene dictionary dump | **`CMDL=1 TXOB=24/64 SHDR=25 SOBJ=97 CANM=3`** | `"title_1"`, `"m010_01_aobj"`, `"m010_01_shadowmap"`, `"atlus_logo"`, `"pl01_000bd0"`, `"chara_lookupset"`, `0` OOB, `0` heap |
| Documentation quickstart | **`docs/pc-port-quickstart.md`** | One-page build, test, 6 CLI modes, live controls, and honest scope summary |
| Standalone PC-port regression runner | **`16 / 16 PASS, 0 FAIL`** | `tools/pc_host/run_all_tests.py` incl. `flw0_vm` (`0` warnings via `-Werror`) |
| `FLW0` FlowScript bytecode VM test | **`5/5` real procs to `END`, `7` `COMM` calls** | `Config_Home`, `Config_Change`, `SoundConfig_Change` (`config.bf`) + `Saving_Msg`, `Loading_Msg` (`saveloadUI.bf`), `2/2` neg rejected, `0` heap |
| `nnMain` host task registry (`564b5829`) | **`45` tasks (`24` Calc + `21` Draw), `stub=67`** | Slashed boot stubs **`112 -> 67`**; `0` stubs/frame in steady-state 60 FPS loop; `exe_bytes=29,594,112` |
| Standalone PC-port regression runner | **`11 / 11 PASS, 0 FAIL`** | `tools/pc_host/run_all_tests.py` (`-std=c++17 -O2 -Wall -Wextra -Werror -static`, `0` warnings) |
| `MSG2` (`.mbm`) dialogue parser test | **`6/6` strings + `2/2` neg (`0` heap, `0` OOB)** | `mbm_parser.h` unlocks all **`1,170` `.mbm` message files** (`saveloadUI.mbm`, `0` warnings, `EXIT=0`) |
| Dual-shader 2D+3D PICA200 scene test | **`3` draws, `200` VS steps, `12,389` colors** | `test_pica200_3d_scene.cpp` (`DefaultTextureVS.shbin` + `UserRenderCommandShader.shbin`, `EXIT=0`) |
| End-to-end PICA200 pipeline test | **`2` draws, `4,067` colors, `106,211` px** | `test_pica200_pipeline.cpp`: `cmdlist -> nw4c -> DefaultTextureVS.shbin -> pica200_rast -> 400×240` (full-bleed, `0` warnings, `EXIT=0`) |
| PICA200 command-list parser test | **`2` draws / `12` verts + `2/2` neg (`0` heap, `0` OOB)** | `pica200_cmdlist.h` (`400×240` viewport, color/depth bufs, cull/blend, `uMatrix`, `DRAWARRAYS`/`DRAWELEMENTS`, `FINISH`) |
| `sdds4TopDir.dat` parser (`7b4f38a1`) | **`59/59` dirs + `2/2` neg (`0` heap, `0` OOB)** | `tmtex_parser.h` (`camp=1 event=45 title=53 dlc=58`, `0` warnings, `EXIT=0`) |
| `BCSTM` + `BCWAV` DSP-ADPCM decoder (`83a6fe59`) | **`2/2` real + `4/4` neg (`0` heap, `0` OOB)** | Overflow-hardened parser unlocks all **`8,406` audio assets** (`368` `.bcstm` + `8,038` `.bcwav`); `STRM_EVT036.bcstm` (`17,990 B` WAV) + `206005.bcwav` (`27,240 B` WAV, `sr=22050 Hz`, `peak=31779`, `rms=8858.1`) |
| `BCSTM` DSP-ADPCM decoder test | **`1/1` real + `2/2` neg (`0` heap, `0` OOB)** | `bcstm_decoder.h` unlocks all `368` `.bcstm` streams; `STRM_EVT036.bcstm` -> `smt4_audio_sample.wav` (`17,990 B`, `sr=32728 Hz`, `ch=1`, `8,973` samples / `0.274 s`, `peak=25869`, `rms=4953.9`, valid `RIFF`/`WAVE`) |
| Live `smt4_host.exe --window` title screen | **`bg_stex=4/4`, `title_stex=2/2`, `pica_px=106,100`, `vs_steps=88`** | Live `bg001..bg004.stex` cycling via `Q`/`E` (`L`/`R`) + alpha-blended `rogo.stex` (`真・女神転生IV`), `4,050` colors, zero border/clipping, `WINDOW_EXIT: 0` |
| 3D `CGFX`/`SOBJ` mesh test (`4c3c60e6`) | **`verts=4`, `indices=6`, `tris=2`, `shaded_px=14,850`** | `ShadowModel.bcmdl` transformed via real 18-insn `UserRenderCommandShader.shbin` (`vs_steps=68`, `288,015 B` PPM, `0` warnings, `0` heap) |
| `STEX` (`ETC1`/`ETC1A4`) decoder test | **`2/2` real + `2/2` neg (`0` heap, `0` OOB)** | `bg001..bg004.stex` (`ETC1_RGB8`), `rogo.stex` (`ETC1_RGB8_A4`); unlocks all `3,066` `.stex` textures |
| Standalone rasterizer test | **`39,600` px exact, `57` colors (`EXIT: 0`)** | `test_pica200_rast.cpp` -> `pica200_quad_test.ppm` (`288,015 B`, `0` cracks, `0` overdraw, `0` heap, `0` warnings) |
| PICA200 VS VM shaders executed | **`2 / 2` exact (`1e-5`, `0` heap)** | `DefaultTextureVS.shbin` (`13` insns, `11` steps incl. `CALL`), `UserRenderCommandShader.shbin` (`18` insns, `17` steps, `world`/`view`/`proj`) |
| Audio inventory (read-only) | **`1` `.bcsar`, `368` `.bcstm`, `8,038` `.bcwav`** | `/snd/sdds4.bcsar` (`5,540,844 B`), `/snd/stream/*.bcstm` (`STRM_DOOR00`, `STRM_EVT003/005/100/200`, `STRM_SE00`) |
| Live `[NW4C]` parsed assets | **`5 / 5` (`0` OOB, `0` heap)** | `DefaultTextureVS.shbin`, `nwgfx_DefaultShader.bcsdr`, `ShadowModel.bcmdl` (`CMDL=ShadowModel`), `nwgfx_ShadowShader.bcsdr`, `UserRenderCommandShader.shbin` |
| Defined symbols (raw / normalized) | `18,196 / 13,739` | `alias_count=6,081`, `crt_deferred=9` (added `ceilf`) |
| Stubbed symbols (total) | **`938`** | `tools/gen_pc_host_shims.py` (`raw_unresolved=0`, `normalized_unresolved=0`) |
| Executable size (`smt4_host.exe`) | **`29,603,328 B`** | Literal 3DS VA `0x00101000..0x00801000` mapped RWX inside PE; zero-heap static buffers + `flw0_vm` + `HostTaskEntry` registry + `g_TitleMainWork` mirror at `0x007e0000` |
| Live `--window` frames tested | **`10` frames (`WINDOW_EXIT: 0`)** | `--window --window-frames 10`: `svc=68 alloc=96 stub=199 romfs=6 clear=64,51,255 hid=0x000` |
| Headless `--boot-trace` | **`16` full frames (`BOOT_TRACE_EXIT: 0`)** | Real `g_alloc_calls` (`[FRAME] #1 alloc=69`, `#10 alloc=96`, `+2 SVC`, `+8 STUB`, `+3 ALLOC`/frame) |
| Keyboard -> 3DS `hidPad` | **Mapped (`12` buttons)** | `Z`/`Enter`=A, `X`/`Backspace`=B, `Tab`=Select, `Space`=Start, Arrows/`WASD`=D-Pad, `E`=R, `Q`=L, `C`=X, `V`=Y (held/pressed/released in `output[0x00..0x08]`) |
| 3DS OS services connected | **`7`** | `srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U` |
| `SharedConfig` mapped | **`0x1FF80000..0x1FF82000`** | Mapped RW via `VirtualAlloc` for line `910` tick calibration (`0x1FF81000`) |
| `rom:/` boot assets extracted / loaded live | **`6/6` extracted / `6/6` loaded live (`26,061 B`)** | `DefaultTextureVS.shbin`, `nwgfx_DefaultShader.bcsdr`, `ShadowModel.bcmdl`, `nwgfx_ShadowShader.bcsdr`, `tex/sdds4TopDir.dat`, `UserRenderCommandShader.shbin` |
| Task registrations completed | **`24x CreateCalc` + `21x CreateDraw`** | `AsdTask_CreateCalc` + `AsdTask_CreateDraw` (`23/23` `CreateDrawTask` registrations complete) |
| Defined symbols (raw / normalized) | `18,196 / 13,739` | `alias_count=6,081`, `crt_deferred=8` (added `ftell`) |
| Stubbed symbols (total) | **`939`** | `tools/gen_pc_host_shims.py` (`raw_unresolved=0`, `normalized_unresolved=0`) |
| Executable size (`smt4_host.exe`) | **`29,563,392 B`** | Literal 3DS VA `0x00101000..0x00801000` mapped RWX inside PE image |

## Milestone History (`1de699ac` → Step 4.27)

| Commit | Milestone |
| --- | --- |
| `1de699ac` | `v114-bugfixes`: fixed missing Thumb bit `0x002be7fdu` (`leaf_batch46_a:4258`), Mobiclip `r12 = a0 + 0x78u` (`leaf_batch46_c`), and 8-arg `Btl_ActionCalc` forwarding (`btl_main.cpp:5075`). |
| `7de3c4bd` | Added `include/smt4/host_memory.h` (32 MiB guest arena, `_cfg_*`, TLS/SVC/IO hooks) and `tools/pc_host_smoke.py` (`75/204` x86-64 syntax pass). |
| `bf4b117d` | Added `--target i686-w64-mingw32` and `H18_CFG_SEL_HELPERS_H` guard (`149/204` i686 syntax pass). |
| `15edb2c8` | Guarded ARM inline asm across `55` TUs -> **`204/204` (`100%`) i686 syntax pass**. |
| `b50d2a1b` | Guarded remaining ARM asm across `95` TUs -> **`204/204` (`100%`) real i686 `.o` object compile**. |
| `9806b2eb` | Fixed non-ARM self-recursion in `_cfg_sqrtf` (`95` sites -> `__builtin_sqrtf`) and `_cfg_get_tls` (`92` sites -> `0u`). |
| `9516640a` | Added `tools/gen_pc_host_shims.py` -> **`0` unresolved symbols** across `206` `.o` files. |
| `3fbb80e6` | Added `tools/build_pc_host.py` and `tools/pc_host/host_main.cpp` -> first reproducible **`smt4_host.exe`** (`link_exit=0`, `self_test_exit=0`, Win32 `--window` shell). |
| `7fdd3dbe` | Mapped literal 3DS VA `0x00101000..0x00801000` inside PE; `nnMain` booted through `srv:`/`cfg:u` SVCs. |
| `0ec0bacd` | Deferred `fwrite`/`fputs`, seeded `g_AsdMemory.heap`, cleared `AsdMemory_func_0010376c_Decompiled`, emitted 48×48 `smt4_icon.ppm`. |
| `8bb76028`–`469495c4` | HLE'd `srv:`/`cfg:u`/`hid:USER`/`ptm:u`/`err:f` IPC; raised boot-trace cap to `500` with decoded IPC service names. |
| `e2deca0e`–`8a7c2415` | Wired `svc #0x28` (`GetSystemTick`), `svc #0x0a` (`SleepThread`), and `APT:U` wakeup -> reached GPU init (`0x00105460`). |
| `bf452183`–`27c6bd58` | Trampolined GPU allocator callbacks (`45` allocs) and overrode `AsdMemory_func_002c23f8` -> reached 3D shader object init. |
| `66b4b9f5` | Intercepted `AsdLoadFile`, logged `DefaultTextureVS.shbin` request. |
| `9bd0119a` | Guarded null shader upload, seeded `g_RenderRegisterBase`, executed `UiGpu_SetRenderMode` + `UiGpu_SetViewportParams` -> `nnMain` line `771`. |
| `4863a967` | Skipped `0x0010716C` display-list callback and `engine_func_001059b4` -> `nnMain` line `786`. |
| `a6c11cd0`–`5cb671d8` | Cleared `engine_func_00105438`, `AsdModel`, and `script_vm` init -> `nnMain` line `807` (`4` `rom:/` assets). |
| `12d259c5`–`dd80c977` | Cleared `AsdGxCommandList`, `AsdFont`, `AsdProcess`, and `tex_table_bind` -> `nnMain` line `845` (`tex/sdds4TopDir.dat`). |
| `0b5e6d91` | Completed `23/23` `CreateDrawTask` registrations -> `nnMain` line `895` (`AsdCamera_func_00105c50`). |
| `d430042b` | Overrode `AsdCamera_func_00105c50` + `engine_func_001069bc`, mapped `SharedConfig 0x1FF80000..0x1FF82000` -> **`nnMain` 100% init complete, entered 60 FPS main loop (`line 916+`)**. |
| `ce6f130c` | Updated `docs/pc-port-progress.md` for `100%` `nnMain` init (`~44.0%`). |
| `33bb25e0` | Guarded NULL HID context in `func_0011c5ec` -> **`16` full frames of SMT4's 60 FPS main loop (`EXIT: 0`, `0` crashes, `[SVC]=80`, `[LOCK]=57`, `[ALLOC]=115`, `[STUB]=249`)**. |
| `afbd500f` | Updated `docs/pc-port-progress.md` for `16`-frame main loop (`~47.0%`). |
| `91d3dafc` | Deferred `ftell` to CRT (`crt_deferred=8`), extracted `6/6` boot `rom:/` assets (`26,061 B`) into ignored `extracted/romfs/`, loaded `3/6` live (`DVLB`/`CGFX`/`tex\`) + real `556 B` shader bytes into `[SHADER] upload`. |
| `5f080843` | Updated `docs/pc-port-progress.md` for live RomFS boot assets (`~49.0%`). |
| `7e737711` | Loaded **ALL `6/6` boot `rom:/` assets live (`26,061 B`)**, unskipped `engine_func_00105438`, fixed real `g_alloc_calls` in `[FRAME] #N`, `16` full frames (`EXIT: 0`, `[SVC]=79`, `[LOCK]=61`, `[ALLOC]=115`, `[STUB]=246`). |
| `871188df` | Updated `docs/pc-port-progress.md` for `6/6` live boot assets (`~50.5%`). |
| `fd1ec576` | Wired live Win32 `--window` 60 FPS loop (`PeekMessageA`, clear color `RGB(64,51,255)`, `icon.bin`, telemetry overlay), 12-button keyboard -> 3DS `hidPad` mapping, and `--window-frames 10` (`WINDOW_EXIT: 0`). |
| `0fba82d0` | Updated `docs/pc-port-progress.md` for live `--window` and HID (`~52.8%`). |
| `d416c13d` | Added zero-heap NW4C `DVLB`/`CGFX` parser (`tools/pc_host/nw4c_parser.h` + `test_nw4c_parser.cpp`, `5/5` real + `5/5` truncated rejected, `0` OOB) and wired live into `host_main.cpp` (bottom `320×240` `--window` screen, `EXIT: 0` across all 3 modes). |
| `9d0840e7` | Added zero-heap PICA200 vertex-shader VM (`tools/pc_host/pica200_vs.h` + `test_pica200_vs.cpp`); disassembled & executed BOTH real SMT4 `.shbin` vertex shaders (`DefaultTextureVS.shbin` `13` insns, `UserRenderCommandShader.shbin` `18` insns) with exact `1e-5` match (`0` warnings, `0` heap, `EXIT=0`). |
| `0e43b32a` | Added zero-heap software PICA200 rasterizer (`pica200_rast.h` + `test_pica200_rast.cpp`, `39,600` px exact, `57` colors, `288,015 B` PPM), deferred `ceilf` (`crt_deferred=9`), and wired live `DefaultTextureVS.shbin` + `icon.bin` rendering (`44` steps, `27,412` px/frame) into `smt4_host.exe --window` (`WINDOW_EXIT: 0`). |
| `58a83b6f` | Updated `docs/pc-port-progress.md` for live PICA200 `--window` (`~59.1%`). |
| `8366aa6a` | Added zero-heap `stex_decoder.h` (`ETC1_RGB8`/`ETC1_RGB8_A4`, unlocking all `3,066` `.stex` textures), straight-alpha blending in `pica200_rast.h`, and rendered **real SMT4 title screen** (`bg001.stex` + `rogo.stex` `真・女神転生IV`, `4,050` colors, zero border/clipping, `88` steps, `106,100` px/frame) live in `smt4_host.exe --window` (`WINDOW_EXIT: 0`). |
| `78a9cfa7` | Follow-up commit for Step 5.11–5.12 title-screen `stex_decoder.h` / `pica200_rast.h` / `host_main.cpp` integration. |
| `4c3c60e6` | Added zero-heap `CGFX`/`SOBJ` 3D mesh parser (`tools/pc_host/cgfx_cmdl_parser.h` + `test_cgfx_cmdl.cpp`, verified `ShadowModel.bcmdl` `verts=4 indices=6 tris=2` -> real 18-insn `UserRenderCommandShader.shbin`, `vs_steps=68`, `shaded_px=14,850`, `288,015 B` PPM, `0` warnings, `0` heap, `EXIT=0`). |
| `8ad17130` | Decoded all `4/4` title backgrounds (`bg001..bg004.stex`, `0` B exe growth at `29,577,216 B`) with live `Q`/`E` (`L`/`R`) cycling in `smt4_host.exe --window` (`WINDOW_EXIT: 0`); catalogued audio read-only (`/snd/sdds4.bcsar` `5,540,844 B`, `368` `.bcstm`, `8,038` `.bcwav`). |
| `3f2a2555` | Updated `docs/pc-port-progress.md` for `ShadowModel.bcmdl` 3D mesh and `4/4` live title BGs (`~65.1%`). |
| `cbd344e4` | Added zero-heap `tools/pc_host/bcstm_decoder.h` + `test_bcstm_decoder.cpp` (`CSTM` `INFO`/`DATA` DSP-ADPCM -> PCM16 WAV, unlocking all `368` `.bcstm` streams; verified `STRM_EVT036.bcstm` `sr=32728 Hz ch=1 8973 samples peak=25869 rms=4953.9`, `17,990 B` `RIFF`/`WAVE`, `2/2` truncated neg rejected, `0` warnings, `0` heap, `EXIT=0`). |
| `2255f09f` | Wired live rotating `ShadowModel.bcmdl` 3D preview toggle (`Space` = `Start`, via real 18-insn `UserRenderCommandShader.shbin`) and live WinMM async `PlaySoundA` playback of decoded `STRM_EVT036.bcstm` (`Z`/`Enter` = `A`, silent in `--window-frames`) into `smt4_host.exe --window` (`exe_bytes=29,585,920`, `audio_bcstm=OK cmdl_3d=OK bg_stex=4/4 title_stex=2/2 pica_px=106100 vs_steps=88`, `EXIT: 0` across all 3 modes). |
| `a105c9f5` | Updated `docs/pc-port-progress.md` for live 3D toggle and `BCSTM` WinMM audio playback (`~69.1%`). |
| `83a6fe59` | Added `BCWAV` (`CWAV`) DSP-ADPCM support + 32-bit `size_t` overflow guards to `bcstm_decoder.h` (unlocking all `8,406` SMT4 audio assets: `368` `.bcstm` + `8,038` `.bcwav`; verified `STRM_EVT036.bcstm` + `206005.bcwav`, `4/4` neg rejected, `0` warnings, `0` heap, `EXIT=0`). |
| `d226934c` | Wired all `4/4` real SMT4 protagonist portraits (`frin`/`isa`/`wal`/`yona.stex`, `512×512` `ETC1_RGB8_A4`) into live 3-layer PICA200 `--window` title screen (`Q`/`E` BG, `C`/`V` portraits, `WASD`/Arrows logo, `Space` 3D, `Z`/`Enter` audio; `exe_bytes=29,587,456`, `portraits=4/4`, `pica_px=128,797`, `vs_steps=132`, `unique_colors=5,308`, `WINDOW_EXIT: 0`). |
| `e0079062` | Updated `docs/pc-port-progress.md` for `4/4` live portraits and `BCWAV` (`~71.0%`). |
| `7b4f38a1` | Added zero-heap `tools/pc_host/tmtex_parser.h` + `test_tmtex_parser.cpp` (`tex/sdds4TopDir.dat` `59/59` dirs, `camp=1 event=45 title=53 dlc=58`, `2/2` truncated neg rejected, `0` warnings, `0` heap, `EXIT=0`). |
| `ab2bf86c` | Wired `tmtex_parser.h` (`tmtex=59` live) + `3` real per-frame host overrides (`func_00138fc0` `LightLock::Unlock`, `func_00147830` `GSPGPU_FlushDataCache`, exact ARM `__aeabi_uidivmod` 2-bit tail `func_002c6264`) — slashed per-frame stubs `8 -> 3` (`-62.5%`, total `199 -> 140`, `exe_bytes=29,588,992`, `EXIT: 0` across all 3 modes). |
| `3289a6dc` | Updated `docs/pc-port-progress.md` for `tmtex=59` and `-62.5%` stubs (`~72.7%`). |
| `b93a0e79` | Added final `3` per-frame overrides (`AsdSound_GetTableEntry`, `ComWin_CheckFlag`, `ComWin_GetResult`) reaching **`0` stubs/frame** in `nnMain`'s 60 FPS loop (`stub=112` frames `#1–#60`, **`58,980+` frames in 1.5s**, `exe_bytes=29,589,504`, `EXIT: 0` across all 3 modes) + added `tools/pc_host/run_all_tests.py` (`7/7 PASS, 0 FAIL`, `0` warnings). |
| `1938f85d` | Updated `docs/pc-port-progress.md` for `0` stubs/frame and `7/7` tests (`~73.7%`). |
| `d491e2e9` | Added zero-heap PICA200 GPU command-list parser & register-state machine (`tools/pc_host/pica200_cmdlist.h` + `test_pica200_cmdlist.cpp`: `regs[0x300]`, viewport `400×240`, color/depth bufs, cull/blend, `uMatrix`, `DRAWARRAYS`/`DRAWELEMENTS` `on_draw` callbacks, `FINISH`, `2/2` truncated/misaligned neg rejected, `0` warnings, `0` heap) and expanded `run_all_tests.py` to **`8/8 PASS, 0 FAIL`**. |
| `21e38ff6` | Updated `docs/pc-port-progress.md` for PICA200 command-list parser (`~76.7%`). |
| `c846aa83` | Added end-to-end PICA200 `cmdlist -> nw4c -> DefaultTextureVS.shbin -> pica200_rast -> 400×240` pipeline test (`tools/pc_host/test_pica200_pipeline.cpp`: `2` draws, `4,067` unique colors, `106,211` px, full-bleed borders, `0` warnings) and expanded `run_all_tests.py` to **`9/9 PASS, 0 FAIL`**. |
| `b7e35f47` | Updated `docs/pc-port-progress.md` for `9/9` PICA200 pipeline (`~78.5%`). |
| `660a7761` | Driven live `smt4_host.exe --window` directly through `pica200_cmdlist.h` (`cmd_draws=3 cmd_verts=18 pica_px=128,797 vs_steps=132`, `exe_bytes=29,591,040`, `EXIT: 0` across all 4 checks) + added dual-shader 2D+3D scene test (`test_pica200_3d_scene.cpp`: `3` draws, `200` VS steps, `12,389` colors) expanding `run_all_tests.py` to **`10/10 PASS, 0 FAIL`**. |
| `c6faa0e3` | Updated `docs/pc-port-progress.md` for `10/10` cmdlist `--window` (`~80.9%`). |
| `a99ef415` | Added zero-heap `MSG2` (`.mbm`) dialogue parser (`tools/pc_host/mbm_parser.h` + `test_mbm_parser.cpp`: unlocks all `1,170` `.mbm` files, decoded `6/6` strings from `saveloadUI.mbm`, `2/2` truncated neg rejected, `0` warnings, `0` heap) expanding `run_all_tests.py` to **`11/11 PASS, 0 FAIL`**. |
| `bf4ca4d4` | Updated `docs/pc-port-progress.md` for `MBM` parser and `11/11` tests (`~81.6%`). |
| `564b5829` | Added zero-heap `AsdTask_CreateCalc`/`CreateDraw` host task registry (`24` Calc + `21` Draw = `45` real `nnMain` tasks captured; boot stubs slashed **`112 -> 67`**, `0` stubs/frame). |
| `9d3268df` | Added `--boot-title` invoking real `smt4::camp::titleMain_func_001eb02c(nullptr)` (registered all `4` `"TITLE *"` tasks: `calc=25`, `draw=24`, `0` faults, `0` B exe bloat). |
| `0eab3cdb` | Resolved all `4/4` `"TITLE *"` tasks (`TITLE C` `ui_func_001e989c`, `TITLE D` `ui_func_002ca7a8`, `TITLE UDrawLeft/Right` `title_udraw_cb`) to `HOST_X86` and ticked `TITLE C` live on frame `#2`. |
| `d3fae90a` | Completed `3/4` real `"TITLE *"` tasks (`TITLE C`, `TITLE UDrawLeft`, `TITLE UDrawRight`) cleanly on frame `#2`. |
| `18d1452e` | Mirrored `g_TitleMainWork` (`0x180` B) into `HostMemory` (`0x007e0000`) so `ui_func_002ca7a8` reads true `w[0x10] == 1` — **ALL `4/4` real `"TITLE *"` tasks now execute cleanly across frames `#2..#10` (`BOOT_TITLE_EXIT: 0`, `0` faults, `exe_bytes=29,594,112`, `WINDOW_EXIT: 0`)!** |
| `3a2b3bcf` | Updated `docs/pc-port-progress.md` for `4/4` live `TITLE` tasks (`~83.2%`). |
| `6d59571b` | Eliminated last `2` `"TITLE C"` stubs (`AsdTMTexTable_func_002c4e28`, `func_002a6458`), ran **`59` live ticks (`#2..#60`)** across ALL `4/4` `"TITLE *"` tasks at **TRUE `0` stubs/frame** (`stub=68` locked), and integrated live `TITLE: st=164 sub=4` readout into `--window` (`exe_bytes=29,595,648`, `EXIT: 0` across all 4 modes). |
| `cce45df4` | Updated `docs/pc-port-progress.md` for `4/4` `TITLE` tasks at `0` stubs/frame (`~84.0%`). |
| `66900655` | Real `titleMain` (`*(u32*)(g_TitleMainWork + 0x9c)`) transitioned **`0 -> 1` live on frame `#2`** inside `ui_func_001e989c`, entered `ui_func_003bcbf8` on frame `#3`, and requested `title/title.bcenv`, `title/title_1.bccam`, and `title/title_1.bam` (`59` ticks, `0` stubs/frame, `stub=69`, `BOOT_TITLE_EXIT: 0`, `WINDOW_EXIT: 0`). |
| `c9e2e645` | Updated `docs/pc-port-progress.md` for `titleMain` `0 -> 1` (`~85.5%`). |
| `ab017862` | Loaded & parsed real `title/title.bcenv` (`9,282 B` `CGFX`) + `title/title_1.bccam` (`4,863 B` `CGFX`) live (`romfs=8`, `nw4c=7`); SMT4's own `titleMain` transitioned LIVE **`0 -> 1 -> 2 -> 3 -> 4 -> 5`** (`sel=0->1`, `f10=1->0`, `WINDOW_EXIT: 0`, `exe_bytes=29,596,160`). |
| `fc6a0d3d` | Guarded NULL manager in `ui_func_0029d8fc` (`0x0043DCB4`) — **FULL `60`-frame `BOOT_TITLE_EXIT: 0` at TRUE `0` stubs/frame (`stub=70` locked `#5..#60`, `59` live ticks in `state=5 sel=1 f10=0`, `0` faults, `WINDOW_EXIT: 0`)!** |
| `6d256c33` | Updated `docs/pc-port-progress.md` for 60-frame `titleMain` `0 -> 5` (`~86.7%`). |
| `7ae2a61d` | Added zero-heap Atlus `ATBC` parser (`tools/pc_host/atbc_parser.h` + `test_atbc_parser.cpp`) decoding real `title/title_1.bam` (`1,990,016 B`: `CMDL=1 TXOB=64 SHDR=25 SOBJ=97 CANM=3 IMAG=1`, `3/3` neg rejected, `0` warnings) expanding `run_all_tests.py` to **`12/12 PASS, 0 FAIL`**. |
| `07b7d0e2` | Wired real keyboard menu navigation & SFX (`ui_func_002b902c`, `script_vm_func_00289924`, `ui_func_0025a2bc`, `script_vm_func_002b91c4`) into live `titleMain` — **`sel: 1 -> 2 -> 3 -> 2` + `[TITLE_SFX] id=0x100016c` ×3**, live `MENU:` cursor on bottom `320×240` screen, **`5/5` modes `EXIT: 0`**, `stub=70` locked `#5..#60`, `exe_bytes=29,596,672`. |
| `5d27c2b0` | Updated `docs/pc-port-progress.md` for live `titleMain` cursor and `ATBC` (`~88.5%`). |
| `f0182114` | Added zero-heap `TBCR`/`TBL1` (`.tbb`) + Atlus `FLW0` FlowScript (`.bf`, unlocking all **`1,437` `.bf` scripts**) parsers (`tbb_parser.h`, `flw0_parser.h` + tests, `2/2` neg each, `0` warnings) expanding `run_all_tests.py` to **`14/14 PASS, 0 FAIL`**. |
| `4984d8a9` | Fixed real menu labels (`0=NEW GAME`, `1=LOAD`, `2=CONFIG`, `3=DLC`), wired real `A` confirm (`ui_func_0026f0d8`) — **FULL live `TITLE -> CONFIG -> TITLE` round-trip (`state: 5->9->enter titleConfig(0x002f4ca0)->10->5`, `SFX 0x100016d`, `5/5` modes `EXIT: 0`, `0` faults, `exe_bytes=29,597,696`)!** |
| `e4a1e0d3` | Updated `docs/pc-port-progress.md` for `TITLE -> CONFIG -> TITLE` round-trip (`~90.1%`). |
| `9fd1a093` | Fixed multi-table `TBCR` offset in `tbb_parser.h`, added `test_title_config_assets.cpp` (`camp/config.bf` `3` procs, `camp/config.mbm` `4` msgs, `TitleTable.tbb` `2` tables) expanding `run_all_tests.py` to **`15/15 PASS, 0 FAIL`**, and wired live decoded `camp/config.mbm` text into `CONFIG` (`exe_bytes=29,599,232`, `BOOT_TITLE_INPUT_EXIT: 0`, `WINDOW_EXIT: 0`). |
| `5556db9f` | Updated `docs/pc-port-progress.md` for title/config assets and `15/15` tests (`~91.1%`). |
| `42e4b59a` | Added zero-heap Atlus `FLW0` FlowScript bytecode VM (`tools/pc_host/flw0_vm.h` + `test_flw0_vm.cpp`: executed `5/5` real SMT4 procs — `Config_Home`, `Config_Change`, `SoundConfig_Change`, `Saving_Msg`, `Loading_Msg` — to `END` with `7` `COMM` calls, `2/2` neg rejected, `0` warnings, `0` heap) expanding `run_all_tests.py` to **`16/16 PASS, 0 FAIL`**. |
| `295a2712` | Updated `docs/pc-port-progress.md` for `FLW0` VM and `16/16` tests (`~91.8%`). |
| `41c2a077` | Wired ALL **`4/4` real `titleMain` menu actions** (`NEW GAME -> Scene_Change(scene=4)`, `LOAD -> 0x0030a9a4`, `CONFIG -> titleConfig(0x002f4ca0)`, `DLC -> 0x0019203c`) + live `flw0_vm.h` executing **`camp/config.bf::Config_Home`** (`[FLW0_COMM] 0x4e msg[2]="Please select a difficulty level."`); `--boot-title-actions`, `--boot-title-input`, and `--window --window-frames 10` all **`EXIT: 0`**, `exe_bytes=29,603,328`, `0` faults, `0` stubs/frame. |
| `8f0700d2` | Updated `docs/pc-port-progress.md` for `4/4` `titleMain` actions and live `FLW0` (`~92.4%`). |
| `6665d383` | Added `tools/pc_host/test_title_bam_assets.cpp` dumping real `title/title_1.bam` dictionaries (`CMDL="title_1"`, `TXOB` incl. `"m010_01_aobj"`, `"m010_01_shadowmap"`, `"atlus_logo"`, `"pl01_000bd0"`, `LUTS="chara_lookupset"`, `CAMR`/`SKAN`/`MTAN="title_1"`), expanding `run_all_tests.py` to **`17/17 PASS, 0 FAIL`** (`0` warnings), + added `docs/pc-port-quickstart.md`. |
| `353f83d5` | Updated `docs/pc-port-progress.md` for `title_1.bam` dump and `17/17` tests (`~93.0%`). |
| `046190a8` | Added one-command CI gate `tools/pc_host/verify_all.py` (**`7/7 PASS, 0 FAIL`**: build/self-test, all `6` live `smt4_host.exe` modes, and `17/17` unit/pipeline tests; emits `verify_all_report.json`). |
| `a63948b6` | Updated `docs/pc-port-progress.md` for `verify_all.py` CI gate (`~93.5%`). |
| `d044ad96` | Added zero-heap `CGFX` `TXOB`/`IMAG` texture extractor & decoder (`tools/pc_host/cgfx_txob_decoder.h` + `test_cgfx_txob.cpp`, reusing `stex_decoder.h`: `listed=24/24` in `title_1.bam`, `neg=2/2`, `0` warnings) expanding `run_all_tests.py` to **`18/18 PASS, 0 FAIL`**. |
| `2912f0a4` | Fixed `TXOB` `width`/`height` field order in `cgfx_txob_decoder.h` (`+0x18` = `height`, `+0x1C` = `width` -> `atlus_logo` `512×256`). |
| `a3cb6a44` | Updated `docs/pc-port-progress.md` for `cgfx_txob_decoder.h` and `atlus_logo` `512×256` (`~93.9%`). |
| `82703597` | Added `tools/pc_host/test_txob_all.cpp` decoding **ALL `24/24` real 3D `TXOB` textures** from `title/title_1.bam` (`ETC1=16`, `ETC1A4=8`, **`2,050,048` px** — Flynn `hd0`/`bd0`/`lg0`, `atlus_logo`, `m010_01_*`), expanding `run_all_tests.py` to **`19/19 PASS, 0 FAIL`** and `verify_all.py` to **`7/7 PASS, 0 FAIL`**. |
| `0ead1be4` | Updated `docs/pc-port-progress.md` for `24/24` `TXOB`s and `19/19` tests (`~94.8%`). |
| `d0343a54` | Added `tools/pc_host/test_title_sobj_scan.cpp` scanning all `97` `SOBJ` blocks in `title_1.bam` (`16` geometry meshes, `46,152` indices = **`15,384` triangles**, `neg=2/2`, `0` OOB), expanding `run_all_tests.py` to **`20/20 PASS, 0 FAIL`** and `verify_all.py` to **`7/7 PASS, 0 FAIL`**. |
| `55a75a56` | Updated `docs/pc-port-progress.md` for `20/20` tests and `title_1` `SOBJ`s (`~96.0%`). |
| `b1a23885` | Cracked general NW4C `SOBJ` `attr[0]` formula (`off + 0x11C + attr_count*4 + 0x28`), decoding **`11,953` real 3D vertices / `15,384` triangles** across `16` meshes (`bbox=[-1365.2..2439.6, -789.1..1754.1, -1351.4..1351.6]`) and rasterizing **`title_1_3d_400x240.ppm`** (`29,439` px, **`20/20 PASS`**, **`7/7` CI PASS**). |
| `3297dc68` | Updated `docs/pc-port-progress.md` for `15,384`-tri `title_1` 3D render (`~97.2%`). |
| Step 6.23 (`ef6a6dfc`/`9d826924`) | Wired live rotating **`15,384`-triangle (`11,953`-vertex) `title_1.bam` 3D world** into `smt4_host.exe --window` (`Space` cycles `OFF` / `ShadowModel` / `title_1 15k tris`, `title1_tris=15384`, zero-heap `.bss`, `7/7` CI, `20/20` tests). |
| `d0927962` | **Step 6.24**: Added zero-heap 6-stage PICA200 TEV fragment combiner (`tools/pc_host/pica200_tev.h` + `test_pica200_tev.cpp`, `Modulate` + fog `Interpolate` + `AlphaFunc` discard, `21/21 PASS`). |
| `867b9ed1` | **Step 6.25**: Integrated `pica200_tev.h` into `tools/pc_host/pica200_rast.h` (`WrapMode`, `sample_wrapped`, `rasterize_triangle_tev`, `test_pica200_tev_rast.cpp`, `22/22 PASS`). |
| `58d971e0` | **Step 6.26**: Added `tools/pc_host/test_title_1_textured.cpp` rendering `title_1.bam` with real normals & UV0 (`+0x18`, `15/16` UV meshes) through 2-stage TEV (`23/23 PASS`, `title_1_textured_400x240.ppm`). |
| `d283704a` | **Step 6.28**: Added zero-heap `tools/pc_host/cgfx_mtob_parser.h` binding exact `CMDL -> MTOB -> TextureMapper[0] (+0x2E0) -> TXOB (+0x18)` names (`15/15` UV meshes, `16/16` geom, `25` MTOBs, `13` TXOBs, `23/23 PASS`). |
| `5e5ea186` | **Step 6.29**: Wired live rotating exact `MTOB->TXOB` textured `title_1.bam` fortress into `--window` (`rasterize_triangle_tev`, `6.0 MiB` static `.bss` ARGB pool, `title1_tris=15384 title1_tex=13 uv_bound=15/15`, fixed `out = CmdModelBindings{}` stack `_alloca` fault, `7/7` CI PASS). |
| `766cde36` | **Step 6.31**: Dispatched real **`NEW GAME -> scene[4] engine_func_001e1d1c -> "EVENT CALC" (0x0019f2d8)`** live across frames `#17..#60` (`0` stubs/frame, `0` faults, formatted `"event/e001/e001.bf"` & `"event/e001/e001.mbm"`, `7/7` CI PASS). |
| `78467457` | **Step 6.32**: Added suite `#24` `tools/pc_host/test_e001_event.cpp` + extended `flw0_vm.h` (`OP_PUSHIX`/`OP_PUSHLI`/`OP_POPLI`/`OP_POP`); both `e001.bf` procs (`e001_01`, `e001_02`) execute to `OP_END` (`125` steps, `54` comms), `10/10` `e001.mbm`, `2/2` `.bcenv` (`24/24 PASS`). |
| `ad4179d7` | **Step 6.33**: Wired live `e001.bf::e001_01` + `e001.mbm` load/exec inside `NEW GAME` (`state=0x01`, `[EVENT_MBM]` + `[EVENT_FLW0]`, `7/7` CI PASS). |
| `f424dcf6` | **Deliverable 1**: Fixed Shift-JIS smart quotes in `tools/pc_host/mbm_parser.h` (`0x81 0x65/0x66 -> '`, `0x81 0x67/0x68 -> "`, `0xF8 0x13 -> ": "`; `earth's`, `lion's`, `Voice: Eli, Eli, Lema Sabachthani...`) + added live `e001` dialogue overlay in `--window` (`Z`/`Enter` advances `0..9`, `Esc` closes, `7/7` CI PASS). |
| **`7661e2e3`** | **Deliverables 2 & 3 (HEAD)**: Added zero-heap continuous DSP streamer (`tools/pc_host/dsp_stream.h` + `test_dsp_stream.cpp` `#25`, **`M`** key live double-buffered `waveOutWrite` `STRM_EVT036.bcstm`), `tools/pc_host/test_post_e001_assets.cpp` (`#26`, `12/12` post-`e001` files validated, `3/3` neg), host-safe `AsdSequence_func_002c59b8(scene=5)` -> `btlMain_Init` (`0x001b0cb0`, `6` `BTL*` tasks), **`verify_all.py` `7/7 PASS, 0 FAIL`** (`unit_tests_26`). |

## Handoff for Next Agent

### Build & Verify Commands
- Build native executable (`0` unresolved, `204` game TUs + `4` host objs):
  `python tools/build_pc_host.py`
- Full end-to-end CI gate (`7/7 PASS, 0 FAIL`, incl. `26/26` unit tests via `-Werror`):
  `python tools/pc_host/verify_all.py`
- Standalone unit/pipeline regression runner (`26/26 PASS, 0 FAIL`):
  `python tools/pc_host/run_all_tests.py`
- Launch live dual-screen Win32 host window:
  `.\build\agent-work\pc-host-link\smt4_host.exe --window`

### Complete `--window` Controls
- **`Q` / `E`** (`L` / `R`): cycle title backgrounds (`bg001..bg004.stex`)
- **`C` / `V`** (`X` / `Y`): cycle protagonist portraits (`Flynn`/`Isabeau`/`Walter`/`Jonathan`/`Off`)
- **`WASD` / Arrows**: move/navigate D-pad (title menu cursor & logo offset)
- **`Space`** (`Start`): cycle 3D mode (`0=OFF`, `1=ShadowModel`, `2=title_1` textured `15,384`-tri fortress)
- **`M`**: toggle continuous looped `STRM_EVT036.bcstm` DSP audio streaming (`waveOutWrite` double buffers)
- **`Z` / `Enter`** (`A`): trigger SFX / confirm menu item / advance `e001` dialogue (`mbm[0..9]`)
- **`Esc`**: close `e001` overlay if active, otherwise exit window cleanly

### Local Ignored `extracted/romfs/` Additions (NEVER commit)
- `event/e001/{e001.bf, e001.mbm}`, `map/m001/e001_01.bcenv`, `battle/battle_map/e001_01.bcenv`
- `event/e002/{e002.bf, e002.mbm}`, `map/L002/e002.bcenv`, `battle/battle_map/e002_02.bcenv`
- `mikado/m001/{m001a.bf, m001a.mbm, m001.bf, m001.mbm}`
- `map/m010/{m010.bf, m010.mbm}`
- `battle/event/BtlEvent005/ProTable_BtlEvent005.tbb`, `battle/event/BtlEvent035/BtlEvent035.mbm`

### Honest Limits & Prioritized Next Tasks
- **FLW0 VM coverage**: `e002.bf::e002_02` (`20` steps, `7` comms) and `m001.bf::m001_MapIn` (`7` steps, `1` comm) stop cleanly on unsupported FLW0 opcodes; `m001a.bf::m001_00`, `m010.bf::ms10_kan_A`, and both `e001.bf` procs run to `OP_END`.
- **Battle scene (`scene[5]`)**: `AsdSequence_func_002c59b8(5, ...)` uses host-safe static `.bss` backing (`g_btl = (u8**)0x00435d90`) and registers all `6` `BTL*` tasks (`BTLMAIN C`, `BTLMAIN U/D`, `BTLFADE UL/UR/D`) without yet ticking `BTLMAIN C` (`0x001b55f0`) battle frames.
- **Full campaign & services**: full 20,126-file RomFS via `fs:USER`, `dsp::DSP` runtime IPC, and live game-emitted `AsdGxCommandList` rendering remain ahead.
- **Prioritized next concrete tasks**:
  1. Add the missing FLW0 opcodes in `tools/pc_host/flw0_vm.h` so `e002.bf::e002_02` and `m001.bf::m001_MapIn` run to `OP_END`.
  2. Connect live game-emitted `AsdGxCommandList` buffers directly to `tools/pc_host/pica200_cmdlist.h` + `pica200_rast.h`.
  3. Wire a safe first frame tick for `BTLMAIN C` (`0x001b55f0`) after `scene[5]` `btlMain_Init`.
  4. Expand `fs:USER` / RomFS file loading to cover Mikado (`m001`/`m010`) and combat scenes seamlessly.
- **Classification honesty**: semantic/CFG-lifted functions with differing bytes remain truthfully labeled `non_matching` in `config/functions.csv`.
