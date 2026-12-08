# H18 Runtime Blocks Contract (`src/engine/runtime_blocks.cpp`)

Verified against `extracted/exefs/code.bin` (ARMv6K / 3DS `.text` base `0x00100000`), `config/functions.csv`, `include/engine/runtime_blocks.h`, and `src/engine/runtime_blocks.cpp`.

All 4 `__attribute__((naked))` functions in `src/engine/runtime_blocks.cpp` match `extracted/exefs/code.bin` byte-for-byte:

| Function | Address Range | Size (B) | `runtime_blocks.cpp` Lines | `config/functions.csv` | C++ Draft Lines | Readiness |
|---|---|---|---|---|---|---|
| `crt_func_00101308` | `0x00101308..0x00102338` | 4,144 (`0x1030`) | 1428–1689 | `matching`, `crt` | 963–1425 | Needs pinned `.data` bindings + `svc #0x28` + 23 `AsdProcess` literal callbacks/strings |
| `func_00142bf0` | `0x00142bf0..0x00143b98` | 4,008 (`0xfa8`) | 2009–2262 | `matching`, `unknown` | 1695–2006 | **Ready now** (fix 3rd arg to `func_002aa938`, `*extra` ordering on screens 1/2, pinned globals) |
| `camp_func_002831f0` | `0x002831f0..0x002840b8` | 3,784 (`0xec8`) | 2577–2816 | `matching`, `camp` | 2268–2574 | **Ready with Thumb/pinned fixes** (`blx 0x002b7f0a` has `count > 10` path `0x002b7d0c`, opcode range `9..23`, pinned `0x0043DA90`) |
| `func_003b11a8` | `0x003b11a8..0x003b236c` | 4,548 (`0x11c4`) | 669–957 | `matching`, `unknown` | 216–666 | Needs draft fixes (`func_003fca6c` temp args + `0x003b1f94..0x003b22ec` RB-tree erase/rebalance block) |

---

## Global / Linkage Findings (Applies to All 4 Functions)

1. **Pinned `.data`/`.bss` Globals vs C++ Storage:**
   `src/engine/runtime_blocks.cpp` (lines 205–212) defines 8 new C++ globals in `namespace smt4::engine` (`g_RenderRegisterBase`, `g_CrtOverlayFlag`, `g_CrtModeContext`, `g_CrtMainState`, `g_LcdGpuState`, `g_GpuCommandCursor`, `g_GpuCommandEnd`, `g_CampLayoutRoot`) initialized to `nullptr`/`0`. Other translation units (`leaf_batch30_b.cpp`, `leaf_batch32_c.cpp`, `leaf_batch45_c.cpp`, `leaf_batch46_a.cpp`, etc.) read/write the **pinned image addresses** directly (`0x0044EA00`, `0x0044D048`, `0x0044E368`, `0x00446DB0`, `0x004655C0`, `0x004652A0`, `0x004652A4`, `0x0043DA90`). Any C++ replacement in a hybrid image **must** bind to those pinned addresses (via `reinterpret_cast<...>(addr)` or linker symbol aliases), not separate C++ variables.
2. **Linkage Mismatch:**
   `include/engine/runtime_blocks.h` declares all 4 functions in `namespace smt4::engine` (C++ mangled linkage), and `src/crt/start.cpp` notes `crt_func_00101308` has C++ linkage in `engine/asd_symbols.h`, whereas callers in `leaf_batch33_c.cpp`, `leaf_batch34_c.cpp`, `leaf_batch41_c.cpp`, `leaf_batch45_c.cpp`, and `leaf_batch46_a.cpp` declare `extern "C"` prototypes. Keep `namespace smt4::engine` matching `runtime_blocks.h` (or add `extern "C"` aliases if linking directly with `extern "C"` callers).

---

## 1. `func_00142bf0` (`0x00142bf0..0x00143b98`, 4,008 B)

