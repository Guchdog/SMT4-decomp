# `engine_func_002c31e8` (`0x002c31e8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c31e8..0x002c3290` (`168` bytes ARM code, no literal pool)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c31e8*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch31_c.cpp`).

## ABI & Signature
```cpp
extern "C" const PatriciaNode* h18_002c31e8_candidate(
    const PatriciaTree* tree, const char* key, u32 key_len);
```
- AAPCS ARM; takes `tree` in `r0`, `key` in `r1`, `key_len` in `r2`, preserves `r4..r11`, `d8..d11`, `sp`, and returns the matching `PatriciaNode*` or `nullptr`.
- `static_assert`s enforce `PatriciaNode` (`0x10` B: `+0x00 bit_index`, `+0x04 left_idx`, `+0x06 right_idx`, `+0x08 name_rel_off`) and `PatriciaHeader` (`+0x0C root_ref`, `+0x10 root_idx`).

## Semantics
1. Reads `hdr = tree->header`, `nodes = (const PatriciaNode*)((const u8*)hdr + 0x0C)`, `node = &nodes[hdr->root_idx]`, `prev_bit = hdr->root_ref`.
2. While `prev_bit > node->bit_index`:
   - Sets `prev_bit = node->bit_index`.
   - Computes `byte_idx = prev_bit >> 3`, `bit_pos = prev_bit & 7`.
   - Branches right (`node->right_idx`) when `byte_idx < key_len` and bit `bit_pos` of `key[byte_idx]` is `1`; otherwise branches left (`node->left_idx`).
3. If `node->name_rel_off != 0`, resolves `name = (const char*)(&node->name_rel_off) + node->name_rel_off` and returns `node` iff `strcmp_002aa7f4(key, name) == 0`; otherwise returns `nullptr`.

## Validation Results
- **Candidate compiled size**: `180` bytes (`.rodata`: `0` bytes; `+12` B vs original `168` B — standalone non-in-place)
- **Candidate SHA-256**: `d8a493994aad56918d93abae5c2c4438a65f2fd0ce9fbbff515372c3593e92eb`
- **Differential runner**: `python tools/h18_002c31e8_experiment.py --output build/agent-work/h18-002c31e8/self --overwrite` -> `passed: true` (`14/14` cases: `8` targeted + `6` randomized; all `abi_ok`, `parity_ok`, full return pointer & `strcmp` trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c31e8_experiment.py` -> `3 passed in 5.32s` (`14/14` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `wrong_loop_ge` (`prev_bit > node->bit_index` -> `>=`)
2. `swap_left_right` (swaps `right_idx` and `left_idx`)
3. `ignore_key_len_check` (removes `byte_idx < key_len` guard)
4. `wrong_bit_mask_3` (`prev_bit & 7u` -> `prev_bit & 3u`)
5. `return_null_on_match` (`return node;` -> `return nullptr;`)

## Limitations
- Direct callee `0x002AA7F4` (`strcmp`) is stubbed with deterministic ASCII comparison and tracing.
- Null `tree`/`header`/`key` pointers are unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
