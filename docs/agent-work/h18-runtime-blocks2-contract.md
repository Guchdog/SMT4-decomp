# H18 Runtime Blocks 2 Contract (`src/engine/runtime_blocks2.cpp`)

Verified against `extracted/exefs/code.bin` (ARMv6K / 3DS `.text` base `0x00100000`), `config/functions.csv`, `include/engine/runtime_blocks2.h`, and `src/engine/runtime_blocks2.cpp`.

All 4 `__attribute__((naked))` functions in `src/engine/runtime_blocks2.cpp` match `extracted/exefs/code.bin` byte-for-byte:

| Function | Address Range | Size (B) | `runtime_blocks2.cpp` Lines | `config/functions.csv` | C++ Draft Lines | Readiness |
|---|---|---|---|---|---|---|
| `func_00160e90` | `0x00160e90..0x00161d50` | 3,776 (`0xec0`) | 302–540 | `matching`, `unknown` | 244–299 | **Ready now** (leaf, 0 globals, stride `0x400`) |
| `func_00164c08` | `0x00164c08..0x00165ac8` | 3,776 (`0xec0`) | 601–839 | `matching`, `unknown` | 547–598 | **Ready now** (leaf, 0 globals, stride `0x100`) |
| `func_00168980` | `0x00168980..0x00169840` | 3,776 (`0xec0`) | 900–1138 | `matching`, `unknown` | 846–897 | **Ready now** (leaf, 0 globals, stride `0x200`) |
| `func_002f9f54` | `0x002f9f54..0x002fad88` | 3,636 (`0xe34`) | 1558–1788 | `matching`, `unknown` | 1213–1555 | Needs pinned `.bss` bindings (`0x004EA81C`, `0x00472530`, `0x00472550`) + `extern "C"` linkage alignment |

---

## Global / Linkage Findings

1. **Pinned `.bss` Globals vs C++ Storage (`func_002f9f54`):**
   - `src/ui/ui_runtime.cpp:10` defines `ui::g_UiPartRenderState` as a standalone C++ global rather than binding to `0x004EA81C`.
   - `src/engine/asd_runtime.cpp:446-447` defines `g_TrailScratchA` and `g_TrailScratchB` as standalone C++ globals rather than binding to `0x00472530` and `0x00472550`.
   - `func_002f9f54` calls `ui_func_0030f418` (`0x0030f418`, naked ARM in `src/engine/leaf_batch37_c.cpp`), which reads `0x004EA81C + 0x100..0x10B` and writes the `3x4` rotation matrix to `0x004EA81C + 0x140`. Its caller `func_0021a610` (`src/engine/leaf_batch45_c.cpp:8355-8356`) also reads/writes `0x004EA810`, `0x004EA91C` (`0x004EA81C + 0x100`), and `0x00472560`.
   - In any hybrid image where `ui_func_0030f418` or `leaf_batch45_c.cpp` uses the pinned addresses, `func_002f9f54` **must** read/write the pinned `.bss` addresses (`0x004EA81C`, `0x00472530`, `0x00472550`), or all consumers must be migrated together.
2. **Linkage Mismatch (`func_002f9f54`):**
   - `include/engine/runtime_blocks2.h:169` declares `func_002f9f54` inside `namespace smt4::engine` (C++ mangled linkage).
   - `src/engine/leaf_batch45_c.cpp:8299` declares `extern "C" void func_002f9f54(u8* r6, u32 idx, const f32* pos, f32 scale);` and calls it at lines `8355` and `8367`.
   - C++ promotion should either add an `extern "C"` alias or update `leaf_batch45_c.cpp` to use `smt4::engine::func_002f9f54`.

---

## 1–3. `func_00160e90`, `func_00164c08`, `func_00168980` (`0x00160e90..0x00161d50`, `0x00164c08..0x00165ac8`, `0x00168980..0x00169840`, 3,776 B each)

- **Signature & ABI:** `void func_00160e90(PlaneFilterState* state)`, `void func_00164c08(PlaneFilterState* state)`, `void func_00168980(PlaneFilterState* state)` (AAPCS ARM, `r0 = state`, void return, preserves `r4..r11` / stack).
- **Direct ARM Callers (1 each):**
  - `func_00160e90`: `0x001634f4` (`func_001634cc+0x28`, `bl`, `src/engine/leaf_batch22_a.cpp:1316`).
  - `func_00164c08`: `0x0016726c` (`func_00167244+0x28`, `bl`, `src/engine/leaf_batch22_a.cpp:1335`).
  - `func_00168980`: `0x0016afe4` (`func_0016afbc+0x28`, `bl`, `src/engine/leaf_batch22_a.cpp:1354`).
- **Direct Callees:** None (pure leaf functions, 0 `bl`/`blx` calls, 0 global/static accesses).
- **Instruction Diff Across Variants:**
  - Across all 944 words (`3,776 B`), exactly 151 words differ between the three functions.
  - Every differing word is a stride-derived immediate for `plane_stride` = `0x400` (`func_00160e90`), `0x100` (`func_00164c08`), or `0x200` (`func_00168980`):
    - Plane `ldr` / `strb` displacements (`+stride`, `+2*stride`, `+3*stride`),
    - `pld` prefetch hints (`+0x420` / `+0x120` / `+0x220`, etc.),
    - Two row-step `add r0, r0, #(4*stride)` instructions (`+0x934` / `+0xe9c`: `#0x1000` / `#0x400` / `#0x800`).
