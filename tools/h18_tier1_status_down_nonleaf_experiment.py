#!/usr/bin/env python3
"""Tier 1 Batch O Unicorn ARMv6K differential runner for 31 non-leaf StatusDown_* functions."""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import random
import re
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_batch_support import (
    BX_LR_ARM,
    CALLEE_REGS,
    CALLEE_SENTINELS,
    CODE_BASE,
    DATA_ADDR,
    DATA_SIZE,
    INJECT_ADDR,
    INJECT_SIZE,
    MIN_CODE_MAP_END,
    PINNED_CODE_SHA256,
    RETURN_ADDR,
    RODATA_ADDR,
    RODATA_SIZE,
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
    CompiledBatch,
    compile_batch_tu,
    load_pinned_image,
)

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_status_down_nonleaf.cpp"
LEAVES_SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_status_down_leaves.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-status-down-nonleaf/run-001"
REFERENCE_SHA256 = PINNED_CODE_SHA256

# Data globals in code.bin / BSS space (not patched with bx lr).
G_STATUS_DOWN_SPRITE_TABLE = 0x00407D58
G_CAMP_MESSAGE_BUNDLE = 0x00433158
G_STATUS_DOWN_WORK = 0x0044E190
G_ASD_GPU_STATE = 0x0044EA00
DATA_GLOBALS = {
    G_STATUS_DOWN_SPRITE_TABLE,
    G_CAMP_MESSAGE_BUNDLE,
    G_STATUS_DOWN_WORK,
    G_ASD_GPU_STATE,
}

# Synthetic RW regions inside DATA_ADDR (0x20000000..0x20020000).
WORK_ADDR = DATA_ADDR + 0x1000
WORK_SIZE = 0x4000
INPUT_A_ADDR = DATA_ADDR + 0x6000
INPUT_B_ADDR = DATA_ADDR + 0x7000
SRC_BUF_ADDR = DATA_ADDR + 0x8000
GPU_STATE_ADDR = DATA_ADDR + 0xA000
GPU_CB_ADDR = INJECT_ADDR + INJECT_SIZE - 0x2000
ACTOR_BUF_ADDR = DATA_ADDR + 0xC000
LAYOUT_NODE_ADDR = DATA_ADDR + 0xD000
LAYOUT_RECT_ADDR = DATA_ADDR + 0xD100
SKILL_ENTRY_A_ADDR = DATA_ADDR + 0xE000
SKILL_ENTRY_B_ADDR = DATA_ADDR + 0xE100
SORT_CFG_ADDR = DATA_ADDR + 0xF000
MSG_ARCHIVE_ADDR = DATA_ADDR + 0xF200
MSG_ENTRY_ADDR = DATA_ADDR + 0xF400
DEMON_WORK_ADDR = DATA_ADDR + 0xF600
STR_BUF_ADDR = DATA_ADDR + 0xF800
TASK_CALC_ADDR = DATA_ADDR + 0xFA00
TASK_DRAW_ADDR = DATA_ADDR + 0xFB00
TEXT_HANDLE_ADDR = DATA_ADDR + 0xFC00
ALLOC_ADDR = DATA_ADDR + 0x10000
TALK_ENTRY_ADDR = DATA_ADDR + 0x11000

