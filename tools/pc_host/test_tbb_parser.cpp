// Host unit test for zero-heap tools/pc_host/tbb_parser.h against SaveLoadUITable.tbb.
#include <cstdio>
#include <cstring>
#include <vector>

#include "tbb_parser.h"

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
    const char* path = "extracted/romfs/saveLoadUI/SaveLoadUITable.tbb";
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: could not read %s\n", path);
        return 1;
    }

    smt4::tbb::TbbInfo info{};
    if (!smt4::tbb::parse_tbb(data.data(), data.size(), info)) {
        std::printf("FAIL: parse_tbb rejected %s\n", path);
        return 1;
    }
    if (info.parsed_tables != 1u || info.tables[0].payload_size != 0xA8u) {
        std::printf("FAIL: unexpected TBB layout (tables=%u payload=%u)\n",
                    info.parsed_tables, info.tables[0].payload_size);
        return 1;
    }

    const uint8_t* p = data.data() + info.tables[0].data_offset;
    char rec0[32]{}, rec1[32]{};
    smt4::tbb::copy_cstr_bounded(p, 0x14u, rec0, sizeof(rec0));
    smt4::tbb::copy_cstr_bounded(p + 0x54u, 0x14u, rec1, sizeof(rec1));
    if (std::strcmp(rec0, "No Data") != 0 || std::strcmp(rec1, "New Save") != 0) {
        std::printf("FAIL: unexpected records '%s', '%s'\n", rec0, rec1);
        return 1;
    }

    // Negative controls (2/2 must reject cleanly without OOB).
    smt4::tbb::TbbInfo neg{};
    std::vector<uint8_t> bad_magic = data;
    bad_magic[0] = 'X';
    if (smt4::tbb::parse_tbb(bad_magic.data(), bad_magic.size(), neg)) {
        std::printf("FAIL: bad_magic accepted\n");
        return 1;
    }
    if (smt4::tbb::parse_tbb(data.data(), data.size() - 16u, neg)) {
        std::printf("FAIL: truncated accepted\n");
        return 1;
    }

    std::printf("PASS: TBB SaveLoadUITable.tbb tables=%u records=2 (\"%s\", \"%s\") neg=2/2\n",
                info.parsed_tables, rec0, rec1);
    return 0;
}
