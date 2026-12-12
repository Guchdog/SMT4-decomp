#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MapEplEntry {
    f32 pos[3];      // +0x00
    f32 rot;         // +0x0C
    void* resource;  // +0x10
    void* parts;     // +0x14
};
static_assert(offsetof(MapEplEntry, pos) == 0x00);
static_assert(offsetof(MapEplEntry, rot) == 0x0C);
static_assert(offsetof(MapEplEntry, resource) == 0x10);
static_assert(offsetof(MapEplEntry, parts) == 0x14);
static_assert(sizeof(MapEplEntry) == 0x18);

struct MapEplWork {
    u32 field_00;             // +0x000
    u32 field_04;             // +0x004
    MapEplEntry entries[16];  // +0x008..+0x188
};
static_assert(offsetof(MapEplWork, field_00) == 0x000);
static_assert(offsetof(MapEplWork, field_04) == 0x004);
static_assert(offsetof(MapEplWork, entries) == 0x008);
static_assert(sizeof(MapEplWork) == 0x188);

struct MapEplRow {
    s8 group;       // +0x00
    s8 index;       // +0x01
    s16 x;          // +0x02
    s16 y;          // +0x04
    s16 z;          // +0x06
    char name[16];  // +0x08
};
static_assert(offsetof(MapEplRow, group) == 0x00);
static_assert(offsetof(MapEplRow, index) == 0x01);
static_assert(offsetof(MapEplRow, x) == 0x02);
static_assert(offsetof(MapEplRow, y) == 0x04);
static_assert(offsetof(MapEplRow, z) == 0x06);
static_assert(offsetof(MapEplRow, name) == 0x08);
static_assert(sizeof(MapEplRow) == 0x18);

constexpr u32 kMapEplWorkPtrAddr = 0x00447A10u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline s32 MapEpl_GetRowCount() {
    return reinterpret_cast<s32 (*)()>(0x002FB3B8u)();
}

inline const MapEplRow* MapEpl_GetRow(u32 row_index) {
    return reinterpret_cast<const MapEplRow* (*)(u32)>(0x002C9BA4u)(row_index);
}

inline void UiText_Format(char* dst, const char* fmt, const char* arg) {
    // 0x002BE7FC is a Thumb function; bit 0 must be set for ARMv6K blx interworking.
    reinterpret_cast<void (*)(char*, const char*, ...)>(0x002BE7FDu)(dst, fmt, arg);
}

inline void* AsdFile_LoadSync(const char* path, u32* out_size, u32 flags, u32 user) {
    return reinterpret_cast<void* (*)(const char*, u32*, u32, u32)>(0x002C5E3Cu)(
        path, out_size, flags, user);
}

inline void* EffParts_Open(void* resource) {
    return reinterpret_cast<void* (*)(void*)>(0x002A51DCu)(resource);
}

inline void AsdPart_Setup2(void* parts, const f32* pos) {
    reinterpret_cast<void (*)(void*, const f32*)>(0x002A3D50u)(parts, pos);
}

} // namespace

extern "C" void h18_001fa408_candidate(u32 group, u32 index) {
    auto** const work_slot = reinterpret_cast<MapEplWork**>(
        static_cast<std::uintptr_t>(kMapEplWorkPtrAddr));
    if (*work_slot == nullptr) {
        auto* const created = static_cast<MapEplWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapEplWork), 1u));
        *work_slot = created;
        created->field_00 = 0u;
        created->field_04 = 0u;
        for (s32 i = 0; i < 16; ++i) {
            MapEplEntry& entry = created->entries[i];
            entry.pos[0] = 0.0f;
            entry.pos[1] = 0.0f;
            entry.pos[2] = 0.0f;
            entry.rot = 0.0f;
            entry.resource = nullptr;
            entry.parts = nullptr;
        }
    }

    if (MapEpl_GetRowCount() <= 0) {
        return;
    }

    u32 row_index = 0u;
    do {
        const MapEplRow* const row = MapEpl_GetRow(row_index);
        if (row->group != -1 &&
            static_cast<s32>(row->group) == static_cast<s32>(group) &&
            static_cast<s32>(row->index) == static_cast<s32>(index)) {
            char path[0x80];
            UiText_Format(path, "effect_editor/%s.EPL", row->name);

            MapEplWork* const work = *work_slot;
            s32 slot = 0;
            while (slot < 16) {
                if (work->entries[slot].parts == nullptr) {
                    break;
                }
                ++slot;
            }

            if (slot < 16) {
                MapEplEntry& entry = work->entries[slot];
                u32 size = 0u;
                entry.resource = AsdFile_LoadSync(path, &size, 1u, 0x80u);
                entry.parts = EffParts_Open(entry.resource);
                if (entry.parts != nullptr) {
                    entry.rot = 0.0f;
                    entry.pos[0] = static_cast<f32>(row->x);
                    entry.pos[1] = static_cast<f32>(row->y);
                    entry.pos[2] = static_cast<f32>(row->z);
                    AsdPart_Setup2(entry.parts, entry.pos);
                }
            }
        }
        ++row_index;
    } while (static_cast<s32>(row_index) < MapEpl_GetRowCount());
}
