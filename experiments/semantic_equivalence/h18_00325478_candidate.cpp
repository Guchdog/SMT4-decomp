#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s16 = std::int16_t;
using s32 = std::int32_t;
using f32 = float;

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct EffThunderGeometryRender {
    u8 pad_00[0x30];
    Vec3* vertices_30;
};
static_assert(offsetof(EffThunderGeometryRender, vertices_30) == 0x30);

struct EffThunderGeometry {
    u16 flags;
    u16 count;
    void* texture;
    EffThunderGeometryRender* render;
};
static_assert(offsetof(EffThunderGeometry, count) == 0x02);
static_assert(offsetof(EffThunderGeometry, render) == 0x08);

struct EffThunderRecord {
    EffThunderGeometry* geometry;
    s32 timer;
    u32 state;
};
static_assert(offsetof(EffThunderRecord, geometry) == 0x00);
static_assert(offsetof(EffThunderRecord, timer) == 0x04);
static_assert(offsetof(EffThunderRecord, state) == 0x08);
static_assert(sizeof(EffThunderRecord) == 0x0C);

struct EffPolygonThunderData {
    u8 pad_00[0x34];
    s32 max_duration;
    s32 segments;
    u32 points;
    s32 field_40;
    f32 field_44;
    u8 pad_48[0x34];
    f32 field_7c;
    f32 field_80;
    f32 field_84;
};
static_assert(offsetof(EffPolygonThunderData, max_duration) == 0x34);
static_assert(offsetof(EffPolygonThunderData, segments) == 0x38);
static_assert(offsetof(EffPolygonThunderData, points) == 0x3C);
static_assert(offsetof(EffPolygonThunderData, field_40) == 0x40);
static_assert(offsetof(EffPolygonThunderData, field_44) == 0x44);
static_assert(offsetof(EffPolygonThunderData, field_7c) == 0x7C);
static_assert(offsetof(EffPolygonThunderData, field_80) == 0x80);
static_assert(offsetof(EffPolygonThunderData, field_84) == 0x84);
static_assert(sizeof(EffPolygonThunderData) == 0x88);

struct EffPolygonThunderInstance {
    u8 pad_00[0x10];
    Vec4 vec;
    u8 pad_20[0x08];
    s32 elapsed;
    u32 type_index;
    EffThunderRecord** records;
    EffPolygonThunderData* thunder;
};
static_assert(offsetof(EffPolygonThunderInstance, vec) == 0x10);
static_assert(offsetof(EffPolygonThunderInstance, elapsed) == 0x28);
static_assert(offsetof(EffPolygonThunderInstance, type_index) == 0x2C);
static_assert(offsetof(EffPolygonThunderInstance, records) == 0x30);
static_assert(offsetof(EffPolygonThunderInstance, thunder) == 0x34);

constexpr u32 kGlobalScratchAddr = 0x004EA81Cu;
constexpr f32 kPi = 3.1415927410125732f;
constexpr f32 kTwoPi = 6.2831854820251465f;
constexpr f32 kLutScale = 40.7436637878418f;  // 256.0f / (2.0f * pi)
constexpr f32 kJitterMaxRad = 0.3490658402442932f;  // 20 degrees

inline f32 arm_sqrtf(f32 x) {
    f32 out;
    asm("vsqrt.f32 %0, %1" : "=t"(out) : "t"(x));
    return out;
}

inline Vec4 vec4_add(const Vec4& a, const Vec4& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
}

inline Vec4 vec4_sub(const Vec4& a, const Vec4& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}

inline Vec4 vec4_scale(const Vec4& a, f32 s) {
    return {a.x * s, a.y * s, a.z * s, a.w * s};
}

inline Vec4 vec4_mul(const Vec4& a, const Vec4& b) {
    return {a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w};
}

inline Vec3 to_vec3(const Vec4& v) {
    return {v.x, v.y, v.z};
}

inline Vec4 cross3_keep_w(const Vec4& a, const Vec4& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x,
        a.w,
    };
}

