#include "types.h"

extern "C" {
extern u8* g_CampWork;
extern u8 g_camp_state_00493784[];
extern u8 g_camp_config_0049f91c[];
extern const u8 g_camp_layout_00402698[];
extern const u8 g_camp_layout_00402704[];
extern const u8 g_camp_layout_00402734[];

u8* engine_func_002c4b84(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
void engine_func_002c4b30(void* dst, u32 size);
void camp_func_003eb280(void* global_state);
void CommonBg_func_00289b4c(void);
u32 engine_func_002c5978(const char* name, u32 prio, u32 a2, u32 a3,
                         void (*cb)(void), u32 a5, u32 a6);
u32 camp_func_002c4c00(const char* name, u32 prio, u32 a2, u32 a3,
                       void (*cb)(void), u32 a5, u32 a6, u32 parent);
void Camp_SubModeProcess(void);
void ui_func_0018b1a4(void);
void ui_func_001a001c(void);

void camp_func_002976a4(void);
void ButtonHelp_Init(void);
void camp_func_002d65fc(u32 arg0);

void camp_func_002c3344(void* group);
void camp_func_002c32f8(void* group, const void* t0, u32 s0, const void* t1,
                        u32 s1, u32 a5, u32 a6, u32 a7, u32 a8,
                        const void* t2, u32 s2);
void camp_func_002bdb2c(void* slot, u32 type, u32 id, void* group, u32 arg4,
                        f32 scale);
void camp_func_002bdac0(void* slot, u32 anim_id, u32 sub_id);
void camp_func_002bf030(void* slot, u32 mode);

void camp_func_00298d74(void);
void camp_func_002c4450(void* list, u32 a1, s32 a2);
void* camp_func_002a8a08(void);
void camp_func_0026a62c(u32 arg0);
void camp_func_00262f6c(void);
u32 camp_func_00262edc(u16 id);
u32 camp_func_002890d0(u32 id);
u32 camp_func_0026ace0(void);
void camp_func_0029fae8(void* panel, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
void camp_func_002831f0(u32 arg0);
void engine_func_0029a03c(u32 arg0);
void PartyPanel_DrawAndCalc(u32 flag);
void Camp_Calc(u32 mode, s32 param1, s32 param2);
}

static __attribute__((always_inline)) inline void camp_init_body(bool skip_zeroing, bool wrong_flag_byte) {
    constexpr u32 kCampWorkSize = 0x25C4;
    u8* work = g_CampWork;
    if (work == nullptr) {
        work = engine_func_002c4b84(0x100, 0x100, 0, kCampWorkSize, 1);
        g_CampWork = work;
    }
    if (!skip_zeroing) {
        engine_func_002c4b30(work, kCampWorkSize);
    }

    camp_func_003eb280(g_camp_state_00493784);
    CommonBg_func_00289b4c();

    u32 calc_task = engine_func_002c5978("TMD CALC", 2, 0, 0, Camp_SubModeProcess, 0, 0);
    *reinterpret_cast<u32*>(work + 0x00) = calc_task;

    camp_func_002c4c00("Camp DrawUpLeft", 0x7A, 0, 0, ui_func_0018b1a4, 0, 0, *reinterpret_cast<u32*>(work + 0x00));
    camp_func_002c4c00("Camp DrawUpRight", 0xD8, 0, 0, ui_func_0018b1a4, 0, 0, *reinterpret_cast<u32*>(work + 0x00));
    u32 draw_task = camp_func_002c4c00("TMD DDRAW", 0xE7, 0, 0, ui_func_001a001c, 0, 0, *reinterpret_cast<u32*>(work + 0x00));
    *reinterpret_cast<u32*>(work + 0x08) = draw_task;

    work = g_CampWork;
    work[0xAC] = 0;
    work[0xAD] = wrong_flag_byte ? 2 : 3;
    g_camp_state_00493784[0x0A] = 0;
    g_camp_config_0049f91c[0x34] = 0;

    camp_func_002976a4();
    ButtonHelp_Init();
    camp_func_002d65fc(0);

    void* sprite_group = work + 0x628;
    camp_func_002c3344(sprite_group);
    camp_func_002c32f8(
        sprite_group,
        g_camp_layout_00402698,
        0x6C,
        g_camp_layout_00402704,
        0x30,
        0,
        0,
        0,
        0,
        g_camp_layout_00402734,
        0x150
    );

    camp_func_002bdb2c(work + 0x648, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bdac0(work + 0x648, 1, 0);

    camp_func_002bdb2c(work + 0x6D4, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bdac0(work + 0x6D4, 1, 0);

    camp_func_002bdb2c(work + 0x760, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bdac0(work + 0x760, 8, 0);

    camp_func_002bdb2c(work + 0x7EC, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bf030(work + 0x7EC, 2);

    camp_func_002bdb2c(work + 0x878, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bdac0(work + 0x878, 1, 0);

    for (u32 i = 0; i < 8; ++i) {
        u8* slot = work + 0x904 + i * 0x8C;
        camp_func_002bdb2c(slot, 0x1D, 0x22, sprite_group, 0xC9, 1.0f);
        camp_func_002bdac0(slot, 1, 0);
    }

    camp_func_002bdb2c(work + 0xD64, 0x1D, 0, sprite_group, 0xC9, 1.0f);
    camp_func_002bf030(work + 0xD64, 1);

    work[0x98] = 1;

    camp_func_00298d74();
    camp_func_002c4450(work + 0xDF0, 0x4A, -1);
    camp_func_002a8a08();

    camp_func_0026a62c(0xB);
    camp_func_0026a62c(0xC);
    camp_func_0026a62c(0xD);
    camp_func_00262f6c();

    u8* work_ref = g_CampWork;
    u32 count = 0;
    for (u32 id = 0x79F; id <= 0x802; ++id) {
        if (camp_func_00262edc(static_cast<u16>(id)) != 0 && camp_func_002890d0(id) != 0) {
            *reinterpret_cast<u16*>(work_ref + 0x1DB4 + count * 2) = static_cast<u16>(id);
            ++count;
        }
    }

    u32 list_arg = camp_func_0026ace0();
    camp_func_0029fae8(work_ref + 0x240, list_arg, 0xB, 1, 1, 1);
    camp_func_002831f0(0xA);

    for (u32 idx = 0x11; idx <= 0x17; ++idx) {
        engine_func_0029a03c(idx);
    }

    PartyPanel_DrawAndCalc(1);
}

extern "C" void h18_0028a688_candidate(void) {
    camp_init_body(false, false);
    Camp_Calc(1, 0, -1);
}

extern "C" void h18_0028a688_mutant_wrong_tail_args(void) {
    camp_init_body(false, false);
    Camp_Calc(0, 0, -1);
}

extern "C" void h18_0028a688_mutant_skip_zeroing(void) {
    camp_init_body(true, false);
    Camp_Calc(1, 0, -1);
}

extern "C" void h18_0028a688_mutant_wrong_flag_byte(void) {
    camp_init_body(false, true);
    Camp_Calc(1, 0, -1);
}
