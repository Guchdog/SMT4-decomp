#include "types.h"

extern "C" u32 func_00124f0c(u32 code) {
    const u8* const ptr = *reinterpret_cast<const u8* const*>(0x0043DA2Cu);
    if (ptr == nullptr) {
        return 0u;
    }
    #pragma clang loop unroll(disable)
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 slot_code = ptr[i * 4u + 0x494u];
        const bool match = (slot_code == code) ||
                           (slot_code == 8u && code == 4u) ||
                           (slot_code == 9u && code == 3u);
        if (match && ptr[i + 0x4B8u] != 0u) {
            return 1u;
        }
    }
    return 0u;
}
