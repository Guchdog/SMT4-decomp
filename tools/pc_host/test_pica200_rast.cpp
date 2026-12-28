#include "pica200_rast.h"

#include <cstdio>
#include <cstdlib>
#include <set>
#include <vector>

static bool load_file(const char* path, std::vector<uint8_t>& out) {
    FILE* fp = std::fopen(path, "rb");
    if (!fp) return false;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0) {
        std::fclose(fp);
        return false;
    }
    out.resize(static_cast<size_t>(sz));
    const size_t n = std::fread(out.data(), 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    return n == static_cast<size_t>(sz);
}

static bool decode_smdh_icon_48x48(const char* path, uint32_t out_bgra[48 * 48]) {
    std::vector<uint8_t> smdh;
    if (!load_file(path, smdh) || smdh.size() < 0x24C0u + 48u * 48u * 2u) return false;
    // Large 48x48 icon sits at offset 0x24C0 in 8x8 Morton-tiled RGB565.
    const uint8_t* icon = smdh.data() + 0x24C0u;
    for (int ty = 0; ty < 6; ++ty) {
        for (int tx = 0; tx < 6; ++tx) {
            for (int i = 0; i < 64; ++i) {
                const int lx = ((i & 1) >> 0) | ((i & 4) >> 1) | ((i & 16) >> 2);
                const int ly = ((i & 2) >> 1) | ((i & 8) >> 2) | ((i & 32) >> 3);
                const size_t tile_off = static_cast<size_t>((ty * 6 + tx) * 64 + i) * 2u;
                const uint16_t c = static_cast<uint16_t>(icon[tile_off]) |
                                   (static_cast<uint16_t>(icon[tile_off + 1u]) << 8);
                const uint32_t r = ((c >> 11) & 0x1Fu) * 255u / 31u;
                const uint32_t g = ((c >> 5) & 0x3Fu) * 255u / 63u;
                const uint32_t b = (c & 0x1Fu) * 255u / 31u;
                out_bgra[(ty * 8 + ly) * 48 + (tx * 8 + lx)] =
                    (0xFFu << 24) | (r << 16) | (g << 8) | b;
            }
        }
    }
    return true;
}

