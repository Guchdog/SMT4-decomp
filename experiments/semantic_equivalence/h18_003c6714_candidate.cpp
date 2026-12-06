#include "types.h"

namespace {

struct DebugMenuWork {
    u32 state;       // +0x00
    u32 flag;        // +0x04
    u32 mode;        // +0x08
    u32 sub_id;      // +0x0c
    void* list_box;  // +0x10
    u8 unk_14[4];    // +0x14..+0x17 (bytes +0x14..+0x16 zeroed in state 0x0d)
    u32 unk_18;      // +0x18
    s32 unk_1c;      // +0x1c
};

static_assert(sizeof(DebugMenuWork) == 0x20, "DebugMenuWork must be 0x20 bytes");

constexpr u32 kGlobal434388Addr = 0x00434388u;
constexpr u32 kGlobal435dc0Addr = 0x00435DC0u;
constexpr u32 kGlobal435dd8Addr = 0x00435DD8u;

constexpr u32 kDescDebugMenuAddr = 0x00434588u;
constexpr u32 kDescCameraMenuAddr = 0x004357C8u;
constexpr u32 kDescParamMenuAddr = 0x00434E28u;
constexpr u32 kDescBadMenuAddr = 0x00434FC8u;
constexpr u32 kDescTalkMenuAddr = 0x004353A8u;
constexpr u32 kDescResultMenuAddr = 0x00435788u;

constexpr u32 kStrDebugMenuAddr = 0x00400534u;
constexpr u32 kStrResultMenuAddr = 0x00400558u;
constexpr u32 kStrTalkMenuAddr = 0x00400578u;
constexpr u32 kStrBadMenuAddr = 0x00400588u;
constexpr u32 kStrParamMenuAddr = 0x00400598u;
constexpr u32 kStrCameraMenuAddr = 0x004005A8u;

constexpr u32 kGlobal439a50Addr = 0x00439A50u;
constexpr u32 kGlobal439ce0Addr = 0x00439CE0u;
constexpr u32 kGlobal439ce8Addr = 0x00439CE8u;
constexpr u32 kGlobal439cf0Addr = 0x00439CF0u;
constexpr u32 kGlobal439cf4Addr = 0x00439CF4u;
constexpr u32 kGlobal439cf8Addr = 0x00439CF8u;

inline s32* call_0022a4d8(void* list_box, u32 idx) {
    return reinterpret_cast<s32* (*)(void*, u32)>(0x0022A4D8u)(list_box, idx);
}
inline void call_0022a53c(void* list_box, u32 idx, s32 val, s32 min_v, s32 max_v, u32 flags) {
    reinterpret_cast<void (*)(void*, u32, s32, s32, s32, u32)>(0x0022A53Cu)(
        list_box, idx, val, min_v, max_v, flags);
}
inline void call_0022a594(void* list_box, u32 idx, u32 val) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x0022A594u)(list_box, idx, val);
}
inline u32 call_0022a5d8(void* list_box, u32 idx) {
    return reinterpret_cast<u32 (*)(void*, u32)>(0x0022A5D8u)(list_box, idx);
}
inline u32* call_0022a5f8(void* list_box, u32 idx) {
    return reinterpret_cast<u32* (*)(void*, u32)>(0x0022A5F8u)(list_box, idx);
}
inline void call_0024f1a4(void* list_box) {
    reinterpret_cast<void (*)(void*)>(0x0024F1A4u)(list_box);
}
inline u32 call_002564cc(void* list_box) {
    return reinterpret_cast<u32 (*)(void*)>(0x002564CCu)(list_box);
}
inline void call_0025c524(void* list_box, u32 arg1) {
    reinterpret_cast<void (*)(void*, u32)>(0x0025C524u)(list_box, arg1);
}
inline void call_0025c550(void* list_box, const void* desc, u32 count) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x0025C550u)(list_box, desc, count);
}
inline void* call_0025c7c4(void* parent, u32 a1, u32 a2, u32 a3) {
    return reinterpret_cast<void* (*)(void*, u32, u32, u32)>(0x0025C7C4u)(parent, a1, a2, a3);
}
inline void call_00262b40(void* list_box, const char* title) {
    reinterpret_cast<void (*)(void*, const char*)>(0x00262B40u)(list_box, title);
}
inline u32 call_002bf41c(void* list_box) {
    return reinterpret_cast<u32 (*)(void*)>(0x002BF41Cu)(list_box);
}
inline u32 call_002bffbc(u32 button) {
    return reinterpret_cast<u32 (*)(u32)>(0x002BFFBCu)(button);
}
inline u32 call_002c0e4c(void* sub_table) {
    return reinterpret_cast<u32 (*)(void*)>(0x002C0E4Cu)(sub_table);
}
inline u8* call_002c0e9c(void* sub_table) {
    return reinterpret_cast<u8* (*)(void*)>(0x002C0E9Cu)(sub_table);
}
inline void* call_002c0ec4(u32 table_id, u32 sub_id) {
    return reinterpret_cast<void* (*)(u32, u32)>(0x002C0EC4u)(table_id, sub_id);
}
inline void call_002c45b8(void* list_box, u32 arg1) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C45B8u)(list_box, arg1);
}
inline s32 call_003bc164() {
    return reinterpret_cast<s32 (*)()>(0x003BC164u)();
}
inline s32 call_003bc898() {
    return reinterpret_cast<s32 (*)()>(0x003BC898u)();
}
inline void call_003c3588(DebugMenuWork* work, u8* ctx) {
    reinterpret_cast<void (*)(DebugMenuWork*, u8*)>(0x003C3588u)(work, ctx);
}
inline void call_003c35f0(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C35F0u)(work);
}
inline void call_003c3c24(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C3C24u)(work);
}
inline void call_003c3fcc(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C3FCCu)(work);
}
inline void call_003c42d4(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C42D4u)(work);
}
inline void call_003c474c(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C474Cu)(work);
}
inline void call_003c481c(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C481Cu)(work);
}
inline void call_003c4970(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C4970u)(work);
}
inline void call_003c4be4(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C4BE4u)(work);
}
inline void call_003c4cec(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C4CECu)(work);
}
inline void call_003c5160(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C5160u)(work);
}
inline void call_003c55ac(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C55ACu)(work);
}
inline void call_003c5900(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C5900u)(work);
}
inline void call_003c5c24(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C5C24u)(work);
}
inline void call_003c60d8(DebugMenuWork* work) {
    reinterpret_cast<void (*)(DebugMenuWork*)>(0x003C60D8u)(work);
}
inline void call_003c6224(DebugMenuWork* work, u8* ctx, u32 sel) {
    reinterpret_cast<void (*)(DebugMenuWork*, u8*, u32)>(0x003C6224u)(work, ctx, sel);
}
inline void call_003c65d0(DebugMenuWork* work, u8* ctx, u32 sel) {
    reinterpret_cast<void (*)(DebugMenuWork*, u8*, u32)>(0x003C65D0u)(work, ctx, sel);
}

