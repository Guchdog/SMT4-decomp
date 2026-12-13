#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kGlobal00439C88Addr = 0x00439C88u;
constexpr u32 kGlobal00439CC0Addr = 0x00439CC0u;

constexpr f32 kSlotAngleStep = 0.15707963705062866f;
constexpr f32 kDebugPosStep = 0.009999999776482582f;
constexpr f32 kWaveAmpScale = 0.4000000059604645f;
constexpr f32 kHalfPi = 1.5707963705062866f;
constexpr f32 kRadToTableAngle = 40.7436637878418f;

template <typename T>
inline T read_at(const void* base, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

template <typename T>
inline void write_at(void* base, std::size_t offset, T value) {
    *reinterpret_cast<T*>(static_cast<u8*>(base) + offset) = value;
}

inline u8* ptr_at(void* base, std::size_t offset) {
    return static_cast<u8*>(base) + offset;
}

inline u8* global_ptr(u32 addr) {
    return reinterpret_cast<u8*>(static_cast<std::uintptr_t>(addr));
}

// External callee wrappers (pinned code.bin VAs)
inline void* ui_func_002c0ac8(void* a0) {
    return reinterpret_cast<void* (*)(void*)>(0x002C0AC8u)(a0);
}

inline s32 ui_func_002a63f8(u32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(u32, s32)>(0x002A63F8u)(a0, a1);
}

inline void ui_func_00206a1c(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x00206A1Cu)(a0);
}

inline void ui_func_001f52e8(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x001F52E8u)(a0);
}

inline void Camp_DrawStereoViews(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0019A3ECu)(a0);
}

inline void battle_func_00205b64(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x00205B64u)(a0);
}

inline void camp_func_0017fac4() {
    reinterpret_cast<void (*)()>(0x0017FAC4u)();
}

inline s32 ui_func_002bf9f0(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002BF9F0u)(a0);
}

inline void camp_func_002bf030(void* a0, s32 a1) {
    reinterpret_cast<void (*)(void*, s32)>(0x002BF030u)(a0, a1);
}

inline void ui_func_0033d324(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x0033D324u)(a0);
}

inline s32 camp_func_00225134(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00225134u)(a0);
}

inline s32 camp_func_0028c868(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028C868u)(a0);
}

inline s32 camp_func_002d01ec(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002D01ECu)(a0);
}

inline void camp_func_001f5db4(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x001F5DB4u)(a0);
}

inline s32 camp_func_002dc4f4(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002DC4F4u)(a0);
}

inline s32 camp_func_002e42e0(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002E42E0u)(a0);
}

inline u32 ui_func_003aed84(void* a0, void* a1) {
    return reinterpret_cast<u32 (*)(void*, void*)>(0x003AED84u)(a0, a1);
}

inline void camp_func_0033d4dc(u32 a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(u32, void*, u32)>(0x0033D4DCu)(a0, a1, a2);
}

inline void camp_func_0033c908(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x0033C908u)(a0);
}

inline s32 camp_func_0028c850(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028C850u)(a0);
}

inline s32 camp_func_00249acc(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00249ACCu)(a0);
}

inline void camp_func_0028c214(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0028C214u)(a0);
}

inline void camp_func_0028c204(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0028C204u)(a0);
}

inline s32 camp_func_002cffd4(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002CFFD4u)(a0);
}

inline void Status_Init() {
    reinterpret_cast<void (*)()>(0x0028C2A8u)();
}

inline void script_vm_func_0029a3c4(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x0029A3C4u)(a0);
}

inline s32 camp_func_0028c290(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028C290u)(a0);
}

inline void camp_func_0028c24c(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0028C24Cu)(a0);
}

inline u8* ui_func_00293c98() {
    return reinterpret_cast<u8* (*)()>(0x00293C98u)();
}

inline s32 camp_func_003131bc(u32 a0) {
    return reinterpret_cast<s32 (*)(u32)>(0x003131BCu)(a0);
}

inline u8* battle_func_002b087c(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002B087Cu)(a0);
}

inline void script_vm_func_0028c194() {
    reinterpret_cast<void (*)()>(0x0028C194u)();
}

inline void script_vm_func_00295798(u32 a0, s32 a1) {
    reinterpret_cast<void (*)(u32, s32)>(0x00295798u)(a0, a1);
}

