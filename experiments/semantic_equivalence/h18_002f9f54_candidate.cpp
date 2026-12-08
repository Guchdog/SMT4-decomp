#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using f32 = float;

struct SplineSource {
    u8 pad_00[0x30];
    u8* base;
};
static_assert(offsetof(SplineSource, base) == 0x30);

struct SplineDescriptor {
    SplineSource* source;
    u8 pad_04[0x06];
    u16 point_count;
    u8 pad_0c[0x4C];
    u32 flags_58;
};
static_assert(offsetof(SplineDescriptor, source) == 0x00);
static_assert(offsetof(SplineDescriptor, point_count) == 0x0A);
static_assert(offsetof(SplineDescriptor, flags_58) == 0x58);

struct SplineState {
    f32 vector[4];
    SplineDescriptor* input;
    SplineDescriptor* output;
    u16* counters;
};
static_assert(offsetof(SplineState, vector) == 0x00);
static_assert(offsetof(SplineState, input) == 0x10);
static_assert(offsetof(SplineState, output) == 0x14);
static_assert(offsetof(SplineState, counters) == 0x18);
static_assert(sizeof(SplineState) == 0x1C);

struct SplineVertex {
    f32 position[3];
    f32 tangent[3];
    f32 normal[3];
};
static_assert(offsetof(SplineVertex, position) == 0x00);
static_assert(offsetof(SplineVertex, tangent) == 0x0C);
static_assert(offsetof(SplineVertex, normal) == 0x18);
static_assert(sizeof(SplineVertex) == 0x24);

struct UiPartRenderState {
    u8 pad_000[0x100];
    f32 vector[4];
    f32 color[4];
    f32 scratch[4];
    u8 pad_130[0x10];
    f32 matrix[16];
    f32 saved[4];
};
static_assert(offsetof(UiPartRenderState, vector) == 0x100);
static_assert(offsetof(UiPartRenderState, color) == 0x110);
static_assert(offsetof(UiPartRenderState, scratch) == 0x120);
static_assert(offsetof(UiPartRenderState, matrix) == 0x140);
static_assert(offsetof(UiPartRenderState, saved) == 0x180);
static_assert(sizeof(UiPartRenderState) == 0x190);

constexpr u32 kUiPartRenderStateAddr = 0x004EA81Cu;
constexpr u32 kTrailScratchAAddr = 0x00472530u;
constexpr u32 kTrailScratchBAddr = 0x00472550u;

// Literal-pool constants matching 0x002F9F54.
constexpr f32 kHalfPi = 1.5707963705062866f;           // 0x3FC90FDB
constexpr f32 kScale13 = 1.2999999523162842f;          // 0x3FA66666
constexpr f32 kScale17 = 1.7000000476837158f;          // 0x3FD9999A
constexpr f32 kScale20 = 2.0f;                         // 0x40000000
constexpr f32 kColorScale = 0.8500000238418579f;       // 0x3F59999A
constexpr f32 kWeightTwoThirds = 0.6666666269302368f;  // 0x3F2AAAAA
constexpr f32 kWeightOneThird = 0.3333333432674408f;   // 0x3EAAAAAB
constexpr f32 kWeightTwoThirdsB = 0.6666666865348816f; // 0x3F2AAAAB
constexpr f32 kWeightOneThirdB = 0.3333333134651184f;  // 0x3EAAAAAA

inline UiPartRenderState& render_state() {
    return *reinterpret_cast<UiPartRenderState*>(kUiPartRenderStateAddr);
}

inline f32* trail_scratch_a() {
    return reinterpret_cast<f32*>(kTrailScratchAAddr);
}

inline f32* trail_scratch_b() {
    return reinterpret_cast<f32*>(kTrailScratchBAddr);
}

inline f32 arm_sqrtf(f32 x) {
    f32 out;
    asm("vsqrt.f32 %0, %1" : "=t"(out) : "t"(x));
    return out;
}

