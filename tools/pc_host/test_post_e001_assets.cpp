// Host unit test validating all 12 real post-e001 opening/Mikado/battle RomFS assets:
//   - event/e002/{e002.bf, e002.mbm}, map/L002/e002.bcenv, battle/battle_map/e002_02.bcenv
//   - mikado/m001/{m001a.bf, m001a.mbm, m001.bf, m001.mbm}
//   - map/m010/{m010.bf, m010.mbm}
//   - battle/event/BtlEvent005/ProTable_BtlEvent005.tbb
//   - battle/event/BtlEvent035/BtlEvent035.mbm
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "flw0_parser.h"
#include "flw0_vm.h"
#include "mbm_parser.h"
#include "nw4c_parser.h"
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

static int32_t noop_comm(uint32_t /*id*/, const int32_t* /*args*/, uint32_t /*argc*/, void* /*user*/) {
    return 1;
}

static bool check_bf(const char* path, uint32_t& out_procs, uint32_t& out_ended) {
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: missing %s\n", path);
        return false;
    }
    static smt4::flw0::Flw0Info info;
    if (!smt4::flw0::parse_flw0(data.data(), data.size(), info)) {
        std::printf("FAIL: parse_flw0 failed on %s\n", path);
        return false;
    }
    out_procs = info.proc_count;
    out_ended = 0u;
    const char* first_name = (info.proc_count > 0u) ? info.procs[0].name : "<none>";
    if (info.proc_count > 0u) {
        const auto res = smt4::flw0::run_proc(data.data(), data.size(), info, 0u, noop_comm, nullptr, 512u);
        std::printf("  BF  %-44s %5zu B procs=%2u ops=%3u run[0](%s): ok=%d ended=%d steps=%u comms=%u\n",
                    path, data.size(), info.proc_count, info.opcode_count, first_name,
                    res.ok ? 1 : 0, res.ended ? 1 : 0, res.steps, res.comm_calls);
        if (res.ok && res.ended) ++out_ended;
    } else {
        std::printf("  BF  %-44s %5zu B procs=0 ops=%u\n", path, data.size(), info.opcode_count);
    }
    return true;
}

static bool check_mbm(const char* path, uint32_t& out_msgs, uint32_t& out_decoded, bool print_sample, bool allow_empty = false) {
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: missing %s\n", path);
        return false;
    }
    if (allow_empty && data.size() == 32u &&
        std::memcmp(data.data() + 4u, "MSG2", 4u) == 0 &&
        smt4::mbm::rd_u32_le(data.data() + 0x10u) == 0u) {
        out_msgs = 0u;
        out_decoded = 0u;
        std::printf("  MBM %-44s %5zu B msgs=0 (header-only empty MSG2)\n", path, data.size());
        return true;
    }
    static smt4::mbm::MbmFile mbm;
    if (!smt4::mbm::parse_mbm(data.data(), data.size(), mbm)) {
        std::printf("FAIL: parse_mbm failed on %s\n", path);
        return false;
    }
    out_msgs = mbm.entry_count;
    out_decoded = mbm.decoded_count;
    std::printf("  MBM %-44s %5zu B msgs=%u decoded=%u\n",
                path, data.size(), mbm.entry_count, mbm.decoded_count);
    if (print_sample && mbm.decoded_count > 0u) {
        std::printf("      sample[0]=\"%s\"\n", mbm.entries[0].text);
    }
    return true;
}

static bool check_bcenv(const char* path, uint32_t& out_dicts) {
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: missing %s\n", path);
        return false;
    }
    static smt4::nw4c::CgfxInfo cg;
    if (!smt4::nw4c::parse_cgfx(data.data(), data.size(), cg)) {
        std::printf("FAIL: parse_cgfx failed on %s\n", path);
        return false;
    }
    out_dicts = cg.dict_count;
    std::printf("  ENV %-44s %5zu B dicts=%u\n", path, data.size(), cg.dict_count);
    return true;
}

