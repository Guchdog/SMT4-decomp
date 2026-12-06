#include "types.h"

namespace smt4::battle {

struct BtlTalkBuffer {
    u8 pad_00[0x08];
    void* field_08;
    void* field_0C;
    void* field_10;
    void* field_14;
};
static_assert(sizeof(BtlTalkBuffer) == 0x18, "BtlTalkBuffer must be 0x18 bytes");

struct BtlTalkWork {
    u8 pad_00[0x20];
    void* talk_task;
};
static_assert(sizeof(BtlTalkWork) == 0x24, "BtlTalkWork must be 0x24 bytes");

struct BtlUIManager {
    u8 pad_00[0x20];
    void* buffer;
};
static_assert(sizeof(BtlUIManager) == 0x24, "BtlUIManager must be 0x24 bytes");

extern "C" {
    extern BtlTalkBuffer* g_pBtlTalkBuffer; // 0x00439B58
    extern void* g_00439CA8;                // 0x00439CA8
    extern BtlUIManager g_BtlUIManager;     // 0x00439C88

    BtlTalkWork* ui_func_002c0ac8(void* task_ctx);             // 0x002C0AC8
    void script_vm_func_0026ca8c(void* arg);                   // 0x0026CA8C
    void engine_func_002c4360(void* ptr);                      // 0x002C4360
    void script_vm_func_002a755c(void* ptr);                   // 0x002A755C
    s32 battle_func_002c45b8(void* talk_task, s32 arg1);       // 0x002C45B8

    s32 ui_func_002a63f8(u32 group, s32 idx);                  // 0x002A63F8
    void ui_func_00224e7c(void* buf, s32 pass);                // 0x00224E7C
}

namespace {

__attribute__((always_inline)) inline s32 run_btl_talk_dtor(
    void* task_ctx,
    bool mutate_skip_null_clear,
    bool mutate_wrong_tail_arg) {
    BtlTalkWork* const work = ui_func_002c0ac8(task_ctx);
    BtlTalkBuffer* const buf = g_pBtlTalkBuffer;
    if (buf != nullptr) {
        script_vm_func_0026ca8c(g_00439CA8);

        if (buf->field_08 != nullptr) {
            engine_func_002c4360(buf->field_08);
            buf->field_08 = nullptr;
        }
        if (buf->field_10 != nullptr) {
            script_vm_func_002a755c(buf->field_10);
            buf->field_10 = nullptr;
        }
        if (buf->field_0C != nullptr) {
            engine_func_002c4360(buf->field_0C);
            buf->field_0C = nullptr;
        }
        if (buf->field_14 != nullptr) {
            engine_func_002c4360(buf->field_14);
            buf->field_14 = nullptr;
        }

        engine_func_002c4360(g_pBtlTalkBuffer);
        if (!mutate_skip_null_clear) {
            g_pBtlTalkBuffer = nullptr;
        }
    }

    return battle_func_002c45b8(work->talk_task, mutate_wrong_tail_arg ? 1 : 0);
}

__attribute__((always_inline)) inline s32 run_btl_ui_draw_number_impl(
    void* task_ctx,
    bool mutate_wrong_threshold,
    bool mutate_wrong_pass) {
    (void)task_ctx;
    void* const buf = g_BtlUIManager.buffer;
    if (buf == nullptr) {
        return 0;
    }

    s32 ready = 0;
    for (s32 i = 0; i < 5; ++i) {
        if (ui_func_002a63f8(0x14U, i) != 0) {
            ++ready;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (ui_func_002a63f8(0x15U, i) != 0) {
            ++ready;
        }
    }

    const s32 required = mutate_wrong_threshold ? 8 : 9;
    if (ready >= required) {
        ui_func_00224e7c(buf, mutate_wrong_pass ? 1 : 0);
    }
    return 0;
}

} // namespace

} // namespace smt4::battle

extern "C" {

s32 btlTalk_Dtor(void* task_ctx) {
    return smt4::battle::run_btl_talk_dtor(task_ctx, false, false);
}

s32 btlUI_DrawNumber_impl(void* task_ctx) {
    return smt4::battle::run_btl_ui_draw_number_impl(task_ctx, false, false);
}

s32 btlTalk_Dtor_mutant_skip_null_clear(void* task_ctx) {
    return smt4::battle::run_btl_talk_dtor(task_ctx, true, false);
}

s32 btlTalk_Dtor_mutant_wrong_tail_arg(void* task_ctx) {
    return smt4::battle::run_btl_talk_dtor(task_ctx, false, true);
}

s32 btlUI_DrawNumber_impl_mutant_wrong_threshold(void* task_ctx) {
    return smt4::battle::run_btl_ui_draw_number_impl(task_ctx, true, false);
}

s32 btlUI_DrawNumber_impl_mutant_wrong_pass(void* task_ctx) {
    return smt4::battle::run_btl_ui_draw_number_impl(task_ctx, false, true);
}

} // extern "C"
