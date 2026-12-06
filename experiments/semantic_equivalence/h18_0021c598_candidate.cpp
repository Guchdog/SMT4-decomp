#include "types.h"

namespace {

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct LutEntry {
    f32 sin_base;
    f32 cos_base;
    f32 sin_step;
    f32 cos_step;
};

struct PosData {
    Vec3 pos;
    f32 unused_0c;
    f32 rot_deg;
};

struct ShapeData {
    u32 shape_type;
    f32 height;
    f32 width;
    f32 depth;
};

struct ShapeHolder {
    u8 pad_00[0x1C];
    const ShapeData* shape;
};

struct WorkPlus5C {
    u8 pad_00[0x0C];
    const PosData* pos_data;
    u8 pad_10[0x04];
    const ShapeHolder* shape_holder;
};

struct SlotRecord {
    Vec3 v[8];          // 0x00..0x5F
    Vec3 pos;           // 0x60..0x6B
    Vec3 forward;       // 0x6C..0x77
    f32 rot_deg;        // 0x78..0x7B
    Vec3 normals[6];    // 0x7C..0xC3
    f32 plane_d[6];     // 0xC4..0xDB
    Vec3 centroids[6];  // 0xDC..0x123
    u8 pad_124[0x50];   // 0x124..0x173
    u16 quad_tag;       // 0x174..0x175
    u16 pad_176;        // 0x176..0x177
};

static_assert(sizeof(SlotRecord) == 0x178, "SlotRecord must be 0x178 bytes");

using Mat3x4 = f32[3][4];
using TransformVec3Fn = void (*)(Vec3* out_vec3, const f32* mat3x4, const Vec3* in_vec3);
using ComputePlaneFn = void (*)(f32* out_nx, f32* out_ny, f32* out_nz, f32* out_d,
                                f32 ax, f32 ay, f32 az,
                                f32 bx, f32 by, f32 bz,
                                f32 cx, f32 cy, f32 cz);

constexpr u32 kSlotCountAddr = 0x00447A28u;
constexpr u32 kSlotPtrTableAddr = 0x004A0FE4u;
constexpr u32 kSlotRecordArrayAddr = 0x004A1264u;
constexpr u32 kSinCosLutAddr = 0x00407FC0u;
constexpr u32 kTransformVec3Addr = 0x002AD6D8u;
constexpr u32 kComputePlaneAddr = 0x0024F5ECu;

static inline f32 abs_f32(f32 x) {
    u32 bits = __builtin_bit_cast(u32, x) & 0x7FFFFFFFu;
    return __builtin_bit_cast(f32, bits);
}

static inline void lut_sincos(f32 angle_deg, f32& out_sin, f32& out_cos) {
    constexpr f32 kDegToLut = 0.71111113f;  // 256.0f / 360.0f (0x3F360B61)
    constexpr f32 kWrap65536 = 65536.0f;

    f32 scaled = angle_deg * kDegToLut;
    bool neg = scaled < 0.0f;
    f32 mag = abs_f32(scaled);
    while (mag >= kWrap65536) {
        mag -= kWrap65536;
    }
    u16 idx_u16 = static_cast<u16>(static_cast<u32>(mag));
    f32 frac = mag - static_cast<f32>(idx_u16);
    const LutEntry* lut = reinterpret_cast<const LutEntry*>(kSinCosLutAddr);
    const LutEntry& entry = lut[idx_u16 & 0xFFu];
    f32 s = entry.sin_base + frac * entry.sin_step;
    f32 c = entry.cos_base + frac * entry.cos_step;
    out_sin = neg ? -s : s;
    out_cos = c;
}

static inline void build_yaw_matrix(f32 angle_deg, Mat3x4& mat) {
    f32 s = 0.0f;
    f32 c = 1.0f;
    lut_sincos(angle_deg, s, c);

    mat[0][0] = c;
    mat[0][1] = 0.0f;
    mat[0][2] = s;
    mat[0][3] = 0.0f;

    mat[1][0] = 0.0f;
    mat[1][1] = 1.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;

    mat[2][0] = -s;
    mat[2][1] = 0.0f;
    mat[2][2] = c;
    mat[2][3] = 0.0f;
}

static inline f32 dot3(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vec3 midpoint2(const Vec3& a, const Vec3& b) {
    return {
        (a.x + b.x) * 0.5f,
        (a.y + b.y) * 0.5f,
        (a.z + b.z) * 0.5f,
    };
}

static inline Vec3 centroid4(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d) {
    return {
        (a.x + b.x + c.x + d.x) * 0.25f,
        (a.y + b.y + c.y + d.y) * 0.25f,
        (a.z + b.z + c.z + d.z) * 0.25f,
    };
}

static void build_extruded_wall(ComputePlaneFn compute_plane,
                                Vec3& out_n, f32& out_d,
                                const Vec3& a, const Vec3& b, const Vec3& c,
                                const Vec3& interior_pt) {
    f32 tmp_d = 0.0f;
    compute_plane(&out_n.x, &out_n.y, &out_n.z, &tmp_d,
                  a.x, a.y, a.z,
                  b.x, b.y, b.z,
                  c.x, c.y, c.z);
    f32 d = dot3(out_n, a);
    if (dot3(out_n, interior_pt) - d < 0.0f) {
        out_n.x = -out_n.x;
        out_n.y = -out_n.y;
        out_n.z = -out_n.z;
        d = dot3(out_n, a);
    }
    out_d = d;
}

static void build_box_face(ComputePlaneFn compute_plane,
                           Vec3& out_n, f32& out_d,
                           const Vec3& a, const Vec3& b, const Vec3& c) {
    f32 tmp_d = 0.0f;
    compute_plane(&out_n.x, &out_n.y, &out_n.z, &tmp_d,
                  a.x, a.y, a.z,
                  b.x, b.y, b.z,
                  c.x, c.y, c.z);
#ifndef H18_MUTANT_NO_NEGATE_BOX
    out_n.x = -out_n.x;
    out_n.y = -out_n.y;
    out_n.z = -out_n.z;
#endif
    out_d = dot3(out_n, a);
}

static void build_quad_slot(SlotRecord& slot, const PosData& pos_data,
                            const ShapeData& shape,
                            TransformVec3Fn transform_vec3,
                            ComputePlaneFn compute_plane) {
    Mat3x4 mat;
    build_yaw_matrix(pos_data.rot_deg, mat);

    const f32 half_w = shape.width * 0.5f;
    const Vec3 local_corners[4] = {
        {-half_w, shape.height, 0.0f},
        { half_w, shape.height, 0.0f},
        {-half_w, 0.0f,         0.0f},
        { half_w, 0.0f,         0.0f},
    };
    Vec3 transformed[4];
    for (u32 i = 0; i < 4; ++i) {
        transform_vec3(&transformed[i], &mat[0][0], &local_corners[i]);
        slot.v[i].x = transformed[i].x + pos_data.pos.x;
        slot.v[i].y = transformed[i].y + pos_data.pos.y;
        slot.v[i].z = transformed[i].z + pos_data.pos.z;
    }

    slot.rot_deg = pos_data.rot_deg;
    const Vec3 forward_local = {0.0f, 0.0f, 1.0f};
    transform_vec3(&slot.forward, &mat[0][0], &forward_local);

    f32 tmp_d = 0.0f;
    compute_plane(&slot.normals[0].x, &slot.normals[0].y, &slot.normals[0].z, &tmp_d,
                  slot.v[0].x, slot.v[0].y, slot.v[0].z,
                  slot.v[1].x, slot.v[1].y, slot.v[1].z,
                  slot.v[2].x, slot.v[2].y, slot.v[2].z);
    slot.plane_d[0] = dot3(slot.normals[0], slot.v[0]);
    slot.centroids[0] = centroid4(slot.v[0], slot.v[1], slot.v[2], slot.v[3]);
    slot.pos = pos_data.pos;

    const f32 ax = abs_f32(slot.normals[0].x);
    const f32 ay = abs_f32(slot.normals[0].y);
    const f32 az = abs_f32(slot.normals[0].z);

    constexpr f32 kExtrude = 10.0f;
    const Vec3& c = slot.centroids[0];

#ifndef H18_MUTANT_SWAP_DOMINANT_TAG
    const bool x_dominant = (ax > ay && ax > az);
    const bool y_dominant = (ay > ax && ay > az);
#else
    const bool x_dominant = (ay > ax && ay > az);
    const bool y_dominant = (ax > ay && ax > az);
#endif

    if (x_dominant) {
        slot.quad_tag = 0;
        const Vec3 p0 = {0.0f, slot.v[0].y, slot.v[0].z};
        const Vec3 p1 = {0.0f, slot.v[1].y, slot.v[1].z};
        const Vec3 p2 = {0.0f, slot.v[2].y, slot.v[2].z};
        const Vec3 p3 = {0.0f, slot.v[3].y, slot.v[3].z};
        const Vec3 interior = {0.0f, c.y, c.z};

        build_extruded_wall(compute_plane, slot.normals[1], slot.plane_d[1],
                            p0, p1, {kExtrude, p1.y, p1.z}, interior);
        slot.centroids[1] = midpoint2(slot.v[0], slot.v[1]);
        build_extruded_wall(compute_plane, slot.normals[2], slot.plane_d[2],
                            p0, p2, {kExtrude, p2.y, p2.z}, interior);
        slot.centroids[2] = midpoint2(slot.v[0], slot.v[2]);
        build_extruded_wall(compute_plane, slot.normals[3], slot.plane_d[3],
                            p1, p3, {kExtrude, p3.y, p3.z}, interior);
        slot.centroids[3] = midpoint2(slot.v[1], slot.v[3]);
        build_extruded_wall(compute_plane, slot.normals[4], slot.plane_d[4],
                            p3, p2, {kExtrude, p2.y, p2.z}, interior);
        slot.centroids[4] = midpoint2(slot.v[2], slot.v[3]);
    } else if (y_dominant) {
        slot.quad_tag = 1;
    } else {
        slot.quad_tag = 2;
        const Vec3 p0 = {slot.v[0].x, slot.v[0].y, 0.0f};
        const Vec3 p1 = {slot.v[1].x, slot.v[1].y, 0.0f};
        const Vec3 p2 = {slot.v[2].x, slot.v[2].y, 0.0f};
        const Vec3 p3 = {slot.v[3].x, slot.v[3].y, 0.0f};
        const Vec3 interior = {c.x, c.y, 0.0f};

        build_extruded_wall(compute_plane, slot.normals[1], slot.plane_d[1],
                            p0, p1, {p1.x, p1.y, kExtrude}, interior);
        slot.centroids[1] = midpoint2(slot.v[0], slot.v[1]);
        build_extruded_wall(compute_plane, slot.normals[2], slot.plane_d[2],
                            p0, p2, {p2.x, p2.y, kExtrude}, interior);
        slot.centroids[2] = midpoint2(slot.v[0], slot.v[2]);
        build_extruded_wall(compute_plane, slot.normals[3], slot.plane_d[3],
                            p1, p3, {p3.x, p3.y, kExtrude}, interior);
        slot.centroids[3] = midpoint2(slot.v[1], slot.v[3]);
        build_extruded_wall(compute_plane, slot.normals[4], slot.plane_d[4],
                            p3, p2, {p2.x, p2.y, kExtrude}, interior);
        slot.centroids[4] = midpoint2(slot.v[2], slot.v[3]);
    }
}

static void build_box_slot(SlotRecord& slot, const PosData& pos_data,
                           const ShapeData& shape,
                           TransformVec3Fn transform_vec3,
                           ComputePlaneFn compute_plane) {
    Mat3x4 mat;
    build_yaw_matrix(pos_data.rot_deg, mat);

    const f32 half_w = shape.width * 0.5f;
    const f32 half_d = shape.depth * 0.5f;
    const Vec3 local_corners[8] = {
        {-half_w, shape.height,  half_d},
        { half_w, shape.height,  half_d},
        {-half_w, shape.height, -half_d},
        { half_w, shape.height, -half_d},
        {-half_w, 0.0f,          half_d},
        { half_w, 0.0f,          half_d},
        {-half_w, 0.0f,         -half_d},
        { half_w, 0.0f,         -half_d},
    };
    Vec3 transformed[8];
    for (u32 i = 0; i < 8; ++i) {
        transform_vec3(&transformed[i], &mat[0][0], &local_corners[i]);
        slot.v[i].x = transformed[i].x + pos_data.pos.x;
        slot.v[i].y = transformed[i].y + pos_data.pos.y;
        slot.v[i].z = transformed[i].z + pos_data.pos.z;
    }

    slot.rot_deg = pos_data.rot_deg;
    const Vec3 forward_local = {0.0f, 0.0f, 1.0f};
    transform_vec3(&slot.forward, &mat[0][0], &forward_local);

    build_box_face(compute_plane, slot.normals[0], slot.plane_d[0], slot.v[0], slot.v[1], slot.v[2]);
    slot.centroids[0] = centroid4(slot.v[0], slot.v[1], slot.v[2], slot.v[3]);

    build_box_face(compute_plane, slot.normals[1], slot.plane_d[1], slot.v[1], slot.v[0], slot.v[5]);
    slot.centroids[1] = centroid4(slot.v[0], slot.v[1], slot.v[4], slot.v[5]);

    build_box_face(compute_plane, slot.normals[2], slot.plane_d[2], slot.v[0], slot.v[2], slot.v[4]);
    slot.centroids[2] = centroid4(slot.v[0], slot.v[2], slot.v[4], slot.v[6]);

    build_box_face(compute_plane, slot.normals[3], slot.plane_d[3], slot.v[3], slot.v[1], slot.v[7]);
    slot.centroids[3] = centroid4(slot.v[1], slot.v[3], slot.v[5], slot.v[7]);

    build_box_face(compute_plane, slot.normals[4], slot.plane_d[4], slot.v[2], slot.v[3], slot.v[6]);
    slot.centroids[4] = centroid4(slot.v[2], slot.v[3], slot.v[6], slot.v[7]);

    build_box_face(compute_plane, slot.normals[5], slot.plane_d[5], slot.v[6], slot.v[7], slot.v[4]);
    slot.centroids[5] = centroid4(slot.v[4], slot.v[5], slot.v[6], slot.v[7]);

    slot.pos = pos_data.pos;
}

}  // namespace

extern "C" s32 h18_0021c598_candidate(void* work_plus_5c, u32 /*unused1*/, u32 /*unused2*/) {
    volatile u32* slot_count = reinterpret_cast<volatile u32*>(kSlotCountAddr);
    void** slot_ptrs = reinterpret_cast<void**>(kSlotPtrTableAddr);
    SlotRecord* slots = reinterpret_cast<SlotRecord*>(kSlotRecordArrayAddr);

    const u32 slot_idx = *slot_count;
    slot_ptrs[slot_idx] = work_plus_5c;

    const WorkPlus5C* work = reinterpret_cast<const WorkPlus5C*>(work_plus_5c);
    const ShapeData* shape = work->shape_holder->shape;
    const u32 shape_type = shape->shape_type;

    if (shape_type == 1u || shape_type == 2u) {
        const PosData* pos_data = work->pos_data;
        TransformVec3Fn transform_vec3 = reinterpret_cast<TransformVec3Fn>(kTransformVec3Addr);
        ComputePlaneFn compute_plane = reinterpret_cast<ComputePlaneFn>(kComputePlaneAddr);
        if (shape_type == 1u) {
            build_quad_slot(slots[slot_idx], *pos_data, *shape, transform_vec3, compute_plane);
        } else {
            build_box_slot(slots[slot_idx], *pos_data, *shape, transform_vec3, compute_plane);
        }
    }

    const u32 next_count = *slot_count + 1u;
    *slot_count = next_count;
    return static_cast<s32>(next_count - 1u);
}
