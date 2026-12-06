#include "engine/asd_runtime.h"
#include "ui/ui_runtime.h"

using smt4::engine::UiPartDescriptor;
using smt4::engine::UiPartInstance;
using smt4::engine::UiPartSource;
using smt4::engine::UiPartUpdateOwner;

namespace {

constexpr u32 ADDR_GET_SCENE_MATRIX = 0x002A2F1Cu;
constexpr u32 ADDR_RAND_FLOAT = 0x0024BA44u;
constexpr u32 ADDR_ON_EXPIRE = 0x0024B9D0u;
constexpr u32 ADDR_BUILD_ROT_MATRIX = 0x002486ECu;
constexpr u32 ADDR_POST_UPDATE = 0x0024B874u;
constexpr u32 ADDR_LIVE_COMMIT = 0x0024AFECu;
constexpr u32 ADDR_GET_STEP = 0x00269CB8u;
constexpr u32 ADDR_SINF = 0x002B73A4u;
constexpr u32 ADDR_COSF = 0x002B740Cu;
constexpr u32 ADDR_RAND_U32 = 0x0024B990u;
constexpr u32 ADDR_UIDIVMOD = 0x002C6C10u;
constexpr u32 ADDR_SPAWN_COMMIT = 0x0024B804u;

constexpr u32 ADDR_RENDER_STATE = 0x004EA81Cu;
constexpr u32 ADDR_TRAIL_SCRATCH_A = 0x00472530u;

struct UiPartRenderStateView {
    u8  pad_000[0x100];
    f32 vector[4];   // +0x100
    f32 color[4];    // +0x110
    f32 scratch[4];  // +0x120
    u8  pad_130[0x10];
    f32 matrix[16];  // +0x140
};

inline UiPartRenderStateView& render_state() {
    return *reinterpret_cast<UiPartRenderStateView*>(ADDR_RENDER_STATE);
}

inline const f32* trail_scratch_a() {
    return reinterpret_cast<const f32*>(ADDR_TRAIL_SCRATCH_A);
}

inline f32 vfp_sqrt(f32 x) {
    f32 res;
    asm("vsqrt.f32 %0, %1" : "=t"(res) : "t"(x));
    return res;
}

inline f32 vfp_abs(f32 x) {
    f32 res;
    asm("vabs.f32 %0, %1" : "=t"(res) : "t"(x));
    return res;
}

inline void get_scene_matrix(f32* vec) {
    reinterpret_cast<void (*)(f32*)>(ADDR_GET_SCENE_MATRIX)(vec);
}

inline f32 rand_float(u32 arg) {
    return reinterpret_cast<f32 (*)(u32)>(ADDR_RAND_FLOAT)(arg);
}

inline void on_expire(UiPartUpdateOwner* owner, UiPartInstance* inst) {
    reinterpret_cast<void (*)(UiPartUpdateOwner*, UiPartInstance*)>(ADDR_ON_EXPIRE)(owner, inst);
}

inline void build_rot_matrix(f32* axis, f32 angle) {
    reinterpret_cast<void (*)(f32*, f32)>(ADDR_BUILD_ROT_MATRIX)(axis, angle);
}

inline void post_update(UiPartInstance* inst, UiPartSource* src, s32 life, const f32* saved) {
    reinterpret_cast<void (*)(UiPartInstance*, UiPartSource*, s32, const f32*)>(ADDR_POST_UPDATE)(
        inst, src, life, saved);
}

inline void live_commit(UiPartUpdateOwner* owner, UiPartInstance* inst) {
    reinterpret_cast<void (*)(UiPartUpdateOwner*, UiPartInstance*)>(ADDR_LIVE_COMMIT)(owner, inst);
}

inline s32 get_step() {
    return reinterpret_cast<s32 (*)()>(ADDR_GET_STEP)();
}

inline f32 game_sinf(f32 x) {
    return reinterpret_cast<f32 (*)(f32)>(ADDR_SINF)(x);
}

inline f32 game_cosf(f32 x) {
    return reinterpret_cast<f32 (*)(f32)>(ADDR_COSF)(x);
}

inline u32 rand_u32(u32 arg) {
    return reinterpret_cast<u32 (*)(u32)>(ADDR_RAND_U32)(arg);
}

inline u32 uidivmod_rem(u32 num, u32 den) {
    const u64 packed = reinterpret_cast<u64 (*)(u32, u32)>(ADDR_UIDIVMOD)(num, den);
    return static_cast<u32>(packed >> 32);
}

inline void spawn_commit(UiPartUpdateOwner* owner, UiPartInstance* inst) {
    reinterpret_cast<void (*)(UiPartUpdateOwner*, UiPartInstance*)>(ADDR_SPAWN_COMMIT)(owner, inst);
}

inline void bezier3(const f32 p0[3], const f32 p1[3], const f32 p2[3], const f32 p3[3], f32 t, f32 out[3]) {
    const f32 u = 1.0f - t;
    const f32 b0 = u * u * u;
    const f32 b1 = 3.0f * (u * u) * t;
    const f32 b2 = 3.0f * u * (t * t);
    const f32 b3 = t * t * t;
    for (s32 i = 0; i < 3; ++i) {
        out[i] = p0[i] * b0 + p1[i] * b1 + p2[i] * b2 + p3[i] * b3;
    }
}

inline void normalize3(f32 v[3]) {
    const f32 len = vfp_sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len > 0.0f) {
        v[0] /= len;
        v[1] /= len;
        v[2] /= len;
    }
}

