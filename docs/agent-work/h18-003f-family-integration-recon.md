# H18 integration reconnaissance: initializer subentries `0x003f3274..0x003f34cc`

## Snapshot and scope

Audited checkout HEAD `53501ed746aa607196e193430f9b99e0566df141`. All declared packet input hashes still match, including `AGENTS.md`, production TU `src/engine/leaf_batch45_a.cpp`, configuration, review records and pinned original image `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`. HEAD advanced since dispatch, but none of the packet's declared/frozen inputs changed. No production source, ledger, board or emulator state was modified.

The catalog row at `0x003f31d8` covers 800 bytes, `[0x003f31d8,0x003f34f8)`. `func_003f31d8` is already readable C++ in the production TU and has a 116-byte candidate in its 156-byte entry `[0x31d8,0x3274)`. Immediately after it, production currently retains a naked ARM `.hword` body beginning at `0x003f3274`, preserving the adjacent original bytes through the remaining compound span. Keep this one 800-byte ledger row and the `0x31d8` implementation intact while handling subentries; the evidence does not support replacing the whole span as one function.

## Entry/placement map

| Original entry and available interval | Original extent | Current compiled candidate | Placement result |
|---|---:|---:|---|
| `0x003f3274`, `[0x3274,0x32f4)` | 128 B (112 B code + 16 B literals) | 120 B | Fits at original VMA; 8 B remain. |
| `0x003f32f4`, `[0x32f4,0x3320)` | 44 B (36 B code + 8 B literals) | 36 B | Fits; 8 B remain. |
| `0x003f3320`, `[0x3320,0x334c)` | 44 B | 36 B | Fits; preserve its distinct first-pair `base+8` effect. |
| `0x003f334c`, `[0x334c,0x3378)` | 44 B | 36 B | Fits; 8 B remain. |
| `0x003f3378`, `[0x3378,0x33a4)` | 44 B | 36 B | Fits; 8 B remain. |
| `0x003f33a4`, `[0x33a4,0x33d0)` | 44 B | 36 B | Fits; 8 B remain. |
| `0x003f33d0`, `[0x33d0,0x33fc)` | 44 B | 36 B | Fits; 8 B remain. |
| `0x003f33fc`, `[0x33fc,0x3428)` | 44 B | 36 B | Fits; 8 B remain. |
| `0x003f3428`, `[0x3428,0x3454)` | 44 B | 36 B | Fits; preserve its distinct first-pair `base+8` effect. |
| `0x003f3454`, `[0x3454,0x34a0)` | 76 B (60 B code + 16 B literals) | 80 B | **Does not fit in place:** 4 B would overwrite the next entry at `0x34a0`. |
| `0x003f34a0`, `[0x34a0,0x34cc)` | 44 B (36 B code + 8 B literals) | 36 B | Fits; returns `0x00472578` in `r0`. |
| `0x003f34cc`, `[0x34cc,0x34f8)` | 44 B | 36 B | Fits; returns `0x004727a0` in `r0`. |

All measured family candidates are relocation-free: the 003f3274 and 003f32f4 runners reject any ELF relocation before differential execution; the 003f3454-family runner does likewise. Their code-size results are from the existing reports, not a new compile in this compiler-slot-0 reconnaissance. The first 003f3454 candidate calls the ARM veneer `0x002c5f50`; its report's modeled execution observes the veneer transition to Thumb `0x002c5f58`, then intercepts the iterator. Preserve that ARM-to-Thumb interworking behavior when staging at the real VMA.

## Existing evidence and scope

The 003f3274 report records a 120-byte symbol, 32 cases (seed `20261024`), and 5/5 detected controls. The 003f32f4 family report records eight 36-byte symbols, 32 cases per entry and all eight passing; its seed-7 report detected 8/8 per-entry controls. The 003f3454 family report records symbol sizes 80/36/36, 32 cases per entry, and 3/3 controls detected. Its `0x3454` runner models the vector iterator and no-op constructor; it does not run the real iterator. The review notes additionally record independent seed-739 checks for the three candidates/families.

Current report identities:

- `build/agent-work/batch-h18-001/h18-003f3274-candidate/run-001/checks/seed-20261024-final/report.json`: SHA-256 `2dad56e2dbd6b4f5fe27544506e676f578737f6eb34d6bc32702f3067ed2f2eb`; candidate body `da9f0ee1770b80c5661be02c5162913c467410b058822314aee098e61a79bab`.
- `build/agent-work/batch-h18-001/h18-003f32f4-family/run-001/checks/seed-20261024/report.json`: SHA-256 `d67394de24212547170454f76e697017f7f127c8b56f649742b8f885ab78287e`; object `ab827aaf3487d63429dd369e4678143b309b9deef5795e6a8ac554dba08282ca`.
- `build/agent-work/batch-h18-001/h18-003f3454-family/run-001/checks/seed-20261024/report.json`: SHA-256 `3d8be334d237d138a0bc32e556fabc4bd365cde661e430d2363f9cd6a2628568`; object `e014d80916d154c912a3d1c043293d08746ae97abe52411227b4f098ccaa9326`.

These are bounded original-vs-compiled Unicorn checks with synthetic RAM and controlled helper behavior. Static scans find no aligned direct ARM `BL` or exact aligned pointer word to the initializer entries, and no real startup caller/order has been demonstrated. Caller composition and runtime remain unrun. Therefore the candidates support isolated contracts, not startup execution or whole-game effects.

## Recommendation and gates

A safe joint in-place patch is **not ready as-is** because the `0x003f3454` candidate is 4 bytes larger than its entire original entry-plus-pool interval. Do not extend its write through `0x003f34a0`. The smallest next implementation step is to reduce the first candidate by at least four bytes (or design a separately proven local trampoline/placement) and rerun its differential, negative controls, final-VMA interworking and byte-boundary checks. Then stage all accepted bodies at the exact original entry VMAs while preserving the compound row and adjacent bytes; verify IPS replay, all entry boundaries, and complete source/pinned-image hashes.

Before promotion, run a fresh compiled differential on the exact final-VMA bodies, a caller-composition/startup-registration investigation (the current scan has no direct callers), and an offline comparison that exercises the relevant initialization order. Any patch with the `0x3454` veneer must statically prove ARM target bit/alignment and Thumb transition, then pass differential and caller-composition gates before any optional runtime check. If a real runtime startup scenario is needed, compare original and patched images autonomously with the private loopback GDB workflow; do not treat the current modeled iterator trace as runtime evidence. Integrate/update the 800-byte compound ledger/source reporting only after those scoped checks, keeping `func_003f31d8` and untouched neighboring initialization entries preserved.