inline void script_vm_func_00295780(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x00295780u)(a0);
}

inline void engine_func_001ed560(u32 a0, u32 a1, s32 a2) {
    reinterpret_cast<void (*)(u32, u32, s32)>(0x001ED560u)(a0, a1, a2);
}

inline s32 camp_func_002253e0() {
    return reinterpret_cast<s32 (*)()>(0x002253E0u)();
}

inline void camp_func_0028c13c() {
    reinterpret_cast<void (*)()>(0x0028C13Cu)();
}

inline void camp_func_00201690() {
    reinterpret_cast<void (*)()>(0x00201690u)();
}

inline s32 camp_func_002c1830(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x002C1830u)(a0, a1);
}

inline s32 camp_func_0028c124(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028C124u)(a0);
}

inline s32 camp_func_0028c0ec(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028C0ECu)(a0);
}

inline s32 battle_func_002934d4(u8* a0) {
    return reinterpret_cast<s32 (*)(u8*)>(0x002934D4u)(a0);
}

inline void camp_func_0033c92c(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x0033C92Cu)(a0);
}

inline void script_vm_func_002250e8(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x002250E8u)(a0);
}

inline void camp_func_0028c0b8(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0028C0B8u)(a0);
}

inline void camp_func_0028c0a8(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0028C0A8u)(a0);
}

inline void camp_func_002bc200(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x002BC200u)(a0);
}

inline void camp_func_002178a0(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x002178A0u)(a0);
}

inline s32 camp_func_002dc384(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002DC384u)(a0);
}

inline void camp_func_002a0f68(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x002A0F68u)(a0);
}

inline s32 script_vm_func_002958bc() {
    return reinterpret_cast<s32 (*)()>(0x002958BCu)();
}

inline void script_vm_func_00292eb0() {
    reinterpret_cast<void (*)()>(0x00292EB0u)();
}

inline s32 camp_func_00318da8(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00318DA8u)(a0);
}

inline void camp_func_0028cde4(void* a0, s16* a1, s16* a2) {
    reinterpret_cast<void (*)(void*, s16*, s16*)>(0x0028CDE4u)(a0, a1, a2);
}

inline void PartyPanel_DrawAndCalc(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x0028BA60u)(a0);
}

inline void Camp_Calc(s32 a0, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(s32, s32, s32)>(0x0028AB8Cu)(a0, a1, a2);
}

inline void camp_func_0028a5d0(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x0028A5D0u)(a0);
}

inline s32 camp_func_002a8a08(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002A8A08u)(a0);
}

inline s32 camp_func_002f2578(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002F2578u)(a0);
}

inline s32 camp_func_001f4e2c(void* a0, void* a1, void* a2) {
    return reinterpret_cast<s32 (*)(void*, void*, void*)>(0x001F4E2Cu)(a0, a1, a2);
}

inline s32 camp_func_0028a580() {
    return reinterpret_cast<s32 (*)()>(0x0028A580u)();
}

inline s32 camp_func_00222a64(void* a0, void* a1) {
    return reinterpret_cast<s32 (*)(void*, void*)>(0x00222A64u)(a0, a1);
}

inline s32 camp_func_002d8dd8() {
    return reinterpret_cast<s32 (*)()>(0x002D8DD8u)();
}

inline u32 camp_func_002d8df0() {
    return reinterpret_cast<u32 (*)()>(0x002D8DF0u)();
}

inline u32 camp_func_002cdcc4() {
    return reinterpret_cast<u32 (*)()>(0x002CDCC4u)();
}

inline void camp_func_00337c40(void* a0, u32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x00337C40u)(a0, a1, a2);
}

inline void engine_func_0028a494() {
    reinterpret_cast<void (*)()>(0x0028A494u)();
}

inline void camp_func_00225114(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x00225114u)(a0);
}

inline s32 ui_func_002b902c(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x002B902Cu)(a0);
}

inline void script_vm_func_002aeb2c(s32 a0, u32 a1) {
    reinterpret_cast<void (*)(s32, u32)>(0x002AEB2Cu)(a0, a1);
}

inline void camp_func_002a6214(s32 a0, u32 a1) {
    reinterpret_cast<void (*)(s32, u32)>(0x002A6214u)(a0, a1);
}

