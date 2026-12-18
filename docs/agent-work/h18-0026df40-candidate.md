# H18 Candidate Report: `NpcRoom_func_0026df40` (`0x0026df40`)

## Target & Artifacts
- **Original function**: `NpcRoom_func_0026df40(u32 room_id)` (`0x0026df40..0x0026e594`, 1,620 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0026df40_candidate.cpp` (`extern "C" void h18_0026df40_candidate(u32 room_id)`)
- **Compiled ARMv6K size**: 1,516 bytes `.text` + 100 bytes `.rodata` (`"NpcRoom Calc"`, `"NpcRoom UDrawLeft"`, `"NpcRoom UDrawRight"`, `"NpcRoom DDraw"`, `"npc_room/npcMsg.mbm"`, `"npc_room/npc.bf"`)
- **Differential runner**: `tools/h18_0026df40_experiment.py`
- **Tests**: `tests/test_h18_0026df40_experiment.py`

## Semantics & Contract Notes
- Lazily allocates `0x108` bytes for `NpcRoomWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NpcRoomWork), 1u)` (`0x002C4B84`) when `g_NpcRoomWork` (`0x0044D198`) is `nullptr`, then zeroes the work struct via `AsdMem_Zero(work, sizeof(NpcRoomWork))` (`0x002C4B30`).
- Creates `"NpcRoom Calc"` (`prio=2`, callback `0x0019416C`) via `AsdTask_CreateCalc` (`0x002C5978`) and three child draw tasks (`"NpcRoom UDrawLeft"` `0x7A`, `"NpcRoom UDrawRight"` `0xD8` with `0x001AB940`, and `"NpcRoom DDraw"` `0xE6` with `0x001DD7E0`) via `AsdTask_CreateDraw` (`0x002C4C00`).
- Ensures TBB slots `0x35` and `0x1A` are loaded via `Tbb_EnsureSlotLoaded` (`0x002976AC`), stores `static_cast<u16>(room_id)` into `work->room_id` (`+0x100`), and scans TBB `(0x35, 0)` (`NpcRoomRow`, stride `0x6C`) for `row->room_id == room_id` (32-bit comparison against `r0` in `code.bin`) to populate `work->current` (`+0x24`).
- Scans TBB `(0x35, 1)` (`NpcRoomEntry`, stride `0xD4`), filtering by `entry->room_id == room_id` and four event-bit checks (`Flag_CheckEventBit` `0x002C0BA8`: `flag_a` set, `flag_b` set, `flag_c` clear, `flag_d` clear), storing up to `8` entries in `work->entries` (`+0x28`) and `work->entry_count` (`+0xF4`).
- Clears all 8 `NpcRoomVisible` records (`+0x64`, `0x10` bytes each) to `0xFF` via `AsdMem_FillBytes` (`0x002C4450`), then clusters accepted entries by `group_type` (`+0x0A`, with `0` ungrouped) into `work->visible[0..visible_count-1]`.
- Loads `"npc_room/npcMsg.mbm"` and `"npc_room/npc.bf"` via `ScriptRes_Load` (`0x002C5E2C`), creates two `ScrScriptProcess` instances (`script_process_a` at `+0x50`, `script_process_b` at `+0x54`) via `scrScriptProcess_func_002972f8` (`0x002972F8`), and sets both `->state` (`+0x108`) to `2`.
- Constructs each accepted entry's sprite via `Npc2d_func_002523d0` (`0x002523D0`, `variant != 0`) or `Npc2d_func_002860b4` (`0x002860B4`, `variant == 0`) with `y = offset_y + offset_x`, attaches it to `work->calc_task` via `AsdProc_Attach` (`0x002C4460`), and sets pose `entry->pose + 3` via `Npc2d_SetPose` (`0x002FDFA4`).
- Looks up 1-based `work->current->payload_index` (`+0x22`) in TBB `(0x1A, 0)` `u16` payload, stores `work->payload_row` (`+0x102`), calls `AsdRow_LoadNow(2, row)` (`0x002C5AB8`), then calls `CommonBg_func_00289b4c` (`0x00289B4C`), `ScriptVm_func_00289ae8` (`0x00289AE8`), `ButtonHelp_Init` (`0x0028D974`), and `ScriptVm_func_00291000(0xA0)` (`0x00291000`).

## Validation Results
- `python tools/h18_0026df40_experiment.py --output build/agent-work/h18-0026df40/self --overwrite`: **passed** (`1516` B `.text`, `100` B `.rodata`, `5/5` scenarios across `room_basic_grouped`, `preallocated_work_max_8`, `empty_entries_room`, `random_0`, `random_1` with full `g_NpcRoomWork` pointer, `0x108`-byte `NpcRoomWork` memory, `0x10C`-byte `ScrScriptProcess` A/B memory, ordered 35..57-call callee traces, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_alloc_size` (`sizeof(NpcRoomWork)` changed to `sizeof(NpcRoomWork) - 4u`)
  - `wrong_flag_c_polarity` (`Flag_CheckEventBit(entry->flag_c)` negated)
  - `wrong_variant_branch` (`entry->variant != 0u` changed to `== 0u`)
  - `wrong_pose_offset` (`entry->pose + 3` changed to `entry->pose + 2`)
  - `wrong_payload_one_based` (removed `- 2u` 1-based offset)
  - `wrong_script_state` (`script_process_b->state = 2u` changed to `1u`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0026df40_experiment.py`: **3 passed**.

## Limitations
- All 21 extern callees are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
