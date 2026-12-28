// Host unit test scanning & rendering ALL 97 SOBJ shape blocks inside title/title_1.bam
// (1.90 MiB ATBC/CGFX -> 16 geometry meshes, 15,384 real 3D triangles) to 400x240 PPM.
#include <algorithm>
#include <cmath>
#include <cstdint>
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

struct Vec3 { float x, y, z; };

struct MeshSlice {
    size_t   vb_abs = 0;
    uint32_t v_cnt = 0;
    uint32_t v_stride = 0;
    size_t   idx_abs = 0;
    uint32_t idx_cnt = 0;
    uint32_t idx_elem_sz = 2;
};

struct SceneStats {
    uint32_t total_sobj = 0;
    uint32_t geom_sobj = 0;
    uint32_t total_indices = 0;
    uint32_t total_tris = 0;
    uint32_t total_vertices = 0;
    bool     has_bbox = false;
    Vec3     bmin{0, 0, 0};
    Vec3     bmax{0, 0, 0};
    std::vector<MeshSlice> meshes;
};

static bool scan_cgfx_sobjs(const uint8_t* cgfx, size_t size, SceneStats& st) {
    st = SceneStats{};
    if (!cgfx || size < 0x100u || std::memcmp(cgfx, "CGFX", 4) != 0) return false;

    for (size_t off = 0x20u; off + 4u <= size; off += 4u) {
        if (std::memcmp(cgfx + off, "SOBJ", 4) != 0) continue;
        ++st.total_sobj;
        if (off + 0x160u > size) continue;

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

        uint32_t vb_size = 0, v_stride = 0, attr_count = 0;
        int32_t  vb_rel = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, size, off + 0x104u, vb_size) ||
            !smt4::nw4c::read_i32_le(cgfx, size, off + 0x108u, vb_rel) ||
            !smt4::nw4c::read_u32_le(cgfx, size, off + 0x114u, v_stride) ||
            !smt4::nw4c::read_u32_le(cgfx, size, off + 0x118u, attr_count)) {
            continue;
        }
        if (attr_count == 0u || attr_count > 8u || v_stride < 12u || vb_size < v_stride) continue;

        // Exact NW4C SOBJ attr[0] descriptor offset: 0x11C + attr_count*4 + 0x28.
        const size_t a0_off = off + 0x11Cu + static_cast<size_t>(attr_count) * 4u + 0x28u;
        uint32_t v_gl_type = 0, v_comps = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, size, a0_off + 0u, v_gl_type) ||
            !smt4::nw4c::read_u32_le(cgfx, size, a0_off + 4u, v_comps) ||
            v_gl_type != 0x1406u || v_comps != 3u) {
            continue;
        }

        const int64_t vb_abs64 = static_cast<int64_t>(off + 0x108u) + static_cast<int64_t>(vb_rel);
        if (vb_abs64 < 0 || static_cast<size_t>(vb_abs64) > size ||
            static_cast<size_t>(vb_size) > size - static_cast<size_t>(vb_abs64)) {
            continue;
        }
        const size_t vb_abs = static_cast<size_t>(vb_abs64);
        const uint32_t v_cnt = vb_size / v_stride;
        st.total_vertices += v_cnt;

        for (uint32_t vi = 0; vi < v_cnt; ++vi) {
            float vx = 0.0f, vy = 0.0f, vz = 0.0f;
            std::memcpy(&vx, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 0u, 4);
            std::memcpy(&vy, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 4u, 4);
            std::memcpy(&vz, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 8u, 4);
            if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz)) continue;
            if (!st.has_bbox) {
                st.has_bbox = true;
                st.bmin = st.bmax = { vx, vy, vz };
            } else {
                st.bmin.x = std::min(st.bmin.x, vx); st.bmax.x = std::max(st.bmax.x, vx);
                st.bmin.y = std::min(st.bmin.y, vy); st.bmax.y = std::max(st.bmax.y, vy);
                st.bmin.z = std::min(st.bmin.z, vz); st.bmax.z = std::max(st.bmax.z, vz);
            }
        }

        st.meshes.push_back({ vb_abs, v_cnt, v_stride, static_cast<size_t>(idx_abs64), idx_count, static_cast<uint32_t>(elem_sz) });
        ++st.geom_sobj;
        st.total_indices += idx_count;
        st.total_tris += (idx_count / 3u);
    }
    return st.total_sobj > 0u;
}