inline u8* engine_func_002c0bcc(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002C0BCCu)(a0);
}

inline void camp_func_0028a338(void* a0, std::uintptr_t a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f0,
                             f32 f1, f32 f2) {
    reinterpret_cast<void (*)(void*, std::uintptr_t, s32, s32, s32, s32, f32, f32, f32)>(
        0x0028A338u)(a0, a1, a2, a3, a4, a5, f0, f1, f2);
}

inline void camp_func_0028a210(void* a0, s32 a1, s32 a2, f32 f0, f32 f1, f32 f2) {
    reinterpret_cast<void (*)(void*, s32, s32, f32, f32, f32)>(0x0028A210u)(
        a0, a1, a2, f0, f1, f2);
}

inline void battle_func_002af854(void* a0, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(void*, s32, s32)>(0x002AF854u)(a0, a1, a2);
}

inline void camp_func_0028a180(void* a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, s32, s32, s32)>(0x0028A180u)(
        a0, a1, a2, a3, a4, a5, a6, a7);
}

inline u8* camp_func_002bf6d0(s32 a0, s32 a1) {
    return reinterpret_cast<u8* (*)(s32, s32)>(0x002BF6D0u)(a0, a1);
}

inline u8* camp_func_002a89e4(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002A89E4u)(a0);
}

inline void script_vm_func_00291be8() {
    reinterpret_cast<void (*)()>(0x00291BE8u)();
}

inline void script_vm_func_002873f0(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x002873F0u)(a0);
}

inline void engine_func_002b2520(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x002B2520u)(a0);
}

inline void engine_func_002c4360(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(a0);
}

inline void battle_func_002c45b8(void* a0, s32 a1) {
    reinterpret_cast<void (*)(void*, s32)>(0x002C45B8u)(a0, a1);
}

inline f32 ui_func_002b740c(f32 angle) {
    return reinterpret_cast<f32 (*)(f32)>(0x002B740Cu)(angle);
}

inline void close_panels_if_active() {
    u8* buf = read_at<u8*>(global_ptr(kGlobal00439C88Addr), 0x20);
    if (camp_func_0028c850(buf + 8) != 0 && camp_func_00249acc(buf + 0x2200) != 0) {
        camp_func_0028c214(buf + 8);
        camp_func_0028c204(buf + 0x2200);
    }
}

inline void sync_panel_pair_if_ready() {
    u8* buf = read_at<u8*>(global_ptr(kGlobal00439C88Addr), 0x20);
    if (camp_func_0028c124(buf + 8) != 0 && camp_func_0028c0ec(buf + 0x2200) != 0) {
        camp_func_0028c0b8(buf + 8);
        camp_func_0028c0a8(buf + 0x2200);
    }
}

inline s32 resolve_unit_tag(u8* buf) {
    u8* unit_obj = read_at<u8*>(buf, 0x54BC);
    if (unit_obj == nullptr) {
        return -1;
    }
    const s32 idx = camp_func_002a8a08(unit_obj);
    u8* reloaded = read_at<u8*>(buf, 0x54BC);
    return static_cast<s32>(read_at<s8>(reloaded, idx + 0x9107));
}

inline s32 lookup_cursor_sprite_id(s32 id, bool use_alt_last) {
    static constexpr s32 kIds[5] = {0x3FA, 0x403, 0x40C, 0x415, 0x41F};
    if (id < 0 || id > 4) {
        return 0;
    }
    if (id == 4 && use_alt_last) {
        return 0x1CC;
    }
    return kIds[id];
}

