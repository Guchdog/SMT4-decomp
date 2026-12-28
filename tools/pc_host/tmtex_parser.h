#ifndef SMT4_PC_HOST_TMTEX_PARSER_H
#define SMT4_PC_HOST_TMTEX_PARSER_H

// Standalone, zero-heap, bounds-checked parser for SMT4's master texture
// directory table `tex/sdds4TopDir.dat` (5,924 B, 59 entries).

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::tmtex {

static constexpr size_t kHeaderSize    = 0x104u; // 128B base + 128B stex + u32 count
static constexpr size_t kEntrySize     = 96u;    // 16B ASCII dir + 80B Shift-JIS label
static constexpr size_t kMaxEntries    = 128u;
static constexpr size_t kDirNameCap    = 17u;
static constexpr size_t kLabelCap      = 81u;

struct TopDirEntry {
    char name[kDirNameCap]{};
    char label_sjis[kLabelCap]{};
};

struct TopDirTable {
    bool     valid = false;
    char     base_dir[128]{};
    char     stex_dir[128]{};
    uint32_t entry_count = 0;
    TopDirEntry entries[kMaxEntries]{};
};

inline uint32_t rd_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

inline void copy_zstr(const uint8_t* src, size_t src_len, char* dst, size_t dst_cap) {
    size_t n = 0;
    while (n < src_len && n + 1u < dst_cap && src[n] != 0u) {
        dst[n] = static_cast<char>(src[n]);
        ++n;
    }
    dst[n] = '\0';
}

inline bool parse_top_dir(const uint8_t* data, size_t size, TopDirTable& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < kHeaderSize || std::memcmp(data, "tex\\", 4u) != 0) {
        return false;
    }
    const uint32_t count = rd_u32_le(data + 0x100u);
    if (count == 0u || count > kMaxEntries) {
        return false;
    }
    if (size - kHeaderSize < static_cast<size_t>(count) * kEntrySize) {
        return false;
    }

    copy_zstr(data + 0x00u, 128u, out.base_dir, sizeof(out.base_dir));
    copy_zstr(data + 0x80u, 128u, out.stex_dir, sizeof(out.stex_dir));
    out.entry_count = count;

    for (uint32_t i = 0; i < count; ++i) {
        const uint8_t* ep = data + kHeaderSize + static_cast<size_t>(i) * kEntrySize;
        copy_zstr(ep + 0x00u, 16u, out.entries[i].name, sizeof(out.entries[i].name));
        copy_zstr(ep + 0x10u, 80u, out.entries[i].label_sjis, sizeof(out.entries[i].label_sjis));
    }

    out.valid = true;
    return true;
}

inline int find_entry_index(const TopDirTable& table, const char* name) {
    if (!table.valid || !name) return -1;
    for (uint32_t i = 0; i < table.entry_count; ++i) {
        if (std::strcmp(table.entries[i].name, name) == 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

} // namespace smt4::tmtex

#endif // SMT4_PC_HOST_TMTEX_PARSER_H
