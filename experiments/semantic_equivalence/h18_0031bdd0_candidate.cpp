#include "engine/asd_frame.h"

extern "C" {
bool Flag_CheckEventBit(u32 flag_id);
void* AsdTable_FindNpcRow(u32 id);
void* AsdTable_GetRowEntry(void* row, u32 index);
void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
void AsdMem_Zero(void* ptr, u32 size);
s32 AsdScene_LoadMode();
int AsdRow_Has(void* bundle, u32 key, u32 sub, u32 mode);
void* AsdRow_Request(void* bundle, u32 key, u32 sub, u32 flags);
void* AsdRow_LoadNow(u32 key, u32 sub);
}

namespace {

using smt4::engine::Npc2dSprite;

constexpr u32 kCampMessageBundleAddr = 0x00433158u;
constexpr u32 kEventBitRequireRow = 0x522u;
constexpr u32 kSpriteSize = 0x98u;
constexpr u32 kUiCallback0 = 0x001DFB60u;
constexpr u32 kUiCallback1 = 0x002DB8C4u;

inline void* ReadCampMessageBundle() {
    return *reinterpret_cast<void* const*>(
        static_cast<std::uintptr_t>(kCampMessageBundleAddr));
}

void LoadRowKey(Npc2dSprite* sprite) {
    if (AsdScene_LoadMode() != 0) {
        sprite->field_0c = 1u;
        return;
    }

    sprite->field_0c = 0u;
    void* bundle = ReadCampMessageBundle();
    const u32 key = sprite->field_3c;
    const u32 sub = sprite->field_40;
    if (AsdRow_Has(bundle, key, sub, 1u) != 0) {
        AsdRow_Request(bundle, key, sub, 0x10000u);
    } else {
        AsdRow_LoadNow(key, sub);
    }
}

}  // namespace

extern "C" void* h18_0031bdd0_candidate(u32 id, u32 variant, u32 arg2) {
    if (Flag_CheckEventBit(kEventBitRequireRow)) {
        void* row = AsdTable_FindNpcRow(id);
        if (AsdTable_GetRowEntry(row, arg2) == nullptr) {
            return nullptr;
        }
    }

    Npc2dSprite* sprite = static_cast<Npc2dSprite*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, kSpriteSize, 1u));
    AsdMem_Zero(sprite, kSpriteSize);

    sprite->field_20 = 1.0f;
    sprite->field_24 = 1.0f;
    sprite->field_28 = 0.0f;
    sprite->field_44 = -1;
    sprite->field_00 = id;
    sprite->field_04 = 0x41u;
    sprite->field_50 = arg2;
    sprite->field_3c = 3u;

    sprite->field_54 = AsdTable_FindNpcRow(id);
    const void* entry = AsdTable_GetRowEntry(sprite->field_54, sprite->field_50);
    sprite->field_40 = *reinterpret_cast<const u16*>(entry);

    switch (variant) {
    case 0u:
        sprite->field_10 = 0xFFFFFFECu;
        sprite->field_1c = -48.0f;
        sprite->field_38 = 3u;
        break;
    case 1u:
        sprite->field_10 = 0xA0u;
        sprite->field_1c = 48.0f;
        sprite->field_38 = 4u;
        break;
    case 2u:
        sprite->field_10 = 0x48u;
        sprite->field_28 = 0.25f;
        sprite->field_1c = 0.0f;
        sprite->field_24 = 0.0f;
        sprite->field_38 = 5u;
        break;
    default:
        break;
    }

    LoadRowKey(sprite);

    sprite->field_18 = 0.3f;
    return AsdUi_Create("EVE_2dTex", 2u, 0u, 0u, kUiCallback0, kUiCallback1, sprite);
}
