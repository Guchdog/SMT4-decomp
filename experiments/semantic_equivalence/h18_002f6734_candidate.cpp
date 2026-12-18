#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct WhisperEffectEntry {
    u8* ptr_00;      // +0x00
    u8* ptr_04;      // +0x04
    u8 pad_08[0x08]; // +0x08..+0x10
    u8* ptr_10;      // +0x10
    u32 count;       // +0x14
    u32 rand_value;  // +0x18
    u8 pad_1c[0x18]; // +0x1C..+0x34
};
static_assert(offsetof(WhisperEffectEntry, ptr_00) == 0x00);
static_assert(offsetof(WhisperEffectEntry, ptr_04) == 0x04);
static_assert(offsetof(WhisperEffectEntry, ptr_10) == 0x10);
static_assert(offsetof(WhisperEffectEntry, count) == 0x14);
static_assert(offsetof(WhisperEffectEntry, rand_value) == 0x18);
static_assert(sizeof(WhisperEffectEntry) == 0x34);

struct WhisperEffectWork {
    void* task;                    // +0x00
    u8 pad_04[0x08];               // +0x04..+0x0C
    u32 event_id;                  // +0x0C
    f32 field_10;                  // +0x10
    u8 pad_14[0x0C];               // +0x14..+0x20
    f32 rand_f32_0;                // +0x20
    f32 field_24;                  // +0x24
    u32 field_28;                  // +0x28
    u8 pad_2c[0x14];               // +0x2C..+0x40
    f32 rand_f32_1;                // +0x40
    f32 field_44;                  // +0x44
    u32 field_48;                  // +0x48
    u8 pad_4c[0x24];               // +0x4C..+0x70
    u32 field_70;                  // +0x70
    u8 pad_74[0x1C];               // +0x74..+0x90
    u32 field_90;                  // +0x90
    u8 pad_94[0x0C];               // +0x94..+0xA0
    f32 field_a0;                  // +0xA0
    u8 pad_a4[0x0C];               // +0xA4..+0xB0
    u32 field_b0;                  // +0xB0
    u8 pad_b4[0x10];               // +0xB4..+0xC4
    WhisperEffectEntry entries[5]; // +0xC4..+0x1C8 (last accessed field is +0x1AC; alloc size 0x1B8)
};
static_assert(offsetof(WhisperEffectWork, task) == 0x00);
static_assert(offsetof(WhisperEffectWork, event_id) == 0x0C);
static_assert(offsetof(WhisperEffectWork, field_10) == 0x10);
static_assert(offsetof(WhisperEffectWork, rand_f32_0) == 0x20);
static_assert(offsetof(WhisperEffectWork, field_24) == 0x24);
static_assert(offsetof(WhisperEffectWork, field_28) == 0x28);
static_assert(offsetof(WhisperEffectWork, rand_f32_1) == 0x40);
static_assert(offsetof(WhisperEffectWork, field_44) == 0x44);
static_assert(offsetof(WhisperEffectWork, field_48) == 0x48);
static_assert(offsetof(WhisperEffectWork, field_70) == 0x70);
static_assert(offsetof(WhisperEffectWork, field_90) == 0x90);
static_assert(offsetof(WhisperEffectWork, field_a0) == 0xA0);
static_assert(offsetof(WhisperEffectWork, field_b0) == 0xB0);
static_assert(offsetof(WhisperEffectWork, entries) == 0xC4);

static constexpr u32 kWhisperEffectGlobalAddr = 0x0044DC50u;
static constexpr u32 kWhisperEffectBlockAddr = 0x0044DC68u;
static constexpr u32 kWorkSize = 0x1B8u;
static constexpr u32 kCalcCallback = 0x00203B98u;
static constexpr u32 kCalcContext = 0x002DACFCu;
static constexpr u32 kDrawCallback = 0x0022404Cu;

inline f32 FloatFromBits(u32 bits) {
    f32 out;
    __builtin_memcpy(&out, &bits, sizeof(out));
    return out;
}

inline WhisperEffectWork*& GlobalWhisperEffect() {
    return *reinterpret_cast<WhisperEffectWork**>(kWhisperEffectGlobalAddr);
}

