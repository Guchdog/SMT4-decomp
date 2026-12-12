#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct BtlAllocEntry114 {
    u8 pad_00[0x60];
    s16 field_60;
    u16 index;
    u8 pad_64[0x9C - 0x64];
    u32 field_9C;
    u8 pad_A0[0xF0 - 0xA0];
    s32 field_F0;
    s32 field_F4;
    u8 pad_F8[0x114 - 0xF8];
};
static_assert(offsetof(BtlAllocEntry114, field_60) == 0x60);
static_assert(offsetof(BtlAllocEntry114, index) == 0x62);
static_assert(offsetof(BtlAllocEntry114, field_9C) == 0x9C);
static_assert(offsetof(BtlAllocEntry114, field_F0) == 0xF0);
static_assert(offsetof(BtlAllocEntry114, field_F4) == 0xF4);
static_assert(sizeof(BtlAllocEntry114) == 0x114);

struct BtlAllocEntry18 {
    s16 field_00;
    s16 field_02;
    u16 field_04;
    u16 pad_06;
    s32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
};
static_assert(offsetof(BtlAllocEntry18, field_04) == 0x04);
static_assert(offsetof(BtlAllocEntry18, field_08) == 0x08);
static_assert(offsetof(BtlAllocEntry18, field_0C) == 0x0C);
static_assert(sizeof(BtlAllocEntry18) == 0x18);

struct BtlAllocEntry288 {
    u32 field_00;
    u32 field_04;
    u16 slots[50];
    u16 field_6C;
    u16 index;
    u8 pad_70[0xD4 - 0x70];
    s16 field_D4;
    u8 pad_D6[0x278 - 0xD6];
    u32 field_278;
    u32 field_27C;
    u32 field_280;
    u32 field_284;
};
static_assert(offsetof(BtlAllocEntry288, slots) == 0x08);
static_assert(offsetof(BtlAllocEntry288, field_6C) == 0x6C);
static_assert(offsetof(BtlAllocEntry288, index) == 0x6E);
static_assert(offsetof(BtlAllocEntry288, field_D4) == 0xD4);
static_assert(offsetof(BtlAllocEntry288, field_278) == 0x278);
static_assert(sizeof(BtlAllocEntry288) == 0x288);

struct BtlUnitInfo {
    u8 pad_00[0x20];
    u16 id;
    u8 pad_22[0x4B - 0x22];
    u8 active;
};
static_assert(offsetof(BtlUnitInfo, id) == 0x20);
static_assert(offsetof(BtlUnitInfo, active) == 0x4B);

struct BtlMainWork {
    u8 raw[0x4A58];
};
static_assert(sizeof(BtlMainWork) == 0x4A58);

template <typename T>
inline T read_at(const BtlMainWork* work, u32 offset) {
    return *reinterpret_cast<const T*>(work->raw + offset);
}

template <typename T>
inline void write_at(BtlMainWork* work, u32 offset, T value) {
    *reinterpret_cast<T*>(work->raw + offset) = value;
}

inline void btlAction_func_0019d84c() {
    reinterpret_cast<void (*)()>(0x0019D84Cu)();
}

inline void battle_func_002bf41c(u32 arg0) {
    reinterpret_cast<void (*)(u32)>(0x002BF41Cu)(arg0);
}

inline void script_vm_func_0027dd94(u32 arg0) {
    reinterpret_cast<void (*)(u32)>(0x0027DD94u)(arg0);
}

inline void battle_func_00394c6c() {
    reinterpret_cast<void (*)()>(0x00394C6Cu)();
}

inline void btlMain_func_0033a648(BtlMainWork* work) {
    reinterpret_cast<void (*)(BtlMainWork*)>(0x0033A648u)(work);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void battle_func_002a84bc(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002A84BCu)(ptr);
}

inline void camp_func_002c4450(void* ptr, u32 count) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4450u)(ptr, count);
}

inline void engine_func_002c4360(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void script_vm_func_002a755c(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002A755Cu)(ptr);
}

inline BtlUnitInfo* battle_func_002ae3f0(u32 unit_id) {
    return reinterpret_cast<BtlUnitInfo* (*)(u32)>(0x002AE3F0u)(unit_id);
}

