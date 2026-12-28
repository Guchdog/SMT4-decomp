#ifndef SMT4_PC_HOST_NW4C_PARSER_H
#define SMT4_PC_HOST_NW4C_PARSER_H

// Standalone, zero-dependency, bounds-checked NW4C DVLB (SHBIN) and CGFX parser
// for SMT4's native PC port (no heap allocation, safe inside host_main.cpp).

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::nw4c {

inline bool read_u8(const uint8_t* data, size_t size, size_t off, uint8_t& out) {
    if (!data || off + 1u > size || off + 1u < off) return false;
    out = data[off];
    return true;
}

inline bool read_u16_le(const uint8_t* data, size_t size, size_t off, uint16_t& out) {
    if (!data || off + 2u > size || off + 2u < off) return false;
    out = static_cast<uint16_t>(data[off]) |
          (static_cast<uint16_t>(data[off + 1u]) << 8);
    return true;
}

inline bool read_u32_le(const uint8_t* data, size_t size, size_t off, uint32_t& out) {
    if (!data || off + 4u > size || off + 4u < off) return false;
    out = static_cast<uint32_t>(data[off]) |
          (static_cast<uint32_t>(data[off + 1u]) << 8) |
          (static_cast<uint32_t>(data[off + 2u]) << 16) |
          (static_cast<uint32_t>(data[off + 3u]) << 24);
    return true;
}

inline bool read_i32_le(const uint8_t* data, size_t size, size_t off, int32_t& out) {
    uint32_t u = 0;
    if (!read_u32_le(data, size, off, u)) return false;
    std::memcpy(&out, &u, sizeof(out));
    return true;
}

inline bool match_magic(const uint8_t* data, size_t size, size_t off, const char magic[4]) {
    if (!data || off + 4u > size || off + 4u < off) return false;
    return std::memcmp(data + off, magic, 4u) == 0;
}

inline bool read_cstr(const uint8_t* data, size_t size, size_t off, char* out, size_t out_cap) {
    if (!data || !out || out_cap == 0u || off >= size) return false;
    size_t i = 0;
    while (off + i < size && data[off + i] != 0u) {
        if (i + 1u < out_cap) {
            out[i] = static_cast<char>(data[off + i]);
        }
        ++i;
    }
    const size_t n = (i < out_cap - 1u) ? i : (out_cap - 1u);
    out[n] = '\0';
    return (off + i < size); // must have encountered NUL terminator in bounds
}

// ============================================================================
// PICA200 SHBIN / DVLB / DVLP / DVLE
// ============================================================================

static constexpr size_t kMaxDvle = 4u;
static constexpr size_t kMaxSymbols = 16u;
static constexpr size_t kMaxNameLen = 48u;

struct DvleInfo {
    uint32_t offset = 0;
    uint16_t version = 0;
    uint8_t  type = 0; // 0 = vertex, 1 = geometry
    uint32_t main_start = 0;
    uint32_t main_end = 0;
    uint32_t const_count = 0;
    uint32_t label_count = 0;
    uint32_t out_reg_count = 0;
    uint32_t uniform_count = 0;
    uint32_t symbol_bytes = 0;
    uint32_t symbol_count = 0;
    char     symbols[kMaxSymbols][kMaxNameLen]{};
};

struct DvlbInfo {
    bool     valid = false;
    uint32_t file_size = 0;
    uint32_t dvlp_offset = 0;
    uint32_t dvlp_version = 0;
    uint32_t code_offset = 0; // absolute offset inside buffer
    uint32_t insn_count = 0;
    uint32_t desc_offset = 0; // absolute offset inside buffer
    uint32_t desc_count = 0;
    uint32_t dvle_count = 0;
    DvleInfo dvles[kMaxDvle]{};
};

inline bool parse_dvlb(const uint8_t* data, size_t size, DvlbInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 16u || !match_magic(data, size, 0u, "DVLB")) return false;

    uint32_t dvle_cnt = 0;
    if (!read_u32_le(data, size, 4u, dvle_cnt)) return false;
    if (dvle_cnt == 0u || dvle_cnt > kMaxDvle) return false;
    const size_t dvlp_off = 8u + static_cast<size_t>(dvle_cnt) * 4u;
    if (dvlp_off + 28u > size || dvlp_off < 8u) return false;
    if (!match_magic(data, size, dvlp_off, "DVLP")) return false;

    uint32_t dvlp_ver = 0, code_rel = 0, insn_cnt = 0, desc_rel = 0, desc_cnt = 0;
    if (!read_u32_le(data, size, dvlp_off + 4u, dvlp_ver) ||
        !read_u32_le(data, size, dvlp_off + 8u, code_rel) ||
        !read_u32_le(data, size, dvlp_off + 12u, insn_cnt) ||
        !read_u32_le(data, size, dvlp_off + 16u, desc_rel) ||
        !read_u32_le(data, size, dvlp_off + 20u, desc_cnt)) {
        return false;
    }

    const size_t code_abs = dvlp_off + static_cast<size_t>(code_rel);
    const size_t desc_abs = dvlp_off + static_cast<size_t>(desc_rel);
    if (code_abs < dvlp_off || static_cast<size_t>(insn_cnt) > (size - code_abs) / 4u) return false;
    if (desc_abs < dvlp_off || desc_abs > size) return false;

    out.file_size = static_cast<uint32_t>(size);
    out.dvlp_offset = static_cast<uint32_t>(dvlp_off);
    out.dvlp_version = dvlp_ver;
    out.code_offset = static_cast<uint32_t>(code_abs);
    out.insn_count = insn_cnt;
    out.desc_offset = static_cast<uint32_t>(desc_abs);
    out.desc_count = desc_cnt;
    out.dvle_count = dvle_cnt;

    for (uint32_t i = 0; i < dvle_cnt; ++i) {
        uint32_t off = 0;
        if (!read_u32_le(data, size, 8u + i * 4u, off)) return false;
        if (static_cast<size_t>(off) + 0x40u > size || !match_magic(data, size, off, "DVLE")) {
            return false;
        }
        DvleInfo& e = out.dvles[i];
        e.offset = off;
        uint32_t sym_rel = 0, sym_sz = 0;
        if (!read_u16_le(data, size, off + 4u, e.version) ||
            !read_u8(data, size, off + 6u, e.type) ||
            !read_u32_le(data, size, off + 8u, e.main_start) ||
            !read_u32_le(data, size, off + 12u, e.main_end) ||
            !read_u32_le(data, size, off + 0x1Cu, e.const_count) ||
            !read_u32_le(data, size, off + 0x24u, e.label_count) ||
            !read_u32_le(data, size, off + 0x2Cu, e.out_reg_count) ||
            !read_u32_le(data, size, off + 0x34u, e.uniform_count) ||
            !read_u32_le(data, size, off + 0x38u, sym_rel) ||
            !read_u32_le(data, size, off + 0x3Cu, sym_sz)) {
            return false;
        }
        e.symbol_bytes = sym_sz;
        const size_t sym_abs = static_cast<size_t>(off) + static_cast<size_t>(sym_rel);
        if (sym_abs < off || sym_abs > size || sym_sz > size - sym_abs) return false;

        size_t pos = sym_abs;
        const size_t end = sym_abs + sym_sz;
        while (pos < end && e.symbol_count < kMaxSymbols) {
            if (data[pos] == 0u) {
                ++pos;
                continue;
            }
            size_t len = 0;
            while (pos + len < end && data[pos + len] != 0u) {
                ++len;
            }
            const size_t copy = (len < kMaxNameLen - 1u) ? len : (kMaxNameLen - 1u);
            std::memcpy(e.symbols[e.symbol_count], data + pos, copy);
            e.symbols[e.symbol_count][copy] = '\0';
            ++e.symbol_count;
            pos += len + 1u;
        }
    }

    out.valid = true;
    return true;
}

