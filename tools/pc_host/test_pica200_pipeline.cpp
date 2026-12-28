#include "pica200_cmdlist.h"
#include "pica200_rast.h"
#include "stex_decoder.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <vector>

static constexpr uint32_t make_hdr(uint16_t id, uint32_t mask = 0xFu,
                                   uint32_t extra = 0u, bool consec = false) {
    return static_cast<uint32_t>(id) |
           ((mask & 0xFu) << 16) |
           ((extra & 0x7FFu) << 20) |
           (consec ? 0x80000000u : 0u);
}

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

struct PipelineCtx {
    const uint8_t* shbin = nullptr;
    size_t shbin_sz = 0;
    const smt4::nw4c::DvlbInfo* dvlb = nullptr;
    smt4::pica::Framebuffer* fb = nullptr;
    smt4::pica::Texture2D bg_tex{};
    smt4::pica::Texture2D logo_tex{};
    uint32_t vs_steps = 0;
    uint32_t shaded_px = 0;
    uint32_t draw_idx = 0;
};

static void pipeline_on_draw(const smt4::pica::PicaState& st, uint32_t /*is_indexed*/,
                             uint32_t count, void* user) {
    PipelineCtx* ctx = static_cast<PipelineCtx*>(user);
    if (count < 6u || !ctx->fb || !ctx->dvlb) return;

    // Exact centered 400x240 active region inside 512x256 POT textures.
    constexpr float kU0 = 56.0f / 512.0f;
    constexpr float kU1 = 456.0f / 512.0f;
    constexpr float kVBot = 1.0f - (248.0f / 256.0f);
    constexpr float kVTop = 1.0f - (8.0f / 256.0f);

    const struct { float x, y, u, v; } kQuad[6] = {
        { -1.0f,  1.0f, kU0, kVTop }, {  1.0f,  1.0f, kU1, kVTop }, {  1.0f, -1.0f, kU1, kVBot },
        { -1.0f,  1.0f, kU0, kVTop }, {  1.0f, -1.0f, kU1, kVBot }, { -1.0f, -1.0f, kU0, kVBot },
    };

    smt4::pica::VertexOut vout[6]{};
    for (int i = 0; i < 6; ++i) {
        static smt4::pica::VsState vs;
        std::memset(&vs, 0, sizeof(vs));
        smt4::pica::load_dvle_constants(ctx->shbin, ctx->shbin_sz, *ctx->dvlb, 0u, vs);
        vs.c[0]  = { 1.0f, 0.0f, 0.0f, 0.0f };
        vs.c[1]  = { 0.0f, 1.0f, 0.0f, 0.0f };
        vs.c[2]  = { 0.0f, 0.0f, 1.0f, 0.0f };
        vs.c[3]  = { 0.0f, 0.0f, 0.0f, 1.0f };
        vs.c[80] = { 1.0f, 1.0f, 1.0f, 1.0f };
        vs.v[0]  = { kQuad[i].x, kQuad[i].y, 0.0f, 1.0f };
        vs.v[1]  = { 1.0f, 1.0f, 1.0f, 1.0f };
        vs.v[2]  = { kQuad[i].u, kQuad[i].v, 0.0f, 0.0f };
        uint32_t steps = 0u;
        smt4::pica::execute_vs(ctx->shbin, ctx->shbin_sz, *ctx->dvlb, 0u, vs, 256u, &steps);
        ctx->vs_steps += steps;
        vout[i] = { vs.o[0], vs.o[1], vs.o[2] };
    }

    const smt4::pica::Texture2D& tex = st.blend_enable ? ctx->logo_tex : ctx->bg_tex;
    ctx->shaded_px += smt4::pica::rasterize_triangle(*ctx->fb, vout[0], vout[1], vout[2], &tex, st.blend_enable);
    ctx->shaded_px += smt4::pica::rasterize_triangle(*ctx->fb, vout[3], vout[4], vout[5], &tex, st.blend_enable);
    ++ctx->draw_idx;
}