inline void copy3(f32* dst, const f32* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

inline void copy4(f32* dst, const f32* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

inline void add4(f32* dst, const f32* src) {
    dst[0] += src[0];
    dst[1] += src[1];
    dst[2] += src[2];
    dst[3] += src[3];
}

inline void sub4(f32* dst, const f32* src) {
    dst[0] -= src[0];
    dst[1] -= src[1];
    dst[2] -= src[2];
    dst[3] -= src[3];
}

inline void scale4(f32* dst, f32 scale) {
    dst[0] *= scale;
    dst[1] *= scale;
    dst[2] *= scale;
    dst[3] *= scale;
}

inline void normalize3(f32* v) {
    const f32 len = arm_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len > 0.0f) {
        v[0] /= len;
        v[1] /= len;
        v[2] /= len;
    }
}

inline void transform_row(const f32* m, const f32* in, f32* out) {
    const f32 v0 = in[0];
    const f32 v1 = in[1];
    const f32 v2 = in[2];
    out[0] = v0 * m[0] + v1 * m[4] + v2 * m[8];
    out[1] = v0 * m[1] + v1 * m[5] + v2 * m[9];
    out[2] = v0 * m[2] + v1 * m[6] + v2 * m[10];
    out[3] = v0 * m[3] + v1 * m[7] + v2 * m[11];
}

inline const f32* vertex_f32_const(const u8* v, u32 off) {
    return reinterpret_cast<const f32*>(v + off);
}

inline f32* vertex_f32(u8* v, u32 off) {
    return reinterpret_cast<f32*>(v + off);
}

inline void emit_cross_section_limb(
    UiPartRenderState& g,
    f32* scratch_b,
    const f32* first_axis,
    f32 first_w,
    f32 scale,
    bool negate,
    f32 w_vec,
    f32 w_col,
    u8* out_slot
) {
    copy3(g.vector, first_axis);
    g.vector[3] = first_w;
    scale4(g.vector, scale);
    if (negate) {
        g.vector[0] = -g.vector[0];
        g.vector[1] = -g.vector[1];
        g.vector[2] = -g.vector[2];
    }
    for (u32 i = 0; i < 4; ++i) {
        g.vector[i] = g.vector[i] * w_vec + g.color[i] * w_col;
    }
    add4(g.vector, g.scratch);
    copy4(scratch_b, g.vector);
    copy3(reinterpret_cast<f32*>(out_slot), g.vector);
}

} // namespace

extern "C" void ui_func_0030f418(f32 angle);

