#include "ui/status_down.h"
#include "ui/status.h"
#include <cstdint>

using namespace smt4::ui;
#define g_StatusDownWork (*reinterpret_cast<StatusDownWork**>(0x0044E190u))
#define g_StatusManager (*reinterpret_cast<StatusManager*>(0x0044E140u))

extern "C" {
void AsdMem_Copy(void* dst, const void* src, u32 size);
u32 camp_func_0029f248(void* cursor);
// Tier 1 Batch J: 28 pure-leaf non_matching functions from src/ui/status_down.cpp

// DECOMP_FUNC(0x00215a44, 28)
void StatusDown_SetActiveSoundId(s16 id) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->active_sound_id = id;
    }
}

// DECOMP_FUNC(0x00223b88, 40)
bool StatusDown_IsState20() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return false;
    }
    return work->state == 0x14;
}

// DECOMP_FUNC(0x0026abe0, 84)
void StatusDown_SetSubIdsA(const u16* ids, s32 count) {
    if (count > 8) {
        return;
    }
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    for (int i = 0; i < 8; i++) {
        work->sub_ids_a[i] = 0;
    }
    if (count < 0) {
        work->has_sub_ids_a = 0;
        return;
    }
    work->has_sub_ids_a = 1;
    AsdMem_Copy(work->sub_ids_a, ids, count * sizeof(u16));
}

// DECOMP_FUNC(0x0026b01c, 176)
void StatusDown_PopFirstSubIdA() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    u16 first_a = work->sub_ids_a[0];
    for (int i = 0; i < 8; i++) {
        if (work->sub_ids_b[i] != 0 && work->sub_ids_b[i] == first_a) {
            work->sub_ids_b[i] = 0;
        }
    }
    work->sub_ids_a[0] = 0;
    for (int i = 0; i < 7; i++) {
        for (int j = i; j < 7; j++) {
            if (work->sub_ids_a[j] == 0 && work->sub_ids_a[j + 1] != 0) {
                work->sub_ids_a[j] = work->sub_ids_a[j + 1];
                work->sub_ids_a[j + 1] = 0;
            }
        }
    }
}

// DECOMP_FUNC(0x0026d8c0, 28)
void StatusDown_SetVisibility(u8 val) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->visibility_flag = val;
    }
}

// DECOMP_FUNC(0x0028cd5c, 28)
u32 StatusDown_GetField2384() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->field_2384;
}

// DECOMP_FUNC(0x0028cd78, 36)
bool StatusDown_IsInactiveOrState0() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return true;
    }
    return work->state == 0;
}

// DECOMP_FUNC(0x00293d2c, 36)
bool StatusDown_IsNotTransitioning() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return (work->state != 0x12 && work->state != 0x14);
}

// DECOMP_FUNC(0x00293d50, 20)
u8 StatusDown_GetActiveMode() {
    // This fixed-ROM global is a pointer slot at 0x0044E190.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->active_mode;
}

// DECOMP_FUNC(0x00293e30, 28)
s8 StatusDown_GetStatusMode() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->status_mode;
}

// DECOMP_FUNC(0x002956ac, 20)
u32 StatusDown_GetField53C() {
    // Keep the linked image's absolute pointer-slot literal in the object.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->field_53c;
}

// DECOMP_FUNC(0x0029c6c4, 24)
void StatusDown_SetFlag412(u8 val) {
    // Preserve the target's absolute pointer-slot literal and null-guarded store.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->flag_412 = val;
    }
}

// DECOMP_FUNC(0x0029c70c, 32)
bool StatusDown_IsNotState1() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 1;
}

// DECOMP_FUNC(0x0029c72c, 32)
bool StatusDown_IsNotState2() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 2;
}

// DECOMP_FUNC(0x002d9618, 36)
void StatusDown_EnterState3_Alt() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 3;
    work->prev_state = prev;
}

// DECOMP_FUNC(0x002efe0c, 32)
bool StatusDown_IsNotState4() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 4;
}

// DECOMP_FUNC(0x002efe2c, 28)
s8 StatusDown_GetField2388() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->field_2388;
}

// DECOMP_FUNC(0x002efe48, 68)
void StatusDown_SetSubIdsB(const u16* ids, s32 count) {
    if (count > 8) {
        return;
    }
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    for (int i = 0; i < 8; i++) {
        work->sub_ids_b[i] = 0;
    }
    AsdMem_Copy(work->sub_ids_b, ids, count * sizeof(u16));
}

// DECOMP_FUNC(0x002efe8c, 24)
void StatusDown_SetFlag411(u8 val) {
    // Preserve the target's absolute pointer-slot literal and null-guarded store.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->flag_411 = val;
    }
}

// DECOMP_FUNC(0x002efea4, 36)
void StatusDown_EnterState4() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 4;
    work->prev_state = prev;
    StatusDown_SetupTouchRegions();
}

// DECOMP_FUNC(0x002f6524, 44)
bool StatusDown_IsState7() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return false;
    }
    return work->state == 7;
}

// DECOMP_FUNC(0x002f66e8, 36)
void StatusDown_EnterState3() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 3;
    work->prev_state = prev;
}

// DECOMP_FUNC(0x0030aa98, 40)
void StatusDown_EnterState6_Simple() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        u32 prev = work->state;
        work->state = 6;
        work->prev_state = prev;
    }
}

// DECOMP_FUNC(0x0030aac0, 32)
bool StatusDown_IsState15() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state == 0xF;
}

// DECOMP_FUNC(0x0030aae0, 32)
bool StatusDown_IsState10() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state == 0xA;
}

// DECOMP_FUNC(0x0030ab00, 52)
void StatusDown_EnterState14(s32 selected_result) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (selected_result == 0) {
        work->selected_result = -1;
    }
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 0xE;
    work->prev_state = prev;
}

// DECOMP_FUNC(0x00317f80, 36)
void StatusDown_RequestClose() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->request_close_flag = 1;
    }
}

// DECOMP_FUNC(0x0032303c, 40)
s32 StatusDown_GetSelectedPartyIndex() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return -1;
    }
    return camp_func_0029f248(&work->list_cursor_main);
}

} // extern "C"
