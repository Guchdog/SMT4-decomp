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
    void* field_0000;            // +0x0000
    u8 pad_0004[0x005C];         // +0x0004..+0x005F
    u8 field_0060;               // +0x0060
    u8 pad_0061[0x1E27];         // +0x0061..+0x1E87
    void* field_1e88;            // +0x1E88
    u8 pad_1e8c[0x000C];         // +0x1E8C..+0x1E97
    void* field_1e98;            // +0x1E98
    u8 pad_1e9c[0x0120];         // +0x1E9C..+0x1FBB
    void* field_1fbc;            // +0x1FBC
    void* field_1fc0;            // +0x1FC0
    u8 pad_1fc4[0x0170];         // +0x1FC4..+0x2133
    void* field_2134[42];        // +0x2134..+0x21DB
    u8 pad_21dc[0x0054];         // +0x21DC..+0x222F
    void* field_2230;            // +0x2230
    void* field_2234;            // +0x2234
    void* field_2238;            // +0x2238
    void* field_223c;            // +0x223C
    void* field_2240;            // +0x2240
    void* field_2244;            // +0x2244
    void* field_2248;            // +0x2248
    void* field_224c;            // +0x224C
    void* field_2250;            // +0x2250
    void* field_2254;            // +0x2254
    u8 pad_2258[0x00B8];         // +0x2258..+0x230F
    void* field_2310;            // +0x2310
    u8 pad_2314[0x2080];         // +0x2314..+0x4393
    void* field_4394;            // +0x4394
    u8 pad_4398[0x0654];         // +0x4398..+0x49EB
    u32 field_49ec;              // +0x49EC
    u8 field_49f0;               // +0x49F0
    u8 pad_49f1[3];              // +0x49F1..+0x49F3
    void* field_49f4;            // +0x49F4
    void* field_49f8;            // +0x49F8
    u8 pad_49fc[0x000C];         // +0x49FC..+0x4A07
    s32 field_4a08;              // +0x4A08
    u8 pad_4a0c[0x0004];         // +0x4A0C..+0x4A0F
    void* draw_down_target;      // +0x4A10
    u8 pad_4a14[0x0030];         // +0x4A14..+0x4A43
    void* field_4a44;            // +0x4A44
    void* field_4a48;            // +0x4A48
    u32 field_4a4c;              // +0x4A4C
};
static_assert(offsetof(BtlMainWork, field_0000) == 0x0000);
static_assert(offsetof(BtlMainWork, field_0060) == 0x0060);
static_assert(offsetof(BtlMainWork, field_1e88) == 0x1E88);
static_assert(offsetof(BtlMainWork, field_1e98) == 0x1E98);
static_assert(offsetof(BtlMainWork, field_1fbc) == 0x1FBC);
static_assert(offsetof(BtlMainWork, field_1fc0) == 0x1FC0);
static_assert(offsetof(BtlMainWork, field_2134) == 0x2134);
static_assert(offsetof(BtlMainWork, field_2230) == 0x2230);
static_assert(offsetof(BtlMainWork, field_2254) == 0x2254);
static_assert(offsetof(BtlMainWork, field_2310) == 0x2310);
static_assert(offsetof(BtlMainWork, field_4394) == 0x4394);
static_assert(offsetof(BtlMainWork, field_49ec) == 0x49EC);
static_assert(offsetof(BtlMainWork, field_49f0) == 0x49F0);
static_assert(offsetof(BtlMainWork, field_49f4) == 0x49F4);
static_assert(offsetof(BtlMainWork, field_49f8) == 0x49F8);
static_assert(offsetof(BtlMainWork, field_4a08) == 0x4A08);
static_assert(offsetof(BtlMainWork, draw_down_target) == 0x4A10);
static_assert(offsetof(BtlMainWork, field_4a44) == 0x4A44);
static_assert(offsetof(BtlMainWork, field_4a48) == 0x4A48);
static_assert(offsetof(BtlMainWork, field_4a4c) == 0x4A4C);
static_assert(sizeof(BtlMainWork) == 0x4A50);