int main() {
    std::vector<uint8_t> shbin, bg_raw, logo_raw;
    if (!load_file("extracted/romfs/DefaultTextureVS.shbin", shbin) ||
        !load_file("extracted/romfs/tex/stex/title/bg001.stex", bg_raw) ||
        !load_file("extracted/romfs/tex/stex/title/rogo.stex", logo_raw)) {
        std::fprintf(stderr, "FAIL: missing required RomFS assets\n");
        return 1;
    }

    static smt4::nw4c::DvlbInfo dvlb;
    if (!smt4::nw4c::parse_dvlb(shbin.data(), shbin.size(), dvlb)) {
        std::fprintf(stderr, "FAIL: parse_dvlb failed\n");
        return 1;
    }

    std::vector<uint32_t> bg_px(512u * 256u, 0u), logo_px(512u * 256u, 0u);
    smt4::stex::StexHeader hdr{};
    if (!smt4::stex::decode_stex_to_bgra(bg_raw.data(), bg_raw.size(), bg_px.data(), bg_px.size(), hdr) ||
        !smt4::stex::decode_stex_to_bgra(logo_raw.data(), logo_raw.size(), logo_px.data(), logo_px.size(), hdr)) {
        std::fprintf(stderr, "FAIL: STEX decode failed\n");
        return 1;
    }

    constexpr int kW = 400, kH = 240;
    std::vector<uint32_t> color_buf(static_cast<size_t>(kW) * kH, 0u);
    std::vector<float> depth_buf(static_cast<size_t>(kW) * kH, 1.0f);
    smt4::pica::Framebuffer fb{ color_buf.data(), depth_buf.data(), kW, kH };
    smt4::pica::clear_framebuffer(fb, 64u, 51u, 255u, 1.0f);

    const uint32_t cmdlist[] = {
        400u,        make_hdr(smt4::pica::kRegViewportWidth),
        240u,        make_hdr(smt4::pica::kRegViewportHeight),
        0x1F000000u, make_hdr(smt4::pica::kRegColorBufAddr),
        0x1F04B000u, make_hdr(smt4::pica::kRegDepthBufAddr),
        // Pass 1: opaque background quad (bg001.stex)
        0u,          make_hdr(smt4::pica::kRegBlendEnable),
        0x80000000u, make_hdr(smt4::pica::kRegVsFloatUniIdx),
        0x3F800000u, make_hdr(smt4::pica::kRegVsFloatUniData0, 0xFu, 3u, false),
        0x00000000u, 0x00000000u, 0x3F800000u, 0x00000000u,
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawArrays),
        // Pass 2: alpha-blended logo quad (rogo.stex)
        1u,          make_hdr(smt4::pica::kRegBlendEnable),
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawArrays),
        1u,          make_hdr(smt4::pica::kRegFinish),
    };

    static smt4::pica::PicaState st;
    std::memset(&st, 0, sizeof(st));
    PipelineCtx ctx{};
    ctx.shbin = shbin.data();
    ctx.shbin_sz = shbin.size();
    ctx.dvlb = &dvlb;
    ctx.fb = &fb;
    ctx.bg_tex = { bg_px.data(), 512, 256 };
    ctx.logo_tex = { logo_px.data(), 512, 256 };

    if (!smt4::pica::execute_cmdlist(cmdlist, sizeof(cmdlist) / sizeof(cmdlist[0]),
                                     st, pipeline_on_draw, &ctx)) {
        std::fprintf(stderr, "FAIL: execute_cmdlist failed\n");
        return 1;
    }

    std::set<uint32_t> unique_colors(color_buf.begin(), color_buf.end());
    uint32_t left_sum = 0, right_sum = 0;
    for (int y = 0; y < kH; ++y) {
        const uint32_t lp = color_buf[static_cast<size_t>(y) * kW];
        const uint32_t rp = color_buf[static_cast<size_t>(y) * kW + (kW - 1)];
        left_sum += ((lp >> 16) & 0xFFu) + ((lp >> 8) & 0xFFu) + (lp & 0xFFu);
        right_sum += ((rp >> 16) & 0xFFu) + ((rp >> 8) & 0xFFu) + (rp & 0xFFu);
    }

    const char* out_ppm = "build/agent-work/pc-host-link/pica200_pipeline_400x240.ppm";
    FILE* fp = std::fopen(out_ppm, "wb");
    if (!fp) return 1;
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

    std::printf("[PIPELINE] draws=%u verts=%u finish=%u vs_steps=%u shaded_px=%u unique_colors=%zu\n",
                st.draw_calls, st.vertices_submitted, st.finish_count,
                ctx.vs_steps, ctx.shaded_px, unique_colors.size());
    std::printf("[PIPELINE] saved %s\n", out_ppm);

    if (st.draw_calls != 2u || st.vertices_submitted != 12u || st.finish_count != 1u ||
        unique_colors.size() <= 3000u || left_sum < 10000u || right_sum < 10000u) {
        std::fprintf(stderr, "FAIL: pipeline assertions failed\n");
        return 1;
    }
    std::printf("PASS: full cmdlist->VS->rast->400x240 pipeline (2 draws, %zu colors, %u px)\n",
                unique_colors.size(), ctx.shaded_px);
    return 0;
}
