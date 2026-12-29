#ifndef SMT4_PC_HOST_CGFX_MTOB_PARSER_H
#define SMT4_PC_HOST_CGFX_MTOB_PARSER_H

// Zero-heap parser for NW4C CGFX CMDL material (MTOB -> TXOB) and mesh-to-shape
// bindings. Uses self-relative signed 32-bit offsets throughout and validates
// every pointer against the CGFX buffer bounds.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "nw4c_parser.h"

namespace smt4::mtob {

static constexpr size_t kMaxMaterials = 64;
static constexpr size_t kMaxMeshes = 128;
static constexpr size_t kMaxNameLen = 48;

struct MaterialBinding {
    uint32_t mtob_offset = 0;
    uint32_t tex_mapper_offset = 0;
    uint32_t txob_offset = 0;
    bool     has_texture = false;
    char     material_name[kMaxNameLen]{};
    char     txob_name[kMaxNameLen]{};
};

struct MeshBinding {
    uint32_t mesh_offset = 0;
    uint32_t shape_index = 0;
    uint32_t shape_offset = 0;       // start of shape record (flags word)
    uint32_t shape_magic_offset = 0; // shape_offset + 4 when "SOBJ" is there
    uint32_t material_index = 0;
};

struct CmdModelBindings {
    uint32_t cmdl_offset = 0;
    uint32_t material_count = 0;
    uint32_t mesh_count = 0;
    uint32_t shape_count = 0;
    MaterialBinding materials[kMaxMaterials]{};
    MeshBinding     meshes[kMaxMeshes]{};
};

inline bool read_rel_u32(const uint8_t* buf, size_t size, size_t field_off, uint32_t& out_abs) {
    int32_t rel = 0;
    if (!nw4c::read_i32_le(buf, size, field_off, rel)) return false;
    if (rel == 0) {
        out_abs = 0;
        return true;
    }
    const int64_t target = static_cast<int64_t>(field_off) + static_cast<int64_t>(rel);
    if (target < 0 || static_cast<size_t>(target) >= size) return false;
    out_abs = static_cast<uint32_t>(target);
    return true;
}

inline void copy_cstr(const uint8_t* buf, size_t size, uint32_t off, char out[kMaxNameLen]) {
    out[0] = '\0';
    if (off == 0 || off >= size) return;
    size_t i = 0;
    while (i + 1u < kMaxNameLen && off + i < size) {
        const uint8_t c = buf[off + i];
        if (c == 0) break;
        out[i] = static_cast<char>(c);
        ++i;
    }
    out[i] = '\0';
}

inline int find_shape_binding(const CmdModelBindings& b, uint32_t sobj_magic_off) {
    for (uint32_t i = 0; i < b.mesh_count; ++i) {
        if (b.meshes[i].shape_magic_offset == sobj_magic_off ||
            b.meshes[i].shape_offset == sobj_magic_off) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Parses the first CMDL in the CGFX DATA section.
inline bool parse_cmdl_bindings(const uint8_t* cgfx, size_t cgfx_sz, CmdModelBindings& out) {
    std::memset(&out, 0, sizeof(out));
    if (!cgfx || cgfx_sz < 0x40u) return false;
    if (std::memcmp(cgfx, "CGFX", 4) != 0) return false;
    // DATA section starts at 0x14; models (count, rel_dict) sit at DATA + 0x08.
    const size_t data_sec = 0x14u;
    if (std::memcmp(cgfx + data_sec, "DATA", 4) != 0) return false;

    uint32_t models_cnt = 0;
    uint32_t models_dict = 0;
    if (!nw4c::read_u32_le(cgfx, cgfx_sz, data_sec + 0x08u, models_cnt) ||
        !read_rel_u32(cgfx, cgfx_sz, data_sec + 0x0Cu, models_dict)) {
        return false;
    }
    if (models_cnt == 0 || models_dict == 0 || models_dict + 0x2Cu > cgfx_sz) return false;
    if (std::memcmp(cgfx + models_dict, "DICT", 4) != 0) return false;

    uint32_t cmdl = 0;
    if (!read_rel_u32(cgfx, cgfx_sz, models_dict + 0x1Cu + 0x0Cu, cmdl)) return false;
    if (cmdl == 0 || cmdl + 0xCCu > cgfx_sz) return false;
    if (std::memcmp(cgfx + cmdl + 4u, "CMDL", 4) != 0) return false;

    uint32_t mesh_cnt = 0, mesh_tbl = 0;
    uint32_t mat_cnt = 0, mtob_dict = 0;
    uint32_t shape_cnt = 0, shape_tbl = 0;
    if (!nw4c::read_u32_le(cgfx, cgfx_sz, cmdl + 0xB4u, mesh_cnt) ||
        !read_rel_u32(cgfx, cgfx_sz, cmdl + 0xB8u, mesh_tbl) ||
        !nw4c::read_u32_le(cgfx, cgfx_sz, cmdl + 0xBCu, mat_cnt) ||
        !read_rel_u32(cgfx, cgfx_sz, cmdl + 0xC0u, mtob_dict) ||
        !nw4c::read_u32_le(cgfx, cgfx_sz, cmdl + 0xC4u, shape_cnt) ||
        !read_rel_u32(cgfx, cgfx_sz, cmdl + 0xC8u, shape_tbl)) {
        return false;
    }
    if (mtob_dict == 0 || mtob_dict + 0x1Cu > cgfx_sz ||
        std::memcmp(cgfx + mtob_dict, "DICT", 4) != 0) {
        return false;
    }
    uint32_t dict_cnt = 0;
    if (!nw4c::read_u32_le(cgfx, cgfx_sz, mtob_dict + 8u, dict_cnt)) return false;
    if (dict_cnt > kMaxMaterials) dict_cnt = static_cast<uint32_t>(kMaxMaterials);
    if (mtob_dict + 0x1Cu + static_cast<size_t>(dict_cnt) * 0x10u > cgfx_sz) return false;

    out.cmdl_offset = cmdl;
    out.material_count = dict_cnt;
    out.shape_count = shape_cnt;

    for (uint32_t i = 0; i < dict_cnt; ++i) {
        const size_t e = mtob_dict + 0x1Cu + static_cast<size_t>(i) * 0x10u;
        uint32_t name_off = 0, obj_off = 0;
        if (!read_rel_u32(cgfx, cgfx_sz, e + 0x08u, name_off) ||
            !read_rel_u32(cgfx, cgfx_sz, e + 0x0Cu, obj_off)) {
            continue;
        }
        MaterialBinding& mb = out.materials[i];
        mb.mtob_offset = obj_off;
        copy_cstr(cgfx, cgfx_sz, name_off, mb.material_name);

        // TextureMapper[0] lives at MTOB + 0x2E0; some materials (e.g. atlus_black)
        // have an empty/non-pointer field here, so validate strictly against cgfx_sz.
        uint32_t tm = 0;
        if (obj_off != 0 && obj_off + 0x2E4u <= cgfx_sz &&
            read_rel_u32(cgfx, cgfx_sz, obj_off + 0x2E0u, tm) &&
            tm != 0 && tm + 0x1Cu <= cgfx_sz) {
            mb.tex_mapper_offset = tm;
            uint32_t tx_ref = 0;
            if (read_rel_u32(cgfx, cgfx_sz, tm + 0x18u, tx_ref) &&
                tx_ref != 0 && tx_ref + 0x10u <= cgfx_sz) {
                if (std::memcmp(cgfx + tx_ref, "TXOB", 4) == 0) {
                    mb.txob_offset = tx_ref;
                    uint32_t tx_name_off = 0;
                    if (read_rel_u32(cgfx, cgfx_sz, tx_ref + 0x0Cu, tx_name_off) && tx_name_off != 0) {
                        copy_cstr(cgfx, cgfx_sz, tx_name_off, mb.txob_name);
                        mb.has_texture = (mb.txob_name[0] != '\0');
                    }
                } else {
                    copy_cstr(cgfx, cgfx_sz, tx_ref, mb.txob_name);
                    mb.has_texture = (mb.txob_name[0] != '\0');
                }
            }
        }
    }

    if (mesh_tbl == 0 || shape_tbl == 0) return false;
    if (mesh_cnt > kMaxMeshes) mesh_cnt = static_cast<uint32_t>(kMaxMeshes);
    if (mesh_tbl + static_cast<size_t>(mesh_cnt) * 4u > cgfx_sz) return false;

    uint32_t parsed_meshes = 0;
    for (uint32_t i = 0; i < mesh_cnt; ++i) {
        uint32_t mo = 0;
        if (!read_rel_u32(cgfx, cgfx_sz, mesh_tbl + static_cast<size_t>(i) * 4u, mo) ||
            mo == 0 || mo + 0x20u > cgfx_sz) {
            continue;
        }
        uint32_t shp_idx = 0, mat_idx = 0;
        if (!nw4c::read_u32_le(cgfx, cgfx_sz, mo + 0x18u, shp_idx) ||
            !nw4c::read_u32_le(cgfx, cgfx_sz, mo + 0x1Cu, mat_idx)) {
            continue;
        }
        uint32_t so = 0;
        if (shp_idx < shape_cnt &&
            shape_tbl + static_cast<size_t>(shp_idx + 1u) * 4u <= cgfx_sz) {
            read_rel_u32(cgfx, cgfx_sz, shape_tbl + static_cast<size_t>(shp_idx) * 4u, so);
        }
        MeshBinding& m = out.meshes[parsed_meshes++];
        m.mesh_offset = mo;
        m.shape_index = shp_idx;
        m.shape_offset = so;
        m.shape_magic_offset = (so != 0 && so + 8u <= cgfx_sz && std::memcmp(cgfx + so + 4u, "SOBJ", 4) == 0)
                                   ? (so + 4u)
                                   : so;
        m.material_index = mat_idx;
    }
    out.mesh_count = parsed_meshes;
    return out.material_count > 0 && out.mesh_count > 0;
}

} // namespace smt4::mtob

#endif // SMT4_PC_HOST_CGFX_MTOB_PARSER_H
