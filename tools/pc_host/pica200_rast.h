#ifndef SMT4_PC_HOST_PICA200_RAST_H
#define SMT4_PC_HOST_PICA200_RAST_H

// Standalone, zero-heap, bounds-checked software PICA200 triangle rasterizer
// for SMT4's native PC port (safe to #include directly inside host_main.cpp).

#include "pica200_vs.h"
#include "pica200_tev.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::pica {

struct VertexOut {
    Vec4 pos{}; // o[0] clip-space position
    Vec4 col{}; // o[1] RGBA color [0..1]
    Vec4 uv{};  // o[2] texture coordinates (u, v)
};

struct Texture2D {
    const uint32_t* bgra = nullptr; // 0xAARRGGBB
    int width = 0;
    int height = 0;
};

struct Framebuffer {
    uint32_t* bgra = nullptr; // width * height pixels (0xAARRGGBB)
    float*    depth = nullptr; // width * height floats (optional, may be null)
    int       width = 0;
    int       height = 0;
};

inline uint8_t clamp_to_u8(float v) {
    if (v <= 0.0f) return 0u;
    if (v >= 1.0f) return 255u;
    return static_cast<uint8_t>(v * 255.0f + 0.5f);
}

inline void clear_framebuffer(Framebuffer& fb, uint8_t r, uint8_t g, uint8_t b, float z = 1.0f) {
    if (!fb.bgra || fb.width <= 0 || fb.height <= 0) return;
    const uint32_t argb = (0xFFu << 24) |
                          (static_cast<uint32_t>(r) << 16) |
                          (static_cast<uint32_t>(g) << 8) |
                          static_cast<uint32_t>(b);
    const size_t n = static_cast<size_t>(fb.width) * static_cast<size_t>(fb.height);
    for (size_t i = 0; i < n; ++i) {
        fb.bgra[i] = argb;
    }
    if (fb.depth) {
        for (size_t i = 0; i < n; ++i) {
            fb.depth[i] = z;
        }
    }
}

inline Vec4 sample_nearest(const Texture2D& tex, float u, float v) {
    if (!tex.bgra || tex.width <= 0 || tex.height <= 0) {
        return { 1.0f, 1.0f, 1.0f, 1.0f };
    }
    int tx = static_cast<int>(std::floor(u * static_cast<float>(tex.width)));
    int ty = static_cast<int>(std::floor(v * static_cast<float>(tex.height)));
    if (tx < 0) tx = 0;
    if (tx >= tex.width) tx = tex.width - 1;
    if (ty < 0) ty = 0;
    if (ty >= tex.height) ty = tex.height - 1;
    const uint32_t px = tex.bgra[static_cast<size_t>(ty) * static_cast<size_t>(tex.width) + static_cast<size_t>(tx)];
    constexpr float kInv255 = 1.0f / 255.0f;
    return {
        static_cast<float>((px >> 16) & 0xFFu) * kInv255,
        static_cast<float>((px >> 8) & 0xFFu) * kInv255,
        static_cast<float>(px & 0xFFu) * kInv255,
        static_cast<float>((px >> 24) & 0xFFu) * kInv255,
    };
}

