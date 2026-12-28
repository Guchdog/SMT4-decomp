// Host unit test for zero-heap PICA200 6-stage TEV combiner (tools/pc_host/pica200_tev.h).
#include <cmath>
#include <cstdio>
#include <cstdint>

#include "pica200_tev.h"

using namespace smt4::pica::tev;

static bool near_u8(uint8_t a, uint8_t b, int tol = 1) {
    const int d = static_cast<int>(a) - static_cast<int>(b);
    return (d >= -tol) && (d <= tol);
}

int main() {
    // 2-stage SMT4-style combiner:
    //   Stage 0: Modulate(Texture0, PrimaryColor)
    //   Stage 1: Interpolate(Previous, FogColor, 0.5)
    TevPipeline pipe{};
    pipe.stage_count = 2u;

    pipe.stages[0].src_rgb[0] = TevSource::Texture0;
    pipe.stages[0].src_rgb[1] = TevSource::PrimaryColor;
    pipe.stages[0].combine_rgb = TevCombine::Modulate;
    pipe.stages[0].src_a[0] = TevSource::Texture0;
    pipe.stages[0].src_a[1] = TevSource::PrimaryColor;
    pipe.stages[0].combine_a = TevCombine::Modulate;

    pipe.stages[1].src_rgb[0] = TevSource::Previous;
    pipe.stages[1].src_rgb[1] = TevSource::Constant;
    pipe.stages[1].src_rgb[2] = TevSource::Constant;
    pipe.stages[1].op_rgb[2]  = TevRgbOp::Alpha;
    pipe.stages[1].combine_rgb = TevCombine::Interpolate;
    pipe.stages[1].const_color = { 0.2f, 0.1f, 0.3f, 0.5f }; // fog alpha = 0.5
    pipe.stages[1].src_a[0] = TevSource::Previous;
    pipe.stages[1].combine_a = TevCombine::Replace;

    pipe.alpha_test_enable = true;
    pipe.alpha_func = AlphaFunc::Greater;
    pipe.alpha_ref = 16u;

    const Color4f tex0{ 0.8f, 0.4f, 0.2f, 1.0f };
    const Color4f prim{ 0.5f, 1.0f, 0.5f, 1.0f };
    uint32_t out = 0u;
    if (!evaluate_tev(pipe, prim, tex0, out)) {
        std::printf("FAIL: valid fragment unexpectedly discarded\n");
        return 1;
    }
    // Stage 0: (0.4, 0.4, 0.1, 1.0); Stage 1 lerp 0.5 toward (0.2, 0.1, 0.3) -> (0.3, 0.25, 0.2, 1.0)
    const uint8_t a = static_cast<uint8_t>((out >> 24) & 0xFFu);
    const uint8_t r = static_cast<uint8_t>((out >> 16) & 0xFFu);
    const uint8_t g = static_cast<uint8_t>((out >> 8) & 0xFFu);
    const uint8_t b = static_cast<uint8_t>(out & 0xFFu);
    if (!near_u8(a, 255) || !near_u8(r, 77) || !near_u8(g, 64) || !near_u8(b, 51)) {
        std::printf("FAIL: unexpected ARGB (%u,%u,%u,%u)\n", a, r, g, b);
        return 1;
    }

    // Alpha test discard check (tex alpha = 0.0 -> must return false).
    const Color4f transparent{ 1.0f, 1.0f, 1.0f, 0.0f };
    if (evaluate_tev(pipe, prim, transparent, out)) {
        std::printf("FAIL: transparent fragment was not discarded by alpha test\n");
        return 1;
    }

    // Check Add, AddSigned, Subtract modes.
    TevPipeline single{};
    single.stage_count = 1u;
    single.stages[0].src_rgb[0] = TevSource::Texture0;
    single.stages[0].src_rgb[1] = TevSource::PrimaryColor;
    single.stages[0].combine_rgb = TevCombine::Add;
    if (!evaluate_tev(single, { 0.2f, 0.3f, 0.4f, 1.0f }, { 0.5f, 0.5f, 0.8f, 1.0f }, out)) return 1;
    if (!near_u8(static_cast<uint8_t>((out >> 16) & 0xFFu), 179)) return 1;

    single.stages[0].combine_rgb = TevCombine::Subtract;
    if (!evaluate_tev(single, { 0.2f, 0.3f, 0.4f, 1.0f }, { 0.5f, 0.5f, 0.8f, 1.0f }, out)) return 1;
    if (!near_u8(static_cast<uint8_t>((out >> 16) & 0xFFu), 77)) return 1;

    single.stages[0].combine_rgb = TevCombine::AddSigned;
    if (!evaluate_tev(single, { 0.2f, 0.3f, 0.4f, 1.0f }, { 0.5f, 0.5f, 0.8f, 1.0f }, out)) return 1;
    if (!near_u8(static_cast<uint8_t>((out >> 16) & 0xFFu), 51)) return 1;

    std::printf("PASS: pica200_tev 2-stage Modulate+Fog=(%u,%u,%u,%u) alpha_discard=OK modes=6/6\n",
                a, r, g, b);
    return 0;
}
