#include "tmtex_parser.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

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
    const size_t n = std::fread(out.data(), 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    return n == static_cast<size_t>(sz);
}

int main() {
    std::vector<uint8_t> raw;
    const char* path = "extracted/romfs/tex/sdds4TopDir.dat";
    if (!load_file(path, raw)) {
        std::fprintf(stderr, "FAIL: missing %s\n", path);
        return 1;
    }

    static smt4::tmtex::TopDirTable tbl;
    if (!smt4::tmtex::parse_top_dir(raw.data(), raw.size(), tbl)) {
        std::fprintf(stderr, "FAIL: parse_top_dir failed on %s\n", path);
        return 1;
    }

    // Negative controls: truncated header and truncated entry array.
    static smt4::tmtex::TopDirTable neg;
    if (smt4::tmtex::parse_top_dir(raw.data(), 64u, neg) ||
        smt4::tmtex::parse_top_dir(raw.data(), raw.size() / 2u, neg)) {
        std::fprintf(stderr, "FAIL: truncated sdds4TopDir.dat unexpectedly parsed\n");
        return 1;
    }

    std::printf("[TMTEX] %s (%zu B): base=\"%s\" stex=\"%s\" entries=%u\n",
                path, raw.size(), tbl.base_dir, tbl.stex_dir, tbl.entry_count);
    std::printf("[TMTEX] first 8:");
    for (uint32_t i = 0; i < 8u && i < tbl.entry_count; ++i) {
        std::printf(" [%u]=%s", i, tbl.entries[i].name);
    }
    std::printf("\n");
    std::printf("[TMTEX] last 5:");
    for (uint32_t i = (tbl.entry_count > 5u ? tbl.entry_count - 5u : 0u); i < tbl.entry_count; ++i) {
        std::printf(" [%u]=%s", i, tbl.entries[i].name);
    }
    std::printf("\n");

    const int title_idx = smt4::tmtex::find_entry_index(tbl, "title");
    const int camp_idx = smt4::tmtex::find_entry_index(tbl, "camp");
    const int event_idx = smt4::tmtex::find_entry_index(tbl, "event");
    const int dlc_idx = smt4::tmtex::find_entry_index(tbl, "dlc");
    std::printf("[TMTEX] lookup: camp=%d event=%d title=%d dlc=%d\n",
                camp_idx, event_idx, title_idx, dlc_idx);

    if (tbl.entry_count != 59u || title_idx < 0 || camp_idx < 0 || event_idx < 0 || dlc_idx < 0) {
        std::fprintf(stderr, "FAIL: unexpected entry count or missing key dirs\n");
        return 1;
    }
    std::printf("PASS: sdds4TopDir.dat parsed (59/59 entries) + 2/2 truncated negative controls rejected (0 OOB)\n");
    return 0;
}
