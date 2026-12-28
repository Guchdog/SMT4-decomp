#include "pica200_vs.h"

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

static bool approx(float a, float b, float eps = 1e-5f) {
    return std::fabs(a - b) <= eps;
}

static bool check_vec4(const char* label, const smt4::pica::Vec4& got, const smt4::pica::Vec4& exp) {
    const bool ok = approx(got.x, exp.x) && approx(got.y, exp.y) &&
                    approx(got.z, exp.z) && approx(got.w, exp.w);
    std::printf("  %s: got=(%.4f, %.4f, %.4f, %.4f) exp=(%.4f, %.4f, %.4f, %.4f) [%s]\n",
                label, got.x, got.y, got.z, got.w, exp.x, exp.y, exp.z, exp.w,
                ok ? "OK" : "MISMATCH");
    return ok;
}

int main() {
    int failures = 0;

    // ------------------------------------------------------------------------
    // Shader 1: DefaultTextureVS.shbin (13 insns, CALLs subroutine l_position)
    // ------------------------------------------------------------------------
    {
        std::vector<uint8_t> buf;
        smt4::nw4c::DvlbInfo dvlb;
        if (!load_file("extracted/romfs/DefaultTextureVS.shbin", buf) ||
            !smt4::nw4c::parse_dvlb(buf.data(), buf.size(), dvlb)) {
            std::fprintf(stderr, "FAIL: DefaultTextureVS.shbin load/parse failed\n");
            return 1;
        }
        std::printf("=== DefaultTextureVS.shbin (%u insns) ===\n", dvlb.insn_count);
        smt4::pica::disassemble_dvlb(buf.data(), buf.size(), dvlb, stdout);

        smt4::pica::VsState st{};
        if (!smt4::pica::load_dvle_constants(buf.data(), buf.size(), dvlb, 0u, st)) {
            std::fprintf(stderr, "FAIL: load_dvle_constants failed\n");
            return 1;
        }
        // uMatrix = c[0..3] (scale 2,3,4 + translate 10,20,30)
        st.c[0] = { 2.0f, 0.0f, 0.0f, 10.0f };
        st.c[1] = { 0.0f, 3.0f, 0.0f, 20.0f };
        st.c[2] = { 0.0f, 0.0f, 4.0f, 30.0f };
        st.c[3] = { 0.0f, 0.0f, 0.0f, 1.0f };
        // uMaterialColor = c[80] (DVLE reg 96 - 16)
        st.c[80] = { 0.5f, 0.25f, 1.0f, 0.75f };
        // Input vertex attributes: aPosition=v[0], aColor=v[1], aTexCoord=v[2]
        st.v[0] = { 1.0f, 2.0f, 3.0f, 1.0f };
        st.v[1] = { 0.8f, 0.4f, 0.6f, 1.0f };
        st.v[2] = { 0.25f, 0.75f, 0.0f, 0.0f };

        uint32_t steps = 0;
        if (!smt4::pica::execute_vs(buf.data(), buf.size(), dvlb, 0u, st, 256u, &steps)) {
            std::fprintf(stderr, "FAIL: execute_vs failed on DefaultTextureVS.shbin\n");
            return 1;
        }
        std::printf("  Executed %u steps:\n", steps);
        if (!check_vec4("o[0] pos", st.o[0], { 12.0f, 26.0f, 42.0f, 1.0f })) ++failures;
        if (!check_vec4("o[1] col", st.o[1], { 0.4f, 0.1f, 0.6f, 0.75f })) ++failures;
        // Real shader flips V: c[91]=(1,-1,0,0), c[92]=(0,1,0,0) -> (u, 1-v, 0, 0)
        if (!check_vec4("o[2] uv ", st.o[2], { 0.25f, 0.25f, 0.0f, 0.0f })) ++failures;
    }

    // ------------------------------------------------------------------------
    // Shader 2: UserRenderCommandShader.shbin (18 insns, world * view * proj)
    // ------------------------------------------------------------------------
    {
        std::vector<uint8_t> buf;
        smt4::nw4c::DvlbInfo dvlb;
        if (!load_file("extracted/romfs/UserRenderCommandShader.shbin", buf) ||
            !smt4::nw4c::parse_dvlb(buf.data(), buf.size(), dvlb)) {
            std::fprintf(stderr, "FAIL: UserRenderCommandShader.shbin load/parse failed\n");
            return 1;
        }
        std::printf("=== UserRenderCommandShader.shbin (%u insns) ===\n", dvlb.insn_count);
        smt4::pica::disassemble_dvlb(buf.data(), buf.size(), dvlb, stdout);

        smt4::pica::VsState st{};
        if (!smt4::pica::load_dvle_constants(buf.data(), buf.size(), dvlb, 0u, st)) {
            std::fprintf(stderr, "FAIL: load_dvle_constants failed\n");
            return 1;
        }
        // world = c[8..10] (translate +1, +2, +3)
        st.c[8]  = { 1.0f, 0.0f, 0.0f, 1.0f };
        st.c[9]  = { 0.0f, 1.0f, 0.0f, 2.0f };
        st.c[10] = { 0.0f, 0.0f, 1.0f, 3.0f };
        // view = c[90..92] (scale 2,2,2)
        st.c[90] = { 2.0f, 0.0f, 0.0f, 0.0f };
        st.c[91] = { 0.0f, 2.0f, 0.0f, 0.0f };
        st.c[92] = { 0.0f, 0.0f, 2.0f, 0.0f };
        // proj = c[86..89] (identity)
        st.c[86] = { 1.0f, 0.0f, 0.0f, 0.0f };
        st.c[87] = { 0.0f, 1.0f, 0.0f, 0.0f };
        st.c[88] = { 0.0f, 0.0f, 1.0f, 0.0f };
        st.c[89] = { 0.0f, 0.0f, 0.0f, 1.0f };
        // uMaterialColor = c[85]
        st.c[85] = { 0.25f, 0.5f, 1.0f, 1.0f };
        // Inputs: Position=v[0], Color=v[1], aTexCoord=v[2]
        st.v[0] = { 3.0f, 4.0f, 5.0f, 1.0f };
        st.v[1] = { 1.0f, 0.8f, 0.6f, 0.5f };
        st.v[2] = { 0.1f, 0.9f, 0.0f, 0.0f };

        uint32_t steps = 0;
        if (!smt4::pica::execute_vs(buf.data(), buf.size(), dvlb, 0u, st, 256u, &steps)) {
            std::fprintf(stderr, "FAIL: execute_vs failed on UserRenderCommandShader.shbin\n");
            return 1;
        }
        std::printf("  Executed %u steps:\n", steps);
        // (3,4,5) + (1,2,3) = (4,6,8); * 2 = (8,12,16); proj=I -> (8,12,16,1)
        if (!check_vec4("o[0] pos", st.o[0], { 8.0f, 12.0f, 16.0f, 1.0f })) ++failures;
        if (!check_vec4("o[1] col", st.o[1], { 0.25f, 0.4f, 0.6f, 0.5f })) ++failures;
        // desc[8] = 0x38000022f swizzles (x, y, x, y) -> (u, v, u, v)
        if (!check_vec4("o[3] uv ", st.o[3], { 0.1f, 0.9f, 0.1f, 0.9f })) ++failures;
    }

    if (failures == 0) {
        std::printf("PASS: 2/2 real SMT4 PICA200 vertex shaders executed with exact output match!\n");
        return 0;
    }
    return 1;
}
