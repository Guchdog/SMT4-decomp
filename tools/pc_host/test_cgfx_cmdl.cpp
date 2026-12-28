#include "cgfx_cmdl_parser.h"
#include "pica200_rast.h"

#include <cmath>
#include <cstdio>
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

int main() {
    std::vector<uint8_t> cmdl_raw, shbin_raw;
    if (!load_file("extracted/romfs/ShadowModel.bcmdl", cmdl_raw) ||
        !load_file("extracted/romfs/UserRenderCommandShader.shbin", shbin_raw)) {
        std::fprintf(stderr, "FAIL: missing ShadowModel.bcmdl or UserRenderCommandShader.shbin\n");
        return 1;
    }

    static smt4::cgfx::MeshData mesh;
    if (!smt4::cgfx::parse_cmdl_mesh(cmdl_raw.data(), cmdl_raw.size(), mesh)) {
        std::fprintf(stderr, "FAIL: parse_cmdl_mesh failed on ShadowModel.bcmdl\n");
        return 1;
    }

    // Negative control: truncated buffer must fail safely without OOB.
    static smt4::cgfx::MeshData neg;
    if (smt4::cgfx::parse_cmdl_mesh(cmdl_raw.data(), cmdl_raw.size() / 2u, neg)) {
        std::fprintf(stderr, "FAIL: truncated ShadowModel.bcmdl unexpectedly parsed\n");
        return 1;
    }

    std::printf("[CMDL] ShadowModel.bcmdl: verts=%u (stride=%u B @0x%x) indices=%u (tris=%u @0x%x)\n",
                mesh.vertex_count, mesh.vertex_stride, mesh.vertex_offset,
                mesh.index_count, mesh.index_count / 3u, mesh.index_offset);
    std::printf("[CMDL] bbox min=(%.2f, %.2f, %.2f) max=(%.2f, %.2f, %.2f)\n",
                mesh.bbox_min.x, mesh.bbox_min.y, mesh.bbox_min.z,
                mesh.bbox_max.x, mesh.bbox_max.y, mesh.bbox_max.z);
    for (uint32_t i = 0; i < mesh.vertex_count; ++i) {
        std::printf("  v[%u] = (%.2f, %.2f, %.2f)\n", i,
                    mesh.vertices[i].x, mesh.vertices[i].y, mesh.vertices[i].z);
    }

    // Parse SMT4's REAL 18-instruction UserRenderCommandShader.shbin!
    static smt4::nw4c::DvlbInfo dvlb;
    if (!smt4::nw4c::parse_dvlb(shbin_raw.data(), shbin_raw.size(), dvlb)) {
        std::fprintf(stderr, "FAIL: parse_dvlb failed on UserRenderCommandShader.shbin\n");
        return 1;
    }

    // Transform all real 3D vertices through UserRenderCommandShader.shbin (world -> view -> proj)!
    constexpr float kYaw = 0.45f;
    constexpr float kPitch = 0.55f;
    const float cy = std::cos(kYaw), sy = std::sin(kYaw);
    const float cp = std::cos(kPitch), sp = std::sin(kPitch);

    // Subtle vertex colors across the 4 corners of ShadowModel so the 3D perspective is vivid.
    const smt4::pica::Vec4 vcols[4] = {
        { 1.0f, 0.85f, 0.35f, 1.0f },
        { 0.95f, 0.45f, 0.25f, 1.0f },
        { 0.30f, 0.90f, 0.95f, 1.0f },
        { 0.90f, 0.30f, 0.80f, 1.0f },
    };

    smt4::pica::VertexOut vout[smt4::cgfx::kMaxVertices]{};
    uint32_t total_steps = 0;
    for (uint32_t i = 0; i < mesh.vertex_count; ++i) {
        static smt4::pica::VsState st;
        std::memset(&st, 0, sizeof(st));
        smt4::pica::load_dvle_constants(shbin_raw.data(), shbin_raw.size(), dvlb, 0u, st);

        // world = c[8..10]: rotate Y (yaw) and scale 1.4
        st.c[8]  = {  1.4f * cy, 0.0f, 1.4f * sy, 0.0f };
        st.c[9]  = {  0.0f,      1.4f, 0.0f,      0.0f };
        st.c[10] = { -1.4f * sy, 0.0f, 1.4f * cy, 0.0f };

        // view = c[90..92]: tilt X (pitch) and pull camera back z = -1.8
        st.c[90] = { 1.0f,  0.0f, 0.0f,  0.0f };
        st.c[91] = { 0.0f,  cp,  -sp,    0.0f };
        st.c[92] = { 0.0f,  sp,   cp,   -1.8f };

        // proj = c[86..89]: perspective projection (aspect = 400/240)
        constexpr float f = 1.6f;
        constexpr float aspect = 400.0f / 240.0f;
        constexpr float znear = 0.2f, zfar = 10.0f;
        st.c[86] = { f / aspect, 0.0f, 0.0f, 0.0f };
        st.c[87] = { 0.0f, f, 0.0f, 0.0f };
        st.c[88] = { 0.0f, 0.0f, (zfar + znear) / (znear - zfar), (2.0f * zfar * znear) / (znear - zfar) };
        st.c[89] = { 0.0f, 0.0f, -1.0f, 0.0f };

        // uMaterialColor = c[85]
        st.c[85] = { 1.0f, 1.0f, 1.0f, 1.0f };

        st.v[0] = { mesh.vertices[i].x, mesh.vertices[i].y, mesh.vertices[i].z, 1.0f };
        st.v[1] = vcols[i % 4u];
        st.v[2] = { 0.0f, 0.0f, 0.0f, 0.0f };

        uint32_t steps = 0;
        if (!smt4::pica::execute_vs(shbin_raw.data(), shbin_raw.size(), dvlb, 0u, st, 256u, &steps)) {
            std::fprintf(stderr, "FAIL: execute_vs failed on vertex %u\n", i);
            return 1;
        }
        total_steps += steps;
        vout[i] = { st.o[0], st.o[1], st.o[3] };
    }

    constexpr int kW = 400, kH = 240;
    std::vector<uint32_t> color_buf(static_cast<size_t>(kW) * kH, 0u);
    std::vector<float> depth_buf(static_cast<size_t>(kW) * kH, 1.0f);
    smt4::pica::Framebuffer fb{ color_buf.data(), depth_buf.data(), kW, kH };
    smt4::pica::clear_framebuffer(fb, 64u, 51u, 255u, 1.0f);

    uint32_t shaded = 0;
    const uint32_t tris = mesh.index_count / 3u;
    for (uint32_t t = 0; t < tris; ++t) {
        const uint32_t i0 = mesh.indices[t * 3u + 0u];
        const uint32_t i1 = mesh.indices[t * 3u + 1u];
        const uint32_t i2 = mesh.indices[t * 3u + 2u];
        shaded += smt4::pica::rasterize_triangle(fb, vout[i0], vout[i1], vout[i2], nullptr, false);
    }

    const char* out_ppm = "build/agent-work/pc-host-link/shadow_model_400x240.ppm";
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

    std::printf("[RENDER] UserRenderCommandShader.shbin: vs_steps=%u tris=%u shaded_px=%u -> %s\n",
                total_steps, tris, shaded, out_ppm);
    if (tris == 0u || shaded == 0u) {
        std::fprintf(stderr, "FAIL: no triangles or pixels rendered\n");
        return 1;
    }
    std::printf("PASS: real ShadowModel.bcmdl 3D mesh rendered via UserRenderCommandShader.shbin!\n");
    return 0;
}
