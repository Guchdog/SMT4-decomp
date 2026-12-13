#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct RenderStateSlot {
    u32 index;                    // +0x00
    u32 pad_04;                   // +0x04
    u32 entries[4];               // +0x08..+0x17
    u8 dirty_flag;                // +0x18
    u8 pad_19[3];                 // +0x19..+0x1B
    void (*callback)(u32 value);  // +0x1C
};
static_assert(offsetof(RenderStateSlot, index) == 0x00);
static_assert(offsetof(RenderStateSlot, entries) == 0x08);
static_assert(offsetof(RenderStateSlot, dirty_flag) == 0x18);
static_assert(offsetof(RenderStateSlot, callback) == 0x1C);

struct ResultWork {
    u8 pad_00[0x20];              // +0x00..+0x1F
    u8 slot_20[1];                // +0x20: slot arg for 0x002bef7c / 0x002bef70
    u8 pad_21[0x73C - 0x21];      // +0x21..+0x73B
    u8 pad_73c[0x20];             // +0x73C..+0x75B
    f32 alpha_75c;                // +0x75C (+0x73C + 0x20)
    u8 pad_760[0x7C6 - 0x760];    // +0x760..+0x7C5
    s8 flag_7c6;                  // +0x7C6 (+0x73C + 0x8A)
    u8 pad_7c7[0x352C - 0x7C7];   // +0x7C7..+0x352B
    s32 state;                    // +0x352C
    s32 pad_3530;                 // +0x3530
    s32 sub_mode;                 // +0x3534
    u8 pad_3538[0x3544 - 0x3538]; // +0x3538..+0x3543
    s32 step_counter;             // +0x3544
};
static_assert(offsetof(ResultWork, slot_20) == 0x20);
static_assert(offsetof(ResultWork, alpha_75c) == 0x75C);
static_assert(offsetof(ResultWork, flag_7c6) == 0x7C6);
static_assert(offsetof(ResultWork, state) == 0x352C);
static_assert(offsetof(ResultWork, sub_mode) == 0x3534);
static_assert(offsetof(ResultWork, step_counter) == 0x3544);

struct ResultManager {
    ResultWork* work;             // +0x00
};

constexpr u32 kResultManagerAddr = 0x0044DC20u;
constexpr u32 kAsdGpuStatePtrAddr = 0x0044EA00u;
constexpr u32 kSlot124COffset = 0x124Cu;
constexpr u32 kSlot12ACOffset = 0x12ACu;

inline ResultWork* get_result_work() {
    return reinterpret_cast<ResultManager*>(
        static_cast<std::uintptr_t>(kResultManagerAddr))
        ->work;
}

inline u8* get_gpu_state() {
    return *reinterpret_cast<u8* const*>(
        static_cast<std::uintptr_t>(kAsdGpuStatePtrAddr));
}

inline RenderStateSlot* gpu_slot(u8* gpu_state, u32 offset) {
    return reinterpret_cast<RenderStateSlot*>(gpu_state + offset);
}

inline void push_slot(RenderStateSlot* slot, u32 value) {
    const u32 idx = slot->index;
    const u32 next = idx + 1u;
    const u32 prev = slot->entries[idx];
    slot->index = next;
    slot->entries[next] = value;
    if (slot->dirty_flag != 0u || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0u;
    }
}

inline void pop_slot(RenderStateSlot* slot) {
    const u32 idx = slot->index;
    const u32 prev_idx = idx - 1u;
    const u32 cur = slot->entries[idx];
    slot->index = prev_idx;
    const u32 restored = slot->entries[prev_idx];
    if (slot->dirty_flag != 0u || cur != restored) {
        slot->callback(restored);
        slot->dirty_flag = 0u;
    }
}

inline void set_slot(RenderStateSlot* slot, u32 value) {
    const u32 idx = slot->index;
    const u32 prev = slot->entries[idx];
    slot->entries[idx] = value;
    if (slot->dirty_flag != 0u || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0u;
    }
}

// External callee wrappers (pinned code.bin VAs)
inline s32 call_script_vm_00296cbc(ResultWork* work) {
    return reinterpret_cast<s32 (*)(ResultWork*)>(0x00296CBCu)(work);
}

