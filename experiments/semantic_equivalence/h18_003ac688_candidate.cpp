#include "types.h"

// Reconstruct the independent 0x003AC688 entry only.
extern "C" u32 h18_003ac688_candidate() {
    u8* const object = *reinterpret_cast<u8**>(0x0043D9E4u);
    object[0x1D] = 5;
    return reinterpret_cast<u32>(object);
}
