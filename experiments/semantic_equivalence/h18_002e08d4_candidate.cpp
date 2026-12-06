#include "types.h"
#include "camp/title_flow.h"

extern "C" {
extern smt4::camp::TerminalMainWork* g_TerminalMainWork;  // 0x00432CE0
extern u8* g_AsdGpuState;                                 // 0x0044EA00

u32 engine_func_00286834(u32 a0, f32 f0);                  // 0x00286834
u32 ui_func_002c5f7c(s32 mode, s32 sub_mode);              // 0x002c5f7c
u32 battle_func_002c5fa4(u32 a0, u32 a1, u32 a2);          // 0x002c5fa4
void engine_func_00281adc(u32 handle);                     // 0x00281adc
}

namespace {

using FlushFn = void (*)(u32);

struct TerminalDrawSlot {
    u32 field_00;
    u32 handle;
    u8 active;
    u8 pad_09[3];
};
static_assert(sizeof(TerminalDrawSlot) == 0x0C);

inline void PushGpuStack(u8* stack, u32 val) {
    u32 count = *reinterpret_cast<u32*>(stack);
    const u32 prev = *reinterpret_cast<const u32*>(stack + 8 + count * 4);
    ++count;
    *reinterpret_cast<u32*>(stack) = count;
    *reinterpret_cast<u32*>(stack + 8 + count * 4) = val;
    if (stack[0x18] != 0 || prev != val) {
        reinterpret_cast<FlushFn>(*reinterpret_cast<const uintptr_t*>(stack + 0x1C))(val);
        stack[0x18] = 0;
    }
}

inline void PopGpuStack(u8* stack) {
    u32 count = *reinterpret_cast<u32*>(stack);
    const u32 popped = *reinterpret_cast<const u32*>(stack + 8 + count * 4);
    --count;
    *reinterpret_cast<u32*>(stack) = count;
    const u32 top = *reinterpret_cast<const u32*>(stack + 8 + count * 4);
    if (stack[0x18] != 0 || popped != top) {
        reinterpret_cast<FlushFn>(*reinterpret_cast<const uintptr_t*>(stack + 0x1C))(top);
        stack[0x18] = 0;
    }
}

}  // namespace

extern "C" u32 h18_002e08d4_candidate(void*) {
    smt4::camp::TerminalMainWork* const work = g_TerminalMainWork;
    const u32 state = work->field_10;
    if (state - 1 >= 0x62u) {
        return 0;
    }

    static constexpr u32 kGpuStackOffset0 = 0x126C;
    static constexpr u32 kGpuStackOffset1 = 0x124C;
    static constexpr u32 kGpuStackOffset2 = 0x12AC;

    const u32 val0 = engine_func_00286834(6u, 0.0f);
    PushGpuStack(g_AsdGpuState + kGpuStackOffset0, val0);

    const u32 val1 = ui_func_002c5f7c(1, 0);
    PushGpuStack(g_AsdGpuState + kGpuStackOffset1, val1);

    const u32 val2 = battle_func_002c5fa4(6u, 1u, 0u);
    PushGpuStack(g_AsdGpuState + kGpuStackOffset2, val2);

    const auto* const slots = reinterpret_cast<const TerminalDrawSlot*>(
        reinterpret_cast<const u8*>(work) + 0x564);
    for (u32 i = 0; i < 4; ++i) {
        if (slots[i].active != 0) {
            engine_func_00281adc(slots[i].handle);
        }
    }

    PopGpuStack(g_AsdGpuState + kGpuStackOffset2);
    PopGpuStack(g_AsdGpuState + kGpuStackOffset1);
    PopGpuStack(g_AsdGpuState + kGpuStackOffset0);
    return 0;
}