void update_ui_slots(u8* buf) {
    for (s32 i = 0; i < 12; ++i) {
        u8* slot = buf + i * 0x14C;
        const u16 state = read_at<u16>(slot, 0xE1C4);
        if (state == 2) {
            if (ui_func_002bf9f0(slot + 0xE0AC) != 0) {
                write_at<u16>(slot, 0xE1C4, 3);
            }
        } else if (state == 3) {
            write_at<f32>(slot, 0xE1C8, read_at<f32>(slot, 0xE1C8) + kSlotAngleStep);
            u8* obj = slot + 0xE138;
            if (read_at<s8>(obj, 0x8A) != 0) {
                const u16 c = static_cast<u16>(read_at<u16>(slot, 0xE1C6) + 1);
                write_at<u16>(slot, 0xE1C6, c);
                if (c >= 2) {
                    write_at<u16>(slot, 0xE1C6, 0);
                    write_at<u16>(slot, 0xE1C4, 4);
                    camp_func_002bf030(slot + 0xE0AC, 0xD);
                }
            } else {
                ui_func_002bf9f0(obj);
            }
        } else if (state == 4) {
            u16 c = read_at<u16>(slot, 0xE1C6);
            if (c < 6) {
                c = static_cast<u16>(c + 1);
                write_at<u16>(slot, 0xE1C6, c);
                if (c >= 4) {
                    write_at<u8>(slot, 0xE1CC, 1);
                    u32* flags_ptr = read_at<u32*>(slot, 0xE1F4);
                    *flags_ptr |= 0x02000000u;
                }
            }
            if (ui_func_002bf9f0(slot + 0xE0AC) != 0) {
                write_at<u16>(slot, 0xE1C4, 0);
            }
        }
    }
}

void handle_mode_7(void* work, u8* buf) {
    u8 stack_buf[0x150];
    u8* sub = buf + 0x2460;
    if (camp_func_002e42e0(sub) != 0) {
        const u32 res = ui_func_003aed84(buf, stack_buf);
        const u32 handle = read_at<u32>(buf, 0x7E20);
        camp_func_0033d4dc(handle, stack_buf, res);
        camp_func_0033c908(read_at<u32>(buf, 0x7E20));
        write_at<u32>(buf, 0x7E38, 9);
        close_panels_if_active();
    } else if (camp_func_002cffd4(sub) != 0) {
        Status_Init();
        script_vm_func_0029a3c4(4);
        write_at<u32>(buf, 0x7E38, 10);
        close_panels_if_active();
    } else if (camp_func_0028c290(sub) != 0) {
        write_at<u32>(buf, 0x7E38, 8);
        camp_func_0028c24c(sub);
        close_panels_if_active();
    }

    u8* sys = ui_func_00293c98();
    if ((read_at<u32>(sys, 0x44A8) & 0x2000u) == 0) {
        if (camp_func_002253e0() != 0) {
            camp_func_0028c13c();
            camp_func_00201690();
        }
        return;
    }

    const u32 unit_id = read_at<u32>(work, 0x2268);
    if (camp_func_003131bc(unit_id) != 0) {
        return;
    }

    u8* arr = battle_func_002b087c(0);
    s32 idx = 0;
    u8* cur = arr;
    while (true) {
        if (static_cast<s32>(read_at<s16>(cur, 0x88)) == static_cast<s32>(unit_id)) {
            break;
        }
        ++idx;
        cur += 0xA8;
        if (idx > 0x4B0) {
            write_at<u8>(global_ptr(kGlobal00439C88Addr), 0x00, 1);
            return;
        }
    }

    write_at<u8>(global_ptr(kGlobal00439C88Addr), 0x00, 0);
    script_vm_func_0028c194();
    script_vm_func_00295798(read_at<u16>(cur, 0x00), 1);
    script_vm_func_00295780(1);

    u8* sys2 = ui_func_00293c98();
    if ((read_at<u32>(sys2, 0x44A8) & 0x40000u) != 0) {
        const u32 arg0 = static_cast<u32>(static_cast<u8>(read_at<u8>(cur, 0xA3) + 2));
        const u32 arg1 = read_at<u32>(work, 0x2230);
        engine_func_001ed560(arg0, arg1, 1);
    }
}

