#include "types.h"

namespace h18_00348548 {

constexpr u32 kFilterTrigTableAddr = 0x00407FC0u;
constexpr u32 kFilterXPolyFlagsAddr = 0x00476638u;
constexpr u32 kFilterXPolyMatrixAddr = 0x004EFD9Cu;

struct FilterXData {
    s32 count;      // +0x00
    f32 field_04;   // +0x04
    u8 pad_08[8];   // +0x08
    f32 uv0[2];     // +0x10
    f32 field_18;   // +0x18
    u32 field_1C;   // +0x1C
    f32 uv1[2];     // +0x20
    u8 pad_28[4];   // +0x28
    s32 field_2C;   // +0x2C
};

struct FilterXVertex {
    f32 x;  // +0x00
    f32 y;  // +0x04
    f32 z;  // +0x08
    f32 u;  // +0x0C
    f32 v;  // +0x10
};

struct FilterXPolyWork {
    u32 field_00;             // +0x00
    FilterXVertex* vertices;  // +0x04
    u8 pad_08[0x10];          // +0x08
    u8 field_18[0x40];        // +0x18
    f32 field_58;             // +0x58
    f32 field_5C;             // +0x5C
    FilterXData* data;        // +0x60
    u16* indices;             // +0x64
};

struct FilterTrigRow {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

}  // namespace h18_00348548

extern "C" {
void Filter_Prepare(h18_00348548::FilterXPolyWork* self, s32 arg, s32 mode);
void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
void* AsdMemory_AllocLinear(u32 size);
s32 Gpu_CheckDrawFlag(const void* flag);
void Filter_Submit(void* block, const void* matrix);
}

extern "C" void FilterXPoly_func_00348548(
    h18_00348548::FilterXPolyWork* self, void* source, s32 arg) {
    using namespace h18_00348548;

    auto* data = static_cast<FilterXData*>(source);
    self->data = data;
    Filter_Prepare(self, arg, data->field_2C);

    const u32 vertex_count = static_cast<u32>(self->data->count + 1);
    self->vertices = static_cast<FilterXVertex*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, vertex_count * 0x14u, 1u));
    self->indices = static_cast<u16*>(
        AsdMemory_AllocLinear(vertex_count * 0x0Cu));

    const s32 count = self->data->count;
    f32 angle = (360.0f / static_cast<f32>(count)) * 0.711111128f;
    const bool negative = angle < 0.0f;
    if (negative) {
        angle = -angle;
    }
    while (angle >= 65536.0f) {
        angle -= 65536.0f;
    }

    const u32 angle_u16 = static_cast<u16>(static_cast<u32>(angle));
    const u32 index = angle_u16 & 0xFFu;
    const f32 frac = angle - static_cast<f32>(angle_u16);

    const auto* trig_table = reinterpret_cast<const FilterTrigRow*>(kFilterTrigTableAddr);
    const FilterTrigRow& row0 = trig_table[0];
    const FilterTrigRow& row_c = trig_table[index];

    const f32 s2_sin0 = row0.x;
    const f32 s3_cos0 = row0.y;
    const f32 s0_sin0 = row0.x;
    const f32 s1_cos0 = row0.y;
    f32 s8_sin = row_c.x + frac * row_c.z;
    const f32 s7_cos = row_c.y + frac * row_c.w;
    if (negative) {
        s8_sin = -s8_sin;
    }

    const f32 s5_base = s3_cos0 * s7_cos;
    const f32 s6_base = s2_sin0 * s7_cos;
    const f32 m10 = s3_cos0 * s1_cos0;
    const f32 m11 = -s0_sin0;
    const f32 m9 = s2_sin0 * s1_cos0;
    const f32 s12 = s2_sin0 * s8_sin;
    const f32 s13 = s3_cos0 * s8_sin;
    const f32 m7 = s7_cos * s1_cos0;
    const f32 m8 = s8_sin * s1_cos0;

    const f32 m4 = s12 + s5_base * s0_sin0;
    const f32 m3 = s6_base * s0_sin0 - s13;
    const f32 m5 = s5_base + s12 * s0_sin0;
    const f32 m6 = s13 * s0_sin0 - s6_base;

    const f32 uv_scale = self->data->field_04;

    FilterXVertex* v0 = &self->vertices[0];
    v0->x = 0.0f;
    v0->y = 0.0f;
    v0->z = 0.0f;
    v0->u = self->data->uv0[0];
    v0->v = self->data->uv0[1];

    FilterXVertex* v1 = &self->vertices[1];
    v1->x = uv_scale;
    v1->y = 0.0f;
    v1->z = 0.0f;
    v1->u = self->data->field_18;
    v1->v = *reinterpret_cast<const f32*>(&self->data->field_1C);

    f32 cur_x = uv_scale;
    f32 cur_y = 0.0f;
    f32 cur_z = 0.0f;

    if (self->data->count + 1 > 2) {
        for (s32 i = 2; i < self->data->count + 1; ++i) {
            FilterXVertex* vertex = &self->vertices[i];
            const f32 old_x = cur_x;
            const f32 old_y = cur_y;
            const f32 old_z = cur_z;

            const f32 new_y = ((m8 * old_x) + (m5 * old_y)) + (m6 * old_z);
            const f32 new_x = ((m7 * old_x) + (m3 * old_y)) + (m4 * old_z);
            const f32 new_z = ((m11 * old_x) + (m9 * old_y)) + (m10 * old_z);

            cur_x = new_x;
            cur_y = new_y;
            cur_z = new_z;

            vertex->x = new_x;
            vertex->y = new_y;
            vertex->z = new_z;

            if ((i & 1) != 0) {
                vertex->u = self->data->field_18;
                vertex->v = *reinterpret_cast<const f32*>(&self->data->field_1C);
            } else {
                vertex->u = self->data->uv1[0];
                vertex->v = self->data->uv1[1];
            }
        }
    }

    self->field_58 = 0.0f;
    self->field_5C = 1.0f;

    auto* flags = reinterpret_cast<volatile u32*>(kFilterXPolyFlagsAddr);
    if ((*flags & 1u) == 0u) {
        if (Gpu_CheckDrawFlag(const_cast<const u32*>(flags)) != 0) {
            auto* matrix = reinterpret_cast<f32*>(kFilterXPolyMatrixAddr);
            for (u32 i = 0; i < 16u; ++i) {
                matrix[i] = (i % 5u == 0u) ? 1.0f : 0.0f;
            }
        }
    }

    Filter_Submit(self->field_18, reinterpret_cast<const void*>(kFilterXPolyMatrixAddr));
}
