#include "camp/camp_cec.h"
#include "engine/asd_symbols.h"

namespace smt4::camp {

extern "C" {
    void  AsdWork_Zero(void* ptr, u32 size);                                // 0x002C3B48 (called via 0x002C3B44)
    void  ScriptVm_LoadTable(const char* name, void* out, u32 value);       // 0x00297704
    void* AsdText_CreateDefault(u32 arg0);                                  // 0x002BDA1C
    void  AsdText_SetAlpha(void* text_handle, u32 alpha);                   // 0x002BDA10
    void  AsdText_SetColorAndScale(void* text_handle, u32 a1, u32 rgba,
                                   f32 scale);                              // 0x002BDA00
    void  Sound_PlaySE(s32 se_id);                                          // 0x002B8B78

    void* CampCec_GetPanelBase();                                           // 0x0024ABFC
    void* CampCec_GetMenuRoot();                                            // 0x0025487C
    void* CampCec_GetFieldMenu();                                           // 0x002B66EC
    void  CampCecFieldMenu_Init(void* menu, void* source);                  // 0x0026F084
    void  CampCecFieldMenu_Reset(void* menu);                               // 0x0026F018

    void* CampCecDraw_CreateTextBlock();                                    // 0x00309DB8
    void* CampCecDraw_CreateListBlock();                                    // 0x0031B9AC
    void  CampCecDraw_SetTextRow(void* block, const CecMessageRow* row);    // 0x0026F174
    void  CampCecDraw_SetEntryText(void* block, const CecMessageRow* row,
                                   u32 msg);                                // 0x0026F474

    void* CampCec_GetSaveHeader();                                          // 0x002A8A08
    u8*   CampCec_GetSaveEntry(u32 index);                                  // 0x002A89E4
    u32   CampCec_EntryTestFlag(const u8* entry, u32 bit);                  // 0x0029EE4C
}

namespace {

__attribute__((always_inline)) inline void run_camp_cec_edit_init(
    u8 arg, bool mutate_arg, bool mutate_skip_flag1) {
    CecEditWork* work = g_CecEditWork;
    if (work == nullptr) {
        work = static_cast<CecEditWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(CecEditWork), 1));
        g_CecEditWork = work;
    }
    AsdMem_Zero(work, sizeof(CecEditWork));

    work->calc_task = AsdTask_CreateCalc("CampCecEdit Calc", 1, 0, 0,
                                         CampCecEdit_Calc, 0, 0);
    void* parent = work->calc_task;

    AsdTask_CreateDraw("CampCecEdit DrawUpLeft_b", 0x65, 0, 0,
                       CampCecEdit_DrawBase, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpRight_b", 0xCC, 0, 0,
                       CampCecEdit_DrawBase, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpLeft", 0x7D, 0, 0,
                       CampCecEdit_DrawUp, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpRight", 0xDB, 0, 0,
                       CampCecEdit_DrawUp, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawDown", 0xE6, 0, 0,
                       CampCecEdit_DrawDown, 0, 0, parent);

    work->field_100 = -1;
    work->field_104 = 0;
    work->field_108 = -1;
    work->field_10c = 0;
    work->field_110 = -1;
    work->field_114 = -1;
    work->field_118 = 0;
    work->flag_128 = 1;
    work->arg_129 = mutate_arg ? static_cast<u8>(arg ^ 1U) : arg;
    work->field_12a = 0;
    work->field_12c = 0;
    work->field_134 = 0;
    work->field_138 = 0x10;
    work->field_13c = 0;
    work->flag_141 = 0;
    work->field_144 = -0x38;
    work->field_148 = 0;
    work->field_150 = 0;
    work->field_154 = 0;
    work->field_158 = 0;
    work->field_15c = -1;

    work->handlers[0] = 0x002E16D0;
    work->handlers[1] = 0x00220C5C;
    work->handlers[2] = 0x002D6CD8;
    work->handlers[3] = 0x002FC864;
    work->handlers[4] = 0x002FC728;
    work->handlers[5] = 0x002EC4BC;
    work->handlers[6] = 0x00317428;
    work->handlers[7] = 0x00321CE0;
    work->handlers[8] = 0x00220C3C;

    work->field_d8 = 0;
    work->field_dc = 1;
    work->field_e0 = 2;
    work->field_e4 = 9;
    work->field_e8 = 4;
    work->field_ec = 5;
    work->field_f0 = 6;
    work->field_f4 = 7;
    work->field_f8 = 8;
    work->field_fc = 3;

    work->panel_base = CampCec_GetPanelBase();
    work->menu_root = CampCec_GetMenuRoot();
    work->text_block = CampCecDraw_CreateTextBlock();
    CampCecDraw_SetTextRow(work->text_block,
                           static_cast<const CecMessageRow*>(work->menu_root));
    work->list_block = CampCecDraw_CreateListBlock();
    CampCecDraw_SetEntryText(work->list_block,
                             static_cast<const CecMessageRow*>(work->menu_root),
                             work->one_msg_mbm);

    ScriptVm_LoadTable("camp/CecEdit_scr.bf", &work->script_bf, 0);
    ScriptVm_LoadTable("camp/CecEdit_msg.mbm", &work->msg_mbm, 0);
    ScriptVm_LoadTable("camp/CecEdit_one_msg.mbm", &work->one_msg_mbm, 0);

    work->text_handle = AsdText_CreateDefault(0);
    AsdText_SetAlpha(work->text_handle, 0xFF);
    AsdText_SetColorAndScale(work->text_handle, 0, 0x646464FF, 0.0f);
    Sound_PlaySE(0xB1);

    for (s32 i = 0; i < 3; ++i) {
        CecRowView& row = work->rows[i];
        AsdWork_Zero(&row, sizeof(row));
        row.field_04 = 0x14A;
    }

    for (s32 i = 0; i < 2; ++i) {
        CecRowView& row = work->grid[i];
        AsdWork_Zero(&row, sizeof(row));
    }

    AsdWork_Zero(&work->single, sizeof(work->single));
    work->single.field_04 = 0x14A;

    void* field_menu = CampCec_GetFieldMenu();
    CampCecFieldMenu_Init(CampCec_GetPanelBase(), field_menu);
    CampCecFieldMenu_Reset(CampCec_GetPanelBase());
    const u8* save_header = static_cast<const u8*>(CampCec_GetSaveHeader());

    work->available_count = 0;
    for (s32 i = 0; i < 0x18; ++i) {
        const s8 source = reinterpret_cast<const s8*>(save_header)[0x90F0 + i];
        if (source < 0) {
            continue;
        }

        if (CampCec_EntryTestFlag(CampCec_GetSaveEntry(static_cast<u32>(source)), 0xA) != 0) {
            continue;
        }
        if (!mutate_skip_flag1 &&
            CampCec_EntryTestFlag(CampCec_GetSaveEntry(static_cast<u32>(source)), 1) != 0) {
            continue;
        }
        ++work->available_count;
    }
}

} // namespace

} // namespace smt4::camp

extern "C" {

void h18_002d678c_candidate(u8 arg) {
    smt4::camp::run_camp_cec_edit_init(arg, false, false);
}

void h18_002d678c_mutant_wrong_arg(u8 arg) {
    smt4::camp::run_camp_cec_edit_init(arg, true, false);
}

void h18_002d678c_mutant_skip_flag1(u8 arg) {
    smt4::camp::run_camp_cec_edit_init(arg, false, true);
}

} // extern "C"
