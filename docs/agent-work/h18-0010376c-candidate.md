# H18 Candidate Report: `AsdMemory_func_0010376c` (`0x0010376c`)

## Target & Artifacts
- **Original function**: `AsdMemory_func_0010376c()` (`0x0010376C..0x00103AA0`, 820 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0010376c_candidate.cpp` (`extern "C" void h18_0010376c_candidate(void)`)
- **Compiled ARMv6K size**: 756 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_0010376c_experiment.py`
- **Tests**: `tests/test_h18_0010376c_experiment.py`

## Semantics & Contract Notes
- Publishes and clears the GPU heap window: calls `AsdGpu_HeapStart()` (`0x002C3B98`) and `AsdGpu_HeapSize()` (`0x002C3B88`), stores them in `g_AsdMemory.heap->heap_start` (`+0x80`) and `heap_size` (`+0x84`), calls `AsdWork_Zero(heap_start, heap_size)` (`0x002C3B48`), initializes `heap->block_pool` (`+0x88`) via `AsdMemBlock_Init(..., 0x100)` (`0x002C3B1C`), and initializes `heap->lock` (`+0xE0`) via `AsdMemBlock_InitLock` (`0x002C3B00`).
- When `heap_size > 0x02000100`: computes `reserve = heap_size + 0xFE000080`, acquires `heap->lock` (`0x002C3AA8`), allocates `AsdMemBlock_Alloc(block_pool, reserve, -0x80, 0, 0, 0)` (`0x002C3A44`), releases the lock (`0x002C3A24`), stores the handle in `g_AsdMemory.block_handle` (`+0x14`), and carves `0x100` bytes back via `AsdMemBlock_Release(block_pool, block, 0x100)` (`0x0011BF0C`) under the lock.
- Queries `0x20000` and `0x30000` VRAM bank windows via `AsdGpu_BankStart` (`0x002C39A4`) and `AsdGpu_BankEnd` (`0x002C3968`), storing `region2_start`/`region2_size`/`region2_start_dup` (`+0xEC/+0xF0/+0xF4`) and `region3_start`/`region3_size`/`field_100` (`+0xF8/+0xFC/+0x100`).
- Calls `AsdGpu_SetRegions` (`0x0010A10C`). Note: disassembly of `0x001038bc` (`ldrd r0, r1, [ip, #0x14]` with `ip = g_AsdMemory.heap`) shows the first two arguments are loaded from `heap + 0x14` / `heap + 0x18` rather than `g_AsdMemory.block_handle` / `block_handle_hi` (as in the earlier `#if 0`/draft note in `src/engine/asd_file.cpp`).
- Initializes `AsdMemoryRegion` descriptors at `0x004E4100` (`region2`) and `0x004E411C` (`region3`), allocating `0x10`-byte `AsdMemoryBlock` nodes via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1)` (`0x002C54F0`) and inserting them via `AsdMemBlockTree_Insert` (`0x002C38D4`).
- Allocates three 4-byte pool objects via `AsdMem_AllocAlign(0x100, 0x100, 0, 4, 1)` with vtables `0x00420580` (`pool_100`), `0x00420440` (`pool_20000`), and `0x004204B8` (`pool_30000`), clearing `g_AsdMemory.field_00 = 0`.

## Validation Results
- `python tools/h18_0010376c_experiment.py --overwrite`: **passed** (`756` B `.text`, `0` B `.rodata`, `8/8` scenarios across `heap_below_threshold`, `heap_at_threshold`, `heap_above_threshold`, `pool_alloc_null`, and 4 randomized configurations with full `g_AsdMemory`, `AsdMemoryHeap`, `region2`/`region3`, allocated-node, ordered callee-trace, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_threshold_ge` (`>` changed to `>=` at `0x02000100u`)
  - `wrong_reserve_offset` (`0xFE000080u` changed to `0xFE000100u`)
  - `wrong_set_regions_arg0` (`heap->field_14`/`field_18` changed to `asd_mem->block_handle`/`block_handle_hi`)
  - `wrong_pool_vtable` (`kAsdMemoryPool20000VTable` changed to `kAsdMemoryPool100VTable`)
- `python -m pytest -q tests/test_h18_0010376c_experiment.py`: **3 passed in 8.10s**.

## Limitations
- All 14 extern callees are stubbed at their `code.bin` VAs with deterministic returns, tree-header updates, and argument/order tracing.
