#include "types.h"
#include <cstdint>

// Tier 1 Batch R: the 3 uncovered NO_SCRIPT gaps from leaf_batch45_{a,b} and leaf_batch46_a.
// (0x00286928 in leaf_batch45_a.cpp is already validated under H2: docs/function-records/0x00286928.md)

extern "C" u32 query_counter_2bffbc(u32) __asm__("ui_func_002bffbc");
extern "C" u32 query_repeat_2b902c(u32) __asm__("ui_func_002b902c");
extern "C" u32 query_mask_2c17d4(u32) __asm__("ui_func_002c17d4");
extern "C" u32 query_axis_27fbc8(float*, float*, u32) __asm__("script_vm_func_0027fbc8");
extern "C" float query_angle_2820a4(float, float) __asm__("ui_func_002820a4");

// DECOMP_FUNC(0x00254ca8, 840)
extern "C" __attribute__((minsize)) u32 ui_func_00254ca8(u32 id0, u32 id1, u32 mode) {
    u32 first = 0;
    u32 second = 0;
    if (mode == 0) {
        first = query_counter_2bffbc(id0);
        second = query_counter_2bffbc(id1);
    } else if (mode == 1) {
        first = query_repeat_2b902c(id0);
        second = query_repeat_2b902c(id1);
        if (query_mask_2c17d4(id0) && query_mask_2c17d4(id1)) second = 0;
    } else if (mode == 2) {
        first = query_mask_2c17d4(id0);
        second = query_mask_2c17d4(id1);
    }
    const u32 base = first | second;
    const u32 selector = (id0 >= 12 && id0 <= 15) ? 1 :
                         (id1 >= 12 && id1 <= 15) ? 2 : 0;
    if (!selector) return base;
    auto calibration = reinterpret_cast<volatile s16*>(0x00465278u);
    if (!*reinterpret_cast<volatile u8*>(0x00465288u)) return base;
    if (!query_mask_2c17d4(14) && !query_mask_2c17d4(15) &&
        !query_mask_2c17d4(12) && !query_mask_2c17d4(13)) return base;

    float x;
    float y;
    query_axis_27fbc8(&x, &y, 0);
    float angle = query_angle_2820a4(x, y) * 57.2957763671875f;
    if (angle < 0.0f) angle += 360.0f;
    if (x == 0.0f && y == 0.0f) return base;

    bool suppress = false;
    if (query_mask_2c17d4(14)) {
        const s32 a = calibration[0];
        const s32 b = calibration[1];
        if (static_cast<float>(a - b) + 360.0f > angle ||
            static_cast<s32>(__builtin_bit_cast(u32, angle)) >= static_cast<s32>(0x43b40000u)) {
            suppress = static_cast<float>(a) > angle || static_cast<float>(a + b) <= angle;
        }
    } else if (query_mask_2c17d4(15)) {
        const s32 a = calibration[2];
        const s32 b = calibration[3];
        suppress = static_cast<float>(a - b) > angle || static_cast<float>(a + b) <= angle;
    } else if (query_mask_2c17d4(12)) {
        const s32 a = calibration[4];
        const s32 b = calibration[5];
        suppress = static_cast<float>(a - b) > angle || static_cast<float>(a + b) <= angle;
    } else if (query_mask_2c17d4(13)) {
        const s32 a = calibration[6];
        const s32 b = calibration[7];
        suppress = static_cast<float>(a - b) > angle || !(static_cast<float>(a + b) > angle);
    } else {
        suppress = true;
    }
    if (suppress) {
        if (selector == 1) first = 0;
        else second = 0;
    }
    return first | second;
}

