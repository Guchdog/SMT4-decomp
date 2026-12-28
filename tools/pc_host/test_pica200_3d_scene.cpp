#include "cgfx_cmdl_parser.h"
#include "pica200_cmdlist.h"
#include "pica200_rast.h"
#include "stex_decoder.h"

#include <cmath>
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

struct SceneCtx {
    const uint8_t* def_vs = nullptr;
    size_t def_vs_sz = 0;
    const smt4::nw4c::DvlbInfo* def_dvlb = nullptr;
    const uint8_t* usr_vs = nullptr;
    size_t usr_vs_sz = 0;
    const smt4::nw4c::DvlbInfo* usr_dvlb = nullptr;
    const smt4::cgfx::MeshData* mesh = nullptr;
    smt4::pica::Framebuffer* fb = nullptr;
    smt4::pica::Texture2D bg_tex{};
    smt4::pica::Texture2D logo_tex{};
    uint32_t vs_steps = 0;
    uint32_t shaded_px = 0;
};

static void scene_on_draw(const smt4::pica::PicaState& st, uint32_t is_indexed,
                          uint32_t count, void* user) {
    SceneCtx* ctx = static_cast<SceneCtx*>(user);
    if (!ctx->fb) return;

    if (is_indexed == 0u && count == 6u) {
        // 2D pass via real DefaultTextureVS.shbin (opaque bg001 or alpha-blended rogo).
        constexpr float kU0 = 56.0f / 512.0f;
        constexpr float kU1 = 456.0f / 512.0f;
        constexpr float kVBot = 1.0f - (248.0f / 256.0f);
        constexpr float kVTop = 1.0f - (8.0f / 256.0f);
        const struct { float x, y, u, v; } kQ[6] = {
            { -1.0f,  1.0f, kU0, kVTop }, {  1.0f,  1.0f, kU1, kVTop }, {  1.0f, -1.0f, kU1, kVBot },
            { -1.0f,  1.0f, kU0, kVTop }, {  1.0f, -1.0f, kU1, kVBot }, { -1.0f, -1.0f, kU0, kVBot },
        };
        smt4::pica::VertexOut vout[6]{};
        for (int i = 0; i < 6; ++i) {
            static smt4::pica::VsState vs;
            std::memset(&vs, 0, sizeof(vs));
            smt4::pica::load_dvle_constants(ctx->def_vs, ctx->def_vs_sz, *ctx->def_dvlb, 0u, vs);
            vs.c[0] = { 1.0f, 0.0f, 0.0f, 0.0f };
            vs.c[1] = { 0.0f, 1.0f, 0.0f, 0.0f };
            vs.c[2] = { 0.0f, 0.0f, 1.0f, 0.0f };
            vs.c[3] = { 0.0f, 0.0f, 0.0f, 1.0f };
            vs.c[80] = { 1.0f, 1.0f, 1.0f, 1.0f };
            vs.v[0] = { kQ[i].x, kQ[i].y, 0.0f, 1.0f };
            vs.v[1] = { 1.0f, 1.0f, 1.0f, 1.0f };
            vs.v[2] = { kQ[i].u, kQ[i].v, 0.0f, 0.0f };
            uint32_t steps = 0u;
            smt4::pica::execute_vs(ctx->def_vs, ctx->def_vs_sz, *ctx->def_dvlb, 0u, vs, 256u, &steps);
            ctx->vs_steps += steps;
            vout[i] = { vs.o[0], vs.o[1], vs.o[2] };
        }
        const smt4::pica::Texture2D& tex = st.blend_enable ? ctx->logo_tex : ctx->bg_tex;
        ctx->shaded_px += smt4::pica::rasterize_triangle(*ctx->fb, vout[0], vout[1], vout[2], &tex, st.blend_enable);
        ctx->shaded_px += smt4::pica::rasterize_triangle(*ctx->fb, vout[3], vout[4], vout[5], &tex, st.blend_enable);
    } else if (is_indexed == 1u && ctx->mesh && ctx->mesh->valid) {
        // 3D pass via real 18-instruction UserRenderCommandShader.shbin (ShadowModel.bcmdl)!
        const float cy = std::cos(0.45f), sy = std::sin(0.45f);
        const float cp = std::cos(0.55f), sp = std::sin(0.55f);
        static const smt4::pica::Vec4 kCols[4] = {
            { 1.0f, 0.85f, 0.35f, 0.85f }, { 0.95f, 0.45f, 0.25f, 0.85f },
            { 0.30f, 0.90f, 0.95f, 0.85f }, { 0.90f, 0.30f, 0.80f, 0.85f },
        };
        static smt4::pica::VertexOut mv[smt4::cgfx::kMaxVertices];
        for (uint32_t i = 0; i < ctx->mesh->vertex_count; ++i) {
            static smt4::pica::VsState vs;
            std::memset(&vs, 0, sizeof(vs));
            smt4::pica::load_dvle_constants(ctx->usr_vs, ctx->usr_vs_sz, *ctx->usr_dvlb, 0u, vs);
            vs.c[8]  = {  1.3f * cy, 0.0f, 1.3f * sy, 0.0f };
            vs.c[9]  = {  0.0f,      1.3f, 0.0f,      0.0f };
            vs.c[10] = { -1.3f * sy, 0.0f, 1.3f * cy, 0.0f };
            vs.c[90] = { 1.0f, 0.0f, 0.0f, 0.0f };
            vs.c[91] = { 0.0f, cp, -sp, -0.35f };
            vs.c[92] = { 0.0f, sp,  cp, -2.0f };
            constexpr float f = 1.6f, aspect = 400.0f / 240.0f, zn = 0.2f, zf = 10.0f;
            vs.c[86] = { f / aspect, 0.0f, 0.0f, 0.0f };
            vs.c[87] = { 0.0f, f, 0.0f, 0.0f };
            vs.c[88] = { 0.0f, 0.0f, (zf + zn) / (zn - zf), (2.0f * zf * zn) / (zn - zf) };
            vs.c[89] = { 0.0f, 0.0f, -1.0f, 0.0f };
            vs.c[85] = { 1.0f, 1.0f, 1.0f, 1.0f };
            vs.v[0] = { ctx->mesh->vertices[i].x, ctx->mesh->vertices[i].y, ctx->mesh->vertices[i].z, 1.0f };
            vs.v[1] = kCols[i % 4u];
            vs.v[2] = { 0.0f, 0.0f, 0.0f, 0.0f };
            uint32_t steps = 0u;
            smt4::pica::execute_vs(ctx->usr_vs, ctx->usr_vs_sz, *ctx->usr_dvlb, 0u, vs, 256u, &steps);
            ctx->vs_steps += steps;
            mv[i] = { vs.o[0], vs.o[1], vs.o[3] };
        }
        const uint32_t tris = ctx->mesh->index_count / 3u;
        for (uint32_t t = 0; t < tris; ++t) {
            ctx->shaded_px += smt4::pica::rasterize_triangle(
                *ctx->fb, mv[ctx->mesh->indices[t * 3u]],
                mv[ctx->mesh->indices[t * 3u + 1u]],
                mv[ctx->mesh->indices[t * 3u + 2u]], nullptr, st.blend_enable);
        }
    }
}

