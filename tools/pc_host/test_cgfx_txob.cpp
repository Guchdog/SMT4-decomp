// Host unit test extracting & decoding real 3D textures straight from title/title_1.bam
// via zero-heap atbc_parser.h + cgfx_txob_decoder.h (reusing stex_decoder.h).
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

#include "atbc_parser.h"
#include "cgfx_txob_decoder.h"

static bool load_file(const char* path, std::vector<uint8_t>& out) {
    FILE* fp = std::fopen(path, "rb");
    if (!fp) return false;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0) {
        std::fclose(fp);
        return false;
    }
    out.resize(static_cast<size_t>(sz));
    const size_t got = std::fread(out.data(), 1, out.size(), fp);
    std::fclose(fp);
    return got == out.size();
}

static size_t count_unique_colors(std::vector<uint32_t> px) {
    std::sort(px.begin(), px.end());
    px.erase(std::unique(px.begin(), px.end()), px.end());
    return px.size();
}

static bool write_ppm(const char* path, uint32_t w, uint32_t h, const uint32_t* bgra) {
    FILE* fp = std::fopen(path, "wb");
    if (!fp) return false;
    std::fprintf(fp, "P6\n%u %u\n255\n", w, h);
    for (size_t i = 0; i < static_cast<size_t>(w) * static_cast<size_t>(h); ++i) {
        const uint8_t rgb[3] = {
            static_cast<uint8_t>((bgra[i] >> 16) & 0xFFu),
            static_cast<uint8_t>((bgra[i] >> 8) & 0xFFu),
            static_cast<uint8_t>(bgra[i] & 0xFFu),
        };
        std::fwrite(rgb, 1, 3, fp);
    }
    std::fclose(fp);
    return true;
}

int main() {
    std::vector<uint8_t> data;
    if (!load_file("extracted/romfs/title/title_1.bam", data)) {
        std::printf("FAIL: could not read title/title_1.bam\n");
        return 1;
    }

    smt4::atbc::AtbcInfo atbc{};
    if (!smt4::atbc::parse_atbc(data.data(), data.size(), atbc)) {
        std::printf("FAIL: parse_atbc failed\n");
        return 1;
    }

    const uint8_t* cgfx = data.data() + atbc.cgfx_offset;
    const size_t cgfx_sz = atbc.cgfx_size;

    static smt4::txob::TxobList list;
    if (!smt4::txob::list_cgfx_txobs(cgfx, cgfx_sz, list) || list.count < 4u) {
        std::printf("FAIL: list_cgfx_txobs failed (count=%u)\n", list.count);
        return 1;
    }

    const char* targets[2] = { "atlus_logo", "pl01_000bd0" };
    const char* ppms[2] = {
        "build/agent-work/pc-host-link/txob_atlus_logo.ppm",
        "build/agent-work/pc-host-link/txob_pl01_000bd0.ppm",
    };

    size_t uniq[2]{};
    uint32_t ws[2]{}, hs[2]{}, fmts[2]{};
    std::vector<uint32_t> px;
    for (int i = 0; i < 2; ++i) {
        const int idx = smt4::txob::find_txob(list, targets[i]);
        if (idx < 0) {
            std::printf("FAIL: TXOB '%s' not found\n", targets[i]);
            return 1;
        }
        const auto& info = list.entries[idx];
        px.assign(static_cast<size_t>(info.width) * static_cast<size_t>(info.height), 0u);
        if (!smt4::txob::decode_txob(cgfx, cgfx_sz, info, px.data(), px.size())) {
            std::printf("FAIL: decode_txob failed for '%s'\n", targets[i]);
            return 1;
        }
        uniq[i] = count_unique_colors(px);
        ws[i] = info.width;
        hs[i] = info.height;
        fmts[i] = info.gl_format;
        if (uniq[i] <= 10u) {
            std::printf("FAIL: '%s' had too few colors (%zu)\n", targets[i], uniq[i]);
            return 1;
        }
        write_ppm(ppms[i], info.width, info.height, px.data());
    }

    // Negative controls (2/2 must reject cleanly without OOB).
    static smt4::txob::TxobList neg;
    if (smt4::txob::list_cgfx_txobs(cgfx, 0x30u, neg)) {
        std::printf("FAIL: truncated list accepted\n");
        return 1;
    }
    const auto& t0 = list.entries[smt4::txob::find_txob(list, targets[0])];
    if (smt4::txob::decode_txob(cgfx, t0.data_offset + 16u, t0, px.data(), px.size())) {
        std::printf("FAIL: truncated decode accepted\n");
        return 1;
    }

    std::printf("PASS: cgfx_txob decoded 2/2 from title_1.bam: %s(%ux%u fmt=0x%x colors=%zu) "
                "%s(%ux%u fmt=0x%x colors=%zu) listed=%u/%u neg=2/2\n",
                targets[0], ws[0], hs[0], fmts[0], uniq[0],
                targets[1], ws[1], hs[1], fmts[1], uniq[1],
                list.count, list.declared_count);
    return 0;
}
