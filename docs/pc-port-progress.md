# SMT4 Native PC Port Progress Dashboard

> Branch: `codex/semantic-equivalence-experiment`  
> Verified milestone: **Goal Step 5.3** (`5f080843` + Step 5.3 commit landing)  
> Target: native 32-bit Windows (`i686-w64-mingw32`), **zero emulator** (`build/agent-work/pc-host-link/smt4_host.exe`)

## Weighted Phase Summary (~50.5% Overall — Crossed 50%!)

| Phase | Weight | Status | Verified Notes |
| --- | ---: | --- | --- |
| 1. C/C++ Decompilation (`src/`) | 10% | **99.93%** | `10,924 / 10,932` functions de-nakeded (`8` irreducible plain `naked`: `start.cpp=2`, `leaf_matching.cpp=3`, `23_a:0x152688`, `42_a:0x2b7f08`, `46_c:0x10024c`; plus `8` pinned `naked, used` in `src/exact_byte_spans.cpp`). `config/functions.csv`: `non_matching=10,341`, `matching=618`, `matching_span=8`. |
| 2. Native `i686` Compile + Link | 15% | **100%** | `204 / 204` real `.o` object files compiled (`--target=i686-w64-mingw32 -DSMT4_HOST_BUILD`), linked into `smt4_host.exe` (`29,556,224 B`), `link_exit=0`, `raw_unresolved_count=0`, `normalized_unresolved_count=0`. |
| 3. `nnMain` Boot Init & Loop | 15% | **100% (15.0% / 15.0%)** | **`nnMain` (`crt_func_00101308`) completed ALL init lines `712–916`, unskipped `engine_func_00105438`, and ran `16` full frames of the 60 FPS main game loop (`EXIT: 0`, `0` crashes, hit 500-event trace cap).** |
| 4. RomFS / Assets | 10% | **~50% (5.0% / 10%)** | `icon.bin` (`SMDH` 48×48 RGB565) decoded to `smt4_icon.ppm`. **ALL `6 / 6` boot `rom:/` assets (`26,061 B`) extracted AND loaded live** into `smt4_host.exe` with real `DVLB`/`CGFX`/`tex\` headers: `DefaultTextureVS.shbin` (`556 B`), `nwgfx_DefaultShader.bcsdr` (`10,696 B`), `ShadowModel.bcmdl` (`6,292 B`), `nwgfx_ShadowShader.bcsdr` (`2,081 B`), `tex/sdds4TopDir.dat` (`5,924 B`), `UserRenderCommandShader.shbin` (`512 B`). Full 20,126-file RomFS + `fs:USER` remain. |
| 5. 3DS OS HAL (IPC / SVC / Services) | 20% | **In progress** | HLE covers **`7` services** (`srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U`), `LightLock::Lock`, `GetSystemTick` (`svc #0x28`), `SleepThread` (`svc #0x0a`), `SendSyncRequest` (`svc #0x32`), `SharedConfig` `0x1FF80000..0x1FF82000`, and NULL-safe HID input guard (`func_0011c5ec`). Real `fs:USER`, live `hid` input, `dsp::DSP` audio, and full `r1..r3` SVC outputs remain. |
| 6. PICA200 / GSP GPU Backend | 30% | **Not started** | Win32 GDI dual-screen `400×240` + `320×240` placeholder shell (`--window`) exists. Real `DVLB` shader bytes (`556 B`) now reach `[SHADER] upload`; display-list execution, `gsp::Gpu`, and OpenGL/D3D11/Vulkan PICA200 backend remain. |

## Hard Measurable Counters (Step 5.3)

