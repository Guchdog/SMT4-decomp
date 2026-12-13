#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct RenderTargetStack {
    u32 top;                          // +0x00
    u32 pad_04;                       // +0x04
    void* entries[4];                 // +0x08..+0x14
    u8 dirty;                         // +0x18
    u8 pad_19[3];                     // +0x19..+0x1B
    void (*on_change)(void* target);  // +0x1C
};
static_assert(offsetof(RenderTargetStack, top) == 0x00);
static_assert(offsetof(RenderTargetStack, entries) == 0x08);
static_assert(offsetof(RenderTargetStack, dirty) == 0x18);
static_assert(offsetof(RenderTargetStack, on_change) == 0x1C);
static_assert(sizeof(RenderTargetStack) == 0x20);

struct RenderManager {
    u8 pad_00[0x124C];
    RenderTargetStack stack_124c;  // +0x124C
    RenderTargetStack stack_126c;  // +0x126C
    u8 pad_128c[0x20];
    RenderTargetStack stack_12ac;  // +0x12AC
};
static_assert(offsetof(RenderManager, stack_124c) == 0x124C);
static_assert(offsetof(RenderManager, stack_126c) == 0x126C);
static_assert(offsetof(RenderManager, stack_12ac) == 0x12AC);

struct MikadoMainWork {
    u8 pad_00[4];
    u8 field_04;   // +0x04
    u8 state;      // +0x05
    u8 pad_06[2];  // +0x06..+0x07
    u8* ui;        // +0x08
};
static_assert(offsetof(MikadoMainWork, field_04) == 0x04);
static_assert(offsetof(MikadoMainWork, state) == 0x05);
static_assert(offsetof(MikadoMainWork, ui) == 0x08);

struct MikadoMainGlobals {
    u32 pad_00;
    MikadoMainWork* work;  // +0x04
    u32 arg0;              // +0x08
    u32 arg1;              // +0x0C
};
static_assert(offsetof(MikadoMainGlobals, work) == 0x04);
static_assert(offsetof(MikadoMainGlobals, arg0) == 0x08);
static_assert(offsetof(MikadoMainGlobals, arg1) == 0x0C);

struct MikadoInitArg {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    u16 pad_06;
    u32 pad_08;
};
static_assert(offsetof(MikadoInitArg, field_00) == 0x00);
static_assert(offsetof(MikadoInitArg, field_04) == 0x04);
static_assert(sizeof(MikadoInitArg) == 0x0C);

struct NameMainWork {
    u8 pad_00[0x0D];
    u8 field_0d;     // +0x0D
    u8 pad_0e[2];    // +0x0E..+0x0F
    u8 field_10[1];  // +0x10
};
static_assert(offsetof(NameMainWork, field_0d) == 0x0D);
static_assert(offsetof(NameMainWork, field_10) == 0x10);

struct NameMainGlobals {
    u32 pad_00;
    NameMainWork* work;  // +0x04
};
static_assert(offsetof(NameMainGlobals, work) == 0x04);

struct QcMainWork {
    u8 pad_00[0x18];
    u8 field_18;     // +0x18
    u8 field_19;     // +0x19
    u8 pad_1a[2];    // +0x1A..+0x1B
    void* field_1c;  // +0x1C
};
static_assert(offsetof(QcMainWork, field_18) == 0x18);
static_assert(offsetof(QcMainWork, field_19) == 0x19);
static_assert(offsetof(QcMainWork, field_1c) == 0x1C);

struct QcMainGlobals {
    u32 pad_00;
    QcMainWork* work;  // +0x04
};
static_assert(offsetof(QcMainGlobals, work) == 0x04);

struct ShopMainWork {
    u8 pad_00[5];
    u8 state;        // +0x05
    u8 pad_06[0x12];
    void* field_18;  // +0x18
};
static_assert(offsetof(ShopMainWork, state) == 0x05);
static_assert(offsetof(ShopMainWork, field_18) == 0x18);

struct TmnlDrawSlot {
    void* ptr;   // +0x00
    u8 active;   // +0x04
    u8 pad[3];   // +0x05..+0x07
    u32 pad_08;  // +0x08
};
static_assert(sizeof(TmnlDrawSlot) == 0x0C);
static_assert(offsetof(TmnlDrawSlot, active) == 0x04);