inline void destroy_list_box_if_needed(DebugMenuWork* work) {
    if (call_002bf41c(work->list_box) != 0u) {
        call_0024f1a4(work->list_box);
        call_002c45b8(work->list_box, 0u);
    }
}

inline void setup_menu(DebugMenuWork* work, u8* ctx, u32 desc_addr, u32 count, u32 title_addr) {
    void* parent = *reinterpret_cast<void* const*>(ctx + 0x5C);
    void* lb = call_0025c7c4(parent, 0x73u, 0u, 0u);
    work->list_box = lb;
    call_0025c550(lb, reinterpret_cast<const void*>(desc_addr), count);
    call_0025c524(work->list_box, 1u);
    call_00262b40(work->list_box, reinterpret_cast<const char*>(title_addr));
}

inline void set_bit_u32(u8* base, u32 offset, u32 mask, bool enable) {
    u32* ptr = reinterpret_cast<u32*>(base + offset);
    if (enable) {
        *ptr |= mask;
    } else {
        *ptr &= ~mask;
    }
}

inline void apply_unit_color_to_slots(u8* ctx, u32 color) {
    u8* base = *reinterpret_cast<u8* const*>(ctx + 0x1E98);
    for (s32 i = 0; i < 0x6D; ++i) {
        u8* elem = base + i * 0x114;
        u32 flags = *reinterpret_cast<const u32*>(elem + 0x50);
        if ((flags & 0x3u) == 0x3u) {
            *reinterpret_cast<u32*>(elem + 0x64) = color;
            *reinterpret_cast<u32*>(elem + 0x68) = color;
            *reinterpret_cast<u32*>(elem + 0x6C) = color;
        }
    }
}