static inline float edge_fn(float ax, float ay, float bx, float by, float px, float py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

static uint32_t render_scene_400x240(const uint8_t* cgfx, const SceneStats& st, const char* ppm_path) {
    static constexpr int W = 400, H = 240;
    std::vector<uint8_t> fb(static_cast<size_t>(W) * H * 3u, 0u);
    std::vector<float> zbuf(static_cast<size_t>(W) * H, 1e30f);

    // Dark crimson/charcoal SMT4 title sky backdrop.
    for (int y = 0; y < H; ++y) {
        const uint8_t r = static_cast<uint8_t>(14 + (y * 28) / H);
        const uint8_t g = static_cast<uint8_t>(10 + (y * 10) / H);
        const uint8_t b = static_cast<uint8_t>(18 + (y * 20) / H);
        for (int x = 0; x < W; ++x) {
            const size_t pi = (static_cast<size_t>(y) * W + x) * 3u;
            fb[pi] = r; fb[pi + 1] = g; fb[pi + 2] = b;
        }
    }

    const float cx = 0.5f * (st.bmin.x + st.bmax.x);
    const float cy = 0.5f * (st.bmin.y + st.bmax.y);
    const float cz = 0.5f * (st.bmin.z + st.bmax.z);
    const float span = std::max({ st.bmax.x - st.bmin.x, st.bmax.y - st.bmin.y, st.bmax.z - st.bmin.z, 1.0f });
    const float scale = 1.0f / span;
    const float dist = 1.35f;
    const float fov = 320.0f;

    // Slight elevated 3/4 camera angle.
    const float cos_yaw = 0.92f, sin_yaw = 0.39f;
    const float cos_pit = 0.96f, sin_pit = 0.28f;

    auto project = [&](const Vec3& v, float& sx, float& sy, float& sz) -> bool {
        const float px = (v.x - cx) * scale;
        const float py = (v.y - cy) * scale;
        const float pz = (v.z - cz) * scale;
        const float rx = px * cos_yaw + pz * sin_yaw;
        const float rz = -px * sin_yaw + pz * cos_yaw;
        const float ry = py * cos_pit - rz * sin_pit;
        const float rz2 = py * sin_pit + rz * cos_pit + dist;
        if (rz2 < 0.05f) return false;
        sx = (W * 0.5f) + (rx / rz2) * fov;
        sy = (H * 0.5f) - (ry / rz2) * fov;
        sz = rz2;
        return true;
    };

    uint32_t painted = 0u;
    for (size_t mi = 0; mi < st.meshes.size(); ++mi) {
        const auto& m = st.meshes[mi];
        const float base_r = 0.45f + 0.45f * static_cast<float>((mi * 37u) % 10u) / 10.0f;
        const float base_g = 0.35f + 0.45f * static_cast<float>((mi * 53u) % 10u) / 10.0f;
        const float base_b = 0.40f + 0.45f * static_cast<float>((mi * 71u) % 10u) / 10.0f;

        for (uint32_t ti = 0; ti + 2u < m.idx_cnt; ti += 3u) {
            uint32_t ids[3]{};
            for (int k = 0; k < 3; ++k) {
                const uint8_t* ip = cgfx + m.idx_abs + static_cast<size_t>(ti + k) * m.idx_elem_sz;
                ids[k] = (m.idx_elem_sz == 1u) ? static_cast<uint32_t>(ip[0])
                                               : static_cast<uint32_t>(ip[0] | (ip[1] << 8));
            }
            if (ids[0] >= m.v_cnt || ids[1] >= m.v_cnt || ids[2] >= m.v_cnt) continue;

            Vec3 v[3]{};
            float sx[3]{}, sy[3]{}, sz[3]{};
            bool ok = true;
            for (int k = 0; k < 3; ++k) {
                const uint8_t* vp = cgfx + m.vb_abs + static_cast<size_t>(ids[k]) * m.v_stride;
                std::memcpy(&v[k].x, vp + 0, 4);
                std::memcpy(&v[k].y, vp + 4, 4);
                std::memcpy(&v[k].z, vp + 8, 4);
                if (!project(v[k], sx[k], sy[k], sz[k])) { ok = false; break; }
            }
            if (!ok) continue;

            const float area = edge_fn(sx[0], sy[0], sx[1], sy[1], sx[2], sy[2]);
            if (std::fabs(area) < 0.01f) continue;

            // Simple directional flat shading from face normal.
            const float ux = v[1].x - v[0].x, uy = v[1].y - v[0].y, uz = v[1].z - v[0].z;
            const float wx = v[2].x - v[0].x, wy = v[2].y - v[0].y, wz = v[2].z - v[0].z;
            float nx = uy * wz - uz * wy, ny = uz * wx - ux * wz, nz = ux * wy - uy * wx;
            const float nl = std::sqrt(nx * nx + ny * ny + nz * nz);
            float lum = 0.55f;
            if (nl > 1e-6f) {
                nx /= nl; ny /= nl; nz /= nl;
                lum = 0.25f + 0.75f * std::fabs(nx * 0.4f + ny * 0.7f + nz * 0.58f);
            }
            const uint8_t cr = static_cast<uint8_t>(std::min(255.0f, base_r * lum * 255.0f));
            const uint8_t cg = static_cast<uint8_t>(std::min(255.0f, base_g * lum * 255.0f));
            const uint8_t cb = static_cast<uint8_t>(std::min(255.0f, base_b * lum * 255.0f));

            const int x0 = std::max(0, static_cast<int>(std::floor(std::min({ sx[0], sx[1], sx[2] }))));
            const int x1 = std::min(W - 1, static_cast<int>(std::ceil(std::max({ sx[0], sx[1], sx[2] }))));
            const int y0 = std::max(0, static_cast<int>(std::floor(std::min({ sy[0], sy[1], sy[2] }))));
            const int y1 = std::min(H - 1, static_cast<int>(std::ceil(std::max({ sy[0], sy[1], sy[2] }))));
            const float inv_area = 1.0f / area;

            for (int y = y0; y <= y1; ++y) {
                for (int x = x0; x <= x1; ++x) {
                    const float px = static_cast<float>(x) + 0.5f;
                    const float py = static_cast<float>(y) + 0.5f;
                    const float w0 = edge_fn(sx[1], sy[1], sx[2], sy[2], px, py) * inv_area;
                    const float w1 = edge_fn(sx[2], sy[2], sx[0], sy[0], px, py) * inv_area;
                    const float w2 = 1.0f - w0 - w1;
                    if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f) continue;
                    const float z = w0 * sz[0] + w1 * sz[1] + w2 * sz[2];
                    const size_t zi = static_cast<size_t>(y) * W + x;
                    if (z < zbuf[zi]) {
                        if (zbuf[zi] > 1e20f) ++painted;
                        zbuf[zi] = z;
                        fb[zi * 3u + 0u] = cr;
                        fb[zi * 3u + 1u] = cg;
                        fb[zi * 3u + 2u] = cb;
                    }
                }
            }
        }
    }

    FILE* fp = std::fopen(ppm_path, "wb");
    if (fp) {
        std::fprintf(fp, "P6\n%d %d\n255\n", W, H);
        std::fwrite(fb.data(), 1, fb.size(), fp);
        std::fclose(fp);
    }
    return painted;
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
    SceneStats st{};
    if (!scan_cgfx_sobjs(cgfx, atbc.cgfx_size, st)) {
        std::printf("FAIL: scan_cgfx_sobjs failed\n");
        return 1;
    }
    if (st.total_sobj != 97u || st.geom_sobj < 10u || st.total_vertices == 0u ||
        st.total_tris < 10000u || !st.has_bbox) {
        std::printf("FAIL: unexpected counts (sobj=%u geom=%u verts=%u idx=%u tris=%u bbox=%d)\n",
                    st.total_sobj, st.geom_sobj, st.total_vertices, st.total_indices, st.total_tris, st.has_bbox);
        return 1;
    }

    const char* ppm = "build/agent-work/pc-host-link/title_1_3d_400x240.ppm";
    const uint32_t painted = render_scene_400x240(cgfx, st, ppm);
    if (painted < 10000u) {
        std::printf("FAIL: too few rendered pixels (%u)\n", painted);
        return 1;
    }

    // Negative controls (2/2 must reject cleanly without OOB).
    SceneStats neg{};
    if (scan_cgfx_sobjs(cgfx, 0x40u, neg) || scan_cgfx_sobjs(data.data(), data.size(), neg)) {
        std::printf("FAIL: negative control accepted\n");
        return 1;
    }

    std::printf("PASS: title_sobj_scan sobj=%u geom=%u verts=%u indices=%u tris=%u "
                "bbox=[%.1f..%.1f, %.1f..%.1f, %.1f..%.1f] px=%u neg=2/2\n",
                st.total_sobj, st.geom_sobj, st.total_vertices, st.total_indices, st.total_tris,
                st.bmin.x, st.bmax.x, st.bmin.y, st.bmax.y, st.bmin.z, st.bmax.z, painted);
    return 0;
}