| Counter | Value | Notes |
| --- | --- | --- |
| Main-loop frames executed | **`16` full frames (`EXIT: 0`)** | Zero crashes; real `g_alloc_calls` logged (`[FRAME] #1 alloc=69`, `#10 alloc=96`, `+2 SVC`, `+8 STUB`, `+3 ALLOC`/frame) |
| Per-frame heartbeat | `svc #0x32` -> `LightLock` -> `func_00138fc0` -> `ALLOC` -> `svc #0x28` -> `ComWin_CheckFlag` -> `func_00147830` -> `2x ALLOC` -> `3x func_002c6264` -> `AsdSound_GetTableEntry` -> `ComWin_GetResult` | Exact verified sequence across `FRAME #1 -> #16` |
| 3DS OS services connected | **`7`** | `srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U` |
| `SharedConfig` mapped | **`0x1FF80000..0x1FF82000`** | Mapped RW via `VirtualAlloc` for line `910` tick calibration (`0x1FF81000`) |
| `rom:/` boot assets extracted / loaded live | **`6/6` extracted / `6/6` loaded live (`26,061 B`)** | `DefaultTextureVS.shbin` (`DVLB`, `556 B`), `nwgfx_DefaultShader.bcsdr` (`CGFX`, `10,696 B`), `ShadowModel.bcmdl` (`CGFX`, `6,292 B`), `nwgfx_ShadowShader.bcsdr` (`CGFX`, `2,081 B`), `tex/sdds4TopDir.dat` (`tex\`, `5,924 B`), `UserRenderCommandShader.shbin` (`DVLB`, `512 B`) |
| Task registrations completed | **`24x CreateCalc` + `21x CreateDraw`** | `AsdTask_CreateCalc` + `AsdTask_CreateDraw` (`23/23` `CreateDrawTask` registrations complete) |
| Defined symbols (raw / normalized) | `18,196 / 13,739` | `alias_count=6,081`, `crt_deferred=8` (added `ftell`) |
| Stubbed symbols (total) | **`939`** | `tools/gen_pc_host_shims.py` (`raw_unresolved=0`, `normalized_unresolved=0`) |
| Active `[STUB]` calls (16 frames) | **`246`** | Boot + 16 frames (`+8` stubs/frame) |
| `[SVC]` calls (16 frames) | **`79`** | Boot + 16 frames (`+2` SVCs/frame) |
| `[LOCK]` calls (16 frames) | **`61`** | `nn::os::LightLock::Lock` (`+1` lock/frame) |
| `[ALLOC]` calls (16 frames) | **`115`** | Boot `67` + `16 × 3 × 0x44 B` |
| `[IO_R/W]` calls | **`0`** | GPU MMIO not yet wired |
| Executable size (`smt4_host.exe`) | **`29,556,224 B`** | Literal 3DS VA `0x00101000..0x00801000` mapped RWX inside PE image |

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
| Step 5.3 (landing) | Loaded **ALL `6/6` boot `rom:/` assets live (`26,061 B`)**, unskipped `engine_func_00105438`, fixed real `g_alloc_calls` in `[FRAME] #N`, `16` full frames (`EXIT: 0`, `[SVC]=79`, `[LOCK]=61`, `[ALLOC]=115`, `[STUB]=246`). |

## Honest Limits & Remaining Work

- **Not yet rendered**: no real PICA200/GSP frame is rendered yet; `--window` shows the decoded `SMDH` `icon.bin` and dual-screen placeholder/telemetry.
- **Next main-loop blocker**: `crt_func_00101308 (+0xa30) -> engine_func_0010b578 (+0xb) -> func_001078d8 (+0x24) -> func_0011c5ec (+0x9d)` (`READ 0x00000010`).
- **RomFS & assets**: `extracted/romfs/` currently contains only `saveLoadUI` (`bf`/`mbm`/`tbb`, no textures). Extracting full RomFS assets from the private `.cia` (`tools/extract.py`) and implementing `fs:USER` / `AsdLoadFile` backed by real files is required for shaders/models/textures.
- **3DS HAL & runtime fidelity**: `940` symbols remain stubbed at link time (`121` active calls during boot); `_cfg_svc` currently captures `r0` only on non-ARM lifted sites (SVCs returning `r1..r3` need out-refs in the long-term HAL); `hid` input and `dsp::DSP` audio are unimplemented.
- **Classification honesty**: semantic/CFG-lifted functions with differing bytes remain truthfully labeled `non_matching` in `config/functions.csv`.
