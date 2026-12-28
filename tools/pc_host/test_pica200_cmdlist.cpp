#include "pica200_cmdlist.h"

#include <cstdio>
#include <cstring>

static constexpr uint32_t make_hdr(uint16_t id, uint32_t mask = 0xFu,
                                   uint32_t extra = 0u, bool consec = false) {
    return static_cast<uint32_t>(id) |
           ((mask & 0xFu) << 16) |
           ((extra & 0x7FFu) << 20) |
           (consec ? 0x80000000u : 0u);
}

struct DrawLog {
    uint32_t calls = 0;
    uint32_t indexed_mask = 0;
    uint32_t verts[4]{};
};

static void on_draw_cb(const smt4::pica::PicaState& /*st*/, uint32_t is_indexed,
                       uint32_t count, void* user) {
    DrawLog* log = static_cast<DrawLog*>(user);
    if (log->calls < 4u) {
        log->verts[log->calls] = count;
        if (is_indexed) log->indexed_mask |= (1u << log->calls);
    }
    ++log->calls;
}

int main() {
    // Realistic PICA200 command list: viewport 400x240, color/depth bufs,
    // blend+cull state, 4-word float uniform write, DRAW_ARRAYS(6), DRAW_ELEMENTS(6), FINISH.
    const uint32_t cmdlist[] = {
        400u,        make_hdr(smt4::pica::kRegViewportWidth),
        240u,        make_hdr(smt4::pica::kRegViewportHeight),
        0x1F000000u, make_hdr(smt4::pica::kRegColorBufAddr),
        0x1F04B000u, make_hdr(smt4::pica::kRegDepthBufAddr),
        1u,          make_hdr(smt4::pica::kRegCullFace),
        1u,          make_hdr(smt4::pica::kRegBlendEnable),
        0x80000000u, make_hdr(smt4::pica::kRegVsFloatUniIdx),
        0x3F800000u, make_hdr(smt4::pica::kRegVsFloatUniData0, 0xFu, 3u, false),
        0x00000000u, 0x00000000u, 0x3F800000u, 0x00000000u,
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawArrays),
        6u,          make_hdr(smt4::pica::kRegNumVertices),
        1u,          make_hdr(smt4::pica::kRegDrawElements),
        1u,          make_hdr(smt4::pica::kRegFinish),
    };
    static_assert((sizeof(cmdlist) / sizeof(cmdlist[0])) % 2u == 0u, "even word count");

    static smt4::pica::PicaState st;
    std::memset(&st, 0, sizeof(st));
    DrawLog log{};

    const size_t nwords = sizeof(cmdlist) / sizeof(cmdlist[0]);
    if (!smt4::pica::execute_cmdlist(cmdlist, nwords, st, on_draw_cb, &log)) {
        std::fprintf(stderr, "FAIL: valid cmdlist rejected\n");
        return 1;
    }

    // Negative control 1: odd (misaligned) word count.
    static smt4::pica::PicaState neg;
    if (smt4::pica::execute_cmdlist(cmdlist, 3u, neg)) {
        std::fprintf(stderr, "FAIL: odd-length cmdlist unexpectedly accepted\n");
        return 1;
    }
    // Negative control 2: truncated extra-parameter packet.
    const uint32_t trunc[] = { 0u, make_hdr(smt4::pica::kRegVsFloatUniData0, 0xFu, 5u, false) };
    if (smt4::pica::execute_cmdlist(trunc, 2u, neg)) {
        std::fprintf(stderr, "FAIL: truncated extra-param cmdlist unexpectedly accepted\n");
        return 1;
    }

    std::printf("[CMDLIST] packets=%u reg_writes=%u vp=%ux%u color=0x%08x depth=0x%08x cull=%u blend=%u\n",
                st.packets_processed, st.reg_writes, st.viewport_w, st.viewport_h,
                st.color_buf_addr, st.depth_buf_addr, st.cull_mode, st.blend_enable ? 1u : 0u);
    std::printf("[CMDLIST] vs_uni_writes=%u draws=%u verts=%u finish=%u indexed_mask=0x%x\n",
                st.vs_uniform_writes, st.draw_calls, st.vertices_submitted,
                st.finish_count, log.indexed_mask);

    const bool ok = (st.viewport_w == 400u) && (st.viewport_h == 240u) &&
                    (st.color_buf_addr == 0x1F000000u) && (st.depth_buf_addr == 0x1F04B000u) &&
                    (st.cull_mode == 1u) && st.blend_enable &&
                    (st.vs_uniform_writes == 4u) &&
                    (st.draw_calls == 2u) && (log.calls == 2u) &&
                    (st.vertices_submitted == 12u) && (log.indexed_mask == 0x2u) &&
                    (st.finish_count == 1u);
    if (!ok) {
        std::fprintf(stderr, "FAIL: PICA200 state assertion failed\n");
        return 1;
    }
    std::printf("PASS: PICA200 cmdlist parsed (2 draws, 12 verts, 400x240) + 2/2 negative controls rejected (0 OOB)\n");
    return 0;
}
