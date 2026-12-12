#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MobiclipMoveNode;

struct MobiclipCtrlProcess {
    MobiclipMoveNode* move;      // +0x00
    MobiclipMoveNode* move_ncl;  // +0x04
    MobiclipMoveNode* move_ncr;  // +0x08
    u32 field_0c;                // +0x0C
    s32 state;                   // +0x10
    u8 flag_14;                  // +0x14
    u8 pad_15[0x03];             // +0x15..+0x18
    u8 flag_18;                  // +0x18
    u8 flag_19;                  // +0x19
    u8 flag_1a;                  // +0x1A
    char path[0x40];             // +0x1B
    u8 flag_5b;                  // +0x5B
    u8 pad_5c[0x10];             // +0x5C..+0x6C
    f32 field_6c;                // +0x6C
    u32 field_70;                // +0x70
};
static_assert(offsetof(MobiclipCtrlProcess, move) == 0x00);
static_assert(offsetof(MobiclipCtrlProcess, move_ncl) == 0x04);
static_assert(offsetof(MobiclipCtrlProcess, move_ncr) == 0x08);
static_assert(offsetof(MobiclipCtrlProcess, state) == 0x10);
static_assert(offsetof(MobiclipCtrlProcess, flag_18) == 0x18);
static_assert(offsetof(MobiclipCtrlProcess, flag_19) == 0x19);
static_assert(offsetof(MobiclipCtrlProcess, flag_1a) == 0x1A);
static_assert(offsetof(MobiclipCtrlProcess, path) == 0x1B);
static_assert(offsetof(MobiclipCtrlProcess, flag_5b) == 0x5B);
static_assert(offsetof(MobiclipCtrlProcess, field_6c) == 0x6C);
static_assert(offsetof(MobiclipCtrlProcess, field_70) == 0x70);
static_assert(sizeof(MobiclipCtrlProcess) == 0x74);

struct MobiclipProcessGlobal {
    u32 field_00;                  // +0x00
    MobiclipCtrlProcess* process;  // +0x04
};
static_assert(offsetof(MobiclipProcessGlobal, process) == 0x04);

constexpr u32 kMobiclipProcessAddr = 0x0044D048u;
constexpr u32 kMobiclipMovieNamesAddr = 0x0044D060u;

constexpr u32 kMoveProcInitAddr = 0x001DD178u;
constexpr u32 kMoveProcCleanupAddr = 0x002FEA58u;
constexpr u32 kMoveNcCallbackAddr = 0x002016CCu;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline MobiclipMoveNode* AsdProcess_CreateMove(
    const char* name,
    u32 a1,
    u32 a2,
    u32 a3,
    u32 init_fn,
    u32 cleanup_fn,
    MobiclipCtrlProcess* ctrl) {
    return reinterpret_cast<MobiclipMoveNode* (*)(
        const char*, u32, u32, u32, u32, u32, MobiclipCtrlProcess*)>(0x002C5978u)(
        name, a1, a2, a3, init_fn, cleanup_fn, ctrl);
}

inline MobiclipMoveNode* AsdProcess_CreateMoveNc(
    const char* name,
    u32 id,
    u32 a2,
    u32 a3,
    u32 callback_fn,
    u32 a5,
    MobiclipCtrlProcess* ctrl,
    MobiclipMoveNode* parent_move) {
    return reinterpret_cast<MobiclipMoveNode* (*)(
        const char*, u32, u32, u32, u32, u32, MobiclipCtrlProcess*, MobiclipMoveNode*)>(
        0x002C4C00u)(name, id, a2, a3, callback_fn, a5, ctrl, parent_move);
}

inline u32 AsdNode_HasState() {
    return reinterpret_cast<u32 (*)()>(0x0025B978u)();
}

inline void UiText_Format(char* dst, const char* fmt, const char* dir, const char* name) {
    // 0x002BE7FC is Thumb in code.bin (called via `blx`), so set bit 0 for interworking.
    reinterpret_cast<void (*)(char*, const char*, ...)>(0x002BE7FDu)(dst, fmt, dir, name);
}

inline void AsdStr_Copy(char* dst, const char* src) {
    reinterpret_cast<void (*)(char*, const char*)>(0x002BF86Cu)(dst, src);
}

} // namespace

extern "C" MobiclipMoveNode* h18_002ef664_candidate(s32 movie_index, u8 flag) {
    auto* const global_proc = reinterpret_cast<MobiclipProcessGlobal*>(
        static_cast<std::uintptr_t>(kMobiclipProcessAddr));
    const auto* const movie_names = reinterpret_cast<const char* const*>(
        static_cast<std::uintptr_t>(kMobiclipMovieNamesAddr));

    auto* const ctrl = static_cast<MobiclipCtrlProcess*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MobiclipCtrlProcess), 1u));
    global_proc->process = ctrl;
    AsdMem_Zero(ctrl, sizeof(MobiclipCtrlProcess));

    ctrl->move = AsdProcess_CreateMove(
        "Move", 2u, 0u, 0u, kMoveProcInitAddr, kMoveProcCleanupAddr, ctrl);
    ctrl->move_ncl = AsdProcess_CreateMoveNc(
        "Move NCL", 0x7Au, 0u, 0u, kMoveNcCallbackAddr, 0u, ctrl, ctrl->move);
    ctrl->move_ncr = AsdProcess_CreateMoveNc(
        "Move NCR", 0xD8u, 0u, 0u, kMoveNcCallbackAddr, 0u, ctrl, ctrl->move);

    if (AsdNode_HasState() != 0u) {
        ctrl->state = 9;
    } else if (movie_index == -1) {
        ctrl->state = 0;
        ctrl->flag_5b = 1u;
        ctrl->flag_18 = 0u;
        ctrl->flag_19 = 0u;
    } else {
        char local_path[0x40];
        UiText_Format(local_path, "%s/%s.moflex", "rom:/moflex", movie_names[movie_index]);
        ctrl->state = 2;
        AsdStr_Copy(ctrl->path, local_path);
        ctrl->flag_5b = 0u;
        ctrl->flag_18 = 0u;
        ctrl->field_6c = 0.0f;
        ctrl->field_70 = 0u;
        if (movie_index == 3) {
            ctrl->flag_18 = 1u;
        } else if (movie_index == 0x18 || movie_index == 0x19 ||
                   movie_index == 0x0B || movie_index == 0x0D || movie_index == 0x10) {
            ctrl->flag_19 = 1u;
        }
    }

    ctrl->flag_1a = flag;
    return ctrl->move;
}
