#pragma once
// Zero-heap, bounds-checked NW4C CGFX TXOB/IMAG texture extractor & decoder.
// Reuses smt4::stex::decode_etc1_4x4 for PICA200 ETC1_RGB8 (0x675A) and ETC1_RGB8_A4 (0x675B).

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "stex_decoder.h"

namespace smt4::txob {

static constexpr size_t kMaxTxobName = 48u;
static constexpr size_t kMaxTxobCount = 64u;
static constexpr uint32_t kDataOffset = 0x14u;

struct TxobInfo {
    char     name[kMaxTxobName]{};
    uint32_t obj_offset = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t gl_format = 0;
    uint32_t data_offset = 0;
    uint32_t data_size = 0;
};

struct TxobList {
    uint32_t declared_count = 0;
    uint32_t count = 0;
    TxobInfo entries[kMaxTxobCount]{};
};

inline uint32_t rd_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

inline int32_t rd_i32_le(const uint8_t* p) {
    return static_cast<int32_t>(rd_u32_le(p));
}

inline bool resolve_rel(const uint8_t* data, size_t size, size_t field_off, size_t& out_off) {
    if (!data || field_off > size || (size - field_off) < 4u) return false;
    const int32_t rel = rd_i32_le(data + field_off);
    if (rel == 0) {
        out_off = 0u;
        return true;
    }
    const int64_t target = static_cast<int64_t>(field_off) + static_cast<int64_t>(rel);
    if (target < 0 || static_cast<size_t>(target) >= size) return false;
    out_off = static_cast<size_t>(target);
    return true;
}

inline void copy_cstr(const uint8_t* data, size_t size, size_t off, char* dst, size_t cap) {
    if (!dst || cap == 0u) return;
    size_t n = 0u;
    if (off > 0u && off < size) {
        while (off + n < size && n + 1u < cap && data[off + n] != 0u) {
            dst[n] = static_cast<char>(data[off + n]);
            ++n;
        }
    }
    dst[n] = '\0';
}

inline bool list_cgfx_txobs(const uint8_t* cgfx, size_t cgfx_size, TxobList& out) {
    std::memset(&out, 0, sizeof(out));
    if (!cgfx || cgfx_size < 0x40u || std::memcmp(cgfx, "CGFX", 4) != 0) return false;

    const uint32_t slot_count = rd_u32_le(cgfx + kDataOffset + 0x08u + 1u * 8u);
    size_t dict_off = 0u;
    if (!resolve_rel(cgfx, cgfx_size, kDataOffset + 0x08u + 1u * 8u + 4u, dict_off)) return false;
    if (slot_count == 0u || dict_off == 0u || (cgfx_size - dict_off) < 0x1Cu) return false;
    if (std::memcmp(cgfx + dict_off, "DICT", 4) != 0) return false;

    const uint32_t num_entries = rd_u32_le(cgfx + dict_off + 8u);
    out.declared_count = num_entries;

    for (uint32_t i = 1u; i <= num_entries && out.count < kMaxTxobCount; ++i) {
        const size_t eo = dict_off + 12u + static_cast<size_t>(i) * 16u;
        if (eo > cgfx_size || (cgfx_size - eo) < 16u) return false;
        size_t name_off = 0u, obj_off = 0u;
        if (!resolve_rel(cgfx, cgfx_size, eo + 8u, name_off)) return false;
        if (!resolve_rel(cgfx, cgfx_size, eo + 12u, obj_off)) return false;
        if (obj_off == 0u || (cgfx_size - obj_off) < 0x50u) continue;
        if (std::memcmp(cgfx + obj_off + 4u, "TXOB", 4) != 0) continue;

        auto& info = out.entries[out.count++];
        copy_cstr(cgfx, cgfx_size, name_off, info.name, sizeof(info.name));
        info.obj_offset = static_cast<uint32_t>(obj_off);
        info.width = rd_u32_le(cgfx + obj_off + 0x18u);
        info.height = rd_u32_le(cgfx + obj_off + 0x1Cu);
        info.gl_format = rd_u32_le(cgfx + obj_off + 0x20u);
        info.data_size = rd_u32_le(cgfx + obj_off + 0x44u);
        size_t pix_off = 0u;
        if (!resolve_rel(cgfx, cgfx_size, obj_off + 0x48u, pix_off)) return false;
        info.data_offset = static_cast<uint32_t>(pix_off);
    }
    return out.count > 0u;
}

inline int find_txob(const TxobList& list, const char* name) {
    if (!name) return -1;
    for (uint32_t i = 0; i < list.count; ++i) {
        if (std::strcmp(list.entries[i].name, name) == 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Decodes an ETC1_RGB8 (0x675A) or ETC1_RGB8_A4 (0x675B) TXOB into caller-supplied
// 0xAARRGGBB buffer of at least width * height uint32_t elements.
inline bool decode_txob(const uint8_t* cgfx, size_t cgfx_size, const TxobInfo& info,
                        uint32_t* out_bgra, size_t out_cap_px) {
    if (!cgfx || !out_bgra) return false;
    if (info.width == 0u || info.height == 0u || (info.width & 7u) != 0u || (info.height & 7u) != 0u) {
        return false;
    }
    const bool has_alpha = (info.gl_format == smt4::stex::kFormatEtc1A4);
    if (!has_alpha && info.gl_format != smt4::stex::kFormatEtc1) return false;

    const size_t total_px = static_cast<size_t>(info.width) * static_cast<size_t>(info.height);
    if (out_cap_px < total_px) return false;

    const size_t block_stride = has_alpha ? 16u : 8u;
    const size_t expected_bytes = has_alpha ? total_px : (total_px / 2u);
    if (info.data_offset > cgfx_size || expected_bytes > cgfx_size - info.data_offset) return false;

    const uint8_t* src = cgfx + info.data_offset;
    const uint32_t tiles_x = info.width / 8u;
    const uint32_t tiles_y = info.height / 8u;
    size_t pos = 0u;
    for (uint32_t ty = 0; ty < tiles_y; ++ty) {
        for (uint32_t tx = 0; tx < tiles_x; ++tx) {
            for (uint32_t sy = 0; sy < 2u; ++sy) {
                for (uint32_t sx = 0; sx < 2u; ++sx) {
                    uint64_t alpha_blk = 0xFFFFFFFFFFFFFFFFULL;
                    uint64_t color_blk = 0ULL;
                    if (has_alpha) {
                        std::memcpy(&alpha_blk, src + pos, 8);
                        std::memcpy(&color_blk, src + pos + 8, 8);
                    } else {
                        std::memcpy(&color_blk, src + pos, 8);
                    }
                    smt4::stex::decode_etc1_4x4(
                        color_blk, alpha_blk, has_alpha,
                        out_bgra, static_cast<int>(info.width),
                        static_cast<int>(tx * 8u + sx * 4u),
                        static_cast<int>(ty * 8u + sy * 4u));
                    pos += block_stride;
                }
            }
        }
    }
    return true;
}

} // namespace smt4::txob