// ============================================================================
// CGFX / DATA / DICT
// ============================================================================

static constexpr size_t kMaxCgfxDicts = 16u;
static constexpr size_t kMaxDictEntries = 16u;

inline const char* cgfx_dict_slot_name(uint32_t slot) {
    static const char* const kNames[kMaxCgfxDicts] = {
        "CMDL", "TXOB", "LUTS", "MTOB", "SHDR", "CFLT", "CFLM", "CLLT",
        "CFOG", "CAMR", "SKAN", "MTAN", "VSAN", "CMAN", "LTAN", "EMTR"
    };
    return (slot < kMaxCgfxDicts) ? kNames[slot] : "UNKN";
}

struct CgfxDictInfo {
    uint32_t slot = 0;
    uint32_t offset = 0;
    uint32_t declared_count = 0;
    uint32_t parsed_count = 0;
    char     names[kMaxDictEntries][kMaxNameLen]{};
};

struct CgfxInfo {
    bool     valid = false;
    uint16_t bom = 0;
    uint16_t header_size = 0;
    uint32_t version = 0;
    uint32_t file_size = 0;
    uint32_t section_count = 0;
    uint32_t data_offset = 0;
    uint32_t data_size = 0;
    uint32_t dict_count = 0;
    CgfxDictInfo dicts[kMaxCgfxDicts]{};
};