- **Memory / Struct Effects:**
  - Reads `PlaneFilterState` (`0x18` B): `data` (`+0x04`), `cols` (`+0x08`), `rows` (`+0x0C`), `threshold_a` (`+0x10`), `threshold_b` (`+0x14`); `+0x00` is unused.
  - Replicates `threshold_a` and `threshold_b` across 4 byte lanes (`x | (x << 8)`, then `| (<< 16)`).
  - Processes 4 planes (`+0`, `+stride`, `+2*stride`, `+3*stride`) in 4-row strips (`rows` decremented by 4 until 0) and 8-byte column groups (`cols == 32` takes the 3-group fast path at `+0x958`; `cols > 32` multiples of 32 run 4-group `0x20`-byte chunks while `(counter -= 0x20) > 0`, then `counter += 0x18` single-group `0x08`-byte chunks while `(counter -= 0x08) > 0`).
  - Each 8-byte group reads `[base + p*stride + 0x04..0x0B]` and writes 4 filtered bytes to `[base + p*stride + 0x06..0x09]` using ARMv6 SIMD (`uxtb16`, `pkhbt`/`pkhtb`, `uhadd8`, `uqsub8`, `uqadd8`, `uadd8`, `usub8`/`sel`).
- **Draft & Readiness Notes:**
  - All three `#if 0` drafts (`runtime_blocks2.cpp:244-299, 547-598, 846-897`) and `PlaneFilterGroup` (`runtime_blocks2.cpp:125-235`) match the ARM instruction stream and SWAR semantics.
  - Can be promoted immediately via a shared `PlaneFilterImpl<u32 kPlaneStride>(PlaneFilterState* state)` template to avoid duplicating the outer/inner loop bodies.

---

## 4. `func_002f9f54` (`0x002f9f54..0x002fad88`, 3,636 B)

- **Signature & ABI:** `void func_002f9f54(SplineState* spline, u32 row, const f32* point, f32 time)` (AAPCS-VFP hard-float ARM: `r0 = spline`, `r1 = row`, `r2 = point`, `s0 = time`; `void` return).
- **Direct ARM Callers (3 sites in 1 function):**
  - `0x0021a718` (`func_0021a610+0x108`, `bl`, `src/engine/leaf_batch45_c.cpp:8355`).
  - `0x0021a9e4` (`func_0021a610+0x3d4`, `bl`, `src/engine/leaf_batch45_c.cpp:8367`).
  - `0x0021aae8` (`func_0021a610+0x4d8`, `bl`, `src/engine/leaf_batch45_c.cpp` — unsplit/non-matching caller).
- **Direct Callees (1 target, 2 call sites):**
  - `ui_func_0030f418(f32 angle)` (`0x0030f418`, 256 B, `matching`, `src/engine/leaf_batch37_c.cpp:2833`) at `0x002fa208` and `0x002fa4fc`. Builds a `3x4` rotation matrix at `0x004EA81C + 0x140` from `angle` (`s0`) and axis `0x004EA81C + 0x100..0x10B`.
- **Memory / Struct Effects:**
  - Mutates `spline->input`: sets bit 0 of `flags_58` (`+0x58`), shifts `12`-byte triples backwards by `0x24` bytes within row `row` (`base + 12 * input_count * row`) for `input_count > 3`, and writes `point[0..2]` to `vertex_row + 0x0C` (first vertex tangent).
  - Increments `spline->counters[row]` (`u16*` at `+0x18`) if `sample_count <= sample_limit`, where `sample_limit = ((input_count * 0xAAABu) >> 17) - 1`.
  - If `sample_count > 1`: computes `angle = dot(g_TrailScratchA, spline->vector) * (pi/2)`, normalizes tangent deltas, calls `ui_func_0030f418(angle)` and transforms `g_TrailScratchA` (`saved`) by `g_UiPartRenderState.matrix` to emit `position` (`+0x00`) and `normal` (`+0x18`) for `sample_count - 1` vertices (`0x24`-byte stride), updating `g_TrailScratchB` (`0x00472550`) and `g_UiPartRenderState` (`0x004EA81C`).
  - Replicates the final vertex's tangent into `position`/`normal` and copies it across any remaining slots up to `sample_limit`.
  - Mutates `spline->output`: sets bit 0 of `flags_58` (`+0x58`) and writes 8 cross-section `vec3`s at offsets `+0x00`, `+0x0C`, `+0x18`, `+0x24`, `+0x30`, `+0x3C`, `+0x48`, `+0x54` of `output->source->base + 12 * output->point_count * row` using scales `2.0f`, `1.3f`, `1.7f`, `0.85f` and `(2/3, 1/3)` / `(1/3, 2/3)` weights.
- **Draft & Readiness Notes:**
  - The `#if 0` draft (`runtime_blocks2.cpp:1146-1555`) accurately reflects the ARM implementation (including exact literal-pool float constants, `TransformRow`, `Normalize3`, `first_axis` snapshot, and tail replication).
  - **Blockers before enabling in a hybrid build:** (1) bind `g_UiPartRenderState` (`0x004EA81C`), `g_TrailScratchA` (`0x00472530`), and `g_TrailScratchB` (`0x00472550`) to their pinned `.bss` addresses so `ui_func_0030f418` and `func_0021a610` share state, and (2) align `extern "C"` vs `smt4::engine::` linkage with `leaf_batch45_c.cpp:8299`.