# Complete symbol -> pinned VA map for Batch O (88 symbols).
STUB_SYMBOLS: dict[str, int] = {
    # Memory / Task / Text / AsdSDK
    "AsdMem_Alloc": 0x002C4B84,
    "AsdMem_Zero": 0x002C4B30,
    "AsdMem_Copy": 0x002C5FF4,
    "AsdMem_FillBytes": 0x002C4450,
    "AsdMem_FreeWork": 0x002C4360,
    "camp_func_002c4450": 0x002C4450,
    "AsdTask_CreateCalc": 0x002C5978,
    "AsdTask_CreateDraw": 0x002C4C00,
    "AsdTask_DestroyPair": 0x002C45B8,
    "AsdText_CreateDefault": 0x002BDA1C,
    "AsdText_SetAlpha": 0x002BDA10,
    "AsdText_SetColorAndScale": 0x002BDA00,
    "AsdText_SetMessageSource": 0x00296D8C,
    "engine_func_002b787c": 0x002B787C,
    "AsdText_DestroyHandle": 0x002A7B50,
    # Sprite / Layout / Font / UI
    "UiSpriteGroup_Init": 0x002C3344,
    "UiSpriteGroup_BindTable": 0x002C32F8,
    "UiAnimSprite_Setup": 0x002BDB2C,
    "UiAnimSprite_SetupEx": 0x002BF0A8,
    "UiAnimSprite_SetAnim": 0x002BDAC0,
    "UiAnimSprite_SetLayer": 0x002BF030,
    "UiAnimSprite_GetPosX": 0x002BEF7C,
    "UiAnimSprite_GetPosY": 0x002BEF70,
    "UiSprite_SetGlobalAlpha": 0x002BF710,
    "UiSprite_DrawNode": 0x002BF460,
    "UiSprite_DrawPanel": 0x002BF558,
    "UiScissor_SetRect": 0x0029A418,
    "UiFont_FormatString": 0x002BE7FC,
    "UiFont_DrawText": 0x002BE77C,
    "UiFont_DrawFormatted": 0x002BE16C,
    "UiSkill_DrawItemIconAndCount": 0x002B6A98,
    "UiSkill_DrawSkillCostAndInfo": 0x002E1E60,
    "UiParty_DrawDemonBars": 0x002B6F74,
    "UiScrollBar_Draw": 0x00290C38,
    "UiLayout_GetNode": 0x002BF6D0,
    "camp_func_002bf6d0": 0x002BF6D0,
    # List Cursor / Touch
    "UiListCursor_Setup": 0x0029FAE8,
    "UiListCursor_GetRowCount": 0x0029F0F4,
    "UiListCursor_GetSelectedRow": 0x0029F248,
    "UiListCursor_GetScrollOffset": 0x0029F260,
    "UiListCursor_SetSelectedRow": 0x0029EDFC,
    "UiListCursor_SetSelectedCol": 0x0029EB58,
    "UiListCursor_ResetScroll": 0x0020FE24,
    "camp_func_0029f0f4": 0x0029F0F4,
    "camp_func_0029f248": 0x0029F248,
    "UiTouch_GetRegionTouchState": 0x0029D8FC,
    "UiCursor_HandleInput": 0x0029E3BC,
    "UiAnimSprite_UpdateCalc": 0x002B9220,
    "UiAnimSprite_StepAnimation": 0x002BF9F0,
    "UiTouch_RegisterRegion": 0x002B88C4,
    "UiTouch_RegisterRectRegion": 0x0029E2F4,
    "UiTouch_UnregisterLastRegion": 0x002B9008,
    # Camp / Status / Sound / Msg / Skill / Party / Category
    "Camp_GetTransitionDir": 0x0029E2B0,
    "Camp_SetFadeColor": 0x0029F10C,
    "Camp_GetSubMenuState": 0x00288408,
    "Camp_GetMainMenuId": 0x0029AF30,
    "_ZN4smt42ui20Status_GetMainMenuIdEv": 0x0029AF30,
    "_ZN4smt42ui22Status_GetSubMenuStateEv": 0x00288408,
    "Camp_GetSelectedActorPtr": 0x0029AF4C,
    "Camp_IsActorPlayer": 0x0029EC6C,
    "Camp_CanShowLRPrompts": 0x00288700,
    "Sound_PlaySE": 0x002B8B78,
    "Msg_GetCommonArchive": 0x002B49D8,
    "Msg_GetEntryFromBundle": 0x00389294,
    "camp_func_00257744": 0x00257744,
    "camp_func_002b9364": 0x002B9364,
    "func_00257678": 0x00257678,
    "Skill_CalcNormalizedCost": 0x00257678,
    "Skill_GetNameString": 0x0026AD50,
    "Party_GetDemonLevel": 0x0028D498,
    "Party_GetDemonOrderNumber": 0x0029AC70,
    "Party_GetDemonActiveIndex": 0x0029ABC0,
    "Party_GetDemonWorkPtr": 0x002AE3F0,
    "camp_func_002bcff0": 0x002BCFF0,
    "Camp_GetSortConfig": 0x002A0FAC,
    "Flag_CheckEventBit": 0x002C0BA8,
    "Category_IsUnlocked": 0x00262EDC,
    "Category_HasItems": 0x002890D0,
    "Camp_SetSubHeaderMode": 0x002A0EA8,
    "Category_GetVisibleRowLimit": 0x0026ACE0,
    # Sort helpers & comparators
    "qsort_arm": 0x0027F3D4,
    "SkillSort_ByNameDesc": 0x002DCA04,
    "ItemSort_ByCountAsc": 0x001D1BB8,
    "ItemSort_ByCountDesc": 0x002C6D30,
    "ItemSort_ByNameAsc": 0x001F61A4,
    "ItemSort_ByNameDesc": 0x002DCA98,
    # Data globals
    "g_StatusDownSpriteTable": G_STATUS_DOWN_SPRITE_TABLE,
    "g_AsdGpuState": G_ASD_GPU_STATE,
    "g_CampMessageBundle": G_CAMP_MESSAGE_BUNDLE,
    # Internal callbacks referenced as function pointers by StatusDown_Init
    "_ZN4smt42ui27StatusDown_CalcTaskCallbackEPv": 0x001CA648,
    "_ZN4smt42ui27StatusDown_DrawTaskCallbackEPv": 0x001CC914,
}

# Build reverse map addr -> preferred stub name for tracing.
ADDR_TO_STUB: dict[int, str] = {}
for _name, _addr in STUB_SYMBOLS.items():
    if _addr not in DATA_GLOBALS:
        ADDR_TO_STUB.setdefault(_addr, _name)

