#include "types.h"
#include <cstddef>

namespace {

struct AsdListBoxView {
    u8 pad_00[0x28];
    u32 field_28;    // +0x28
    u8 pad_2c[0x40];
    u32 field_6c;    // +0x6C
    u32 item_count;  // +0x70
};

static_assert(offsetof(AsdListBoxView, field_28) == 0x28);
static_assert(offsetof(AsdListBoxView, field_6c) == 0x6C);
static_assert(offsetof(AsdListBoxView, item_count) == 0x70);

struct AsdListBoxItemView {
    u32 id;          // +0x00
    u8 type;         // +0x04
    u8 pad_05;       // +0x05
    char name[0x100]; // +0x06
    u8 pad_106[0x220 - 0x106];
};

static_assert(offsetof(AsdListBoxItemView, id) == 0x00);
static_assert(offsetof(AsdListBoxItemView, type) == 0x04);
static_assert(offsetof(AsdListBoxItemView, name) == 0x06);
static_assert(sizeof(AsdListBoxItemView) == 0x220);

constexpr u32 kAsdListBoxItemSize = 0x220u;
constexpr u32 kAsdListBoxNameMax = 0x100u;
constexpr u32 kAsdListBoxCounterOffset = 0x0Cu;
constexpr u32 kAsdListCallbackAddr = 0x002E117Cu;

} // namespace

extern "C" {
void* AsdRef_Get(void* handle);
void* AsdMem_Alloc(u32 align, u32 pool, u32 flags, u32 size, u32 tag);
void AsdString_Copy(char* dst, const char* src, u32 max_len);
void AsdList_func_002b2814(void* list, void* item, void* callback);
void AsdListBox_Relayout(void* handle);
void AsdListBox_AdvanceCounter(void* counter);
}

extern "C" u32 h18_002272d0_candidate(void* handle, const char* name) {
    auto* box = reinterpret_cast<AsdListBoxView*>(AsdRef_Get(handle));
    auto* item = reinterpret_cast<AsdListBoxItemView*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, kAsdListBoxItemSize, 1u)
    );

    AsdString_Copy(item->name, name, kAsdListBoxNameMax);
    item->type = 0u;
    item->id = box->item_count;
    box->item_count = box->item_count + 1u;

    AsdList_func_002b2814(
        box,
        item,
        reinterpret_cast<void*>(kAsdListCallbackAddr)
    );
    AsdListBox_Relayout(handle);
    AsdListBox_AdvanceCounter(reinterpret_cast<u8*>(box) + kAsdListBoxCounterOffset);
    box->field_6c = box->field_28;

    return item->id;
}
