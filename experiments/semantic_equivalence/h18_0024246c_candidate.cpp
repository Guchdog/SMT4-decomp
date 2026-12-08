#include "types.h"

namespace {

struct EffectEditorMenuEntryView {
    const char* name;   // +0x00
    u8 type;            // +0x04
    u8 pad_05[3];       // +0x05..+0x08
    void* callback_a;   // +0x08
    void* callback_b;   // +0x0C
    void* payload;      // +0x10
    f32 value;          // +0x14
};

static_assert(offsetof(EffectEditorMenuEntryView, name) == 0x00);
static_assert(offsetof(EffectEditorMenuEntryView, type) == 0x04);
static_assert(offsetof(EffectEditorMenuEntryView, callback_a) == 0x08);
static_assert(offsetof(EffectEditorMenuEntryView, callback_b) == 0x0C);
static_assert(offsetof(EffectEditorMenuEntryView, payload) == 0x10);
static_assert(offsetof(EffectEditorMenuEntryView, value) == 0x14);
static_assert(sizeof(EffectEditorMenuEntryView) == 0x18);

struct EffectEditorPartDescView {
    const char* name;   // +0x00
    u16 id;             // +0x04
    u8 pad_06[2];       // +0x06..+0x08
    u16 key;            // +0x08
    u8 pad_0a[2];       // +0x0A..+0x0C
    void* data;         // +0x0C
    u32 data_size;      // +0x10
    u32 value;          // +0x14
    u16 key2;           // +0x18
    u8 pad_1a[2];       // +0x1A..+0x1C
    void* row;          // +0x1C
};

static_assert(offsetof(EffectEditorPartDescView, name) == 0x00);
static_assert(offsetof(EffectEditorPartDescView, id) == 0x04);
static_assert(offsetof(EffectEditorPartDescView, key) == 0x08);
static_assert(offsetof(EffectEditorPartDescView, data) == 0x0C);
static_assert(offsetof(EffectEditorPartDescView, data_size) == 0x10);
static_assert(offsetof(EffectEditorPartDescView, key2) == 0x18);
static_assert(offsetof(EffectEditorPartDescView, row) == 0x1C);
static_assert(sizeof(EffectEditorPartDescView) == 0x20);

struct EffectEditorSlotView {
    EffectEditorPartDescView* desc;  // +0x00
    void* owner;                     // +0x04
    void* element;                   // +0x08
    u32 field_0c;                    // +0x0C
    u32 field_10;                    // +0x10
    u32 field_14;                    // +0x14
    u8 pad_18[4];                    // +0x18..+0x1C
};

static_assert(offsetof(EffectEditorSlotView, desc) == 0x00);
static_assert(offsetof(EffectEditorSlotView, owner) == 0x04);
static_assert(offsetof(EffectEditorSlotView, element) == 0x08);
static_assert(offsetof(EffectEditorSlotView, field_0c) == 0x0C);
static_assert(offsetof(EffectEditorSlotView, field_10) == 0x10);
static_assert(offsetof(EffectEditorSlotView, field_14) == 0x14);
static_assert(sizeof(EffectEditorSlotView) == 0x1C);

struct EffectEditorMenuTargetView {
    u8 pad_00[4];       // +0x00..+0x04
    u32 field_04;       // +0x04
    u32 field_08;       // +0x08
};

static_assert(offsetof(EffectEditorMenuTargetView, field_04) == 0x04);
static_assert(offsetof(EffectEditorMenuTargetView, field_08) == 0x08);

struct EffectEditorWidgetView {
    void* owner;        // +0x00
    u32 field_04;       // +0x04
    u32 field_08;       // +0x08
    u32 mode;           // +0x0C
    u32 flags;          // +0x10
    void* menu;         // +0x14
    u32 menu_count;     // +0x18
};

static_assert(offsetof(EffectEditorWidgetView, owner) == 0x00);
static_assert(offsetof(EffectEditorWidgetView, field_04) == 0x04);
static_assert(offsetof(EffectEditorWidgetView, field_08) == 0x08);
static_assert(offsetof(EffectEditorWidgetView, mode) == 0x0C);
static_assert(offsetof(EffectEditorWidgetView, flags) == 0x10);
static_assert(offsetof(EffectEditorWidgetView, menu) == 0x14);
static_assert(offsetof(EffectEditorWidgetView, menu_count) == 0x18);
static_assert(sizeof(EffectEditorWidgetView) == 0x1C);

struct EffectEditorStateView {
    u8 flag_00;             // +0x00
    u8 frame_counter;       // +0x01
    u8 pad_02[4];           // +0x02..+0x06
    u8 flag_06;             // +0x06
    u8 flag_07;             // +0x07
    u8 flag_08;             // +0x08
    u8 speed_mode;          // +0x09
    u8 pad_0a[2];           // +0x0A..+0x0C
    s32 list_offset;        // +0x0C
    void* selected_part;    // +0x10
    void* parts;            // +0x14
    void* active_element;   // +0x18
    void* element;          // +0x1C
    void* work_part;        // +0x20
    void* part_track;       // +0x24
    u8 pad_28[0x0C];        // +0x28..+0x34
    void* menu_current;     // +0x34
    void* menu_pending;     // +0x38
    u8 pad_3c[0x10];        // +0x3C..+0x4C
    u32 field_4c;           // +0x4C
    u32 field_50;           // +0x50
    u32 field_54;           // +0x54
    u32 field_58;           // +0x58
    u32 field_5c;           // +0x5C
    u32 field_60;           // +0x60
    u32 field_64;           // +0x64
    u32 field_68;           // +0x68
};

static_assert(offsetof(EffectEditorStateView, speed_mode) == 0x09);
static_assert(offsetof(EffectEditorStateView, list_offset) == 0x0C);
static_assert(offsetof(EffectEditorStateView, selected_part) == 0x10);
static_assert(offsetof(EffectEditorStateView, parts) == 0x14);
static_assert(offsetof(EffectEditorStateView, active_element) == 0x18);
static_assert(offsetof(EffectEditorStateView, element) == 0x1C);
static_assert(offsetof(EffectEditorStateView, work_part) == 0x20);
static_assert(offsetof(EffectEditorStateView, part_track) == 0x24);
static_assert(offsetof(EffectEditorStateView, menu_current) == 0x34);
static_assert(offsetof(EffectEditorStateView, menu_pending) == 0x38);
static_assert(offsetof(EffectEditorStateView, field_4c) == 0x4C);
static_assert(offsetof(EffectEditorStateView, field_50) == 0x50);
static_assert(offsetof(EffectEditorStateView, field_54) == 0x54);
static_assert(offsetof(EffectEditorStateView, field_58) == 0x58);
static_assert(offsetof(EffectEditorStateView, field_60) == 0x60);
static_assert(offsetof(EffectEditorStateView, field_64) == 0x64);
static_assert(offsetof(EffectEditorStateView, field_68) == 0x68);

constexpr u32 kEffectEditorCursorAddr = 0x0044F858u;
constexpr u32 kEffectEditorListAddr = 0x0044F8C8u;
constexpr u32 kEffectEditorAddr = 0x0044EA80u;
constexpr u32 kEditorDrawDescAddr = 0x004D8CA0u;
constexpr u32 kUiTextFormatThumbAddr = 0x002BE7FDu;  // 0x002BE7FC | 1 (Thumb)

inline EffectEditorWidgetView& g_EffectEditorCursor() {
    return *reinterpret_cast<EffectEditorWidgetView*>(kEffectEditorCursorAddr);
}

inline EffectEditorWidgetView& g_EffectEditorList() {
    return *reinterpret_cast<EffectEditorWidgetView*>(kEffectEditorListAddr);
}

inline EffectEditorStateView& g_EffectEditor() {
    return *reinterpret_cast<EffectEditorStateView*>(kEffectEditorAddr);
}

inline void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 a5) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, a4, a5);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void AsdMem_Copy(void* dst, const void* src, u32 size) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002C5FF4u)(dst, src, size);
}

