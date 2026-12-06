# H18 Candidate: `CampCecEdit_func_002d678c` (`0x002D678C`)

## Summary

- **Target**: `smt4::camp::CampCecEdit_func_002d678c` (`0x002D678C..0x002D6CD8`, `1356` bytes in `extracted/exefs/code.bin`)
- **Candidate**: `extern "C" void h18_002d678c_candidate(u8 arg)` in `experiments/semantic_equivalence/h18_002d678c_candidate.cpp`
- **Compiled Size**: `1016` bytes (`clang++` ARMv6K `-O2`, linked at `0x00600000` with `ld.lld -m armelf_linux_eabi`)
- **Differential Runner**: `tools/h18_002d678c_experiment.py`
- **Pytest Suite**: `tests/test_h18_002d678c_experiment.py` (`3 passed in 4.45s`)

## Implemented Behavior

1. Allocates `0x160` bytes for `g_CecEditWork` (`0x0043DAD0`) via `AsdMem_Alloc(0x100, 0x100, 0, sizeof(CecEditWork), 1)` when null, then zeroes `0x160` bytes via `AsdMem_Zero`.
2. Creates `"CampCecEdit Calc"` (`prio = 1`, callback `0x001C0DFC`) and 5 child draw tasks (`DrawUpLeft_b`, `DrawUpRight_b`, `DrawUpLeft`, `DrawUpRight`, `DrawDown`).
3. Initializes scalar fields, `handlers[0..8]` (`+0xB4..+0xD4`), and index table `field_d8..field_fc` (`+0xD8..+0xFC`), storing `(u8)arg` at `+0x129`.
4. Binds `panel_base`, `menu_root`, `text_block`, `list_block`, loads `"camp/CecEdit_scr.bf"`, `"camp/CecEdit_msg.mbm"`, and `"camp/CecEdit_one_msg.mbm"`, initializes `text_handle` (`alpha = 0xFF`, `color = 0x646464FF`, `scale = 0.0f`), and plays SE `0xB1`.
5. Zeroes `rows[0..2]` (`+0x3C`, `field_04 = 0x14A`), `grid[0..1]` (`+0x14`), and `single` (`+0x8C`, `field_04 = 0x14A`) via `AsdWork_Zero`.
6. Initializes and resets the field menu, then scans `0x18` signed byte slots at `save_header + 0x90F0` and counts entries where `source >= 0` and neither flag `0xA` nor flag `1` is set into `work->available_count` (`+0x11C`).

## Verification Matrix (`tools/h18_002d678c_experiment.py`)

All 5 differential cases matched `0x002D678C` across `g_CecEditWork` pointer, full `0x160`-byte `CecEditWork` state, normalized callee sequence/arguments, `available_count` (`+0x11C`), `arg_129` (`+0x129`), and callee-saved ABI (`r4..r11`, `sp`):

| Case | `arg` | Preallocated `g_CecEditWork` | Expected `+0x11C` | Result |
|---|---:|---|---:|---|
| `arg0_zero_entries` | `0` | `false` | `0` | `passed` |
| `arg1_zero_entries` | `1` | `false` | `0` | `passed` |
| `argFF_zero_entries` | `0xFF` | `false` | `0` | `passed` |
| `arg0_mixed_entries` | `0` | `false` | `4` | `passed` |
| `arg1_mixed_entries_prealloc` | `1` | `true` | `4` | `passed` |

### Compiled Mutant Negative Controls

- `h18_002d678c_mutant_wrong_arg` (`1016` B): flips `arg_129` (`arg ^ 1`), detected (`orig_arg_129=1`, `mutant_arg_129=0`).
- `h18_002d678c_mutant_skip_flag1` (`992` B): omits `CampCec_EntryTestFlag(..., 1)` check, detected (`orig_available_count=4`, `mutant_available_count=9`).
