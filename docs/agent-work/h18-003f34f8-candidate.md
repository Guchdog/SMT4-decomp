# H18 Candidate Report: `Ui_BattleMessageWindow` (`0x003f34f8`)

## Target & Artifacts
- **Original function**: `Ui_BattleMessageWindow()` (`0x003f34f8..0x003f36b0`, 440 bytes in `extracted/exefs/code.bin`; `.init_array` static initializer, ignores `r0`/`r1`)
- **Candidate source**: `experiments/semantic_equivalence/h18_003f34f8_candidate.cpp` (`extern "C" void h18_003f34f8_candidate()`)
- **Compiled ARMv6K size**: 364 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_003f34f8_experiment.py`
- **Tests**: `tests/test_h18_003f34f8_experiment.py`

## Semantics & Contract Notes
- Calls `ui_func_002c5f58` (`0x002C5F58`, Thumb callee via `0x002C5F58u | 1u` interworking) with `(0x004D43E0, 0x0035619C, 0x10, 0x20)`.
- Zeroes `*(u32*)0x0044E660` and `*(u32*)0x004D43D0`, then calls `ui_func_002c3b00(0x004D43D0)` (`0x002C3B00`, ARM).
- Initializes three consecutive `0x3C`-byte `BattleMsgBuffer` globals at `0x004D431C`, `0x004D4358`, and `0x004D4394`:
  - Zeroes fields `+0x04..+0x14`, `+0x24`, `+0x30`, `+0x34` (preserving `+0x18..+0x23` and `+0x28..+0x2F`), sets `+0x38 = -1`, and sets vtable `[0] = 0x00420B9C`.
  - Calls `ui_func_002a4e50(obj, count, backing, stride, 4u, 0u)` (`0x002A4E50`, ARM) with `(0x10, 0x004306C0, 0x100)`, `(8, 0x004307C0, 0x100)`, and `(8, 0x004308C0, 0x80)` respectively.
  - Calls `ui_func_002c3b00(obj + 0x30)`.
- Tail-calls `engine_func_00225e4c(0x004D4394, 0x0014DBD0, 0x00100000)` (`0x00225E4C`, ARM).
- Note on original binary: the three `mov r0, r0` NOP slots at `0x003F353C`, `0x003F35A8`, and `0x003F3610` do not call `0x00225E4C`, and `0x002A4E50` receives the non-zero backing pointers `0x004306C0`/`0x004307C0`/`0x004308C0` in `r2` (rather than `0`).

## Validation Results
- `python tools/h18_003f34f8_experiment.py --output build/agent-work/h18-003f34f8/self --overwrite`: **passed** (`364` B `.text`, `0` B `.rodata`, `5/5` scenarios across `zero_mem_default`, `dirty_mem_ignored_args`, `ff_mem_sentinel`, `random_0`, `random_1` with full `0x0044E660` + `0x004D431C..0x004D43F0` memory parity, 9-call callee trace with ARM/Thumb CPSR bit verification, pre-call `0x3C`-byte object snapshots at `0x002A4E50`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_vec_ctor_count` (`0x20u` changed to `0x10u`)
  - `wrong_vtable` (`0x00420B9Cu` changed to `0x00420BA0u`)
  - `wrong_obj2_count` (`0x100u` changed to `0x80u` on `obj2`)
  - `wrong_obj3_stride` (`0x80u` changed to `0x100u` on `obj3`)
  - `wrong_field_38_sentinel` (`-1` changed to `0`)
  - `wrong_atexit_dtor` (`0x0014DBD0u` changed to `0x0014DBD4u`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_003f34f8_experiment.py`: **3 passed in 6.38s**.

## Limitations
- All four extern callees (`ui_func_002c5f58` at `0x002C5F58` [Thumb], `ui_func_002c3b00` at `0x002C3B00` [ARM], `ui_func_002a4e50` at `0x002A4E50` [ARM], and `engine_func_00225e4c` at `0x00225E4C` [ARM]) are stubbed at their `code.bin` VAs with Thumb/ARM mode verification, deterministic memory markers, and argument/snapshot tracing.