constexpr u16 kZeroU32OffsetsPre[] = {
    0x0000, 0x0004, 0x0008, 0x000C, 0x0010, 0x0014, 0x0018,
    0x0020, 0x0024, 0x0028, 0x002C, 0x0030, 0x0034, 0x0038, 0x003C,
    0x0044, 0x0048, 0x004C, 0x0050, 0x0054, 0x005C, 0x0064,
    0x0070, 0x0074, 0x0078, 0x007C, 0x0084, 0x0088, 0x00B8, 0x00BC,
    0x01A4, 0x01A8, 0x01AC, 0x01B4, 0x03F0,
};

constexpr u16 kZeroU32OffsetsPost[] = {
    0x0158, 0x015C, 0x0160, 0x0164, 0x0168,
    0x1E88, 0x1EBC, 0x2268, 0x226C, 0x2314,
    0x2F28, 0x2F34, 0x4394, 0x4398,
    0x445C, 0x4460, 0x4464, 0x4468, 0x446C, 0x4470, 0x4474, 0x4478,
    0x447C, 0x4480, 0x4484, 0x4488, 0x448C, 0x4490, 0x4494, 0x4498,
    0x44A0, 0x44A4, 0x44A8, 0x44AC,
    0x49BC, 0x49C8, 0x49D0, 0x49D4, 0x49E0,
    0x49F4, 0x49F8, 0x4A0C, 0x4A10,
    0x4A2C, 0x4A30, 0x4A34, 0x4A38, 0x4A3C, 0x4A40, 0x4A4C, 0x4A50,
};

constexpr u16 kNegOneS32Offsets[] = {
    0x0068, 0x00C0, 0x00C4,
    0x013C, 0x0140, 0x0144, 0x0148,
    0x2F2C, 0x4454, 0x49D8, 0x49E8,
};

constexpr u16 kZeroU8Offsets[] = {
    0x014C, 0x1E9C, 0x1E9D, 0x2F04,
    0x4450, 0x44B4, 0x44B5, 0x44B6, 0x44B7,
    0x49C4, 0x49C5,
};

} // namespace

