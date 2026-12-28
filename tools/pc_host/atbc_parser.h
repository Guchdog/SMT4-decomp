#pragma once
// Zero-heap, bounds-checked Atlus ATBC container parser (e.g., SMT4 title/title_1.bam).
// Layout verified against extracted/romfs/title/title_1.bam (1,990,016 B):
//   0x00: "ATBC" magic (4 B)
//   0x04: total_size (u32 LE)
//   0x08: flags (u32 LE)
//   0x0C: meta_offset (u32 LE, 0x20)
//   0x10: toc_offset (u32 LE, 0xA0)
//   0x14: payload_offset (u32 LE, 0x100)
//   payload_offset:
//     +0x00: 8-byte ASCII tag (e.g. "MDLSIGN\0")
//     +0x08: cgfx_size (u32 LE)
//   payload_offset + 0x80: embedded NW4C CGFX block (size == cgfx_size)

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::atbc {

inline uint32_t read_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

struct AtbcInfo {
    uint32_t total_size;
    uint32_t flags;
    uint32_t meta_offset;
    uint32_t toc_offset;
    uint32_t payload_offset;
    char payload_tag[9];
    uint32_t cgfx_offset;
    uint32_t cgfx_size;
    uint32_t cmdl_count;
    uint32_t txob_count;
    uint32_t shdr_count;
    uint32_t sobj_count;
    uint32_t canm_count;
    uint32_t dict_count;
    uint32_t imag_count;
};

inline uint32_t count_fourcc(const uint8_t* data, size_t size, const char tag[4]) {
    if (!data || size < 4u) return 0u;
    uint32_t count = 0u;
    const size_t limit = size - 4u;
    for (size_t i = 0; i <= limit; i += 4u) {
        if (data[i] == static_cast<uint8_t>(tag[0]) &&
            data[i + 1] == static_cast<uint8_t>(tag[1]) &&
            data[i + 2] == static_cast<uint8_t>(tag[2]) &&
            data[i + 3] == static_cast<uint8_t>(tag[3])) {
            ++count;
        }
    }
    return count;
}

inline bool parse_atbc(const uint8_t* data, size_t size, AtbcInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x180u) return false;
    if (std::memcmp(data, "ATBC", 4) != 0) return false;

    const uint32_t total_size = read_u32_le(data + 0x04);
    const uint32_t flags = read_u32_le(data + 0x08);
    const uint32_t meta_off = read_u32_le(data + 0x0C);
    const uint32_t toc_off = read_u32_le(data + 0x10);
    const uint32_t payload_off = read_u32_le(data + 0x14);

    if (total_size > size || total_size < 0x180u) return false;
    if (meta_off > total_size || toc_off > total_size) return false;
    if (payload_off > total_size || (total_size - payload_off) < 0x80u) return false;

    const uint8_t* pblk = data + payload_off;
    std::memcpy(out.payload_tag, pblk, 8);
    out.payload_tag[8] = '\0';

    const uint32_t cgfx_size = read_u32_le(pblk + 0x08);
    const uint32_t cgfx_off = payload_off + 0x80u;
    if (cgfx_off > total_size || cgfx_size < 0x14u || cgfx_size > (total_size - cgfx_off)) {
        return false;
    }

    const uint8_t* cgfx = data + cgfx_off;
    if (std::memcmp(cgfx, "CGFX", 4) != 0) return false;
    const uint32_t embedded_file_sz = read_u32_le(cgfx + 0x0C);
    if (embedded_file_sz > cgfx_size || embedded_file_sz < 0x14u) return false;

    out.total_size = total_size;
    out.flags = flags;
    out.meta_offset = meta_off;
    out.toc_offset = toc_off;
    out.payload_offset = payload_off;
    out.cgfx_offset = cgfx_off;
    out.cgfx_size = cgfx_size;

    out.cmdl_count = count_fourcc(cgfx, cgfx_size, "CMDL");
    out.txob_count = count_fourcc(cgfx, cgfx_size, "TXOB");
    out.shdr_count = count_fourcc(cgfx, cgfx_size, "SHDR");
    out.sobj_count = count_fourcc(cgfx, cgfx_size, "SOBJ");
    out.canm_count = count_fourcc(cgfx, cgfx_size, "CANM");
    out.dict_count = count_fourcc(cgfx, cgfx_size, "DICT");
    out.imag_count = count_fourcc(cgfx, cgfx_size, "IMAG");
    return true;
}

} // namespace smt4::atbc
