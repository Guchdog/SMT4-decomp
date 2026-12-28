// Host unit test decoding ALL 24/24 TXOB textures inside extracted/romfs/title/title_1.bam.
#include <algorithm>
#include <cstdio>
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
    if (!smt4::txob::list_cgfx_txobs(cgfx, cgfx_sz, list) || list.count != 24u) {
        std::printf("FAIL: expected 24 TXOB entries, got %u/%u\n", list.count, list.declared_count);
        return 1;
    }

    uint32_t decoded = 0u;
    uint32_t etc1 = 0u;
    uint32_t etc1a4 = 0u;
    uint64_t total_px = 0u;
    std::vector<uint32_t> px;

    for (uint32_t i = 0; i < list.count; ++i) {
        const auto& info = list.entries[i];
        const size_t n = static_cast<size_t>(info.width) * static_cast<size_t>(info.height);
        px.assign(n, 0u);
        if (!smt4::txob::decode_txob(cgfx, cgfx_sz, info, px.data(), px.size())) {
            std::printf("FAIL: decode_txob failed on [%u] '%s'\n", i, info.name);
            return 1;
        }
        std::sort(px.begin(), px.end());
        const size_t uniq = static_cast<size_t>(std::unique(px.begin(), px.end()) - px.begin());
        if (uniq == 0u) {
            std::printf("FAIL: texture [%u] '%s' decoded empty\n", i, info.name);
            return 1;
        }
        if (info.gl_format == smt4::stex::kFormatEtc1) ++etc1;
        else if (info.gl_format == smt4::stex::kFormatEtc1A4) ++etc1a4;
        total_px += n;
        ++decoded;
    }

    std::printf("PASS: txob_all decoded %u/%u textures from title_1.bam (ETC1=%u ETC1A4=%u total_px=%llu)\n",
                decoded, list.declared_count, etc1, etc1a4,
                static_cast<unsigned long long>(total_px));
    return 0;
}
