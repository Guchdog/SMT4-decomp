# H18 `message_func_002c4c2c` (`0x002c4c2c`) Semantic Candidate

## Summary

- **Target**: `message_func_002c4c2c` (`0x002c4c2c..0x002c4e28`, 508 B original)
- **Candidate**: `h18_002c4c2c_candidate` in `experiments/semantic_equivalence/h18_002c4c2c_candidate.cpp`
- **Runner**: `tools/h18_002c4c2c_experiment.py`
- **Tests**: `tests/test_h18_002c4c2c_experiment.py`
- **Compiled size**: 476 B `.text` + 32 B `.rodata` (`508 B` total vs `508 B` original)

## Contract & Behavior

`extern "C" void* h18_002c4c2c_candidate(void)` allocates and initializes a `0xA3C`-byte `Message` object and returns its pointer in `r0`:

1. Allocates `0xA3C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0xA3C, 1)` (`0x002c4b84`) and zeroes the buffer via `AsdMem_Zero(msg, 0xA3C)` (`0x002c4b30`).
2. Sets `msg->field_a11 = 0x14`.
3. Resets text globals via `AsdText_ResetGlobals()` (`0x002bc2c4`).
4. Creates `msg->text` (`+0x04`) via `AsdScriptText_Create(0)` (`0x002bda1c`) and configures:
   - `AsdScriptText_SetColor(text, 0x320202FF)` (`0x002bda10`)
   - `AsdScriptText_SetPlacement(msg->text, 3, -1, 0.0f)` (`0x001182c0`, VFP `s0 = 0.0f`)
   - `AsdScriptText_SetChannels(msg->text, 0, 0x646464FF, 0.0f)` (`0x002bda00`, VFP `s0 = 0.0f`)
5. Initializes `Message` fields: `field_008 = 0`, `field_032 = 0`, `field_033 = 0`, `field_034 = 0`, `field_035 = 0`, `field_07d = 0`, `field_07e = 0`, `field_a26 = 1`, `field_a38 = -2`.
6. Creates calc task `"MESS_C"` (priority `2`, callback `0x00114374`, work `msg`) via `AsdTask_CreateCalc` (`0x002c5978`) and stores it in `msg->ui` (`+0x00`).
7. Creates draw tasks `"MESS_U LEFT"` (priority `0x81`, callback `0x00116954`, work `msg`, parent `msg->ui`) and `"MESS_U RIGHT"` (priority `0xDF`, callback `0x00116954`, work `msg`, parent `msg->ui`) via `AsdTask_CreateDraw` (`0x002c4c00`).
8. Initializes `msg->layout` (`+0xA4`) via `UiSpriteGroup_Init` (`0x002c3344`) and binds the 4 contiguous sprite tables (`0x00403d8c` / `0x78`, `0x00403e04` / `0x48`, `0x00403e4c` / `0x54`, `0x00403ea0` / `0x310`) via `UiSpriteGroup_BindTable` (`0x002c32f8`).

## Verification

- `python tools/h18_002c4c2c_experiment.py --overwrite`: `PASS: 3/3 cases matched, size=476+32 B (orig 508 B), mutants=3/3`
  - Verified `r0` return pointer, full `0xA3C`-byte `Message` buffer parity, all 11 callee invocations/arguments (including VFP `s0` and `"MESS_C"`, `"MESS_U LEFT"`, `"MESS_U RIGHT"` strings), and callee-saved ABI (`r4..r11`, `d8..d15`, `sp`).
  - Verified 3 compiled negative-control mutants: `MUTANT_SKIP_ZERO`, `MUTANT_WRONG_FIELD_A38`, and `MUTANT_WRONG_RIGHT_PRIO`.
- `python -m pytest tests/test_h18_002c4c2c_experiment.py -v`: `2 passed in 6.92s`.
