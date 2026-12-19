#include "types.h"
#include <cstddef>

namespace {

struct BattleUiContext {
    u8 pad_00[0x2230];   // +0x0000..+0x2230
    u32 field_2230;      // +0x2230
    u8 pad_2234[0x226C]; // +0x2234..+0x44A0
    u32 flags_44a0;      // +0x44A0
};
static_assert(offsetof(BattleUiContext, field_2230) == 0x2230);
static_assert(offsetof(BattleUiContext, flags_44a0) == 0x44A0);

inline BattleUiContext* ui_func_00293c98() {
    return reinterpret_cast<BattleUiContext* (*)()>(0x00293C98u)();
}

inline u32 btlHelp_func_0022a640(
    u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, s32 a6) {
    return reinterpret_cast<u32 (*)(u32, u32, u32, u32, u32, u32, s32)>(0x0022A640u)(
        a0, a1, a2, a3, a4, a5, a6);
}

constexpr u32 kSkipMask = 0x140u;

} // namespace

extern "C" u32 h18_0022a76c_candidate(u32 arg0, u32 arg1, u32 arg2) {
    BattleUiContext* ctx = ui_func_00293c98();
    if ((ctx->flags_44a0 & kSkipMask) != 0u) {
        return 0u;
    }

    if (arg1 != 0u) {
        return btlHelp_func_0022a640(1u, 0u, arg0, ctx->field_2230, arg1, arg2, 0x0D);
    }

    ctx = ui_func_00293c98();
    if ((ctx->flags_44a0 & kSkipMask) != 0u) {
        return 0u;
    }

    return btlHelp_func_0022a640(0u, 0u, arg0, ctx->field_2230, 0u, arg2, -1);
}