// DECOMP_FUNC(0x002b8d24, 360)
extern "C" __attribute__((minsize)) uint32_t battle_func_002b8d24(uint8_t* object, uint32_t selector) {
    using Reset = uint8_t* (*)(uint8_t*, uint32_t, uint32_t);
    using Process = uint32_t (*)(uint8_t*, uint32_t);
    using SetByte = uint8_t* (*)(uint8_t*, uint32_t);
    auto reset = reinterpret_cast<Reset>(0x002af854);
    auto process = reinterpret_cast<Process>(0x002bf030);
    auto set_byte = reinterpret_cast<SetByte>(0x001384f0);
    if (selector >= 19) return reinterpret_cast<uint32_t>(object);
    if (selector == 1 || selector == 10)
        return reinterpret_cast<uint32_t>(reset(object + 0xc4, 2, 0));
    if ((selector >= 2 && selector <= 5) || selector >= 16) {
        reset(object + 0xc4, 2, 0);
        reset(object + 0x1dc, 2, 0);
        return reinterpret_cast<uint32_t>(set_byte(object + 0x150, 0));
    }
    if (selector == 6) {
        auto value = *reinterpret_cast<uint32_t*>(object + 0xe4);
        if (value != 0x3f800000) return value;
        return reinterpret_cast<uint32_t>(reset(object + 0xc4, 2, 0));
    }
    if (selector >= 7 && selector <= 9) {
        reset(object + 0xc4, 2, 0);
        return reinterpret_cast<uint32_t>(reset(object + 0x40c, 2, 0));
    }
    if (selector == 11) {
        process(object + 0xc4, 7);
        process(object + 0x268, 7);
        return reinterpret_cast<uint32_t>(set_byte(object + 0x380, 0));
    }
    if (selector == 12) {
        for (uint32_t i = 0; i < 5; ++i)
            if (object[0x37 + i]) reset(object + 0x498 + i * 140, 5, 0);
        *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
        return 0;
    }
    return reinterpret_cast<uint32_t>(object);
}

extern "C" u32 ui_func_002c5f7c(u32 mode, u32 sub_mode);
extern "C" u32 ui_func_002c5218();
extern "C" void func_00288310(void* gpu_state);
extern "C" void ui_func_002c5188(void* gpu_state, u32 val);
extern "C" void func_0024a9d4(u32 mode, u32 flag);
extern "C" void func_0024c564(u32 val);
extern "C" void engine_func_00281adc(u32 val);
extern "C" void ui_func_002c1abc(void* gpu_state);
extern "C" void ui_func_002c1b64(void* gpu_state);

struct UiRenderStack {
    u32 depth;
    u32 unk_04;
    u32 entries[4];
    u8 callback_flag;
    u8 pad[3];
    void (*callback)();
};

static inline void UiRenderStack_Push(UiRenderStack* stack, u32 new_val) {
    u32 depth = stack->depth;
    u32 prev_val = stack->entries[depth];
    u32 new_depth = depth + 1;
    stack->depth = new_depth;
    stack->entries[new_depth] = new_val;
    if (stack->callback_flag != 0 || prev_val != new_val) {
        if (stack->callback) {
            stack->callback();
        }
        stack->callback_flag = 0;
    }
}

static inline void UiRenderStack_Pop(UiRenderStack* stack) {
    u32 depth = stack->depth;
    u32 prev_val = stack->entries[depth];
    u32 new_depth = depth - 1;
    stack->depth = new_depth;
    u32 new_val = stack->entries[new_depth];
    if (stack->callback_flag != 0 || prev_val != new_val) {
        if (stack->callback) {
            stack->callback();
        }
        stack->callback_flag = 0;
    }
}

// DECOMP_FUNC(0x002e1b90, 596)
extern "C" void ui_func_002e1b90() {
    u8* gpu_state = *reinterpret_cast<u8**>(0x0044ea00);
    auto* stack0 = reinterpret_cast<UiRenderStack*>(gpu_state + 0x11ec);
    auto* stack1 = reinterpret_cast<UiRenderStack*>(gpu_state + 0x124c);
    auto* stack2 = reinterpret_cast<UiRenderStack*>(gpu_state + 0x12ac);

    UiRenderStack_Push(stack0, 0);
    UiRenderStack_Push(stack1, ui_func_002c5f7c(1, 0));
    UiRenderStack_Push(stack2, stack2->entries[stack2->depth]);

    u8* state_obj = reinterpret_cast<u8*>(0x0044ea80);
    if (*state_obj != 0) {
        func_00288310(gpu_state);
    } else {
        ui_func_002c5188(gpu_state, ui_func_002c5218());
    }

    func_0024a9d4(2, 1);

    u32 val_20 = *reinterpret_cast<u32*>(state_obj + 0x20);
    if (val_20 != 0) {
        func_0024c564(val_20);
    }

    u32 val_10 = *reinterpret_cast<u32*>(state_obj + 0x10);
    if (val_10 != 0) {
        engine_func_00281adc(val_10);
    }

    u32 val_2c = *reinterpret_cast<u32*>(state_obj + 0x2c);
    if (val_2c != 0) {
        func_0024c564(val_2c);
    }

    ui_func_002c1abc(gpu_state);
    ui_func_002c1b64(gpu_state);

    UiRenderStack_Pop(stack0);
    UiRenderStack_Pop(stack1);
    UiRenderStack_Pop(stack2);
}