# Integer register argument arity per stub (from src/ui/status_down.cpp declarations).
# Avoids false diffs from uninitialized/garbage caller-saved registers above arity.
STUB_ARITY: dict[str, int] = {
    "AsdMem_Alloc": 4,
    "AsdMem_Zero": 2,
    "AsdMem_Copy": 3,
    "AsdMem_FillBytes": 3,
    "AsdMem_FreeWork": 1,
    "camp_func_002c4450": 3,
    "AsdTask_CreateCalc": 4,
    "AsdTask_CreateDraw": 4,
    "AsdTask_DestroyPair": 2,
    "AsdText_CreateDefault": 1,
    "AsdText_SetAlpha": 2,
    "AsdText_SetColorAndScale": 3,
    "AsdText_SetMessageSource": 4,
    "engine_func_002b787c": 1,
    "AsdText_DestroyHandle": 1,
    "UiSpriteGroup_Init": 1,
    "UiSpriteGroup_BindTable": 4,
    "UiAnimSprite_Setup": 4,
    "UiAnimSprite_SetupEx": 4,
    "UiAnimSprite_SetAnim": 3,
    "UiAnimSprite_SetLayer": 2,
    "UiAnimSprite_GetPosX": 1,
    "UiAnimSprite_GetPosY": 1,
    "UiSprite_SetGlobalAlpha": 0,
    "UiSprite_DrawNode": 4,
    "UiSprite_DrawPanel": 4,
    "UiScissor_SetRect": 4,
    "UiFont_FormatString": 2,
    "UiFont_DrawText": 3,
    "UiFont_DrawFormatted": 4,
    "UiSkill_DrawItemIconAndCount": 4,
    "UiSkill_DrawSkillCostAndInfo": 4,
    "UiParty_DrawDemonBars": 4,
    "UiScrollBar_Draw": 4,
    "UiLayout_GetNode": 2,
    "camp_func_002bf6d0": 2,
    "UiListCursor_Setup": 4,
    "UiListCursor_GetRowCount": 1,
    "UiListCursor_GetSelectedRow": 1,
    "UiListCursor_GetScrollOffset": 1,
    "UiListCursor_SetSelectedRow": 2,
    "UiListCursor_SetSelectedCol": 2,
    "UiListCursor_ResetScroll": 2,
    "camp_func_0029f0f4": 1,
    "camp_func_0029f248": 1,
    "UiTouch_GetRegionTouchState": 1,
    "UiCursor_HandleInput": 1,
    "UiAnimSprite_UpdateCalc": 2,
    "UiAnimSprite_StepAnimation": 1,
    "UiTouch_RegisterRegion": 2,
    "UiTouch_RegisterRectRegion": 4,
    "UiTouch_UnregisterLastRegion": 0,
    "Camp_GetTransitionDir": 0,
    "Camp_SetFadeColor": 2,
    "Camp_GetSubMenuState": 0,
    "Camp_GetMainMenuId": 0,
    "_ZN4smt42ui20Status_GetMainMenuIdEv": 0,
    "_ZN4smt42ui22Status_GetSubMenuStateEv": 0,
    "Camp_GetSelectedActorPtr": 0,
    "Camp_IsActorPlayer": 1,
    "Camp_CanShowLRPrompts": 0,
    "Sound_PlaySE": 1,
    "Msg_GetCommonArchive": 1,
    "Msg_GetEntryFromBundle": 2,
    "camp_func_00257744": 1,
    "camp_func_002b9364": 1,
    "func_00257678": 1,
    "Skill_CalcNormalizedCost": 1,
    "Skill_GetNameString": 1,
    "Party_GetDemonLevel": 1,
    "Party_GetDemonOrderNumber": 2,
    "Party_GetDemonActiveIndex": 1,
    "Party_GetDemonWorkPtr": 1,
    "camp_func_002bcff0": 1,
    "Camp_GetSortConfig": 0,
    "Flag_CheckEventBit": 1,
    "Category_IsUnlocked": 1,
    "Category_HasItems": 1,
    "Camp_SetSubHeaderMode": 1,
    "Category_GetVisibleRowLimit": 0,
    "qsort_arm": 4,
}
# Stubs whose r0 is a C-string literal in .rodata (compare content, not raw VA).
CSTR_ARG0_STUBS = {"AsdTask_CreateCalc", "AsdTask_CreateDraw"}
CSTR_ARG1_STUBS = {"UiFont_FormatString"}

# Functions whose return value is meaningfully checked (non-void).
NON_VOID_TARGETS = {
    "StatusDown_SkillSortByCostAsc",
    "StatusDown_SkillSortByNameAsc",
    "StatusDown_SkillSortByIdAsc",
    "StatusDown_ItemSortByTypeAsc",
    "StatusDown_ItemSortByIdAsc",
    "StatusDown_CanOpenSubScreen",
    "StatusDown_SkillSortByCostDesc",
    "StatusDown_SkillSortByIdDesc",
    "StatusDown_ItemSortByTypeDesc",
    "StatusDown_ItemSortByIdDesc",
    "StatusDown_GetPartyMaxIndex",
    "StatusDown_IsCursorAtLastPartySlot",
}

