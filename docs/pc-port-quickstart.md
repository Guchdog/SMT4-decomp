# SMT4 Native PC Port — Quickstart

> Branch: `codex/semantic-equivalence-experiment`  
> Target: native 32-bit Windows (`i686-w64-mingw32`), **zero emulator**  
> Output binary: `build/agent-work/pc-host-link/smt4_host.exe`

## 1. Prerequisites

- **Toolchain**: MSYS2 `C:\msys64\clang64` (`clang++.exe`) and `C:\msys64\mingw32` (32-bit CRT/winpthreads/gcc-libs for `--target=i686-w64-mingw32`).
- **Python**: Python 3.10+ (stdlib only for build & test runners; `pycryptodome` for `tools/extract.py`).
- **Private game inputs (never committed, stay in ignored `extracted/`)**:
  - `extracted/exefs/code.bin` (`3,633,152 B`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
  - `extracted/romfs_index.json` (`20,126` indexed files)
  - Selective extracted boot/title/audio/config assets under `extracted/romfs/`:
    - Boot shaders & tables: `DefaultTextureVS.shbin`, `nwgfx_DefaultShader.bcsdr`, `ShadowModel.bcmdl`, `nwgfx_ShadowShader.bcsdr`, `tex/sdds4TopDir.dat`, `UserRenderCommandShader.shbin`
    - Title textures: `tex/stex/title/bg001..bg004.stex`, `frin.stex`, `isa.stex`, `wal.stex`, `yona.stex`, `rogo.stex`
    - Title scene & menus: `title/title.bcenv`, `title/title_1.bccam`, `title/title_1.bam`, `title/TitleTable.tbb`, `camp/config.bf`, `camp/config.mbm`
    - Save/load UI & audio samples: `saveLoadUI/SaveLoadUITable.tbb`, `saveloadUI.bf`, `saveloadUI.mbm`, `snd/stream/STRM_EVT036.bcstm`, `snd/voice/206005.bcwav`

## 2. Build & Test Commands

```powershell
# 1. Compile (204 TUs -> i686 .o), generate shims (0 unresolved), link & self-test
python tools/build_pc_host.py

# 2. Run all standalone zero-heap C++17 unit/integration suites (-Wall -Wextra -Werror)
python tools/pc_host/run_all_tests.py
```

## 3. CLI Modes (`build/agent-work/pc-host-link/smt4_host.exe`)

| Mode | Purpose | Expected Exit |
| --- | --- | --- |
| `--self-test` | Runs `nnMain` init + memory/SVC sanity checks headlessly. | `0` |
| `--boot-trace` | Traces `nnMain` boot + 60 FPS loop (`60` frames, `0` stubs/frame). | `0` |
| `--boot-title` | Invokes real `smt4::camp::titleMain_func_001eb02c(nullptr)`, ticks all `4/4` `"TITLE *"` tasks across `60` frames (`state: 0->1->2->3->4->5`, `0` stubs/frame). | `0` |
| `--boot-title-input` | Injects synthetic `DOWN`/`UP`/`A` inputs proving live cursor (`sel: 1->2->3->2`, `SFX 0x100016c`), `TITLE -> CONFIG` (`SFX 0x100016d`), live `flw0_vm.h` `Config_Home` (`camp/config.mbm`), and round-trip back to `state=5`. | `0` |
| `--boot-title-actions` | Verifies `NEW GAME` (`sel=0`, `A -> Scene_Change(scene=4)`) and remaining title-menu action hooks cleanly. | `0` |
| `--window` | Opens native Win32 dual-screen (`400×240` top + `320×240` bottom) 60 FPS loop driven through `pica200_cmdlist.h`. Add `--window-frames 10` for bounded deterministic smoke runs. | `0` |

## 4. Live Keyboard Controls (`--window`)

| Keys | 3DS Button / Action |
| --- | --- |
| `Up` / `Down` | Navigate real `titleMain` menu cursor (`0=NEW GAME`, `1=LOAD`, `2=CONFIG`, `3=DLC`) |
| `Z` / `Enter` | **`A`** — confirm menu item (and trigger decoded `BCSTM` WinMM chime in interactive mode) |
| `X` / `Backspace` | **`B`** — cancel / back |
| `Q` / `E` | **`L` / `R`** — cycle live `bg001..bg004.stex` title backgrounds |
| `C` / `V` | **`X` / `Y`** — cycle live `512×512` protagonist portraits (`Flynn`/`Isabeau`/`Walter`/`Jonathan`/`Off`) |
| `WASD` / `Arrows` | Move `rogo.stex` (`真・女神転生IV`) overlay via D-Pad mapping |
| `Space` | **`Start`** — toggle live rotating 3D `ShadowModel.bcmdl` preview (`UserRenderCommandShader.shbin`) |
| `Tab` | **`Select`** |
| `Esc` | Exit window cleanly |

## 5. Honest Current Scope vs. Remaining Work

- **Runs natively today**: `204/204` decompiled `src/` TUs linked as native `i686` code (`0` unresolved symbols); `nnMain` completes full init and runs at `0` stubs/frame; real `titleMain` registers & ticks all `4/4` `"TITLE *"` tasks, loads `title.bcenv`/`title_1.bccam`, navigates all 4 menu options, executes `camp/config.bf::Config_Home` via `flw0_vm.h`, and renders a live 3-layer PICA200 `cmdlist -> VS -> rast -> 400×240` title screen with decoded `ETC1`/`ETC1A4` textures and WinMM `BCSTM` audio.
- **Standalone zero-heap parsers/VMs** (`tools/pc_host/run_all_tests.py`): `nw4c_parser`, `pica200_vs`, `pica200_rast`, `stex_decoder`, `cgfx_cmdl`, `bcstm_decoder` (`.bcstm`/`.bcwav`), `tmtex_parser`, `pica200_cmdlist`, `pica200_pipeline`, `pica200_3d_scene`, `mbm_parser`, `atbc_parser`, `tbb_parser`, `flw0_parser`, `flw0_vm`, `title_config_assets` (`16/16` suites at `8f0700d2`).
- **Remaining for full gameplay**: PICA200 fragment/TEV combiner emulation & full live 3D `title_1.bam`/field/battle rendering; full 20,126-file RomFS extraction backed by real `fs:USER` IPC; continuous `dsp::DSP` streaming audio mixer; remaining link-time stubs (`938` symbols outside the booted title path) and `r1..r3` SVC out-params.
