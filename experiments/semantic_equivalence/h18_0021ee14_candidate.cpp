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

struct MapIfWork {
    u8 pad_00[0x0030];
    u32 draw_active;    // +0x0030
    void* draw_target;  // +0x0034
    u8 pad_38[0xCC80];
    s16 anim_state;     // +0xCCB8
    s16 anim_timer;     // +0xCCBA
    s16 area_id;        // +0xCCBC
    s16 sub_id;         // +0xCCBE
};
static_assert(offsetof(MapIfWork, draw_active) == 0x0030);
static_assert(offsetof(MapIfWork, draw_target) == 0x0034);
static_assert(offsetof(MapIfWork, anim_state) == 0xCCB8);
static_assert(offsetof(MapIfWork, anim_timer) == 0xCCBA);
static_assert(offsetof(MapIfWork, area_id) == 0xCCBC);
static_assert(offsetof(MapIfWork, sub_id) == 0xCCBE);

struct LayoutRect {
    u8 pad_00[8];
    s16 x;  // +0x08
    s16 y;  // +0x0A
};
static_assert(offsetof(LayoutRect, x) == 0x08);
static_assert(offsetof(LayoutRect, y) == 0x0A);

struct ScriptVmEntry {
    u8 pad_00[0x20];
    s16 area_id;  // +0x20
};
static_assert(offsetof(ScriptVmEntry, area_id) == 0x20);

struct NameWork {
    u8 pad_00[0x0C];
    u8 draw_flag;   // +0x0C
    u8 ready_flag;  // +0x0D
    u8 pad_0e[2];
    u8 sub_obj[1];  // +0x10
};
static_assert(offsetof(NameWork, draw_flag) == 0x0C);
static_assert(offsetof(NameWork, ready_flag) == 0x0D);
static_assert(offsetof(NameWork, sub_obj) == 0x10);

struct ShopWork {
    u8 pad_00[4];
    u8 draw_flag;   // +0x04
    u8 state;       // +0x05
    u8 pad_06[0x12];
    void* sub_obj;  // +0x18
};
static_assert(offsetof(ShopWork, draw_flag) == 0x04);
static_assert(offsetof(ShopWork, state) == 0x05);
static_assert(offsetof(ShopWork, sub_obj) == 0x18);

struct TmnlWork {
    u8 pad_00[4];
    u8 draw_flag;   // +0x04
    u8 pad_05[4];
    u8 label_idx;   // +0x09
    u8 pad_0a[6];
    u32 state;      // +0x10
};
static_assert(offsetof(TmnlWork, draw_flag) == 0x04);
static_assert(offsetof(TmnlWork, label_idx) == 0x09);
static_assert(offsetof(TmnlWork, state) == 0x10);

struct TmnlLabelEntry {
    u8 pad_00[6];
    char text[30];  // +0x06..+0x23
};
static_assert(offsetof(TmnlLabelEntry, text) == 0x06);
static_assert(sizeof(TmnlLabelEntry) == 36);

struct TitleWork {
    u8 pad_00[4];
    u8 draw_flag;   // +0x04
    u8 pad_05[0x0B];
    u8 active;      // +0x10
    u8 pad_11[3];
    u8 sub_obj[1];  // +0x14
};
static_assert(offsetof(TitleWork, draw_flag) == 0x04);
static_assert(offsetof(TitleWork, active) == 0x10);
static_assert(offsetof(TitleWork, sub_obj) == 0x14);

constexpr u32 kMapIfWorkPtrAddr = 0x00447A78u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;
constexpr u32 kNameGlobalsAddr = 0x0044D180u;
constexpr u32 kShopWorkPtrAddr = 0x0044E050u;
constexpr u32 kTmnlWorkPtrAddr = 0x00432CE0u;
constexpr u32 kTmnlLabelTableAddr = 0x00432CF8u;
constexpr u32 kTitleWorkPtrAddr = 0x0044E300u;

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

inline const LayoutRect* camp_func_002bf6d0(u32 a0, u32 a1) {
    return reinterpret_cast<const LayoutRect* (*)(u32, u32)>(0x002BF6D0u)(a0, a1);
}

inline s32 script_vm_func_0024f7e8() {
    return reinterpret_cast<s32 (*)()>(0x0024F7E8u)();
}

inline const ScriptVmEntry* camp_func_0024f7a8(s32 idx) {
    return reinterpret_cast<const ScriptVmEntry* (*)(s32)>(0x0024F7A8u)(idx);
}

