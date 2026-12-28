// Host unit test for zero-heap tools/pc_host/atbc_parser.h against real title/title_1.bam.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "atbc_parser.h"
#include "nw4c_parser.h"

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
    const char* path = "extracted/romfs/title/title_1.bam";
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: could not read %s\n", path);
        return 1;
    }

    smt4::atbc::AtbcInfo info{};
    if (!smt4::atbc::parse_atbc(data.data(), data.size(), info)) {
        std::printf("FAIL: parse_atbc rejected valid %s\n", path);
        return 1;
    }

    if (info.total_size != 1990016u ||
        info.cgfx_offset != 0x180u ||
        info.cgfx_size != 1989632u ||
        std::strcmp(info.payload_tag, "MDLSIGN") != 0 ||
        info.cmdl_count != 1u ||
        info.txob_count == 0u ||
        info.shdr_count == 0u ||
        info.sobj_count == 0u ||
        info.imag_count != 1u) {
        std::printf("FAIL: unexpected ATBC metadata (total=%u cgfx_off=0x%x cgfx_sz=%u tag='%s' "
                    "CMDL=%u TXOB=%u SHDR=%u SOBJ=%u CANM=%u DICT=%u IMAG=%u)\n",
                    info.total_size, info.cgfx_offset, info.cgfx_size, info.payload_tag,
                    info.cmdl_count, info.txob_count, info.shdr_count, info.sobj_count,
                    info.canm_count, info.dict_count, info.imag_count);
        return 1;
    }

    // Cross-check embedded CGFX slice with zero-heap nw4c_parser.h.
    static smt4::nw4c::CgfxInfo cg;
    if (!smt4::nw4c::parse_cgfx(data.data() + info.cgfx_offset, info.cgfx_size, cg)) {
        std::printf("FAIL: nw4c::parse_cgfx rejected embedded CGFX slice\n");
        return 1;
    }

    // Negative controls (3/3 must reject cleanly without OOB).
    smt4::atbc::AtbcInfo neg{};
    std::vector<uint8_t> bad_magic(data.begin(), data.begin() + 0x200);
    bad_magic[0] = 'X';
    if (smt4::atbc::parse_atbc(bad_magic.data(), bad_magic.size(), neg)) {
        std::printf("FAIL: bad_magic accepted\n");
        return 1;
    }
    if (smt4::atbc::parse_atbc(data.data(), 0x100u, neg)) {
        std::printf("FAIL: truncated_header accepted\n");
        return 1;
    }
    if (smt4::atbc::parse_atbc(data.data(), data.size() - 16u, neg)) {
        std::printf("FAIL: truncated_payload accepted\n");
        return 1;
    }

    std::printf("PASS: ATBC title_1.bam total=%u tag=%s cgfx=0x%x+%u "
                "(CMDL=%u TXOB=%u SHDR=%u SOBJ=%u CANM=%u DICT=%u IMAG=%u) "
                "cgfx_dicts=%u neg=3/3\n",
                info.total_size, info.payload_tag, info.cgfx_offset, info.cgfx_size,
                info.cmdl_count, info.txob_count, info.shdr_count, info.sobj_count,
                info.canm_count, info.dict_count, info.imag_count,
                cg.dict_count);
    return 0;
}
