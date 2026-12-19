#include "types.h"
#include <cstddef>

namespace {

struct StatusDownPartyPrompt {
    u32 field0; // +0x00
    u32 field1; // +0x04
    u32 field2; // +0x08
    u16 field3; // +0x0C
};
static_assert(offsetof(StatusDownPartyPrompt, field0) == 0x00);
static_assert(offsetof(StatusDownPartyPrompt, field1) == 0x04);
static_assert(offsetof(StatusDownPartyPrompt, field2) == 0x08);
static_assert(offsetof(StatusDownPartyPrompt, field3) == 0x0C);

struct StatusDownWork {
    u8 pad_00[0x3FC];             // +0x000..+0x3FC
    u8 active_mode;               // +0x3FC
    u8 pad_3FD[0x13];             // +0x3FD..+0x410
    u8 needs_refresh;             // +0x410
    u8 pad_411[0x6D];             // +0x411..+0x47E
    s16 active_sound_id;          // +0x47E
    u8 pad_480[0xD4];             // +0x480..+0x554
    StatusDownPartyPrompt prompt; // +0x554..+0x564
    u8 list_cursor_prompt[0x10];  // +0x564 (opaque cursor struct)
};
static_assert(offsetof(StatusDownWork, active_mode) == 0x3FC);
static_assert(offsetof(StatusDownWork, needs_refresh) == 0x410);
static_assert(offsetof(StatusDownWork, active_sound_id) == 0x47E);
static_assert(offsetof(StatusDownWork, prompt) == 0x554);
static_assert(offsetof(StatusDownWork, list_cursor_prompt) == 0x564);

inline StatusDownWork* GetStatusDownWork() {
    return *reinterpret_cast<StatusDownWork* const*>(0x0044E190u);
}

inline s32 Status_GetMainMenuId() {
    return reinterpret_cast<s32 (*)()>(0x0029AF30u)();
}

inline void Sound_PlaySE(u32 sound_id) {
    reinterpret_cast<void (*)(u32)>(0x002B8B78u)(sound_id);
}

inline void UiListCursor_Setup(
    void* cursor, s32 total_items, s32 page_size, s32 arg3, s32 arg4, s32 arg5) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, s32)>(0x0029FAE8u)(
        cursor, total_items, page_size, arg3, arg4, arg5);
}

} // namespace

extern "C" void h18_00215990_candidate(const StatusDownPartyPrompt* prompt) {
    StatusDownWork* const work = GetStatusDownWork();
    if (work->active_sound_id >= 0 && work->active_mode == 1) {
        const s32 menu_id = Status_GetMainMenuId();
        if (menu_id == 0x0D || menu_id == 0x06) {
            Sound_PlaySE(0x2Fu);
        } else {
            Sound_PlaySE(0x1Fu);
        }
    }

    work->active_sound_id = -1;
    work->prompt.field0 = prompt->field0;
    work->prompt.field1 = prompt->field1;
    work->prompt.field2 = prompt->field2;
    work->prompt.field3 = prompt->field3;
    UiListCursor_Setup(&work->list_cursor_prompt, 7, 7, 1, 0, 1);
    work->needs_refresh = 1;
}
