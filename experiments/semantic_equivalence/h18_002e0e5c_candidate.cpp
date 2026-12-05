#include "types.h"

using H18Table = const u32*;
static u32 h18_convert(u32 bits, H18Table table) {
    const u32 sign = (bits >> 31) << 23;
    if ((bits & 0x7fffffffu) == 0) return sign;
    const u32 index = (bits << 1) >> 24;
    const u32 mantissa = (bits << 9) >> 16;
    return table[index] | mantissa | sign;
}

extern "C" void h18_002e0e5c_candidate(const u32* input, H18Table table,
                                         float f0, float f1, float f2,
                                         float f3, float f4, u32* groups) {
    const u32 fixed127 = table[127];
    const u32 v0 = h18_convert(__builtin_bit_cast(u32, f0), table);
    const u32 v1 = h18_convert(__builtin_bit_cast(u32, f1), table);
    const u32 v2 = h18_convert(__builtin_bit_cast(u32, f2), table);
    const u32 v3 = h18_convert(__builtin_bit_cast(u32, f3), table);
    const u32 v4 = h18_convert(__builtin_bit_cast(u32, f4), table);
    const u32 v5 = h18_convert(input[0], table);
    const u32 v6 = h18_convert(input[1], table);
    const u32 v7 = h18_convert(input[2], table);
    const u32 v8 = h18_convert(input[3], table);

    groups[0] = v0 | (v1 << 24);
    groups[1] = (v2 << 16) | (v1 >> 8);
    groups[2] = (fixed127 << 8) | (v2 >> 16);
    groups[3] = v5 | (v6 << 24);
    groups[4] = (v7 << 16) | (v6 >> 8);
    groups[5] = (v8 << 8) | (v7 >> 16);
    groups[6] = v3 | (v4 << 24);
    groups[7] = v4 >> 8;
    // The helper consumes groups[0..2], [3..5], and [6..7]. The original
    // frame's final word at sp+0x20 is left unwritten and is not consumed.
}
