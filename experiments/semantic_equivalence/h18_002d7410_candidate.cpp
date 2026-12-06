#include "camp/camp_cec.h"

namespace {

using smt4::camp::CecMessageRow;
using smt4::camp::CecRowView;
using smt4::camp::CecViewWork;

using FnAsdMemAlloc = void* (*)(u32 align, u32 heap, u32 flags, u32 size, u32 count);
using FnAsdMemZero = void (*)(void* dst, u32 size);
using FnAsdTaskCreateCalc = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6);
using FnAsdTaskCreateDraw = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6, void* parent);
using FnCampCecMessageGetRow = CecMessageRow* (*)(u32 idx);
using FnScriptVmLoadTable = void (*)(const char* path, u32* out_handle, u32 flags);
using FnCampCecGetPanelBase = void* (*)();
using FnCampCecDrawCreateTextBlock = void* (*)();
using FnCampCecDrawCreateListBlock = void* (*)();
using FnCampCecDrawSetTextRow = void (*)(void* text_block, const CecMessageRow* row);
using FnCampCecDrawSetEntryText = void (*)(void* list_block, const CecMessageRow* row, u32 mbm_handle);
using FnCampCecRowApplyTemplate = void (*)(CecMessageRow* row, u8* out_template);
using FnCampCecDrawCreateSprite = s32 (*)(void* panel_base);
using FnCampCecFieldMenuInit = void (*)(void* panel_base, const u8* row_template);
using FnCampCecFieldMenuReset = void (*)(void* panel_base);
using FnCampCecDrawFinishSprite = void (*)(void* panel_base, u32 arg1);
using FnAsdWorkZero = void (*)(void* dst, u32 size);
using FnSoundPlaySE = void (*)(u32 se_id);

constexpr u32 kGlobalCecViewWorkAddr = 0x0043DB10u;

constexpr u32 kAsdMemAllocAddr = 0x002C4B84u;
constexpr u32 kAsdMemZeroAddr = 0x002C4B30u;
constexpr u32 kAsdTaskCreateCalcAddr = 0x002C5978u;
constexpr u32 kAsdTaskCreateDrawAddr = 0x002C4C00u;
constexpr u32 kCampCecMessageGetRowAddr = 0x0026F25Cu;
constexpr u32 kScriptVmLoadTableAddr = 0x00297704u;
constexpr u32 kCampCecGetPanelBaseAddr = 0x0024ABFCu;
constexpr u32 kCampCecDrawCreateTextBlockAddr = 0x00309DB8u;
constexpr u32 kCampCecDrawCreateListBlockAddr = 0x0031B9ACu;
constexpr u32 kCampCecDrawSetTextRowAddr = 0x0026F174u;
constexpr u32 kCampCecDrawSetEntryTextAddr = 0x0026F474u;
constexpr u32 kCampCecRowApplyTemplateAddr = 0x0030A818u;
constexpr u32 kCampCecDrawCreateSpriteAddr = 0x0026F9F4u;
constexpr u32 kCampCecFieldMenuInitAddr = 0x0026F084u;
constexpr u32 kCampCecFieldMenuResetAddr = 0x0026F018u;
constexpr u32 kCampCecDrawFinishSpriteAddr = 0x0026FA70u;
constexpr u32 kAsdWorkZeroAddr = 0x002C3B44u;
constexpr u32 kSoundPlaySEAddr = 0x002B8B78u;

constexpr u32 kCampCecViewCalcAddr = 0x001C0F14u;
constexpr u32 kCampCecViewDrawBaseAddr = 0x001EC8C0u;
constexpr u32 kCampCecViewDrawUpAddr = 0x001C0EB0u;
constexpr u32 kCampCecViewDrawDownAddr = 0x00211484u;

} // namespace

