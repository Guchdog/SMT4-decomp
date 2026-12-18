#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdMdlTransform {
    u8 pad_00[0x04]; // +0x00..+0x04
    f32 position[3]; // +0x04..+0x10
    f32 matrix[9];   // +0x10..+0x34 (3x3 row/col matrix)
    f32 vector[3];   // +0x34..+0x40
};
static_assert(offsetof(AsdMdlTransform, position) == 0x04);
static_assert(offsetof(AsdMdlTransform, matrix) == 0x10);
static_assert(offsetof(AsdMdlTransform, vector) == 0x34);
static_assert(sizeof(AsdMdlTransform) == 0x40);

struct AsdMdlEntry {
    void* buffer;    // +0x00
    s32 count;       // +0x04
    u8 pad_08[0x0C]; // +0x08..+0x14 (untouched)
    f32 max_xz;      // +0x14
    f32 max_y;       // +0x18
};
static_assert(offsetof(AsdMdlEntry, buffer) == 0x00);
static_assert(offsetof(AsdMdlEntry, count) == 0x04);
static_assert(offsetof(AsdMdlEntry, max_xz) == 0x14);
static_assert(offsetof(AsdMdlEntry, max_y) == 0x18);
static_assert(sizeof(AsdMdlEntry) == 0x1C);

struct AsdMdlSceneData {
    u8 pad_00[0x18]; // +0x00..+0x18
    void* node_root; // +0x18
};
static_assert(offsetof(AsdMdlSceneData, node_root) == 0x18);

struct AsdMdlScene {
    u8 pad_00[0x04];             // +0x00..+0x04
    AsdMdlSceneData* scene_data; // +0x04
    u8 pad_08[0x20];             // +0x08..+0x28
    s32 model_count;             // +0x28
};
static_assert(offsetof(AsdMdlScene, scene_data) == 0x04);
static_assert(offsetof(AsdMdlScene, model_count) == 0x28);

struct AsdMdlManagerWork {
    u8 pad_00[0x08];       // +0x00..+0x08
    AsdMdlScene* scene;    // +0x08
    u8 pad_0c[0x0C];       // +0x0C..+0x18
    AsdMdlEntry* entries;  // +0x18
};
static_assert(offsetof(AsdMdlManagerWork, scene) == 0x08);
static_assert(offsetof(AsdMdlManagerWork, entries) == 0x18);

inline void* ResolveRelativeWord(const void* base, u32 offset) {
    const u8* const slot = static_cast<const u8*>(base) + offset;
    const s32 delta = *reinterpret_cast<const s32*>(slot);
    if (delta == 0) {
        return nullptr;
    }
    return const_cast<u8*>(slot + delta);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline const void* Mdl_GetNode(AsdMdlManagerWork* manager, s32 slot, s32 index) {
    return reinterpret_cast<const void* (*)(AsdMdlManagerWork*, s32, s32)>(0x00144C80u)(
        manager, slot, index);
}

inline void Mat3_TransformVec3(f32 out[3], const f32 mat[9], const f32 vec[3]) {
    reinterpret_cast<void (*)(f32*, const f32*, const f32*)>(0x002A8A58u)(
        out, mat, vec);
}

} // namespace

extern "C" u32 h18_002b2928_candidate(AsdMdlManagerWork* manager) {
    if (manager == nullptr) {
        return 0u;
    }
    AsdMdlScene* const scene = manager->scene;
    if (scene == nullptr || scene->scene_data == nullptr) {
        return 0u;
    }
    const s32 model_count = scene->model_count;
    if (model_count <= 0) {
        return 0u;
    }

    manager->entries = static_cast<AsdMdlEntry*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, static_cast<u32>(model_count) * sizeof(AsdMdlEntry), 1u));

    for (s32 slot = 0; slot < model_count; ++slot) {
        AsdMdlEntry* const entry = &manager->entries[slot];
        void* const node_root = manager->scene->scene_data->node_root;
        void* const node_base = ResolveRelativeWord(node_root, 0x20u);
        void* resolved = nullptr;
        if (node_base != nullptr) {
            resolved = ResolveRelativeWord(
                static_cast<u8*>(node_base) + static_cast<u32>(slot) * 0x10u, 0x28u);
        }

        const s32 count = *reinterpret_cast<const s32*>(
            static_cast<const u8*>(resolved) + 0xC4);
        entry->buffer = AsdMem_Alloc(
            0x100u, 0x100u, 0u, static_cast<u32>(count) * 0x84u, 1u);
        entry->count = count;

        f32 max_xz = 0.0f;
        f32 max_y = 0.0f;
        for (s32 i = 0; i < count; ++i) {
            const void* const node = Mdl_GetNode(manager, slot, i);
            const AsdMdlTransform* const transform =
                static_cast<const AsdMdlTransform*>(ResolveRelativeWord(node, 0x1Cu));

            f32 mat_copy[9];
            f32 vec_copy[3];
            for (u32 m = 0; m < 9u; ++m) {
                mat_copy[m] = transform->matrix[m];
            }
            for (u32 v = 0; v < 3u; ++v) {
                vec_copy[v] = transform->vector[v];
            }

            f32 out[3];
            Mat3_TransformVec3(out, mat_copy, vec_copy);

            const f32 x = out[0] * 0.5f + transform->position[0];
            const f32 y = out[1] * 0.5f + transform->position[1];
            const f32 z = out[2] * 0.5f + transform->position[2];

            if (x > max_xz) {
                max_xz = x;
            }
            if (z > max_xz) {
                max_xz = z;
            }
            if (y > max_y) {
                max_y = y;
            }
        }

        entry->max_xz = max_xz;
        entry->max_y = max_y;
    }

    return 1u;
}
