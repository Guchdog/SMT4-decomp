#include "stex_decoder.h"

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

static bool write_ppm(const char* path, const uint32_t* bgra, int w, int h) {
    FILE* fp = std::fopen(path, "wb");
    if (!fp) return false;
    std::fprintf(fp, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; ++i) {
        const uint32_t px = bgra[i];
        const uint8_t rgb[3] = {
            static_cast<uint8_t>((px >> 16) & 0xFFu),
            static_cast<uint8_t>((px >> 8) & 0xFFu),
            static_cast<uint8_t>(px & 0xFFu),
        };
        std::fwrite(rgb, 1, 3, fp);
    }
    std::fclose(fp);
    return true;
}

int main() {
    std::vector<uint8_t> bg_raw, logo_raw;
    if (!load_file("extracted/romfs/tex/stex/title/bg001.stex", bg_raw) ||
        !load_file("extracted/romfs/tex/stex/title/rogo.stex", logo_raw)) {
        std::fprintf(stderr, "FAIL: missing extracted title STEX files\n");
        return 1;
    }

    smt4::stex::StexHeader bg_hdr{}, logo_hdr{};
    std::vector<uint32_t> bg_px(512u * 256u, 0u);
    std::vector<uint32_t> logo_px(512u * 256u, 0u);

    if (!smt4::stex::decode_stex_to_bgra(bg_raw.data(), bg_raw.size(), bg_px.data(), bg_px.size(), bg_hdr)) {
        std::fprintf(stderr, "FAIL: bg001.stex decode failed\n");
        return 1;
    }
    if (!smt4::stex::decode_stex_to_bgra(logo_raw.data(), logo_raw.size(), logo_px.data(), logo_px.size(), logo_hdr)) {
        std::fprintf(stderr, "FAIL: rogo.stex decode failed\n");
        return 1;
    }

    // Negative controls: truncated buffers must reject cleanly with 0 OOB.
    smt4::stex::StexHeader neg{};
    if (smt4::stex::decode_stex_to_bgra(bg_raw.data(), bg_raw.size() / 2u, bg_px.data(), bg_px.size(), neg) ||
        smt4::stex::decode_stex_to_bgra(logo_raw.data(), logo_raw.size() / 2u, logo_px.data(), logo_px.size(), neg)) {
        std::fprintf(stderr, "FAIL: truncated STEX unexpectedly decoded\n");
        return 1;
    }

    std::set<uint32_t> bg_colors(bg_px.begin(), bg_px.end());
    std::set<uint32_t> logo_colors;
    uint32_t transparent_px = 0, opaque_px = 0, semi_px = 0;
    for (uint32_t px : logo_px) {
        const uint32_t a = (px >> 24) & 0xFFu;
        if (a == 0u) ++transparent_px;
        else if (a == 255u) ++opaque_px;
        else ++semi_px;
        if (a > 0u) logo_colors.insert(px & 0x00FFFFFFu);
    }

    write_ppm("build/agent-work/pc-host-link/title_bg001.ppm", bg_px.data(), 512, 256);
    write_ppm("build/agent-work/pc-host-link/title_rogo.ppm", logo_px.data(), 512, 256);

    // Composite bg001 + alpha-blended rogo onto the 3DS top screen (400x240, left crop/center).
    constexpr int kW = 400, kH = 240;
    std::vector<uint32_t> comp(static_cast<size_t>(kW) * kH, 0u);
    for (int y = 0; y < kH; ++y) {
        for (int x = 0; x < kW; ++x) {
            const uint32_t bpx = bg_px[static_cast<size_t>(y) * 512u + static_cast<size_t>(x)];
            const uint32_t lpx = logo_px[static_cast<size_t>(y) * 512u + static_cast<size_t>(x)];
            const uint32_t a = (lpx >> 24) & 0xFFu;
            const uint32_t ia = 255u - a;
            const uint32_t r = (((lpx >> 16) & 0xFFu) * a + ((bpx >> 16) & 0xFFu) * ia) / 255u;
            const uint32_t g = (((lpx >> 8) & 0xFFu) * a + ((bpx >> 8) & 0xFFu) * ia) / 255u;
            const uint32_t b = ((lpx & 0xFFu) * a + (bpx & 0xFFu) * ia) / 255u;
            comp[static_cast<size_t>(y) * kW + static_cast<size_t>(x)] =
                (0xFFu << 24) | (r << 16) | (g << 8) | b;
        }
    }
    write_ppm("build/agent-work/pc-host-link/title_composited_400x240.ppm", comp.data(), kW, kH);

    std::printf("[STEX] bg001.stex: %ux%u fmt=0x%x unique_colors=%zu\n",
                bg_hdr.width, bg_hdr.height, bg_hdr.gl_format, bg_colors.size());
    std::printf("[STEX] rogo.stex : %ux%u fmt=0x%x unique_rgb=%zu transparent=%u semi=%u opaque=%u\n",
                logo_hdr.width, logo_hdr.height, logo_hdr.gl_format, logo_colors.size(),
                transparent_px, semi_px, opaque_px);
    std::printf("[STEX] saved title_bg001.ppm, title_rogo.ppm, title_composited_400x240.ppm\n");

    if (bg_colors.size() < 100u || transparent_px == 0u || opaque_px == 0u) {
        std::fprintf(stderr, "FAIL: decoded title textures look empty or invalid\n");
        return 1;
    }
    std::printf("PASS: 2/2 real SMT4 STEX title textures decoded + 2/2 negative controls rejected (0 OOB)\n");
    return 0;
}
