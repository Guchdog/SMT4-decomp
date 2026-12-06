#include "engine/asd_runtime.h"
#include "ui/ui_runtime.h"
#include <cmath>
#include <cstddef>

namespace smt4::engine {

extern "C" {
    void  func_0019d9d4(f32* out);                           // 0x0019D9D4
    f32   func_002460b4(f32 value);                          // 0x002460B4 (acos)
    void  ui_func_00248650(f32 angle);                       // 0x00248650
    void  ui_func_002485f0(f32 angle);                       // 0x002485F0
    void  func_00248444();                                   // 0x00248444
    void  func_0024603c();                                   // 0x0024603C
    void  func_002486ec(const f32* axis, f32 angle);         // 0x002486EC
    u32   engine_func_0024b990(u32 mode);                    // 0x0024B990
    f32   engine_func_0024ba44(u32 mode);                    // 0x0024BA44
    u32   ui_func_00269cb8();                                // 0x00269CB8
    f32   ui_func_002b73a4(f32 angle);                       // 0x002B73A4 (sin)
    f32   ui_func_002b740c(f32 angle);                       // 0x002B740C (cos)
    s32   ui_func_002c6c10(s32 value, s32 limit);            // 0x002C6C10
    f32   func_00361074(f32 value);                          // 0x00361074
}

namespace {

struct UiPartRenderStateView {
    u8  pad_000[0x100];
    f32 vector[4];                      // +0x100 (0x004EA91C)
    f32 color[4];                       // +0x110 (0x004EA92C)
    f32 scratch[4];                     // +0x120
    u8  pad_130[0x10];                  // +0x130..+0x140
    f32 matrix[16];                     // +0x140 (0x004EA95C)
};
static_assert(offsetof(UiPartRenderStateView, vector) == 0x100);
static_assert(offsetof(UiPartRenderStateView, color) == 0x110);
static_assert(offsetof(UiPartRenderStateView, scratch) == 0x120);
static_assert(offsetof(UiPartRenderStateView, matrix) == 0x140);

inline UiPartRenderStateView& RenderState() {
    return *reinterpret_cast<UiPartRenderStateView*>(&ui::g_UiPartRenderState);
}

inline void Normalize3(f32 v[3]) {
    const f32 length = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (length > 0.0f) {
        v[0] /= length;
        v[1] /= length;
        v[2] /= length;
    }
}

inline void Transform4(const f32 m[16], const f32 in[4], f32 out[4]) {
    f32 r[4];
    for (s32 i = 0; i < 4; ++i) {
        r[i] = in[0] * m[i] + in[1] * m[4 + i] +
               in[2] * m[8 + i] + in[3] * m[12 + i];
    }
    for (s32 i = 0; i < 4; ++i) {
        out[i] = r[i];
    }
}

void engine_func_00304164_impl(TrailOwner* owner) {
    TrailBuffer* const buffer = owner->buffer;
    TrailConfig* const config = owner->config;
    TrailEntry* const entries = static_cast<TrailEntry*>(buffer->entries);

    if (owner->limit > config->active_count && config->active_count != 0) {
        return;
    }

    const f32 span =
        config->segment_length / static_cast<f32>(config->frame_span);
    const f32 angle_step =
        3.14159265f * static_cast<f32>(config->angle_count) /
        static_cast<f32>(config->frame_span);
    if (span <= 0.0f) {
        return;
    }

    f32 camera[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    func_0019d9d4(camera);

    const f32 width_80 = config->field_80;
    const f32 width_7c = config->field_7c;
    const f32 stack_width0 = width_80 + width_7c;
    const f32 stack_width1 = stack_width0 + width_7c;
    const f32 stack_width2 = stack_width1 + width_80;
    const f32 spread_factor = span * 0.1f * -0.0872665f;

    f32 radius = config->radius;
    f32 radial_base = 0.34906587f;

    const f32 sample_time = buffer->time;
    buffer->time += buffer->step;

    if (config->entry_count <= 0) {
        return;
    }

    for (s32 index = 0; index < config->entry_count; ++index) {
        TrailEntry* const entry = &entries[index];

        if (entry->life == -1) {
            const f32 random0 = engine_func_0024ba44(0);
            entry->offset_a =
                ((1.0f - config->field_a4) +
                 random0 * config->field_a4) * config->field_a0;
            entry->offset_b = 0.0f;

            if (config->field_88 == 0) {
                const f32 random1 = engine_func_0024ba44(0);
                entry->offset_c = 0.0f;
                entry->angle_a = (random1 - 0.5f) * 2.0f * 3.14159265f;
                const f32 random2 = engine_func_0024ba44(0);
                entry->angle_b = (random2 - 0.5f) * 2.0f * 3.14159265f;
            } else {
                const f32 random1 = engine_func_0024ba44(0);
                entry->angle_a = (random1 - 0.5f) * 2.0f * 0.78539816f;
                const f32 random2 = engine_func_0024ba44(0);
                entry->offset_c = random2 * config->fade_speed;
                const f32 random3 = engine_func_0024ba44(0);
                entry->angle_b = (random3 - 0.5f) * 2.0f * 3.14159265f;
            }

            ui_func_00248650(entry->angle_a);
            ui_func_002485f0(entry->angle_b);
            func_00248444();

            UiPartRenderStateView& rs = RenderState();
            const f32 spin = entry->offset_b * 40.743665f;
            rs.vector[0] = ui_func_002b73a4(spin) * sample_time;
            rs.vector[1] = 0.0f;
            rs.vector[2] = ui_func_002b740c(spin) * sample_time;
            func_0024603c();

            entry->vector[0] = rs.vector[0];
            entry->vector[1] = rs.vector[1];
            entry->vector[2] = rs.vector[2];
            entry->color = 0xFFFFFFFFu;
        } else {
            if ((entry->color & 0xFF000000u) > 0x40000000u) {
                entry->color -= 0x40000000u;
            } else {
                entry->life = -1;
                if (config->field_40 > 0) {
                    const s32 random = static_cast<s32>(engine_func_0024b990(0));
                    entry->life -= ui_func_002c6c10(random, config->field_40);
                }
                continue;
            }

        if ((engine_func_0024b990(0) & 1) != 0) {
            radius = -radius;
        }
        const f32 phase = engine_func_0024ba44(0) * 3.14159265f;
        const f32 random0 = engine_func_0024ba44(0);
        const f32 radial = (0.05f + random0 * 0.95f) * radius;

        const f32 ring0 = ui_func_002b740c(phase * 40.743665f) * radial;
        const f32 ring1 =
            ui_func_002b740c((phase + angle_step) * 40.743665f) * radial;
        const f32 dx = ring1 - ring0;
        const f32 tangent =
            func_002460b4(dx / std::sqrt(dx * dx + span * span));

        const f32 random1 = engine_func_0024ba44(0);
        const f32 spread = 0.3f + random1 * 0.7f;

        const f32 life_plus_one = static_cast<f32>(entry->life + 1);
        const f32 ring_angle =
            (entry->offset_b +
             (entry->offset_a +
              0.5f * config->time_step * life_plus_one) * life_plus_one) *
            40.743665f;
        const f32 spread_b = spread * spread_factor;

        ui_func_00248650(entry->angle_a);
        ui_func_002485f0(entry->angle_b);
        func_00248444();

        UiPartRenderStateView& rs = RenderState();
        rs.vector[0] = ui_func_002b73a4(ring_angle) * sample_time;
        rs.vector[1] = 0.0f;
        rs.vector[2] = ui_func_002b740c(ring_angle) * sample_time;
        rs.vector[3] = 0.0f;
        func_0024603c();

        f32 dir[3] = {rs.vector[0], rs.vector[1], rs.vector[2]};
        Normalize3(rs.vector);
        f32 quat[4] = {
            rs.vector[0], rs.vector[1], rs.vector[2], rs.vector[3],
        };
        f32 tangent_dir[3] = {
            dir[0] - entry->vector[0],
            dir[1] - entry->vector[1],
            dir[2] - entry->vector[2],
        };
        Normalize3(tangent_dir);
        rs.scratch[0] = tangent_dir[0];
        rs.scratch[1] = tangent_dir[1];
        rs.scratch[2] = tangent_dir[2];
        rs.scratch[3] = 0.0f;

        f32 cross[3] = {
            tangent_dir[1] * quat[2] - tangent_dir[2] * quat[1],
            tangent_dir[2] * quat[0] - tangent_dir[0] * quat[2],
            tangent_dir[0] * quat[1] - tangent_dir[1] * quat[0],
        };
        f32 saved_cross_quad[4] = {cross[0], cross[1], cross[2], 0.0f};

        rs.color[0] = camera[0];
        rs.color[1] = camera[1];
        rs.color[2] = camera[2];
        rs.color[3] = camera[3];

        for (s32 i = 0; i < 3; ++i) {
            rs.vector[i] = tangent_dir[i];
        }
        rs.vector[3] = 0.0f;

        f32 basis[3] = {
            tangent_dir[1] * camera[2] - tangent_dir[2] * camera[1],
            tangent_dir[2] * camera[0] - tangent_dir[0] * camera[2],
            tangent_dir[0] * camera[1] - tangent_dir[1] * camera[0],
        };
        Normalize3(basis);

        for (s32 i = 0; i < 3; ++i) {
            rs.scratch[i] = basis[i];
            rs.color[i] = basis[i];
        }
        rs.scratch[3] = 0.0f;
        rs.color[3] = 0.0f;

        const f32 width0 = stack_width0;
        const f32 width1 = width_7c;
        g_TrailScratchB[0] = basis[0] * width0;
        g_TrailScratchB[1] = basis[1] * width0;
        g_TrailScratchB[2] = basis[2] * width0;
        g_TrailScratchB[3] = 0.0f;

        TrailFrame* const frame = entry->frame;
        TrailTrack* const track = static_cast<TrailTrack*>(frame->track);
        f32* const points = track->points;
        points[0] = g_TrailScratchB[0];
        points[1] = g_TrailScratchB[1];
        points[2] = g_TrailScratchB[2];
        points[12] = -g_TrailScratchB[0];
        points[13] = -g_TrailScratchB[1];
        points[14] = -g_TrailScratchB[2];
        points[3] = basis[0] * width1;
        points[4] = basis[1] * width1;
        points[5] = basis[2] * width1;
        points[9] = -basis[0] * width1;
        points[10] = -basis[1] * width1;
        points[11] = -basis[2] * width1;
        points[6] = 0.0f;
        points[7] = 0.0f;
        points[8] = 0.0f;

        const f32 translate[3] = {
            dir[0], dir[1] + entry->offset_c, dir[2],
        };
        for (s32 k = 0; k < 5; ++k) {
            points[k * 3 + 0] += translate[0];
            points[k * 3 + 1] += translate[1];
            points[k * 3 + 2] += translate[2];
        }
        entry->vector[0] = dir[0];
        entry->vector[1] = dir[1];
        entry->vector[2] = dir[2];

        const s32 segments = static_cast<s32>(frame->count) / 5;
        f32 offsets[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        f32 accum[5] = {
            0.0f, width_80, stack_width0, stack_width1, stack_width2,
        };
        if (segments > 1) {
            u8* history = reinterpret_cast<u8*>(points) + 0x3C;
            f32 phase_accum = phase + angle_step;
            f32 section_radial = radial;
            f32 spread_b_hist = spread_b;
            f32 ring_prev = ring1;
            f32 prev_twist = tangent;

            for (s32 seg = 1; seg < segments; ++seg, history += 0x3C) {
                const f32 jitter_random = engine_func_0024ba44(0);
                const f32 jitter =
                    (0.25f + jitter_random * 0.75f) * radial_base;

                if ((engine_func_0024b990(0) & 1) != 0) {
                    radial_base = -radial_base;
                }

                phase_accum += angle_step;
                if (phase_accum >= 3.14159265f) {
                    const f32 old_radius = radius;
                    radius = -radius;
                    phase_accum -= 3.14159265f;
                    const f32 random_a = engine_func_0024ba44(0);
                    section_radial =
                        -(old_radius * (0.05f + random_a * 0.95f));
                    const f32 random_b = engine_func_0024ba44(0);
                    spread_b_hist =
                        (0.3f + random_b * 0.7f) * spread_factor;
                }

                const f32 ring =
                    ui_func_002b740c(phase_accum * 40.743665f) *
                    section_radial;
                const f32 slope = ring - ring_prev;
                const f32 twist =
                    func_002460b4(slope / std::sqrt(slope * slope +
                                                    span * span)) + jitter;

                func_002486ec(quat, prev_twist);
                f32 dir2[4] = {
                    tangent_dir[0], tangent_dir[1], tangent_dir[2], 0.0f,
                };
                Transform4(rs.matrix, dir2, dir2);

                func_002486ec(saved_cross_quad, spread_b_hist);

                f32 next_tangent[4] = {
                    tangent_dir[0], tangent_dir[1], tangent_dir[2], 0.0f,
                };
                Transform4(rs.matrix, next_tangent, next_tangent);
                tangent_dir[0] = next_tangent[0];
                tangent_dir[1] = next_tangent[1];
                tangent_dir[2] = next_tangent[2];

                f32 delta_dir[4] = {dir[0], dir[1], dir[2], 0.0f};
                Transform4(rs.matrix, delta_dir, delta_dir);

                f32 sample_delta[3] = {
                    delta_dir[0] - dir[0],
                    delta_dir[1] - dir[1],
                    delta_dir[2] - dir[2],
                };
                dir[0] = delta_dir[0];
                dir[1] = delta_dir[1];
                dir[2] = delta_dir[2];

                const f32 length = std::sqrt(
                    sample_delta[0] * sample_delta[0] +
                    sample_delta[1] * sample_delta[1] +
                    sample_delta[2] * sample_delta[2]);
                const f32 twist_delta = (twist - prev_twist) * 0.5f;
                const f32 sample_step =
                    func_00361074(twist_delta) * 0.024543693f;

                ring_prev = ring;
                prev_twist = twist;

                TrailSample* const sample =
                    reinterpret_cast<TrailSample*>(history);
                const TrailSample* const prev_sample = sample - 1;
                for (s32 k = 0; k < 5; ++k) {
                    const f32 step = accum[k] * sample_step;
                    const f32 scale = (offsets[k] + step) + length;
                    offsets[k] = step;

                    sample->points[k][0] =
                        prev_sample->points[k][0] + dir2[0] * scale;
                    sample->points[k][1] =
                        prev_sample->points[k][1] + dir2[1] * scale;
                    sample->points[k][2] =
                        prev_sample->points[k][2] + dir2[2] * scale;
                }
            }
        }
        }

        entry->life += static_cast<s32>(ui_func_00269cb8());
    }
}

} // namespace

} // namespace smt4::engine

extern "C" void h18_00304164_candidate(void* owner) {
    smt4::engine::engine_func_00304164_impl(
        static_cast<smt4::engine::TrailOwner*>(owner));
}