inline void handle_state_01(DebugMenuWork* work, u8* ctx) {
    u32 sel = call_002564cc(work->list_box);
    switch (sel) {
    case 0u: {
        s32 val = static_cast<s32>(*call_0022a5f8(work->list_box, 0u));
        u8* g = reinterpret_cast<u8*>(kGlobal434388Addr);
        if (g[0] != 0u) {
            s32 cnt = call_003bc898();
            call_0022a53c(work->list_box, 0u, val, 0, cnt - 1, 0u);
            *reinterpret_cast<s32*>(ctx + 0xC0) = -1;
            *reinterpret_cast<s32*>(ctx + 0xC4) = val;
        } else {
            s32 cnt = call_003bc164();
            call_0022a53c(work->list_box, 0u, val, 0, cnt - 1, 0u);
            *reinterpret_cast<s32*>(ctx + 0xC4) = -1;
            *reinterpret_cast<s32*>(ctx + 0xC0) = val;
        }
        *reinterpret_cast<s32*>(g + 4) = val;
        break;
    }
    case 1u:
        *reinterpret_cast<u8*>(kGlobal434388Addr) = static_cast<u8>(call_0022a5d8(work->list_box, 1u));
        break;
    case 2u:
        *reinterpret_cast<u32*>(kGlobal435dc0Addr) = *call_0022a5f8(work->list_box, 2u);
        break;
    case 3u:
        *reinterpret_cast<u32*>(kGlobal435dd8Addr) = *call_0022a5f8(work->list_box, 3u);
        break;
    case 4u:
        set_bit_u32(ctx, 0x44A8u, 0x4000u, call_0022a5d8(work->list_box, 4u) != 0u);
        break;
    case 5u:
        set_bit_u32(ctx, 0x44A8u, 0x8000u, call_0022a5d8(work->list_box, 5u) != 0u);
        break;
    case 6u:
        set_bit_u32(ctx, 0x44A8u, 0x10000u, call_0022a5d8(work->list_box, 6u) != 0u);
        break;
    case 7u:
        *reinterpret_cast<u32*>(ctx + 0x13C) = *call_0022a5f8(work->list_box, 7u);
        break;
    case 8u:
        *reinterpret_cast<u32*>(ctx + 0x140) = *call_0022a5f8(work->list_box, 8u);
        break;
    case 9u:
        *(ctx + 0x14C) = static_cast<u8>(*call_0022a5f8(work->list_box, 9u));
        break;
    case 10u: {
        u32 val = *call_0022a5f8(work->list_box, 10u);
        void* sub = call_002c0ec4(0x1Cu, 2u);
        call_002c0e9c(sub);
        s32 rows = static_cast<s32>(call_002c0e4c(sub));
        call_0022a53c(work->list_box, 10u, static_cast<s32>(val), 0, rows, 0u);
        u16 val16 = static_cast<u16>(val);
        u8* g = reinterpret_cast<u8*>(kGlobal434388Addr);
        if (val16 != 0u) {
            void* sub2 = call_002c0ec4(0x1Cu, 2u);
            u8* payload = call_002c0e9c(sub2);
            u8* entry = payload + static_cast<u32>(val16) * 16u - 0x10u;
            if (entry != nullptr) {
                *reinterpret_cast<u16*>(g + 2) = *reinterpret_cast<const u16*>(entry);
            } else {
                *reinterpret_cast<u16*>(g + 2) = 0u;
            }
        } else {
            *reinterpret_cast<u16*>(g + 2) = 0u;
        }
        *reinterpret_cast<s32*>(ctx + 0x2F28) = *reinterpret_cast<const s16*>(g + 2);
        break;
    }
    case 11u:
        set_bit_u32(ctx, 0x44A8u, 0x20000000u, call_0022a5d8(work->list_box, 11u) != 0u);
        break;
    case 12u:
        set_bit_u32(ctx, 0x44ACu, 0x20u, call_0022a5d8(work->list_box, 12u) != 0u);
        break;
    case 13u:
        set_bit_u32(ctx, 0x44A8u, 0x100000u, call_0022a5d8(work->list_box, 13u) != 0u);
        break;
    case 14u: {
        u32 v = call_0022a5d8(work->list_box, 14u);
        if (v != 0u) {
            *reinterpret_cast<u32*>(ctx + 0x44A8) |= 0x80000000u;
        } else {
            *reinterpret_cast<u32*>(ctx + 0x44A8) &= ~0x80000000u;
            *reinterpret_cast<u32*>(ctx + 0x44AC) = 0u;
        }
        break;
    }
    default:
        break;
    }

    if (call_002bffbc(0u) != 0u) {
        call_003c3588(work, ctx);
        work->state = 0x1Au;
    } else if (call_002bffbc(1u) != 0u) {
#ifndef MUTANT_SKIP_CTX_CANCEL_0x16
        *reinterpret_cast<u32*>(ctx + 0x68) = 0x16u;
#endif
        work->state = 0x1Au;
    }
}