inline void AsdMem_CopyLarge(void* dst, const void* src, u32 size) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002BCF58u)(dst, src, size);
}

inline char* AsdString_Strcpy(char* dst, const char* src) {
    return reinterpret_cast<char* (*)(char*, const char*)>(0x002BF86Cu)(dst, src);
}

inline void UiText_Format(char* dst, const char* fmt, const char* arg) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(kUiTextFormatThumbAddr)(
        dst, fmt, arg);
}

inline void AsdUiObject_CreateAndReset(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x0024DFA4u)(obj);
}

inline void AsdUiObject_Update(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x0024DF5Cu)(obj);
}

inline u32 UiInput_Trigger2(u32 id) {
    return reinterpret_cast<u32 (*)(u32)>(0x002BFFBCu)(id);
}

inline void UiInput_Reset(u32 id) {
    reinterpret_cast<void (*)(u32)>(0x0024DF94u)(id);
}

inline void AsdDrawDesc_Init(void* desc) {
    reinterpret_cast<void (*)(void*)>(0x002A3FF8u)(desc);
}

inline void* EffParts_LoadElement(void* element) {
    return reinterpret_cast<void* (*)(void*)>(0x0019DA14u)(element);
}

inline void* AsdRes_ResolveOffset(void* record) {
    return reinterpret_cast<void* (*)(void*)>(0x0024C60Cu)(record);
}

