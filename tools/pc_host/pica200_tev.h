#pragma once
// Zero-heap, pure C++17 PICA200 6-stage Fragment / TEV combiner + alpha test.

#include <cstdint>

namespace smt4::pica::tev {

enum class TevSource : uint8_t {
    PrimaryColor = 0,
    Texture0     = 1,
    Constant     = 2,
    Previous     = 3,
};

enum class TevRgbOp : uint8_t {
    Color    = 0,
    OneMinus = 1,
    Alpha    = 2,
};

enum class TevAlphaOp : uint8_t {
    Alpha    = 0,
    OneMinus = 1,
};

enum class TevCombine : uint8_t {
    Replace     = 0,
    Modulate    = 1,
    Add         = 2,
    AddSigned   = 3,
    Interpolate = 4,
    Subtract    = 5,
};

enum class AlphaFunc : uint8_t {
    Never    = 0,
    Always   = 1,
    Equal    = 2,
    NotEqual = 3,
    Less     = 4,
    LEqual   = 5,
    Greater  = 6,
    GEqual   = 7,
};

struct Color4f {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;
};

struct TevStage {
    TevSource  src_rgb[3]{ TevSource::Previous, TevSource::Previous, TevSource::Previous };
    TevSource  src_a[3]{ TevSource::Previous, TevSource::Previous, TevSource::Previous };
    TevRgbOp   op_rgb[3]{ TevRgbOp::Color, TevRgbOp::Color, TevRgbOp::Color };
    TevAlphaOp op_a[3]{ TevAlphaOp::Alpha, TevAlphaOp::Alpha, TevAlphaOp::Alpha };
    TevCombine combine_rgb = TevCombine::Replace;
    TevCombine combine_a   = TevCombine::Replace;
    Color4f    const_color{ 1.0f, 1.0f, 1.0f, 1.0f };
    float      scale_rgb = 1.0f;
    float      scale_a   = 1.0f;
};

struct TevPipeline {
    uint32_t  stage_count = 0;
    TevStage  stages[6]{};
    bool      alpha_test_enable = false;
    AlphaFunc alpha_func = AlphaFunc::Always;
    uint8_t   alpha_ref = 0;
};

inline float clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

inline uint8_t to_u8(float v) {
    return static_cast<uint8_t>(clamp01(v) * 255.0f + 0.5f);
}

inline Color4f from_argb(uint32_t argb) {
    constexpr float kInv = 1.0f / 255.0f;
    return {
        static_cast<float>((argb >> 16) & 0xFFu) * kInv,
        static_cast<float>((argb >> 8) & 0xFFu) * kInv,
        static_cast<float>(argb & 0xFFu) * kInv,
        static_cast<float>((argb >> 24) & 0xFFu) * kInv,
    };
}

inline uint32_t to_argb(const Color4f& c) {
    return (static_cast<uint32_t>(to_u8(c.a)) << 24) |
           (static_cast<uint32_t>(to_u8(c.r)) << 16) |
           (static_cast<uint32_t>(to_u8(c.g)) << 8) |
           static_cast<uint32_t>(to_u8(c.b));
}

inline Color4f fetch_src(TevSource src, const Color4f& prim, const Color4f& tex0,
                         const Color4f& cnst, const Color4f& prev) {
    switch (src) {
        case TevSource::PrimaryColor: return prim;
        case TevSource::Texture0:     return tex0;
        case TevSource::Constant:     return cnst;
        case TevSource::Previous:     return prev;
    }
    return prev;
}

inline Color4f apply_rgb_op(const Color4f& c, TevRgbOp op) {
    switch (op) {
        case TevRgbOp::Color:    return { c.r, c.g, c.b, c.a };
        case TevRgbOp::OneMinus: return { 1.0f - c.r, 1.0f - c.g, 1.0f - c.b, c.a };
        case TevRgbOp::Alpha:    return { c.a, c.a, c.a, c.a };
    }
    return c;
}

inline float apply_a_op(const Color4f& c, TevAlphaOp op) {
    return (op == TevAlphaOp::OneMinus) ? (1.0f - c.a) : c.a;
}

inline float combine_scalar(TevCombine mode, float a, float b, float c) {
    switch (mode) {
        case TevCombine::Replace:     return a;
        case TevCombine::Modulate:    return a * b;
        case TevCombine::Add:         return a + b;
        case TevCombine::AddSigned:   return a + b - 0.5f;
        case TevCombine::Interpolate: return a * c + b * (1.0f - c);
        case TevCombine::Subtract:    return a - b;
    }
    return a;
}

inline bool alpha_test_pass(AlphaFunc fn, uint8_t val, uint8_t ref) {
    switch (fn) {
        case AlphaFunc::Never:    return false;
        case AlphaFunc::Always:   return true;
        case AlphaFunc::Equal:    return val == ref;
        case AlphaFunc::NotEqual: return val != ref;
        case AlphaFunc::Less:     return val < ref;
        case AlphaFunc::LEqual:   return val <= ref;
        case AlphaFunc::Greater:  return val > ref;
        case AlphaFunc::GEqual:   return val >= ref;
    }
    return true;
}

// Evaluates up to 6 PICA200 TEV stages + optional alpha test.
// Returns false if discarded by alpha test.
inline bool evaluate_tev(const TevPipeline& pipe, const Color4f& primary,
                         const Color4f& tex0, uint32_t& out_argb) {
    Color4f prev = primary;
    const uint32_t n = (pipe.stage_count > 6u) ? 6u : pipe.stage_count;
    for (uint32_t i = 0; i < n; ++i) {
        const TevStage& st = pipe.stages[i];
        const Color4f r0 = apply_rgb_op(fetch_src(st.src_rgb[0], primary, tex0, st.const_color, prev), st.op_rgb[0]);
        const Color4f r1 = apply_rgb_op(fetch_src(st.src_rgb[1], primary, tex0, st.const_color, prev), st.op_rgb[1]);
        const Color4f r2 = apply_rgb_op(fetch_src(st.src_rgb[2], primary, tex0, st.const_color, prev), st.op_rgb[2]);
        const float a0 = apply_a_op(fetch_src(st.src_a[0], primary, tex0, st.const_color, prev), st.op_a[0]);
        const float a1 = apply_a_op(fetch_src(st.src_a[1], primary, tex0, st.const_color, prev), st.op_a[1]);
        const float a2 = apply_a_op(fetch_src(st.src_a[2], primary, tex0, st.const_color, prev), st.op_a[2]);

        Color4f next{};
        next.r = clamp01(combine_scalar(st.combine_rgb, r0.r, r1.r, r2.r) * st.scale_rgb);
        next.g = clamp01(combine_scalar(st.combine_rgb, r0.g, r1.g, r2.g) * st.scale_rgb);
        next.b = clamp01(combine_scalar(st.combine_rgb, r0.b, r1.b, r2.b) * st.scale_rgb);
        next.a = clamp01(combine_scalar(st.combine_a, a0, a1, a2) * st.scale_a);
        prev = next;
    }

    if (pipe.alpha_test_enable && !alpha_test_pass(pipe.alpha_func, to_u8(prev.a), pipe.alpha_ref)) {
        return false;
    }
    out_argb = to_argb(prev);
    return true;
}

} // namespace smt4::pica::tev
