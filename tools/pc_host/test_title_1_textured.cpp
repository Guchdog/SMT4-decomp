// Standalone test rendering SMT4's real 15,384-triangle title_1.bam 3D world
// with exact CMDL MTOB->TXOB material bindings, real decoded TXOB textures,
// real SOBJ normals & UV0 (+0x18), and the PICA200 2-stage TEV fragment combiner
// (Modulate + atmospheric fog + AlphaFunc discard).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "atbc_parser.h"
#include "cgfx_mtob_parser.h"
#include "cgfx_txob_decoder.h"
#include "nw4c_parser.h"
#include "pica200_rast.h"

using namespace smt4::pica;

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
    const size_t got = std::fread(out.data(), 1, out.size(), fp);
    std::fclose(fp);
    return got == out.size();
}

struct DecodedTex {
    std::vector<uint32_t> argb;
    Texture2D view{};
    char name[smt4::mtob::kMaxNameLen]{};
};

struct MeshSlice {
    uint32_t sobj_off = 0;
    size_t   vb_abs = 0;
    uint32_t v_cnt = 0;
    uint32_t v_stride = 0;
    bool     has_normal = false;
    bool     has_uv0 = false;
    size_t   idx_abs = 0;
    uint32_t idx_cnt = 0;
    uint32_t idx_elem_sz = 2;
    int      shape_index = -1;
    int      material_index = -1;
    int      tex_slot = -1;
    const char* mat_name = "<none>";
    const char* txob_name = "<none>";
};

static int ensure_decoded_txob(const uint8_t* cgfx,
                               size_t cgfx_sz,
                               const smt4::txob::TxobList& txlist,
                               const char* tx_name,
                               std::vector<DecodedTex>& cache) {
    if (!tx_name || tx_name[0] == '\0') return -1;
    for (size_t i = 0; i < cache.size(); ++i) {
        if (std::strcmp(cache[i].name, tx_name) == 0) return static_cast<int>(i);
    }
    const int idx = smt4::txob::find_txob(txlist, tx_name);
    if (idx < 0) return -1;
    const auto& info = txlist.entries[idx];
    DecodedTex dt{};
    dt.argb.assign(static_cast<size_t>(info.width) * static_cast<size_t>(info.height), 0u);
    if (!smt4::txob::decode_txob(cgfx, cgfx_sz, info, dt.argb.data(), dt.argb.size())) {
        return -1;
    }
    dt.view = { dt.argb.data(), static_cast<int>(info.width), static_cast<int>(info.height) };
    std::strncpy(dt.name, info.name, smt4::mtob::kMaxNameLen - 1u);
    dt.name[smt4::mtob::kMaxNameLen - 1u] = '\0';
    cache.push_back(std::move(dt));
    return static_cast<int>(cache.size() - 1u);
}

