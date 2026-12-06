#include "types.h"
#include "camp/unite_extras.h"

using smt4::camp::BibleLegionDrawManager;
using smt4::camp::BibleLegionDrawWork;

extern "C" {
extern BibleLegionDrawManager g_BibleLegionDrawManager;
void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
u32 Random_Range(u32 range_plus_one);
void AsdMem_Zero(void* ptr, u32 size);
void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                         void (*calc_cb)(void*), u32 a5, u32 a6);
void UiSpriteGroup_Init(void* group);
void UiSpriteGroup_BindTable(void* group, u32 a1, u32 a2, u32 a3,
                             u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                             u32 a9, u32 a10);
void camp_func_002bdb2c(void* sprite, u32 a1, u32 a2, void* a3, f32 scale, u32 a4);
void battle_func_002af854(void* sprite, u32 a1, u32 a2);
}

extern "C" void h18_003ad300_candidate(void) {
    BibleLegionDrawManager* mgr = &g_BibleLegionDrawManager;
    if (mgr->draw_ref_count > 0) {
        mgr->draw_ref_count = static_cast<s8>(static_cast<u8>(mgr->draw_ref_count) + 1);
        return;
    }

    BibleLegionDrawWork* work = mgr->work;
    if (work == nullptr) {
        work = static_cast<BibleLegionDrawWork*>(AsdMem_Alloc(0x100, 0x100, 0, 0x474, 1));
        mgr->work = work;

        work->field_004 = 0;
        work->field_008 = static_cast<s16>(-1);
        work->field_00c = 0;
        work->field_010 = static_cast<s16>(-1);
        work->field_014 = 0;
        work->field_018 = static_cast<s16>(-1);
        work->field_01c = 0;
        work->field_01d = 0;
        work->field_01f = 0;
        work->field_01e = 0;
        work->field_270 = 0;
        work->field_272 = 0;
        work->field_274 = 0.0f;
        work->field_27c = 1.0f;
        work->field_284 = 0;
        work->field_288 = static_cast<u16>(Random_Range(0xC8) + 0x64);
        work->field_278 = 0.0f;
        work->field_280 = -3.0f;
        work->field_286 = 0;
        work->field_28a = static_cast<u16>(Random_Range(0xC8) + 0x64);
        work->field_28c = 0;
        work->field_28d = 0;
        AsdMem_Zero(work->block_290, 0x1E0);
        work->field_470 = 0;
    }

    work->calc_task = AsdTask_CreateCalc(
        "LegionDrawUp CALC", 2, 0, 0,
        reinterpret_cast<void (*)(void*)>(0x003AC6A0u), 0, 0);
    UiSpriteGroup_Init(work->text_block);
    UiSpriteGroup_BindTable(
        work->text_block, 0x00402414u, 0x24, 0x00402438u, 0x18,
        0, 0, 0, 0, 0x00402450u, 0x70);

    u8* base = reinterpret_cast<u8*>(work);
    for (u32 i = 0; i < 2; ++i) {
        u8* node = base + i * 0x8C;
        camp_func_002bdb2c(node + 0x40, 0x23, 0, work->text_block, 1.0f, 0x15);
        battle_func_002af854(node + 0x40, 0, 0);
        camp_func_002bdb2c(node + 0x158, 0x23, 0, work->text_block, 1.0f, 0x15);
        battle_func_002af854(node + 0x158, 1, 0);
    }

    mgr->draw_ref_count = static_cast<s8>(static_cast<u8>(mgr->draw_ref_count) + 1);
}