static bool check_tbb(const char* path, uint32_t& out_tables, uint32_t& out_recs) {
    std::vector<uint8_t> data;
    if (!load_file(path, data)) {
        std::printf("FAIL: missing %s\n", path);
        return false;
    }
    static smt4::tbb::TbbInfo tbb;
    if (!smt4::tbb::parse_tbb(data.data(), data.size(), tbb)) {
        std::printf("FAIL: parse_tbb failed on %s\n", path);
        return false;
    }
    out_tables = tbb.table_count;
    out_recs = (tbb.table_count > 0u) ? tbb.tables[0].payload_size : 0u;
    std::printf("  TBB %-44s %5zu B tables=%u payload0=%u B\n", path, data.size(), out_tables, out_recs);
    return true;
}

int main() {
    uint32_t bf_ok = 0u, bf_procs = 0u, bf_ended = 0u;
    const char* bfs[] = {
        "extracted/romfs/event/e002/e002.bf",
        "extracted/romfs/mikado/m001/m001a.bf",
        "extracted/romfs/mikado/m001/m001.bf",
        "extracted/romfs/map/m010/m010.bf",
    };
    for (const char* p : bfs) {
        uint32_t np = 0u, ne = 0u;
        if (!check_bf(p, np, ne)) return 1;
        ++bf_ok;
        bf_procs += np;
        bf_ended += ne;
    }

    uint32_t mbm_ok = 0u, mbm_msgs = 0u, mbm_dec = 0u;
    const char* mbms[] = {
        "extracted/romfs/event/e002/e002.mbm",
        "extracted/romfs/mikado/m001/m001a.mbm",
        "extracted/romfs/mikado/m001/m001.mbm",
        "extracted/romfs/map/m010/m010.mbm",
        "extracted/romfs/battle/event/BtlEvent035/BtlEvent035.mbm",
    };
    for (size_t i = 0; i < sizeof(mbms) / sizeof(mbms[0]); ++i) {
        uint32_t nm = 0u, nd = 0u;
        if (!check_mbm(mbms[i], nm, nd, i < 4u, /*allow_empty=*/(i == 4u))) return 1;
        ++mbm_ok;
        mbm_msgs += nm;
        mbm_dec += nd;
    }

    uint32_t d0 = 0u, d1 = 0u;
    if (!check_bcenv("extracted/romfs/map/L002/e002.bcenv", d0) ||
        !check_bcenv("extracted/romfs/battle/battle_map/e002_02.bcenv", d1)) {
        return 1;
    }

    uint32_t tbb_tables = 0u, tbb_recs = 0u;
    if (!check_tbb("extracted/romfs/battle/event/BtlEvent005/ProTable_BtlEvent005.tbb", tbb_tables, tbb_recs)) {
        return 1;
    }

    // Negative controls (3/3 truncated inputs rejected without OOB).
    std::vector<uint8_t> tmp;
    load_file(bfs[0], tmp);
    static smt4::flw0::Flw0Info bad_bf;
    static smt4::mbm::MbmFile bad_mbm;
    static smt4::tbb::TbbInfo bad_tbb;
    if (smt4::flw0::parse_flw0(tmp.data(), 16u, bad_bf) ||
        smt4::mbm::parse_mbm(tmp.data(), 16u, bad_mbm) ||
        smt4::tbb::parse_tbb(tmp.data(), 16u, bad_tbb)) {
        std::printf("FAIL: negative control unexpectedly succeeded\n");
        return 1;
    }

    std::printf("PASS: post_e001_assets files=12/12 bf=%u/4(procs=%u,run0_end=%u/4) "
                "mbm=%u/5(msgs=%u,dec=%u) bcenv=2/2(dicts=%u,%u) tbb=1/1(tables=%u,rec0=%u) neg=3/3\n",
                bf_ok, bf_procs, bf_ended, mbm_ok, mbm_msgs, mbm_dec, d0, d1, tbb_tables, tbb_recs);
    return 0;
}
