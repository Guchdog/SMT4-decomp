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
    RenderTargetStack target_stack;  // +0x124C
};
static_assert(offsetof(RenderManager, target_stack) == 0x124C);

struct BtlMainWork {
    u8 pad_00[0x4A0C];
    void* draw_up_target;  // +0x4A0C
};
static_assert(offsetof(BtlMainWork, draw_up_target) == 0x4A0C);

constexpr u32 kGlobal00435D00Addr = 0x00435D00u;
constexpr u32 kBtlMainWorkPtrAddr = 0x00435D90u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;

inline void* ui_func_002c0ac8(void* task_ctx) {
    return reinterpret_cast<void* (*)(void*)>(0x002C0AC8u)(task_ctx);
}

inline s32 engine_func_003dd3d0(void* obj, void* arg) {
    return reinterpret_cast<s32 (*)(void*, void*)>(0x003DD3D0u)(obj, arg);
}

inline void* ui_func_002c5f7c(u32 target_id, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32)>(0x002C5F7Cu)(target_id, flag);
}

inline void ui_func_002c3ba8(RenderManager* mgr) {
    reinterpret_cast<void (*)(RenderManager*)>(0x002C3BA8u)(mgr);
}

inline void ui_func_002c1d3c(RenderManager* mgr, u32 flag) {
    reinterpret_cast<void (*)(RenderManager*, u32)>(0x002C1D3Cu)(mgr, flag);
}

inline void ui_func_002c0b1c(
    void* obj0,
    void* obj1,
    void* obj2,
    void* obj3,
    f32 x,
    f32 y,
    f32 width,
    f32 height,
    f32 depth) {
    reinterpret_cast<void (*)(
        void*, void*, void*, void*, f32, f32, f32, f32, f32)>(0x002C0B1Cu)(
        obj0, obj1, obj2, obj3, x, y, width, height, depth);
}

inline void ui_func_0025b988() {
    reinterpret_cast<void (*)()>(0x0025B988u)();
}

inline void push_render_target(RenderTargetStack* stack, void* target) {
    const u32 prev_idx = stack->top;
    const u32 next_idx = prev_idx + 1u;
    void* const prev_target = stack->entries[prev_idx];
    stack->top = next_idx;
    stack->entries[next_idx] = target;
    if (stack->dirty != 0u || prev_target != target) {
        stack->on_change(target);
        stack->dirty = 0u;
    }
}

inline void pop_render_target(RenderTargetStack* stack) {
    const u32 cur_idx = stack->top;
    const u32 prev_idx = cur_idx - 1u;
    void* const old_target = stack->entries[cur_idx];
    stack->top = prev_idx;
    void* const restored_target = stack->entries[prev_idx];
    if (stack->dirty != 0u || old_target != restored_target) {
        stack->on_change(restored_target);
        stack->dirty = 0u;
    }
}

} // namespace

// Entry A: btlEffect_TaskDtor_001e4990 (0x001E4990..0x001E49C4)
extern "C" s32 h18_001e4990_task_dtor(void* task_ctx) {
    void* const item = ui_func_002c0ac8(task_ctx);
    void* const obj = *reinterpret_cast<void* const*>(
        static_cast<std::uintptr_t>(kGlobal00435D00Addr + 0x18u));
    if (obj == nullptr) {
        return 0;
    }
    return engine_func_003dd3d0(obj, item);
}

// Entry B: btlMain_Noop_001e49c4 (0x001E49C4..0x001E49CC)
extern "C" s32 h18_001e49c4_noop(void* task_ctx) {
    (void)task_ctx;
    return 0;
}

// Entry C: btlMain_DrawUp_impl (0x001E49CC..0x001E4AE4)
extern "C" s32 h18_001e49cc_draw_up(void* task_ctx) {
    (void)task_ctx;
    auto* const work = *reinterpret_cast<BtlMainWork* const*>(
        static_cast<std::uintptr_t>(kBtlMainWorkPtrAddr));
    auto* const* const mgr_ptr = reinterpret_cast<RenderManager* const*>(
        static_cast<std::uintptr_t>(kRenderManagerPtrAddr));

    void* const draw_target = work->draw_up_target;
    void* const next_target = ui_func_002c5f7c(5u, 1u);
    push_render_target(&(*mgr_ptr)->target_stack, next_target);

    ui_func_002c3ba8(*mgr_ptr);
    ui_func_002c1d3c(*mgr_ptr, 0u);
    ui_func_002c0b1c(
        draw_target,
        draw_target,
        draw_target,
        draw_target,
        0.0f,
        0.0f,
        400.0f,
        240.0f,
        0.0f);
    ui_func_0025b988();

    pop_render_target(&(*mgr_ptr)->target_stack);
    return 0;
}
