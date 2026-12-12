# H18 Candidate Report: `MobiclipCtrl_func_0017fb6c` (`0x0017fb6c`)

## Target & Artifacts
- **Original function**: `void MobiclipCtrl_func_0017fb6c()` (`0x0017FB6C..0x0017FDB4`, 584 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0017fb6c_candidate.cpp` (`extern "C" u32 h18_0017fb6c_candidate()`)
- **Compiled ARMv6K size**: 516 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_0017fb6c_experiment.py`
- **Tests**: `tests/test_h18_0017fb6c_experiment.py`

## Semantics & Contract Notes
- Allocates 6 buffers via `AsdMem_AllocAlign(0x10000u, 0x100u, 0u, size, 1u)` (`0x002C54F0`) and initializes the 6 `g_MobiclipArena*` blocks via `AsdMemBlock_Init(arena, mem, size, align)` (`0x002C3B1C`):
  - `g_MobiclipArena0` (`0x004C3828`): `0x240000` bytes, align `0x100`
  - `g_MobiclipArena1` (`0x004C3880`): `0x080000` bytes, align `0x100`
  - `g_MobiclipArena2` (`0x004C39E0`): `0x400000` bytes, align `0x100`
  - `g_MobiclipArena3` (`0x004C38D8`): `0x100000` bytes, align `0`
  - `g_MobiclipArena4` (`0x004C3930`): `0x008000` bytes, align `0`
  - `g_MobiclipArena5` (`0x004C3988`): `0x090000` bytes, align `0`
- Clears `g_MobiclipControlFlag` (`0x0044D020`) to `0`.
- Publishes 6 callback pairs:
  - `nn_sdk_func_003f61f0(0x001C2A14, 0x001A0E50)`
  - `nn_sdk_func_003f674c(0x00203B64, 0x001DF7B0)`
  - `nn_sdk_func_003f6318(0x001FFAA8, 0x001DBB34)`
  - `nn_sdk_func_003f5a3c(0x001FFAA8, 0x001DBB34)`
  - `nn_sdk_func_003f5e08(0x001FFAA8, 0x001DBB34)`
  - `nn_sdk_func_003f6c40(0x001A0E70, 0x0018BF34)`
- Calls `nn_sdk_func_00351b7c()` (`0x00351B7C`).
- Tail-calls `helper_S4AudioDevice_func_0034e64c(0x004C3A38, 1u, nullptr, 0u)` (`0x0034E64C`) and returns its `u32` result in `r0`.
- Unused diagnostic literals (`c:\SMT4\XRD686\sdds4\program\mobiclip_ctrl\MobiclipCtrl.cpp` and line numbers `0xc6..0xd5`) in the ROM are overwritten before `AsdMem_AllocAlign` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_0017fb6c_experiment.py --output build/agent-work/h18-0017fb6c/self --overwrite`: **passed** (`516` B `.text`, `0` B `.rodata`, `5/5` scenarios across `default_success`, `dirty_flag_audio_fail`, `sentinel_ff_audio_alt`, `random_0`, `random_1` with `g_MobiclipControlFlag` clear, all 6 `0x58`-byte arena memory blocks, ordered 20-call callee trace, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_arena2_addr` (`0x004C39E0u` changed to `0x004C38D0u`)
  - `wrong_arena0_size` (`0x240000u` changed to `0x200000u`)
  - `wrong_arena3_align` (`0u` changed to `0x100u` on `0x004C38D8u`)
  - `wrong_control_flag` (`g_MobiclipControlFlag` written with `1u` instead of `0u`)
  - `wrong_audio_count` (`count` changed from `1u` to `2u` in `helper_S4AudioDevice_func_0034e64c`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0017fb6c_experiment.py`: **3 passed in 4.62s**.

## Limitations
- All ten extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdMemBlock_Init` at `0x002C3B1C`, six callback registration functions at `0x003F61F0`/`0x003F674C`/`0x003F6318`/`0x003F5A3C`/`0x003F5E08`/`0x003F6C40`, `nn_sdk_func_00351b7c` at `0x00351B7C`, and `helper_S4AudioDevice_func_0034e64c` at `0x0034E64C`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument tracing.
