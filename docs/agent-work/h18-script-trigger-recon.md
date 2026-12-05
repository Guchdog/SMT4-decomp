# H18 script getter trigger reconnaissance

## Result

Static analysis reconstructs the immediate callback ancestry for getters `0x002345f0` and `0x002345fc`, but it does not identify a concrete player action or shipped script that reaches those callbacks. No emulator was launched in this task. The current startup/title-idle route therefore remains only a candidate observation scenario; a no-hit outcome cannot be treated as evidence that the callbacks are unreachable.

## Caller ancestry found in the pinned image

All addresses below are ARM-state addresses in the pinned original `extracted/exefs/code.bin` (`SHA-256 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`). `config/functions.csv` identifies the four function boundaries as `script_vm` functions:

| Getter caller | Incoming edge | Behavior around getters |
|---|---|---|
| `0x0038c43c` | Direct `BL` from `0x0038cdf4` at `0x0038d1a4` | Iterates a queued/record-like structure; has direct getter calls at `0x0038c5e8` and `0x0038c5f4` among its body. |
| `0x0038cdf4` | Function pointer literal at `0x0038d394`, loaded by setup code in `engine_func_0038d26c` (`0x0038d26c..0x0038d408`) | Builds/prepares a large stack-backed record, calls `0x0038c43c`, and has multiple getter pairs beginning at `0x0038ce60` / `0x0038ce6c`. |
| `0x0038d7b0` | Direct `BL` from `0x0038de60` at `0x0038e228` | Iterates another queued/record-like structure; has direct getter calls at `0x0038d8c0` / `0x0038d8cc` and later `0x0038da94` / `0x0038db04`. |
| `0x0038de60` | Function pointer literal at `0x0038e40c`, loaded by setup code in `engine_func_0038e2e4` (`0x0038e2e4..0x0038e478`) | Prepares a stack-backed record, then calls `0x0038d7b0`; direct getter pairs include `0x0038df78` / `0x0038df84`. |

The actual getter instructions seen in the disassembly use `r4 + 0x28` or `r10 + 0x28` as the getter input pointer. The getter result flows into the adjacent caller setup for `0x002344c4`. This agrees with the existing bounded offline caller windows. The callback entry edges are static code/literal evidence, not proof that a runtime scheduler invokes either setup routine on a particular route.

The two setup routines `engine_func_0038d26c` and `engine_func_0038e2e4` themselves have no aligned direct `BL` callers in the pinned image. Each address is present as a data pointer in the rodata/vtable region (`0x00421ea4` and `0x00421eec`, respectively). This suggests method dispatch through an object/table, but the static scan does not establish the owning object's live state, the dispatch site, or what user-visible action reaches it. There are no direct call instructions to the outer getter-caller callbacks; their address literals are embedded in the setup routines' literal pools.

## Safe autonomous observation path

Use the prepared getter runtime driver in a paired original/patched run only after its offline gate is satisfied. In addition to getter breakpoints, instrument the callback registration and invocation boundaries:

1. Break at `0x0038d26c` and `0x0038e2e4` to record whether startup or a selected deterministic game route enters either constructor, and record the relevant `r0`/`r1` object arguments and caller LR.
2. Break at `0x0038cdf4` and `0x0038de60` to confirm the registered callbacks execute, then retain the existing getter entry/return capture at `0x002345f0` and `0x002345fc`.
3. Run both isolated profiles with identical CCI and pristine profile. Report the actual hit chain and callsites. If only a constructor or outer callback is reached but no getter hit occurs, classify the scenario as inconclusive and inspect the captured dispatch/object state before selecting another real game route.

This uses software breakpoints and the private loopback GDB RSP driver, with no manual input. It is a safe measurement strategy, not a claim that the current scripted boot route reaches the callbacks or a replacement for identifying a concrete in-game trigger. Do not synthesize a call to either constructor/callback without proving its object, lifetime, and scheduler invariants.

## Evidence limits and next action

- Static disassembly supports the described direct edges and callback pointer literals only.
- `engine_func_0038d26c` / `engine_func_0038e2e4` have no direct code callers; the relevant dispatch path and event/script identity remain unresolved.
- Existing offline getter reports exercise representative synthetic caller windows, not the full callbacks or runtime state.
- No compilation, differential test, caller test, or runtime test was performed here. The original getter reads a halfword while the candidate reads a byte; runtime RAM snapshots cannot establish equivalence for MMIO, width-sensitive reads, fault boundaries, races, or unobserved contexts.

Next: have the runtime owner run the paired driver with the four callback/setup breakpoints above during the deterministic boot/title-idle scenario. If neither setup is reached, trace the rodata dispatch-table owner and its actual live caller to select a genuine event route; do not mark a no-hit run as passed.
