#include "types.h"

#include <cstddef>

namespace {

struct EnemyDrawHeader {
    u8  pad_00[0x0C];
    u16 count;
    u8  pad_0E[4];
    s16 field_12;
    s16 field_14;
    s16 field_16;
    u8  pad_18[8];
};
static_assert(offsetof(EnemyDrawHeader, count) == 0x0C);
static_assert(offsetof(EnemyDrawHeader, field_12) == 0x12);
static_assert(offsetof(EnemyDrawHeader, field_14) == 0x14);
static_assert(offsetof(EnemyDrawHeader, field_16) == 0x16);

struct EnemyDrawEntry {
    u32 index;
    u32 field_04;
    f32 offset_x;
    f32 offset_y;
    u8  pad_10[8];
};
static_assert(offsetof(EnemyDrawEntry, field_04) == 0x04);
static_assert(offsetof(EnemyDrawEntry, offset_x) == 0x08);
static_assert(offsetof(EnemyDrawEntry, offset_y) == 0x0C);
static_assert(sizeof(EnemyDrawEntry) == 0x18);

struct EnemyDrawUnit {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 uv_x;
    f32 uv_y;
    f32 uv_width;
    f32 uv_height;
    u16 field_20;
    u8  field_22;
    u8  field_23;
    u8  model_index;
    u8  flag_25;
    u8  mode_26;
    u8  flags_27;
};
static_assert(offsetof(EnemyDrawUnit, width) == 0x08);
static_assert(offsetof(EnemyDrawUnit, uv_x) == 0x10);
static_assert(offsetof(EnemyDrawUnit, field_20) == 0x20);
static_assert(offsetof(EnemyDrawUnit, model_index) == 0x24);
static_assert(offsetof(EnemyDrawUnit, flags_27) == 0x27);
static_assert(sizeof(EnemyDrawUnit) == 0x28);

struct EnemyDrawModelEntry {
    u8    pad_00[0x18];
    void* size_record;
    u8    pad_1c[4];
};
static_assert(offsetof(EnemyDrawModelEntry, size_record) == 0x18);
static_assert(sizeof(EnemyDrawModelEntry) == 0x20);

struct EnemyDrawModelSize {
    u8  pad_00[0x14];
    s32 width;
    s32 height;
};
static_assert(offsetof(EnemyDrawModelSize, width) == 0x14);

struct EnemyDrawRender {
    f32   position[12];
    f32   matrix[8];
    f32   alpha;
    void* primitive;
};
static_assert(offsetof(EnemyDrawRender, matrix) == 0x30);
static_assert(offsetof(EnemyDrawRender, alpha) == 0x50);
static_assert(offsetof(EnemyDrawRender, primitive) == 0x54);
static_assert(sizeof(EnemyDrawRender) == 0x58);

struct EnemyDrawCounter {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0A;
};
static_assert(offsetof(EnemyDrawCounter, field_04) == 0x04);
static_assert(offsetof(EnemyDrawCounter, field_06) == 0x06);
static_assert(offsetof(EnemyDrawCounter, field_08) == 0x08);
static_assert(sizeof(EnemyDrawCounter) == 0x0C);

struct EnemyDrawWork {
    u8                   pad_00[8];
    u32                  field_08;
    u32                  field_0C;
    EnemyDrawHeader*     header;
    EnemyDrawModelEntry* models;
    EnemyDrawUnit*       units;
    const u16*           index_array;
    EnemyDrawEntry*      entries;
    u8                   pad_24[8];
    EnemyDrawRender*     records;
    EnemyDrawCounter*    counters;
    u32                  max_counter_8;
    u32                  max_counter_6;
};
static_assert(offsetof(EnemyDrawWork, header) == 0x10);
static_assert(offsetof(EnemyDrawWork, models) == 0x14);
static_assert(offsetof(EnemyDrawWork, units) == 0x18);
static_assert(offsetof(EnemyDrawWork, index_array) == 0x1C);
static_assert(offsetof(EnemyDrawWork, entries) == 0x20);
static_assert(offsetof(EnemyDrawWork, records) == 0x2C);
static_assert(offsetof(EnemyDrawWork, counters) == 0x30);
static_assert(offsetof(EnemyDrawWork, max_counter_8) == 0x34);
static_assert(offsetof(EnemyDrawWork, max_counter_6) == 0x38);

struct EnemyDrawGlobal {
    u8  pad_00[4];
    f32 field_04;
    u8  pad_08[4];
    f32 field_0C;
    f32 field_10;
};
static_assert(offsetof(EnemyDrawGlobal, field_04) == 0x04);
static_assert(offsetof(EnemyDrawGlobal, field_0C) == 0x0C);
static_assert(offsetof(EnemyDrawGlobal, field_10) == 0x10);

using FnRetS32_0 = s32 (*)();
using FnRetS32_U32 = s32 (*)(u32);
using FnRetS32_Ptr = s32 (*)(const void*);
using FnAllocAlign = void* (*)(u32, u32, u32, u32, u32);
using FnLoadMatrix = void (*)(void*, const void*);
using FnMatrixVec = void (*)(f32*, const f32*, const f32*);
using FnMatrixFromEuler = void (*)(void*, u32, f32, f32, f32);
using FnMatrixMul = void (*)(f32*, const void*, const void*);
using FnMatrixTransform = void (*)(f32*, const void*, const f32*);
using FnSetRenderMode = void* (*)(u32, u32, u32);

inline s32 Battle_GetDrawMode() {
    return reinterpret_cast<FnRetS32_0>(0x002B8B44u)();
}
inline s32 Battle_GetEnemyCount(u32 id) {
    return reinterpret_cast<FnRetS32_U32>(0x001A0EA4u)(id);
}
inline s32 Battle_IsUiHidden() {
    return reinterpret_cast<FnRetS32_0>(0x002B8ADCu)();
}
inline s32 Battle_IsCampActive() {
    return reinterpret_cast<FnRetS32_0>(0x002B8A80u)();
}
inline s32 Battle_IsScriptActive() {
    return reinterpret_cast<FnRetS32_0>(0x002B89FCu)();
}
inline s32 ScriptVm_IsTalkActive() {
    return reinterpret_cast<FnRetS32_0>(0x002B89D4u)();
}
inline s32 Camp_IsMenuActive() {
    return reinterpret_cast<FnRetS32_0>(0x002B89A0u)();
}
inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<FnAllocAlign>(0x002C54F0u)(a0, a1, a2, size, flag);
}
inline s32 Gpu_CheckDrawFlag(const void* flag) {
    return reinterpret_cast<FnRetS32_Ptr>(0x002C00D4u)(flag);
}
inline void Battle_LoadMatrix(void* dst, const void* src) {
    reinterpret_cast<FnLoadMatrix>(0x002C00B4u)(dst, src);
}
inline void Matrix_Translate(f32* out, const f32* vec, const f32* matrix) {
    reinterpret_cast<FnMatrixVec>(0x0023E4E4u)(out, vec, matrix);
}
inline void Matrix_FromEuler(void* dst, u32 mode, f32 x, f32 y, f32 z) {
    reinterpret_cast<FnMatrixFromEuler>(0x00292C7Cu)(dst, mode, x, y, z);
}
inline void Matrix_Multiply(f32* out, const void* a, const void* b) {
    reinterpret_cast<FnMatrixMul>(0x002A5078u)(out, a, b);
}
inline void Matrix_AddTranslation(f32* out, const f32* vec, const f32* matrix) {
    reinterpret_cast<FnMatrixVec>(0x0015F6D4u)(out, vec, matrix);
}
inline void Matrix_TransformPoint(f32* out, const void* matrix, const f32* in) {
    reinterpret_cast<FnMatrixTransform>(0x002AD6D8u)(out, matrix, in);
}
inline void* UiGpu_SetRenderMode(u32 a, u32 b, u32 c) {
    return reinterpret_cast<FnSetRenderMode>(0x002C5FA4u)(a, b, c);
}

