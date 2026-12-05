# Boundary and ABI finding: `0x002080E0`

Owner: `luna_cpp`  
Outcome: blocked for a candidate at the claimed address; the catalog boundary is
not a standalone function entry.

## Finding

The function catalog row `0x002080e0,704` begins at an internal basic block, not
at an ABI entry. Disassembly of the enclosing control-flow sequence shows the
real prologue at `0x00207FFC`:

```asm
0x00207ffc  push {r4,r5,r6,lr}
0x00208000  ldr r4,[pc,#0x310]    ; literal at 0x00208318 = 0x004474D8
0x00208004  mov r6,#0x63
0x00208008  vpush {d8}
0x0020800c  sub sp,sp,#0x98
0x00208010  ldr r1,[r4]           ; context pointer from global slot
```

The enclosing function dispatches on signed halfword `[context+8]`. At
`0x00208068`, the state-0 path branches to `0x002080E0`; that block clears
`[context+0x0C]`, writes `r6` (initialized to `0x63`) to halfword `+8`, then
branches to the common epilogue. The epilogue at `0x00208308..0x00208314` sets
`r0=0`, releases the `0x98` stack frame, restores `d8`, and pops `r4-r6,pc`.
Calling `0x002080E0` independently would skip the stack/register setup required
by that epilogue. The recorded 704-byte interval also includes literals and a
separate short routine beginning at `0x0020835C`.

Therefore the bytes at `0x002080E0` cannot be given a normal standalone C++ ABI
or reconstructed as an independent callable candidate. The recoverable outer
contract is a no-explicit-argument state handler starting at `0x00207FFC`, using
context from `*(u32*)0x004474D8`, with many resource/helper dependencies. Its
actual caller and dispatch contract are still unknown.

## Pointer and caller evidence

The prior audit found no aligned direct `BL/BLX` to `0x002080E0`. Rechecking the
pinned image found no aligned direct `BL/BLX` to `0x00207FFC`, nor an aligned
word equal to that actual prologue address. The single aligned word equal to
`0x002080E0` is at `0x00467480`, in the data segment. It is surrounded by
alternating words such as `0x000180E0`, `0x000280E0`, `0x000480E0`,
`0x000880E0`, `0x001080E0`, `0x002080E0`, `0x004080E0`, and the repeated
`0x4580581B`. This neighborhood does not establish a callable function-pointer
table. A scan for ARM PC-relative memory/immediate references to `0x00467400`
through `0x00467500` found no static code references. The consumer/meaning of
this data remains unresolved; it cannot supply caller ABI evidence.

The whole outer body also calls resource helpers at `0x0020E5A4`, `0x0025BE50`,
`0x0029A2D0`, `0x002AE16C`, `0x002A06C8`, `0x002A5A54`, `0x00287300`,
`0x0028C8A8`, and formatter `0x002BE7FC` via `BLX`. Their contracts and runtime
caller setup are not recovered here. A synthetic candidate at the internal
block would misrepresent the state machine and would not validate this ABI.

## Validation performed

- Inspected the original decoded from `0x00207FFC` through `0x00208314`, including
  the prologue, state dispatch, internal target block, and shared epilogue.
- Read the literal at `0x00208318` and confirmed it resolves to global slot
  `0x004474D8`.
- Scanned the pinned image for aligned direct calls and aligned pointer words at
  `0x00207FFC` and `0x002080E0`, and for code references into the neighboring
  data range.
- No candidate was compiled; no differential, caller-composition, or runtime
  experiment was run because the catalog address is not a callable entry and the
  enclosing callback's actual consumer remains unknown.

## Unblock condition / next action

First identify the runtime/static consumer of the record family containing
`0x00467480` and the caller or dispatcher that enters the prologue at
`0x00207FFC`. Then reassign the actual enclosing routine and its real dependencies
as a bounded reconstruction task. Keep `0x002080E0` documented as an internal
basic block unless evidence establishes a separate ABI entry.
