# H18 Candidate Report: `Task_func_002861f8` (`0x002861f8`)

## Target & Artifacts
- **Original function**: `Task_func_002861f8(void* arg0, void* arg1, void* arg2, f32 arg3, f32 arg4, u32 payload_size, u32 type, u16 priority, u32 init_payload)` (`0x002861f8..0x002863f4`, 508 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002861f8_candidate.cpp` (`extern "C" __attribute__((pcs("aapcs"))) void* h18_002861f8_candidate(...)`)
- **Compiled ARMv6K size**: 388 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_002861f8_experiment.py`
- **Tests**: `tests/test_h18_002861f8_experiment.py`

## Semantics & Contract Notes
- **ABI**: Uses `__attribute__((pcs("aapcs")))` because `code.bin` passes soft-FP `f32 arg3` in `r3` and `f32 arg4` in caller stack slot `[sp + 0x00]`, followed by `payload_size`, `type`, `priority`, and `init_payload` in `[sp + 0x04 .. sp + 0x10]`, while the project builds with `-mfloat-abi=hard`.
- Allocates `payload_size + 0x34` bytes via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, block_size, 1u)` (`0x002C54F0`); returns `nullptr` on allocation failure.
- Initializes the `0x34`-byte `AsdTaskNode` header (`priority`, `type`, `field_02 = 0`, `field_04 = 0`, `arg0..arg4`, `prev = nullptr`, `next = nullptr`, `field_24..field_30 = 0`).
- Inserts the node into `g_AsdTaskLists[type]` (`0x004C5830 + type * 0x10`) in ascending `priority` order, preserving FIFO order for equal priorities (before `head` if `head->priority > node->priority`, after `tail` if `tail->priority <= node->priority`, otherwise before the first node with `current->priority > node->priority`), and increments `list->count`.
- Computes `payload = block + 0x34`, calls `AsdWork_Zero(payload, payload_size)` (`0x002C3B48`) when `init_payload != 0`, and returns `payload` in `r0`.
- Unused diagnostic literal (`c:\SMT4\XRD686\AsdSDK\Source\program\sys\Task\Task.c` / `0x15a`) in the ROM's literal pool is overwritten before `AsdMem_AllocAlign` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_002861f8_experiment.py --output build/agent-work/h18-002861f8/self --overwrite`: **passed** (`388` B `.text`, `0` B `.rodata`, `9/9` scenarios across `empty_list_init_zero`, `alloc_failure_null`, `insert_before_head_no_zero`, `insert_after_tail_equal_stable`, `insert_middle_equal_stable`, `insert_middle_strict`, `type_4_zero_payload`, `random_0`, `random_1` with full `0x50`-byte `g_AsdTaskLists`, pre-existing node links, allocated `AsdTaskNode` + payload bytes, ordered callee trace, return value `r0`, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_payload_header_offset` (`payload_size + 0x34u` changed to `payload_size + 0x30u`)
  - `unstable_equal_priority_tail` (`tail->priority <= node->priority` changed to `tail->priority < node->priority`)
  - `inverted_init_payload_check` (`init_payload != 0u` changed to `init_payload == 0u`)
  - `wrong_arg4_softfp_store` (`node->arg4 = arg4` changed to `node->arg4 = arg3`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_002861f8_experiment.py`: **3 passed in 4.73s**.

## Limitations
- Both extern callees (`AsdMem_AllocAlign` at `0x002C54F0` and `AsdWork_Zero` at `0x002C3B48`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/order tracing.
