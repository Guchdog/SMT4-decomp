# H18 Candidate Report: `scrScriptProcess_func_002972f8` (`0x002972f8`)

## Target & Artifacts
- **Original function**: `scrScriptProcess_func_002972f8(void* script, void* msg)` (`0x002972f8..0x00297674`, 892 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002972f8_candidate.cpp` (`extern "C" ScrScriptProcess* h18_002972f8_candidate(void* script, void* msg)`)
- **Compiled ARMv6K size**: 672 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_002972f8_experiment.py`
- **Tests**: `tests/test_h18_002972f8_experiment.py`

## Semantics & Contract Notes
- Validates `"FLW0"` magic at `script + 0x08..0x0B` (`0x46, 0x4C, 0x57, 0x30`), returning `nullptr` on mismatch.
- Walks `*(const s32*)(script + 0x10)` `0x10`-byte `ScrScriptDescriptor` entries starting at `commands = script + 0x20`:
  - Unsigned `type >= 5` returns `nullptr` (matching `cmp fp, #5; ldrlo pc, [pc, fp, lsl #2]; b 0x297610`).
  - Types `0`, `1`, `2`, and `4` resolve `reinterpret_cast<uintptr_t>(base) + desc->offset` into `offset_name`, `offset_sl`, `offset_r8`, and `offset_ip` respectively; type `3` is ignored.
  - Note: the earlier draft `scrScriptProcess_func_002972f8_Decompiled` in `src/script/script_extras.cpp` omitted adding `base` in the switch cases while adding `base` again during name copy; the binary resolves all four pointers in the switch itself.
  - Note: `r2` is not a third parameter; `0x002973BC` (`stm r2, {r1, ip}`) stores `msg` (`r1`) and `extra_ptr` (`ip`) to stack slots for `+0xC0` and `+0xC4`.
- Requires `name_ptr != 0`, `second_ptr != 0`, and `*(const s32*)(commands + 8) > 0`; otherwise returns `nullptr`.
- Allocates `0x10C`-byte `ScrScriptProcess` via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ScrScriptProcess), 0u)` (`0x002C54F0`), zeroes it via `AsdMem_Zero(process, sizeof(ScrScriptProcess))` (`0x002C4B30`), and returns `nullptr` if allocation fails.
- Copies the NUL-terminated name from `name_ptr` into `process->name`, copies `*(s32*)(name_ptr + 0x18)` into `process->field_018`, zeroes `block_03c` (`0x70` bytes) via `AsdMem_Zero`, and populates `script`, `commands`, `offset_name`, `offset_sl`, `offset_r8`, `msg`, and `offset_ip`.
- Allocates and zeroes `s32[value_count]` (`*(const s16*)(script + 0x14)`) when `value_count > 0`, and `f32[float_count]` (`*(const s16*)(script + 0x16)`) when `float_count > 0`.
- Appends `process` to `g_ScrScriptProcessList` (`0x0044DE78`), updating `head`, `tail`, `prev`, `next`, and incrementing `count`, then returns `process`.

## Validation Results
- `python tools/h18_002972f8_experiment.py --output build/agent-work/h18-002972f8/self --overwrite`: **passed** (`672` B `.text`, `0` B `.rodata`, `9/9` scenarios across `valid_empty_list_with_arrays`, `valid_append_existing_tail_no_arrays`, `invalid_magic`, `invalid_descriptor_type_5`, `missing_second_offset`, `non_positive_commands_count`, `alloc_null_failure`, `random_0`, `random_1` with full `g_ScrScriptProcessList`, `old_tail`, allocated buffer contents, ordered callee trace, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_magic_byte` (`base[11] != 0x30` changed to `0x31`)
  - `wrong_descriptor_bound` (`desc->type >= 5u` changed to `6u`)
  - `wrong_alloc_size` (`sizeof(ScrScriptProcess)` changed to `sizeof(ScrScriptProcess) - 4u`)
  - `wrong_values_stride` (`value_count * 4u` changed to `value_count * 2u`)
  - `wrong_list_link_tail` (`old_tail->next = process;` changed to `old_tail->prev = process;`)
  - `wrong_list_count` (`++list->count;` changed to `list->count += 2u;`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_002972f8_experiment.py`: **3 passed**.

## Limitations
- Both extern callees (`AsdMem_AllocAlign` at `0x002C54F0` and `AsdMem_Zero` at `0x002C4B30`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument tracing.
