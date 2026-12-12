# H18 Semantic Candidate: `helper_S4FsReader_func_0034e028` (`0x0034E028`)

## Summary
- **Target:** `helper_S4FsReader_func_0034e028` (`0x0034E028..0x0034E230`, 520 B)
- **Candidate:** `experiments/semantic_equivalence/h18_0034e028_candidate.cpp` (`h18_0034e028_candidate`, 504 B code + 16 B `.rodata`)
- **Runner:** `tools/h18_0034e028_experiment.py`
- **Tests:** `tests/test_h18_0034e028_experiment.py`

## Recovered Contract
1. **Signature & ABI:** `u32 h18_0034e028_candidate(S4FsReader* reader, void* file, void* sink)` (ARM AAPCS, no VFP). Always returns `1`.
2. **Vtable Calls & Reader Initialization:**
   - Stores `reader->file = file` (`+0x38`) and calls `file->vtable[9](file)` (`+0x24`), zero-extending the `u32` result to `u64` in `reader->file_size` (`+0x10`).
   - Stores `reader->sink = sink` (`+0x3C`) and calls `sink->vtable[0](sink, 0x40000, 4)` (`+0x00`), storing the returned buffer in `reader->buffer` (`+0x20`).
   - Zeroes `reader->field_00` (`+0x00`), `field_04` (`+0x04`), `field_08` (`+0x08`), `field_0c` (`+0x0C`), `field_18` (`+0x18`), and `field_1c` (`+0x1C`).
3. **Lock & Event Setup:**
   - Calls `ui_func_002c3b00(&reader->lock)` (`+0x40`).
   - Creates `reader->event_a` (`+0x4C`) and `reader->event_b` (`+0x50`) via `nn_sdk_func_002b5a04(&handle, 0)`; on negative return (`res < 0`), leaves the corresponding event field untouched and calls `engine_func_002c5468(res)`.
   - Sets `reader->event_a_ptr = &reader->event_a` (`+0x54`) and `reader->event_b_ptr = &reader->event_b` (`+0x58`).
4. **Global Work Buffer, Heap & Reader Thread:**
   - Allocates `0x1000` bytes (`AsdWork_Alloc(0x100, 0x100, 0, 0x1000, 0x1000, 1)`) into `g_S4FsReader.work_buffer` (`0x0044D130 + 0x00`).
   - Allocates `0x18` bytes (`AsdMemory_Alloc(0x18)`), zeroes `+0x00..+0x10` if non-null, stores into `g_S4FsReader.heap` (`0x0044D130 + 0x04`), and initializes it with `nn_sdk_func_002bcf34(heap, work_buffer, 0x1000)`.
   - Creates thread at `&reader->thread` (`+0x30`) via `nn_sdk_func_002bce50` with descriptor `{4, 0x003F7100, 0x003F7224, 0x003F71B8}`, entry `0x0034E230`, argument `&reader`, stack top `heap->base + heap->size`, priority `4`, processor `-2`, and `0`; calls `engine_func_002c5468` if negative.
5. **Event Signal:**
   - Executes inline `svc #0x18` on `reader->event_a`; calls `engine_func_002c5468` if negative, then returns `1`.

## Verification
- `python -m pytest -p no:faulthandler -q tests/test_h18_0034e028_experiment.py` — 3 passed.
- `python tools/h18_0034e028_experiment.py --output build/agent-work/h18-0034e028/self --overwrite` — `passed: true` across 6 differential scenarios (`default_ok`, `dirty_memory_ok`, `event_a_error`, `event_b_thread_svc_errors`, `random_0`, `random_1`) and 5 negative-control compiled mutants (`wrong_sink_alloc_size`, `wrong_work_alloc_size`, `wrong_thread_priority`, `wrong_event_signal_target`, `wrong_return_value`).
