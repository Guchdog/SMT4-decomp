#ifndef SMT4_PC_HOST_STEX_DECODER_H
#define SMT4_PC_HOST_STEX_DECODER_H

// Standalone, zero-heap, bounds-checked Nintendo 3DS PICA200 STEX decoder
// supporting ETC1_RGB8 (0x675A) and ETC1_RGB8_A4 (0x675B), covering SMT4's 3,066 .stex assets.

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::stex {

static constexpr uint32_t kFormatEtc1   = 0x675Au;
static constexpr uint32_t kFormatEtc1A4 = 0x675Bu;

struct StexHeader {
    bool     valid = false;
    uint32_t flags = 0;
    uint32_t gl_target = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t gl_type = 0;
    uint32_t gl_format = 0;
    uint32_t data_size = 0;
    uint32_t data_offset = 0;
};

inline uint32_t rd_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

inline uint64_t rd_u64_le(const uint8_t* p) {
    return static_cast<uint64_t>(rd_u32_le(p)) |
           (static_cast<uint64_t>(rd_u32_le(p + 4u)) << 32);
}

inline uint8_t clamp_u8(int32_t v) {
    if (v < 0) return 0u;
    if (v > 255) return 255u;
    return static_cast<uint8_t>(v);
}

inline int32_t clamp_5bit(int32_t v) {
    if (v < 0) return 0;
    if (v > 31) return 31;
    return v;
}

inline bool parse_stex_header(const uint8_t* data, size_t size, StexHeader& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x80u || std::memcmp(data, "STEX", 4u) != 0) {
        return false;
    }
    out.flags       = rd_u32_le(data + 0x04u);
    out.gl_target   = rd_u32_le(data + 0x08u);
    out.width       = rd_u32_le(data + 0x0Cu);
    out.height      = rd_u32_le(data + 0x10u);
    out.gl_type     = rd_u32_le(data + 0x14u);
    out.gl_format   = rd_u32_le(data + 0x18u);
    out.data_size   = rd_u32_le(data + 0x1Cu);
    out.data_offset = rd_u32_le(data + 0x20u);

    if (out.width == 0u || out.height == 0u || (out.width & 7u) != 0u || (out.height & 7u) != 0u) {
        return false;
    }
    if (out.gl_format != kFormatEtc1 && out.gl_format != kFormatEtc1A4) {
        return false;
    }
    if (out.data_offset < 0x24u || out.data_offset > size) {
        return false;
    }
    const size_t expected_bytes = (out.gl_format == kFormatEtc1A4)
        ? (static_cast<size_t>(out.width) * static_cast<size_t>(out.height))
        : (static_cast<size_t>(out.width) * static_cast<size_t>(out.height) / 2u);
    if (out.data_size < expected_bytes || expected_bytes > size - out.data_offset) {
        return false;
    }
    out.valid = true;
    return true;
}

