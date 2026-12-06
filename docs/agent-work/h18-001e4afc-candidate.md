# H18 `btlUI_DrawDown` Compound Span (`0x001E4AE4..0x001E4C4C`) Semantic Candidate

Date: 2026-12-06  
Owner: `001e4afc-impl`  
Reference contract: `docs/agent-work/h18-btl-ui-contract.md`  
Reference image: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

---

## 1. Deliverables

- C++ candidate: `experiments/semantic_equivalence/h18_001e4afc_candidate.cpp`
- Offline Unicorn ARMv6K differential runner: `tools/h18_001e4afc_experiment.py`
- Pytest suite: `tests/test_h18_001e4afc_experiment.py`

---

## 2. Implemented Split Functions & Compiled Sizes

| Symbol | `code.bin` Address | Original Size (B) | Compiled Size (B) | Summary |
| --- | --- | --- | --- | --- |
| `fn_001e4ae4` | `0x001E4AE4` | 20 | 28 | Forwards `arg` to `camp_func_002b89a0(0x002B89A0)`; returns `0` if callee returns `0`, else `-1`. |
| `btlUI_CalcDtor` | `0x001E4AF8` | 4 | 4 | No-op destructor (`bx lr`). |
| `btlUI_DrawDown_impl` | `0x001E4AFC` | 336 | 504 | Checks `g_BtlUIManager.buffer` (`0x00439C88 + 0x20`) and 9-slot readiness (`ui_func_002a63f8` for group `0x14` indices `0..4` and group `0x15` indices `0..3`), pushes/pops render-state stack at `*0x0044EA00 + 0x124C` with indirect `apply(token)` callback, conditionally calls `ui_func_001e0618((u8*)buf + 0x2460)` when `camp_func_0028a580() != 0`, calls `ui_func_002c1b64` / `ui_func_002c1abc`, and returns `0`. |

---

## 3. Offline Differential & Negative Control Results

- Direct runner (`python tools/h18_001e4afc_experiment.py --overwrite`):
  - `passed: true`
  - Compiled sizes: `fn_001e4ae4` = 28 B, `btlUI_CalcDtor` = 4 B, `btlUI_DrawDown_impl` = 504 B.
  - All direct cases (`fn_001e4ae4`: 4 cases, `btlUI_CalcDtor`: 2 cases, `btlUI_DrawDown_impl`: 5 deterministic + `cases` random cases) verified `r0`, `r4..r11`, `sp`, `pc == RETURN_ADDR`, exact callee trace, and `RenderStateStack` memory parity.
- Compiled mutant negative controls (4/4 detected):
  - `fn_001e4ae4_wrong_nonzero_ret` (returns `1` instead of `-1`)
  - `drawdown_wrong_ready_threshold` (`ready < 8` instead of `ready < 9`)
  - `drawdown_wrong_subbuf_offset` (`+ 0x2464u` instead of `+ 0x2460u`)
  - `drawdown_skip_dirty_clear` (omits `stack->dirty = 0;`)
- Pytest (`python -m pytest tests/test_h18_001e4afc_experiment.py -v`):
  - `3 passed in 9.15s`:
    - `test_h18_001e4afc_differential_and_negative_controls` (15 direct cases + 4 negative controls)
    - `test_h18_001e4afc_overwrite_guard`
    - `test_h18_001e4afc_cli_help_and_output_flags`

---

## 4. Limitations

- Extern callees (`0x002B89A0`, `0x002A63F8`, `0x002C3BA8`, `0x002C5F7C`, `0x0028A580`, `0x001E0618`, `0x002C1B64`, `0x002C1ABC`) and the indirect `RenderStateStack::apply` callback are stubbed at their VAs with deterministic behavior in the offline Unicorn harness.
- Caller integration (`btlUI_Init` symbol split / `script_vm_func_001f81ec+0xA8`) is out of scope for this candidate artifact.