inline Vec4 normalize3_keep_w(const Vec4& v) {
    f32 len = arm_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0.0f) {
        return {v.x / len, v.y / len, v.z / len, v.w};
    }
    return v;
}

}  // namespace

extern "C" {
void func_0019d9d4(f32* out);
void ui_func_002a2f1c(f32* vec);
void func_0024603c(f32* vec);
void func_00217538();
f32 engine_func_0024ba44(u32 mode);
f32 ui_func_002b740c(f32 angle);
void func_002486ec(const f32* axis, f32 angle);
u32 engine_func_0024b990(u32 mode);
s32 ui_func_002c6c10(s32 value, s32 limit);
s32 ui_func_00269cb8();
}

extern "C" void h18_00325478_candidate(void* object) {
    auto* inst = static_cast<EffPolygonThunderInstance*>(object);
    EffThunderRecord* records = *inst->records;
    EffPolygonThunderData* thunder = inst->thunder;

#ifndef MUTANT_SKIP_EARLY_EXIT
    if (inst->elapsed > thunder->max_duration && thunder->max_duration != 0) {
        return;
    }
#endif

    s32 field_40 = thunder->field_40;
    s32 segments = thunder->segments;

    f32 vec_sp10_arr[4];
    func_0019d9d4(vec_sp10_arr);
    Vec4 vec_sp10{vec_sp10_arr[0], vec_sp10_arr[1], vec_sp10_arr[2], vec_sp10_arr[3]};

    auto* scratch_100 = reinterpret_cast<Vec4*>(kGlobalScratchAddr + 0x100u);
    auto* scratch_110 = reinterpret_cast<Vec4*>(kGlobalScratchAddr + 0x110u);

    const f32 f7c = thunder->field_7c;
    const f32 f80 = thunder->field_80;
    const Vec4 inner_half_w{f7c, f7c, f7c, f7c};
    const f32 outer_sum = f7c + f80;
    const Vec4 outer_half_w{outer_sum, outer_sum, outer_sum, outer_sum};
    const Vec4 outer_half_w_neg{-outer_sum, -outer_sum, -outer_sum, outer_sum};

    *scratch_100 = inst->vec;
    ui_func_002a2f1c(&scratch_100->x);

    *scratch_100 = {0.0f, 1.0f, 0.0f, 1.0f};
    func_0024603c(&scratch_100->x);

    *scratch_100 = vec4_scale(*scratch_100, thunder->field_84);
    *scratch_110 = {0.0f, 0.0f, 0.0f, 1.0f};

    f32 base_len = arm_sqrtf(scratch_100->x * scratch_100->x +
                             scratch_100->y * scratch_100->y +
                             scratch_100->z * scratch_100->z);
    func_00217538();

    const f32 width = thunder->field_44;
    f32 cur_width = width;
    const Vec4 base_dir = *scratch_100;
    const f32 step_scale = (base_len * 2.0f) / static_cast<f32>(thunder->points);

    if (segments <= 0) {
        return;
    }

    for (s32 seg = 0; seg < segments; ++seg) {
        EffThunderRecord* rec = &records[seg];
        if (rec->timer == -1) {
            rec->state = 0xFFFFFFFFu;
            rec->timer += ui_func_00269cb8();
            continue;
        }

        u32 state = rec->state;
        if ((state & 0xFF000000u) <= 0x40000000u) {
            rec->timer = -1;
            if (field_40 > 0) {
                u32 r = engine_func_0024b990(0);
                s32 m = ui_func_002c6c10(static_cast<s32>(r), field_40);
                rec->timer -= m;
            }
            continue;
        }

#ifdef MUTANT_WRONG_STATE_DEC
        rec->state = state - 0x20000000u;
#else
        rec->state = state - 0x40000000u;
#endif

        EffThunderGeometry* geom = rec->geometry;
        Vec3* vtx = geom->render->vertices_30;
        s32 step_count = static_cast<s16>(geom->count) / 10;

        Vec4 cross_vec = normalize3_keep_w(cross3_keep_w(vec_sp10, base_dir));

        f32 rand0 = engine_func_0024ba44(0);
        f32 angle1 = rand0 * kTwoPi;
        f32 lut_angle1 = angle1 * kLutScale;
        f32 angle0 = angle1 - kTwoPi;

        f32 s_first = ui_func_002b740c(lut_angle1) * cur_width;
        Vec4 prev_offset = vec4_scale(cross_vec, s_first);

        f32 s_second = ui_func_002b740c(lut_angle1) * cur_width;
        Vec4 delta0 = vec4_add(vec4_scale(cross_vec, s_second - s_first),
                               vec4_scale(base_dir, step_scale));
        Vec4 cur_pos = vec4_add(prev_offset, delta0);
        Vec4 dir = normalize3_keep_w(delta0);

        const f32 angle_step = (kPi / static_cast<f32>(step_count)) * 4.0f;

        for (s32 i = 0; i < step_count; ++i) {
            Vec4 perp = normalize3_keep_w(cross3_keep_w(dir, vec_sp10));

            Vec4 inner_off = vec4_mul(perp, inner_half_w);
            Vec4 outer_off = vec4_mul(perp, outer_half_w);

            vtx[0] = to_vec3(vec4_add(prev_offset, outer_off));
            vtx[1] = to_vec3(vec4_add(prev_offset, inner_off));
            vtx[2] = to_vec3(prev_offset);
            vtx[3] = to_vec3(vec4_sub(prev_offset, inner_off));
            vtx[4] = to_vec3(vec4_sub(prev_offset, outer_off));

            vtx[5] = to_vec3(vec4_add(cur_pos, outer_off));
            vtx[6] = to_vec3(vec4_add(cur_pos, inner_off));
            vtx[7] = to_vec3(cur_pos);
            vtx[8] = to_vec3(vec4_sub(cur_pos, inner_off));
            vtx[9] = to_vec3(vec4_sub(cur_pos, outer_off));

            angle0 += angle_step;
            angle1 += angle_step;
            if (angle0 > kPi) {
                angle0 -= kPi;
                f32 r = engine_func_0024ba44(0);
                cur_width = width * (1.0f - r * 0.95f);
            }

            f32 s_next = ui_func_002b740c(angle1 * kLutScale) * cur_width;
            Vec4 next_delta = vec4_add(vec4_scale(cross_vec, s_next - s_second),
                                       vec4_scale(base_dir, step_scale));
            s_second = s_next;

            f32 r_jit = engine_func_0024ba44(0);
            f32 jit_angle = (r_jit - 0.5f) * 2.0f * kJitterMaxRad;
            func_002486ec(vec_sp10_arr, jit_angle);

            *scratch_100 = next_delta;
            func_0024603c(&scratch_100->x);

            Vec4 rot_delta = *scratch_100;
            Vec4 next_pos = vec4_add(cur_pos, rot_delta);
            dir = normalize3_keep_w(rot_delta);

            Vec4 step_dir = normalize3_keep_w(vec4_sub(next_pos, cur_pos));
            f32 dot = step_dir.x * perp.x + step_dir.y * perp.y + step_dir.z * perp.z;

            Vec4 chosen_w;
            Vec3 chosen_vtx;
#ifdef MUTANT_FLIP_DOT_BRANCH
            if (dot < 0.0f) {
#else
            if (dot >= 0.0f) {
#endif
                chosen_w = outer_half_w_neg;
                chosen_vtx = vtx[5];
            } else {
                chosen_w = outer_half_w;
                chosen_vtx = vtx[9];
            }

            Vec4 rot_perp = normalize3_keep_w(cross3_keep_w(rot_delta, vec_sp10));
            Vec4 rot_off = vec4_mul(rot_perp, chosen_w);
            prev_offset = {
                rot_off.x + chosen_vtx.x,
                rot_off.y + chosen_vtx.y,
                rot_off.z + chosen_vtx.z,
                rot_off.w + rot_off.w,  // w is unused by vertices
            };
            cur_pos = next_pos;
            vtx += 10;
        }

        rec->timer += ui_func_00269cb8();
    }
}