extern "C" void h18_002f9f54_candidate(void* state, u32 count, const f32* pts, f32 t) {
    SplineState* const spline = static_cast<SplineState*>(state);
    const u32 row = count;
    const f32 saved_time = t;

    SplineDescriptor* const input = spline->input;
    u8* const input_base = input->source->base;
    const u16 input_count = input->point_count;
    input->flags_58 |= 1u;

    const u32 input_step = 12u * static_cast<u32>(input_count);
    u8* vertex_row = input_base + input_step * row;
    if (input_count > 3u) {
        u8* dst = vertex_row + input_step - 0x18u;
        const u8* src = vertex_row + input_step - 0x3Cu;
        for (u32 i = 3u; i < input_count; i += 3u) {
            copy3(reinterpret_cast<f32*>(dst), reinterpret_cast<const f32*>(src));
            dst -= sizeof(SplineVertex);
            src -= sizeof(SplineVertex);
        }
    }

    copy3(vertex_f32(vertex_row, 0x0Cu), pts);

    const u32 sample_limit =
        (((static_cast<u32>(input_count) * 0xAAABu) >> 17) - 1u) & 0xFFFFu;
    u16* const counter = spline->counters + row;
    u32 sample_count = *counter;
    if (sample_count <= sample_limit) {
        sample_count = (sample_count + 1u) & 0xFFFFu;
        *counter = static_cast<u16>(sample_count);
    }

    UiPartRenderState& g = render_state();
    f32* const scratch_a = trail_scratch_a();
    f32* const scratch_b = trail_scratch_b();

    f32 s16 = 0.0f;
    f32 s17 = 0.0f;
    f32 s20 = 0.0f;
    f32 first_w = 1.0f;
    f32 dir_w = 1.0f;
    f32 angle = 0.0f;
    f32 direction[3] = {0.0f, 0.0f, 0.0f};
    f32 transformed[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 first_axis[3] = {0.0f, 0.0f, 0.0f};
    u32 index = 0u;

    if (sample_count > 1u) {
        const u16 loop_bound = static_cast<u16>(sample_count - 1u);

        copy4(g.vector, scratch_a);
        copy4(g.saved, g.vector);

        const f32 count_f = static_cast<f32>(sample_count);
        const f32 limit_f = static_cast<f32>(sample_limit);
        s16 = count_f / limit_f;
        s20 = saved_time * s16;
        copy4(g.color, spline->vector);
        s17 = s16 / count_f;

        angle = (g.vector[0] * g.color[0] +
                 g.vector[1] * g.color[1] +
                 g.vector[2] * g.color[2]) * kHalfPi;

        for (;;) {
            copy3(scratch_b, vertex_f32_const(vertex_row, 0x0Cu));
            copy4(g.scratch, scratch_b);

            const u8* const next = vertex_row + sizeof(SplineVertex);
            copy3(g.vector, vertex_f32_const(next, 0x0Cu));
            g.vector[3] = scratch_b[3];

            sub4(g.vector, g.scratch);
            normalize3(g.vector);

            if (index == 0u) {
                copy3(direction, g.vector);
                dir_w = g.vector[3];
            }

            ui_func_0030f418(angle);

            copy4(g.vector, g.saved);
            const f32 sample_scale = (index == 0u) ? s20 : (saved_time * s16);
            s16 -= s17;

            transform_row(g.matrix, g.vector, transformed);
            copy4(g.vector, transformed);

            if (index == 0u) {
                first_w = transformed[3];
                copy3(first_axis, transformed);
            }

            scale4(g.vector, sample_scale);
            add4(g.scratch, g.vector);
            copy3(vertex_f32(vertex_row, 0x00u), g.scratch);

            sub4(g.scratch, g.vector);
            sub4(g.scratch, g.vector);
            copy3(vertex_f32(vertex_row, 0x18u), g.scratch);
            copy4(scratch_b, g.scratch);

            vertex_row += sizeof(SplineVertex);
            ++index;
            if (index >= loop_bound) {
                break;
            }
        }
    }

    {
        f32 tangent[3];
        copy3(tangent, vertex_f32_const(vertex_row, 0x0Cu));
        copy3(vertex_f32(vertex_row, 0x00u), tangent);
        copy3(vertex_f32(vertex_row, 0x18u), tangent);

        const s32 remaining = static_cast<s32>(sample_limit - index);
        if (remaining > 0) {
            u32 fill = static_cast<u32>(remaining) & 0xFFFFu;
            do {
                const f32* src_v = reinterpret_cast<const f32*>(vertex_row);
                f32* dst_v = reinterpret_cast<f32*>(vertex_row + sizeof(SplineVertex));
                for (u32 w = 0; w < 9u; ++w) {
                    dst_v[w] = src_v[w];
                }
                vertex_row += sizeof(SplineVertex);
                fill = (fill - 1u) & 0xFFFFu;
            } while (fill != 0u);
        }
    }

    SplineDescriptor* const output = spline->output;
    const u16 output_count = output->point_count;
    u8* const output_base = output->source->base;
    output->flags_58 |= 1u;

    const u32 output_step = 12u * static_cast<u32>(output_count);
    u8* const output_row = output_base + output_step * row;
    const u8* const first_vertex = input_base + input_step * row;

    copy3(vertex_f32(output_row, 0x00u), vertex_f32_const(first_vertex, 0x0Cu));
    copy3(vertex_f32(output_row, 0x0Cu), vertex_f32_const(first_vertex, 0x00u));
    copy3(vertex_f32(output_row, 0x54u), vertex_f32_const(first_vertex, 0x18u));

    copy3(g.color, direction);
    g.color[3] = dir_w;
    g.color[0] = -g.color[0];
    g.color[1] = -g.color[1];
    g.color[2] = -g.color[2];
    scale4(g.color, kScale20 * s20);

    copy3(g.scratch, vertex_f32_const(first_vertex, 0x0Cu));
    g.scratch[3] = scratch_b[3];

    const f32 scale13 = s20 * kScale13;
    const f32 scale17 = s20 * kScale17;

    emit_cross_section_limb(
        g, scratch_b, first_axis, first_w, scale13, false,
        kWeightTwoThirds, kWeightOneThird, output_row + 0x18u);
    emit_cross_section_limb(
        g, scratch_b, first_axis, first_w, scale17, false,
        kWeightOneThirdB, kWeightTwoThirdsB, output_row + 0x24u);
    emit_cross_section_limb(
        g, scratch_b, first_axis, first_w, scale13, true,
        kWeightTwoThirds, kWeightOneThird, output_row + 0x48u);
    emit_cross_section_limb(
        g, scratch_b, first_axis, first_w, scale17, true,
        kWeightOneThirdB, kWeightTwoThirdsB, output_row + 0x3Cu);

    scale4(g.color, kColorScale);
    add4(g.color, g.scratch);
    copy4(scratch_b, g.color);
    copy3(vertex_f32(output_row, 0x30u), g.color);
}