inline void decode_etc1_4x4(uint64_t color_block, uint64_t alpha_block, bool has_alpha,
                            uint32_t* out_bgra, int stride, int base_x, int base_y) {
    static const int32_t kEtc1Mod[8][4] = {
        {  2,   8,  -2,   -8 },
        {  5,  17,  -5,  -17 },
        {  9,  29,  -9,  -29 },
        { 13,  42, -13,  -42 },
        { 18,  60, -18,  -60 },
        { 24,  80, -24,  -80 },
        { 33, 106, -33, -106 },
        { 47, 183, -47, -183 },
    };

    const bool flip = ((color_block >> 32) & 1u) != 0u;
    const bool diff = ((color_block >> 33) & 1u) != 0u;
    const uint32_t cw1 = static_cast<uint32_t>((color_block >> 37) & 7u);
    const uint32_t cw2 = static_cast<uint32_t>((color_block >> 34) & 7u);

    int32_t base_r[2], base_g[2], base_b[2];
    if (diff) {
        int32_t dr = static_cast<int32_t>((color_block >> 56) & 7u); if (dr >= 4) dr -= 8;
        int32_t dg = static_cast<int32_t>((color_block >> 48) & 7u); if (dg >= 4) dg -= 8;
        int32_t db = static_cast<int32_t>((color_block >> 40) & 7u); if (db >= 4) db -= 8;
        const int32_t r1 = static_cast<int32_t>((color_block >> 59) & 0x1Fu);
        const int32_t g1 = static_cast<int32_t>((color_block >> 51) & 0x1Fu);
        const int32_t b1 = static_cast<int32_t>((color_block >> 43) & 0x1Fu);
        const int32_t r2 = clamp_5bit(r1 + dr);
        const int32_t g2 = clamp_5bit(g1 + dg);
        const int32_t b2 = clamp_5bit(b1 + db);
        base_r[0] = (r1 << 3) | (r1 >> 2); base_r[1] = (r2 << 3) | (r2 >> 2);
        base_g[0] = (g1 << 3) | (g1 >> 2); base_g[1] = (g2 << 3) | (g2 >> 2);
        base_b[0] = (b1 << 3) | (b1 >> 2); base_b[1] = (b2 << 3) | (b2 >> 2);
    } else {
        base_r[0] = static_cast<int32_t>((color_block >> 60) & 0xFu) * 17;
        base_r[1] = static_cast<int32_t>((color_block >> 56) & 0xFu) * 17;
        base_g[0] = static_cast<int32_t>((color_block >> 52) & 0xFu) * 17;
        base_g[1] = static_cast<int32_t>((color_block >> 48) & 0xFu) * 17;
        base_b[0] = static_cast<int32_t>((color_block >> 44) & 0xFu) * 17;
        base_b[1] = static_cast<int32_t>((color_block >> 40) & 0xFu) * 17;
    }

    const uint32_t cw[2] = { cw1, cw2 };
    for (int x = 0; x < 4; ++x) {
        for (int y = 0; y < 4; ++y) {
            const int bit = x * 4 + y; // column-major inside PICA200 4x4 ETC1 block
            const int sub = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
            const uint32_t lsb = static_cast<uint32_t>((color_block >> bit) & 1u);
            const uint32_t msb = static_cast<uint32_t>((color_block >> (bit + 16)) & 1u);
            const uint32_t sel = (msb << 1) | lsb; // 0=+t0, 1=+t1, 2=-t0, 3=-t1
            const int32_t mod = kEtc1Mod[cw[sub]][sel];

            const uint8_t r = clamp_u8(base_r[sub] + mod);
            const uint8_t g = clamp_u8(base_g[sub] + mod);
            const uint8_t b = clamp_u8(base_b[sub] + mod);
            const uint8_t a = has_alpha
                ? static_cast<uint8_t>(((alpha_block >> (bit * 4)) & 0xFu) * 17u)
                : 255u;

            out_bgra[static_cast<size_t>(base_y + y) * static_cast<size_t>(stride) +
                     static_cast<size_t>(base_x + x)] =
                (static_cast<uint32_t>(a) << 24) |
                (static_cast<uint32_t>(r) << 16) |
                (static_cast<uint32_t>(g) << 8) |
                static_cast<uint32_t>(b);
        }
    }
}

// Decode STEX pixels into caller-provided out_bgra (must hold hdr.width * hdr.height u32s).
inline bool decode_stex_to_bgra(const uint8_t* data, size_t size,
                                uint32_t* out_bgra, size_t out_pixels,
                                StexHeader& hdr) {
    if (!parse_stex_header(data, size, hdr) || !out_bgra) {
        return false;
    }
    const size_t total_px = static_cast<size_t>(hdr.width) * static_cast<size_t>(hdr.height);
    if (out_pixels < total_px) {
        return false;
    }

    const bool has_alpha = (hdr.gl_format == kFormatEtc1A4);
    const size_t block_bytes = has_alpha ? 16u : 8u;
    const uint8_t* src = data + hdr.data_offset;
    const int w = static_cast<int>(hdr.width);
    const int h = static_cast<int>(hdr.height);
    const int tiles_x = w / 8;
    const int tiles_y = h / 8;

    static const int kSubX[4] = { 0, 4, 0, 4 };
    static const int kSubY[4] = { 0, 0, 4, 4 };

    size_t off = 0;
    for (int ty = 0; ty < tiles_y; ++ty) {
        for (int tx = 0; tx < tiles_x; ++tx) {
            for (int q = 0; q < 4; ++q) {
                uint64_t alpha_blk = 0xFFFFFFFFFFFFFFFFull;
                uint64_t color_blk = 0;
                if (has_alpha) {
                    alpha_blk = rd_u64_le(src + off);
                    color_blk = rd_u64_le(src + off + 8u);
                } else {
                    color_blk = rd_u64_le(src + off);
                }
                decode_etc1_4x4(color_blk, alpha_blk, has_alpha,
                                out_bgra, w, tx * 8 + kSubX[q], ty * 8 + kSubY[q]);
                off += block_bytes;
            }
        }
    }
    return true;
}

} // namespace smt4::stex

#endif // SMT4_PC_HOST_STEX_DECODER_H