int main() {
    std::vector<uint8_t> shbin;
    smt4::nw4c::DvlbInfo dvlb;
    if (!load_file("extracted/romfs/DefaultTextureVS.shbin", shbin) ||
        !smt4::nw4c::parse_dvlb(shbin.data(), shbin.size(), dvlb)) {
        std::fprintf(stderr, "FAIL: DefaultTextureVS.shbin load/parse failed\n");
        return 1;
    }

    uint32_t icon_px[48 * 48]{};
    if (!decode_smdh_icon_48x48("extracted/exefs/icon.bin", icon_px)) {
        std::fprintf(stderr, "FAIL: extracted/exefs/icon.bin decode failed\n");
        return 1;
    }
    smt4::pica::Texture2D tex{ icon_px, 48, 48 };

    // Transform 4 corners of a centered quad through SMT4's REAL DefaultTextureVS.shbin!
    struct QuadVert { smt4::pica::Vec4 pos; smt4::pica::Vec4 col; smt4::pica::Vec4 uv; };
    const QuadVert quad[4] = {
        { { -0.55f,  0.75f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 0.0f } }, // top-left
        { {  0.55f,  0.75f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 0.0f } }, // top-right
        { {  0.55f, -0.75f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 0.0f } }, // bot-right
        { { -0.55f, -0.75f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, // bot-left
    };

    smt4::pica::VertexOut vout[4]{};
    for (int i = 0; i < 4; ++i) {
        smt4::pica::VsState st{};
        if (!smt4::pica::load_dvle_constants(shbin.data(), shbin.size(), dvlb, 0u, st)) {
            std::fprintf(stderr, "FAIL: load_dvle_constants failed\n");
            return 1;
        }
        // Identity uMatrix = c[0..3], white uMaterialColor = c[80]
        st.c[0] = { 1.0f, 0.0f, 0.0f, 0.0f };
        st.c[1] = { 0.0f, 1.0f, 0.0f, 0.0f };
        st.c[2] = { 0.0f, 0.0f, 1.0f, 0.0f };
        st.c[3] = { 0.0f, 0.0f, 0.0f, 1.0f };
        st.c[80] = { 1.0f, 1.0f, 1.0f, 1.0f };
        st.v[0] = quad[i].pos;
        st.v[1] = quad[i].col;
        st.v[2] = quad[i].uv;
        if (!smt4::pica::execute_vs(shbin.data(), shbin.size(), dvlb, 0u, st)) {
            std::fprintf(stderr, "FAIL: execute_vs failed on vertex %d\n", i);
            return 1;
        }
        vout[i] = { st.o[0], st.o[1], st.o[2] };
    }

    // Verify DefaultTextureVS V-flip: input top-left v=1.0 -> output v=0.0!
    if (std::fabs(vout[0].uv.y - 0.0f) > 1e-5f || std::fabs(vout[2].uv.y - 1.0f) > 1e-5f) {
        std::fprintf(stderr, "FAIL: unexpected V-flip v0.y=%.4f v2.y=%.4f\n", vout[0].uv.y, vout[2].uv.y);
        return 1;
    }

    constexpr int kW = 400, kH = 240;
    std::vector<uint32_t> color_buf(static_cast<size_t>(kW) * kH, 0u);
    std::vector<float> depth_buf(static_cast<size_t>(kW) * kH, 1.0f);
    smt4::pica::Framebuffer fb{ color_buf.data(), depth_buf.data(), kW, kH };

    // Clear with SMT4's real engine_func_001069bc clear color: RGB(64, 51, 255).
    smt4::pica::clear_framebuffer(fb, 64u, 51u, 255u, 1.0f);
    const uint32_t clear_px = (0xFFu << 24) | (64u << 16) | (51u << 8) | 255u;

    const uint32_t s0 = smt4::pica::rasterize_triangle(fb, vout[0], vout[1], vout[2], &tex);
    const uint32_t s1 = smt4::pica::rasterize_triangle(fb, vout[0], vout[2], vout[3], &tex);

    uint32_t non_bg = 0u;
    std::set<uint32_t> unique_colors;
    for (uint32_t px : color_buf) {
        unique_colors.insert(px);
        if (px != clear_px) ++non_bg;
    }

    // Save 400x240 PPM output.
    const char* out_ppm = "build/agent-work/pc-host-link/pica200_quad_test.ppm";
    FILE* fp = std::fopen(out_ppm, "wb");
    if (!fp) {
        std::fprintf(stderr, "FAIL: could not write %s\n", out_ppm);
        return 1;
    }
    std::fprintf(fp, "P6\n%d %d\n255\n", kW, kH);
    for (uint32_t px : color_buf) {
        const uint8_t rgb[3] = {
            static_cast<uint8_t>((px >> 16) & 0xFFu),
            static_cast<uint8_t>((px >> 8) & 0xFFu),
            static_cast<uint8_t>(px & 0xFFu),
        };
        std::fwrite(rgb, 1, 3, fp);
    }
    std::fclose(fp);

    std::printf("[RAST] tri0=%u tri1=%u shaded=%u non_bg=%u unique_colors=%zu clear_corner=(0x%08x==0x%08x) center=0x%08x\n",
                s0, s1, s0 + s1, non_bg, unique_colors.size(),
                color_buf[0], clear_px, color_buf[(kH / 2) * kW + (kW / 2)]);
    std::printf("[RAST] saved %s (%dx%d)\n", out_ppm, kW, kH);

    if (non_bg <= 10000u || unique_colors.size() <= 30u || color_buf[0] != clear_px) {
        std::fprintf(stderr, "FAIL: rasterized image failed quality gates\n");
        return 1;
    }
    std::printf("PASS: real DefaultTextureVS.shbin + SMDH icon.bin rasterized to 400x240!\n");
    return 0;
}