# Executable negative controls: (control_name, target_func_name, old_snippet, new_snippet)
NEGATIVE_CONTROLS: tuple[tuple[str, str, str, str], ...] = (
    (
        "wrong_open_default_sub_state",
        "StatusDown_OpenDefaultView",
        "    work->prev_state = prev;\n    work->sub_state = 3;",
        "    work->prev_state = prev;\n    work->sub_state = 4;",
    ),
    (
        "wrong_can_open_sub_return",
        "StatusDown_CanOpenSubScreen",
        "        Status_GetMainMenuId() == 3) {\n        return false;\n    }\n    return true;",
        "        Status_GetMainMenuId() == 3) {\n        return false;\n    }\n    return false;",
    ),
    (
        "wrong_party_max_index_offset",
        "StatusDown_GetPartyMaxIndex",
        "    return camp_func_0029f0f4(&work->list_cursor_main) - 1;",
        "    return camp_func_0029f0f4(&work->list_cursor_main);",
    ),
    (
        "wrong_enter_state6_id",
        "StatusDown_EnterState6",
        "    work->state = 6;",
        "    work->state = 7;",
    ),
    (
        "wrong_close_next_state",
        "StatusDown_Close",
        "    work->state = 2;\n    work->prev_state = prev;\n    work->sub_state = 0;",
        "    work->state = 3;\n    work->prev_state = prev;\n    work->sub_state = 0;",
    ),
)


def parse_target_entries() -> list[tuple[int, int, str]]:
    """Return the exact 31 remaining non-leaf non_matching functions in status_down.cpp."""
    leaves_cpp = LEAVES_SOURCE.read_text(encoding="utf-8")
    leaf_addrs = {int(m.group(1), 16) for m in re.finditer(r"DECOMP_FUNC\((0x[0-9a-fA-F]+),", leaves_cpp)}
    rows: list[tuple[int, int, str]] = []
    with (ROOT / "config/functions.csv").open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh):
            if r["src_file"] == "src/ui/status_down.cpp" and r["status"] == "non_matching":
                addr = int(r["address"], 16)
                if addr not in leaf_addrs:
                    rows.append((addr, int(r["size"]), r["name"]))
    rows.sort()
    return rows


def match_batch_symbol(batch: CompiledBatch, short_name: str) -> str:
    needle = f"{len(short_name)}{short_name}"
    matches = [s for s in batch.functions if needle in s]
    if len(matches) != 1:
        raise ValueError(f"expected 1 mangled symbol for {short_name!r}, got {matches}")
    return matches[0]