struct TmnlMainWork {
    u8 pad_00[0x10];
    u32 state;               // +0x10
    u8 pad_14[0x554];
    TmnlDrawSlot slots[4];   // +0x568..+0x597
};
static_assert(offsetof(TmnlMainWork, state) == 0x10);
static_assert(offsetof(TmnlMainWork, slots) == 0x568);

constexpr u32 kMikadoMainGlobalsAddr = 0x0044CFD0u;
constexpr u32 kMikadoUiVtableAddr = 0x004221D8u;
constexpr u32 kNameMainGlobalsAddr = 0x0044D180u;
constexpr u32 kQcMainGlobalsAddr = 0x0044DB88u;
constexpr u32 kShopMainWorkPtrAddr = 0x0044E050u;
constexpr u32 kTmnlMainWorkPtrAddr = 0x00432CE0u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;

template <typename Fn>
inline Fn fn_at(u32 addr) {
    return reinterpret_cast<Fn>(static_cast<uintptr_t>(addr));
}

inline void push_render_target(RenderTargetStack* stack, void* target) {
    const u32 prev_top = stack->top;
    void* const prev_target = stack->entries[prev_top];
    const u32 next_top = prev_top + 1u;
    stack->top = next_top;
    stack->entries[next_top] = target;
    if (stack->dirty != 0u || prev_target != target) {
        stack->on_change(target);
        stack->dirty = 0u;
    }
}

inline void pop_render_target(RenderTargetStack* stack) {
    const u32 prev_top = stack->top;
    void* const prev_target = stack->entries[prev_top];
    const u32 next_top = prev_top - 1u;
    stack->top = next_top;
    void* const next_target = stack->entries[next_top];
    if (stack->dirty != 0u || prev_target != next_target) {
        stack->on_change(next_target);
        stack->dirty = 0u;
    }
}

}  // namespace

extern "C" s32 h18_001fdf4c_mikado_draw_up(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<MikadoMainGlobals*>(static_cast<uintptr_t>(kMikadoMainGlobalsAddr));
    MikadoMainWork* const work = globals->work;

    switch (work->state) {
    case 0: {
        u8* mem = fn_at<u8* (*)(u32)>(0x002C23F8u)(0xEB0u);
        if (mem != nullptr) {
            mem[0x00] = 0u;
            mem[0x10] = 0u;
            *reinterpret_cast<u32*>(mem + 0x20) = 0u;
            u8* const p1 = fn_at<u8* (*)(void*)>(0x0025503Cu)(mem + 0x3C);
            u8* const p2 = fn_at<u8* (*)(void*)>(0x0025503Cu)(p1 + 6);
            u8* const p3 = fn_at<u8* (*)(void*)>(0x0028757Cu)(p2 + 0x5A);
            *reinterpret_cast<u32*>(p3 + 0x74) = kMikadoUiVtableAddr;
            mem = p3 - 0x9C;
        }
        work->ui = mem;
        fn_at<void (*)()>(0x003B8378u)();
        MikadoInitArg arg{};
        fn_at<void* (*)(void*)>(0x0025503Cu)(&arg);
        arg.field_00 = static_cast<u16>(globals->arg0);
        arg.field_04 = static_cast<u16>(globals->arg1);
        fn_at<void (*)(void*, void*)>(0x003BA954u)(work->ui, &arg);
        work->state = 1u;
        return 0;
    }
    case 1: {
        fn_at<void (*)(void*)>(0x003BB61Cu)(work->ui);
        if (work->ui[0x24] != 0u) {
            work->state = 2u;
        }
        return 0;
    }
    case 2: {
        work->state = 3u;
        u8* ui = work->ui;
        work->field_04 = 1u;
        if (ui != nullptr) {
            fn_at<void (*)(void*)>(0x002A7B7Cu)(ui);
            ui = work->ui;
            if (ui != nullptr) {
                u8* const base = fn_at<u8* (*)(void*)>(0x00263E60u)(ui + 0x110) - 0x110;
                fn_at<void (*)(void*)>(0x002B2520u)(base);
            }
            work->ui = nullptr;
        }
        return 0;
    }
    case 3:
        return -1;
    default:
        return 0;
    }
}

