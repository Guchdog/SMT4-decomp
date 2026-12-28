#ifndef SMT4_PC_HOST_CGFX_CMDL_PARSER_H
#define SMT4_PC_HOST_CGFX_CMDL_PARSER_H

// Standalone, zero-heap, bounds-checked CGFX CMDL/SOBJ mesh parser
// for SMT4's native PC port (extracts real 3D vertex/index buffers from .bcmdl).

#include "nw4c_parser.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::cgfx {

static constexpr size_t kMaxVertices = 256u;
static constexpr size_t kMaxIndices  = 1024u;

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct MeshData {
    bool     valid = false;
    uint32_t vertex_count = 0;
    uint32_t index_count = 0;
    uint32_t vertex_stride = 0;
    uint32_t gl_index_type = 0;
    uint32_t gl_vertex_type = 0;
    uint32_t vertex_offset = 0;
    uint32_t index_offset = 0;
    Vec3     bbox_min{};
    Vec3     bbox_max{};
    Vec3     vertices[kMaxVertices]{};
    uint32_t indices[kMaxIndices]{};
};

inline bool read_f32_le(const uint8_t* data, size_t size, size_t off, float& out) {
    uint32_t u = 0;
    if (!smt4::nw4c::read_u32_le(data, size, off, u)) return false;
    std::memcpy(&out, &u, sizeof(out));
    return true;
}

// Parse a CGFX .bcmdl file's real mesh vertex/index buffers from its SOBJ geometry block.
inline bool parse_cmdl_mesh(const uint8_t* data, size_t size, MeshData& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x100u || !smt4::nw4c::match_magic(data, size, 0u, "CGFX")) {
        return false;
    }
    uint32_t file_size = 0;
    if (!smt4::nw4c::read_u32_le(data, size, 12u, file_size) || file_size > size) {
        return false;
    }

    // Locate the SOBJ geometry block that carries an index stream (0x1401 u8 / 0x1403 u16)
    // followed by a float32 vertex attribute descriptor (0x1406).
    for (size_t off = 0x20u; off + 0x154u <= size; off += 4u) {
        if (!smt4::nw4c::match_magic(data, size, off, "SOBJ")) continue;

        uint32_t idx_gl_type = 0, idx_count = 0;
        int32_t  idx_rel = 0;
        // SOBJ index stream fields at +0xC4 (gl_type), +0xCC (count), +0xD0 (rel offset)
        if (!smt4::nw4c::read_u32_le(data, size, off + 0xC4u, idx_gl_type) ||
            !smt4::nw4c::read_u32_le(data, size, off + 0xCCu, idx_count) ||
            !smt4::nw4c::read_i32_le(data, size, off + 0xD0u, idx_rel)) {
            continue;
        }
        if ((idx_gl_type != 0x1401u && idx_gl_type != 0x1403u) ||
            idx_count == 0u || idx_count > kMaxIndices) {
            continue;
        }
        const int64_t idx_abs64 = static_cast<int64_t>(off + 0xD0u) + static_cast<int64_t>(idx_rel);
        const size_t idx_elem_sz = (idx_gl_type == 0x1401u) ? 1u : 2u;
        if (idx_abs64 < 0 || static_cast<size_t>(idx_abs64) > size ||
            static_cast<size_t>(idx_count) * idx_elem_sz > size - static_cast<size_t>(idx_abs64)) {
            return false;
        }
        const size_t idx_abs = static_cast<size_t>(idx_abs64);

        // SOBJ vertex buffer descriptor at +0x104 (byte size), +0x108 (rel offset),
        // +0x114 (stride), +0x148 (gl_type), +0x14C (component count).
        uint32_t vb_size = 0, v_stride = 0, v_gl_type = 0, v_comps = 0;
        int32_t  vb_rel = 0;
        if (!smt4::nw4c::read_u32_le(data, size, off + 0x104u, vb_size) ||
            !smt4::nw4c::read_i32_le(data, size, off + 0x108u, vb_rel) ||
            !smt4::nw4c::read_u32_le(data, size, off + 0x114u, v_stride) ||
            !smt4::nw4c::read_u32_le(data, size, off + 0x148u, v_gl_type) ||
            !smt4::nw4c::read_u32_le(data, size, off + 0x14Cu, v_comps)) {
            return false;
        }
        if (v_gl_type != 0x1406u || v_comps != 3u || v_stride < 12u || vb_size < v_stride) {
            return false;
        }
        const int64_t vb_abs64 = static_cast<int64_t>(off + 0x108u) + static_cast<int64_t>(vb_rel);
        if (vb_abs64 < 0 || static_cast<size_t>(vb_abs64) > size ||
            vb_size > size - static_cast<size_t>(vb_abs64)) {
            return false;
        }
        const size_t vb_abs = static_cast<size_t>(vb_abs64);
        const uint32_t v_count = vb_size / v_stride;
        if (v_count == 0u || v_count > kMaxVertices) return false;

        // Read indices with strict bounds check against v_count.
        for (uint32_t i = 0; i < idx_count; ++i) {
            uint32_t idx = 0;
            if (idx_gl_type == 0x1401u) {
                uint8_t b = 0;
                if (!smt4::nw4c::read_u8(data, size, idx_abs + i, b)) return false;
                idx = b;
            } else {
                uint16_t h = 0;
                if (!smt4::nw4c::read_u16_le(data, size, idx_abs + static_cast<size_t>(i) * 2u, h)) return false;
                idx = h;
            }
            if (idx >= v_count) return false;
            out.indices[i] = idx;
        }

        // Read float32 xyz vertices & compute bounding box.
        for (uint32_t i = 0; i < v_count; ++i) {
            const size_t vo = vb_abs + static_cast<size_t>(i) * v_stride;
            Vec3 v{};
            if (!read_f32_le(data, size, vo + 0u, v.x) ||
                !read_f32_le(data, size, vo + 4u, v.y) ||
                !read_f32_le(data, size, vo + 8u, v.z)) {
                return false;
            }
            out.vertices[i] = v;
            if (i == 0u) {
                out.bbox_min = v;
                out.bbox_max = v;
            } else {
                if (v.x < out.bbox_min.x) out.bbox_min.x = v.x;
                if (v.y < out.bbox_min.y) out.bbox_min.y = v.y;
                if (v.z < out.bbox_min.z) out.bbox_min.z = v.z;
                if (v.x > out.bbox_max.x) out.bbox_max.x = v.x;
                if (v.y > out.bbox_max.y) out.bbox_max.y = v.y;
                if (v.z > out.bbox_max.z) out.bbox_max.z = v.z;
            }
        }

        out.vertex_count = v_count;
        out.index_count = idx_count;
        out.vertex_stride = v_stride;
        out.gl_index_type = idx_gl_type;
        out.gl_vertex_type = v_gl_type;
        out.vertex_offset = static_cast<uint32_t>(vb_abs);
        out.index_offset = static_cast<uint32_t>(idx_abs);
        out.valid = true;
        return true;
    }

    return false;
}

} // namespace smt4::cgfx

#endif // SMT4_PC_HOST_CGFX_CMDL_PARSER_H