class StatusDownNonLeafVM:
    def __init__(self, image: bytes, batch: CompiledBatch) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        uc.mem_map(CODE_BASE, MIN_CODE_MAP_END - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(INJECT_ADDR, INJECT_SIZE)
        if batch.text_bytes:
            uc.mem_write(INJECT_ADDR, batch.text_bytes)
        uc.mem_map(RODATA_ADDR, RODATA_SIZE)
        if batch.rodata_bytes:
            uc.mem_write(RODATA_ADDR, batch.rodata_bytes)
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)
        uc.mem_write(GPU_CB_ADDR, BX_LR_ARM)
        for stub_addr in ADDR_TO_STUB:
            uc.mem_write(stub_addr, BX_LR_ARM)
        uc.mem_map(DATA_ADDR, DATA_SIZE)
        uc.mem_map(STACK_ADDR, STACK_SIZE)

        self.uc = uc
        self.writes: dict[int, int] = {}
        self.calls: list[tuple[str, int, int, int, int]] = []
        self.active = False
        self.knobs: dict[str, int] = {}

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active or (STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE):
                return
            for i in range(size):
                self.writes[addr + i] = (value >> (i * 8)) & 0xFF

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = ADDR_TO_STUB.get(addr)
            if name is None:
                return
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            r1 = u.reg_read(A.UC_ARM_REG_R1)
            r2 = u.reg_read(A.UC_ARM_REG_R2)
            r3 = u.reg_read(A.UC_ARM_REG_R3)
            arity = STUB_ARITY.get(name, 4)
            args_list: list[Any] = [r0, r1, r2, r3][:arity]
            if name in CSTR_ARG0_STUBS and arity >= 1 and r0 != 0:
                try:
                    raw = bytes(u.mem_read(r0, 64))
                    args_list[0] = raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")
                except unicorn.UcError:
                    pass
            if name in CSTR_ARG1_STUBS and arity >= 2 and r1 != 0:
                try:
                    raw = bytes(u.mem_read(r1, 64))
                    args_list[1] = raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")
                except unicorn.UcError:
                    pass
            self.calls.append((name, *args_list))
            # Deterministic contract-preserving stub return values.
            if name == "AsdMem_Alloc":
                u.reg_write(A.UC_ARM_REG_R0, ALLOC_ADDR)
            elif name == "AsdTask_CreateCalc":
                u.reg_write(A.UC_ARM_REG_R0, TASK_CALC_ADDR)
            elif name == "AsdTask_CreateDraw":
                u.reg_write(A.UC_ARM_REG_R0, TASK_DRAW_ADDR)
            elif name == "AsdText_CreateDefault":
                u.reg_write(A.UC_ARM_REG_R0, TEXT_HANDLE_ADDR)
            elif name == "engine_func_002b787c":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("text_lines", 2))
            elif name in ("UiLayout_GetNode", "camp_func_002bf6d0"):
                u.reg_write(A.UC_ARM_REG_R0, 0 if self.knobs.get("null_layout") else LAYOUT_NODE_ADDR)
            elif name == "Camp_GetSelectedActorPtr":
                u.reg_write(A.UC_ARM_REG_R0, 0 if self.knobs.get("null_actor") else ACTOR_BUF_ADDR)
            elif name == "Camp_GetSortConfig":
                u.reg_write(A.UC_ARM_REG_R0, SORT_CFG_ADDR)
            elif name == "Msg_GetCommonArchive":
                u.reg_write(A.UC_ARM_REG_R0, MSG_ARCHIVE_ADDR)
            elif name == "Msg_GetEntryFromBundle":
                u.reg_write(A.UC_ARM_REG_R0, MSG_ENTRY_ADDR)
            elif name == "Party_GetDemonWorkPtr":
                u.reg_write(A.UC_ARM_REG_R0, DEMON_WORK_ADDR)
            elif name == "Skill_GetNameString":
                u.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR)
            elif name == "camp_func_002bcff0":
                u.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR)
            elif name == "camp_func_00257744":
                u.reg_write(A.UC_ARM_REG_R0, SKILL_ENTRY_A_ADDR if (r0 & 1) else SKILL_ENTRY_B_ADDR)
            elif name == "camp_func_002b9364":
                u.reg_write(A.UC_ARM_REG_R0, TALK_ENTRY_ADDR)
            elif name in ("func_00257678", "Skill_CalcNormalizedCost"):
                u.reg_write(A.UC_ARM_REG_R0, (r0 & 0xFFFF) + 3)
            elif name in ("UiListCursor_GetRowCount", "camp_func_0029f0f4"):
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("row_count", 6))
            elif name in ("UiListCursor_GetSelectedRow", "camp_func_0029f248"):
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("sel_row", 2))
            elif name == "UiListCursor_GetScrollOffset":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("scroll_off", 1))
            elif name == "UiAnimSprite_GetPosX":
                u.reg_write(A.UC_ARM_REG_R0, 40)
            elif name == "UiAnimSprite_GetPosY":
                u.reg_write(A.UC_ARM_REG_R0, 60)
            elif name == "UiTouch_RegisterRegion":
                u.reg_write(A.UC_ARM_REG_R0, (r1 & 0x7F) + 1)
            elif name == "UiTouch_RegisterRectRegion":
                u.reg_write(A.UC_ARM_REG_R0, 7)
            elif name == "Camp_GetTransitionDir":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("trans_dir", 1))
            elif name in ("Camp_GetSubMenuState", "_ZN4smt42ui22Status_GetSubMenuStateEv"):
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("sub_menu", 1))
            elif name in ("Camp_GetMainMenuId", "_ZN4smt42ui20Status_GetMainMenuIdEv"):
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("main_menu", 0))
            elif name == "Camp_IsActorPlayer":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("is_player", 1))
            elif name == "Camp_CanShowLRPrompts":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("show_lr", 1))
            elif name == "Party_GetDemonLevel":
                u.reg_write(A.UC_ARM_REG_R0, 10 + (r0 & 0x1F))
            elif name == "Party_GetDemonOrderNumber":
                u.reg_write(A.UC_ARM_REG_R0, 2 + (r0 & 0x7))
            elif name == "Party_GetDemonActiveIndex":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("active_idx", 1))
            elif name == "Flag_CheckEventBit":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("flag_bit", 1))
            elif name == "Category_IsUnlocked":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("cat_unlocked", 1))
            elif name == "Category_HasItems":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("cat_has_items", 1))
            elif name == "Category_GetVisibleRowLimit":
                u.reg_write(A.UC_ARM_REG_R0, self.knobs.get("vis_rows", 5))

        self._hw = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        self._hc = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)

    def run(
        self,
        entry: int,
        r0: int,
        r1: int,
        r2: int,
        r3: int,
        case: dict[str, Any],
    ) -> dict[str, Any]:
        uc = self.uc
        seed = case["fb"]
        pattern = bytes(((k * 37 + seed) & 0xFF) for k in range(0x1000))
        uc.mem_write(WORK_ADDR, pattern * 4)
        uc.mem_write(SRC_BUF_ADDR, pattern)
        uc.mem_write(INPUT_A_ADDR, pattern[:0x400])
        uc.mem_write(INPUT_B_ADDR, bytes(((k * 53 + seed + 17) & 0xFF) for k in range(0x400)))

        # Seed structured fields so common paths exercise real branches cleanly.
        if "state" in case:
            uc.mem_write(WORK_ADDR + 0x400, struct.pack("<I", case["state"]))
        if "sub_state" in case:
            uc.mem_write(WORK_ADDR + 0x408, struct.pack("<I", case["sub_state"]))
        if "party_count" in case:
            uc.mem_write(WORK_ADDR + 0x430, struct.pack("<I", case["party_count"]))
        uc.mem_write(G_STATUS_DOWN_WORK, struct.pack("<I", 0 if case.get("null_work") else WORK_ADDR))
        uc.mem_write(G_ASD_GPU_STATE, struct.pack("<I", GPU_STATE_ADDR))
        uc.mem_write(G_CAMP_MESSAGE_BUNDLE, struct.pack("<I", MSG_ARCHIVE_ADDR))

        # Valid GPU state slots with bx lr callback pointer at slot+0x1C.
        uc.mem_write(GPU_STATE_ADDR, b"\x00" * 0x2000)
        for slot_off in range(0, 0x200, 0x20):
            base = GPU_STATE_ADDR + 0x1000 + slot_off
            uc.mem_write(base + 0x1C, struct.pack("<I", GPU_CB_ADDR))

        # Valid layout node & rect.
        uc.mem_write(LAYOUT_RECT_ADDR, struct.pack("<hh", 64, 24))
        uc.mem_write(LAYOUT_NODE_ADDR, b"\x00" * 8 + struct.pack("<hhI", 12, 16, LAYOUT_RECT_ADDR))

        # Valid skill table entries.
        ea = bytearray(0x40)
        struct.pack_into("<h", ea, 0x22, case.get("cost_a", 12))
        struct.pack_into("<H", ea, 0x32, case.get("order_a", 3))
        uc.mem_write(SKILL_ENTRY_A_ADDR, bytes(ea))
        eb = bytearray(0x40)
        struct.pack_into("<h", eb, 0x22, case.get("cost_b", 20))
        struct.pack_into("<H", eb, 0x32, case.get("order_b", 7))
        uc.mem_write(SKILL_ENTRY_B_ADDR, bytes(eb))

        # Valid actor, sort cfg, string, demon work.
        uc.mem_write(ACTOR_BUF_ADDR, struct.pack("<HH", case.get("actor_id", 1), 0))
        uc.mem_write(SORT_CFG_ADDR, bytes([case.get("sort_mode", 0), case.get("sort_dir", 0), 0, 0]))
        uc.mem_write(STR_BUF_ADDR, b"SkillName\x00")
        uc.mem_write(DEMON_WORK_ADDR, pattern[:0x200])
        uc.mem_write(TALK_ENTRY_ADDR, pattern[:0x100])
        uc.mem_write(MSG_ARCHIVE_ADDR, b"\x00" * 0x100)
        uc.mem_write(MSG_ENTRY_ADDR, b"HelpText\x00")

        self.knobs = dict(case.get("knobs", {}))
        self.writes = {}
        self.calls = []

        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_R0, r0 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R1, r1 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R2, r2 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R3, r3 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

        self.active = True
        err: str | None = None
        try:
            uc.emu_start(entry, RETURN_ADDR, count=50000)
        except unicorn.UcError as exc:
            err = f"{type(exc).__name__}: {exc}"
        finally:
            self.active = False

        abi_mismatches: list[str] = []
        if uc.reg_read(A.UC_ARM_REG_SP) != SP_INIT:
            abi_mismatches.append("sp")
        for idx, (reg, sent) in enumerate(zip(CALLEE_REGS, CALLEE_SENTINELS)):
            if uc.reg_read(reg) != sent:
                abi_mismatches.append(f"r{idx + 4}")
        for idx, (reg, sent) in enumerate(zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS)):
            if uc.reg_read(reg) != sent:
                abi_mismatches.append(f"d{idx + 8}")
        pc = uc.reg_read(A.UC_ARM_REG_PC)
        if err is None and pc != RETURN_ADDR:
            abi_mismatches.append(f"pc=0x{pc:08x}")

        return {
            "r0": uc.reg_read(A.UC_ARM_REG_R0),
            "r1": uc.reg_read(A.UC_ARM_REG_R1),
            "pc": pc,
            "abi_ok": len(abi_mismatches) == 0,
            "abi_mismatches": abi_mismatches,
            "writes": self.writes,
            "calls": self.calls,
            "error": err,
        }