// 4-row x 3-column transform matching 0x002E4FE0..0x002E5018 and 0x002E5538..0x002E55A0.
inline void transform3x4(const f32 m[16], const f32 in[3], f32 out[4]) {
    f32 r[4];
    for (s32 i = 0; i < 4; ++i) {
        r[i] = in[0] * m[i] + in[1] * m[4 + i] + in[2] * m[8 + i];
    }
    for (s32 i = 0; i < 4; ++i) {
        out[i] = r[i];
    }
}

}  // namespace

extern "C" void h18_002e4b10_candidate(void* raw_owner) {
    auto* const owner = static_cast<UiPartUpdateOwner*>(raw_owner);
    UiPartSource* const source = owner->source;
    UiPartInstance* instance = owner->instances;
    UiPartDescriptor* part = owner->parts;
    const s32 count = owner->count;

    if (source->field_b8 == 0) {
        return;
    }

    UiPartRenderStateView& rs = render_state();
    for (s32 i = 0; i < 4; ++i) {
        rs.vector[i] = source->orientation[i];
    }
    get_scene_matrix(rs.vector);

    const f32 curve_a = source->field_ec;
    const f32 curve_b = source->field_f8;
    const f32 p0[3] = {source->bezier[0], source->bezier[1], source->bezier[2]};

    s32 frame = 0;
    bool interpolate = false;
    if (source->field_20 == 0 || static_cast<s32>(source->field_20) > owner->limit) {
        if (owner->limit == 0 && source->field_bd != 0) {
            interpolate = true;
            if (source->field_28 <= 0.0f) {
                frame = count;
            } else {
                const f32 r = rand_float(0);
                frame = static_cast<s32>(r * (1.1f - source->field_28) * static_cast<f32>(count));
            }
        } else {
            if (source->field_28 <= 0.0f) {
                owner->time += static_cast<f32>(source->field_24);
            } else {
                const f32 r = rand_float(0);
                owner->time += static_cast<f32>(source->field_24) * (r * (1.1f - source->field_28));
            }
            frame = static_cast<s32>(vfp_abs(owner->time));
            owner->time -= static_cast<f32>(frame);
        }
    }

    for (s32 index = 0; index < count; ++index, ++instance, ++part) {
        if (instance->life >= source->field_b8) {
            instance->life = (source->field_20 != 0) ? -2 : -1;
            on_expire(owner, instance);
        }

        const s32 life = instance->life;
        if (life == -2) {
            continue;
        }

        f32 saved[4] = {
            instance->vector[0], instance->vector[1],
            instance->vector[2], instance->vector[3],
        };

        if (life == -1) {
            if (frame == 0) {
                continue;
            }

            const f32 random = rand_float(0);
            const f32 angle = (random - 0.5f) * 2.0f * 3.14159265f * 40.743665f;
            part->offset[0] = game_sinf(angle) * source->field_11c;
            part->offset[1] = -source->field_120;
            part->offset[2] = game_cosf(angle) * source->field_11c;

            const f32 p3[3] = {
                source->field_108 + part->offset[0],
                source->field_10c + part->offset[1],
                source->field_110 + part->offset[2],
            };

            const f32 stack_1c = 0.0f;
            const f32 stack_20 = 0.0f;
            for (s32 i = 0; i < 3; ++i) {
                rs.vector[i] = p0[i];
                rs.scratch[i] = p0[i];
                rs.color[i] = p3[i];
            }
            rs.vector[3] = stack_1c;
            rs.scratch[3] = stack_1c;
            rs.color[3] = stack_20;

            {
                const f32 w = static_cast<f32>(source->field_c8) * 0.01f;
                const f32 inv = 1.0f - w;
                for (s32 i = 0; i < 4; ++i) {
                    rs.vector[i] = rs.vector[i] * inv + rs.color[i] * w;
                }
            }

            f32 saved_quad[4] = {rs.vector[0], rs.vector[1], rs.vector[2], rs.vector[3]};
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] = rs.scratch[i];
            }

            {
                const f32 w = static_cast<f32>(source->field_d4) * 0.01f;
                const f32 inv = 1.0f - w;
                for (s32 i = 0; i < 4; ++i) {
                    rs.vector[i] = rs.vector[i] * inv + rs.color[i] * w;
                }
            }

            f32 second_quad[4] = {rs.vector[0], rs.vector[1], rs.vector[2], rs.vector[3]};
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] = rs.scratch[i];
            }

            f32 delta[4] = {
                rs.vector[0] - rs.color[0],
                rs.vector[1] - rs.color[1],
                rs.vector[2] - rs.color[2],
                rs.vector[3] - rs.color[3],
            };
            part->scale = vfp_sqrt(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            normalize3(delta);
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] = delta[i];
                rs.scratch[i] = delta[i];
            }

            const f32* scratch_a = trail_scratch_a();
            for (s32 i = 0; i < 4; ++i) {
                rs.color[i] = scratch_a[i];
            }
            const f32 c1[3] = {
                rs.vector[1] * rs.color[2] - rs.vector[2] * rs.color[1],
                rs.vector[2] * rs.color[0] - rs.vector[0] * rs.color[2],
                rs.vector[0] * rs.color[1] - rs.vector[1] * rs.color[0],
            };
            for (s32 i = 0; i < 4; ++i) {
                rs.color[i] = rs.scratch[i];
            }
            const f32 basis[4] = {
                c1[1] * rs.color[2] - c1[2] * rs.color[1],
                c1[2] * rs.color[0] - c1[0] * rs.color[2],
                c1[0] * rs.color[1] - c1[1] * rs.color[0],
                delta[3],
            };
            for (s32 i = 0; i < 3; ++i) {
                rs.vector[i] = basis[i];
            }

            const f32 spin = (rand_float(0) - 0.5f) * 2.0f * static_cast<f32>(source->field_e0) * 0.5f * 0.017453292f;
            build_rot_matrix(delta, spin);

            const f32 random2 = rand_float(0);
            const f32 radial = ((1.0f - source->field_d0) + random2 * source->field_d0) * source->field_cc;

            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] = saved_quad[i];
                rs.scratch[i] = basis[i];
                rs.color[i] = basis[i] * radial;
            }
            transform3x4(rs.matrix, rs.color, rs.color);
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] += rs.color[i];
            }
            for (s32 i = 0; i < 3; ++i) {
                part->anchor[i] = rs.vector[i];
            }

            const f32 random3 = rand_float(0);
            const f32 life_scale = ((1.0f - source->field_dc) + random3 * source->field_dc) * source->field_d8;
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] = second_quad[i];
                rs.color[i] = rs.scratch[i] * life_scale;
            }
            transform3x4(rs.matrix, rs.color, rs.color);
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] += rs.color[i];
            }
            for (s32 i = 0; i < 3; ++i) {
                part->anchor[3 + i] = rs.vector[i];
            }

            const f32 random4 = rand_float(0);
            part->speed_b = ((1.0f - source->field_f4) + random4 * source->field_f4) * source->field_f0;

            const f32 random5 = rand_float(0);
            part->speed_a = ((1.0f - source->field_e8) + random5 * source->field_e8) * source->field_e4;

            part->progress = 0.0f;
            instance->vector[0] = p0[0];
            instance->vector[1] = p0[1];
            instance->vector[2] = p0[2];
            instance->vector[3] = stack_1c;

            const f32 random6 = rand_float(0);
            part->angle = (1.0f - source->field_6c) + random6 * source->field_6c;

            if (source->field_9c == 2) {
                part->angle_offset = 0.0f;
                part->angle_scale = 1.0f;
            } else {
                const f32 random7 = rand_float(0);
                part->angle_scale = (1.0f - source->field_98) + random7 * source->field_98;
                if (source->field_9c == 1) {
                    const f32 random8 = rand_float(0);
                    part->angle_offset = random8 * 6.2831855f;
                    if ((rand_u32(0) & 1u) != 0u) {
                        part->angle_scale = -part->angle_scale;
                    }
                } else {
                    part->angle_offset = 0.0f;
                }
            }

            instance->life = 0;
            for (s32 i = 0; i < 4; ++i) {
                saved[i] = instance->vector[i];
            }

            if (interpolate) {
                const u32 r_u32 = rand_u32(0);
                const u32 clamped = uidivmod_rem(r_u32, static_cast<u32>(source->field_b8));
                const f32 tf = static_cast<f32>(clamped);
                f32 a = part->speed_b * tf + 0.5f * curve_b * tf * tf;
                if (a < 0.0f) {
                    a = 0.0f;
                }
                f32 b = part->speed_a * tf + 0.5f * curve_a * tf * tf;
                if (b < 0.0f) {
                    b = 0.0f;
                }
                f32 t = a * 0.001f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                if (part->progress <= t) {
                    part->progress = t;
                } else {
                    t = part->progress;
                }

                const f32 p1[3] = {part->anchor[0], part->anchor[1], part->anchor[2]};
                const f32 p2[3] = {part->anchor[3], part->anchor[4], part->anchor[5]};
                f32 point[3];
                bezier3(p0, p1, p2, p3, t, point);

                rs.vector[0] = point[0];
                rs.vector[1] = point[1];
                rs.vector[2] = point[2];
                rs.vector[3] = saved_quad[1];

                if (b != 0.0f) {
                    build_rot_matrix(delta, b);
                    for (s32 i = 0; i < 4; ++i) {
                        rs.color[i] = delta[i];
                    }
                    const f32 scale = part->scale * t;
                    for (s32 i = 0; i < 4; ++i) {
                        rs.color[i] *= scale;
                    }
                    rs.vector[0] = point[0];
                    rs.vector[1] = point[1];
                    rs.vector[2] = point[2];
                    rs.vector[3] = saved_quad[1];
                    for (s32 i = 0; i < 4; ++i) {
                        rs.vector[i] -= rs.color[i];
                    }
                    transform3x4(rs.matrix, rs.vector, rs.vector);
                    for (s32 i = 0; i < 4; ++i) {
                        rs.vector[i] += rs.color[i];
                    }
                }

                instance->vector[0] = rs.vector[0];
                instance->vector[1] = rs.vector[1];
                instance->vector[2] = rs.vector[2];
                instance->vector[3] = rs.vector[3];
                instance->life = static_cast<s32>(clamped);
            }

            post_update(instance, source, instance->life, saved);
            instance->scale_x *= part->angle;
            instance->scale_y *= part->angle_scale;
            instance->scale_y += part->angle_offset;
            if (interpolate) {
                spawn_commit(owner, instance);
                instance->life = get_step() + instance->life;
            }
            continue;
        }

        // Live instance path (0x002E4CCC..0x002E50C4)
        const f32 life_f = static_cast<f32>(life);
        f32 a = part->speed_b * life_f + 0.5f * curve_b * life_f * life_f;
        if (a < 0.0f) {
            a = 0.0f;
        }
        f32 b = part->speed_a * life_f + 0.5f * curve_a * life_f * life_f;
        if (b < 0.0f) {
            b = 0.0f;
        }

        f32 t = a * 0.001f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (part->progress <= t) {
            part->progress = t;
        } else {
            t = part->progress;
        }

        const f32 p3[3] = {
            source->field_108 + part->offset[0],
            source->field_10c + part->offset[1],
            source->field_110 + part->offset[2],
        };
        const f32 p1[3] = {part->anchor[0], part->anchor[1], part->anchor[2]};
        const f32 p2[3] = {part->anchor[3], part->anchor[4], part->anchor[5]};
        f32 point[3];
        bezier3(p0, p1, p2, p3, t, point);

        rs.vector[0] = point[0];
        rs.vector[1] = point[1];
        rs.vector[2] = point[2];
        rs.vector[3] = 1.1f;

        if (b != 0.0f) {
            f32 quat[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            normalize3(quat);
            build_rot_matrix(quat, b);

            for (s32 i = 0; i < 4; ++i) {
                rs.color[i] = quat[i];
            }
            const f32 scale = part->scale * t;
            for (s32 i = 0; i < 4; ++i) {
                rs.color[i] *= scale;
            }

            rs.vector[0] = point[0];
            rs.vector[1] = point[1];
            rs.vector[2] = point[2];
            rs.vector[3] = 1.1f;
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] -= rs.color[i];
            }
            transform3x4(rs.matrix, rs.vector, rs.vector);
            for (s32 i = 0; i < 4; ++i) {
                rs.vector[i] += rs.color[i];
            }
        }

        instance->vector[0] = rs.vector[0];
        instance->vector[1] = rs.vector[1];
        instance->vector[2] = rs.vector[2];
        instance->vector[3] = rs.vector[3];

        post_update(instance, source, life, saved);
        instance->scale_x *= part->angle;
        instance->scale_y *= part->angle_scale;
        instance->scale_y += part->angle_offset;

        live_commit(owner, instance);
        instance->life = get_step() + life;
    }
}
