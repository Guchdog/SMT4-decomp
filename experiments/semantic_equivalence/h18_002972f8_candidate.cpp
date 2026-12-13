#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct ScrScriptDescriptor {
    u32 type;
    u32 field_04;
    u32 field_08;
    u32 offset;
};
static_assert(sizeof(ScrScriptDescriptor) == 0x10);

struct ScrScriptProcess {
    char name[0x18];
    s32 field_018;
    u32 field_01c;
    u32 field_020;
    u32 field_024;
    u32 field_028;
    u32 field_02c;
    u32 field_030;
    u32 field_034;
    u32 field_038;
    u8 block_03c[0x70];
    void* script;
    void* commands;
    u32 offset_name;
    u32 offset_sl;
    u32 offset_r8;
    void* msg;
    u32 offset_ip;
    u32 field_0c8;
    u32 field_0cc;
    u32 field_0d0;
    u32 field_0d4;
    u32 field_0d8;
    u32 field_0dc;
    u32 field_0e0;
    u32 field_0e4;
    s32* values;
    f32* floats;
    ScrScriptProcess* prev;
    ScrScriptProcess* next;
    u8 pad_0f8[0x10];
    u32 state;
};
static_assert(offsetof(ScrScriptProcess, field_018) == 0x018);
static_assert(offsetof(ScrScriptProcess, block_03c) == 0x03C);
static_assert(offsetof(ScrScriptProcess, script) == 0x0AC);
static_assert(offsetof(ScrScriptProcess, commands) == 0x0B0);
static_assert(offsetof(ScrScriptProcess, offset_r8) == 0x0BC);
static_assert(offsetof(ScrScriptProcess, msg) == 0x0C0);
static_assert(offsetof(ScrScriptProcess, offset_ip) == 0x0C4);
static_assert(offsetof(ScrScriptProcess, values) == 0x0E8);
static_assert(offsetof(ScrScriptProcess, floats) == 0x0EC);
static_assert(offsetof(ScrScriptProcess, prev) == 0x0F0);
static_assert(offsetof(ScrScriptProcess, next) == 0x0F4);
static_assert(offsetof(ScrScriptProcess, state) == 0x108);
static_assert(sizeof(ScrScriptProcess) == 0x10C);

struct ScrScriptProcessList {
    u32 count;
    ScrScriptProcess* head;
    ScrScriptProcess* tail;
};
static_assert(offsetof(ScrScriptProcessList, head) == 0x04);
static_assert(offsetof(ScrScriptProcessList, tail) == 0x08);
static_assert(sizeof(ScrScriptProcessList) == 0x0C);

constexpr u32 kScrScriptProcessListAddr = 0x0044DE78u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

} // namespace

extern "C" ScrScriptProcess* h18_002972f8_candidate(void* script, void* msg) {
    if (script == nullptr) {
        return nullptr;
    }

    auto* const base = static_cast<u8*>(script);
    u8* const commands = base + 0x20;

    if (base[8] != 0x46 || base[9] != 0x4C || base[10] != 0x57 || base[11] != 0x30) {
        return nullptr;
    }

    u32 name_ptr = 0u;
    u32 value_ptr = 0u;
    u32 second_ptr = 0u;
    u32 extra_ptr = 0u;
    const s32 descriptor_count = *reinterpret_cast<const s32*>(base + 0x10);
    for (s32 i = 0; i < descriptor_count; ++i) {
        const auto* const desc =
            reinterpret_cast<const ScrScriptDescriptor*>(commands + i * 0x10);
        if (desc->type >= 5u) {
            return nullptr;
        }
        const u32 resolved =
            static_cast<u32>(reinterpret_cast<std::uintptr_t>(base) + desc->offset);
        switch (desc->type) {
            case 0:
                name_ptr = resolved;
                break;
            case 1:
                value_ptr = resolved;
                break;
            case 2:
                second_ptr = resolved;
                break;
            case 4:
                extra_ptr = resolved;
                break;
            default:
                break;
        }
    }

    if (name_ptr == 0u || second_ptr == 0u ||
        *reinterpret_cast<const s32*>(commands + 8) <= 0) {
        return nullptr;
    }

    auto* const process = static_cast<ScrScriptProcess*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ScrScriptProcess), 0u));
    AsdMem_Zero(process, sizeof(ScrScriptProcess));
    if (process == nullptr) {
        return nullptr;
    }

    {
        const char* source =
            reinterpret_cast<const char*>(static_cast<std::uintptr_t>(name_ptr));
        char* dst = process->name;
        while ((*dst++ = *source++) != '\0') {
        }
    }

    process->field_018 =
        *reinterpret_cast<const s32*>(static_cast<std::uintptr_t>(name_ptr + 0x18u));
    process->field_01c = 0u;
    process->field_020 = 0u;
    process->field_024 = 0u;
    process->field_028 = 0u;
    process->field_02c = 0u;
    process->field_030 = 0u;
    process->field_034 = 0u;
    process->field_038 = 0u;
    AsdMem_Zero(process->block_03c, sizeof(process->block_03c));

    process->script = script;
    process->commands = commands;
    process->offset_name = name_ptr;
    process->offset_sl = value_ptr;
    process->offset_r8 = second_ptr;
    process->msg = msg;
    process->offset_ip = extra_ptr;
    process->field_0c8 = 0u;
    process->field_0cc = 0u;
    process->field_0d0 = 0u;
    process->field_0d4 = 0u;
    process->field_0d8 = 0u;
    process->field_0dc = 0u;
    process->field_0e0 = 0u;
    process->field_0e4 = 0u;
    process->values = nullptr;
    process->floats = nullptr;
    process->prev = nullptr;
    process->next = nullptr;

    const s32 value_count = *reinterpret_cast<const s16*>(base + 0x14);
    if (value_count > 0) {
        process->values = static_cast<s32*>(AsdMem_AllocAlign(
            0x100u, 0x100u, 0u, static_cast<u32>(value_count) * 4u, 0u));
        for (s32 i = 0; i < value_count; ++i) {
            process->values[i] = 0;
        }
    }

    const s32 float_count = *reinterpret_cast<const s16*>(base + 0x16);
    if (float_count <= 0) {
        process->floats = nullptr;
    } else {
        process->floats = static_cast<f32*>(AsdMem_AllocAlign(
            0x100u, 0x100u, 0u, static_cast<u32>(float_count) * 4u, 0u));
        for (s32 i = 0; i < float_count; ++i) {
            process->floats[i] = 0.0f;
        }
    }

    auto* const list = reinterpret_cast<ScrScriptProcessList*>(
        static_cast<std::uintptr_t>(kScrScriptProcessListAddr));
    ScrScriptProcess* const old_tail = list->tail;
    if (old_tail == nullptr) {
        list->head = process;
        list->tail = process;
        process->prev = nullptr;
        process->next = nullptr;
    } else {
        process->prev = old_tail;
        old_tail->next = process;
        process->next = nullptr;
        list->tail = process;
    }
    ++list->count;

    return process;
}