- **Signature & ABI:** `u32 func_00142bf0(LcdRenderConfig* config, u32 screen)` (AAPCS ARM, VFPv2/VFPv3 single-precision floats). Returns `0` on success, `0x501` if `screen > 2` on the disabled/zero-address path, `0x502` if `config->address_34 == 0` (when screen present) or `config->mode_48` is unsupported.
- **Direct ARM Callers (1):**
  - `0x001370a0` (`func_00136fcc+0xd4`, `src/engine/leaf_batch34_c.cpp`), `bl`.
- **Direct Callees (2, both ARM):**
  - `func_00147994(u32 address)` (`0x00147994`, 60 B, `leaf_batch15_c.cpp`) — translates virtual framebuffer address to physical address.
  - `func_002aa938(u32 reg, u32 count, const void* data)` (`0x002aa938`, 228 B, `leaf_batch35_b.cpp`) — submits PICA200 register packet. Called with `(0x81, 0x0A, &regs->color0_04)` for screen 0, `(0x91, 0x06, &regs->color1_44)` for screen 1, `(0x99, 0x06, &regs->color2_64)` for screen 2.
- **Memory / Struct Effects:**
  - Reads `*(u8**)0x004655C0` (`g_LcdGpuState`), checks availability byte `gpu[0x104 + screen]` (`0x00142c10`), and mutates `LcdRegisterBlock` at `gpu + 0x770`:
    - Disabled/zero-address path (`0x00142c2c..0x00142c78`): clears bit `1 << screen` in `flags_00` (`+0x00`); returns `0x501` if `screen > 2`, `0x502` if `present != 0 && address_34 == 0`, else `0`.
    - Active path: packs `config +0x18..+0x24` (`* 255.0f`) into `color`, updates `format` (`+0x40`/`+0x44`), `size` (`+0x28` alpha encoding), `control` (mode `0x6E00` flag at `gpu + 0xF8`, `format_08`/`format_0c`, `mode_00`, `mode_04`, `field_14`, `count_68`), `address` (`func_00147994`), sets bit `1 << screen` in `flags_00`, calls `func_002aa938`, and for screen 0 only appends `{regs->extra0_38, 0x000F008E}` to `g_GpuCommandCursor` (`0x004652A0`) if `< g_GpuCommandEnd` (`0x004652A4`).
- **Draft Discrepancies Found (`runtime_blocks.cpp:1695-2006`):**
  1. **`SubmitChannel` bug:** Calls `func_002aa938(reg, count)` without the 3rd `data` argument (`&regs->color0_04` / `color1_44` / `color2_64`), causing it to default to `nullptr`.
  2. **Screen 1/2 `extra` write order:** On screen 0 (`0x00142e1c..0x00142e34`), `extra0_38` is updated *before* the `mode_48` validity check; on screens 1 and 2 (`0x001436e0..0x001436f4`, `0x00143b5c..0x00143b70`), `extra1_58`/`extra2_78` is updated *after* `mode_48` validation and `func_00147994`. The draft writes `*extra` before `mode_ok` for all screens.
  3. **Null `config` check:** Original ARM does not null-check `config` (`r0`); the draft's `if (!config) return 0x502u;` is safe/defensive.

---

## 2. `camp_func_002831f0` (`0x002831f0..0x002840b8`, 3,784 B)

- **Signature & ABI:** `void camp_func_002831f0(u32 layout_opcode)` (AAPCS ARM, no return value set before `pop {r4-r8, sb, sl, pc}` at `0x00283220`).
- **Direct ARM Callers (8):**
  - `0x00263130` (`camp_func_00262f6c+0x1c4`, `bl`)
  - `0x0026a7a0` (`camp_func_0026a62c+0x174`, `b` tail-call; note `leaf_batch41_c.cpp:1989` declares `u32 camp_func_002831f0(u32)` for tail-call syntax)
  - `0x0028ab0c` (`Camp_Init+0x484`, `bl`)
  - `0x0029a1ec` (`engine_func_0029a03c+0x1b0`, `bl`)
  - `0x0032e0f4`, `0x0032ea90`, `0x0032f018`, `0x0032f62c` (`Camp_SubModeProcess`, `bl` / `blne`)