inline void* EffParts_CreateById(u32 id) {
    return reinterpret_cast<void* (*)(u32)>(0x00192168u)(id);
}

inline void EffParts_SetData(void* part, const void* data, u32 size, u32 key) {
    reinterpret_cast<void (*)(void*, const void*, u32, u32)>(0x0024972Cu)(
        part, data, size, key);
}

inline void EffParts_SetRow(void* part, const void* row, u32 key) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x001E192Cu)(part, row, key);
}

inline void EffParts_SetValue(void* part, const void* value, u32 size, u32 key) {
    reinterpret_cast<void (*)(void*, const void*, u32, u32)>(0x0025CC14u)(
        part, value, size, key);
}

inline void* EffParts_WrapElement(void* parts, void* element) {
    return reinterpret_cast<void* (*)(void*, void*)>(0x002C79C8u)(parts, element);
}

inline void* AsdPart_Wrap(void* element) {
    return reinterpret_cast<void* (*)(void*)>(0x0024FE64u)(element);
}

inline void AsdPart_Update3(void* part) {
    reinterpret_cast<void (*)(void*)>(0x00250440u)(part);
}

inline u32 AsdParts_Count(void* parts) {
    return reinterpret_cast<u32 (*)(void*)>(0x00246A74u)(parts);
}

inline void AsdPart_Close(void* part, u32 flag) {
    reinterpret_cast<void (*)(void*, u32)>(0x00262BD4u)(part, flag);
}

inline void AsdPart_Release(void* part, u32 flag) {
    reinterpret_cast<void (*)(void*, u32)>(0x00262C1Cu)(part, flag);
}

inline int Ui_PressedB(u32 id) {
    if (UiInput_Trigger2(id) != 0u) {
        return 1;
    }
    UiInput_Reset(id);
    return UiInput_Trigger2(id) != 0u ? 1 : 0;
}

}  // namespace

