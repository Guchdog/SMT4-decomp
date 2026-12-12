#include "types.h"

namespace {

struct AsdListBoxEntry {
    const char* name;             // +0x00
    u8 type;                      // +0x04
    u8 pad_05[0x03];              // +0x05..+0x08
    const char* text;             // +0x08
    s32 value;                    // +0x0C
    u32 param_a;                  // +0x10
    u32 param_b;                  // +0x14
    u8 subtype;                   // +0x18
    u8 pad_19[0x03];              // +0x19..+0x1C
    const AsdListBoxEntry* next;  // +0x1C
};

static_assert(offsetof(AsdListBoxEntry, name) == 0x00);
static_assert(offsetof(AsdListBoxEntry, type) == 0x04);
static_assert(offsetof(AsdListBoxEntry, text) == 0x08);
static_assert(offsetof(AsdListBoxEntry, value) == 0x0C);
static_assert(offsetof(AsdListBoxEntry, param_a) == 0x10);
static_assert(offsetof(AsdListBoxEntry, param_b) == 0x14);
static_assert(offsetof(AsdListBoxEntry, subtype) == 0x18);
static_assert(offsetof(AsdListBoxEntry, next) == 0x1C);
static_assert(sizeof(AsdListBoxEntry) == 0x20);

struct AsdListBoxItem {
    u32 id;              // +0x00
    u8 type;             // +0x04
    u8 subtype;          // +0x05
    char name[0x100];    // +0x06
    char name2[0x100];   // +0x106
    u8 pad_206[0x02];    // +0x206..+0x208
    u32 field_208;       // +0x208
    f32 field_20c;       // +0x20C
    u32 field_210;       // +0x210
    u32 field_214;       // +0x214
    u8 pad_218[0x04];    // +0x218..+0x21C
    void* link;          // +0x21C
};

static_assert(offsetof(AsdListBoxItem, id) == 0x00);
static_assert(offsetof(AsdListBoxItem, type) == 0x04);
static_assert(offsetof(AsdListBoxItem, subtype) == 0x05);
static_assert(offsetof(AsdListBoxItem, name) == 0x06);
static_assert(offsetof(AsdListBoxItem, name2) == 0x106);
static_assert(offsetof(AsdListBoxItem, field_208) == 0x208);
static_assert(offsetof(AsdListBoxItem, field_20c) == 0x20C);
static_assert(offsetof(AsdListBoxItem, field_210) == 0x210);
static_assert(offsetof(AsdListBoxItem, field_214) == 0x214);
static_assert(offsetof(AsdListBoxItem, link) == 0x21C);
static_assert(sizeof(AsdListBoxItem) == 0x220);

struct AsdListBox {
    u8 pad_00[0x28];   // +0x00..+0x28
    u32 field_28;      // +0x28
    u8 pad_2c[0x40];   // +0x2C..+0x6C
    u32 field_6c;      // +0x6C
    u32 item_count;    // +0x70
};

static_assert(offsetof(AsdListBox, field_28) == 0x28);
static_assert(offsetof(AsdListBox, field_6c) == 0x6C);
static_assert(offsetof(AsdListBox, item_count) == 0x70);

constexpr u32 kListCallbackAddr = 0x002E117Cu;

inline void* AsdRef_Get(void* handle) {
    return reinterpret_cast<void* (*)(void*)>(0x002C0AC8u)(handle);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdString_Copy(char* dst, const char* src, u32 max_len) {
    reinterpret_cast<void (*)(char*, const char*, u32)>(0x00262B60u)(
        dst, src, max_len);
}

inline void AsdList_func_002b2814(void* list, void* item, void* callback) {
    reinterpret_cast<void (*)(void*, void*, void*)>(0x002B2814u)(
        list, item, callback);
}

inline void AsdListBox_Relayout(void* handle) {
    reinterpret_cast<void (*)(void*)>(0x00259D88u)(handle);
}

inline void AsdListBox_AdvanceCounter(void* counter) {
    reinterpret_cast<void (*)(void*)>(0x002D567Cu)(counter);
}

inline AsdListBoxItem* AsdListBox_FindItem(void* handle, u32 id) {
    return reinterpret_cast<AsdListBoxItem* (*)(void*, u32)>(0x00254FF0u)(
        handle, id);
}

}  // namespace

extern "C" void h18_0025c550_candidate(void* obj, const void* entries, s32 count) {
    if (count <= 0) {
        return;
    }

    const auto* entry_list = static_cast<const AsdListBoxEntry*>(entries);
    for (u32 i = 0; i < static_cast<u32>(count); ++i) {
        const AsdListBoxEntry* entry = &entry_list[i];

        auto* box = static_cast<AsdListBox*>(AsdRef_Get(obj));
        auto* item = static_cast<AsdListBoxItem*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, 0x220u, 1u));

        AsdString_Copy(item->name, entry->name, 0x100u);
        item->type = 0u;
        item->id = box->item_count;
        box->item_count = box->item_count + 1u;

        AsdList_func_002b2814(box, item, reinterpret_cast<void*>(kListCallbackAddr));
        AsdListBox_Relayout(obj);
        AsdListBox_AdvanceCounter(reinterpret_cast<u8*>(box) + 0x0C);
        box->field_6c = box->field_28;

        const u32 id = item->id;
        switch (entry->type) {
        case 1: {
            AsdListBoxItem* found = AsdListBox_FindItem(obj, id);
            if (found != nullptr) {
                found->type = 1u;
                if (entry->text != nullptr) {
                    AsdString_Copy(found->name2, entry->text, 0x100u);
                }
                AsdListBox_Relayout(obj);
            }
            break;
        }
        case 2: {
#ifdef MUTANT_WRONG_BOOL_NORM
            const u32 value = static_cast<u32>(entry->value);
#else
            const u32 value = (entry->value != 0) ? 1u : 0u;
#endif
            AsdListBoxItem* found = AsdListBox_FindItem(obj, id);
            if (found != nullptr) {
                found->type = 2u;
                found->field_208 = value;
                found->field_210 = 0u;
                found->field_214 = 1u;
                AsdListBox_Relayout(obj);
            }
            break;
        }
        case 3: {
            AsdListBoxItem* found = AsdListBox_FindItem(obj, id);
            if (found != nullptr) {
                found->field_208 = static_cast<u32>(entry->value);
                found->type = 3u;
                found->field_210 = entry->param_a;
                found->field_214 = entry->param_b;
                found->subtype = entry->subtype;
                AsdListBox_Relayout(obj);
            }
            break;
        }
        case 4: {
            AsdListBoxItem* found = AsdListBox_FindItem(obj, id);
            if (found != nullptr) {
#ifdef MUTANT_RAW_CASE4_VALUE
                union {
                    s32 i;
                    f32 f;
                } raw_bits{entry->value};
                found->field_20c = raw_bits.f;
#else
                found->field_20c = static_cast<f32>(entry->value);
#endif
                found->field_210 = entry->param_a;
                found->type = 4u;
                found->field_214 = entry->param_b;
                AsdListBox_Relayout(obj);
            }
            break;
        }
        default:
            break;
        }

#ifndef MUTANT_SKIP_LINK
        if (entry->next != nullptr) {
            AsdListBoxItem* found = AsdListBox_FindItem(obj, id);
            if (found != nullptr) {
                found->link = const_cast<AsdListBoxEntry*>(entry->next);
            }
        }
#endif
    }
}