def make_cases(short_name: str, rng: random.Random) -> list[dict[str, Any]]:
    """Build targeted, boundary, and randomized cases for a StatusDown_* function."""
    cases: list[dict[str, Any]] = []
    if "SortBy" in short_name:
        for i in range(4):
            cases.append({
                "label": f"cmp_{i}",
                "r0": INPUT_A_ADDR,
                "r1": INPUT_B_ADDR,
                "r2": 0,
                "r3": 0,
                "fb": (i * 29 + rng.randint(1, 200)) & 0xFF,
                "cost_a": [5, 20, 12, 0][i],
                "cost_b": [15, 10, 12, 1][i],
                "order_a": [1, 9, 4, 2][i],
                "order_b": [3, 2, 4, 2][i],
            })
        return cases
    if short_name == "StatusDown_SetPartyPrompt":
        for i in range(4):
            cases.append({
                "label": f"prompt_{i}",
                "r0": INPUT_A_ADDR,
                "r1": 0,
                "r2": 0,
                "r3": 0,
                "fb": 10 + i * 31,
                "null_work": False,
            })
        return cases
    if short_name in ("StatusDown_SetPartySlots", "StatusDown_UpdatePartySlotsAndDiff"):
        for cnt in (0, 1, 4, 8, 9, -1):
            cases.append({
                "label": f"cnt_{cnt}",
                "r0": INPUT_A_ADDR,
                "r1": cnt & 0xFFFFFFFF,
                "r2": 0,
                "r3": 0,
                "fb": (cnt * 19 + 41) & 0xFF,
            })
        return cases
    if short_name in ("StatusDown_PopulateSkillList", "StatusDown_PopulateItemList"):
        for i in range(3):
            cases.append({
                "label": f"pop_{i}",
                "r0": INPUT_A_ADDR,
                "r1": 0,
                "r2": 0,
                "r3": 0,
                "fb": 5 + i * 67,
            })
        return cases
    if short_name in ("StatusDown_SetDisplayMode", "StatusDown_UpdateHelpMessage"):
        for m in (0, 1, 2, 5):
            cases.append({
                "label": f"mode_{m}",
                "r0": m,
                "r1": 0,
                "r2": 0,
                "r3": 0,
                "fb": (m * 23 + 11) & 0xFF,
                "knobs": {"text_lines": 1 + (m % 3)},
            })
        return cases
    if short_name == "StatusDown_OpenCategorySelect":
        for i, (a0, a1) in enumerate(((0, 0), (1, 1), (3, 0))):
            cases.append({
                "label": f"cat_{i}",
                "r0": a0,
                "r1": a1,
                "r2": 0,
                "r3": 0,
                "fb": 17 + i * 43,
                "knobs": {"cat_unlocked": i % 2, "cat_has_items": 1},
            })
        return cases
    if short_name in ("StatusDown_DrawPartySlotRow", "StatusDown_DrawLRPrompts", "StatusDown_DrawSkillList"):
        for i in range(2):
            cases.append({
                "label": f"draw_{i}",
                "r0": i * 8,
                "r1": i * 4,
                "r2": i,
                "r3": 1,
                "fb": 33 + i * 71,
                "knobs": {"show_lr": i, "row_count": 4, "sel_row": i, "scroll_off": 0},
            })
        return cases
    if short_name == "StatusDown_SelectLastPartySlotAndEnterState11":
        for i in range(2):
            cases.append({
                "label": f"sel_{i}",
                "r0": i,
                "r1": i + 1,
                "r2": 0,
                "r3": 0,
                "fb": 21 + i * 53,
            })
        return cases
    if short_name == "StatusDown_SortItemList":
        for mode in (0, 1, 2, 3):
            cases.append({
                "label": f"sort_{mode}",
                "r0": 0,
                "r1": 0,
                "r2": 0,
                "r3": 0,
                "fb": 9 + mode * 37,
                "knobs": {"sort_mode": mode, "sort_dir": mode % 2},
            })
        return cases

    # General 0-arg state / lifecycle / query functions
    for i, (st, null_w, sel_row) in enumerate(((0, False, 0), (1, False, 2), (6, False, 5), (0, True, 0))):
        if null_w and short_name in (
            "StatusDown_Init",
            "StatusDown_Destroy",
            "StatusDown_Close",
            "StatusDown_SetupTouchRegions",
            "StatusDown_OpenDefaultView",
            "StatusDown_EnterState6",
        ):
            continue
        cases.append({
            "label": f"state_{st}_{i}",
            "r0": i,
            "r1": 0,
            "r2": 0,
            "r3": 0,
            "fb": (rng.randint(0, 255) + i * 17) & 0xFF,
            "state": st,
            "party_count": 3 if i < 2 else 0,
            "null_work": null_w,
            "knobs": {"row_count": 6, "sel_row": sel_row, "active_idx": i % 2},
        })
    return cases


