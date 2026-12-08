# H18 `AsdSaveCommon_func_002104e8` (`0x002104E8..0x002105B0`) + Trailing Helper (`0x002105B0..0x002105F4`) Candidate

## Scope & Compound-Span Hazard

- **Target**: `AsdSaveCommon_func_002104e8` (`0x002104E8..0x002105B0`, 200 B true span: 144 B code + 56 B embedded `"c:\SMT4\XRD686\AsdSDK\Source\Sys\Save\AsdSaveCommon.cpp\0"` string)
- **Trailing foreign helper**: `0x002105B0..0x002105F4` (68 B), which is part of the 268 B ledger span in `config/functions.csv` (`0x002104E8..0x002105F4`) and has an external `B 0x002105b0` caller at `0x00296014`.
- **Contract**: `docs/agent-work/h18-asd-file-contract.md`
  - Note on `0x002105B0` helper: disassembly of `0x002105B0..0x002105F4` shows `ldr r2, [pc, #0x38]` (`0x004E2F68`) followed by `ldr r2, [r2, #0x204]` (reads `*(u32*)(0x004E2F68 + 0x204)`, not double-dereferencing `0x004E2F68`).

## Files

- Candidate C++: `experiments/semantic_equivalence/h18_002104e8_candidate.cpp`
  - `h18_002104e8_candidate(u32 device, u32 file, const void* header, const void* payload, u32 payload_size)`
  - `h18_002105b0_helper(u32 index)`
- Differential runner: `tools/h18_002104e8_experiment.py`
- Pytest suite: `tests/test_h18_002104e8_experiment.py`

## Compiled Sizes (ARMv6K)

- `h18_002104e8_candidate`: **172 B** `.text`, 0 B `.rodata` (fits in 200 B true span `0x002104E8..0x002105B0`, `-28 B` delta).
- `h18_002105b0_helper`: **88 B** `.text`, 0 B `.rodata` (exceeds 68 B slot `0x002105B0..0x002105F4` by `+20 B`; if promoted, keep `0x002105B0..0x002105F4` preserved or relocate the helper rather than overwriting adjacent bytes).

## Differential Verification

- Command: `python tools/h18_002104e8_experiment.py --overwrite`
  - Result: `h18_002104e8: passed=True cases=3+4 cand_size=172 B (slot 200 B) helper_size=88 B (slot 68 B) mutants_detected=6/6`
  - `h18_002104e8_candidate` (3/3 cases: zero payload, small payload, large payload with non-zero `AsdSave_Write` return): `r0` return parity, packed staging buffer parity, guard-byte integrity, callee trace parity (`AsdMem_AllocAlign`, `AsdMem_CopyFrom` x2, `AsdSave_Write`, `AsdMem_Free`), and `r4..r11`/`sp` ABI preservation all pass.
  - `h18_002105b0_helper` (4/4 cases: valid non-zero entry, valid zero entry, out-of-bounds `index=8`, null table): `r0` return parity, `0x002BDC08` callback trace parity, and `r4..r11`/`sp` ABI preservation all pass.
  - Negative controls (6/6 detected): `wrong_header_size`, `skip_free`, `wrong_total_size`, `wrong_return`, `helper_wrong_bound`, `helper_skip_callback`.
- Pytest: `python -m pytest -v -s tests/test_h18_002104e8_experiment.py`
  - Result: `2 passed in 10.37s`.
