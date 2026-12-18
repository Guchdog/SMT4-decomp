#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffectPartSlot {
    u32 flags;  // +0x00
    u32 key;    // +0x04
    void* part; // +0x08
};
static_assert(offsetof(EffectPartSlot, flags) == 0x00);
static_assert(offsetof(EffectPartSlot, key) == 0x04);
static_assert(offsetof(EffectPartSlot, part) == 0x08);
static_assert(sizeof(EffectPartSlot) == 0x0C);

struct AsdModelSource {
    u8 pad_00[0x0C]; // +0x00..+0x0C
    void* atbc;      // +0x0C
};
static_assert(offsetof(AsdModelSource, atbc) == 0x0C);

struct AsdModelWork {
    u8 pad_00[0x04];              // +0x00..+0x04
    AsdModelSource* source;       // +0x04
    u8 pad_08[0x98];              // +0x08..+0xA0
    s32 effect_part_count;        // +0xA0
    EffectPartSlot* effect_parts; // +0xA4
};
static_assert(offsetof(AsdModelWork, source) == 0x04);
static_assert(offsetof(AsdModelWork, effect_part_count) == 0xA0);
static_assert(offsetof(AsdModelWork, effect_parts) == 0xA4);

inline void AsdMem_FreeSmall(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C2430u)(ptr);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void AsdModel_ReloadEffectParts(
    AsdModelWork* model, const void* atbc, s32 filter) {
    reinterpret_cast<void (*)(AsdModelWork*, const void*, s32)>(0x0014ECE0u)(
        model, atbc, filter);
}

} // namespace

extern "C" void h18_0014ec68_candidate(AsdModelWork* model, s32 filter) {
    for (s32 i = 0; i < model->effect_part_count; ++i) {
        EffectPartSlot* const slot = &model->effect_parts[i];
        AsdMem_FreeSmall(slot->part);
        slot->part = nullptr;
    }

    if (model->effect_parts != nullptr) {
        AsdMem_Free(model->effect_parts);
        model->effect_parts = nullptr;
    }
    model->effect_part_count = 0;

    AsdModel_ReloadEffectParts(model, model->source->atbc, filter);
}
