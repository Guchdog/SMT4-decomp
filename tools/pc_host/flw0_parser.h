#pragma once
// Zero-heap, bounds-checked Atlus FlowScript FLW0 (.bf) bytecode container parser.
// Layout verified against extracted/romfs/saveLoadUI/saveloadUI.bf (656 B):
//   0x00: flags (u32 LE)
//   0x04: file_size (u32 LE)
//   0x08: "FLW0" magic (4 B)
//   0x0C: reserved (u32 LE)
//   0x10: section_count (u32 LE)
//   0x20: section_count entries of 0x10 bytes:
//         { u32 type, u32 elem_size, u32 elem_count, u32 offset }
//         type 0 = procedures (elem_size 0x20: 24 B name, u32 code_idx, u32 reserved)
//         type 1 = labels
//         type 2 = bytecode opcodes (elem_size 4)
//         type 3 = embedded MSG2 block
//         type 4 = jump/reloc block

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::flw0 {

inline uint32_t read_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

static constexpr size_t kMaxSections = 16u;
static constexpr size_t kMaxProcs = 64u;

struct Section {
    uint32_t type;
    uint32_t elem_size;
    uint32_t elem_count;
    uint32_t offset;
};

struct Procedure {
    char name[25];
    uint32_t code_index;
};

struct Flw0Info {
    uint32_t flags;
    uint32_t file_size;
    uint32_t section_count;
    Section sections[kMaxSections];
    uint32_t proc_count;
    Procedure procs[kMaxProcs];
    uint32_t opcode_count;
    uint32_t bytecode_offset;
};

inline bool parse_flw0(const uint8_t* data, size_t size, Flw0Info& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x20u) return false;
    if (std::memcmp(data + 0x08, "FLW0", 4) != 0) return false;

    const uint32_t flags = read_u32_le(data + 0x00);
    const uint32_t file_sz = read_u32_le(data + 0x04);
    const uint32_t sec_count = read_u32_le(data + 0x10);
    if (file_sz < 0x20u || file_sz > size) return false;
    if (sec_count == 0u || sec_count > kMaxSections) return false;
    if (0x20u + static_cast<size_t>(sec_count) * 0x10u > size) return false;

    out.flags = flags;
    out.file_size = file_sz;
    out.section_count = sec_count;

    for (uint32_t i = 0; i < sec_count; ++i) {
        const uint8_t* sp = data + 0x20u + static_cast<size_t>(i) * 0x10u;
        Section s{};
        s.type = read_u32_le(sp + 0x00);
        s.elem_size = read_u32_le(sp + 0x04);
        s.elem_count = read_u32_le(sp + 0x08);
        s.offset = read_u32_le(sp + 0x0C);
        if (s.offset > size) return false;
        const size_t span = static_cast<size_t>(s.elem_size) * static_cast<size_t>(s.elem_count);
        if (span > size - s.offset) return false;
        out.sections[i] = s;

        if (s.type == 0u && s.elem_size == 0x20u) {
            for (uint32_t pi = 0; pi < s.elem_count && out.proc_count < kMaxProcs; ++pi) {
                const uint8_t* pp = data + s.offset + static_cast<size_t>(pi) * 0x20u;
                auto& proc = out.procs[out.proc_count++];
                size_t n = 0u;
                while (n < 24u && pp[n] != 0u) {
                    proc.name[n] = static_cast<char>(pp[n]);
                    ++n;
                }
                proc.name[n] = '\0';
                proc.code_index = read_u32_le(pp + 0x18);
            }
        } else if (s.type == 2u && s.elem_size == 4u) {
            out.bytecode_offset = s.offset;
            out.opcode_count = s.elem_count;
        }
    }
    return true;
}

} // namespace smt4::flw0
