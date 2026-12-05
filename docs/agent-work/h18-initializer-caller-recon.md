# H18 initializer caller reconstruction

## Result

No concrete runtime caller for the eight-entry initializer family at `0x003f3274` and its neighbors is established by the pinned image. The CRT startup callback walker exists, but its start and end bounds are both `0x0042ab78`, so the walker executes zero callbacks in this image. The family cannot be represented as an observed startup callback composition on current evidence.

## Startup dispatcher evidence

`src/crt/start.cpp` gives the exact `__start` order: BSS init, `0x0010236c`, `0x00106d58`, `0x00104ef4`, `0x00100cb8`, `0x00102338`, `0x001023c0`, then `0x00101308`. The original bytes at `0x00102338` decode as `push {r4,r5,r6,lr}; ldr r4,[pc,#0x20]; ldr r5,[pc,#0x20]; cmp r4,r5; bhs exit; ldr r0,[r4]; blx r0; add r4,r4,#4; cmp; blo loop; pop`. Its two literal words at `0x00102360` and `0x00102364` are both `0x0042ab78`, the end of rodata (`rodata: 0x003ff000..0x0042ab78`). Thus `[r4,r5)` is empty. This proves the general callback-loop mechanism but does not prove that any family member is called at startup.

The other directly invoked startup helpers do not expose an initializer-family call in their recovered source/disassembly. The inspected startup sequence is not evidence for a hidden registration path.

## Relative-word and EHABI/exidx check

A raw aligned scan of rodata finds self-relative words resolving to every member (e.g. `0x0042a7bc + sign_extend(PREL31(0xfffc8ab8)) = 0x003f3274`; similarly `0x0042a780 -> 0x003f32f4`, `0x0042a270 -> 0x003f3320`, `0x0042a68c -> 0x003f3428`). These are address representations, but no table bounds or reader were identified, so they remain unclassified relative references rather than proven registrations/callers.

Checked whether these words are standard ARM EHABI `.ARM.exidx` pairs. The family reference locations do not share an 8-byte phase (some are 4 mod 8, others 0 mod 8), so they cannot all be first words in one contiguous exidx table. More decisively, interpreting the adjacent second word as PREL31 yields code destinations too: `0x0042a7c0 + PREL31(0xfffc0f54) = 0x003eb714`; `0x0042a784 + PREL31(0xfffc76f8) = 0x003f1e7c`; `0x0042a274 + PREL31(0xfffc76e4) = 0x003f1958`. Those are not extab targets and do not look like valid compact unwind descriptors. A broad heuristic scan for aligned pairs whose first word resolves to known function starts and whose second word resembles CANTUNWIND, a compact descriptor, or a rodata extab target yielded no phase-0 candidates and one isolated phase-4 candidate; that is insufficient to call these sites an exidx section. No section headers/symbol metadata or actual exidx consumer have been established for the rodata region. Conclusion: the observed initializer references are not demonstrated to be unwind records; neither are they demonstrated to be callable registration entries.

## Caller composition recommendation

Do not synthesize a startup caller from the relative-word sites. A bounded offline caller test can invoke each initializer with the exact state contract documented in `docs/function-records/0x003f3274.md` and `docs/function-records/0x003f32f4-family.md`, then compare original/candidate memory effects per entry. Treat this as direct-call composition only, not observed game startup behavior. For true caller-composition evidence, first recover a data-structure/table boundary and the consuming function (or obtain a runtime-captured invocation); the CRT callback array in the pinned image contributes no elements.

## Reproducibility and limits

Input image: SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`.
Static inspection commands used: PowerShell `Get-Content src/crt/start.cpp`; Python `struct.unpack_from('<II', code.bin, va-0x00100000)` and PREL31 sign-extension `x &= 0x7fffffff; if x & 0x40000000: x -= 0x80000000; target = va + x`; raw byte dumps at `0x00102338`, `0x003f3274`, `0x003f32f4`, `0x003f3320`, `0x003f3428`; source inspection of `src/engine/leaf_batch20_a.cpp`. These are static observations only. No compilation, offline differential runner, emulator, or canonical build was run. No runtime-captured callsite, table consumer, or family registration entry was found.
