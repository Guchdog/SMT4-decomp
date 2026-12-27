# SMT4 Native PC Port Progress Dashboard

> Branch: `codex/semantic-equivalence-experiment`  
> Verified HEAD: `4863a967`  
> Target: native 32-bit Windows (`i686-w64-mingw32`), **zero emulator** (`build/agent-work/pc-host-link/smt4_host.exe`)

## Weighted Phase Summary

| Phase | Weight | Status | Verified Notes |
| --- | ---: | --- | --- |
| 1. C/C++ Decompilation (`src/`) | 10% | **99.93%** | `10,924 / 10,932` functions de-nakeded (`8` irreducible plain `naked`: `start.cpp=2`, `leaf_matching.cpp=3`, `23_a:0x152688`, `42_a:0x2b7f08`, `46_c:0x10024c`; plus `8` pinned `naked, used` in `src/exact_byte_spans.cpp`). `config/functions.csv`: `non_matching=10,341`, `matching=618`, `matching_span=8`. |
| 2. Native `i686` Compile + Link | 15% | **100%** | `204 / 204` real `.o` object files compiled (`--target=i686-w64-mingw32 -DSMT4_HOST_BUILD`), linked into `smt4_host.exe` (`29,553,152 B`), `link_exit=0`, `raw_unresolved_count=0`, `normalized_unresolved_count=0`, `self_test_exit=0`. |
| 3. `nnMain` Boot Init | 15% | **In progress** | Live `nnMain` (`crt_func_00101308`, `src/engine/runtime_blocks.cpp:712`) reaches **line `786`** — `4` lines before `"nwgfx_DefaultShader.bcsdr"` (`L790`), `AsdModel_func_0010495c()` (`L800`), and `script_vm_func_001041d8()` (`L801`). |
| 4. RomFS / Assets | 10% | **Early** | `extracted/exefs/icon.bin` (`SMDH` 48×48 RGB565) decoded & rendered to `smt4_icon.ppm` / Win32 `--window`. `DefaultTextureVS.shbin` request intercepted. Full RomFS extraction from the private `.cia` (`tools/extract.py`) and `fs:USER` mount remain. |
| 5. 3DS OS HAL (IPC / SVC / Services) | 20% | **Early** | HLE covers `7` services (`srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U`), `LightLock::Lock`, `GetSystemTick` (`svc #0x28`), `SleepThread` (`svc #0x0a`), `SendSyncRequest` (`svc #0x32`). Real `fs:USER`, `hid` input, `dsp::DSP` audio, and full `r1..r3` SVC outputs remain. |
| 6. PICA200 / GSP GPU Backend | 30% | **Not started** | Win32 GDI dual-screen `400×240` + `320×240` placeholder shell (`--window`) exists. Shader upload (`nwgfx_DefaultShader.bcsdr` / `DefaultTextureVS.shbin`), display-list execution, `gsp::Gpu`, and OpenGL/D3D11/Vulkan PICA200 backend remain. |

## Hard Measurable Counters (`4863a967`)

| Counter | Value | Notes |
| --- | --- | --- |
| `nnMain` line reached | **`786`** | Entry `src/engine/runtime_blocks.cpp:712`; next landmark `L790` (`"nwgfx_DefaultShader.bcsdr"`) |
| 3DS OS services connected | **`7`** | `srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U` |
| `rom:/` assets requested / loaded | **`1 / 0`** | `DefaultTextureVS.shbin` intercepted; full RomFS not yet extracted/mounted |
| Defined symbols (raw / normalized) | `18,196 / 13,739` | `alias_count=6,081`, `crt_deferred=7` |
| Stubbed symbols (total) | `940` | `tools/gen_pc_host_shims.py` (`raw_unresolved=0`, `normalized_unresolved=0`) |
| Active `[STUB]` calls during boot | **`31`** (`12` unique) | Incl. `UiGpu_SetRenderMode` (`0x00117ec0`), `UiGpu_SetViewportParams` (`0x00117e0c`) |
| `[SVC]` calls during boot | **`33`** | Incl. `srv:`, `cfg:u`, `hid:USER`, `ptm:u`, `err:f`, `nim:aoc`, `APT:U`, `svc #0x28`, `svc #0x0a` |
| `[LOCK]` calls during boot | **`16`** | `nn::os::LightLock::Lock` (`engine_func_001464f8`) |
| `[ALLOC]` calls during boot | **`47`** | Real heap allocations via `g_AsdMemory` + GPU allocator trampolines |
| `[SHADER]` / `[IO_R/W]` calls | **`1 / 0`** | Null shader upload guarded; GPU MMIO not yet wired |
| Executable size (`smt4_host.exe`) | `29,553,152 B` | Literal 3DS VA `0x00101000..0x00801000` mapped RWX inside PE image |

## Milestone History (`1de699ac` → `4863a967`)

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
| `4863a967` | Skipped `0x0010716C` display-list callback and `engine_func_001059b4` -> **`nnMain` line `786`**. |

## Honest Limits & Remaining Work

- **Not yet rendered**: no real PICA200/GSP frame is rendered yet; `--window` shows the decoded `SMDH` `icon.bin` and dual-screen placeholder/telemetry.
- **RomFS & assets**: `extracted/romfs/` currently contains only `saveLoadUI` (`bf`/`mbm`/`tbb`, no textures). Extracting full RomFS assets from the private `.cia` (`tools/extract.py`) and implementing `fs:USER` / `AsdLoadFile` backed by real files is required for shaders/models/textures.
- **3DS HAL & runtime fidelity**: `940` symbols remain stubbed at link time (`12` unique hit during current boot); `_cfg_svc` currently captures `r0` only on non-ARM lifted sites (SVCs returning `r1..r3` need out-refs in the long-term HAL); `hid` input and `dsp::DSP` audio are unimplemented.
- **Classification honesty**: semantic/CFG-lifted functions with differing bytes remain truthfully labeled `non_matching` in `config/functions.csv`.
