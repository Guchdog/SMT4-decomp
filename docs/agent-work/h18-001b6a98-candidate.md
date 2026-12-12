# H18 Semantic Candidate: `btlMain_Setup` (`0x001B6A98..0x001B71B8`)

## Summary
- **Target:** `btlMain_Setup` (`0x001B6A98..0x001B71B8`, `1824` bytes) in `src/battle/btl_main.cpp`.
- **Signature:** `void btlMain_Setup(BtlMainWork* work)` (ARM AAPCS; preserves `{r4-r11}`, `{d8-d9}`, `sp`).
- **Candidate:** `experiments/semantic_equivalence/h18_001b6a98_candidate.cpp` (`h18_001b6a98_candidate`).
- **Runner:** `tools/h18_001b6a98_experiment.py`.
- **Tests:** `tests/test_h18_001b6a98_experiment.py`.

## Recovered Behavior
1. Calls `btlAction_func_0019d84c()`, `battle_func_002bf41c(*(u32*)(work + 0x0000))`, and `script_vm_func_0027dd94(0)`.
2. Resets `BtlMainWork` (`0x4A58` bytes) scalar fields (`0`, `-1`, `1`, `2`, `3`, and `1.0f` at `+0x00F8`/`+0x00FC`), calls `battle_func_00394c6c()` and `btlMain_func_0033a648(work)`, and zeroes `work + 0x00C8` (`0x74` bytes).
3. Allocates and initializes 4 heap buffers via `AsdMem_Alloc(0x100, 0x100, 0, size, 1)`:
   - `work + 0x1E98`: `133` entries of `0x114` bytes (`0x8F64` B), zeroed per entry with `index` (`+0x62`), `-1` at `+0x60`/`+0xF0`/`+0xF4`, and `0x96` at `+0x9C`.
   - `work + 0x1FBC`: `50` entries of `0x18` bytes (`0x4B0` B), initialized with `-1` (`+0x00`, `+0x02`, `+0x08`), `0` (`+0x04`), and `0.0f` (`+0x0C`, `+0x10`, `+0x14`).
   - `work + 0x1FC0`: `109` entries of `0x288` bytes (`0x113E8` B), initialized with `index` (`+0x6E`), `slots[0] = 0`, `slots[1..49] = 0xFFFF`, `field_D4 = -1`, and zeroed headers/trailers.
   - `work + 0x2310`: `0x80` bytes, zeroed via `AsdMem_Zero`.
4. Zeroes `work + 0x2134` (`0xA8` B), `work + 0x21DC` (`0x54` B), and `work + 0x1074` (`0xE10` B), and calls `battle_func_002a84bc(work + 0x1E8C)` and `camp_func_002c4450(work + 0x1FE0, 3)`.
5. Conditionally frees/clears `work + 0x4A44` (`engine_func_002c4360`) and `work + 0x4A48` (`script_vm_func_002a755c`) if non-null.
6. Clears `work + 0x008C..+0x00B4` and scans unit IDs `1..0x18F` via `battle_func_002ae3f0(unit_id)`, appending `unit->id` (`+0x20`) to `u16 work->unit_ids[]` (`+0x008C`) and incrementing `s16 work->unit_count` (`+0x00B4`) when `unit != nullptr && unit->active != 0` (`+0x4B`).

## Verification
- `python -m pytest -p no:faulthandler -q tests/test_h18_001b6a98_experiment.py`
- `python tools/h18_001b6a98_experiment.py --output build/agent-work/h18-001b6a98/self --overwrite`

## Limitations
- All 12 external callees are stubbed at their pinned `code.bin` VAs with deterministic memory/return effects and full call/argument tracing.
- Single caller (`btlMain_Init+0xc8` at `0x001B0D78`) was not executed in an integrated caller harness.
