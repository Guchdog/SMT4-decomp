#include "nw4c_parser.h"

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
    const char* dvlb_files[] = {
        "extracted/romfs/DefaultTextureVS.shbin",
        "extracted/romfs/UserRenderCommandShader.shbin",
    };
    const char* cgfx_files[] = {
        "extracted/romfs/nwgfx_DefaultShader.bcsdr",
        "extracted/romfs/nwgfx_ShadowShader.bcsdr",
        "extracted/romfs/ShadowModel.bcmdl",
    };

    int failures = 0;
    for (const char* path : dvlb_files) {
        std::vector<uint8_t> buf;
        if (!load_file(path, buf)) {
            std::fprintf(stderr, "FAIL: could not read %s\n", path);
            ++failures;
            continue;
        }
        smt4::nw4c::DvlbInfo info;
        if (!smt4::nw4c::parse_dvlb(buf.data(), buf.size(), info)) {
            std::fprintf(stderr, "FAIL: parse_dvlb failed on %s\n", path);
            ++failures;
            continue;
        }
        std::printf("[DVLB] %s (%u B): dvlp@0x%x ver=0x%x insns=%u descs=%u dvles=%u\n",
                    path, info.file_size, info.dvlp_offset, info.dvlp_version,
                    info.insn_count, info.desc_count, info.dvle_count);
        for (uint32_t i = 0; i < info.dvle_count; ++i) {
            const auto& e = info.dvles[i];
            std::printf("  DVLE[%u] @0x%x ver=0x%x type=%u main=[%u..%u] const=%u lbl=%u out=%u uni=%u syms(%u):",
                        i, e.offset, e.version, e.type, e.main_start, e.main_end,
                        e.const_count, e.label_count, e.out_reg_count, e.uniform_count, e.symbol_count);
            for (uint32_t s = 0; s < e.symbol_count; ++s) {
                std::printf(" %s", e.symbols[s]);
            }
            std::printf("\n");
        }
        // Negative control: truncated buffer must fail safely without OOB.
        smt4::nw4c::DvlbInfo neg;
        if (smt4::nw4c::parse_dvlb(buf.data(), buf.size() / 2u, neg)) {
            std::fprintf(stderr, "FAIL: truncated %s unexpectedly parsed\n", path);
            ++failures;
        }
    }

    for (const char* path : cgfx_files) {
        std::vector<uint8_t> buf;
        if (!load_file(path, buf)) {
            std::fprintf(stderr, "FAIL: could not read %s\n", path);
            ++failures;
            continue;
        }
        smt4::nw4c::CgfxInfo info;
        if (!smt4::nw4c::parse_cgfx(buf.data(), buf.size(), info)) {
            std::fprintf(stderr, "FAIL: parse_cgfx failed on %s\n", path);
            ++failures;
            continue;
        }
        std::printf("[CGFX] %s (%u B): ver=0x%08x secs=%u data@0x%x(%u B) dicts=%u\n",
                    path, info.file_size, info.version, info.section_count,
                    info.data_offset, info.data_size, info.dict_count);
        for (uint32_t i = 0; i < info.dict_count; ++i) {
            const auto& d = info.dicts[i];
            std::printf("  DICT[%u=%s] @0x%x count=%u:", d.slot,
                        smt4::nw4c::cgfx_dict_slot_name(d.slot), d.offset, d.parsed_count);
            for (uint32_t k = 0; k < d.parsed_count; ++k) {
                std::printf(" %s", d.names[k]);
            }
            std::printf("\n");
        }
        // Negative control: truncated buffer must fail safely without OOB.
        smt4::nw4c::CgfxInfo neg;
        if (smt4::nw4c::parse_cgfx(buf.data(), buf.size() / 2u, neg)) {
            std::fprintf(stderr, "FAIL: truncated %s unexpectedly parsed\n", path);
            ++failures;
        }
    }

    if (failures == 0) {
        std::printf("PASS: 5/5 real NW4C files parsed + 5/5 truncated negative controls rejected (0 OOB)\n");
        return 0;
    }
    return 1;
}
