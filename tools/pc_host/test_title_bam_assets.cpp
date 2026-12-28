// Host unit test decoding SMT4's real 1.90 MiB 3D title scene (title/title_1.bam)
// via zero-heap atbc_parser.h + nw4c_parser.h.
#include <cstdio>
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

    smt4::atbc::AtbcInfo atbc{};
    if (!smt4::atbc::parse_atbc(data.data(), data.size(), atbc)) {
        std::printf("FAIL: parse_atbc failed on %s\n", path);
        return 1;
    }
    if (atbc.cgfx_offset + atbc.cgfx_size > data.size()) {
        std::printf("FAIL: embedded CGFX out of bounds\n");
        return 1;
    }

    static smt4::nw4c::CgfxInfo cg;
    if (!smt4::nw4c::parse_cgfx(data.data() + atbc.cgfx_offset, atbc.cgfx_size, cg)) {
        std::printf("FAIL: parse_cgfx failed on embedded title_1.bam CGFX\n");
        return 1;
    }
    if (cg.dict_count < 4u || atbc.cmdl_count != 1u || atbc.txob_count < 16u ||
        atbc.shdr_count < 8u || atbc.sobj_count < 16u || atbc.canm_count < 1u) {
        std::printf("FAIL: unexpected title_1.bam counts (dicts=%u CMDL=%u TXOB=%u SHDR=%u SOBJ=%u CANM=%u)\n",
                    cg.dict_count, atbc.cmdl_count, atbc.txob_count,
                    atbc.shdr_count, atbc.sobj_count, atbc.canm_count);
        return 1;
    }

    const char* sample_cmdl = "<none>";
    const char* sample_txob = "<none>";
    const char* sample_shdr = "<none>";
    const char* sample_anim = "<none>";
    for (uint32_t i = 0; i < cg.dict_count; ++i) {
        const auto& d = cg.dicts[i];
        const char* sn = smt4::nw4c::cgfx_dict_slot_name(d.slot);
        if (d.parsed_count > 0u) {
            if (std::strcmp(sn, "CMDL") == 0) sample_cmdl = d.names[0];
            else if (std::strcmp(sn, "TXOB") == 0) sample_txob = d.names[0];
            else if (std::strcmp(sn, "SHDR") == 0) sample_shdr = d.names[0];
            else if (std::strcmp(sn, "MTAN") == 0 || std::strcmp(sn, "SKAN") == 0 ||
                     std::strcmp(sn, "VSAN") == 0) {
                if (std::strcmp(sample_anim, "<none>") == 0) sample_anim = d.names[0];
            }
        }
        std::printf("  DICT[%u] %s declared=%u parsed=%u", i, sn, d.declared_count, d.parsed_count);
        for (uint32_t j = 0; j < d.parsed_count && j < 4u; ++j) {
            std::printf(" \"%s\"", d.names[j]);
        }
        std::printf("\n");
    }

    std::printf("PASS: title_1.bam CGFX dicts=%u CMDL=%u(%s) TXOB=%u(%s) SHDR=%u(%s) SOBJ=%u CANM=%u(%s)\n",
                cg.dict_count,
                atbc.cmdl_count, sample_cmdl,
                atbc.txob_count, sample_txob,
                atbc.shdr_count, sample_shdr,
                atbc.sobj_count,
                atbc.canm_count, sample_anim);
    return 0;
}