int main() {
    std::vector<uint8_t> def_vs, usr_vs, bg_raw, logo_raw, cmdl_raw;
    if (!load_file("extracted/romfs/DefaultTextureVS.shbin", def_vs) ||
        !load_file("extracted/romfs/UserRenderCommandShader.shbin", usr_vs) ||
        !load_file("extracted/romfs/tex/stex/title/bg001.stex", bg_raw) ||
        !load_file("extracted/romfs/tex/stex/title/rogo.stex", logo_raw) ||
        !load_file("extracted/romfs/ShadowModel.bcmdl", cmdl_raw)) {
        std::fprintf(stderr, "FAIL: missing required RomFS assets\n");
        return 1;
    }

    static smt4::nw4c::DvlbInfo def_dvlb, usr_dvlb;
    static smt4::cgfx::MeshData mesh;
    if (!smt4::nw4c::parse_dvlb(def_vs.data(), def_vs.size(), def_dvlb) ||
        !smt4::nw4c::parse_dvlb(usr_vs.data(), usr_vs.size(), usr_dvlb) ||
        !smt4::cgfx::parse_cmdl_mesh(cmdl_raw.data(), cmdl_raw.size(), mesh)) {
        std::fprintf(stderr, "FAIL: shader or mesh parse failed\n");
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
        // Draw 1: opaque bg001.stex (DefaultTextureVS.shbin)
        0u,          make_hdr(smt4::pica::kRegBlendEnable),
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawArrays),
        // Draw 2: alpha-blended 3D ShadowModel.bcmdl (UserRenderCommandShader.shbin)
        1u,          make_hdr(smt4::pica::kRegBlendEnable),
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawElements),
        // Draw 3: alpha-blended rogo.stex (DefaultTextureVS.shbin)
        1u,          make_hdr(smt4::pica::kRegBlendEnable),
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawArrays),
        1u,          make_hdr(smt4::pica::kRegFinish),
    };

    static smt4::pica::PicaState st;
    std::memset(&st, 0, sizeof(st));
    SceneCtx ctx{};
    ctx.def_vs = def_vs.data(); ctx.def_vs_sz = def_vs.size(); ctx.def_dvlb = &def_dvlb;
    ctx.usr_vs = usr_vs.data(); ctx.usr_vs_sz = usr_vs.size(); ctx.usr_dvlb = &usr_dvlb;
    ctx.mesh = &mesh; ctx.fb = &fb;
    ctx.bg_tex = { bg_px.data(), 512, 256 };
    ctx.logo_tex = { logo_px.data(), 512, 256 };

    if (!smt4::pica::execute_cmdlist(cmdlist, sizeof(cmdlist) / sizeof(cmdlist[0]),
                                     st, scene_on_draw, &ctx)) {
        std::fprintf(stderr, "FAIL: execute_cmdlist failed\n");
        return 1;
    }

    std::set<uint32_t> unique_colors(color_buf.begin(), color_buf.end());
    const char* out_ppm = "build/agent-work/pc-host-link/pica200_3d_scene_400x240.ppm";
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

    std::printf("[3DSCENE] draws=%u verts=%u finish=%u vs_steps=%u shaded_px=%u unique_colors=%zu -> %s\n",
                st.draw_calls, st.vertices_submitted, st.finish_count,
                ctx.vs_steps, ctx.shaded_px, unique_colors.size(), out_ppm);
    if (st.draw_calls != 3u || st.vertices_submitted != 18u || st.finish_count != 1u ||
        ctx.vs_steps != 200u || unique_colors.size() < 4000u) {
        std::fprintf(stderr, "FAIL: 3D scene assertions failed\n");
        return 1;
    }
    std::printf("PASS: dual-shader 2D+3D PICA200 scene (3 draws, 200 VS steps, %zu colors)\n",
                unique_colors.size());
    return 0;
}
