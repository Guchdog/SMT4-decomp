#ifndef SMT4_PC_HOST_PICA200_CMDLIST_H
#define SMT4_PC_HOST_PICA200_CMDLIST_H

// Standalone, zero-heap, bounds-checked Nintendo 3DS PICA200 GPU command-list
// parser and register-state machine for SMT4's native PC port.

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace smt4::pica {

// Standard PICA200 internal register IDs (3dbrew.org/wiki/GPU/Internal_Registers).
static constexpr uint16_t kRegCullFace         = 0x0040u;
static constexpr uint16_t kRegViewportWidth    = 0x0041u;
static constexpr uint16_t kRegViewportHeight   = 0x0043u;
static constexpr uint16_t kRegBlendEnable      = 0x0100u;
static constexpr uint16_t kRegDepthBufAddr     = 0x011Cu;
static constexpr uint16_t kRegColorBufAddr     = 0x011Du;
static constexpr uint16_t kRegNumVertices      = 0x0228u;
static constexpr uint16_t kRegDrawArrays       = 0x022Eu;
static constexpr uint16_t kRegDrawElements     = 0x022Fu;
static constexpr uint16_t kRegFinish           = 0x025Fu;
static constexpr uint16_t kRegVsFloatUniIdx    = 0x02C0u;
static constexpr uint16_t kRegVsFloatUniData0  = 0x02C1u;
static constexpr uint16_t kRegVsFloatUniData7  = 0x02C8u;

struct PicaState {
    uint32_t regs[0x300]{};
    uint32_t viewport_w = 0;
    uint32_t viewport_h = 0;
    uint32_t color_buf_addr = 0;
    uint32_t depth_buf_addr = 0;
    uint32_t cull_mode = 0;
    bool     blend_enable = false;
    uint32_t num_vertices = 0;
    uint32_t vs_uniform_idx = 0;
    uint32_t vs_uniform_writes = 0;
    uint32_t draw_calls = 0;
    uint32_t vertices_submitted = 0;
    uint32_t finish_count = 0;
    uint32_t packets_processed = 0;
    uint32_t reg_writes = 0;
};

typedef void (*DrawCallback)(const PicaState& st, uint32_t is_indexed, uint32_t count, void* user);

inline uint32_t apply_write_mask(uint32_t old_val, uint32_t new_val, uint32_t mask4) {
    uint32_t out = old_val;
    for (uint32_t b = 0; b < 4u; ++b) {
        if (mask4 & (1u << b)) {
            const uint32_t shift = b * 8u;
            out = (out & ~(0xFFu << shift)) | (new_val & (0xFFu << shift));
        }
    }
    return out;
}

inline void handle_reg_write(PicaState& st, uint16_t id, uint32_t val, uint32_t mask4,
                             DrawCallback on_draw, void* user) {
    if (id < 0x300u) {
        st.regs[id] = apply_write_mask(st.regs[id], val, mask4);
    }
    ++st.reg_writes;

    switch (id) {
        case kRegViewportWidth:
            // Stored as PICA200 float24 or raw integer in bring-up lists.
            st.viewport_w = st.regs[id];
            break;
        case kRegViewportHeight:
            st.viewport_h = st.regs[id];
            break;
        case kRegColorBufAddr:
            st.color_buf_addr = st.regs[id];
            break;
        case kRegDepthBufAddr:
            st.depth_buf_addr = st.regs[id];
            break;
        case kRegCullFace:
            st.cull_mode = st.regs[id] & 3u;
            break;
        case kRegBlendEnable:
            st.blend_enable = (st.regs[id] & 1u) != 0u;
            break;
        case kRegNumVertices:
            st.num_vertices = st.regs[id];
            break;
        case kRegVsFloatUniIdx:
            st.vs_uniform_idx = st.regs[id] & 0x7Fu;
            break;
        case kRegVsFloatUniData0:
        case 0x02C2u: case 0x02C3u: case 0x02C4u:
        case 0x02C5u: case 0x02C6u: case 0x02C7u:
        case kRegVsFloatUniData7:
            ++st.vs_uniform_writes;
            break;
        case kRegDrawArrays:
            ++st.draw_calls;
            st.vertices_submitted += st.num_vertices;
            if (on_draw) on_draw(st, 0u, st.num_vertices, user);
            break;
        case kRegDrawElements:
            ++st.draw_calls;
            st.vertices_submitted += st.num_vertices;
            if (on_draw) on_draw(st, 1u, st.num_vertices, user);
            break;
        case kRegFinish:
            ++st.finish_count;
            break;
        default:
            break;
    }
}

// Parse and execute a PICA200 command list (array of uint32_t words, must be even/non-truncated).
// Returns false on malformed/truncated packets (0 OOB reads guaranteed).
inline bool execute_cmdlist(const uint32_t* words, size_t word_count,
                            PicaState& st, DrawCallback on_draw = nullptr,
                            void* user = nullptr) {
    if (!words || word_count == 0u || (word_count & 1u) != 0u) {
        return false;
    }

    size_t i = 0;
    while (i < word_count) {
        if (i + 2u > word_count) return false;
        const uint32_t first_val = words[i + 0u];
        const uint32_t hdr       = words[i + 1u];
        const uint16_t id        = static_cast<uint16_t>(hdr & 0xFFFFu);
        const uint32_t mask      = (hdr >> 16) & 0xFu;
        const uint32_t extra     = (hdr >> 20) & 0x7FFu;
        const bool     consec    = ((hdr >> 31) & 1u) != 0u;
        i += 2u;

        // Validate that all extra parameter words + 8-byte alignment padding fit.
        const size_t total_extra_words = (extra & 1u) ? (static_cast<size_t>(extra) + 1u) : static_cast<size_t>(extra);
        if (total_extra_words > word_count - i) {
            return false;
        }

        handle_reg_write(st, id, first_val, mask, on_draw, user);
        for (uint32_t p = 0; p < extra; ++p) {
            const uint16_t cur_id = consec ? static_cast<uint16_t>(id + p + 1u) : id;
            handle_reg_write(st, cur_id, words[i + p], mask, on_draw, user);
        }
        i += total_extra_words;
        ++st.packets_processed;
    }
    return true;
}

} // namespace smt4::pica

#endif // SMT4_PC_HOST_PICA200_CMDLIST_H