inline void handle_state_02(DebugMenuWork* work) {
    static constexpr u32 kNextState[10] = {
        9u, 3u, 7u, 0xBu, 0xDu, 0xFu, 0x11u, 0x13u, 0x15u, 0x17u,
    };
    u32 sel = call_002564cc(work->list_box);
    call_0022a5f8(work->list_box, sel);
    if (sel < 10u) {
        if (call_002bffbc(0u) != 0u) {
            destroy_list_box_if_needed(work);
            if (sel == 1u) {
                work->mode = 1u;
            }
            work->state = kNextState[sel];
        }
    } else if (sel == 10u) {
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
    }
    if (call_002bffbc(1u) != 0u) {
        work->state = 0x1Au;
    }
}

inline void handle_state_08(DebugMenuWork* work, u8* ctx) {
    static constexpr u32 kShortOffsets[12] = {
        0x00u, 0x04u, 0x02u, 0x06u,
        0x08u, 0x0Cu, 0x0Au, 0x0Eu,
        0x10u, 0x14u, 0x12u, 0x16u,
    };
    u32 sel = call_002564cc(work->list_box);
    switch (sel) {
    case 0u:
        *reinterpret_cast<u32*>(kGlobal439ce8Addr) = *call_0022a5f8(work->list_box, 0u);
        break;
    case 1u: {
        u32 r = *call_0022a5f8(work->list_box, 1u);
        u32* color_ptr = reinterpret_cast<u32*>(kGlobal439cf8Addr);
        u32 c = *color_ptr;
        c = (r << 24) + (c & 0x00FF0000u) + (c & 0x0000FF00u) + 0xFFu;
        *color_ptr = c;
        apply_unit_color_to_slots(ctx, c);
        break;
    }
    case 2u: {
        u32 g = *call_0022a5f8(work->list_box, 2u);
        u32* color_ptr = reinterpret_cast<u32*>(kGlobal439cf8Addr);
        u32 c = *color_ptr;
        c = (c & 0xFF000000u) + (g << 16) + (c & 0x0000FF00u) + 0xFFu;
        *color_ptr = c;
        apply_unit_color_to_slots(ctx, c);
        break;
    }
    case 3u: {
        u32 b = *call_0022a5f8(work->list_box, 3u);
        u32* color_ptr = reinterpret_cast<u32*>(kGlobal439cf8Addr);
        u32 c = *color_ptr;
        c = (c & 0xFF000000u) + (c & 0x00FF0000u) + (b << 8) + 0xFFu;
        *color_ptr = c;
        apply_unit_color_to_slots(ctx, c);
        break;
    }
    case 4u:
    case 5u:
    case 6u:
    case 7u:
        *reinterpret_cast<u8*>(kGlobal439ce0Addr + (sel - 4u)) =
            static_cast<u8>(*call_0022a5f8(work->list_box, sel));
        break;
    case 8u:
        *reinterpret_cast<u32*>(kGlobal439cf0Addr) = *call_0022a5f8(work->list_box, 8u);
        break;
    case 9u:
        *reinterpret_cast<s32*>(kGlobal439cf4Addr) = *call_0022a4d8(work->list_box, 9u);
        break;
    default:
        if (sel >= 10u && sel < 22u) {
            u16 val = static_cast<u16>(*call_0022a5f8(work->list_box, sel));
            *reinterpret_cast<u16*>(kGlobal439a50Addr + kShortOffsets[sel - 10u]) = val;
        }
        break;
    }
    if (call_002bffbc(0u) != 0u) {
        work->state = 0x1Au;
    }
}

}  // namespace

