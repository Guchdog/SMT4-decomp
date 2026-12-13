# `Ui_MiniMapRender` (`0x0025F8F0`) Semantic Candidate

## Recovered ABI & Contract

- **Address / Size**: `0x0025F8F0 .. 0x002623EC` (11,004 bytes in `code.bin`, single epilogue at `0x002620C8`).
- **Recovered Signature**:
  `void Ui_MiniMapRender(UiMiniMapWork* work, s32 a1, s32 a2, s32 a3, s32 a4)`
  - `r0` (`work`): `UiMiniMapWork*` workspace pointer (`fp`).
  - `r1` (`a1`): layout/render mode flag (`[sp, #0x100]`).
  - `r2` (`a2`): alpha-dimming override flag (`[sp, #0x104]`, forced to `1` if `*(u8*)(work + 0x3084) != 0`).
  - `r3` (`a3`): vertical scissor shrink units (`shrink_y = min(a3 << 3, 0x28)`).
  - `[sp, #0]` (`a4`, `[sp, #0x130]` inside callee): **5th argument** — actually read at `0x002618B4` (`if (a4 != 0) hud_alpha = 0.5f`).
- **Frame & Callee-Saved Registers**: `push {r0..r3, r4..fp, lr}; vpush {d8..d10}; sub sp, sp, #0xE4`.

## Implemented Behavior

1. **4-Slot Party Panel Loop (`slot = 0..3`)**:
   - Computes slot alpha (`1.0f` or `0.5f` when `a2 == 0` and `*(s32*)(work + 0x305C) != slot`), plus slide/fade animation via `work + slot + 0x5925` and `work + slot*4 + 0x592C`.
   - Renders empty/hidden slot (`*(u8*)(work + slot + 0x38D1) != 0 && slot > 0`) or active slot panels, HP/MP bars (`0x002BEAE4`, `0x00288B10`), formatted name/HP/MP/level strings (`0x002BE7FC` Thumb `sprintf`, `0x002BE77C`, `0x002BE16C`), shake offset (`0x002B740C`), status icons (`0x00288AAC`, `0x002889F8`), and status-5 color pulse (`0x0026E910` + `0x00435E00`).
2. **Post-Slot Overlay (`0x0026177C`)**:
   - Draws `0x106` when `*(s32*)(work + 0x3048) == 0x1F` or `*(s32*)(work + 0x304C) == 0x1F`.
3. **Partner/Main HUD Block (`0x002617F0`)**:
   - Checks `func_002b6e60()+0x46 != 0` and `(func_00293c98()+0x44A0 & 0x40000) == 0`, applies `a4` alpha dimming, renders HUD panels, item/skill icon (`0x002B6C80`/`0x002B6A98`), and sub-overlay (`0x002BF558`).
4. **5-Item Overlay Loop (`i = 0..4`, `0x00261ED0`)**:
   - Iterates `{0x46, 0x47, 0x48, 0x49, 0x71}` from `0x004012D0`, updating GPU color/scissor state and drawing `0x7D0` (`i < 4`) or `0x7D1` (`i == 4`).
5. **Indirect GPU State Callbacks (`g_render = *(u8**)0x0044EA00`)**:
   - Updates cached slots at `g_render + 0x12AC` (color) and `g_render + 0x130C` (scissor/render mode) and invokes `*(fn*)(block + 0x1C)` when dirty or changed.

## Files Created

- `experiments/semantic_equivalence/h18_0025f8f0_candidate.cpp`
- `tools/h18_0025f8f0_experiment.py`
- `tests/test_h18_0025f8f0_experiment.py`
- `docs/agent-work/h18-0025f8f0-candidate.md`

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0025f8f0_experiment.py`
- `python tools/h18_0025f8f0_experiment.py --output build/agent-work/h18-0025f8f0/self --overwrite`
