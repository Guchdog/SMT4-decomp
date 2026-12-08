# H18 Candidate Report: `AsdMemory_func_002c684c` (`0x002c684c`)

## Target & Artifacts
- **Original function**: `AsdMemory_func_002c684c(u32 size)` (`0x002c684c..0x002c68b4`, 104 bytes true span in `extracted/exefs/code.bin`: 52 B ARM code + 52 B embedded path string `"c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp\0"`)
- **Compound-span hazard**: `config/functions.csv` lists `0x002c684c..0x002c68bc` (112 B), which includes an 8 B trailing ARM-to-Thumb veneer at `0x002c68b4..0x002c68bc` (`add ip, pc, #1; bx ip` -> `0x002c68bc`) with 3 `B` callers (`0x00138324`, `0x0017f5dc`, `0x0017f618`). Any promotion/patch must target only the 104 B true span (`0x002c684c..0x002c68b4`) or preserve `0x002c68b4..0x002c68bc`.
- **Candidate source**: `experiments/semantic_equivalence/h18_002c684c_candidate.cpp` (`extern "C" void* h18_002c684c_candidate(u32 size)`)
- **Compiled ARMv6K size**: 44 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_002c684c_experiment.py`
- **Tests**: `tests/test_h18_002c684c_experiment.py`

## Semantics & Contract Notes
- Calls `AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u)` (`0x002c54f0`) and returns its `void*` result in `r0`.
- The original `0x002c684c` prologue loads `"c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp"` and `0x78` into `r0`/`r1` as a stripped debug/trace artifact before overwriting them with the `AsdMem_AllocAlign` arguments.

## Validation Results
- `python tools/h18_002c684c_experiment.py --overwrite`: **passed** (`44` B `.text`, `0` B `.rodata`, `11/11` differential cases across `size=0`, small unaligned (`1`, `13`), aligned (`0x100`, `0x1000`), large (`0x01000000`), `0xFFFFFFFF` OOM/`nullptr` passthrough, and 4 randomized `(size, alloc_return)` pairs with `r0` return parity, `AsdMem_AllocAlign` argument parity `(0x100, 0x100, 0, size, 1)`, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_arg0_alignment` (`0x80u` instead of `0x100u`)
  - `wrong_arg1_alignment` (`0x40u` instead of `0x100u`)
  - `wrong_flag` (`0u` instead of `1u`)
  - `wrong_return_null` (ignores `AsdMem_AllocAlign` return and returns `nullptr`)
- `python -m pytest -q tests/test_h18_002c684c_experiment.py`: **3 passed**.

## Limitations
- Extern callee `AsdMem_AllocAlign` (`0x002c54f0`) is stubbed at its `code.bin` VA to capture `(a0, a1, a2, size, flag)` and return a controlled pointer.
