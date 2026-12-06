#include "types.h"

extern "C" {
extern u8* g_PartyPanelWork_0043dcf0;

u8* engine_func_002c4b84(u32 a, u32 b, u32 c, u32 size, u32 e);
void engine_func_002c4b30(void* ptr, u32 size);
u8* camp_func_002a0fac();
u32 engine_func_002c5978(const char* name, u32 prio, u32 c, u32 d, u32 fn1, u32 fn2, u32 g);
u32 camp_func_002c4c00(const char* name, u32 prio, u32 c, u32 d, u32 fn, u32 f, u32 g, u32 parent);
void script_vm_func_00297704(const char* path, void* out, u32 flag);
void Status_Init();
void ui_func_0029eb14(u32 flag);
void camp_func_0029ea28();
u8* AsdMemory_func_002c23f8(u32 size);
u8* UniteCtrl_func_003c9ebc(void* obj);
u8* camp_func_002a8a08();
void camp_func_00269ee0(void* obj, u32 val);
void camp_func_0026bed8();
void camp_func_002c3344(void* group);
void camp_func_002c32f8(
    void* group, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j);
void camp_func_002bdb2c(void* sprite, u32 type, u32 id, void* group, u32 param, f32 scale);
void camp_func_002bf030(void* sprite, u32 anim);
void camp_func_002bdac0(void* sprite, u32 a, u32 b);
void camp_func_0029fae8(void* widget, u32 a, u32 b, u32 c, u32 d, u32 e);
void camp_func_0026bc28();
}

namespace {

constexpr u32 kPartyPanelWorkSize = 0x17F8;
constexpr u32 kUniteCtrlSize = 0x180;
constexpr u32 kSlotObjSize = 0x54;

void write_u16(u8* base, u32 off, u16 val) {
    *reinterpret_cast<u16*>(base + off) = val;
}

void write_u32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<u32*>(base + off) = val;
}

void write_s32(u8* base, u32 off, s32 val) {
    *reinterpret_cast<s32*>(base + off) = val;
}

u32 read_u32(const u8* base, u32 off) {
    return *reinterpret_cast<const u32*>(base + off);
}