inline bool parse_cgfx(const uint8_t* data, size_t size, CgfxInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x14u || !match_magic(data, size, 0u, "CGFX")) return false;

    if (!read_u16_le(data, size, 4u, out.bom) ||
        !read_u16_le(data, size, 6u, out.header_size) ||
        !read_u32_le(data, size, 8u, out.version) ||
        !read_u32_le(data, size, 12u, out.file_size) ||
        !read_u32_le(data, size, 16u, out.section_count)) {
        return false;
    }
    if (out.bom != 0xFEFFu || out.header_size < 0x14u || out.header_size > size) return false;
    if (out.file_size > size) return false;

    const size_t data_off = out.header_size;
    if (data_off + 8u + kMaxCgfxDicts * 8u > size || !match_magic(data, size, data_off, "DATA")) {
        return false;
    }
    uint32_t data_sz = 0;
    if (!read_u32_le(data, size, data_off + 4u, data_sz)) return false;
    if (data_sz > size - data_off) return false;
    out.data_offset = static_cast<uint32_t>(data_off);
    out.data_size = data_sz;

    for (uint32_t slot = 0; slot < kMaxCgfxDicts; ++slot) {
        const size_t entry_off = data_off + 8u + slot * 8u;
        uint32_t cnt = 0;
        int32_t rel = 0;
        if (!read_u32_le(data, size, entry_off, cnt) ||
            !read_i32_le(data, size, entry_off + 4u, rel)) {
            return false;
        }
        if (cnt == 0u || rel == 0) continue;

        const int64_t dict_off64 = static_cast<int64_t>(entry_off + 4u) + static_cast<int64_t>(rel);
        if (dict_off64 < 0 || static_cast<size_t>(dict_off64) + 12u > size) return false;
        const size_t dict_off = static_cast<size_t>(dict_off64);
        if (!match_magic(data, size, dict_off, "DICT")) continue;

        uint32_t dict_sz = 0, dict_cnt = 0;
        if (!read_u32_le(data, size, dict_off + 4u, dict_sz) ||
            !read_u32_le(data, size, dict_off + 8u, dict_cnt)) {
            return false;
        }
        if (dict_sz > size - dict_off) return false;

        CgfxDictInfo& d = out.dicts[out.dict_count++];
        d.slot = slot;
        d.offset = static_cast<uint32_t>(dict_off);
        d.declared_count = dict_cnt;

        // Entry 0 is the Patricia-trie root node; real entries are 1..dict_cnt.
        for (uint32_t k = 1u; k <= dict_cnt && d.parsed_count < kMaxDictEntries; ++k) {
            const size_t node_off = dict_off + 12u + static_cast<size_t>(k) * 16u;
            if (node_off + 16u > size) return false;
            int32_t name_rel = 0;
            if (!read_i32_le(data, size, node_off + 8u, name_rel)) return false;
            const int64_t name_off64 = static_cast<int64_t>(node_off + 8u) + static_cast<int64_t>(name_rel);
            if (name_off64 < 0 || static_cast<size_t>(name_off64) >= size) return false;
            if (!read_cstr(data, size, static_cast<size_t>(name_off64),
                           d.names[d.parsed_count], kMaxNameLen)) {
                return false;
            }
            ++d.parsed_count;
        }
    }

    out.valid = true;
    return true;
}

} // namespace smt4::nw4c

#endif // SMT4_PC_HOST_NW4C_PARSER_H