void handle_mode_8(u8* buf) {
    u8* sub = buf + 0x2460;
    if (camp_func_00318da8(sub) == 0) {
        return;
    }
    write_at<u32>(buf, 0x7E38, 12);
    s16 v4 = 0;
    s16 v0 = 0;
    camp_func_0028cde4(sub, &v4, &v0);
    if (camp_func_0028c290(sub) != 0) {
        PartyPanel_DrawAndCalc(1);
        Camp_Calc(0xE, 0, -1);
        camp_func_0028a5d0(1);
        return;
    }

    if (v4 == 8) {
        const s32 arg2 = resolve_unit_tag(buf);
        PartyPanel_DrawAndCalc(1);
        Camp_Calc(8, v0, arg2);
        camp_func_0028a5d0(1);
    } else if (v4 == 2 || v4 == 3) {
        const s32 arg2 = resolve_unit_tag(buf);
        PartyPanel_DrawAndCalc(1);
        Camp_Calc(5, v0, arg2);
        camp_func_0028a5d0(1);
    } else if (v4 == 9) {
        PartyPanel_DrawAndCalc(1);
        if (read_at<u8*>(buf, 0x54BC) != nullptr) {
            const s32 arg2 = resolve_unit_tag(buf);
            Camp_Calc(3, v0, arg2);
        } else {
            Camp_Calc(2, 0, -1);
        }
        camp_func_0028a5d0(1);
    } else if (v4 == 13) {
        PartyPanel_DrawAndCalc(1);
        Camp_Calc(0xA, 0, -1);
        camp_func_0028a5d0(1);
    }
}

void handle_mode_14(u8* buf) {
    u8* g = global_ptr(kGlobal00439C88Addr);
    if (ui_func_002b902c(5) != 0) {
        s32 v = read_at<s32>(g, 4) - 1;
        write_at<s32>(g, 4, v < 0 ? 2 : v);
        return;
    }
    if (ui_func_002b902c(6) != 0) {
        s32 v = read_at<s32>(g, 4) + 1;
        write_at<s32>(g, 4, v > 2 ? 0 : v);
        return;
    }
    if (ui_func_002b902c(4) != 0) {
        if (read_at<s32>(g, 4) == 0) {
            const s32 idx = read_at<s32>(g, 8);
            script_vm_func_002aeb2c(0xF, read_at<u16>(g, 0x38 + static_cast<std::size_t>(idx) * 2));
            s32 next = idx - 1;
            if (next < 0) {
                next = 0xD;
            }
            write_at<s32>(g, 8, next);
            camp_func_002a6214(0xF, read_at<u16>(g, 0x38 + static_cast<std::size_t>(next) * 2));
        }
        const s32 sub_mode = read_at<s32>(g, 4);
        if (sub_mode == 1) {
            write_at<f32>(g, 0x0C, read_at<f32>(g, 0x0C) - kDebugPosStep);
        } else if (sub_mode == 2) {
            write_at<f32>(g, 0x10, read_at<f32>(g, 0x10) - kDebugPosStep);
        }
        return;
    }
    if (ui_func_002b902c(3) != 0) {
        if (read_at<s32>(g, 4) == 0) {
            const s32 idx = read_at<s32>(g, 8);
            script_vm_func_002aeb2c(0xF, read_at<u16>(g, 0x38 + static_cast<std::size_t>(idx) * 2));
            u32 next = static_cast<u32>(idx + 1);
            if (next >= 0xEu) {
                next = 0;
            }
            write_at<u32>(g, 8, next);
            camp_func_002a6214(0xF, read_at<u16>(g, 0x38 + static_cast<std::size_t>(next) * 2));
        }
        const s32 sub_mode = read_at<s32>(g, 4);
        if (sub_mode == 1) {
            write_at<f32>(g, 0x0C, read_at<f32>(g, 0x0C) + kDebugPosStep);
        } else if (sub_mode == 2) {
            write_at<f32>(g, 0x10, read_at<f32>(g, 0x10) + kDebugPosStep);
        }
        return;
    }
    if (camp_func_002c1830(0xA, 1) != 0) {
        const u32 idx = read_at<u32>(g, 8);
        script_vm_func_002aeb2c(0xF, read_at<u16>(global_ptr(kGlobal00439CC0Addr), idx * 2));
        camp_func_0028c0b8(buf + 8);
        camp_func_0028c0a8(buf + 0x2200);
        write_at<u32>(buf, 0x7E38, 7);
    }
}

