#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct S4PlayerHeap {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u8 field_10;
    u8 pad_11[7];
};
static_assert(offsetof(S4PlayerHeap, field_08) == 0x08);
static_assert(offsetof(S4PlayerHeap, field_0C) == 0x0C);
static_assert(offsetof(S4PlayerHeap, field_10) == 0x10);
static_assert(sizeof(S4PlayerHeap) == 0x18);

struct S4Player {
    u32 lock;           // +0x000
    u32 field_04;       // +0x004
    u32 field_08;       // +0x008
    u32 field_0c;       // +0x00C
    u8 flag_10;         // +0x010
    u8 flag_11;         // +0x011
    u8 pad_12[0x02];    // +0x012..+0x014
    u32 source;         // +0x014
    void* data;         // +0x018
    u32 field_1c;       // +0x01C
    u8 sync[0x08];      // +0x020
    u8 thread[0x08];    // +0x028
    u8 pad_30[0x100];   // +0x030..+0x130
    u32 field_130;      // +0x130
    u32 field_134;      // +0x134
    u32 field_138;      // +0x138
    u32 field_13c;      // +0x13C
    u32 field_140;      // +0x140
    u32 field_144;      // +0x144
    u32 field_148;      // +0x148
    u32 field_14c;      // +0x14C
    u32 field_150;      // +0x150
    u32 field_154;      // +0x154
    u8 decoder[0x60];   // +0x158
    void* frame;        // +0x1B8
    void* frame_arg;    // +0x1BC
    void* frame_arg2;   // +0x1C0
    u32 field_1c4;      // +0x1C4
    u8 pad_1c8[0x120];  // +0x1C8..+0x2E8
    u32 field_2e8;      // +0x2E8
    u8 pad_2ec[0x180];  // +0x2EC..+0x46C
    u32 field_46c;      // +0x46C
    u32 field_470;      // +0x470
    u32 field_474;      // +0x474
    u32 field_478;      // +0x478
    u32 field_47c;      // +0x47C
    u32 field_480;      // +0x480
    u32 field_484;      // +0x484
    u8 pad_488[0xC0];   // +0x488..+0x548
    u32 field_548;      // +0x548
    u8 flag_54c;        // +0x54C
    u8 pad_54d[0x03];   // +0x54D..+0x550
    u32 field_550;      // +0x550
    u32 field_554;      // +0x554
    u32 field_558;      // +0x558
};
static_assert(offsetof(S4Player, lock) == 0x000);
static_assert(offsetof(S4Player, field_0c) == 0x00C);
static_assert(offsetof(S4Player, flag_10) == 0x010);
static_assert(offsetof(S4Player, flag_11) == 0x011);
static_assert(offsetof(S4Player, source) == 0x014);
static_assert(offsetof(S4Player, data) == 0x018);
static_assert(offsetof(S4Player, field_1c) == 0x01C);
static_assert(offsetof(S4Player, sync) == 0x020);
static_assert(offsetof(S4Player, thread) == 0x028);
static_assert(offsetof(S4Player, field_130) == 0x130);
static_assert(offsetof(S4Player, field_140) == 0x140);
static_assert(offsetof(S4Player, field_144) == 0x144);
static_assert(offsetof(S4Player, field_150) == 0x150);
static_assert(offsetof(S4Player, decoder) == 0x158);
static_assert(offsetof(S4Player, frame) == 0x1B8);
static_assert(offsetof(S4Player, frame_arg) == 0x1BC);
static_assert(offsetof(S4Player, frame_arg2) == 0x1C0);
static_assert(offsetof(S4Player, field_1c4) == 0x1C4);
static_assert(offsetof(S4Player, field_2e8) == 0x2E8);
static_assert(offsetof(S4Player, field_46c) == 0x46C);
static_assert(offsetof(S4Player, field_470) == 0x470);
static_assert(offsetof(S4Player, field_480) == 0x480);
static_assert(offsetof(S4Player, field_484) == 0x484);
static_assert(offsetof(S4Player, field_548) == 0x548);
static_assert(offsetof(S4Player, flag_54c) == 0x54C);
static_assert(offsetof(S4Player, field_550) == 0x550);
static_assert(offsetof(S4Player, field_558) == 0x558);
static_assert(sizeof(S4Player) == 0x55C);

struct S4PlayerGlobal {
    void* work_buffer;
    S4PlayerHeap* heap;
};
static_assert(offsetof(S4PlayerGlobal, work_buffer) == 0x00);
static_assert(offsetof(S4PlayerGlobal, heap) == 0x04);
static_assert(sizeof(S4PlayerGlobal) == 0x08);

struct S4ThreadDesc {
    u32 count;
    u32 fn0;
    u32 fn1;
    u32 fn2;
};
static_assert(sizeof(S4ThreadDesc) == 0x10);

