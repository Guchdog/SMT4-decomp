# `func_003fabcc` (`0x003fabcc`)

- **Size:** 276 B (`0x003fabcc..0x003face0`, ARM)
- **Source:** `src/engine/leaf_batch38_b.cpp`
- **Signature:** `extern "C" u8* func_003fabcc(Pool_003fabcc* pool)`
- **Behavior:**
  - Allocates a `0x24`-byte node from `pool`:
    1. If `pool->free_list != nullptr`, pops the head node (`pool->free_list = next`).
    2. Else if `pool->cur != pool->end`, bumps `pool->cur` by `0x24`.
    3. Else allocates a new `Chunk_003fabcc` (12 B) and `count * 0x24` data buffer via `pool->alloc->vtable->alloc` (with `on_oom(alloc, 0x0040FE40u, size)` on null), where `count = 32` initially or `max(prev_count + 32, prev_count + (prev_count >> 1) + (prev_count >> 3))`, links the chunk into `pool->head`, and sets `pool->cur = data + 0x24`, `pool->end = data + count * 0x24`.
  - Zero-initializes `slot[0]` and `u32` fields at `+0x04, +0x08, +0x0C`, and returns `slot`.
- **Validation:**
  - `python tools/test_leaf_003fabcc.py`: `ALL PASS` (6 differential scenarios against `code.bin` in Unicorn ARM + 5 negative mutation controls).