inline float edge_fn(float ax, float ay, float bx, float by, float px, float py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

// Rasterize one triangle from clip-space VertexOut (o[0], o[1], o[2]) into fb.
// Supports both CW and CCW winding via signed area handling.
// Returns the number of pixels shaded.
inline uint32_t rasterize_triangle(Framebuffer& fb,
                                   const VertexOut& v0,
                                   const VertexOut& v1,
                                   const VertexOut& v2,
                                   const Texture2D* tex = nullptr,
                                   bool alpha_blend = false) {
    if (!fb.bgra || fb.width <= 0 || fb.height <= 0) return 0u;
    if (std::fabs(v0.pos.w) < 1e-6f || std::fabs(v1.pos.w) < 1e-6f || std::fabs(v2.pos.w) < 1e-6f) {
        return 0u;
    }

    const float inv_w0 = 1.0f / v0.pos.w;
    const float inv_w1 = 1.0f / v1.pos.w;
    const float inv_w2 = 1.0f / v2.pos.w;

    // Perspective divide -> NDC [-1..1] -> viewport [0..width], [0..height] (Y flipped up->down).
    const float fw = static_cast<float>(fb.width);
    const float fh = static_cast<float>(fb.height);
    const float sx0 = (v0.pos.x * inv_w0 * 0.5f + 0.5f) * fw;
    const float sy0 = (0.5f - v0.pos.y * inv_w0 * 0.5f) * fh;
    const float sz0 = v0.pos.z * inv_w0 * 0.5f + 0.5f;

    const float sx1 = (v1.pos.x * inv_w1 * 0.5f + 0.5f) * fw;
    const float sy1 = (0.5f - v1.pos.y * inv_w1 * 0.5f) * fh;
    const float sz1 = v1.pos.z * inv_w1 * 0.5f + 0.5f;

    const float sx2 = (v2.pos.x * inv_w2 * 0.5f + 0.5f) * fw;
    const float sy2 = (0.5f - v2.pos.y * inv_w2 * 0.5f) * fh;
    const float sz2 = v2.pos.z * inv_w2 * 0.5f + 0.5f;

    const float area = edge_fn(sx0, sy0, sx1, sy1, sx2, sy2);
    if (std::fabs(area) < 1e-6f) return 0u;
    const float inv_area = 1.0f / area;

    // Tight clamped screen-space bounding box.
    const float fmin_x = sx0 < sx1 ? (sx0 < sx2 ? sx0 : sx2) : (sx1 < sx2 ? sx1 : sx2);
    const float fmax_x = sx0 > sx1 ? (sx0 > sx2 ? sx0 : sx2) : (sx1 > sx2 ? sx1 : sx2);
    const float fmin_y = sy0 < sy1 ? (sy0 < sy2 ? sy0 : sy2) : (sy1 < sy2 ? sy1 : sy2);
    const float fmax_y = sy0 > sy1 ? (sy0 > sy2 ? sy0 : sy2) : (sy1 > sy2 ? sy1 : sy2);

    int min_x = static_cast<int>(std::floor(fmin_x));
    int max_x = static_cast<int>(std::ceil(fmax_x));
    int min_y = static_cast<int>(std::floor(fmin_y));
    int max_y = static_cast<int>(std::ceil(fmax_y));
    if (min_x < 0) min_x = 0;
    if (min_y < 0) min_y = 0;
    if (max_x >= fb.width) max_x = fb.width - 1;
    if (max_y >= fb.height) max_y = fb.height - 1;

    uint32_t shaded = 0u;
    for (int y = min_y; y <= max_y; ++y) {
        const float py = static_cast<float>(y) + 0.5f;
        for (int x = min_x; x <= max_x; ++x) {
            const float px = static_cast<float>(x) + 0.5f;
            const float b0 = edge_fn(sx1, sy1, sx2, sy2, px, py) * inv_area;
            const float b1 = edge_fn(sx2, sy2, sx0, sy0, px, py) * inv_area;
            const float b2 = edge_fn(sx0, sy0, sx1, sy1, px, py) * inv_area;
            if (b0 < 0.0f || b1 < 0.0f || b2 < 0.0f) continue;

            const float z = b0 * sz0 + b1 * sz1 + b2 * sz2;
            const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(fb.width) + static_cast<size_t>(x);
            if (!alpha_blend && fb.depth && (z < 0.0f || z > 1.0f || z >= fb.depth[idx])) continue;

            // Perspective-correct interpolation factor.
            const float iw = b0 * inv_w0 + b1 * inv_w1 + b2 * inv_w2;
            const float w = (iw != 0.0f) ? (1.0f / iw) : 1.0f;
            const float p0 = b0 * inv_w0 * w;
            const float p1 = b1 * inv_w1 * w;
            const float p2 = b2 * inv_w2 * w;

            Vec4 col = {
                p0 * v0.col.x + p1 * v1.col.x + p2 * v2.col.x,
                p0 * v0.col.y + p1 * v1.col.y + p2 * v2.col.y,
                p0 * v0.col.z + p1 * v1.col.z + p2 * v2.col.z,
                p0 * v0.col.w + p1 * v1.col.w + p2 * v2.col.w,
            };
            if (tex && tex->bgra) {
                const float u = p0 * v0.uv.x + p1 * v1.uv.x + p2 * v2.uv.x;
                const float v = p0 * v0.uv.y + p1 * v1.uv.y + p2 * v2.uv.y;
                const Vec4 t = sample_nearest(*tex, u, v);
                col.x *= t.x;
                col.y *= t.y;
                col.z *= t.z;
                col.w *= t.w;
            }
            if (alpha_blend) {
                const float a = (col.w < 0.0f) ? 0.0f : (col.w > 1.0f ? 1.0f : col.w);
                if (a <= 0.001f) continue;
                const float ia = 1.0f - a;
                const uint32_t dst = fb.bgra[idx];
                constexpr float kInv255 = 1.0f / 255.0f;
                const float dr = static_cast<float>((dst >> 16) & 0xFFu) * kInv255;
                const float dg = static_cast<float>((dst >> 8) & 0xFFu) * kInv255;
                const float db = static_cast<float>(dst & 0xFFu) * kInv255;
                col.x = col.x * a + dr * ia;
                col.y = col.y * a + dg * ia;
                col.z = col.z * a + db * ia;
                col.w = 1.0f;
            } else if (fb.depth) {
                fb.depth[idx] = z;
            }
            fb.bgra[idx] = (static_cast<uint32_t>(clamp_to_u8(col.w)) << 24) |
                           (static_cast<uint32_t>(clamp_to_u8(col.x)) << 16) |
                           (static_cast<uint32_t>(clamp_to_u8(col.y)) << 8) |
                           static_cast<uint32_t>(clamp_to_u8(col.z));
            ++shaded;
        }
    }
    return shaded;
}

enum class WrapMode : uint8_t {
    Clamp  = 0,
    Repeat = 1,
};

inline Vec4 sample_wrapped(const Texture2D& tex, float u, float v, WrapMode wrap = WrapMode::Clamp) {
    if (!tex.bgra || tex.width <= 0 || tex.height <= 0) {
        return { 1.0f, 1.0f, 1.0f, 1.0f };
    }
    if (wrap == WrapMode::Repeat) {
        u = u - std::floor(u);
        v = v - std::floor(v);
    }
    return sample_nearest(tex, u, v);
}

// Rasterize one triangle with full PICA200 6-stage TEV fragment combiner + AlphaFunc discard.
// Preserves z-buffer test/write (alpha-discarded fragments leave BOTH color and depth untouched),
// optional back-face culling (cull_back_cw), and optional alpha blending.
inline uint32_t rasterize_triangle_tev(Framebuffer& fb,
                                       const VertexOut& v0,
                                       const VertexOut& v1,
                                       const VertexOut& v2,
                                       const Texture2D* tex,
                                       const tev::TevPipeline& tev_pipe,
                                       WrapMode wrap = WrapMode::Clamp,
                                       bool alpha_blend = false,
                                       bool cull_back_cw = false) {
    if (!fb.bgra || fb.width <= 0 || fb.height <= 0) return 0u;
    if (std::fabs(v0.pos.w) < 1e-6f || std::fabs(v1.pos.w) < 1e-6f || std::fabs(v2.pos.w) < 1e-6f) {
        return 0u;
    }

    const float inv_w0 = 1.0f / v0.pos.w;
    const float inv_w1 = 1.0f / v1.pos.w;
    const float inv_w2 = 1.0f / v2.pos.w;

    const float fw = static_cast<float>(fb.width);
    const float fh = static_cast<float>(fb.height);
    const float sx0 = (v0.pos.x * inv_w0 * 0.5f + 0.5f) * fw;
    const float sy0 = (0.5f - v0.pos.y * inv_w0 * 0.5f) * fh;
    const float sz0 = v0.pos.z * inv_w0 * 0.5f + 0.5f;

    const float sx1 = (v1.pos.x * inv_w1 * 0.5f + 0.5f) * fw;
    const float sy1 = (0.5f - v1.pos.y * inv_w1 * 0.5f) * fh;
    const float sz1 = v1.pos.z * inv_w1 * 0.5f + 0.5f;

    const float sx2 = (v2.pos.x * inv_w2 * 0.5f + 0.5f) * fw;
    const float sy2 = (0.5f - v2.pos.y * inv_w2 * 0.5f) * fh;
    const float sz2 = v2.pos.z * inv_w2 * 0.5f + 0.5f;

    const float area = edge_fn(sx0, sy0, sx1, sy1, sx2, sy2);
    if (std::fabs(area) < 1e-6f) return 0u;
    if (cull_back_cw && area > 0.0f) return 0u;
    const float inv_area = 1.0f / area;

    const float fmin_x = sx0 < sx1 ? (sx0 < sx2 ? sx0 : sx2) : (sx1 < sx2 ? sx1 : sx2);
    const float fmax_x = sx0 > sx1 ? (sx0 > sx2 ? sx0 : sx2) : (sx1 > sx2 ? sx1 : sx2);
    const float fmin_y = sy0 < sy1 ? (sy0 < sy2 ? sy0 : sy2) : (sy1 < sy2 ? sy1 : sy2);
    const float fmax_y = sy0 > sy1 ? (sy0 > sy2 ? sy0 : sy2) : (sy1 > sy2 ? sy1 : sy2);

    int min_x = static_cast<int>(std::floor(fmin_x));
    int max_x = static_cast<int>(std::ceil(fmax_x));
    int min_y = static_cast<int>(std::floor(fmin_y));
    int max_y = static_cast<int>(std::ceil(fmax_y));
    if (min_x < 0) min_x = 0;
    if (min_y < 0) min_y = 0;
    if (max_x >= fb.width) max_x = fb.width - 1;
    if (max_y >= fb.height) max_y = fb.height - 1;

    uint32_t shaded = 0u;
    for (int y = min_y; y <= max_y; ++y) {
        const float py = static_cast<float>(y) + 0.5f;
        for (int x = min_x; x <= max_x; ++x) {
            const float px = static_cast<float>(x) + 0.5f;
            const float b0 = edge_fn(sx1, sy1, sx2, sy2, px, py) * inv_area;
            const float b1 = edge_fn(sx2, sy2, sx0, sy0, px, py) * inv_area;
            const float b2 = edge_fn(sx0, sy0, sx1, sy1, px, py) * inv_area;
            if (b0 < 0.0f || b1 < 0.0f || b2 < 0.0f) continue;

            const float z = b0 * sz0 + b1 * sz1 + b2 * sz2;
            const size_t idx = static_cast<size_t>(y) * static_cast<size_t>(fb.width) + static_cast<size_t>(x);
            if (!alpha_blend && fb.depth && (z < 0.0f || z > 1.0f || z >= fb.depth[idx])) continue;

            const float iw = b0 * inv_w0 + b1 * inv_w1 + b2 * inv_w2;
            const float w = (iw != 0.0f) ? (1.0f / iw) : 1.0f;
            const float p0 = b0 * inv_w0 * w;
            const float p1 = b1 * inv_w1 * w;
            const float p2 = b2 * inv_w2 * w;

            const tev::Color4f prim = {
                p0 * v0.col.x + p1 * v1.col.x + p2 * v2.col.x,
                p0 * v0.col.y + p1 * v1.col.y + p2 * v2.col.y,
                p0 * v0.col.z + p1 * v1.col.z + p2 * v2.col.z,
                p0 * v0.col.w + p1 * v1.col.w + p2 * v2.col.w,
            };
            tev::Color4f tex0 = { 1.0f, 1.0f, 1.0f, 1.0f };
            if (tex && tex->bgra) {
                const float u = p0 * v0.uv.x + p1 * v1.uv.x + p2 * v2.uv.x;
                const float v = p0 * v0.uv.y + p1 * v1.uv.y + p2 * v2.uv.y;
                const Vec4 t = sample_wrapped(*tex, u, v, wrap);
                tex0 = { t.x, t.y, t.z, t.w };
            }

            uint32_t argb = 0u;
            if (!tev::evaluate_tev(tev_pipe, prim, tex0, argb)) {
                continue; // discarded by AlphaFunc; color + depth untouched
            }

            if (alpha_blend) {
                const tev::Color4f sc = tev::from_argb(argb);
                const float a = tev::clamp01(sc.a);
                if (a <= 0.001f) continue;
                const float ia = 1.0f - a;
                const tev::Color4f dc = tev::from_argb(fb.bgra[idx]);
                const tev::Color4f blended = {
                    sc.r * a + dc.r * ia,
                    sc.g * a + dc.g * ia,
                    sc.b * a + dc.b * ia,
                    1.0f,
                };
                argb = tev::to_argb(blended);
            } else if (fb.depth) {
                fb.depth[idx] = z;
            }
            fb.bgra[idx] = argb;
            ++shaded;
        }
    }
    return shaded;
}

} // namespace smt4::pica

#endif // SMT4_PC_HOST_PICA200_RAST_H