void handle_mode_15(u8* buf) {
    u8* g = global_ptr(kGlobal00439C88Addr);
    bool skip_initial = false;
    if (ui_func_002b902c(0) != 0) {
        for (s32 i = 0; i < 8; ++i) {
            u8* r = engine_func_002c0bcc(0xF);
            camp_func_0028a338(buf, reinterpret_cast<std::uintptr_t>(r + 0x14), 0, 0, 1, 1, 0.0f,
                               0.0f, 0.0f);
            camp_func_0028a210(buf, 2, 1, 0.0f, 0.0f, 0.0f);
        }
    } else if (ui_func_002b902c(0xA) != 0) {
        write_at<s32>(g, 0x14, 8);
        write_at<s32>(g, 0x18, 0);
        write_at<s32>(g, 0x1C, 1);
        skip_initial = true;
    } else if (ui_func_002b902c(1) != 0) {
        write_at<u32>(buf, 0x7E38, 7);
        battle_func_002af854(read_at<u8*>(g, 0x20) + 0x7EC0, 0xE, 0);
    }

    if (!skip_initial && read_at<s32>(g, 0x14) <= 0) {
        return;
    }

    for (s32 i = 0; i < read_at<s32>(g, 0x14); ++i) {
        if (read_at<s32>(g, 0x18) != i * 8) {
            continue;
        }
        const s32 rx = static_cast<s32>(static_cast<s16>(
            reinterpret_cast<std::uintptr_t>(engine_func_002c0bcc(0x28)) - 0x14u));
        const s32 ry = static_cast<s32>(static_cast<s16>(
            reinterpret_cast<std::uintptr_t>(engine_func_002c0bcc(0x28)) - 0x14u));
        const s32 odd = ((i & 1) == 0) ? 1 : 0;

        const s32 id1 = read_at<s32>(g, 0x1C);
        u8* b1 = read_at<u8*>(g, 0x20);
        camp_func_0028a180(b1 + 0x2460, 0xA, id1, 0, odd, 1, 0xA, 1);

        u8* info1 = camp_func_002bf6d0(0x15, lookup_cursor_sprite_id(id1, false));
        const s32 x = static_cast<s32>(read_at<s16>(info1, 8)) + rx + 0x27;
        const s32 y = static_cast<s32>(read_at<s16>(info1, 0xA)) + ry + 0x11;
        camp_func_0028a338(b1, 0xA, 0, odd, 1, 0, static_cast<f32>(x), static_cast<f32>(y), 0.0f);

        const s32 id2 = read_at<s32>(g, 0x1C);
        u8* b2 = read_at<u8*>(g, 0x20);
        u8* info2 = camp_func_002bf6d0(0x15, lookup_cursor_sprite_id(id2, true));
        if (id2 != 4) {
            const s32 px = static_cast<s32>(read_at<s16>(info2, 8)) + x;
            const s32 py = static_cast<s32>(read_at<s16>(info2, 0xA)) + y;
            camp_func_0028a210(b2, 2, 0, static_cast<f32>(px), static_cast<f32>(py), 0.0f);
        } else {
            const s32 w2_x = static_cast<s32>(read_at<s16>(info2, 8));
            const s32 w2_y = static_cast<s32>(read_at<s16>(info2, 0xA));
            u8* info3 = camp_func_002bf6d0(0x15, 0x416);
            u8* sub = read_at<u8*>(info3, 0xC);
            s32 cx = 0;
            s32 cy = 0;
            if (sub != nullptr) {
                cx = static_cast<s32>(read_at<s16>(info3, 8)) + (static_cast<s32>(read_at<s16>(sub, 0)) / 2);
                cy = static_cast<s32>(read_at<s16>(info3, 0xA)) + (static_cast<s32>(read_at<s16>(sub, 2)) / 2);
            } else {
                const u32 sw = static_cast<u32>(read_at<u16>(info3, 4)) & ~0x8000u;
                const u32 sh = static_cast<u32>(read_at<u16>(info3, 6)) & ~0x8000u;
                cx = static_cast<s32>(read_at<s16>(info3, 8)) + static_cast<s32>(sw >> 1);
                cy = static_cast<s32>(read_at<s16>(info3, 0xA)) + static_cast<s32>(sh >> 1);
            }
            u8* info4 = camp_func_002bf6d0(0x15, 0x71);
            const s32 px = static_cast<s32>(read_at<s16>(info4, 8)) + rx + (w2_x - cx);
            const s32 py = static_cast<s32>(read_at<s16>(info4, 0xA)) + ry + (w2_y - cy);
            camp_func_0028a210(b2, 2, 0, static_cast<f32>(px), static_cast<f32>(py), 0.0f);
        }

        if (i == read_at<s32>(g, 0x14) - 1) {
            write_at<s32>(g, 0x14, 0);
        }
        u8* obj = camp_func_002a89e4(read_at<s32>(g, 0x1C) - 1);
        if (odd != 0) {
            const s16 v = static_cast<s16>(read_at<u16>(obj, 0x2C) - 0xA);
            write_at<s16>(obj, 0x2C, v <= 0 ? 0 : v);
        } else {
            const s16 v = static_cast<s16>(read_at<u16>(obj, 0x2A) - 0xA);
            write_at<s16>(obj, 0x2A, v);
            if (v <= 0) {
                write_at<u16>(obj, 0x2A, 0);
                write_at<u16>(obj, 0x44, 2);
            }
        }
    }

    write_at<s32>(g, 0x18, read_at<s32>(g, 0x18) + 1);
}

}  // namespace