int main() {
    std::vector<uint8_t> data;
    if (!load_file("extracted/romfs/title/title_1.bam", data)) {
        std::printf("FAIL: could not read title/title_1.bam\n");
        return 1;
    }

    smt4::atbc::AtbcInfo atbc{};
    if (!smt4::atbc::parse_atbc(data.data(), data.size(), atbc)) {
        std::printf("FAIL: parse_atbc failed\n");
        return 1;
    }
    const uint8_t* cgfx = data.data() + atbc.cgfx_offset;
    const size_t cgfx_sz = atbc.cgfx_size;

    static smt4::mtob::CmdModelBindings bindings;
    if (!smt4::mtob::parse_cmdl_bindings(cgfx, cgfx_sz, bindings)) {
        std::printf("FAIL: parse_cmdl_bindings failed\n");
        return 1;
    }

    static smt4::txob::TxobList txlist;
    if (!smt4::txob::list_cgfx_txobs(cgfx, cgfx_sz, txlist)) {
        std::printf("FAIL: list_cgfx_txobs failed\n");
        return 1;
    }

    // Scan all geometry SOBJs using the exact general NW4C attr[0] offset formula.
    std::vector<MeshSlice> meshes;
    std::vector<DecodedTex> textures;
    float min_x = 0.0f, max_x = 0.0f, min_y = 0.0f, max_y = 0.0f, min_z = 0.0f, max_z = 0.0f;
    bool has_bbox = false;
    uint32_t uv_meshes = 0u;
    uint32_t exact_geom_bound = 0u;
    uint32_t exact_uv_bound = 0u;
    uint32_t total_tris = 0u;

    for (size_t off = 0x20u; off + 0x160u <= cgfx_sz; off += 4u) {
        if (std::memcmp(cgfx + off, "SOBJ", 4) != 0) continue;
        uint32_t idx_gl = 0, idx_cnt = 0, vb_sz = 0, v_stride = 0, attr_cnt = 0;
        int32_t idx_rel = 0, vb_rel = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0xC4u, idx_gl) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0xCCu, idx_cnt) ||
            !smt4::nw4c::read_i32_le(cgfx, cgfx_sz, off + 0xD0u, idx_rel)) continue;
        if ((idx_gl != 0x1401u && idx_gl != 0x1403u) || idx_cnt == 0u || idx_cnt > 100000u) continue;
        const int64_t ia64 = static_cast<int64_t>(off + 0xD0u) + static_cast<int64_t>(idx_rel);
        const size_t elem_sz = (idx_gl == 0x1401u) ? 1u : 2u;
        if (ia64 < 0 || static_cast<size_t>(ia64) > cgfx_sz ||
            static_cast<size_t>(idx_cnt) * elem_sz > cgfx_sz - static_cast<size_t>(ia64)) continue;

        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x104u, vb_sz) ||
            !smt4::nw4c::read_i32_le(cgfx, cgfx_sz, off + 0x108u, vb_rel) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x114u, v_stride) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x118u, attr_cnt)) continue;
        if (attr_cnt == 0u || attr_cnt > 8u || v_stride < 12u || vb_sz < v_stride) continue;
        const size_t a0 = off + 0x11Cu + static_cast<size_t>(attr_cnt) * 4u + 0x28u;
        uint32_t v_gl = 0, v_comps = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, a0, v_gl) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, a0 + 4u, v_comps) ||
            v_gl != 0x1406u || v_comps != 3u) continue;
        const int64_t va64 = static_cast<int64_t>(off + 0x108u) + static_cast<int64_t>(vb_rel);
        if (va64 < 0 || static_cast<size_t>(va64) > cgfx_sz ||
            static_cast<size_t>(vb_sz) > cgfx_sz - static_cast<size_t>(va64)) continue;

        const uint32_t v_cnt = vb_sz / v_stride;
        const size_t vb_abs = static_cast<size_t>(va64);
        for (uint32_t vi = 0; vi < v_cnt; ++vi) {
            float vx = 0.0f, vy = 0.0f, vz = 0.0f;
            std::memcpy(&vx, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 0u, 4);
            std::memcpy(&vy, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 4u, 4);
            std::memcpy(&vz, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 8u, 4);
            if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz)) continue;
            if (!has_bbox) { has_bbox = true; min_x = max_x = vx; min_y = max_y = vy; min_z = max_z = vz; }
            else {
                min_x = std::min(min_x, vx); max_x = std::max(max_x, vx);
                min_y = std::min(min_y, vy); max_y = std::max(max_y, vy);
                min_z = std::min(min_z, vz); max_z = std::max(max_z, vz);
            }
        }
        const bool has_norm = (v_stride >= 24u && attr_cnt >= 2u);
        const bool has_uv0 = (v_stride >= 32u && attr_cnt >= 3u);
        if (has_uv0) ++uv_meshes;

        MeshSlice ms{};
        ms.sobj_off = static_cast<uint32_t>(off);
        ms.vb_abs = vb_abs;
        ms.v_cnt = v_cnt;
        ms.v_stride = v_stride;
        ms.has_normal = has_norm;
        ms.has_uv0 = has_uv0;
        ms.idx_abs = static_cast<size_t>(ia64);
        ms.idx_cnt = idx_cnt;
        ms.idx_elem_sz = static_cast<uint32_t>(elem_sz);

        const int bind_idx = smt4::mtob::find_shape_binding(bindings, ms.sobj_off);
        if (bind_idx >= 0) {
            const auto& mb = bindings.meshes[bind_idx];
            ms.shape_index = static_cast<int>(mb.shape_index);
            ms.material_index = static_cast<int>(mb.material_index);
            if (mb.material_index < bindings.material_count) {
                const auto& mat = bindings.materials[mb.material_index];
                ms.mat_name = mat.material_name;
                if (mat.has_texture) {
                    const int slot = ensure_decoded_txob(cgfx, cgfx_sz, txlist, mat.txob_name, textures);
                    if (slot >= 0) {
                        ms.tex_slot = slot;
                        ms.txob_name = textures[static_cast<size_t>(slot)].name;
                        ++exact_geom_bound;
                        if (ms.has_uv0) ++exact_uv_bound;
                    }
                }
            }
        }

        std::printf("  shape[%02d] sobj=0x%06x v=%4u idx=%5u stride=%2u uv=%d -> MTOB[%02d] %-14s -> TXOB %s\n",
                    ms.shape_index, ms.sobj_off, ms.v_cnt, ms.idx_cnt, ms.v_stride,
                    ms.has_uv0 ? 1 : 0, ms.material_index, ms.mat_name, ms.txob_name);

        meshes.push_back(ms);
        total_tris += (idx_cnt / 3u);
    }

    if (textures.empty()) {
        std::printf("FAIL: decoded 0 referenced TXOB textures\n");
        return 1;
    }

    static constexpr int W = 400, H = 240;
    static uint32_t color[W * H]{};
    static float    depth[W * H]{};
    Framebuffer fb{ color, depth, W, H };
    clear_framebuffer(fb, 20, 14, 24, 1.0f);
    const uint32_t bg_sentinel = color[0];

    // 2-stage PICA200 TEV combiner: Modulate(Texture0, lit PrimaryColor) -> atmospheric fog lerp.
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
    pipe.stages[1].const_color = { 0.14f, 0.08f, 0.14f, 0.72f }; // 72% prev / 28% fog
    pipe.stages[1].src_a[0] = tev::TevSource::Previous;
    pipe.stages[1].combine_a = tev::TevCombine::Replace;

    pipe.alpha_test_enable = true;
    pipe.alpha_func = tev::AlphaFunc::Greater;
    pipe.alpha_ref = 16u;

    const float cx = 0.5f * (min_x + max_x);
    const float cy = 0.5f * (min_y + max_y);
    const float cz = 0.5f * (min_z + max_z);
    const float span = std::max({ max_x - min_x, max_y - min_y, max_z - min_z, 1.0f });
    const float scale = 1.0f / span;
    const float cyaw = 0.92f, syaw = 0.39f;
    const float cpit = 0.96f, spit = 0.28f;

    uint32_t submitted_tris = 0u;
    uint32_t shaded_px = 0u;

    for (size_t mi = 0; mi < meshes.size(); ++mi) {
        const auto& m = meshes[mi];
        const Texture2D* tex_ptr = (m.has_uv0 && m.tex_slot >= 0)
                                       ? &textures[static_cast<size_t>(m.tex_slot)].view
                                       : nullptr;
        for (uint32_t ti = 0; ti + 2u < m.idx_cnt; ti += 3u) {
            VertexOut vo[3]{};
            bool ok = true;
            for (int k = 0; k < 3; ++k) {
                const uint8_t* ip = cgfx + m.idx_abs + static_cast<size_t>(ti + k) * m.idx_elem_sz;
                const uint32_t vid = (m.idx_elem_sz == 1u) ? static_cast<uint32_t>(ip[0])
                                                           : static_cast<uint32_t>(ip[0] | (ip[1] << 8));
                if (vid >= m.v_cnt) { ok = false; break; }
                const uint8_t* vp = cgfx + m.vb_abs + static_cast<size_t>(vid) * m.v_stride;
                float vx = 0.0f, vy = 0.0f, vz = 0.0f;
                std::memcpy(&vx, vp + 0, 4); std::memcpy(&vy, vp + 4, 4); std::memcpy(&vz, vp + 8, 4);
                const float px = (vx - cx) * scale;
                const float py = (vy - cy) * scale;
                const float pz = (vz - cz) * scale;
                const float rx = px * cyaw + pz * syaw;
                const float rz = -px * syaw + pz * cyaw;
                const float ry = py * cpit - rz * spit;
                const float rz2 = py * spit + rz * cpit + 1.35f;
                if (rz2 < 0.05f) { ok = false; break; }
                vo[k].pos = { rx * 1.6f, ry * 2.66f, (rz2 - 0.5f) * 0.5f, rz2 };

                float lum = 0.85f;
                if (m.has_normal) {
                    float nx = 0.0f, ny = 0.0f, nz = 1.0f;
                    std::memcpy(&nx, vp + 12, 4); std::memcpy(&ny, vp + 16, 4); std::memcpy(&nz, vp + 20, 4);
                    lum = 0.35f + 0.65f * std::fabs(nx * 0.4f + ny * 0.7f + nz * 0.58f);
                }
                vo[k].col = { lum, lum * 0.94f, lum * 0.96f, 1.0f };

                if (m.has_uv0) {
                    float u = 0.0f, v = 0.0f;
                    std::memcpy(&u, vp + 24, 4); std::memcpy(&v, vp + 28, 4);
                    if (std::isfinite(u) && std::isfinite(v)) {
                        vo[k].uv = { u, v, 0.0f, 0.0f };
                    }
                }
            }
            if (!ok) continue;
            shaded_px += rasterize_triangle_tev(fb, vo[0], vo[1], vo[2], tex_ptr, pipe, WrapMode::Repeat, false, false);
            ++submitted_tris;
        }
    }

    uint32_t non_bg = 0u;
    for (int i = 0; i < W * H; ++i) {
        if (color[i] != bg_sentinel) ++non_bg;
    }

    const char* ppm = "build/agent-work/pc-host-link/title_1_textured_400x240.ppm";
    FILE* fp = std::fopen(ppm, "wb");
    if (fp) {
        std::fprintf(fp, "P6\n%d %d\n255\n", W, H);
        for (int i = 0; i < W * H; ++i) {
            const uint8_t rgb[3] = {
                static_cast<uint8_t>((color[i] >> 16) & 0xFFu),
                static_cast<uint8_t>((color[i] >> 8) & 0xFFu),
                static_cast<uint8_t>(color[i] & 0xFFu),
            };
            std::fwrite(rgb, 1, 3, fp);
        }
        std::fclose(fp);
    }

    if (submitted_tris < 5000u || non_bg < 10000u || exact_uv_bound != uv_meshes) {
        std::printf("FAIL: submitted_tris=%u non_bg=%u exact_uv_bound=%u/%u\n",
                    submitted_tris, non_bg, exact_uv_bound, uv_meshes);
        return 1;
    }

    std::printf("PASS: title_1_textured meshes=%zu uv_meshes=%u exact_uv_bound=%u/%u "
                "exact_geom_bound=%u/%zu txobs_decoded=%zu mtobs=%u tris=%u/%u "
                "non_bg_px=%u shaded_px=%u out=%s\n",
                meshes.size(), uv_meshes, exact_uv_bound, uv_meshes,
                exact_geom_bound, meshes.size(), textures.size(), bindings.material_count,
                submitted_tris, total_tris, non_bg, shaded_px, ppm);
    return 0;
}