extern "C" s32 h18_001fe08c_name_draw_up(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<NameMainGlobals*>(static_cast<uintptr_t>(kNameMainGlobalsAddr));
    NameMainWork* const work = globals->work;
    if (work->field_0d == 1u) {
        fn_at<void (*)(void*)>(0x00398DC4u)(work->field_10);
    }
    return 0;
}

extern "C" s32 h18_001fe0b4_qc_draw_up_0(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<QcMainGlobals*>(static_cast<uintptr_t>(kQcMainGlobalsAddr));
    QcMainWork* const work = globals->work;
    work->field_18 = 1u;
    if (work->field_1c != nullptr) {
        fn_at<void (*)(void*)>(0x002A72FCu)(work->field_1c);
        fn_at<void (*)(void*)>(0x002B2520u)(work->field_1c);
        work->field_1c = nullptr;
    }
    return fn_at<s32 (*)(s32)>(0x002C583Cu)(0);
}

extern "C" s32 h18_001fe0f8_qc_draw_up_1(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<QcMainGlobals*>(static_cast<uintptr_t>(kQcMainGlobalsAddr));
    QcMainWork* const work = globals->work;
    const u8 mode = work->field_19;
    if ((mode == 1u || mode == 3u || mode == 4u) && work != nullptr && work->field_1c != nullptr) {
        fn_at<void (*)(void*)>(0x00384CE8u)(work->field_1c);
    }
    return 0;
}

extern "C" s32 h18_001fe134_qc_draw_up_2(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<QcMainGlobals*>(static_cast<uintptr_t>(kQcMainGlobalsAddr));
    QcMainWork* const work = globals->work;
    if (work != nullptr && work->field_1c != nullptr) {
        fn_at<void (*)(void*)>(0x00384DC8u)(work->field_1c);
    }
    return 0;
}

extern "C" s32 h18_001fe15c_shop_draw_up(void* task_ctx) {
    (void)task_ctx;
    ShopMainWork* const work = *reinterpret_cast<ShopMainWork* const*>(static_cast<uintptr_t>(kShopMainWorkPtrAddr));
    const u8 state = work->state;
    if ((state == 0u || state == 1u || state == 2u) && work != nullptr && work->field_18 != nullptr) {
        fn_at<void (*)(void*)>(0x003A31A4u)(work->field_18);
    }
    return 0;
}

extern "C" s32 h18_001fe198_tmnl_draw_up(void* task_ctx) {
    (void)task_ctx;
    TmnlMainWork* const work = *reinterpret_cast<TmnlMainWork* const*>(static_cast<uintptr_t>(kTmnlMainWorkPtrAddr));
    if (work->state - 1u >= 0x62u) {
        return 0;
    }

    auto* const volatile* const mgr_ptr =
        reinterpret_cast<RenderManager* const volatile*>(static_cast<uintptr_t>(kRenderManagerPtrAddr));

    using Fn286834 = __attribute__((pcs("aapcs-vfp"))) void* (*)(u32, float);
    RenderManager* mgr = *mgr_ptr;
    void* const target_b = fn_at<Fn286834>(0x00286834u)(6u, 0.0f);
    push_render_target(&mgr->stack_126c, target_b);

    mgr = *mgr_ptr;
    void* const target_a = fn_at<void* (*)(u32, u32)>(0x002C5F7Cu)(1u, 0u);
    push_render_target(&mgr->stack_124c, target_a);

    mgr = *mgr_ptr;
    void* const target_c = fn_at<void* (*)(u32, u32, u32)>(0x002C5FA4u)(6u, 1u, 0u);
    push_render_target(&mgr->stack_12ac, target_c);

    for (s32 i = 0; i < 4; ++i) {
        if (work->slots[i].active != 0u) {
            fn_at<void (*)(void*)>(0x00281ADCu)(work->slots[i].ptr);
        }
    }

    pop_render_target(&(*mgr_ptr)->stack_12ac);
    pop_render_target(&(*mgr_ptr)->stack_124c);
    pop_render_target(&(*mgr_ptr)->stack_126c);

    return 0;
}