struct BtlMainGlobals {
    BtlMainWork* work;   // 0x00435D90
    void* aux_ptr_04;    // 0x00435D94
    void* aux_ptr_08;    // 0x00435D98
};
static_assert(sizeof(BtlMainGlobals) == 0x0C);

constexpr u32 kBtlMainGlobalsAddr = 0x00435D90u;
constexpr u32 kGlobal00439CA8Addr = 0x00439CA8u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;

inline void fn_001a9948() {
    reinterpret_cast<void (*)()>(0x001A9948u)();
}

inline void fn_0026abc0(u32 arg) {
    reinterpret_cast<void (*)(u32)>(0x0026ABC0u)(arg);
}

inline void fn_001e1774(BtlMainWork* work) {
    reinterpret_cast<void (*)(BtlMainWork*)>(0x001E1774u)(work);
}

inline void fn_0029b310() {
    reinterpret_cast<void (*)()>(0x0029B310u)();
}

inline s32 fn_002c42fc(
    s32* out_idx, const u32* handles, u32 count, u32 wait_all, s32 timeout_lo, s32 timeout_hi) {
    return reinterpret_cast<s32 (*)(s32*, const u32*, u32, u32, s32, s32)>(0x002C42FCu)(
        out_idx, handles, count, wait_all, timeout_lo, timeout_hi);
}

inline void fn_002c5468(s32 err) {
    reinterpret_cast<void (*)(s32)>(0x002C5468u)(err);
}

inline void fn_002c41e8(u32* handle_ptr) {
    reinterpret_cast<void (*)(u32*)>(0x002C41E8u)(handle_ptr);
}

inline void svc_close_handle(u32 handle) {
    register u32 r0 asm("r0") = handle;
    asm volatile("svc #0x23" : "+r"(r0) : : "r1", "r2", "r3", "memory");
}

inline void fn_002c4160(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4160u)(ptr);
}

inline void fn_002b2520(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002B2520u)(ptr);
}

inline void fn_002c4360(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void fn_00288990(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x00288990u)(obj);
}

inline void fn_003391e4(BtlMainWork* work) {
    reinterpret_cast<void (*)(BtlMainWork*)>(0x003391E4u)(work);
}

inline void fn_00337c68(BtlMainWork* work) {
    reinterpret_cast<void (*)(BtlMainWork*)>(0x00337C68u)(work);
}

inline void fn_002a755c(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002A755Cu)(ptr);
}

inline void fn_00295208(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x00295208u)(ptr);
}

inline void fn_00310b24() {
    reinterpret_cast<void (*)()>(0x00310B24u)();
}

inline void fn_00252630() {
    reinterpret_cast<void (*)()>(0x00252630u)();
}

inline void fn_00295e48(u32 arg) {
    reinterpret_cast<void (*)(u32)>(0x00295E48u)(arg);
}

inline s32 fn_002bf41c(void* ptr) {
    return reinterpret_cast<s32 (*)(void*)>(0x002BF41Cu)(ptr);
}

inline void fn_002c45b8(void* ptr, u32 arg1) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C45B8u)(ptr, arg1);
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

inline void clear_if_nonnull(void*& slot) {
    if (slot != nullptr) {
        slot = nullptr;
    }
}

inline void release_with_002c4360(void*& slot) {
    if (slot != nullptr) {
        fn_002c4360(slot);
        slot = nullptr;
    }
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

}  // namespace