inline s32 func_002f46e4(s16 area_id, s16 sub_id) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x002F46E4u)(area_id, sub_id);
}

inline void ui_func_002bf460(u32 a0, u32 a1, s32 a2, s32 x_offset, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(u32, u32, s32, s32, u32, u32)>(0x002BF460u)(
        a0, a1, a2, x_offset, a4, a5);
}

inline void func_00250b4c(s16 area_id, s16 sub_id, u32 flag, char* out_buf) {
    reinterpret_cast<void (*)(s32, s32, u32, char*)>(0x00250B4Cu)(
        area_id, sub_id, flag, out_buf);
}

inline void ui_func_002be77c(
    u32 a0,
    s32 a1,
    const char* text,
    f32 x,
    f32 y,
    f32 z,
    f32 sx,
    f32 sy) {
    reinterpret_cast<void (*)(u32, s32, const char*, f32, f32, f32, f32, f32)>(
        0x002BE77Cu)(a0, a1, text, x, y, z, sx, sy);
}

inline void ui_func_00397458(void* sub_obj) {
    reinterpret_cast<void (*)(void*)>(0x00397458u)(sub_obj);
}

inline void shop_func_003a140c(void* sub_obj) {
    reinterpret_cast<void (*)(void*)>(0x003A140Cu)(sub_obj);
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

// Entry 1: mapIf_DrawDown (0x0021EE14..0x0021F1AC)
extern "C" s32 h18_0021ee14_map_if_draw_down(void* task_ctx) {
    (void)task_ctx;
    auto* const* const work_ptr = reinterpret_cast<MapIfWork* const*>(
        static_cast<std::uintptr_t>(kMapIfWorkPtrAddr));
    auto* const* const mgr_ptr = reinterpret_cast<RenderManager* const*>(
        static_cast<std::uintptr_t>(kRenderManagerPtrAddr));

    MapIfWork* work = *work_ptr;
    if (work->draw_active != 0u) {
        void* const target = work->draw_target;
        void* const next_target = ui_func_002c5f7c(5u, 1u);
        push_render_target(&(*mgr_ptr)->target_stack, next_target);
        ui_func_002c3ba8(*mgr_ptr);
        ui_func_002c1d3c(*mgr_ptr, 0u);
        ui_func_002c0b1c(
            target,
            target,
            target,
            target,
            0.0f,
            0.0f,
            400.0f,
            240.0f,
            0.0f);
        ui_func_0025b988();
        pop_render_target(&(*mgr_ptr)->target_stack);
    }

    work = *work_ptr;
    const LayoutRect* const rect = camp_func_002bf6d0(14u, 267u);
    f32 x_offset = 0.0f;

    const s16 anim_state = work->anim_state;
    if (anim_state == 0) {
        return 0;
    }
    if (anim_state == 1) {
        const s16 timer = static_cast<s16>(work->anim_timer + 1);
        work->anim_timer = timer;
        x_offset = static_cast<f32>(timer * 40) - 400.0f;
        if (timer >= 10) {
            work->anim_state = 2;
            work->anim_timer = 0;
        }
    } else if (anim_state == 2) {
        work->anim_timer = static_cast<s16>(work->anim_timer + 1);
    } else if (anim_state == 3) {
        const s16 timer = static_cast<s16>(work->anim_timer + 1);
        work->anim_timer = timer;
        if (timer >= 50) {
            x_offset = -static_cast<f32>((timer - 50) * 40);
        }
        if (timer > 60) {
            work->anim_state = 0;
            work->anim_timer = 0;
            return 0;
        }
    }

    s32 idx = 0;
    if (script_vm_func_0024f7e8() > 0) {
        do {
            const s16 entry_area = camp_func_0024f7a8(idx)->area_id;
            if (entry_area == -1) {
                return 0;
            }
            if (entry_area == work->area_id) {
                break;
            }
            ++idx;
        } while (idx < script_vm_func_0024f7e8());
    }

    if (work->area_id != 0x18 && func_002f46e4(work->area_id, work->sub_id) == 0) {
        return 0;
    }

    void* const next_target = ui_func_002c5f7c(1u, 0u);
    push_render_target(&(*mgr_ptr)->target_stack, next_target);

    const s32 x_off_int = static_cast<s32>(x_offset);
    for (s32 elem = 0x107; elem <= 0x10A; ++elem) {
        ui_func_002bf460(2u, 14u, elem, x_off_int, 0u, 11u);
    }

    char text_buf[0x80];
    func_00250b4c(work->area_id, work->sub_id, 0u, text_buf);
    ui_func_002be77c(
        3u,
        -1,
        text_buf,
        static_cast<f32>(rect->x) + x_offset,
        static_cast<f32>(rect->y),
        0.0f,
        1.0f,
        1.0f);

    pop_render_target(&(*mgr_ptr)->target_stack);
    return 0;
}

// Entry 2: nameMain_DrawDown_0021f1ac (0x0021F1AC..0x0021F1C4)
extern "C" void h18_0021f1ac_name_draw_down_a(void* task_ctx) {
    (void)task_ctx;
    NameWork* const* const globals = reinterpret_cast<NameWork* const*>(
        static_cast<std::uintptr_t>(kNameGlobalsAddr));
    globals[1]->draw_flag = 1u;
}

// Entry 3: nameMain_DrawDown_0021f1c4 (0x0021F1C4..0x0021F1EC)
extern "C" s32 h18_0021f1c4_name_draw_down_b(void* task_ctx) {
    (void)task_ctx;
    NameWork* const* const globals = reinterpret_cast<NameWork* const*>(
        static_cast<std::uintptr_t>(kNameGlobalsAddr));
    NameWork* const work = globals[1];
    if (work->ready_flag == 1u) {
        ui_func_00397458(work->sub_obj);
    }
    return 0;
}

// Entry 4: shopMain_DrawDown_a (0x0021F1EC..0x0021F204)
extern "C" void h18_0021f1ec_shop_draw_down_a(void* task_ctx) {
    (void)task_ctx;
    ShopWork* const work = *reinterpret_cast<ShopWork* const*>(
        static_cast<std::uintptr_t>(kShopWorkPtrAddr));
    work->draw_flag = 1u;
}

// Entry 5: shopMain_DrawDown_b (0x0021F204..0x0021F240)
extern "C" s32 h18_0021f204_shop_draw_down_b(void* task_ctx) {
    (void)task_ctx;
    ShopWork* const work = *reinterpret_cast<ShopWork* const*>(
        static_cast<std::uintptr_t>(kShopWorkPtrAddr));
    if (work->state == 0u || work->state == 1u || work->state == 2u) {
        if (work != nullptr && work->sub_obj != nullptr) {
            shop_func_003a140c(work->sub_obj);
        }
    }
    return 0;
}

// Entry 6: tmnlMain_DrawDown_a (0x0021F240..0x0021F258)
extern "C" void h18_0021f240_tmnl_draw_down_a(void* task_ctx) {
    (void)task_ctx;
    TmnlWork* const work = *reinterpret_cast<TmnlWork* const*>(
        static_cast<std::uintptr_t>(kTmnlWorkPtrAddr));
    work->draw_flag = 1u;
}

// Entry 7: tmnlMain_DrawDown_b (0x0021F258..0x0021F36C)
extern "C" s32 h18_0021f258_tmnl_draw_down_b(void* task_ctx) {
    (void)task_ctx;
    TmnlWork* const work = *reinterpret_cast<TmnlWork* const*>(
        static_cast<std::uintptr_t>(kTmnlWorkPtrAddr));
    const u32 state = work->state;
    if (state - 1u < 0x62u) {
        if (state == 1u) {
            const auto* const table = reinterpret_cast<const TmnlLabelEntry*>(
                static_cast<std::uintptr_t>(kTmnlLabelTableAddr));
            ui_func_002be77c(
                3u,
                -1,
                table[work->label_idx].text,
                150.0f,
                0.0f,
                0.0f,
                1.0f,
                1.0f);
        }

        auto* const* const mgr_ptr = reinterpret_cast<RenderManager* const*>(
            static_cast<std::uintptr_t>(kRenderManagerPtrAddr));
        void* const next_target = ui_func_002c5f7c(1u, 0u);
        push_render_target(&(*mgr_ptr)->target_stack, next_target);
        pop_render_target(&(*mgr_ptr)->target_stack);
    }
    return 0;
}

// Entry 8: titleMain_DrawDown (0x0021F36C..0x0021F39C)
extern "C" s32 h18_0021f36c_title_draw_down(void* task_ctx) {
    (void)task_ctx;
    TitleWork* const work = *reinterpret_cast<TitleWork* const*>(
        static_cast<std::uintptr_t>(kTitleWorkPtrAddr));
    work->draw_flag = 1u;
    (void)work->active;
    return 0;
}