extern "C" s32 h18_0019e034_candidate(void* task_ctx) {
    void* work = ui_func_002c0ac8(task_ctx);
    u8* buf = read_at<u8*>(global_ptr(kGlobal00439C88Addr), 0x20);
    if (buf == nullptr) {
        return 0;
    }

    s32 ready = 0;
    for (s32 i = 0; i < 5; ++i) {
        if (ui_func_002a63f8(0x14, i) != 0) {
            ++ready;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (ui_func_002a63f8(0x15, i) != 0) {
            ++ready;
        }
    }
    if (ready < 9) {
        return 0;
    }

    ui_func_00206a1c(buf + 0x2200);
    ui_func_001f52e8(buf + 0x08);
    Camp_DrawStereoViews(buf + 0x2460);
    battle_func_00205b64(buf);

    if (read_at<u8>(buf, 0xC9D8) != 0) {
        const s32 t = read_at<s32>(buf, 0xC9E0) + 1;
        write_at<s32>(buf, 0xC9E0, t);
        if (t > read_at<s32>(buf, 0xC9DC)) {
            write_at<u8>(buf, 0xC9D8, 0);
            camp_func_0017fac4();
        }
    }

    update_ui_slots(buf);

    ui_func_0033d324(read_at<u32>(buf, 0x7E20));
    if (read_at<u8>(buf, 0x7E4B) != 0) {
        u8* p = buf + 0x7EC0;
        if (ui_func_002bf9f0(p) != 0 && read_at<s16>(p, 0x5C) == 0xE) {
            write_at<u8>(buf, 0x7E4B, 0);
        }
    }

    const u32 mode = read_at<u32>(buf, 0x7E38);
    switch (mode) {
        case 1:
            (void)read_at<u32>(buf, 0x7E3C);
            if (camp_func_0028c868(buf + 0x2460) != 0) {
                write_at<u32>(buf, 0x7E38, 0);
            }
            break;
        case 2:
            if (camp_func_002dc4f4(buf + 0x2200) != 0) {
                write_at<u32>(buf, 0x7E38, 0);
            }
            break;
        case 3:
            if (camp_func_00225134(buf + 0x08) != 0 && camp_func_0028c868(buf + 0x2460) != 0) {
                write_at<u32>(buf, 0x7E38, 0);
            }
            break;
        case 4:
            if (camp_func_002d01ec(buf + 0x08) != 0) {
                write_at<u32>(buf, 0x7E38, 2);
                camp_func_001f5db4(buf + 0x2200);
            }
            break;
        case 6:
            write_at<u32>(buf, 0x7E38, 0);
            break;
        case 7:
            handle_mode_7(work, buf);
            break;
        case 8:
            handle_mode_8(buf);
            break;
        case 9: {
            bool proceed = false;
            if (camp_func_002c1830(1, 1) != 0) {
                u8* cur_buf = read_at<u8*>(global_ptr(kGlobal00439C88Addr), 0x20);
                if (camp_func_0028c124(cur_buf + 8) != 0 &&
                    camp_func_0028c0ec(cur_buf + 0x2200) != 0) {
                    proceed = true;
                }
            }
            if (!proceed) {
                u8* sys = ui_func_00293c98();
                if (battle_func_002934d4(sys) != 0) {
                    proceed = true;
                }
            }
            if (proceed) {
                camp_func_0033c92c(read_at<u32>(buf, 0x7E20));
                script_vm_func_002250e8(buf + 0x2460);
                write_at<u32>(buf, 0x7E38, 7);
                sync_panel_pair_if_ready();
                camp_func_002bc200(0x0100016Eu);
            }
            break;
        }
        case 10: {
            u8* sub = buf + 0x2460;
            camp_func_002178a0(sub);
            if (camp_func_002dc384(sub) != 0 && read_at<u32>(buf, 0x7D78) != 4) {
                camp_func_002a0f68(0);
            } else {
                camp_func_002a0f68(1);
            }
            break;
        }
        case 11:
            if (script_vm_func_002958bc() != 0) {
                script_vm_func_00292eb0();
                camp_func_002a0f68(0);
                write_at<u32>(buf, 0x7E38, 7);
            }
            break;
        case 12:
            if (read_at<u8>(buf, 0x7E48) != 0) {
                u8* sub = buf + 0x2460;
                if (camp_func_002f2578(sub) != 0) {
                    const s32 res = camp_func_001f4e2c(sub, buf + 0x7E28, buf + 0x7E30);
                    write_at<u8>(buf, 0x7E49, res != 0 ? 1 : 0);
                    write_at<u32>(buf, 0x7E38, 7);
                    write_at<u8>(buf, 0x7E48, 0);
                }
            } else if (camp_func_0028a580() != 0) {
                if (camp_func_00222a64(buf + 0x7E28, buf + 0x7E30) == 0) {
                    write_at<u8>(buf, 0x7E49, 0);
                } else {
                    write_at<u8>(buf, 0x7E49, 1);
                    if (camp_func_002d8dd8() == 0xB) {
                        const u32 a2 = camp_func_002d8df0();
                        const u32 a1 = camp_func_002cdcc4();
                        camp_func_00337c40(work, a1, a2);
                    }
                }
                engine_func_0028a494();
                write_at<u32>(buf, 0x7E38, 7);
                u8* sub = buf + 0x2460;
                if (camp_func_0028c290(sub) != 0) {
                    camp_func_00225114(sub);
                }
                sync_panel_pair_if_ready();
            }
            break;
        case 14:
            handle_mode_14(buf);
            break;
        case 15:
            handle_mode_15(buf);
            break;
        case 16:
            if (camp_func_00318da8(buf + 0x2460) != 0) {
                write_at<u32>(buf, 0x7E38, 0x11);
                script_vm_func_00291be8();
                u8* cur_buf = read_at<u8*>(global_ptr(kGlobal00439C88Addr), 0x20);
                script_vm_func_002873f0(cur_buf + 0x2460);
                engine_func_002b2520(read_at<void*>(cur_buf, 0x7E20));
                write_at<void*>(cur_buf, 0x7E20, nullptr);
                void* p2 = read_at<void*>(global_ptr(kGlobal00439C88Addr), 0x20);
                if (p2 != nullptr) {
                    engine_func_002c4360(p2);
                    write_at<void*>(global_ptr(kGlobal00439C88Addr), 0x20, nullptr);
                }
                battle_func_002c45b8(read_at<void*>(work, 0x54), 0);
            }
            break;
        default:
            break;
    }

    const s32 cnt = read_at<s32>(buf, 0x5CF0);
    if (cnt > 0) {
        f32 val = read_at<f32>(buf, 0x5CEC) * kWaveAmpScale;
        if ((cnt & 1) != 0) {
            val = -val;
        }
        const s32 ival = static_cast<s32>(val);
        write_at<s32>(buf, 0x5CE4, ival);
        write_at<s32>(buf, 0x5CE8, ival);

        const s32 total = read_at<s32>(buf, 0x5CF8);
        const f32 angle = (static_cast<f32>(total - cnt) * kHalfPi / static_cast<f32>(total)) * kRadToTableAngle;
        const f32 c = ui_func_002b740c(angle);
        write_at<f32>(buf, 0x5CEC, (1.0f - c) * read_at<f32>(buf, 0x5CF4));
        write_at<s32>(buf, 0x5CF0, cnt - 1);
    } else {
        write_at<s32>(buf, 0x5CE4, 0);
        write_at<s32>(buf, 0x5CE8, 0);
    }

    return 0;
}
