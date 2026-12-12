#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct BtlMainWork {
    void* proc;              // +0x0000
    u8 pad_0004[0x5C];       // +0x0004..+0x005F
    u8 unk_60;               // +0x0060
    u8 pad_0061[0x07];       // +0x0061..+0x0067
    u32 unk_68;              // +0x0068
    u8 pad_006c[0x54];       // +0x006C..+0x00BF
    s32 unk_c0;              // +0x00C0
    s32 unk_c4;              // +0x00C4
    u8 pad_00c8[0x74];       // +0x00C8..+0x013B
    s32 unk_13c;             // +0x013C
    s32 unk_140;             // +0x0140
    s32 unk_144;             // +0x0144
    s32 unk_148;             // +0x0148
    u8 unk_14c;              // +0x014C
    u8 pad_014d[0x03];       // +0x014D..+0x014F
    s32 unk_150;             // +0x0150
    s32 unk_154;             // +0x0154
    u8 pad_0158[0x4350];     // +0x0158..+0x44A7
    u32 flags_44a8;          // +0x44A8
    u8 pad_44ac[0x5AC];      // +0x44AC..+0x4A57
};
static_assert(offsetof(BtlMainWork, proc) == 0x0000);
static_assert(offsetof(BtlMainWork, unk_60) == 0x0060);
static_assert(offsetof(BtlMainWork, unk_68) == 0x0068);
static_assert(offsetof(BtlMainWork, unk_c0) == 0x00C0);
static_assert(offsetof(BtlMainWork, unk_c4) == 0x00C4);
static_assert(offsetof(BtlMainWork, unk_13c) == 0x013C);
static_assert(offsetof(BtlMainWork, unk_140) == 0x0140);
static_assert(offsetof(BtlMainWork, unk_144) == 0x0144);
static_assert(offsetof(BtlMainWork, unk_148) == 0x0148);
static_assert(offsetof(BtlMainWork, unk_14c) == 0x014C);
static_assert(offsetof(BtlMainWork, unk_150) == 0x0150);
static_assert(offsetof(BtlMainWork, unk_154) == 0x0154);
static_assert(offsetof(BtlMainWork, flags_44a8) == 0x44A8);
static_assert(sizeof(BtlMainWork) == 0x4A58);

struct BtlMainManager {
    BtlMainWork* work;       // +0x00
    void* buf_a;             // +0x04
    void* buf_b;             // +0x08
};
static_assert(offsetof(BtlMainManager, work) == 0x00);
static_assert(offsetof(BtlMainManager, buf_a) == 0x04);
static_assert(offsetof(BtlMainManager, buf_b) == 0x08);

struct BtlInitParams {
    s8 mode_flag;            // +0x00
    u8 pad_01;               // +0x01
    s16 val_02;              // +0x02
    s16 val_04;              // +0x04
    s16 val_06;              // +0x06
    s16 val_08;              // +0x08
    s16 val_0a;              // +0x0A
    u8 val_0c;               // +0x0C
    u8 pad_0d;               // +0x0D
    s16 val_0e;              // +0x0E
    s16 val_10;              // +0x10
};
static_assert(sizeof(BtlInitParams) == 0x12);

constexpr u32 kBtlMainManagerAddr = 0x00435D90u;
constexpr u32 kBufASize = 0x97E8u;
constexpr u32 kBufBSize = 0x104Au;

constexpr u32 kBtlMainCalcAddr = 0x001B55F0u;
constexpr u32 kBtlMainDtorAddr = 0x0020EEE8u;
constexpr u32 kBtlMainNoopUpAddr = 0x001E49C4u;
constexpr u32 kBtlMainNoopDownAddr = 0x0020F23Cu;
constexpr u32 kBtlMainDrawUpAddr = 0x001E49CCu;
constexpr u32 kBtlMainDrawDownAddr = 0x0020F244u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline u32 camp_func_002a8a08() {
    return reinterpret_cast<u32 (*)()>(0x002A8A08u)();
}

