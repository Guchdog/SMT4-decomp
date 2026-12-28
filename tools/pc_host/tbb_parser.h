#pragma once
// Zero-heap, bounds-checked Atlus TBCR/TBL1 (.tbb) table container parser.
// Layout verified against extracted/romfs/saveLoadUI/SaveLoadUITable.tbb (208 B):
//   0x00: "TBCR" magic (4 B)
//   0x04: header_size (u32 LE, 0x10)
//   0x08: table_count (u32 LE, 1)
//   0x0C: reserved (u32 LE)
//   header_size:
//     +0x00: "TBL1" magic (4 B)
//     +0x04: payload_size (u32 LE)
//     +0x08: flags (u32 LE)
//     +0x0C: data_offset (u32 LE, 0x10)
//   data_offset from TBL1 start: raw table payload bytes (payload_size bytes).

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::tbb {

inline uint32_t read_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

static constexpr size_t kMaxTables = 16u;

struct Tbl1Entry {
    uint32_t offset;
    uint32_t data_offset;
    uint32_t payload_size;
    uint32_t flags;
};

struct TbbInfo {
    uint32_t header_size;
    uint32_t table_count;
    uint32_t parsed_tables;
    Tbl1Entry tables[kMaxTables];
};

inline bool parse_tbb(const uint8_t* data, size_t size, TbbInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x20u) return false;
    if (std::memcmp(data, "TBCR", 4) != 0) return false;

    const uint32_t hdr_size = read_u32_le(data + 0x04);
    const uint32_t table_count = read_u32_le(data + 0x08);
    if (hdr_size < 0x10u || hdr_size > size) return false;
    if (table_count == 0u) return false;

    if (0x0Cu + static_cast<size_t>(table_count) * 4u > hdr_size) return false;

    out.header_size = hdr_size;
    out.table_count = table_count;

    for (uint32_t i = 0; i < table_count; ++i) {
        const uint32_t rel_off = read_u32_le(data + 0x0Cu + static_cast<size_t>(i) * 4u);
        if (rel_off > (size - hdr_size)) return false;
        const size_t cur = static_cast<size_t>(hdr_size) + static_cast<size_t>(rel_off);
        if ((size - cur) < 0x10u) return false;
        const uint8_t* tp = data + cur;
        if (std::memcmp(tp, "TBL1", 4) != 0) return false;

        const uint32_t payload_sz = read_u32_le(tp + 0x04);
        const uint32_t flags = read_u32_le(tp + 0x08);
        const uint32_t data_off = read_u32_le(tp + 0x0C);
        if (data_off < 0x10u || data_off > (size - cur)) return false;
        if (payload_sz > (size - cur - data_off)) return false;

        if (out.parsed_tables < kMaxTables) {
            auto& e = out.tables[out.parsed_tables++];
            e.offset = static_cast<uint32_t>(cur);
            e.data_offset = static_cast<uint32_t>(cur + data_off);
            e.payload_size = payload_sz;
            e.flags = flags;
        }
    }
    return true;
}

inline void copy_cstr_bounded(const uint8_t* src, size_t max_len, char* dst, size_t dst_cap) {
    if (!dst || dst_cap == 0u) return;
    size_t n = 0u;
    while (n < max_len && n + 1u < dst_cap && src[n] != 0u) {
        dst[n] = static_cast<char>(src[n]);
        ++n;
    }
    dst[n] = '\0';
}

} // namespace smt4::tbb
