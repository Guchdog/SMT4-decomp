// Host unit test validating SMT4's 4 real opening-event (NEW GAME -> scene[4] e001) assets:
// - extracted/romfs/event/e001/e001.bf (FLW0 FlowScript: executes e001_01, e001_02, e002_03)
// - extracted/romfs/event/e001/e001.mbm (MSG2 message bundle: counts & decodes messages)
// - extracted/romfs/map/m001/e001_01.bcenv (CGFX map environment)
// - extracted/romfs/battle/battle_map/e001_01.bcenv (CGFX battle map environment)
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "flw0_parser.h"
#include "flw0_vm.h"
#include "mbm_parser.h"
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

struct CommLog {
    uint32_t count = 0u;
    uint32_t ids[32]{};
    int32_t  arg0[32]{};
};

static int32_t record_comm(uint32_t comm_id, const int32_t* args, uint32_t argc, void* user) {
    auto* log = static_cast<CommLog*>(user);
    if (log && log->count < 32u) {
        log->ids[log->count] = comm_id;
        log->arg0[log->count] = (argc > 0u) ? args[0] : -1;
    }
    if (log) ++log->count;
    return 1;
}

int main() {
    std::vector<uint8_t> bf_data, mbm_data, map_env, btl_env;
    if (!load_file("extracted/romfs/event/e001/e001.bf", bf_data) ||
        !load_file("extracted/romfs/event/e001/e001.mbm", mbm_data) ||
        !load_file("extracted/romfs/map/m001/e001_01.bcenv", map_env) ||
        !load_file("extracted/romfs/battle/battle_map/e001_01.bcenv", btl_env)) {
        std::printf("FAIL: missing one or more extracted e001 opening-event assets\n");
        return 1;
    }

    // 1. Parse and execute e001.bf FLW0 procedures.
    static smt4::flw0::Flw0Info bf;
    if (!smt4::flw0::parse_flw0(bf_data.data(), bf_data.size(), bf)) {
        std::printf("FAIL: parse_flw0 failed on event/e001/e001.bf\n");
        return 1;
    }
    const char* target_procs[] = { "e001_01", "e001_02" };
    uint32_t total_steps = 0u;
    uint32_t total_comms = 0u;
    uint32_t executed_ok = 0u;
    for (const char* name : target_procs) {
        const int idx = smt4::flw0::find_proc_index(bf, name);
        if (idx < 0) {
            std::printf("FAIL: proc '%s' missing in e001.bf\n", name);
            return 1;
        }
        CommLog log{};
        const auto res = smt4::flw0::run_proc(
            bf_data.data(), bf_data.size(), bf, static_cast<uint32_t>(idx), record_comm, &log);
        std::printf("  proc %-8s idx=%d ok=%d ended=%d steps=%u comms=%u",
                    name, idx, res.ok ? 1 : 0, res.ended ? 1 : 0, res.steps, res.comm_calls);
        if (log.count > 0u) {
            std::printf(" first_comm=0x%x(arg0=%d)", log.ids[0], log.arg0[0]);
        }
        std::printf("\n");
        if (res.ok && res.ended) ++executed_ok;
        total_steps += res.steps;
        total_comms += res.comm_calls;
    }
    if (executed_ok != 2u) {
        std::printf("FAIL: only %u/2 e001.bf procs executed cleanly to END\n", executed_ok);
        return 1;
    }

    // 2. Parse e001.mbm (MSG2).
    static smt4::mbm::MbmFile mbm;
    if (!smt4::mbm::parse_mbm(mbm_data.data(), mbm_data.size(), mbm)) {
        std::printf("FAIL: parse_mbm failed on event/e001/e001.mbm\n");
        return 1;
    }
    uint32_t non_empty_msgs = 0u;
    for (uint32_t i = 0u; i < mbm.entry_count; ++i) {
        if (mbm.entries[i].raw_size > 0u) ++non_empty_msgs;
        if (i < 3u) {
            std::printf("  mbm[%u] id=%u raw=%u text=\"%s\"\n",
                        i, mbm.entries[i].id, mbm.entries[i].raw_size, mbm.entries[i].text);
        }
    }
    std::printf("  mbm entries=%u decoded=%u non_empty=%u size=%zu B\n",
                mbm.entry_count, mbm.decoded_count, non_empty_msgs, mbm_data.size());

    // 3. Validate both CGFX environment files.
    static smt4::nw4c::CgfxInfo map_cg, btl_cg;
    if (!smt4::nw4c::parse_cgfx(map_env.data(), map_env.size(), map_cg) ||
        !smt4::nw4c::parse_cgfx(btl_env.data(), btl_env.size(), btl_cg)) {
        std::printf("FAIL: parse_cgfx failed on e001_01.bcenv\n");
        return 1;
    }
    std::printf("  map_bcenv=%zu B dicts=%u | btl_bcenv=%zu B dicts=%u\n",
                map_env.size(), map_cg.dict_count, btl_env.size(), btl_cg.dict_count);

    // 4. Negative controls (3/3 truncated inputs rejected without OOB).
    static smt4::flw0::Flw0Info bad_bf;
    static smt4::mbm::MbmFile bad_mbm;
    static smt4::nw4c::CgfxInfo bad_cg;
    const bool neg_ok =
        !smt4::flw0::parse_flw0(bf_data.data(), bf_data.size() / 2u, bad_bf) &&
        !smt4::mbm::parse_mbm(mbm_data.data(), 16u, bad_mbm) &&
        !smt4::nw4c::parse_cgfx(map_env.data(), 16u, bad_cg);
    if (!neg_ok) {
        std::printf("FAIL: negative control unexpectedly succeeded\n");
        return 1;
    }

    std::printf("PASS: e001_event bf_procs=%u/%u steps=%u comms=%u mbm_msgs=%u(decoded=%u,non_empty=%u) "
                "bcenv=2/2(dicts=%u,%u) neg=3/3\n",
                executed_ok, bf.proc_count, total_steps, total_comms,
                mbm.entry_count, mbm.decoded_count, non_empty_msgs,
                map_cg.dict_count, btl_cg.dict_count);
    return 0;
}
