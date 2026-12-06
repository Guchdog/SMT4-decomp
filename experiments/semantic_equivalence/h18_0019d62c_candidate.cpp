#include "types.h"

extern "C" s32 func_0019d62c(const void* a, const void* b) {
    const auto* lhs = static_cast<const s8*>(a);
    const auto* rhs = static_cast<const s8*>(b);
    const s32 diff1 = static_cast<s32>(rhs[1]) - static_cast<s32>(lhs[1]);
    if (diff1 != 0) {
        return diff1;
    }
    return static_cast<s32>(rhs[2]) - static_cast<s32>(lhs[2]);
}
