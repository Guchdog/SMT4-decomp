// Host unit test for zero-heap tools/pc_host/flw0_parser.h against saveloadUI.bf.
#include <cstdio>
#include <cstring>
#include <vector>

#include "flw0_parser.h"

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
    const char* path = "extracted/romfs/saveLoadUI/saveloadUI.bf";
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: could not read %s\n", path);
        return 1;
    }

    smt4::flw0::Flw0Info info{};
    if (!smt4::flw0::parse_flw0(data.data(), data.size(), info)) {
        std::printf("FAIL: parse_flw0 rejected %s\n", path);
        return 1;
    }
    if (info.section_count != 5u || info.proc_count != 6u || info.opcode_count != 28u) {
        std::printf("FAIL: unexpected FLW0 counts (sec=%u procs=%u opcodes=%u)\n",
                    info.section_count, info.proc_count, info.opcode_count);
        return 1;
    }
    if (std::strcmp(info.procs[0].name, "Save_Write") != 0 ||
        std::strcmp(info.procs[1].name, "Saving_Msg") != 0 ||
        std::strcmp(info.procs[2].name, "Save_End") != 0 ||
        std::strcmp(info.procs[3].name, "Loading_Msg") != 0 ||
        std::strcmp(info.procs[4].name, "Load_End") != 0) {
        std::printf("FAIL: unexpected proc names\n");
        return 1;
    }

    // Negative controls (2/2 must reject cleanly without OOB).
    smt4::flw0::Flw0Info neg{};
    std::vector<uint8_t> bad_magic = data;
    bad_magic[8] = 'X';
    if (smt4::flw0::parse_flw0(bad_magic.data(), bad_magic.size(), neg)) {
        std::printf("FAIL: bad_magic accepted\n");
        return 1;
    }
    if (smt4::flw0::parse_flw0(data.data(), 0x80u, neg)) {
        std::printf("FAIL: truncated accepted\n");
        return 1;
    }

    std::printf("PASS: FLW0 saveloadUI.bf sec=%u procs=%u opcodes=%u (%s, %s, %s, %s, %s) neg=2/2\n",
                info.section_count, info.proc_count, info.opcode_count,
                info.procs[0].name, info.procs[1].name, info.procs[2].name,
                info.procs[3].name, info.procs[4].name);
    return 0;
}
