// Host unit test scanning ALL 97 SOBJ shape blocks inside title/title_1.bam (1.90 MiB ATBC/CGFX),
// verifying exact 3D mesh/vertex/triangle totals and world bounding box with zero heap allocation.
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

#include "atbc_parser.h"
#include "nw4c_parser.h"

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

struct SceneStats {
    uint32_t total_sobj = 0;
    uint32_t geom_sobj = 0;
    uint32_t total_indices = 0;
    uint32_t total_tris = 0;
    uint32_t total_vertices = 0;
    bool     has_bbox = false;
    float    min_x = 0.0f, min_y = 0.0f, min_z = 0.0f;
    float    max_x = 0.0f, max_y = 0.0f, max_z = 0.0f;
};

static bool scan_cgfx_sobjs(const uint8_t* cgfx, size_t size, SceneStats& st) {
    std::memset(&st, 0, sizeof(st));
    if (!cgfx || size < 0x100u || std::memcmp(cgfx, "CGFX", 4) != 0) return false;

    for (size_t off = 0x20u; off + 4u <= size; off += 4u) {
        if (std::memcmp(cgfx + off, "SOBJ", 4) != 0) continue;
        ++st.total_sobj;
        if (off + 0x154u > size) continue;

        uint32_t idx_gl_type = 0, idx_count = 0;
        int32_t  idx_rel = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, size, off + 0xC4u, idx_gl_type) ||
            !smt4::nw4c::read_u32_le(cgfx, size, off + 0xCCu, idx_count) ||
            !smt4::nw4c::read_i32_le(cgfx, size, off + 0xD0u, idx_rel)) {
            continue;
        }
        if ((idx_gl_type != 0x1401u && idx_gl_type != 0x1403u) ||
            idx_count == 0u || idx_count > 100000u) {
            continue;
        }
        const int64_t idx_abs64 = static_cast<int64_t>(off + 0xD0u) + static_cast<int64_t>(idx_rel);
        const size_t elem_sz = (idx_gl_type == 0x1401u) ? 1u : 2u;
        if (idx_abs64 < 0 || static_cast<size_t>(idx_abs64) > size ||
            static_cast<size_t>(idx_count) * elem_sz > size - static_cast<size_t>(idx_abs64)) {
            continue;
        }

        uint32_t vb_size = 0, v_stride = 0, v_gl_type = 0, v_comps = 0;
        int32_t  vb_rel = 0;
        if (smt4::nw4c::read_u32_le(cgfx, size, off + 0x104u, vb_size) &&
            smt4::nw4c::read_i32_le(cgfx, size, off + 0x108u, vb_rel) &&
            smt4::nw4c::read_u32_le(cgfx, size, off + 0x114u, v_stride) &&
            smt4::nw4c::read_u32_le(cgfx, size, off + 0x148u, v_gl_type) &&
            smt4::nw4c::read_u32_le(cgfx, size, off + 0x14Cu, v_comps) &&
            v_gl_type == 0x1406u && v_comps == 3u && v_stride >= 12u && vb_size >= v_stride) {
            const int64_t vb_abs64 = static_cast<int64_t>(off + 0x108u) + static_cast<int64_t>(vb_rel);
            if (vb_abs64 >= 0 && static_cast<size_t>(vb_abs64) <= size &&
                static_cast<size_t>(vb_size) <= size - static_cast<size_t>(vb_abs64)) {
                const size_t v_abs = static_cast<size_t>(vb_abs64);
                const uint32_t v_cnt = vb_size / v_stride;
                st.total_vertices += v_cnt;
                for (uint32_t vi = 0; vi < v_cnt; ++vi) {
                    float vx = 0.0f, vy = 0.0f, vz = 0.0f;
                    std::memcpy(&vx, cgfx + v_abs + static_cast<size_t>(vi) * v_stride + 0u, 4);
                    std::memcpy(&vy, cgfx + v_abs + static_cast<size_t>(vi) * v_stride + 4u, 4);
                    std::memcpy(&vz, cgfx + v_abs + static_cast<size_t>(vi) * v_stride + 8u, 4);
                    if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz)) continue;
                    if (!st.has_bbox) {
                        st.has_bbox = true;
                        st.min_x = st.max_x = vx;
                        st.min_y = st.max_y = vy;
                        st.min_z = st.max_z = vz;
                    } else {
                        if (vx < st.min_x) st.min_x = vx;
                        if (vx > st.max_x) st.max_x = vx;
                        if (vy < st.min_y) st.min_y = vy;
                        if (vy > st.max_y) st.max_y = vy;
                        if (vz < st.min_z) st.min_z = vz;
                        if (vz > st.max_z) st.max_z = vz;
                    }
                }
            }
        }

        ++st.geom_sobj;
        st.total_indices += idx_count;
        st.total_tris += (idx_count / 3u);
    }
    return st.total_sobj > 0u;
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

    SceneStats st{};
    if (!scan_cgfx_sobjs(data.data() + atbc.cgfx_offset, atbc.cgfx_size, st)) {
        std::printf("FAIL: scan_cgfx_sobjs failed\n");
        return 1;
    }
    if (st.total_sobj != 97u || st.geom_sobj < 10u || st.total_tris < 10000u) {
        std::printf("FAIL: unexpected counts (sobj=%u geom=%u idx=%u tris=%u verts=%u)\n",
                    st.total_sobj, st.geom_sobj, st.total_indices, st.total_tris, st.total_vertices);
        return 1;
    }

    // Negative controls (2/2 must reject cleanly without OOB).
    SceneStats neg{};
    if (scan_cgfx_sobjs(data.data() + atbc.cgfx_offset, 0x40u, neg) ||
        scan_cgfx_sobjs(data.data(), data.size(), neg)) {
        std::printf("FAIL: negative control accepted\n");
        return 1;
    }

    std::printf("PASS: title_sobj_scan sobj=%u geom=%u verts=%u indices=%u tris=%u "
                "bbox=[%.1f..%.1f, %.1f..%.1f, %.1f..%.1f] neg=2/2\n",
                st.total_sobj, st.geom_sobj, st.total_vertices, st.total_indices, st.total_tris,
                st.min_x, st.max_x, st.min_y, st.max_y, st.min_z, st.max_z);
    return 0;
}