__attribute__((always_inline)) inline void init_party_panel_impl(u32 flag, bool invert_flag, u32 stock_slot_count) {
    u8* work = g_PartyPanelWork_0043dcf0;
    if (work == nullptr) {
        work = engine_func_002c4b84(0x100, 0x100, 0, kPartyPanelWorkSize, 1);
        g_PartyPanelWork_0043dcf0 = work;
    }
    engine_func_002c4b30(work, kPartyPanelWorkSize);

    u8* camp_ctx = camp_func_002a0fac();
    work[0x42] = camp_ctx[0x40];

    u32 calc_task = engine_func_002c5978(
        "TMD CALC", 1, 0, 0, 0x001C3ED4, 0x00212438, 0);
    write_u32(work, 0x00, calc_task);

    u32 draw_task = camp_func_002c4c00(
        "TMD DDRAW", 0xE6, 0, 0, 0x0021243C, 0, 0, calc_task);
    write_u32(work, 0x08, draw_task);

    script_vm_func_00297704("camp/partypanel.mbm", work + 0x0C, 1);
    script_vm_func_00297704("camp/partypanel.bf", work + 0x10, 1);
    Status_Init();

    const bool active = invert_flag ? (flag == 0) : (flag != 0);
    if (active) {
        ui_func_0029eb14(1);
        camp_func_0029ea28();
    } else {
        ui_func_0029eb14(0);
    }

    u8* unite_ctrl = AsdMemory_func_002c23f8(kUniteCtrlSize);
    if (unite_ctrl != nullptr) {
        unite_ctrl = UniteCtrl_func_003c9ebc(unite_ctrl);
    }
    write_u32(work, 0x115C, reinterpret_cast<u32>(unite_ctrl));
    unite_ctrl[0x142] = 1;

    camp_func_002a8a08();

    u8* slot0 = AsdMemory_func_002c23f8(kSlotObjSize);
    write_u32(work, 0x6C8, reinterpret_cast<u32>(slot0));
    slot0[0x20] = 0;
    write_s32(slot0, 0x34, -1);
    camp_func_00269ee0(slot0, 0);

    for (u32 i = 0; i < 3; ++i) {
        u8* slot = AsdMemory_func_002c23f8(kSlotObjSize);
        write_u32(work, 0x6CC + i * 4, reinterpret_cast<u32>(slot));
        slot[0x21] = 1;
    }

    for (u32 i = 0; i < stock_slot_count; ++i) {
        u8* slot = AsdMemory_func_002c23f8(kSlotObjSize);
        write_u32(work, 0x6D8 + i * 4, reinterpret_cast<u32>(slot));
    }

    camp_func_0026bed8();

    work = g_PartyPanelWork_0043dcf0;
    write_u16(work, 0x36, 0);
    write_u16(work, 0x38, 0xFFFF);

    u8* sprite_group = work + 0x48;
    camp_func_002c3344(sprite_group);
    camp_func_002c32f8(
        sprite_group,
        0x00402AA0, 0x6C,
        0x00402B0C, 0x3C,
        0x00402B48, 0x18,
        0, 0,
        0x00402B60, 0x1F8);

    camp_func_002bdb2c(work + 0x68, 0x19, 0x24, sprite_group, 0x6A, 1.0f);
    camp_func_002bf030(work + 0x68, 0);

    camp_func_002bdb2c(work + 0xF4, 0x19, 0x25, sprite_group, 0x6A, 1.0f);
    camp_func_002bf030(work + 0xF4, 1);

    camp_func_002bdb2c(work + 0x180, 0x19, 0, sprite_group, 0x6A, 1.0f);
    camp_func_002bdac0(work + 0x180, 4, 0);

    camp_func_002bdb2c(work + 0x20C, 0x19, 0, sprite_group, 0x6A, 1.0f);
    camp_func_002bf030(work + 0x20C, 2);

    for (u32 i = 0; i < 4; ++i) {
        u8* spr = work + 0x298 + i * 0x8C;
        camp_func_002bdb2c(spr, 0x19, 0, sprite_group, 0x6A, 1.0f);
        camp_func_002bdac0(spr, 4, 0);
    }

    camp_func_002bdb2c(work + 0x4C8, 0x19, 0, sprite_group, 0x6A, 1.0f);
    if (work[0x42] != 0) {
        camp_func_002bdac0(work + 0x4C8, 6, 0);
    } else {
        camp_func_002bdac0(work + 0x4C8, 4, 0);
    }

    camp_func_002bdb2c(work + 0x554, 0x19, 0x3E8, sprite_group, 0xC9, 1.0f);
    camp_func_002bf030(work + 0x554, 3);

    camp_func_002bdb2c(work + 0x5E0, 0x19, 0x3E8, sprite_group, 0xC9, 1.0f);
    camp_func_002bf030(work + 0x5E0, 4);

    camp_func_0029fae8(work + 0x8DC, 4, 1, 4, 1, 1);

    u8* party = camp_func_002a8a08();
    const u32 count = party[0x910B];
    const u32 pages = (count >> 2) + ((count & 3) != 0 ? 1u : 0u);

    if (count < 0x0C) {
        camp_func_0029fae8(work + 0x940, count, pages, 4, 1, 1);
        camp_func_0029fae8(work + 0xA08, count + 4, pages + 1, 4, 1, 1);
    } else if (read_u32(work, 0x2C) != 0) {
        camp_func_0029fae8(work + 0x940, count - 0x0C, 3, 4, 1, 1);
        camp_func_0029fae8(work + 0xA08, count - 8, 4, 4, 1, 1);
    } else {
        camp_func_0029fae8(work + 0x940, 0x0C, 3, 4, 1, 1);
        camp_func_0029fae8(work + 0xA08, 0x10, 4, 4, 1, 1);
    }

    camp_func_0029fae8(work + 0x9A4, count, pages, 4, 1, 1);
    camp_func_0029fae8(work + 0xA6C, count + 4, pages + 1, 4, 1, 1);
    camp_func_0029fae8(work + 0xAD0, 6, 6, 1, 1, 1);

    write_s32(work, 0x670, -1);
    write_s32(work, 0x674, -1);
    camp_func_0026bc28();
    write_u16(work, 0x6BC, 0);
    work[0x44] = 0;
}

}  // namespace

extern "C" void h18_0028ba60_candidate(u32 flag) {
    init_party_panel_impl(flag, false, 0x18);
}

extern "C" void h18_0028ba60_mutant_flag_invert(u32 flag) {
    init_party_panel_impl(flag, true, 0x18);
}

extern "C" void h18_0028ba60_mutant_slot_count(u32 flag) {
    init_party_panel_impl(flag, false, 0x17);
}
