# `effPolygonTrack_func_0024fab8` (`0x0024fab8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0024fab8..0x0024fd10` (`600` bytes: `520` B code at `0x0024fab8..0x0024fcc0` + `80` B literal pool at `0x0024fcc0..0x0024fd10`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_effect2.cpp` (`effPolygonTrack_func_0024fab8`)
- **Existing candidate check**: No prior `h18_*` file matched `0x0024fab8..0x0024fd10`.
- **Literal pool**:
  - `0x0024fcc0`: `0x00000215` (dead debug line arg)
  - `0x0024fcc4`: `c:\SMT4\XRD686\AsdSDK\Source\Gfx\Effect\effPolygonTrack.cpp` (dead debug file arg)
  - `0x0024fd00`: `0x004736f0` (index table A pointer passed to `0x00246b58`)
  - `0x0024fd04`: `0x004737ce` (index table B pointer passed to `0x002d13d4`)
  - `0x0024fd08`: `0x3b808081` (`1.0f / 255.0f`)
  - `0x0024fd0c`: `0x00472560` (default RGBA byte pointer; `{0, 0, 0, 0}` in `code.bin`)

## ABI & Signature
```cpp
extern "C" void h18_0024fab8_candidate(
    EffPolygonTrack* self, u32 unused_r1, const EffPolygonTrackConfig* cfg);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `EffPolygonTrackColor`: `r/g/b/a` floats, size `0x10`.
  - `EffPolygonTrackMesh`: `+0x04 colors`.
  - `EffPolygonTrackData`: `+0x10 mesh_a`, `+0x14 mesh_b`, `+0x18 tail`, size `0x1C`.
  - `EffPolygonTrackConfig`: `+0x00 word_00`, `+0x04 word_04`, `+0x08 tail_config[0x14]`, size `0x1C`.
  - `EffPolygonTrack`: `+0x00 count`, `+0x0C config`, `+0x28 track_data`.

## Semantics
1. Unconditionally copies `0x1C` bytes (7 words) from `cfg` into `self->config` (`+0x0C`).
2. Returns immediately if `self->count == 0` (leaving `self->track_data` untouched).
3. If `self->track_data != nullptr`, destroys `old_data->mesh_a` and `old_data->mesh_b` via `0x0024af9c` and frees `old_data` via `0x002c4360`.
4. Truncates `count = static_cast<u16>(self->count)` and `seg = static_cast<u16>(cfg->word_00)` (`uxth`). Computes `alloc_size = 0x1C + count * 2`.
5. Allocates via `0x002c34a4(0x10000, 0x100, 0, alloc_size, 0x10, 1)`, zero-fills via `0x002c4b30(track_data, alloc_size)`, and sets `track_data->tail = (u8*)track_data + 0x1C`.
6. Creates `track_data->mesh_a = 0x00246b58(count, seg, 0x004736f0, 3, 0x48)` and `track_data->mesh_b = 0x002d13d4(count, 1, 6, 8, 0x004737ce, 0x48)`.
7. For `i = 0 .. count - 1` (skipped when truncated `count == 0`), fills both `mesh_a->colors[i]` and `mesh_b->colors[i]` from the 4 bytes at `0x00472560`, preserving the original's **double multiply** by `1.0f / 255.0f` (`(f32(ch) * kInv255) * kInv255`).
8. Stores `self->track_data = track_data` and tail-calls `0x003053c4(track_data, cfg->tail_config)`.

## Validation Results
- **Candidate compiled size**: `576` bytes (`.rodata`: `0` bytes; smaller than original `600` B)
- **Candidate SHA-256**: `084f508f9f34037481a37c6317ff5ccc245ec0baa1cd4a969e9853998da1bd20`
- **Differential runner**: `python tools/h18_0024fab8_experiment.py --output build/agent-work/h18-0024fab8/self --overwrite` -> `passed: true` (`11/11` cases: 7 targeted + 4 random; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0024fab8_experiment.py` -> `3 passed in 5.86s` (10 differential cases with `seed=29, cases=3`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `skip_config_copy_on_zero` (moves `self->config = *cfg` after the `count == 0` early return)
2. `single_inv255_multiply` (drops the second `* inv255` in `NormalizeByteColorDouble`)
3. `wrong_alloc_element_size` (`count * 2u` -> `count * 4u`)
4. `skip_old_mesh_b_destroy` (removes `EffMesh_Destroy(old_data->mesh_b)`)
5. `wrong_tail_config_offset` (`cfg->tail_config` -> `cfg`)

## Limitations
- Extern callees (`0x0024af9c`, `0x002c4360`, `0x002c34a4`, `0x002c4b30`, `0x00246b58`, `0x002d13d4`, `0x003053c4`) are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument tracing.
- In `code.bin`, `0x00472560` holds `{0, 0, 0, 0}`; the runner overrides those 4 bytes in mapped memory per scenario so the double `1.0f / 255.0f` normalization is exercised on non-zero channels too.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
