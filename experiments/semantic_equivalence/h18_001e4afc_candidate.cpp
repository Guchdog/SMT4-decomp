#include "types.h"

namespace {

constexpr u32 kBtlUIManagerAddr = 0x00439C88u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;

struct BtlUIManagerView {
    u8 pad_00[0x20];
    void* buffer;  // +0x20
};

static_assert(offsetof(BtlUIManagerView, buffer) == 0x20);

struct RenderStateStack {
    u32 index;               // +0x00
    u32 pad_04;              // +0x04
    u32 tokens[4];           // +0x08
    u8 dirty;                // +0x18
    u8 pad_19[3];            // +0x19
    void (*apply)(u32);      // +0x1C
};

static_assert(offsetof(RenderStateStack, index) == 0x00);
static_assert(offsetof(RenderStateStack, tokens) == 0x08);
static_assert(offsetof(RenderStateStack, dirty) == 0x18);
static_assert(offsetof(RenderStateStack, apply) == 0x1C);

struct RenderManagerView {
    u8 pad_0000[0x124C];
    RenderStateStack stack;  // +0x124C
};

static_assert(offsetof(RenderManagerView, stack) == 0x124C);

inline BtlUIManagerView* get_btl_ui_manager() {
    return reinterpret_cast<BtlUIManagerView*>(kBtlUIManagerAddr);
}

inline RenderManagerView* get_render_manager() {
    return *reinterpret_cast<RenderManagerView**>(kRenderManagerPtrAddr);
}

inline s32 camp_func_002b89a0(void* arg) {
    return reinterpret_cast<s32 (*)(void*)>(0x002B89A0u)(arg);
}

inline s32 ui_func_002a63f8(u32 group, s32 idx) {
    return reinterpret_cast<s32 (*)(u32, s32)>(0x002A63F8u)(group, idx);
}

inline void ui_func_002c3ba8(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C3BA8u)(mgr);
}

inline u32 ui_func_002c5f7c(u32 a, u32 b) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002C5F7Cu)(a, b);
}

inline s32 camp_func_0028a580() {
    return reinterpret_cast<s32 (*)()>(0x0028A580u)();
}

inline void ui_func_001e0618(void* sub_buf) {
    reinterpret_cast<void (*)(void*)>(0x001E0618u)(sub_buf);
}

inline void ui_func_002c1b64(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C1B64u)(mgr);
}

inline void ui_func_002c1abc(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C1ABCu)(mgr);
}

inline void sync_render_state(RenderStateStack* stack, u32 prev_token, u32 next_token) {
    if (stack->dirty != 0 || prev_token != next_token) {
        stack->apply(next_token);
        stack->dirty = 0;
    }
}

inline void push_render_state(RenderStateStack* stack, u32 token) {
    u32 old_idx = stack->index;
    u32 new_idx = old_idx + 1u;
    u32 prev_token = stack->tokens[old_idx];
    stack->index = new_idx;
    stack->tokens[new_idx] = token;
    sync_render_state(stack, prev_token, token);
}

inline void pop_render_state(RenderStateStack* stack) {
    u32 cur_idx = stack->index;
    u32 popped_token = stack->tokens[cur_idx];
    u32 new_idx = cur_idx - 1u;
    stack->index = new_idx;
    u32 restored_token = stack->tokens[new_idx];
    sync_render_state(stack, popped_token, restored_token);
}

}  // namespace

extern "C" s32 fn_001e4ae4(void* arg) {
    return camp_func_002b89a0(arg) == 0 ? 0 : -1;
}

extern "C" void btlUI_CalcDtor(void* task_ctx) {
    (void)task_ctx;
}

extern "C" s32 btlUI_DrawDown_impl(void* task_ctx) {
    (void)task_ctx;
    void* buf = get_btl_ui_manager()->buffer;
    if (buf == nullptr) {
        return 0;
    }

    s32 ready = 0;
    for (s32 i = 0; i < 5; ++i) {
        if (ui_func_002a63f8(0x14u, i) != 0) {
            ++ready;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (ui_func_002a63f8(0x15u, i) != 0) {
            ++ready;
        }
    }
    if (ready < 9) {
        return 0;
    }

    ui_func_002c3ba8(get_render_manager());
    u32 token = ui_func_002c5f7c(1u, 0u);
    push_render_state(&get_render_manager()->stack, token);

    if (camp_func_0028a580() != 0) {
        ui_func_001e0618(static_cast<u8*>(buf) + 0x2460u);
    }

    pop_render_state(&get_render_manager()->stack);
    ui_func_002c1b64(get_render_manager());
    ui_func_002c1abc(get_render_manager());
    return 0;
}
