#include "mbm_parser.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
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
    const char* path = "extracted/romfs/saveLoadUI/saveloadUI.mbm";
    if (!load_file(path, raw)) {
        std::fprintf(stderr, "FAIL: missing %s\n", path);
        return 1;
    }

    static smt4::mbm::MbmFile mbm;
    if (!smt4::mbm::parse_mbm(raw.data(), raw.size(), mbm)) {
        std::fprintf(stderr, "FAIL: parse_mbm failed on %s\n", path);
        return 1;
    }

    // Negative controls: truncated header and truncated string body.
    static smt4::mbm::MbmFile neg;
    if (smt4::mbm::parse_mbm(raw.data(), 16u, neg) ||
        smt4::mbm::parse_mbm(raw.data(), raw.size() / 2u, neg)) {
        std::fprintf(stderr, "FAIL: truncated MBM unexpectedly parsed\n");
        return 1;
    }

    std::printf("[MBM] %s (%zu B): slots=%u decoded=%u\n",
                path, raw.size(), mbm.entry_count, mbm.decoded_count);
    for (uint32_t i = 0; i < mbm.decoded_count; ++i) {
        std::printf("  [%u] \"%s\"\n", mbm.entries[i].id, mbm.entries[i].text);
    }

    if (mbm.decoded_count != 6u ||
        std::strstr(mbm.entries[0].text, "Overwriting") == nullptr ||
        std::strcmp(mbm.entries[3].text, "Save complete.") != 0 ||
        std::strcmp(mbm.entries[5].text, "Load complete.") != 0) {
        std::fprintf(stderr, "FAIL: decoded MBM text mismatch\n");
        return 1;
    }
    std::printf("PASS: saveloadUI.mbm parsed (6/6 messages decoded) + 2/2 negative controls rejected (0 OOB)\n");
    return 0;
}
