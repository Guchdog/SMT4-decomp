#include "types.h"
#include <cstddef>

namespace {

struct UiMenuObj40 {
    u32 field_00; // +0x00
    u32 field_04; // +0x04
    u32 state_08; // +0x08
};
static_assert(offsetof(UiMenuObj40, field_00) == 0x00);
static_assert(offsetof(UiMenuObj40, field_04) == 0x04);
static_assert(offsetof(UiMenuObj40, state_08) == 0x08);

struct UiMenuGlobalState {
    u8 pad_00[0x3C];    // +0x00..+0x3C
    void* handle_3c;    // +0x3C
    UiMenuObj40* obj40; // +0x40
};
static_assert(offsetof(UiMenuGlobalState, handle_3c) == 0x3C);
static_assert(offsetof(UiMenuGlobalState, obj40) == 0x40);

struct UiMenuOutput {
    u8 pad_00[0xC8]; // +0x00..+0xC8
    u8 buf_c8[0x34]; // +0xC8..+0xFC
    u32 val_fc;      // +0xFC
    u32 state_100;   // +0x100
    u32 val_104;     // +0x104
};
static_assert(offsetof(UiMenuOutput, buf_c8) == 0xC8);
static_assert(offsetof(UiMenuOutput, val_fc) == 0xFC);
static_assert(offsetof(UiMenuOutput, state_100) == 0x100);
static_assert(offsetof(UiMenuOutput, val_104) == 0x104);

inline UiMenuGlobalState* GetGlobalState() {
    return reinterpret_cast<UiMenuGlobalState*>(0x0044EA80u);
}

inline void ui_func_002f8270(UiMenuObj40* obj) {
    reinterpret_cast<void (*)(UiMenuObj40*)>(0x002F8270u)(obj);
}

inline u32 ui_func_00323660(UiMenuObj40* obj, UiMenuOutput* out) {
    return reinterpret_cast<u32 (*)(UiMenuObj40*, UiMenuOutput*)>(0x00323660u)(obj, out);
}

inline u32 ui_func_00318df8(UiMenuObj40* obj) {
    return reinterpret_cast<u32 (*)(UiMenuObj40*)>(0x00318DF8u)(obj);
}

inline void effPolygonFlash_func_003243bc(UiMenuObj40* obj, void* buf_c8) {
    reinterpret_cast<void (*)(UiMenuObj40*, void*)>(0x003243BCu)(obj, buf_c8);
}

inline void ui_func_002473ac(UiMenuObj40* obj) {
    reinterpret_cast<void (*)(UiMenuObj40*)>(0x002473ACu)(obj);
}

inline void engine_func_0024736c(void* handle) {
    reinterpret_cast<void (*)(void*)>(0x0024736Cu)(handle);
}

inline UiMenuObj40* effMenu_func_0030ed58(u32 a0, u32 a1) {
    return reinterpret_cast<UiMenuObj40* (*)(u32, u32)>(0x0030ED58u)(a0, a1);
}

} // namespace

extern "C" void h18_00243234_candidate(void* unused, u32 arg1, UiMenuOutput* out) {
    (void)unused;
    UiMenuGlobalState* const glob = GetGlobalState();
    if (glob->handle_3c != nullptr) {
        ui_func_002f8270(glob->obj40);
        out->state_100 = glob->obj40->state_08;
        out->val_fc = ui_func_00323660(glob->obj40, out);
        out->val_104 = ui_func_00318df8(glob->obj40);
        effPolygonFlash_func_003243bc(glob->obj40, out->buf_c8);
        if (out->state_100 == 1u) {
            ui_func_002473ac(glob->obj40);
            glob->obj40 = nullptr;
            engine_func_0024736c(glob->handle_3c);
            glob->handle_3c = nullptr;
        }
    } else {
        glob->handle_3c = nullptr;
        UiMenuObj40* const new_obj = effMenu_func_0030ed58(0u, arg1);
        glob->obj40 = new_obj;
        new_obj->field_00 = 0xBAu;
        new_obj->field_04 = 0x1Cu;
        out->state_100 = 0u;
    }
}
