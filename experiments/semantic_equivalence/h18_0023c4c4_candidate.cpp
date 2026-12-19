#include "types.h"
#include <cstddef>

namespace {

struct BattleActionNode {
    u8 pad_00[0x04]; // +0x00..+0x04
    u8 kind_04;      // +0x04
    u8 flags_05;     // +0x05
    u8 pad_06[0x0E]; // +0x06..+0x14
    u32 field_14;    // +0x14
    u8 pad_18[0x10]; // +0x18..+0x28
    u32 fval_28;     // +0x28 (bit-exact IEEE-754 float bits from stack slots)
    u8 pad_2c[0x20]; // +0x2C..+0x4C
    u32 field_4c;    // +0x4C
};
static_assert(offsetof(BattleActionNode, kind_04) == 0x04);
static_assert(offsetof(BattleActionNode, flags_05) == 0x05);
static_assert(offsetof(BattleActionNode, field_14) == 0x14);
static_assert(offsetof(BattleActionNode, fval_28) == 0x28);
static_assert(offsetof(BattleActionNode, field_4c) == 0x4C);

inline void* GetActionMgr() {
    return *reinterpret_cast<void* const*>(0x00434290u);
}

inline BattleActionNode* btlActionReflect_func_00226b2c(
    void* mgr, s32 delay, u32 zero_arg, u32 param1) {
    return reinterpret_cast<BattleActionNode* (*)(void*, s32, u32, u32)>(0x00226B2Cu)(
        mgr, delay, zero_arg, param1);
}

} // namespace

// Note: val1_bits/val2_bits arrive in integer stack slots [sp+0x04]/[sp+0x08]
// (the original uses vldr into s17/s16 and vstr to +0x28 with no arithmetic).
extern "C" u32 h18_0023c4c4_candidate(
    s32 param0,
    u32 param1,
    u32 param2,
    u32 param3,
    s32 delay_delta,
    u32 val1_bits,
    u32 val2_bits,
    u32 keep_flags) {
    BattleActionNode* const first = btlActionReflect_func_00226b2c(
        GetActionMgr(), static_cast<s16>(param0), 0u, param1);
    if (keep_flags == 0u) {
        first->flags_05 |= 4u;
    }
    first->kind_04 = 0x21u;
    first->field_14 = param2;
    first->fval_28 = val1_bits;
    first->field_4c = param3;

    BattleActionNode* const second = btlActionReflect_func_00226b2c(
        GetActionMgr(), static_cast<s16>(param0 + delay_delta), 0u, param1);
    if (keep_flags == 0u) {
        second->flags_05 |= 4u;
    }
    second->kind_04 = 0x22u;
    second->field_14 = param2;
    second->fval_28 = val2_bits;
    second->field_4c = 0u;

    return 1u;
}
