#include "engine/runtime_blocks2.h"

namespace {

using smt4::engine::PlaneFilterState;

__attribute__((always_inline)) inline u32 Load32(const u8* p) {
    return static_cast<u32>(p[0]) |
           (static_cast<u32>(p[1]) << 8) |
           (static_cast<u32>(p[2]) << 16) |
           (static_cast<u32>(p[3]) << 24);
}

inline u32 Uxtb16(u32 value) {
    return value & 0x00FF00FFu;
}

inline u32 Ror8(u32 value) {
    return (value >> 8) | (value << 24);
}

inline u32 Pkhbt(u32 bottom, u32 top) {
    return (bottom & 0xFFFFu) | ((top & 0xFFFFu) << 16);
}

inline u32 Pkhtb(u32 top, u32 shift_source) {
    return (top & 0xFFFF0000u) | (shift_source >> 16);
}

inline u32 Uhadd8(u32 a, u32 b) {
    u32 result = 0;
    for (u32 lane = 0; lane < 4; ++lane) {
        const u32 av = (a >> (lane * 8)) & 0xFFu;
        const u32 bv = (b >> (lane * 8)) & 0xFFu;
        result |= ((av + bv) >> 1) << (lane * 8);
    }
    return result;
}

inline u32 Uqsub8(u32 a, u32 b) {
    u32 result = 0;
    for (u32 lane = 0; lane < 4; ++lane) {
        const s32 av = static_cast<s32>((a >> (lane * 8)) & 0xFFu);
        const s32 bv = static_cast<s32>((b >> (lane * 8)) & 0xFFu);
        const u32 diff = static_cast<u32>(av > bv ? av - bv : 0);
        result |= diff << (lane * 8);
    }
    return result;
}

inline u32 Uqadd8(u32 a, u32 b) {
    u32 result = 0;
    for (u32 lane = 0; lane < 4; ++lane) {
        const u32 av = (a >> (lane * 8)) & 0xFFu;
        const u32 bv = (b >> (lane * 8)) & 0xFFu;
        const u32 sum = av + bv;
        result |= (sum > 255u ? 255u : sum) << (lane * 8);
    }
    return result;
}

inline u32 Uadd8(u32 a, u32 b) {
    u32 result = 0;
    for (u32 lane = 0; lane < 4; ++lane) {
        const u32 av = (a >> (lane * 8)) & 0xFFu;
        const u32 bv = (b >> (lane * 8)) & 0xFFu;
        result |= ((av + bv) & 0xFFu) << (lane * 8);
    }
    return result;
}

inline u32 GeMask8(u32 a, u32 b) {
    u32 result = 0;
    for (u32 lane = 0; lane < 4; ++lane) {
        const u32 av = (a >> (lane * 8)) & 0xFFu;
        const u32 bv = (b >> (lane * 8)) & 0xFFu;
        if (av >= bv) {
            result |= 0xFFu << (lane * 8);
        }
    }
    return result;
}

inline u32 Sel(u32 mask, u32 when_ge, u32 when_lt) {
    return (when_ge & mask) | (when_lt & ~mask);
}

inline u32 ReplicateByte(u32 value) {
    const u32 spread = value | (value << 8);
    return spread | (spread << 16);
}

__attribute__((always_inline)) inline void PlaneFilterGroup(u8* base, u32 stride, u32 threshold_a, u32 threshold_b) {
    u32 r6 = Load32(base + stride + 0x04);
    u32 r5 = Load32(base + stride + 0x08);
    u32 r3 = Load32(base + 3u * stride + 0x04);
    u32 fp = Load32(base + 3u * stride + 0x08);
    u32 r7 = Load32(base + 0x04);
    u32 r4 = Load32(base + 0x08);
    u32 r2 = Load32(base + 2u * stride + 0x04);
    u32 r1 = Load32(base + 2u * stride + 0x08);

    u32 sl = Pkhbt(r6, r3);
    r3 = Pkhtb(r3, r6);
    r6 = Pkhbt(r7, r2);
    r2 = Pkhtb(r2, r7);
    r7 = Pkhtb(fp, r5);
    r5 = Pkhbt(r5, fp);
    fp = Pkhtb(r1, r4);
    r4 = Pkhbt(r4, r1);

    r1 = Uxtb16(r3);
    u32 lr = Uxtb16(r2);
    r1 = lr | (r1 << 8);
    r3 = Uxtb16(Ror8(r3));
    r2 = Uxtb16(Ror8(r2));
    r2 = r2 | (r3 << 8);
    sl = Uxtb16(Ror8(sl));
    r6 = Uxtb16(Ror8(r6));
    r6 = r6 | (sl << 8);
    r3 = Uxtb16(r5);
    sl = Uxtb16(r4);
    r3 = sl | (r3 << 8);
    r5 = Uxtb16(Ror8(r5));
    r4 = Uxtb16(Ror8(r4));
    r4 = r4 | (r5 << 8);
    r7 = Uxtb16(r7);
    fp = Uxtb16(fp);
    r7 = fp | (r7 << 8);

    u32 ip = Uhadd8(r2, r3);
    sl = Uqsub8(r6, r2);
    fp = Uqsub8(r2, r6);
    r6 = Uhadd8(ip, r6);
    sl = Uadd8(sl, fp);
    u32 mask = GeMask8(sl, threshold_b);
    r6 = Sel(mask, r1, r6);

    r5 = Uqsub8(r7, r3);
    fp = Uqsub8(r3, r7);
    lr = 0x01010101u;
    sl = ~r4;
    sl = Uhadd8(sl, r1);
    r7 = Uhadd8(ip, r7);
    sl = Uhadd8(sl, lr);
    r5 = Uadd8(r5, fp);
    sl = Uhadd8(sl, lr);
    lr = 0x20202020u;
    mask = GeMask8(r5, threshold_b);
    r7 = Sel(mask, r4, r7);
    fp = Uqsub8(sl, lr);
    sl = Uqsub8(lr, sl);
    r5 = Uqadd8(ip, fp);
    ip = Uqsub8(ip, fp);
    r5 = Uqsub8(r5, sl);
    ip = Uqadd8(ip, sl);

    sl = Uqsub8(r1, r2);
    fp = Uqsub8(r2, r1);
    lr = Uqsub8(r3, r4);
    sl = Uadd8(sl, fp);
    mask = GeMask8(sl, threshold_b);
    r5 = Sel(mask, r2, r5);
    ip = Sel(mask, r3, ip);
    r6 = Sel(mask, r1, r6);
    r7 = Sel(mask, r4, r7);

    fp = Uqsub8(r4, r3);
    sl = Uqsub8(r2, r3);
    lr = Uadd8(lr, fp);
    mask = GeMask8(lr, threshold_b);
    r5 = Sel(mask, r2, r5);
    ip = Sel(mask, r3, ip);
    r6 = Sel(mask, r1, r6);
    r7 = Sel(mask, r4, r7);

    fp = Uqsub8(r3, r2);
    sl = Uadd8(sl, fp);
    mask = GeMask8(sl, threshold_a);
    r5 = Sel(mask, r2, r5);
    ip = Sel(mask, r3, ip);
    r6 = Sel(mask, r1, r6);
    r7 = Sel(mask, r4, r7);

    const u32 lanes[4] = {r6, r5, ip, r7};
    for (u32 plane = 0; plane < 4; ++plane) {
        const u32 plane_base = plane * stride;
        for (u32 lane = 0; lane < 4; ++lane) {
            base[plane_base + 0x06u + lane] =
                static_cast<u8>((lanes[lane] >> (8u * plane)) & 0xFFu);
        }
    }
}

template <u32 kPlaneStride>
__attribute__((always_inline)) inline void PlaneFilterImpl(PlaneFilterState* state) {
    u8* base = state->data;
    const u32 cols = state->cols;
    u32 rows = state->rows;
    const u32 threshold_a = ReplicateByte(state->threshold_a);
    const u32 threshold_b = ReplicateByte(state->threshold_b);
    u32 counter = cols - 0x20u;

    if (cols == 0x20u) {
        for (;;) {
            PlaneFilterGroup(base + 0x00u, kPlaneStride, threshold_a, threshold_b);
            PlaneFilterGroup(base + 0x08u, kPlaneStride, threshold_a, threshold_b);
            PlaneFilterGroup(base + 0x10u, kPlaneStride, threshold_a, threshold_b);
            base += 4u * kPlaneStride;
            rows -= 4u;
            if (rows == 0u) {
                return;
            }
            counter = cols - 0x20u;
        }
    }

    for (;;) {
        do {
            PlaneFilterGroup(base + 0x00u, kPlaneStride, threshold_a, threshold_b);
            PlaneFilterGroup(base + 0x08u, kPlaneStride, threshold_a, threshold_b);
            PlaneFilterGroup(base + 0x10u, kPlaneStride, threshold_a, threshold_b);
            PlaneFilterGroup(base + 0x18u, kPlaneStride, threshold_a, threshold_b);
            base += 0x20u;
            counter -= 0x20u;
        } while (static_cast<s32>(counter) > 0);

        counter += 0x18u;
        do {
            PlaneFilterGroup(base, kPlaneStride, threshold_a, threshold_b);
            base += 0x08u;
            counter -= 0x08u;
        } while (static_cast<s32>(counter) > 0);

        base += 4u * kPlaneStride - 0x18u;
        rows -= 4u;
        if (rows == 0u) {
            return;
        }
        base -= cols - 0x20u;
        counter = cols - 0x20u;
    }
}

}  // namespace

extern "C" void h18_00160e90_candidate(PlaneFilterState* state) {
    PlaneFilterImpl<0x400u>(state);
}

extern "C" void h18_00164c08_candidate(PlaneFilterState* state) {
    PlaneFilterImpl<0x100u>(state);
}

extern "C" void h18_00168980_candidate(PlaneFilterState* state) {
    PlaneFilterImpl<0x200u>(state);
}