// Entry A: btlMain_Dtor (0x0020EEE8..0x0020F23C)
extern "C" void h18_0020eee8_dtor(void* task_ctx) {
    (void)task_ctx;
    auto* const globals = reinterpret_cast<BtlMainGlobals*>(
        static_cast<std::uintptr_t>(kBtlMainGlobalsAddr));
    BtlMainWork* const work = globals->work;
    work->field_0060 = 1u;

    fn_001a9948();
    fn_0026abc0(0u);
    if (*reinterpret_cast<const u32*>(static_cast<std::uintptr_t>(kGlobal00439CA8Addr)) != 0u) {
        fn_001e1774(work);
    }
    fn_0029b310();

    const u32 wait_handle = work->field_49ec;
    s32 wait_out = 0;
    const s32 wait_res = fn_002c42fc(&wait_out, &wait_handle, 1u, 0u, -1, -1);
    if (wait_res < 0) {
        fn_002c5468(wait_res);
    }

    work->field_49f0 = 1u;
    fn_002c41e8(&work->field_49ec);
    if (work->field_49ec != 0u) {
        svc_close_handle(work->field_49ec);
        work->field_49ec = 0u;
    }

    if (work->field_49f8 != nullptr) {
        fn_002c4160(work->field_49f8);
        void* const reloaded = work->field_49f8;
        if (reloaded != nullptr) {
            fn_002c4160(reloaded);
            fn_002b2520(reloaded);
        }
        work->field_49f8 = nullptr;
    }

    release_with_002c4360(work->field_49f4);
    work->field_4a08 = -1;

    if (work->field_4394 != nullptr) {
        fn_00288990(work->field_4394);
        void* const reloaded = work->field_4394;
        if (reloaded != nullptr) {
            using DtorFn = void (*)(void*);
            const auto* const vtable = *reinterpret_cast<DtorFn* const*>(reloaded);
            vtable[1](reloaded);
        }
        work->field_4394 = nullptr;
    }

    fn_003391e4(work);
    fn_00337c68(work);

    clear_if_nonnull(work->field_223c);
    clear_if_nonnull(work->field_2238);
    clear_if_nonnull(work->field_2230);
    clear_if_nonnull(work->field_2234);
    clear_if_nonnull(work->field_2240);
    clear_if_nonnull(work->field_2244);
    clear_if_nonnull(work->field_2248);
    clear_if_nonnull(work->field_224c);

    if (work->field_2254 != nullptr) {
        fn_002a755c(work->field_2254);
        work->field_2254 = nullptr;
    }
    clear_if_nonnull(work->field_2250);

    release_with_002c4360(work->field_4a44);
    if (work->field_4a48 != nullptr) {
        fn_002a755c(work->field_4a48);
        work->field_4a48 = nullptr;
    }
    work->field_4a4c = 0u;

    release_with_002c4360(work->field_2310);
    release_with_002c4360(work->field_1e88);
    release_with_002c4360(work->field_1fc0);
    release_with_002c4360(work->field_1e98);
    release_with_002c4360(work->field_1fbc);

    release_with_002c4360(globals->aux_ptr_04);
    release_with_002c4360(globals->aux_ptr_08);

    for (s32 i = 0; i < 42; ++i) {
        if (work->field_2134[i] != nullptr) {
            fn_00295208(work->field_2134[i]);
            work->field_2134[i] = nullptr;
        }
    }

    fn_00310b24();
    fn_00252630();
    fn_00295e48(1u);

    if (fn_002bf41c(work->field_0000) != 0) {
        fn_002c45b8(work->field_0000, 0u);
    }

    if (globals->work != nullptr) {
        fn_002c4360(globals->work);
        globals->work = nullptr;
    }
}

// Entry B: btlMain_Noop_0020f23c (0x0020F23C..0x0020F244)
extern "C" s32 h18_0020f23c_noop(void* task_ctx) {
    (void)task_ctx;
    return 0;
}

// Entry C: btlMain_DrawDown_impl (0x0020F244..0x0020F35C)
extern "C" s32 h18_0020f244_draw_down(void* task_ctx) {
    (void)task_ctx;
    auto* const work = *reinterpret_cast<BtlMainWork* const*>(
        static_cast<std::uintptr_t>(kBtlMainGlobalsAddr));
    auto* const* const mgr_ptr = reinterpret_cast<RenderManager* const*>(
        static_cast<std::uintptr_t>(kRenderManagerPtrAddr));

    void* const draw_target = work->draw_down_target;
    void* const next_target = ui_func_002c5f7c(1u, 0u);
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
        320.0f,
        240.0f,
        0.0f);
    ui_func_0025b988();

    pop_render_target(&(*mgr_ptr)->target_stack);
    return 0;
}