extern "C" u32 h18_0024246c_candidate(void* owner,
                                      const EffectEditorSlotView* slots,
                                      u32 count) {
    const u32 work_size = count * 0x2Cu;
    u8* work = static_cast<u8*>(
        AsdWork_Alloc(0x10000u, 0x100u, 0u, work_size, 0x10u, 1u));

    auto* menu = reinterpret_cast<EffectEditorMenuEntryView*>(work);
    char* label = reinterpret_cast<char*>(work + count * 0x18u);
    u32 menu_count = 0u;

    if (count != 0u) {
        for (u32 i = 0u; i < count; ++i) {
            const EffectEditorSlotView* slot = slots + i;
            if (slot->desc == nullptr) {
                continue;
            }
            UiText_Format(label, "%-14s", slot->desc->name);

            menu[menu_count].name = label;
            menu[menu_count].type = 0u;
            menu[menu_count].callback_a = nullptr;
            menu[menu_count].callback_b = nullptr;
            menu[menu_count].payload = nullptr;
            menu[menu_count].value = static_cast<f32>(i);
            ++menu_count;
            label += 0x14;
        }
    }

    EffectEditorWidgetView& list = g_EffectEditorList();
    EffectEditorStateView& editor = g_EffectEditor();
    list.menu_count = menu_count;
    list.menu = menu;

    const auto* target = static_cast<const EffectEditorMenuTargetView*>(editor.menu_current);
    list.field_04 = target->field_04;
    list.field_08 = target->field_08;

    if (menu_count <= list.mode) {
        list.mode = menu_count - 1u;
    }

    const u32 previous_selection = list.mode;
    list.owner = owner;

    if (editor.speed_mode == 0u) {
        AsdUiObject_CreateAndReset(&list);
    }
    AsdUiObject_Update(&list);

    u32 result;
    if (Ui_PressedB(0u) != 0 && menu_count != 0u) {
        const u32 index = static_cast<u32>(menu[list.mode].value);
        const EffectEditorSlotView* slot = slots + index;

        AsdDrawDesc_Init(reinterpret_cast<void*>(kEditorDrawDescAddr));

        void* part;
        if (slot->element != nullptr) {
            part = EffParts_LoadElement(slot->element);
            AsdMem_Copy(slot->desc->data,
                        AsdRes_ResolveOffset(part),
                        slot->desc->data_size);
        } else {
            part = EffParts_CreateById(slot->desc->id);
            if (slot->desc->data != nullptr) {
                EffParts_SetData(part,
                                 slot->desc->data,
                                 slot->desc->data_size,
                                 slot->desc->key);
            }
            if (slot->desc->row != nullptr) {
                EffParts_SetRow(part, slot->desc->row, slot->desc->key2);
            } else {
                u32 zero = 0u;
                EffParts_SetValue(part, &zero, 4u, 4u);
            }
        }

        editor.field_4c = 0u;
        editor.field_50 = 0u;
        editor.field_54 = 1u;
        editor.field_58 = 0u;
        editor.field_60 = 0u;
        editor.field_64 = 0u;
        editor.field_68 = 0u;

        u8* track = static_cast<u8*>(EffParts_WrapElement(editor.parts, part));
        editor.part_track = track;

        AsdString_Strcpy(reinterpret_cast<char*>(track + 0x9C), slot->desc->name);
        *reinterpret_cast<u32*>(track + 0x40) = slot->field_0c;
        *reinterpret_cast<u32*>(track + 0x44) = slot->field_10;
        *reinterpret_cast<u32*>(track + 0x48) = slot->field_14;
        *reinterpret_cast<u8*>(track + 0x88) = 8u;
        *reinterpret_cast<u8*>(track + 0x89) = 0u;
        *reinterpret_cast<u8*>(track + 0x8A) = 0u;

        AsdMem_CopyLarge(reinterpret_cast<void*>(kEditorDrawDescAddr), track, 0x80u);

        editor.element = *reinterpret_cast<void**>(track + 0x90);
        if (slot->desc->data != nullptr) {
            EffParts_SetData(editor.element,
                             slot->desc->data,
                             slot->desc->data_size,
                             slot->desc->key);
        }

        void* active = AsdPart_Wrap(editor.element);
        AsdPart_Update3(active);
        editor.active_element = active;
        editor.menu_pending = slot->owner;

        const u32 part_count = AsdParts_Count(editor.parts);
        if (part_count > 0x15u) {
            editor.list_offset = static_cast<s32>(part_count - 0x15u);
            g_EffectEditorCursor().mode = 0x14u;
        } else {
            editor.list_offset = 0;
            g_EffectEditorCursor().mode = part_count - 1u;
        }

        *reinterpret_cast<void**>(static_cast<u8*>(slot->owner) + 0x34) =
            &g_EffectEditorCursor();

        editor.field_4c = 0u;
        editor.field_50 = 0u;
        editor.field_54 = 1u;
        editor.field_58 = 0u;
        editor.field_60 = 0u;
        editor.field_64 = 0u;
        editor.field_68 = 0u;

        result = 0x00800000u;
        if (editor.work_part != nullptr) {
            AsdPart_Close(editor.work_part, 3u);
            editor.work_part = nullptr;
        }
    } else {
        if (UiInput_Trigger2(1u) == 0u) {
            UiInput_Reset(1u);
            result = UiInput_Trigger2(1u) == 0u ? 0x00200001u : 0u;
        } else {
            result = 0u;
        }

        if ((result & 1u) != 0u) {
            if (menu_count != 0u) {
                const u32 selection = list.mode;
                const u32 index = static_cast<u32>(menu[selection].value);
                const EffectEditorSlotView* slot = slots + index;

                bool unchanged = false;
                if (editor.work_part != nullptr) {
                    if (selection == previous_selection) {
                        unchanged = true;
                    } else {
                        AsdPart_Close(editor.work_part, 3u);
                        editor.work_part = nullptr;
                    }
                }

                if (!unchanged && slot->element != nullptr) {
                    if (editor.selected_part != nullptr) {
                        AsdPart_Release(editor.selected_part, 3u);
                        editor.selected_part = nullptr;
                    }

                    AsdDrawDesc_Init(reinterpret_cast<void*>(kEditorDrawDescAddr));
                    *reinterpret_cast<u32*>(kEditorDrawDescAddr + 0x40u) = slot->field_0c;
                    *reinterpret_cast<u32*>(kEditorDrawDescAddr + 0x44u) = slot->field_10;
                    *reinterpret_cast<u32*>(kEditorDrawDescAddr + 0x48u) = slot->field_14;

                    void* element = EffParts_LoadElement(slot->element);
                    editor.work_part = AsdPart_Wrap(element);
                    AsdPart_Close(element, 3u);
                }
            }
        } else if (editor.work_part != nullptr) {
            AsdPart_Close(editor.work_part, 3u);
            editor.work_part = nullptr;
        }
    }

    AsdMem_Free(work);
    return result;
}