constexpr u32 kS4PlayerGlobalAddr = 0x0044D158u;
constexpr u32 kS4PlayerThreadEntryAddr = 0x0034FDA4u;
constexpr u32 kS4PlayerDesc0Addr = 0x003F7110u;
constexpr u32 kS4PlayerDesc1Addr = 0x003F7228u;
constexpr u32 kS4PlayerDesc2Addr = 0x003F71C4u;

inline void AsdDecoder_Reset(void* decoder) {
    reinterpret_cast<void (*)(void*)>(0x0034EF48u)(decoder);
}

inline void AsdSync_Init(void* sync, u32 flag) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C541Cu)(sync, flag);
}

inline void AsdPlayer_InitLock(S4Player* player) {
    reinterpret_cast<void (*)(S4Player*)>(0x002C3B00u)(player);
}

inline void AsdSync_Signal(void* sync) {
    reinterpret_cast<void (*)(void*)>(0x002C4244u)(sync);
}

inline void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, a4, flag);
}

inline S4PlayerHeap* AsdMemory_AllocHeap(u32 size) {
    return reinterpret_cast<S4PlayerHeap* (*)(u32)>(0x002C23F8u)(size);
}

inline void AsdHeap_Init(void* heap, void* buffer, u32 size) {
    reinterpret_cast<void (*)(void*, void*, u32)>(0x002BCF34u)(heap, buffer, size);
}

inline s32 AsdThread_Create(
    void* out,
    const S4ThreadDesc* desc,
    u32 entry,
    S4Player** arg,
    u32 stack_size,
    u32 priority,
    s32 processor,
    u32 arg7) {
    return reinterpret_cast<s32 (*)(
        void*, const S4ThreadDesc*, u32, S4Player**, u32, u32, s32, u32)>(0x002BCE50u)(
        out, desc, entry, arg, stack_size, priority, processor, arg7);
}

inline void AsdKernel_AbortOnFailure(s32 result) {
    reinterpret_cast<void (*)(s32)>(0x002C5468u)(result);
}

} // namespace

extern "C" u32 h18_003516a8_candidate(
    S4Player* player,
    u32 source,
    void* data,
    void* frame,
    void* arg4,
    void* arg5) {
    if (source == 0u || data == nullptr || frame == nullptr || arg4 == nullptr) {
        return 0u;
    }

    player->data = data;
    player->frame = frame;
    player->source = source;
    player->frame_arg = arg4;
    player->frame_arg2 = arg5;

    player->field_0c = 0u;
    player->field_558 = 0u;
    player->field_554 = 0u;
    player->field_550 = 0u;
    player->field_548 = 0xFFFFFFFFu;
    player->field_484 = 0u;
    player->field_2e8 = 0u;
    player->field_46c = 0xFFFFFFFFu;
    player->field_1c4 = 0u;
    player->field_474 = 0u;
    player->field_47c = 0u;
    player->field_470 = 0xFFFFFFFFu;
    player->field_478 = 0u;
    player->field_480 = 0u;

    player->flag_54c = 0u;
    player->field_130 = 0u;
    player->field_134 = 0u;
    player->field_1c = 0u;
    player->field_140 = 0u;
    player->field_150 = 0u;
    player->field_154 = 0u;
    player->field_144 = 0u;
    player->field_148 = 0u;
    player->field_14c = 0u;

    AsdDecoder_Reset(player->decoder);
    AsdSync_Init(player->sync, 1u);
    AsdPlayer_InitLock(player);
    AsdSync_Signal(player->sync);

    player->flag_10 = 0u;
    player->flag_11 = 0u;

    void* const work_buffer = AsdWork_Alloc(0x100u, 0x100u, 0u, 0x2000u, 0x1000u, 1u);
    auto* const global = reinterpret_cast<S4PlayerGlobal*>(
        static_cast<std::uintptr_t>(kS4PlayerGlobalAddr));
    global->work_buffer = work_buffer;

    S4PlayerHeap* const heap = AsdMemory_AllocHeap(0x18u);
    if (heap != nullptr) {
        heap->field_00 = 0u;
        heap->field_04 = 0u;
        heap->field_08 = 0u;
        heap->field_0C = 0u;
        heap->field_10 = 0u;
    }
    global->heap = heap;

    AsdHeap_Init(heap, work_buffer, 0x2000u);

    S4Player* thread_arg = player;
    const S4ThreadDesc thread_desc{
        4u,
        kS4PlayerDesc0Addr,
        kS4PlayerDesc1Addr,
        kS4PlayerDesc2Addr,
    };
    const s32 res = AsdThread_Create(
        player->thread,
        &thread_desc,
        kS4PlayerThreadEntryAddr,
        &thread_arg,
        heap->field_08 + heap->field_0C,
        0x11u,
        -2,
        0u);
    if (res < 0) {
        AsdKernel_AbortOnFailure(res);
    }

    return 1u;
}
