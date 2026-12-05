# Boundary and contract reconnaissance: `0x002e0e5c`

## Finding

`0x002e0e5c` is a coherent second callable body inside the compound 724-byte catalog row beginning at `0x002e0dd0`. The first body returns at `0x002e0e54`, with a literal at `0x002e0e58`; the VFP body starts at `0x002e0e5c`, returns through `pop {r4,r5,pc}` at `0x002e109c`, and uses its final literal at `0x002e10a0`. The row ends at `0x002e10a4`, exactly where the next 36-byte row `func_002e10a4` begins. Do not merge its behavior into the first wrapper or extend a replacement through `0x002e10a4`.

The one direct incoming edge is an ARM tail branch at `0x00241e80` from `func_00241e74`. That 20-byte helper first checks `r0`; when null, it loads a fallback pointer through global slot `0x00464c40`, then branches to `0x002e0e5c` without changing the VFP arguments or link register. Nine real direct BL sites call this helper: `0x0032bbf4`, `0x0033e9cc`, `0x00347744`, `0x0034801c`, `0x0034808c`, `0x003480c4`, `0x0034b6d4`, `0x0034c178`, and `0x0034c248`. Each prepares `s0` through `s4`; each supplies a non-null pointer in `r0` (usually a caller stack address). Their function rows are `ui_func_0032b72c`, `ui_func_0033e394`, `ui_func_00347580`, `ui_func_00347d74` (three call sites), `ui_func_0034b454`, and `ui_func_0034bf40` (two call sites). The inspected continuations do not consume the routine's `r0` result.

An aligned ARM branch scan found no other direct edge to `0x002e0e5c`; an aligned-word scan found no exact function-pointer word for it in initialized `code.bin`. These scans do not exclude computed or encoded dispatch. The direct caller evidence makes the tail-call route real; it does not establish the caller functions' outer runtime registration or initialization order.

## ABI and observed work

Observed entry state is a hard-float-style interface: core `r0` points to four 32-bit float bit patterns, while `s0..s4` contain five more single-precision values. This mechanical signature is plausible but not a recovered domain type. The body moves each S register into a core register and performs integer bit operations; it does not perform VFP arithmetic. The function saves `r4,r5,lr`, allocates `0x24` local bytes (0x30 total including saved registers), preserves its callee-saved core registers, and restores SP before returning. No stores to the input pointer or external globals occur in this body; it reads the conversion table and writes a stack staging area.

For a float word `u`, the observed conversion is:

- If `(u & 0x7fffffff) == 0`, emit `(u >> 31) << 23` without a table lookup. This covers positive and negative zero separately.
- Otherwise use index `(u << 1) >> 24`, mantissa `(u << 9) >> 16`, and sign `(u >> 31) << 23`; OR those with `table[index]`.
- The index is 8 bits, so runtime table reads can reach `table[255]` and require 256 words (0x400 bytes). The code also explicitly loads `table[127]` while packing the first three VFP values.

The body converts the five VFP values plus four words at `[r0]`, `[r0+4]`, `[r0+8]`, and `[r0+0xc]`. It stages three groups at `sp`, `sp+0xc`, and `sp+0x18`, then calls `0x002a9414` at `0x002e1094` with those three pointers in `r0-r2`. The third group's third word (`sp+0x20`) is not written here. The pinned helper body at `0x002a9414` reads `a[0..2]`, `b[0..2]`, and only `c[0..1]`, so that third word is not consumed by this dependency. The helper fills a 0x30-byte temporary descriptor using globals at `0x00409780+0x130` and `+0x150`, then calls `0x002ade34(buf,0x30,1)`. The current catalog labels `0x002a9414` `non_matching` (132 bytes) and `0x002ade34` `matching` (224 bytes); their helper names and full effects are not inferred here. The VFP routine has a void-like return; its real callers ignore `r0`.

## State and unresolved dependencies

The table pointer literal at `0x002e10a0` is `0x004e31a0`. `config/game_info.json` places that address in BSS (`[0x00477000,0x004ee7f0)`), with enough space for `[0x004e31a0,0x004e35a0)`. The pinned `code.bin` contains no BSS bytes, so the table's runtime contents and producer/initialization path are not established by this static audit. Other code has literal loads of the same table pointer, confirming it is shared state, but that does not recover its initialization. The fallback pointer slot `0x00464c40` is another external state dependency when `r0` is null; the nine observed callers supply non-null stack pointers.

## Candidate and differential plan

Implement a bounded readable candidate for this entry only, with an explicit four-word input pointer and five float arguments under the target hard-float ABI. Keep the indexed conversion, signed-zero special case, fixed `table[127]` value, and packing order as separate semantic operations; do not tune expressions for instruction shape. Preserve the current catalog row and adjacent `func_002e10a4` until integration authorizes a broader split.

For an offline differential, initialize the BSS table identically for original and candidate (first use deterministic unique table words to verify indexing; recover or capture the actual runtime table before claiming production behavior). Supply valid aligned four-word input buffers and VFP `s0..s4`. Hook the first helper at `0x002a9414` to snapshot the three pointed-to groups, or execute its real body and capture the 0x30-byte descriptor at `0x002ade34`; use the same model/state for both sides. Compare the emitted groups/descriptor, input memory, SP, `r4-r11`, and return continuation. Treat caller-saved registers, flags and `s0-s15` as volatile across the nested call.

Cover positive/negative zero, subnormal and normal boundaries, exponent indices 0/1/126/127/254/255, infinities, NaNs with varied payloads, four-word input combinations, and the `r0==0` fallback through `func_00241e74`. Add negative controls for sign loss, wrong exponent index, omitting `table[127]`, lane/pointer reordering, and incorrect stack group offsets. Compose representative real callers (for example `0x0032bbf4`, `0x0034801c`, and `0x0034c178`) after direct ABI tests; then cover the other six sites if their setup differs. Only after table initialization and helper effects are supported should a patched startup scenario be considered.

No candidate compile, differential execution, caller composition, or emulator run was performed in this reconnaissance. Static boundaries and callers are supported by the pinned image; conversion semantics are a bit-level inference from the instruction sequence, and actual table contents/initialization remain the main contract blocker.
