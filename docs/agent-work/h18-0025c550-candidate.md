# H18 `AsdListBox_func_0025c550` (`0x0025c550`) Semantic Candidate

## Summary

- **Target**: `AsdListBox_func_0025c550` (`0x0025c550..0x0025c7c4`, 628 B original)
- **Candidate**: `h18_0025c550_candidate` in `experiments/semantic_equivalence/h18_0025c550_candidate.cpp`
- **Runner**: `tools/h18_0025c550_experiment.py`
- **Tests**: `tests/test_h18_0025c550_experiment.py`
- **Compiled size**: 580 B `.text` + 0 B `.rodata` (`580 B` total vs `628 B` original)

## Contract & Behavior

`extern "C" void h18_0025c550_candidate(void* obj, const void* entries, s32 count)` appends `count` `0x20`-byte `AsdListBoxEntry` descriptors into the `AsdListBox` identified by `obj`:

1. Returns immediately when `count <= 0`.
2. For each `i` in `0 .. count - 1`:
   - Resolves `box = AsdRef_Get(obj)` (`0x002c0ac8`) and allocates a `0x220`-byte `AsdListBoxItem` via `AsdMem_Alloc(0x100, 0x100, 0, 0x220, 1)` (`0x002c4b84`).
   - Copies `entry->name` into `item->name` (`0x100` max) via `AsdString_Copy` (`0x00262b60`), sets `item->type = 0`, assigns `item->id = box->item_count++`, appends `(box, item, 0x002e117c)` via `AsdList_func_002b2814` (`0x002b2814`), calls `AsdListBox_Relayout(obj)` (`0x00259d88`), advances `box + 0x0C` via `AsdListBox_AdvanceCounter` (`0x002d567c`), and updates `box->field_6c = box->field_28`.
   - Switches on `entry->type`:
     - `1`: looks up `found = AsdListBox_FindItem(obj, id)` (`0x00254ff0`); if non-null, sets `found->type = 1`, copies `entry->text` into `found->name2` when non-null, and calls `AsdListBox_Relayout(obj)`.
     - `2`: looks up `found`; if non-null, sets `found->type = 2`, `found->field_208 = (entry->value != 0) ? 1 : 0`, `found->field_210 = 0`, `found->field_214 = 1`, and calls `AsdListBox_Relayout(obj)`.
     - `3`: looks up `found`; if non-null, sets `found->field_208 = (u32)entry->value`, `found->type = 3`, `found->field_210 = entry->param_a`, `found->field_214 = entry->param_b`, `found->subtype = entry->subtype`, and calls `AsdListBox_Relayout(obj)`.
     - `4`: looks up `found`; if non-null, converts `found->field_20c = (f32)entry->value`, sets `found->field_210 = entry->param_a`, `found->type = 4`, `found->field_214 = entry->param_b`, and calls `AsdListBox_Relayout(obj)`.
     - `default` (`0` or `>= 5`): no-op.
   - If `entry->next != nullptr`, looks up `found = AsdListBox_FindItem(obj, id)` and stores `found->link = entry->next` when non-null.

## Verification

- `python tools/h18_0025c550_experiment.py --overwrite`: `PASS: 4/4 cases matched, size=580+0 B (orig 628 B), mutants=3/3`
  - Verified `AsdListBox` (`0x80` B) and all allocated `AsdListBoxItem` (`0x220` B each) memory snapshots, all 7 callee traces/arguments (including `count <= 0` early return, `FindItem == nullptr` guard, `case 2` boolean normalization, `case 4` signed-to-float conversion, and `entry->next` linking), and callee-saved ABI (`r4..r11`, `d8..d15`, `sp`).
  - Verified 3 compiled negative-control mutants: `MUTANT_WRONG_BOOL_NORM`, `MUTANT_RAW_CASE4_VALUE`, and `MUTANT_SKIP_LINK`.
- `python -m pytest tests/test_h18_0025c550_experiment.py -v`: `2 passed`.