inline u8* WhisperEffectBlock() {
    return reinterpret_cast<u8*>(kWhisperEffectBlockAddr);
}

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline void AsdTMTexTable_Init(u32 a0, u32 a1) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5B04u)(a0, a1);
}

inline void AsdRes_Request(u32 archive_id, u32 index) {
    reinterpret_cast<void (*)(u32, u32)>(0x002A6214u)(archive_id, index);
}

inline s32 Ui_RandomRange(s32 min_val, s32 max_val) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00297004u)(min_val, max_val);
}

inline const u8* Battle_GetTalkEntry(u32 id16) {
    return reinterpret_cast<const u8* (*)(u32)>(0x002B9364u)(id16);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 prio, u32 a2, u32 a3, u32 cb, u32 ctx, void* user) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(
        0x002C5978u)(name, prio, a2, a3, cb, ctx, user);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 prio, u32 a2, u32 a3, u32 cb, u32 a5, void* user, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, prio, a2, a3, cb, a5, user, parent);
}

inline void ScriptVm_Notify(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x0029C650u)(a0);
}

inline void Sound_RequestBgm(u32 bgm_id, u32 a1, u32 fade_frames) {
    reinterpret_cast<void (*)(u32, u32, u32)>(0x002A0640u)(bgm_id, a1, fade_frames);
}

} // namespace

extern "C" void h18_002f6734_candidate(u32 id) {
    WhisperEffectWork* const work = static_cast<WhisperEffectWork*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, kWorkSize, 1u));
    GlobalWhisperEffect() = work;
    AsdMem_Zero(work, kWorkSize);

    AsdTMTexTable_Init(0x37u, 0u);
    for (u32 i = 0; i < 5u; ++i) {
        AsdRes_Request(0x37u, i);
    }

    work->field_10 = 1.0f;
    work->field_28 = 0xBB8u;
    work->field_24 = FloatFromBits(0x3E29E87Du);
    work->field_48 = 0x7D0u;
    work->field_44 = FloatFromBits(0x3DDA740Eu);
    work->field_70 = 0u;
    work->field_90 = 0u;
    work->field_b0 = 0x3E8u;
    work->field_a0 = FloatFromBits(0x3DC7CE0Cu);

    work->entries[0].count = 0x0Eu;
    work->entries[1].count = 0x0Eu;
    work->entries[2].count = 0x0Au;
    work->entries[3].count = 0x0Au;
    work->entries[4].count = 0x0Eu;

    static constexpr u16 kBlockOffsets[5] = {0x000u, 0x05Cu, 0x0B8u, 0x10Cu, 0x160u};
    u8* const block = WhisperEffectBlock();
    for (u32 i = 0; i < 5u; ++i) {
        u8* const base = block + kBlockOffsets[i];
        work->entries[i].ptr_00 = base + 0x00u;
        work->entries[i].ptr_04 = base + 0x30u;
        work->entries[i].ptr_10 = base + 0x40u;
    }

    work->rand_f32_0 = static_cast<f32>(Ui_RandomRange(0, 0xFF));
    work->rand_f32_1 = static_cast<f32>(Ui_RandomRange(0, 0xFF));

    for (u32 i = 0; i < 5u; ++i) {
        WhisperEffectEntry& entry = work->entries[i];
        entry.rand_value = static_cast<u32>(
            Ui_RandomRange(0, static_cast<s32>(entry.count) - 1));
    }

    const u8* const row = Battle_GetTalkEntry(id & 0xFFFFu);
    work->event_id = static_cast<u32>(row[0x32]) + 0x0100008Au;

    work->task = AsdTask_CreateCalc(
        "WhisperEffect CALC", 2u, 0u, 0u, kCalcCallback, kCalcContext, work);
    AsdTask_CreateDraw(
        "WhisperEffect DrawUpLeft", 0x7Du, 0u, 0u, kDrawCallback, 0u, work, work->task);
    AsdTask_CreateDraw(
        "WhisperEffect DrawUpRight", 0xDBu, 0u, 0u, kDrawCallback, 0u, work, work->task);

    ScriptVm_Notify(0u);
    Sound_RequestBgm(work->event_id, 0u, 0x3Cu);
}
