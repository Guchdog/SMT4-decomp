// Host unit test parsing all 3 real SMT4 title/config assets via zero-heap parsers:
//   - extracted/romfs/camp/config.bf        (FLW0 FlowScript)
//   - extracted/romfs/camp/config.mbm       (MSG2 localized messages)
//   - extracted/romfs/title/TitleTable.tbb  (TBCR multi-table: 2 TBL1 tables)
#include <cstdio>
#include <cstring>
#include <vector>

#include "flw0_parser.h"
#include "mbm_parser.h"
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
    std::vector<uint8_t> bf_data, mbm_data, tbb_data;
    if (!load_file("extracted/romfs/camp/config.bf", bf_data) ||
        !load_file("extracted/romfs/camp/config.mbm", mbm_data) ||
        !load_file("extracted/romfs/title/TitleTable.tbb", tbb_data)) {
        std::printf("FAIL: missing one or more title/config RomFS files\n");
        return 1;
    }

    static smt4::flw0::Flw0Info bf;
    if (!smt4::flw0::parse_flw0(bf_data.data(), bf_data.size(), bf) ||
        bf.proc_count != 3u || bf.opcode_count != 16u) {
        std::printf("FAIL: config.bf parse mismatch (procs=%u ops=%u)\n",
                    bf.proc_count, bf.opcode_count);
        return 1;
    }

    static smt4::mbm::MbmFile mbm;
    if (!smt4::mbm::parse_mbm(mbm_data.data(), mbm_data.size(), mbm) || mbm.decoded_count < 4u) {
        std::printf("FAIL: config.mbm parse mismatch (count=%u)\n", mbm.decoded_count);
        return 1;
    }

    static smt4::tbb::TbbInfo tbb;
    if (!smt4::tbb::parse_tbb(tbb_data.data(), tbb_data.size(), tbb) || tbb.parsed_tables != 2u) {
        std::printf("FAIL: TitleTable.tbb parse mismatch (tables=%u)\n", tbb.parsed_tables);
        return 1;
    }

    char t0_0[32]{}, t1_0[32]{};
    smt4::tbb::copy_cstr_bounded(tbb_data.data() + tbb.tables[0].data_offset, 0x16u, t0_0, sizeof(t0_0));
    smt4::tbb::copy_cstr_bounded(tbb_data.data() + tbb.tables[1].data_offset, 0x16u, t1_0, sizeof(t1_0));
    if (std::strcmp(t0_0, "New Game") != 0 || std::strcmp(t1_0, "BGM Volume") != 0) {
        std::printf("FAIL: unexpected TBB table headers '%s' / '%s'\n", t0_0, t1_0);
        return 1;
    }

    std::printf("PASS: title_config_assets bf=%u procs (%s,%s,%s) mbm=%u msgs tbb=%u tables (\"%s\",\"%s\")\n",
                bf.proc_count, bf.procs[0].name, bf.procs[1].name, bf.procs[2].name,
                mbm.decoded_count, tbb.parsed_tables, t0_0, t1_0);
    return 0;
}