inline void call_ui_002c3ba8(u8* gpu_state) {
    reinterpret_cast<void (*)(u8*)>(0x002C3BA8u)(gpu_state);
}

inline u32 call_ui_002c5f7c(u32 a0, u32 a1) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002C5F7Cu)(a0, a1);
}

inline u32 call_battle_002c5fa4(u32 a0, u32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a0, a1, a2);
}

inline void call_ui_002bf460(u32 a0, u32 a1, u32 a2, u32 a3, s32 a4, u32 a5) {
    reinterpret_cast<void (*)(u32, u32, u32, u32, s32, u32)>(0x002BF460u)(
        a0, a1, a2, a3, a4, a5);
}

inline void call_ui_002bf710(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}

inline u32 call_ui_002bef7c(void* slot) {
    return reinterpret_cast<u32 (*)(void*)>(0x002BEF7Cu)(slot);
}

inline u32 call_shop_002bef70(void* slot) {
    return reinterpret_cast<u32 (*)(void*)>(0x002BEF70u)(slot);
}

inline void call_ui_shop_inventory_catalog(ResultWork* work, u32 a1, u32 a2) {
    reinterpret_cast<void (*)(ResultWork*, u32, u32)>(0x003B35A8u)(work, a1, a2);
}

inline void call_ui_002c1b64(u8* gpu_state) {
    reinterpret_cast<void (*)(u8*)>(0x002C1B64u)(gpu_state);
}

inline void call_ui_002c1abc(u8* gpu_state) {
    reinterpret_cast<void (*)(u8*)>(0x002C1ABCu)(gpu_state);
}

} // namespace

extern "C" s32 h18_001a15b0_candidate(void* task_ctx) {
    (void)task_ctx;
    ResultWork* const work = get_result_work();
    if (work == nullptr) {
        return 0;
    }
    if (call_script_vm_00296cbc(work) == 0) {
        return 0;
    }

    call_ui_002c3ba8(get_gpu_state());

    const u32 initial_mode = call_ui_002c5f7c(1u, 0u);
    push_slot(gpu_slot(get_gpu_state(), kSlot124COffset), initial_mode);

    if (work->state == 0x0C && work->sub_mode == 5 && work->flag_7c6 == 0) {
        if (work->step_counter < 0x10) {
            s32 y = -30 * work->step_counter;
            if (y < -240) {
                y = -240;
            }
            const u32 mode1 = call_battle_002c5fa4(6u, 1u, 0u);
            set_slot(gpu_slot(get_gpu_state(), kSlot12ACOffset), mode1);

            if (y > -240) {
                call_ui_002bf460(2u, 0x28u, 0x113u, 0u, y, 0xF1u);
            }
            call_ui_002bf460(2u, 0x28u, 0x114u, 0u, y + 0xF0, 0xF1u);

            const u32 mode7 = call_battle_002c5fa4(6u, 7u, 0u);
            set_slot(gpu_slot(get_gpu_state(), kSlot12ACOffset), mode7);
        }

        if (work->step_counter > 8) {
            call_ui_002bf710(work->alpha_75c);
            call_ui_002bf460(2u, 0x28u, 0x115u, 0u, 0, 0xF2u);
            call_ui_002bf710(1.0f);
        }
    }

    pop_slot(gpu_slot(get_gpu_state(), kSlot124COffset));

    const s32 state = work->state;
    if (state >= 9) {
        return 0;
    }

    if (state != 0) {
        const u32 catalog_mode = call_ui_002c5f7c(1u, 0u);
        push_slot(gpu_slot(get_gpu_state(), kSlot124COffset), catalog_mode);

        const u32 a1 = call_ui_002bef7c(work->slot_20);
        const u32 a2 = call_shop_002bef70(work->slot_20);
        call_ui_shop_inventory_catalog(work, a1, a2);

        pop_slot(gpu_slot(get_gpu_state(), kSlot124COffset));
    }

    const u32 final_mode = call_battle_002c5fa4(6u, 7u, 0u);
    set_slot(gpu_slot(get_gpu_state(), kSlot12ACOffset), final_mode);
    call_ui_002c1b64(get_gpu_state());
    call_ui_002c1abc(get_gpu_state());
    return 0;
}
