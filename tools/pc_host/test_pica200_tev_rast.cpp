// Host unit test for textured + PICA200 TEV triangle rasterization
// (tools/pc_host/pica200_rast.h::rasterize_triangle_tev).
#include <cstdio>
#include <cstdint>

#include "pica200_rast.h"

using namespace smt4::pica;

static bool near_u8(uint8_t a, uint8_t b, int tol = 1) {
    const int d = static_cast<int>(a) - static_cast<int>(b);
    return (d >= -tol) && (d <= tol);
}

int main() {
    static constexpr int W = 16, H = 16;
    static uint32_t color[W * H]{};
    static float    depth[W * H]{};
    Framebuffer fb{ color, depth, W, H };
    clear_framebuffer(fb, 10, 20, 30, 1.0f);
    const uint32_t sentinel = color[0];

    // 2x2 procedural RGBA8 texture:
    //   top-left (opaque red-ish)     | top-right (transparent, alpha=0 -> discard!)
    //   bottom-left (opaque blue-ish) | bottom-right (opaque green-ish)
    static const uint32_t kTexPx[4] = {
        0xFFCC6633u, 0x00FFFFFFu,
        0xFF3366CCu, 0xFF33CC66u,
    };
    const Texture2D tex{ kTexPx, 2, 2 };

    // 2-stage TEV: Stage 0 = Texture0 * PrimaryColor, Stage 1 = Fog lerp (0.5 -> (0.2, 0.1, 0.3)).
    tev::TevPipeline pipe{};
    pipe.stage_count = 2u;
    pipe.stages[0].src_rgb[0] = tev::TevSource::Texture0;
    pipe.stages[0].src_rgb[1] = tev::TevSource::PrimaryColor;
    pipe.stages[0].combine_rgb = tev::TevCombine::Modulate;
    pipe.stages[0].src_a[0] = tev::TevSource::Texture0;
    pipe.stages[0].src_a[1] = tev::TevSource::PrimaryColor;
    pipe.stages[0].combine_a = tev::TevCombine::Modulate;

    pipe.stages[1].src_rgb[0] = tev::TevSource::Previous;
    pipe.stages[1].src_rgb[1] = tev::TevSource::Constant;
    pipe.stages[1].src_rgb[2] = tev::TevSource::Constant;
    pipe.stages[1].op_rgb[2]  = tev::TevRgbOp::Alpha;
    pipe.stages[1].combine_rgb = tev::TevCombine::Interpolate;
    pipe.stages[1].const_color = { 0.2f, 0.1f, 0.3f, 0.5f };
    pipe.stages[1].src_a[0] = tev::TevSource::Previous;
    pipe.stages[1].combine_a = tev::TevCombine::Replace;

    pipe.alpha_test_enable = true;
    pipe.alpha_func = tev::AlphaFunc::Greater;
    pipe.alpha_ref = 16u;

    // Full-screen quad (2 triangles) with white primary color so tex0 passes straight into fog.
    const VertexOut v0{ { -1.0f,  1.0f, 0.0f, 1.0f }, { 1, 1, 1, 1 }, { 0.0f, 0.0f, 0, 0 } };
    const VertexOut v1{ {  1.0f,  1.0f, 0.0f, 1.0f }, { 1, 1, 1, 1 }, { 1.0f, 0.0f, 0, 0 } };
    const VertexOut v2{ {  1.0f, -1.0f, 0.0f, 1.0f }, { 1, 1, 1, 1 }, { 1.0f, 1.0f, 0, 0 } };
    const VertexOut v3{ { -1.0f, -1.0f, 0.0f, 1.0f }, { 1, 1, 1, 1 }, { 0.0f, 1.0f, 0, 0 } };

    const uint32_t px0 = rasterize_triangle_tev(fb, v0, v1, v2, &tex, pipe, WrapMode::Clamp, false, false);
    const uint32_t px1 = rasterize_triangle_tev(fb, v0, v2, v3, &tex, pipe, WrapMode::Clamp, false, false);
    const uint32_t shaded = px0 + px1;

    // Top-left (2, 2): tex=(0.8, 0.4, 0.2, 1.0) lerp 0.5 toward (0.2, 0.1, 0.3) -> (0.5, 0.25, 0.25) = (128, 64, 64)
    const uint32_t tl = color[2 * W + 2];
    const uint8_t tr = static_cast<uint8_t>((tl >> 16) & 0xFFu);
    const uint8_t tg = static_cast<uint8_t>((tl >> 8) & 0xFFu);
    const uint8_t tb = static_cast<uint8_t>(tl & 0xFFu);
    if (!near_u8(tr, 128) || !near_u8(tg, 64) || !near_u8(tb, 64)) {
        std::printf("FAIL: top-left pixel mismatch (%u,%u,%u)\n", tr, tg, tb);
        return 1;
    }

    // Negative control: top-right (13, 2) sampled transparent texel (alpha=0) -> color AND depth untouched!
    if (color[2 * W + 13] != sentinel || depth[2 * W + 13] != 1.0f) {
        std::printf("FAIL: alpha-discarded pixel modified color/depth\n");
        return 1;
    }

    std::printf("PASS: pica200_tev_rast shaded=%u tl=(%u,%u,%u) alpha_discard_untouched=OK\n",
                shaded, tr, tg, tb);
    return 0;
}
