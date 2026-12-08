# H18 `AsdText_func_00296de0` (`0x00296DE0`) Candidate Report

## Summary

- **Symbol**: `AsdText_func_00296de0`
- **Address Range**: `0x00296DE0..0x00296EF8` (280 B; 224 B code + 56 B string/literal pool)
- **Candidate File**: `experiments/semantic_equivalence/h18_00296de0_candidate.cpp`
- **Compiled Size**: 252 B (ARMv6K hardfp, zero external relocations)
- **Differential Runner**: `tools/h18_00296de0_experiment.py`
- **Tests**: `tests/test_h18_00296de0_experiment.py`

## Contract & Corrections Over `#if 0` Draft

Differential testing against the pinned `extracted/exefs/code.bin` bytes (`SHA-256: f2924840558c04bf809712cf1788096dbad0cedabd3e4ea5e799b35c81ae12b3`) implements the variadic contract documented in `docs/agent-work/h18-asd-text-contract.md`, correcting the `#if 0` `AsdText_func_00296de0_Decompiled` draft in `src/engine/asd_text.cpp`:

1. **Variadic signature**: `extern "C" void h18_00296de0_candidate(void* text, s32 a, s32 b, s32 c, s32 d, const char* fmt, ...)` with `d` at `[sp_entry + 0]`, `fmt` at `[sp_entry + 4]`, and `va_list` starting at `sp_entry + 8`.
2. **Thumb `vsnprintf` (`0x002B2574`)**: Calls `0x002B2574 | 1u` (Thumb interworking) with `(buffer, 0x1000, fmt, ap)` rather than `AsdText_ConvertName` with a zeroed `conv_state[2]`.
3. **Buffer terminator clamping**: Sets `buffer[0xFFF] = 0`, measures `length = AsdString_Length(buffer)`, and writes `{0xFF, 0xFF, 0xFF, 0x00}` at `buffer[0xFFC..0xFFF]` when `length >= 0xFFD` or at `buffer[length..length+3]` otherwise, then forwards `(text, a, b, c, d, buffer)` to `AsdText_func_00286c5c` (`0x00286C5C`) and frees `buffer` via `AsdMem_Free` (`0x002C4360`).

## Validation Results

- **9/9 differential cases passed** across 0/1/multi variadic args (`%d`, `%u`, `%x`/`%X`, `%c`, `%s`, `%%`), stack-passed `d`/`fmt` args (including negative and `0x7FFFFFFF` values), empty string (`""`), boundary lengths `0xFFB`/`0xFFC`, and overflow clamp boundaries (`0xFFD` and `4200` chars).
- **Callee trace & buffer parity**: Exact 6-call trace parity (`AsdMem_Alloc`, `AsdString_Length(fmt)`, `vsnprintf`, `AsdString_Length(buffer)`, `AsdText_func_00286c5c`, `AsdMem_Free`) and byte-for-byte `0x1000`-byte formatted buffer parity across all 9 cases.
- **ABI & Thumb interworking**: `r4..r11`, `s16..s31` (`d8..d15`), and `sp` preserved, and `0x002B2574` entered in Thumb mode (`CPSR.T == 1`) in all 9 cases.
- **Negative controls**: 3/3 compiled mutants detected (`mutant_wrong_terminator_clamp` at `boundary_len_0xffd_clamp`, `mutant_missing_thumb_bit` at `zero_va_plain`, `mutant_wrong_stack_arg_d` at `zero_va_plain`).
