#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffPolygonTrackColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
};
static_assert(offsetof(EffPolygonTrackColor, r) == 0x00);
static_assert(offsetof(EffPolygonTrackColor, g) == 0x04);
static_assert(offsetof(EffPolygonTrackColor, b) == 0x08);
static_assert(offsetof(EffPolygonTrackColor, a) == 0x0C);
static_assert(sizeof(EffPolygonTrackColor) == 0x10);

struct EffPolygonTrackMesh {
    u8 pad_00[0x04];
    EffPolygonTrackColor* colors; // +0x04
};
static_assert(offsetof(EffPolygonTrackMesh, colors) == 0x04);

struct EffPolygonTrackData {
    u8 pad_00[0x10];
    EffPolygonTrackMesh* mesh_a; // +0x10
    EffPolygonTrackMesh* mesh_b; // +0x14
    void* tail;                  // +0x18
};
static_assert(offsetof(EffPolygonTrackData, mesh_a) == 0x10);
static_assert(offsetof(EffPolygonTrackData, mesh_b) == 0x14);
static_assert(offsetof(EffPolygonTrackData, tail) == 0x18);
static_assert(sizeof(EffPolygonTrackData) == 0x1C);

struct EffPolygonTrackConfig {
    u32 word_00;        // +0x00 (low 16 bits passed to EffMesh_CreateStrip)
    u32 word_04;        // +0x04
    u8 tail_config[0x14]; // +0x08..+0x1C (address passed to EffTrackData_ApplyConfig)
};
static_assert(offsetof(EffPolygonTrackConfig, word_00) == 0x00);
static_assert(offsetof(EffPolygonTrackConfig, word_04) == 0x04);
static_assert(offsetof(EffPolygonTrackConfig, tail_config) == 0x08);
static_assert(sizeof(EffPolygonTrackConfig) == 0x1C);

struct EffPolygonTrack {
    u32 count;                       // +0x00 (low 16 bits used after zero check)
    u8 pad_04[0x08];                 // +0x04..+0x0C
    EffPolygonTrackConfig config;    // +0x0C..+0x28
    EffPolygonTrackData* track_data; // +0x28
};
static_assert(offsetof(EffPolygonTrack, count) == 0x00);
static_assert(offsetof(EffPolygonTrack, config) == 0x0C);
static_assert(offsetof(EffPolygonTrack, track_data) == 0x28);

inline void EffMesh_Destroy(EffPolygonTrackMesh* mesh) {
    reinterpret_cast<void (*)(EffPolygonTrackMesh*)>(0x0024AF9Cu)(mesh);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline EffPolygonTrackMesh* EffMesh_CreateStrip(
    u32 count, u32 seg, const void* index_table, u32 a3, u32 stride) {
    return reinterpret_cast<EffPolygonTrackMesh* (*)(u32, u32, const void*, u32, u32)>(0x00246B58u)(
        count, seg, index_table, a3, stride);
}

inline EffPolygonTrackMesh* EffMesh_CreateFan(
    u32 count, u32 a1, u32 a2, u32 a3, const void* index_table, u32 stride) {
    return reinterpret_cast<EffPolygonTrackMesh* (*)(u32, u32, u32, u32, const void*, u32)>(0x002D13D4u)(
        count, a1, a2, a3, index_table, stride);
}

inline void EffTrackData_ApplyConfig(EffPolygonTrackData* track_data, const void* tail_config) {
    reinterpret_cast<void (*)(EffPolygonTrackData*, const void*)>(0x003053C4u)(
        track_data, tail_config);
}

inline f32 NormalizeByteColorDouble(u8 channel, f32 inv255) {
    // Original performs two sequential multiplies by 1.0f / 255.0f (0x3B808081).
    return (static_cast<f32>(channel) * inv255) * inv255;
}

} // namespace

extern "C" void h18_0024fab8_candidate(
    EffPolygonTrack* self, u32 /*unused_r1*/, const EffPolygonTrackConfig* cfg) {
    self->config = *cfg;
    if (self->count == 0u) {
        return;
    }

    EffPolygonTrackData* const old_data = self->track_data;
    if (old_data != nullptr) {
        EffMesh_Destroy(old_data->mesh_a);
        EffMesh_Destroy(old_data->mesh_b);
        AsdMem_Free(old_data);
    }

    const u16 count = static_cast<u16>(self->count);
    const u16 seg = static_cast<u16>(cfg->word_00);
    const u32 alloc_size = static_cast<u32>(sizeof(EffPolygonTrackData)) + static_cast<u32>(count) * 2u;

    EffPolygonTrackData* const track_data = static_cast<EffPolygonTrackData*>(
        AsdMem_AllocAlign(0x10000u, 0x100u, 0u, alloc_size, 0x10u, 1u));
    AsdMem_Zero(track_data, alloc_size);
    track_data->tail = reinterpret_cast<u8*>(track_data) + sizeof(EffPolygonTrackData);

    const void* const index_table_a = reinterpret_cast<const void*>(0x004736F0u);
    const void* const index_table_b = reinterpret_cast<const void*>(0x004737CEu);
    track_data->mesh_a = EffMesh_CreateStrip(count, seg, index_table_a, 3u, 0x48u);
    track_data->mesh_b = EffMesh_CreateFan(count, 1u, 6u, 8u, index_table_b, 0x48u);

    constexpr f32 kInv255 = 1.0f / 255.0f;
    const u8* const default_rgba = reinterpret_cast<const u8*>(0x00472560u);
    for (u16 i = 0; i < count; ++i) {
        EffPolygonTrackColor* const color_a = &track_data->mesh_a->colors[i];
        color_a->r = NormalizeByteColorDouble(default_rgba[0], kInv255);
        color_a->g = NormalizeByteColorDouble(default_rgba[1], kInv255);
        color_a->b = NormalizeByteColorDouble(default_rgba[2], kInv255);
        color_a->a = NormalizeByteColorDouble(default_rgba[3], kInv255);

        EffPolygonTrackColor* const color_b = &track_data->mesh_b->colors[i];
        color_b->r = NormalizeByteColorDouble(default_rgba[0], kInv255);
        color_b->g = NormalizeByteColorDouble(default_rgba[1], kInv255);
        color_b->b = NormalizeByteColorDouble(default_rgba[2], kInv255);
        color_b->a = NormalizeByteColorDouble(default_rgba[3], kInv255);
    }

    self->track_data = track_data;
    EffTrackData_ApplyConfig(track_data, cfg->tail_config);
}