extern "C" void h18_002d7410_candidate(void) {
    auto** const g_work = reinterpret_cast<CecViewWork**>(kGlobalCecViewWorkAddr);
    const auto asd_mem_alloc = reinterpret_cast<FnAsdMemAlloc>(kAsdMemAllocAddr);
    const auto asd_mem_zero = reinterpret_cast<FnAsdMemZero>(kAsdMemZeroAddr);
    const auto create_calc = reinterpret_cast<FnAsdTaskCreateCalc>(kAsdTaskCreateCalcAddr);
    const auto create_draw = reinterpret_cast<FnAsdTaskCreateDraw>(kAsdTaskCreateDrawAddr);
    const auto get_row = reinterpret_cast<FnCampCecMessageGetRow>(kCampCecMessageGetRowAddr);
    const auto load_table = reinterpret_cast<FnScriptVmLoadTable>(kScriptVmLoadTableAddr);
    const auto get_panel_base = reinterpret_cast<FnCampCecGetPanelBase>(kCampCecGetPanelBaseAddr);
    const auto create_text_block = reinterpret_cast<FnCampCecDrawCreateTextBlock>(kCampCecDrawCreateTextBlockAddr);
    const auto create_list_block = reinterpret_cast<FnCampCecDrawCreateListBlock>(kCampCecDrawCreateListBlockAddr);
    const auto set_text_row = reinterpret_cast<FnCampCecDrawSetTextRow>(kCampCecDrawSetTextRowAddr);
    const auto set_entry_text = reinterpret_cast<FnCampCecDrawSetEntryText>(kCampCecDrawSetEntryTextAddr);
    const auto apply_template = reinterpret_cast<FnCampCecRowApplyTemplate>(kCampCecRowApplyTemplateAddr);
    const auto create_sprite = reinterpret_cast<FnCampCecDrawCreateSprite>(kCampCecDrawCreateSpriteAddr);
    const auto field_menu_init = reinterpret_cast<FnCampCecFieldMenuInit>(kCampCecFieldMenuInitAddr);
    const auto field_menu_reset = reinterpret_cast<FnCampCecFieldMenuReset>(kCampCecFieldMenuResetAddr);
    const auto finish_sprite = reinterpret_cast<FnCampCecDrawFinishSprite>(kCampCecDrawFinishSpriteAddr);
    const auto asd_work_zero = reinterpret_cast<FnAsdWorkZero>(kAsdWorkZeroAddr);
    const auto play_se = reinterpret_cast<FnSoundPlaySE>(kSoundPlaySEAddr);

    CecViewWork* work = *g_work;
    if (work == nullptr) {
#ifdef MUTANT_WRONG_ALLOC_SIZE
        work = static_cast<CecViewWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, 0x168u, 1u));
#else
        work = static_cast<CecViewWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, sizeof(CecViewWork), 1u));
#endif
        *g_work = work;
    }
#ifdef MUTANT_WRONG_ALLOC_SIZE
    asd_mem_zero(work, 0x168u);
#else
    asd_mem_zero(work, sizeof(CecViewWork));
#endif

    work->calc_task = create_calc(
        "CampCecView Calc",
        1u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewCalcAddr),
        0u,
        0u
    );
    create_draw(
        "CampCecView DrawUpLeft_b",
        0x65u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewDrawBaseAddr),
        0u,
        0u,
        work->calc_task
    );
    create_draw(
        "CampCecView DrawUpRight_b",
        0xCCu,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewDrawBaseAddr),
        0u,
        0u,
        work->calc_task
    );
    create_draw(
        "CampCecView DrawUpLeft",
        0x81u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );
    create_draw(
        "CampCecView DrawUpRight",
        0xDFu,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );
    create_draw(
        "CampCecView DrawDown",
        0xE6u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecViewDrawDownAddr),
        0u,
        0u,
        work->calc_task
    );

    work->field_13c = 0;
    work->field_140 = 0u;
    work->field_144 = 0u;
    work->visible_count = 0u;
    work->field_150 = 0u;
    work->flag_164 = 0u;
    work->flag_165 = 0u;
    work->field_168 = 0u;

    for (s32 i = 0; i < 0xC; ++i) {
        const CecMessageRow* row = get_row(static_cast<u32>(i));
#ifdef MUTANT_SKIP_VISIBLE_COUNT
        (void)row;
#else
        if (row->field_48 != 0u) {
            ++work->visible_count;
        }
#endif
    }

    load_table("camp/CecEdit_one_msg.mbm", &work->one_msg_mbm, 0u);
    work->panel_base = get_panel_base();
    work->current_row = get_row(static_cast<u32>(work->field_13c));

    for (s32 i = 0; i < 3; ++i) {
        work->text_blocks[i] = create_text_block();
    }
    work->list_block = create_list_block();

    for (s32 i = 0; i < 3; ++i) {
        const CecMessageRow* row = get_row(work->field_140 + static_cast<u32>(i));
        if (row->field_48 != 0u) {
            set_text_row(work->text_blocks[i], row);
        }
    }

    work->current_row = get_row(static_cast<u32>(work->field_13c));
    set_entry_text(
        work->list_block,
        static_cast<const CecMessageRow*>(work->current_row),
        work->one_msg_mbm
    );

    u8 row_template[0x8C];
    apply_template(static_cast<CecMessageRow*>(work->current_row), row_template);
    if (create_sprite(work->panel_base) != 0) {
        field_menu_init(work->panel_base, row_template);
        field_menu_reset(work->panel_base);
        finish_sprite(work->panel_base, 0u);
        work->field_14c = static_cast<u32>(work->field_13c);
    }

    for (s32 i = 0; i < 2; ++i) {
        asd_work_zero(&work->grid_a[i], sizeof(CecRowView));
    }
    for (s32 i = 0; i < 5; ++i) {
        CecRowView& row = work->grid_b[i];
        asd_work_zero(&row, sizeof(row));
#ifdef MUTANT_WRONG_GRID_B_DEFAULT
        row.field_04 = 0x149u;
#else
        row.field_04 = 0x14Au;
#endif
    }

#ifdef MUTANT_WRONG_SE_ID
    play_se(0xB1u);
#else
    play_se(0xB2u);
#endif
}