- **Direct Callees (4 targets, 129 call sites):**
  - `camp_func_002a0fac()` (1x at `0x00283200`) — returns `u8* stream`.
  - `camp_func_0029f0f4(void* slot)` (60x) — resolves element count from `CampLayoutState` source slot.
  - `0x002b7f0a` (54x via `blx #0x2b7f0a`, **ARM-to-Thumb**!) — Thumb sorted-insert/sort routine inside `camp_func_002b7f08` (`src/engine/leaf_batch42_a.cpp`, where `0x002b7f08` is the previous function's `pop {r4-r7, pc}` and `0x002b7f0a` is the real entry `push {r0-r7, lr}`).
  - `0x0027f3d4` (14x via `bl #0x27f3d4`) — ARM-to-Thumb veneer (`ldr pc, [pc, #-4]; .word 0x002b7f0b`) inside `script_vm_func_0027f230` (`leaf_batch44_c.cpp`) that also jumps to `0x002b7f0a | 1`.
- **Memory / Struct Effects:**
  - Reads `*(u8**)0x0043DA90` (`g_CampLayoutRoot` / `CampLayoutState*`), jumps via `sub r0, r6, #9; cmp r0, #0xf; ldrlo pc, [pc, r0, lsl #2]` (`0x0028320c..0x0028321c`) for `layout_opcode` in `[9, 23]` (opcodes `12`, `14`, `15`, `16`, and `>= 24` return immediately).
  - Interprets byte `stream[offset]` (`bit 7` selects one of two comparator callbacks from the literal pool `0x00283fc0..0x002840b8`; `bits 0..6` match field opcodes) and sorts destination arrays in `CampLayoutState` with element size `8` (opcode `9`) or `2` (opcodes `10..23`).
- **Draft Discrepancies Found (`runtime_blocks.cpp:2268-2574`):**
  1. **Missing `count > 10` sort path in `CampInsert`:** The draft comment claims *"the listing has no separate count>0xA path"*, which is **false**: at `0x002b7f1a..0x002b7f20`, `0x002b7f0a` checks `cmp r6, #0xa; bls #0x2b7f24` and calls `bl #0x2b7d0c` when `count > 10`. Either call the Thumb entry `0x002b7f0b` directly (via Thumb-capable function pointer) or include the `0x002b7d0c` path.
  2. **Opcode upper bound:** `runtime_blocks.h:371` says `9..24`; actual `cmp r0, #0xf; ldrlo` covers `9..23` (`24` is out of range, `r0 = 15` is not `< 15`).

---

## 3. `func_003b11a8` (`0x003b11a8..0x003b236c`, 4,548 B)

- **Signature & ABI:** `u32 func_003b11a8(ScriptRuntimeState* state, u32 index, ScriptCursor* cursor, u32 end)` (AAPCS ARM). Returns:
  - `0`: success (`cursor->position += value <= end`).
  - `0x100`: `key == 0` fast-forward (`cursor->position += value`).
  - `0x43`: LEB128 read failure or `cursor->position > end` (resets `output_words[0..3] = 0`, `output_1478 = 0x40`, `output_147c = 0x10000`, `output_1487 = 0`, `output_1489 = 0`).
  - `0x44`: allocation / `func_003b01bc` failure.
  - `0x45`: `variant+0x08 != value` or `vtable[3](variant, stream + index) == 0` (performs same reset as `0x43`).
  - `0x53`: pending child in `command_tree` already has `*(u8*)(child + 0x70) != 0` (invokes `state->callback_1480(0x0040FE80, *(u32*)(variant + 0x14))`).
- **Direct ARM Callers (1):**
  - `0x003b0a50` (`func_003b05cc+0x484`, `src/engine/leaf_batch45_c.cpp`), `bl`.
- **Direct & Indirect Callees:**
  - Direct ARM calls: `func_003b03b0` (LEB128), `func_003b01bc`, `func_003af524`, `func_00397158` (RB-tree insert), `func_00397208`, `func_00397314`, `func_00397398` (RB-tree erase/rebalance), `func_003fca6c`, `func_0022c198`, `func_0022c1cc`, `func_0022c6f8`.
  - Indirect calls (`blx r1/r2/r3`): allocator `vtable[0]` (alloc), `vtable[2]` (OOM log with embedded string `"MoLive::Allocator: not enough memory to allocate %d bytes !!!\n"` at `0x003b178c` and `0x0040FE40`), payload `vtable[3..6]`, `state->callback_1480`.
- **Draft Discrepancies Found (`runtime_blocks.cpp:216-666`):**
  1. **Incomplete `func_003fca6c` call in `CreateChildRecord` (`runtime_blocks.cpp:404-409`):** The draft passes zeroed `temp_a[0x30]` and `temp_b[0x30]` to `func_003fca6c`, whereas `0x003b16fc..0x003b1764` populates stack temporaries with `{ *(parent_payload + 0x14), allocator, inserted, ... }`.
  2. **Missing RB-tree cleanup block (`0x003b1f94..0x003b22ec`):** After `AppendNode` (`0x003b1f54..0x003b1f90`), the ARM code executes an RB-tree node unlink/rebalance using `func_00397314`, `func_00397398`, and `func_00397208` that is not present in the draft.

---

## 4. `crt_func_00101308` (`0x00101308..0x00102338`, 4,144 B)

- **Signature & ABI:** `void crt_func_00101308(void)` (`[[noreturn]]` — infinite `main_loop` at `0x00101b7c`, no return instructions in the function).
- **Direct ARM Callers (1):**
  - `0x0010001c` (`__start+0x1c`, `src/crt/start.cpp`), `bl`.
- **Direct Callees & SVCs:**
  - 128 unique ARM callees (`engine_func_002c5fbc`, `AsdTask_CreateCalc` / `engine_func_002c5978` 23x for the 23 draw tasks, `func_002c584c` 10x, `engine_func_0010b578`, `func_00103744`, `func_001076a0`, `battle_func_00123858`, `nn_sdk_func_002c5644`, etc.).
  - `svc #0x28` (`nn::svc::GetSystemTick`) at `0x00101b80` (stored to `g_CrtMainState.tick_20` at `0x00446DB0 + 0x20`) and `0x00101f08` (stored to `g_CrtMainState.tick_28` at `0x00446DB0 + 0x28`).
- **Memory / Embedded Data:**
  - Mutates `CrtMainState` at `0x00446DB0`, reads/writes `g_RenderRegisterBase` (`0x0044EA00`), `g_CrtOverlayFlag` (`0x0044D048`), `g_CrtModeContext` (`0x0044E368`).
  - Contains embedded ASCII strings in its literal pools (`"nwgfx_DefaultShader.bcsdr"`, `"tex/sdds4TopDir.dat"`, and the 23 draw task names `"BeforeDraw1L"`, `"Draw1SetTargetProc"`, ..., `"DrawDFadeProc"`).
- **Readiness Notes:**
  - The `#if 0` draft (`runtime_blocks.cpp:963-1425`) covers the bring-up, 23 `CreateDrawTask` calls, `TickDeltaToMicroseconds`, and frame loop, but requires: (a) pinned `.data`/`.bss` address bindings (`0x00446DB0`, `0x0044D048`, `0x0044E368`, `0x0044EA00`), (b) an ARM `svc #0x28` implementation for `nn::os::GetSystemTick()`, and (c) verification of all 23 `CreateDrawTask` callback addresses and `TickDeltaToMicroseconds` sign-correction stage (`kTickMagic1`).
