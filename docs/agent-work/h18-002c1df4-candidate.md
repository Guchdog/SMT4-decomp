# `AsdSoundSystem_func_002c1df4` (`0x002c1df4`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c1df4..0x002c1f28` (`308` bytes: `252` B ARM code at `0x002c1df4..0x002c1eec` + `4` B literal pool `0x004E1F68` at `0x002c1ef0` + `52` B unused debug string tail at `0x002c1ef4..0x002c1f27`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c1df4*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/asd_sound.cpp`).

## ABI & Signature
```cpp
extern "C" u32 h18_002c1df4_candidate(u32 slot_idx, u32 alloc_size);
```
- AAPCS ARM; takes `slot_idx` in `r0` and `alloc_size` in `r1`, preserves `r4..r11`, `d8..d11`, `sp`, and returns `0u` on rejection or `1u` on success.
- `static_assert`s enforce `SoundSlot` size (`0x50`) and field offsets (`+0x10 handle`, `+0x40 mem`, `+0x44 field_44`, `+0x48 field_48`, `+0x4C slot_index`), plus `SoundSystem` offsets (`+0x04BC slots[4]`, `+0x1204 active_slot`).

## Semantics
1. Returns `0u` if `slot_idx >= 4` or `sys->slots[slot_idx].handle != 0` (`sys = 0x004E1F68`).
2. Allocates `mem = 0x002C54F0(0x10000, 0x100, 0, alloc_size, 1)` (4 register + 1 stack arg) and stores `slot->mem = mem`.
3. Calls `0x00121A98(slot, mem, alloc_size)`, sets `slot->field_48 = 0x40`, and stores `slot->field_44 = 0x00121B50(slot)`.
4. Scans `i = 0..3`; for the first slot with `sys->slots[i].handle != 0`, sets `sys->active_slot = &sys->slots[i]` and `sys->slots[i].slot_index = static_cast<u8>(i)`, then breaks.
5. Returns `1u`.

## Validation Results
- **Candidate compiled size**: `260` bytes (`.rodata`: `0` bytes; smaller than original `308` B including literal pool and unused string tail)
- **Candidate SHA-256**: `28dcac6bccd6c25c0f0b9d56520771931214e47c3550ad17768855e8272b983b`
- **Differential runner**: `python tools/h18_002c1df4_experiment.py --output build/agent-work/h18-002c1df4/self --overwrite` -> `passed: true` (`11/11` cases: `5` targeted + `6` randomized; all `abi_ok`, `parity_ok`, full `0x1210`-byte `SoundSystem` SHA-256 & 3-call register+stack trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c1df4_experiment.py` -> `3 passed in 5.12s` (`11/11` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `wrong_slot_count_3` (`slot_idx >= kSlotCount` -> `slot_idx >= 3u`)
2. `wrong_field_48_const` (`slot->field_48 = 0x40u;` -> `0x20u;`)
3. `skip_occupied_guard` (removes `if (slot->handle != 0u) return 0u;`)
4. `wrong_alloc_stack_arg` (last arg `1u` -> `0u` in `0x002C54F0` call)
5. `no_break_picks_last_active` (removes `break;` in active-slot scan)

## Limitations
- All 3 direct callees (`0x002C54F0`, `0x00121A98`, `0x00121B50`) are stubbed with full register/stack tracing.
- Original binary contains unreachable `i == -1` / `i >= 4` checks from an inlined active-slot helper; omitted cleanly since the loop runs `i in 0..3`.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
