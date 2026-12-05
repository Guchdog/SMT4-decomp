# script_vm_func_002cbfdc (`0x002cbfdc`)

- **Source:** `src/engine/leaf_batch38_b.cpp`
- **Size:** 308 bytes (original ARMv6K)
- **Test:** `tools/test_leaf_002cbfdc.py`

## Behavior
1. Uses `base = 0x004E1F68` and `r4 = base + 0x784`. Returns `0` if `base[0x11CC] == 0` or `*(*(base + 0x1204) + 0x10) == 0`, or if `slot >= 16`.
2. Guards with `engine_func_002bf85c(base) != 0`, `engine_func_00141940(base, arg0) != 0`, `script_vm_func_00266e10(slot) == 0`, and `func_002c1f44(arg0) != 0`; returns `0` if any fails.
3. Calls `res = func_002bcdf8(r4 + slot * 0x84 + 0x3C, r4 + 0x87C + slot * 4, arg0, 0)` and sets `ok = ((res & 0xFF) == 0) ? 1 : 0`.
4. Computes `f = 0.0f` if `r4[0xA49] == 0`, else `min(1.0f, 1.0f + ((f32)r4[0xA49] - 64.0f) * 0x3C810204)` and stores it at `r4 + slot * 0x84 + 0x84`.
5. If `ok != 0`, sets bit `slot` in `*(u32*)(r4 + 0xA40)`. Returns `ok`.

## Validation
`python tools/test_leaf_002cbfdc.py`: `ALL PASS` (11 differential scenarios + 5 negative mutation controls).