extern "C" s32 h18_003c6714_candidate(void* work_ptr, u32 arg1) {
    DebugMenuWork* work = static_cast<DebugMenuWork*>(work_ptr);
    u8* ctx = reinterpret_cast<u8*>(arg1);

    switch (work->state) {
    case 0x00u:
#ifdef MUTANT_STATE_0_WRONG_FLAG_BRANCH
        work->state = (work->flag != 0u) ? 1u : 2u;
#else
        work->state = (work->flag == 0u) ? 1u : 2u;
#endif
        return 0;

    case 0x01u:
        handle_state_01(work, ctx);
        return 0;

    case 0x02u:
        handle_state_02(work);
        return 0;

    case 0x03u:
        if (work->mode == 1u) {
            setup_menu(work, ctx, kDescCameraMenuAddr, 2u, kStrCameraMenuAddr);
        }
        work->state = 4u;
        return 0;

    case 0x04u: {
        u32 sel = call_002564cc(work->list_box);
        u32 next_state = 0u;
        if (work->mode == 1u) {
            work->sub_id = sel;
            next_state = 5u;
        }
        if (call_002bffbc(0u) != 0u) {
            destroy_list_box_if_needed(work);
            work->state = next_state;
        } else if (call_002bffbc(1u) != 0u) {
            destroy_list_box_if_needed(work);
            work->state = 0x19u;
        }
        return 0;
    }

    case 0x05u:
        if (work->sub_id == 0u) {
            call_003c5c24(work);
            work->state = 6u;
        } else if (work->sub_id == 1u) {
            call_003c60d8(work);
            work->state = 6u;
        }
        return 0;

    case 0x06u: {
        u32 sel = call_002564cc(work->list_box);
        if (work->sub_id == 0u) {
            call_003c6224(work, ctx, sel);
        } else if (work->sub_id == 1u) {
            call_003c65d0(work, ctx, sel);
        }
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        } else if (call_002bffbc(1u) != 0u) {
            destroy_list_box_if_needed(work);
            work->state = 3u;
        }
        return 0;
    }

    case 0x07u:
        call_003c3fcc(work);
        work->state = 8u;
        return 0;

    case 0x08u:
        handle_state_08(work, ctx);
        return 0;

    case 0x09u:
        call_003c3c24(work);
        work->state = 0xAu;
        return 0;

    case 0x0Au:
        call_003c42d4(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x0Bu:
        setup_menu(work, ctx, kDescParamMenuAddr, 0xDu, kStrParamMenuAddr);
        call_0022a53c(work->list_box, 0u, -1, -1, 0x6C, 0u);
        work->unk_1c = -1;
        work->state = 0xCu;
        return 0;

    case 0x0Cu:
        call_003c4cec(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x0Du:
        setup_menu(work, ctx, kDescBadMenuAddr, 0xFu, kStrBadMenuAddr);
        call_0022a53c(work->list_box, 0u, -1, -1, 0x6C, 0u);
        work->unk_14[0] = 0u;
        work->unk_14[1] = 0u;
        work->unk_14[2] = 0u;
        work->unk_1c = -1;
        work->unk_18 = 0u;
        work->state = 0xEu;
        return 0;

    case 0x0Eu:
        call_003c35f0(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x0Fu:
        call_003c4970(work);
        work->state = 0x10u;
        return 0;

    case 0x10u:
        call_003c5160(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x11u: {
        setup_menu(work, ctx, kDescTalkMenuAddr, 5u, kStrTalkMenuAddr);
        u32 bits_44a8 = *reinterpret_cast<const u32*>(ctx + 0x44A8);
        u32 bits_44a0 = *reinterpret_cast<const u32*>(ctx + 0x44A0);
        call_0022a594(work->list_box, 0u, (bits_44a8 >> 12) & 1u);
        call_0022a594(work->list_box, 1u, (bits_44a8 >> 13) & 1u);
        call_0022a53c(work->list_box, 2u, *reinterpret_cast<const s32*>(ctx + 0x2268), 0, 0x258, 0u);
        call_0022a594(work->list_box, 3u, (bits_44a0 >> 18) & 1u);
        call_0022a594(work->list_box, 4u, (bits_44a8 >> 21) & 1u);
        work->state = 0x12u;
        return 0;
    }

    case 0x12u:
        call_003c474c(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x13u:
        call_003c481c(work);
        work->state = 0x14u;
        return 0;

    case 0x14u:
        call_003c4be4(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x15u:
        call_003c55ac(work);
        work->state = 0x16u;
        return 0;

    case 0x16u:
        call_003c5900(work);
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;

    case 0x17u: {
        setup_menu(work, ctx, kDescResultMenuAddr, 2u, kStrResultMenuAddr);
        u32 bits_44ac = *reinterpret_cast<const u32*>(ctx + 0x44AC);
        call_0022a594(work->list_box, 0u, (bits_44ac & 8u) != 0u ? 1u : 0u);
        call_0022a594(work->list_box, 1u, (bits_44ac & 0x10u) != 0u ? 1u : 0u);
        work->state = 0x18u;
        return 0;
    }

    case 0x18u: {
        u32 sel = call_002564cc(work->list_box);
        if (sel == 0u) {
            set_bit_u32(ctx, 0x44ACu, 8u, call_0022a5d8(work->list_box, 0u) != 0u);
        } else if (sel == 1u) {
            set_bit_u32(ctx, 0x44ACu, 0x10u, call_0022a5d8(work->list_box, 1u) != 0u);
        }
        if (call_002bffbc(0u) != 0u) {
            work->state = 0x1Au;
        }
        return 0;
    }

    case 0x19u:
        setup_menu(work, ctx, kDescDebugMenuAddr, 0xBu, kStrDebugMenuAddr);
        work->state = 0u;
        return 0;

    case 0x1Au:
#ifdef MUTANT_STATE_1A_RETURNS_ZERO
        return 0;
#else
        return -1;
#endif

    default:
        return 0;
    }
}
