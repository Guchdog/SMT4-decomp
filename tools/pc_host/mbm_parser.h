#ifndef SMT4_PC_HOST_MBM_PARSER_H
#define SMT4_PC_HOST_MBM_PARSER_H

// Standalone, zero-heap, bounds-checked SMT4 MSG2 (.mbm) dialogue/message parser.
// Unlocks SMT4's 1,170 .mbm script/UI message files.

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::mbm {

static constexpr size_t kMaxEntries = 64u;
static constexpr size_t kMaxTextLen = 256u;

struct MbmEntry {
    uint32_t id = 0;
    uint32_t raw_size = 0;
    uint32_t raw_offset = 0;
    char     text[kMaxTextLen]{};
};

struct MbmFile {
    bool     valid = false;
    uint32_t entry_count = 0;
    uint32_t decoded_count = 0;
    MbmEntry entries[kMaxEntries]{};
};

inline uint32_t rd_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

// Decode Atlus SMT4 Shift-JIS full-width text + control codes into clean ASCII.
inline void decode_mbm_text(const uint8_t* src, size_t len, char* dst, size_t dst_cap) {
    if (!dst || dst_cap == 0u) return;
    size_t i = 0;
    size_t o = 0;
    while (i < len && o + 1u < dst_cap) {
        const uint8_t b0 = src[i];
        if (b0 == 0xFFu && i + 1u < len && src[i + 1u] == 0xFFu) {
            break; // end-of-message marker
        }
        if (b0 == 0xF8u && i + 1u < len) {
            const uint8_t code = src[i + 1u];
            if (code == 0x01u) dst[o++] = '\n'; // newline
            else if (code == 0x13u && o > 0u && o + 2u < dst_cap) {
                // Speaker tag terminator: separate speaker prefix cleanly from dialogue body.
                dst[o++] = ':';
                dst[o++] = ' ';
            }
            i += 2u;
            continue;
        }
        if (b0 == 0x81u && i + 1u < len) {
            const uint8_t b1 = src[i + 1u];
            if (b1 == 0x40u) dst[o++] = ' ';
            else if (b1 == 0x43u) dst[o++] = ',';
            else if (b1 == 0x44u) dst[o++] = '.';
            else if (b1 == 0x46u) dst[o++] = ':';
            else if (b1 == 0x48u) dst[o++] = '?';
            else if (b1 == 0x49u) dst[o++] = '!';
            else if (b1 == 0x5Bu) dst[o++] = '-';
            else if (b1 == 0x65u || b1 == 0x66u) dst[o++] = '\''; // Shift-JIS smart single quotes
            else if (b1 == 0x67u || b1 == 0x68u) dst[o++] = '"';  // Shift-JIS smart double quotes
            else if (b1 == 0x69u) dst[o++] = '(';
            else if (b1 == 0x6Au) dst[o++] = ')';
            else dst[o++] = '?';
            i += 2u;
            continue;
        }
        if (b0 == 0x82u && i + 1u < len) {
            const uint8_t b1 = src[i + 1u];
            if (b1 >= 0x4Fu && b1 <= 0x58u) dst[o++] = static_cast<char>('0' + (b1 - 0x4Fu));
            else if (b1 >= 0x60u && b1 <= 0x79u) dst[o++] = static_cast<char>('A' + (b1 - 0x60u));
            else if (b1 >= 0x81u && b1 <= 0x9Au) dst[o++] = static_cast<char>('a' + (b1 - 0x81u));
            else dst[o++] = '?';
            i += 2u;
            continue;
        }
        if (b0 >= 0x20u && b0 < 0x7Fu) {
            dst[o++] = static_cast<char>(b0);
        }
        ++i;
    }
    while (o > 0u && dst[o - 1u] == '\n') {
        --o;
    }
    dst[o] = '\0';
}

inline bool parse_mbm(const uint8_t* data, size_t size, MbmFile& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x20u || std::memcmp(data + 4u, "MSG2", 4u) != 0) {
        return false;
    }
    const uint32_t count = rd_u32_le(data + 0x10u);
    const uint32_t table_off = rd_u32_le(data + 0x14u);
    if (count == 0u || count > kMaxEntries || table_off < 0x20u || table_off > size) {
        return false;
    }
    if (size - table_off < static_cast<size_t>(count) * 16u) {
        return false;
    }

    out.entry_count = count;
    for (uint32_t i = 0; i < count; ++i) {
        const size_t e = static_cast<size_t>(table_off) + static_cast<size_t>(i) * 16u;
        const uint32_t id = rd_u32_le(data + e + 0u);
        const uint32_t sz = rd_u32_le(data + e + 4u);
        const uint32_t off = rd_u32_le(data + e + 8u);
        if (sz == 0u || off == 0u) {
            continue; // empty placeholder slot
        }
        if (off > size || sz > size - off) {
            return false;
        }
        MbmEntry& dst = out.entries[out.decoded_count++];
        dst.id = id;
        dst.raw_size = sz;
        dst.raw_offset = off;
        decode_mbm_text(data + off, sz, dst.text, sizeof(dst.text));
    }

    out.valid = true;
    return true;
}

} // namespace smt4::mbm

#endif // SMT4_PC_HOST_MBM_PARSER_H