extern "C" void h18_001b6a98_candidate(BtlMainWork* work) {
    btlAction_func_0019d84c();
    battle_func_002bf41c(read_at<u32>(work, 0x0000));
    script_vm_func_0027dd94(0u);

    for (u32 off : kZeroU32OffsetsPre) {
        write_at<u32>(work, off, 0u);
    }
    write_at<s32>(work, 0x0068, -1);
    for (u32 off = 0x44B4; off <= 0x44B7; ++off) {
        write_at<u8>(work, off, 0u);
    }
    write_at<u16>(work, 0x1FCA, 1u);
    write_at<u8>(work, 0x1E9C, 0u);

    battle_func_00394c6c();

    write_at<u32>(work, 0x49F4, 0u);
    write_at<u32>(work, 0x49F8, 0u);
    write_at<u16>(work, 0x49FC, 0u);
    write_at<u16>(work, 0x49FE, 0u);

    btlMain_func_0033a648(work);

    AsdMem_Zero(work->raw + 0x00C8, 0x74u);
    for (u32 i = 0; i < 6u; ++i) {
        write_at<u32>(work, 0x00C8u + i * 4u, 0u);
    }
    write_at<f32>(work, 0x00F8, 1.0f);
    write_at<f32>(work, 0x00FC, 1.0f);

    for (u32 off : kNegOneS32Offsets) {
        write_at<s32>(work, off, -1);
    }
    for (u32 off : kZeroU8Offsets) {
        write_at<u8>(work, off, 0u);
    }
    for (u32 off : kZeroU32OffsetsPost) {
        write_at<u32>(work, off, 0u);
    }

    auto* const list_114 = static_cast<BtlAllocEntry114*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, 133u * sizeof(BtlAllocEntry114), 1u));
    write_at<BtlAllocEntry114*>(work, 0x1E98, list_114);
    for (u32 i = 0; i < 133u; ++i) {
        BtlAllocEntry114* const entry = &list_114[i];
        AsdMem_Zero(entry, sizeof(BtlAllocEntry114));
        entry->index = static_cast<u16>(i);
        entry->field_60 = -1;
        entry->field_F0 = -1;
        entry->field_F4 = -1;
        entry->field_9C = 0x96u;
    }

    auto* const list_18 = static_cast<BtlAllocEntry18*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, 50u * sizeof(BtlAllocEntry18), 1u));
    write_at<BtlAllocEntry18*>(work, 0x1FBC, list_18);
    for (u32 i = 0; i < 50u; ++i) {
        BtlAllocEntry18* const entry = &list_18[i];
        entry->field_00 = -1;
        entry->field_02 = -1;
        entry->field_04 = 0u;
        entry->field_08 = -1;
        entry->field_0C = 0.0f;
        entry->field_10 = 0.0f;
        entry->field_14 = 0.0f;
    }

    for (u32 i = 0; i < 6u; ++i) {
        write_at<f32>(work, 0x1EA4u + i * 4u, 0.0f);
    }

    auto* const list_288 = static_cast<BtlAllocEntry288*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, 109u * sizeof(BtlAllocEntry288), 1u));
    write_at<BtlAllocEntry288*>(work, 0x1FC0, list_288);
    for (u32 i = 0; i < 109u; ++i) {
        BtlAllocEntry288* const entry = &list_288[i];
        entry->field_00 = 0u;
        entry->field_04 = 0u;
        entry->field_6C = 0u;
        entry->index = static_cast<u16>(i);
        entry->field_278 = 0u;
        entry->field_27C = 0u;
        entry->field_280 = 0u;
        entry->field_284 = 0u;
        entry->slots[0] = 0u;
        for (u32 j = 1; j < 50u; ++j) {
            entry->slots[j] = 0xFFFFu;
        }
        entry->field_D4 = -1;
    }

    AsdMem_Zero(work->raw + 0x2134, 0xA8u);
    AsdMem_Zero(work->raw + 0x21DC, 0x54u);
    AsdMem_Zero(work->raw + 0x1074, 0xE10u);
    battle_func_002a84bc(work->raw + 0x1E8C);

    write_at<u16>(work, 0x1FC4, 0u);
    write_at<u16>(work, 0x1FC6, 0u);
    write_at<s16>(work, 0x1FC8, -1);

    camp_func_002c4450(work->raw + 0x1FE0, 3u);

    void* const buf_80 = AsdMem_Alloc(0x100u, 0x100u, 0u, 0x80u, 1u);
    write_at<void*>(work, 0x2310, buf_80);
    AsdMem_Zero(buf_80, 0x80u);

    write_at<s16>(work, 0x2F1E, -1);
    write_at<s16>(work, 0x2F20, -1);
    write_at<u32>(work, 0x2F30, 2u);
    write_at<u32>(work, 0x4A24, 3u);
    write_at<u32>(work, 0x4A28, 3u);

    void* const p4a44 = read_at<void*>(work, 0x4A44);
    if (p4a44 != nullptr) {
        engine_func_002c4360(p4a44);
        write_at<void*>(work, 0x4A44, nullptr);
    }

    void* const p4a48 = read_at<void*>(work, 0x4A48);
    if (p4a48 != nullptr) {
        script_vm_func_002a755c(p4a48);
        write_at<void*>(work, 0x4A48, nullptr);
    }

    for (u32 off = 0x008C; off <= 0x00B0; off += 4u) {
        write_at<u32>(work, off, 0u);
    }
    write_at<u16>(work, 0x00B4, 0u);

    for (u32 unit_id = 1u; unit_id < 0x190u; ++unit_id) {
        BtlUnitInfo* const unit = battle_func_002ae3f0(unit_id);
        if (unit != nullptr && unit->active != 0u) {
            const s16 count = read_at<s16>(work, 0x00B4);
            write_at<u16>(work, 0x008Cu + static_cast<u32>(count) * 2u, unit->id);
            write_at<u16>(work, 0x00B4, static_cast<u16>(count + 1));
        }
    }
}