inline EnemyDrawGlobal& enemy_draw_global() {
    return *reinterpret_cast<EnemyDrawGlobal*>(0x00433D98u);
}

inline u32& enemy_draw_flags() {
    return *reinterpret_cast<u32*>(0x00476634u);
}

inline f32* enemy_draw_matrix() {
    return reinterpret_cast<f32*>(0x004EFD6Cu);
}

}  // namespace

extern "C" void h18_0033eadc_candidate(EnemyDrawWork* work) {
    work->max_counter_8 = 0;
    work->max_counter_6 = 0;

    EnemyDrawGlobal& global = enemy_draw_global();
    f32 scale = global.field_10;
    f32 alpha_bias = 0.0f;

    if (scale < 1.0f) {
        if (work->field_08 != 0x0C) {
            scale = 50.0f;
        } else {
            scale = static_cast<f32>(
                Battle_GetEnemyCount(static_cast<u16>(work->field_0C + 1)));
        }
    }

    if (Battle_GetDrawMode() != 0 || Battle_IsUiHidden() != 0 ||
        Battle_IsCampActive() != 0 || Battle_IsScriptActive() != 0) {
        if (ScriptVm_IsTalkActive() == 0 && Camp_IsMenuActive() != 0) {
            alpha_bias = 1.5f;
        }
    }

    EnemyDrawHeader* header = work->header;
    const u32 count = header->count;

    u32 record_count = 0;
    const u16* index_array = work->index_array;
    for (u32 i = 0; i < count; ++i) {
        record_count += index_array[1 + work->entries[i].index * 2];
    }

    work->records = static_cast<EnemyDrawRender*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, record_count * 0x58, 1));
    work->counters = static_cast<EnemyDrawCounter*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, count * 0x0C, 1));

    const f32 base_x = static_cast<f32>(header->field_12);
    const f32 span = (static_cast<f32>(header->field_14) + 143.0f) -
                     static_cast<f32>(header->field_16);

    u32 record_index = 0;
    for (u32 i = 0; i < count; ++i) {
        EnemyDrawEntry* entry = &work->entries[i];
        const u32 entry_idx = entry->index;
        const u32 start_unit = index_array[entry_idx * 2];
        const u32 sub_count = index_array[entry_idx * 2 + 1];
        EnemyDrawCounter* counter = &work->counters[i];

        counter->field_00 = entry->field_04;
        counter->field_04 = static_cast<u16>(record_index);
        counter->field_06 = 0;
        counter->field_08 = 0;

        bool first_state = true;
        u32 unit_slot = start_unit;
        for (u32 j = 0; j < sub_count; ++j, ++unit_slot) {
            EnemyDrawUnit* unit = &work->units[unit_slot];
            EnemyDrawRender* render = &work->records[record_index++];

            if (first_state) {
                if (unit->flag_25 != 0) {
                    ++counter->field_06;
                } else {
                    first_state = false;
                    ++counter->field_08;
                }
            } else {
                ++counter->field_08;
            }

            const EnemyDrawModelEntry* model =
                reinterpret_cast<const EnemyDrawModelEntry*>(
                    reinterpret_cast<const u8*>(work->models) +
                    unit->model_index * 0x20);
            const EnemyDrawModelSize* size =
                static_cast<const EnemyDrawModelSize*>(model->size_record);
            const f32 denom_w = static_cast<f32>(size->width);
            const f32 denom_h = static_cast<f32>(size->height);

            f32 u0 = unit->uv_x / denom_w;
            f32 v0 = unit->uv_y / denom_h;
            f32 u1 = (unit->uv_x + unit->uv_width) / denom_w;
            f32 v1 = (unit->uv_y + unit->uv_height) / denom_h;
            if ((unit->flags_27 & 1) != 0) {
                const f32 tmp = u0;
                u0 = u1;
                u1 = tmp;
            }
            if ((unit->flags_27 & 2) != 0) {
                const f32 tmp = v0;
                v0 = v1;
                v1 = tmp;
            }

            const f32 alpha =
                static_cast<f32>(unit->field_23) / scale +
                static_cast<f32>(unit->field_23) * alpha_bias;

            u32& flags = enemy_draw_flags();
            f32* g_matrix = enemy_draw_matrix();
            if ((flags & 1) == 0) {
                if (Gpu_CheckDrawFlag(&flags) != 0) {
                    g_matrix[0] = 1.0f;
                    g_matrix[1] = 0.0f;
                    g_matrix[2] = 0.0f;
                    g_matrix[3] = 0.0f;
                    g_matrix[4] = 0.0f;
                    g_matrix[5] = 1.0f;
                    g_matrix[6] = 0.0f;
                    g_matrix[7] = 0.0f;
                    g_matrix[8] = 0.0f;
                    g_matrix[9] = 0.0f;
                    g_matrix[10] = 1.0f;
                    g_matrix[11] = 0.0f;
                }
            }

            f32 matrix[16];
            Battle_LoadMatrix(matrix, g_matrix);

            if (unit->field_20 != 0) {
                f32 offset[3];
                offset[0] = -(unit->x + 0.5f * unit->width);
                offset[1] = -(unit->y + 0.5f * unit->height);
                offset[2] = 0.0f;
                Matrix_Translate(matrix, offset, matrix);

                const f32 angle =
                    (static_cast<f32>(unit->field_20) * 256.0f) *
                    0.0027777778450399637f;
                f32 rotation[16];
                Matrix_FromEuler(rotation, 1, 0.0f, 0.0f, angle);
                Matrix_Multiply(matrix, rotation, matrix);

                offset[0] = -offset[0];
                offset[1] = -offset[1];
                offset[2] = -offset[2];
                Matrix_Translate(matrix, offset, matrix);
            }

            if (unit->flag_25 != 0) {
                f32 offset[3];
                offset[0] = -(unit->x + 0.5f * unit->width);
                offset[1] = -(unit->y + unit->height);
                offset[2] = 0.0f;
                Matrix_Translate(matrix, offset, matrix);

                f32 rotation[16];
                Matrix_FromEuler(rotation, 1, 64.0f, 0.0f, 0.0f);
                Matrix_Multiply(matrix, rotation, matrix);

                f32 view[3] = {1.0f, 1.0f, global.field_04};
                Matrix_AddTranslation(matrix, view, matrix);

                f32 forward[3] = {0.0f, 0.0f, unit->height * 0.5f};
                Matrix_Translate(matrix, forward, matrix);

                offset[0] = -offset[0];
                offset[1] = -offset[1];
                offset[2] = -offset[2];
                Matrix_Translate(matrix, offset, matrix);
            }

            const f32 x0 = unit->x;
            const f32 y0 = unit->y;
            const f32 x1 = unit->x + unit->width;
            const f32 y1 = unit->y + unit->height;
            f32 corners[4][3] = {
                {x0, y0, alpha},
                {x0, y1, alpha},
                {x1, y0, alpha},
                {x1, y1, alpha},
            };

            for (u32 k = 0; k < 4; ++k) {
                f32* vertex = corners[k];
                Matrix_TransformPoint(vertex, matrix, vertex);
                vertex[0] += entry->offset_x;
                vertex[1] += entry->offset_y;
                vertex[0] -= base_x;
                vertex[1] -= span;
                vertex[1] = -vertex[1];
                if (unit->flag_25 != 0) {
                    vertex[1] = global.field_0C;
                }
            }

            for (u32 k = 0; k < 12; ++k) {
                render->position[k] =
                    reinterpret_cast<const f32*>(corners)[k];
            }
            render->matrix[0] = u0;
            render->matrix[1] = u0;
            render->matrix[2] = u1;
            render->matrix[3] = u1;
            render->matrix[4] = v0;
            render->matrix[5] = v1;
            render->matrix[6] = v0;
            render->matrix[7] = v1;
            render->alpha = static_cast<f32>(unit->field_22) * 0.01f;

            switch (unit->mode_26) {
            case 0:
                render->primitive = UiGpu_SetRenderMode(6, 7, 0);
                break;
            case 1:
                render->primitive = UiGpu_SetRenderMode(6, 1, 0);
                break;
            case 2:
                render->primitive = UiGpu_SetRenderMode(6, 1, 2);
                break;
            case 3:
                render->primitive = UiGpu_SetRenderMode(5, 0, 1);
                break;
            default:
                break;
            }
        }

        if (counter->field_06 > work->max_counter_6) {
            work->max_counter_6 = counter->field_06;
        }
        if (counter->field_08 > work->max_counter_8) {
            work->max_counter_8 = counter->field_08;
        }
    }
}