def run_negative_controls(
    image: bytes,
    passed_map: dict[str, tuple[int, int, str, list[dict[str, Any]]]],
    base_src: str,
) -> list[dict[str, Any]]:
    results: list[dict[str, Any]] = []
    for ctrl_name, func_name, old_snip, new_snip in NEGATIVE_CONTROLS:
        entry = passed_map.get(func_name)
        if entry is None:
            continue
        orig_addr, _sz, mangled, cases = entry
        if base_src.count(old_snip) != 1:
            results.append({"name": ctrl_name, "target": func_name, "caught": False, "reason": "anchor_not_unique"})
            continue
        mut_src = base_src.replace(old_snip, new_snip, 1)
        with tempfile.TemporaryDirectory() as tmp:
            mut_path = Path(tmp) / f"{ctrl_name}.cpp"
            mut_path.write_text(mut_src, encoding="utf-8")
            mut_batch = compile_batch_tu(mut_path, stub_symbols=STUB_SYMBOLS)
        mut_entry = mut_batch.entry_addr(mangled)
        vm = StatusDownNonLeafVM(image, mut_batch)
        check_r0 = func_name in NON_VOID_TARGETS
        caught = False
        detail = ""
        for case in cases:
            o = vm.run(orig_addr, case["r0"], case["r1"], case["r2"], case["r3"], case)
            c = vm.run(mut_entry, case["r0"], case["r1"], case["r2"], case["r3"], case)
            if c["error"] or not c["abi_ok"] or (check_r0 and o["r0"] != c["r0"]) or o["writes"] != c["writes"] or o["calls"] != c["calls"]:
                caught = True
                detail = f"case={case['label']}"
                break
        results.append({"name": ctrl_name, "target": func_name, "caught": caught, "detail": detail})
    return results


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Tier 1 Batch O StatusDown non-leaf differential runner")
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--overwrite", action="store_true")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--limit", type=int, default=0)
    args = parser.parse_args(argv)

    if args.output.exists() and not args.overwrite:
        raise FileExistsError(f"Output directory exists (use --overwrite): {args.output}")
    args.output.mkdir(parents=True, exist_ok=True)

    image = load_pinned_image(args.image)
    if hashlib.sha256(image).hexdigest() != REFERENCE_SHA256:
        raise ValueError("pinned code.bin SHA-256 mismatch")
    targets = parse_target_entries()
    if args.limit > 0:
        targets = targets[: args.limit]

    batch = compile_batch_tu(SOURCE, stub_symbols=STUB_SYMBOLS)
    rng = random.Random(args.seed)
    base_src = SOURCE.read_text(encoding="utf-8")

    passed: list[dict[str, Any]] = []
    deferred: list[dict[str, Any]] = []
    passed_map: dict[str, tuple[int, int, str, list[dict[str, Any]]]] = {}

    for orig_addr, orig_size, short_name in targets:
        mangled = match_batch_symbol(batch, short_name)
        cand_entry = batch.entry_addr(mangled)
        cand_size = batch.func_size(mangled)
        cases = make_cases(short_name, rng)
        check_r0 = short_name in NON_VOID_TARGETS

        vm = StatusDownNonLeafVM(image, batch)
        fail_reason: str | None = None
        fail_detail = ""
        for case in cases:
            o = vm.run(orig_addr, case["r0"], case["r1"], case["r2"], case["r3"], case)
            c = vm.run(cand_entry, case["r0"], case["r1"], case["r2"], case["r3"], case)
            if o["error"] is not None:
                fail_reason = "orig_emu_error"
                fail_detail = f"{case['label']}: {o['error']}"
                break
            if c["error"] is not None:
                fail_reason = "cand_emu_error"
                fail_detail = f"{case['label']}: {c['error']}"
                break
            if not o["abi_ok"] or not c["abi_ok"]:
                fail_reason = "abi_mismatch"
                fail_detail = f"{case['label']}: orig={o['abi_mismatches']} cand={c['abi_mismatches']}"
                break
            if check_r0 and o["r0"] != c["r0"]:
                fail_reason = "return_value_diff"
                fail_detail = f"{case['label']}: orig=0x{o['r0']:08x} cand=0x{c['r0']:08x}"
                break
            if o["writes"] != c["writes"]:
                diff_addrs = sorted(set(o["writes"]) ^ set(c["writes"]) | {a for a in set(o["writes"]) & set(c["writes"]) if o["writes"][a] != c["writes"][a]})
                first = diff_addrs[0]
                fail_reason = "mem_write_diff"
                fail_detail = f"{case['label']}: {len(diff_addrs)} bytes differ (first 0x{first:08x})"
                break
            if o["calls"] != c["calls"]:
                fail_reason = "stub_trace_diff"
                fail_detail = f"{case['label']}: orig_calls={len(o['calls'])} cand_calls={len(c['calls'])}"
                break

        rec = {
            "address": f"0x{orig_addr:08x}",
            "name": short_name,
            "mangled": mangled,
            "orig_size": orig_size,
            "cand_size": cand_size,
            "cases": len(cases),
        }
        if fail_reason is None:
            passed.append(rec)
            passed_map[short_name] = (orig_addr, orig_size, mangled, cases)
        else:
            rec["reason"] = fail_reason
            rec["detail"] = fail_detail
            deferred.append(rec)

    controls = run_negative_controls(image, passed_map, base_src)
    report = {
        "batch": "h18-tier1-status-down-nonleaf",
        "reference_sha256": REFERENCE_SHA256,
        "source_sha256": batch.source_sha256,
        "object_sha256": batch.object_sha256,
        "seed": args.seed,
        "total_targets": len(targets),
        "passed_count": len(passed),
        "deferred_count": len(deferred),
        "passed_orig_bytes": sum(r["orig_size"] for r in passed),
        "passed_cand_bytes": sum(r["cand_size"] for r in passed),
        "negative_controls": controls,
        "negative_controls_caught": sum(1 for c in controls if c.get("caught")),
        "passed": passed,
        "deferred": deferred,
    }
    report_path = args.output / "report.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({
        "total": len(targets),
        "passed": len(passed),
        "deferred": len(deferred),
        "passed_orig_bytes": report["passed_orig_bytes"],
        "passed_cand_bytes": report["passed_cand_bytes"],
        "controls_caught": f"{report['negative_controls_caught']}/{len(controls)}",
        "report": str(report_path),
    }, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