inline void ui_func_002bcf58(void* dst, u32 arg1, u32 size) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002BCF58u)(dst, arg1, size);
}

inline u32 battle_func_00282e54() {
    return reinterpret_cast<u32 (*)()>(0x00282E54u)();
}

inline void engine_func_002c5ff4(void* dst, u32 arg1, u32 size) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002C5FF4u)(dst, arg1, size);
}

inline void btlMain_Setup(BtlMainWork* work) {
    reinterpret_cast<void (*)(BtlMainWork*)>(0x001B6A98u)(work);
}

inline void* engine_func_002c5978(
    const char* name,
    u32 priority,
    u32 a2,
    u32 a3,
    u32 calc_fn,
    u32 dtor_fn,
    BtlMainWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, BtlMainWork*)>(0x002C5978u)(
        name, priority, a2, a3, calc_fn, dtor_fn, work);
}

inline void camp_func_002c4c00(
    const char* name,
    u32 priority,
    u32 a2,
    u32 a3,
    u32 draw_fn,
    u32 a5,
    u32 a6,
    void* parent_proc) {
    reinterpret_cast<void (*)(
        const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, priority, a2, a3, draw_fn, a5, a6, parent_proc);
}

} // namespace

extern "C" void h18_001b0cb0_candidate(void* arg0, s32 arg1) {
    auto* const mgr = reinterpret_cast<BtlMainManager*>(
        static_cast<std::uintptr_t>(kBtlMainManagerAddr));

    auto* const work = static_cast<BtlMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BtlMainWork), 1u));
    mgr->work = work;

    mgr->buf_a = AsdMem_Alloc(0x100u, 0x100u, 0u, kBufASize, 1u);
    ui_func_002bcf58(mgr->buf_a, camp_func_002a8a08(), kBufASize);

    mgr->buf_b = AsdMem_Alloc(0x100u, 0x100u, 0u, kBufBSize, 1u);
    engine_func_002c5ff4(mgr->buf_b, battle_func_00282e54(), kBufBSize);

    btlMain_Setup(work);

    if (arg0 != nullptr && arg1 > 0) {
        if (arg1 == 4) {
            work->unk_c0 = *static_cast<const s32*>(arg0);
        } else if (arg1 == 0x12) {
            const auto* const params = static_cast<const BtlInitParams*>(arg0);
            if (params->mode_flag != 0) {
                work->unk_c4 = params->val_02;
            } else {
                work->unk_c0 = params->val_02;
            }
            work->unk_13c = params->val_04;
            work->unk_140 = params->val_06;
            work->unk_144 = params->val_08;
            work->unk_148 = params->val_0a;
            work->unk_14c = (params->mode_flag == 0) ? params->val_0c : 0u;
            work->unk_150 = params->val_0e;
            work->unk_154 = params->val_10;
        }
    } else {
        if (mgr->work != nullptr) {
            mgr->work->unk_68 = 1u;
        }
        work->flags_44a8 |= 0x202u;
    }

    work->unk_60 = 0u;

    void* const proc = engine_func_002c5978(
        "BTLMAIN C", 2u, 0u, 0u, kBtlMainCalcAddr, kBtlMainDtorAddr, mgr->work);
    work->proc = proc;

    camp_func_002c4c00("BTLMAIN U", 0x73u, 0u, 0u, kBtlMainNoopUpAddr, 0u, 0u, work->proc);
    camp_func_002c4c00("BTLMAIN D", 0xE6u, 0u, 0u, kBtlMainNoopDownAddr, 0u, 0u, work->proc);
    camp_func_002c4c00("BTLFADE UL", 0x80u, 0u, 0u, kBtlMainDrawUpAddr, 0u, 0u, work->proc);
    camp_func_002c4c00("BTLFADE UR", 0xDEu, 0u, 0u, kBtlMainDrawUpAddr, 0u, 0u, work->proc);
    camp_func_002c4c00("BTLFADE D", 0xE9u, 0u, 0u, kBtlMainDrawDownAddr, 0u, 0u, work->proc);
}
