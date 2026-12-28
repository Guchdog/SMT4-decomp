// Host unit test for zero-heap Atlus FLW0 FlowScript VM (tools/pc_host/flw0_vm.h).
// Executes real procedures from camp/config.bf and saveLoadUI/saveloadUI.bf.
#include <cstdio>
#include <cstring>
#include <vector>

#include "flw0_parser.h"
#include "flw0_vm.h"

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
    uint32_t count = 0;
    uint32_t ids[16]{};
    int32_t  arg0[16]{};
};

static int32_t record_comm(uint32_t comm_id, const int32_t* args, uint32_t argc, void* user) {
    auto* log = static_cast<CommLog*>(user);
    if (log->count < 16u) {
        log->ids[log->count] = comm_id;
        log->arg0[log->count] = (argc > 0u) ? args[0] : -1;
    }
    ++log->count;
    return 1;
}

static bool test_proc(
    const std::vector<uint8_t>& data,
    const smt4::flw0::Flw0Info& info,
    const char* name,
    uint32_t expected_comms,
    uint32_t first_comm_id,
    int32_t first_arg0) {
    const int idx = smt4::flw0::find_proc_index(info, name);
    if (idx < 0) {
        std::printf("FAIL: proc '%s' not found\n", name);
        return false;
    }
    CommLog log{};
    const auto r = smt4::flw0::run_proc(
        data.data(), data.size(), info, static_cast<uint32_t>(idx), record_comm, &log);
    if (!r.ok || !r.ended || r.comm_calls != expected_comms ||
        log.ids[0] != first_comm_id || log.arg0[0] != first_arg0) {
        std::printf("FAIL: proc '%s' ok=%d ended=%d comms=%u (exp %u) id0=0x%x arg0=%d\n",
                    name, r.ok, r.ended, r.comm_calls, expected_comms, log.ids[0], log.arg0[0]);
        return false;
    }
    return true;
}

int main() {
    std::vector<uint8_t> cfg_data, sl_data;
    if (!load_file("extracted/romfs/camp/config.bf", cfg_data) ||
        !load_file("extracted/romfs/saveLoadUI/saveloadUI.bf", sl_data)) {
        std::printf("FAIL: could not load .bf test scripts\n");
        return 1;
    }

    static smt4::flw0::Flw0Info cfg, sl;
    if (!smt4::flw0::parse_flw0(cfg_data.data(), cfg_data.size(), cfg) ||
        !smt4::flw0::parse_flw0(sl_data.data(), sl_data.size(), sl)) {
        std::printf("FAIL: parse_flw0 failed\n");
        return 1;
    }

    if (!test_proc(cfg_data, cfg, "Config_Home",        1u, 0x4Eu, 2) ||
        !test_proc(cfg_data, cfg, "Config_Change",      2u, 0x21u, 0) ||
        !test_proc(cfg_data, cfg, "SoundConfig_Change", 2u, 0x21u, 3) ||
        !test_proc(sl_data,  sl,  "Saving_Msg",         1u, 0x4Eu, 2) ||
        !test_proc(sl_data,  sl,  "Loading_Msg",        1u, 0x4Eu, 4)) {
        return 1;
    }

    // Negative controls (2/2 must fail cleanly without OOB).
    const auto bad_proc = smt4::flw0::run_proc(cfg_data.data(), cfg_data.size(), cfg, 99u, record_comm, nullptr);
    const auto bad_trunc = smt4::flw0::run_proc(cfg_data.data(), 0x80u, cfg, 0u, record_comm, nullptr);
    if (bad_proc.ok || bad_trunc.ok) {
        std::printf("FAIL: negative control unexpectedly succeeded\n");
        return 1;
    }

    std::printf("PASS: flw0_vm executed 5/5 real procs (config.bf:3, saveloadUI.bf:2) comms=7 neg=2/2\n");
    return 0;
}
