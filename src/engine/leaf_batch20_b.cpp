#include "types.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    
#if defined(__arm__)
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
#else
    r = _cfg_sqrtf(x);
#endif

    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    
#if defined(__arm__)
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
#else
    r = reinterpret_cast<decltype(r)>(_cfg_get_tls());
#endif

    return r;
}
static inline u32 _cfg_rd8(u32 a) { return *reinterpret_cast<volatile const u8*>(a); }
static inline u32 _cfg_rd8s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s8*>(a))); }
static inline u32 _cfg_rd16(u32 a) { return *reinterpret_cast<volatile const u16*>(a); }
static inline u32 _cfg_rd16s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s16*>(a))); }
static inline u32 _cfg_rd32(u32 a) { return *reinterpret_cast<volatile const u32*>(a); }
static inline void _cfg_wr8(u32 a, u32 v) { *reinterpret_cast<volatile u8*>(a) = static_cast<u8>(v); }
static inline void _cfg_wr16(u32 a, u32 v) { *reinterpret_cast<volatile u16*>(a) = static_cast<u16>(v); }
static inline void _cfg_wr32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
static inline void _cfg_zero_sp(u8* p, u32 n) {
    volatile u32* w = reinterpret_cast<volatile u32*>(p);
    for (u32 i = 0; i < (n >> 2); ++i) w[i] = 0u;
}
static inline u32 _cfg_ror32(u32 v, u32 s) { s &= 31u; return s ? ((v >> s) | (v << (32u - s))) : v; }
static inline u32 _cfg_asr32(u32 v, u32 s) { return static_cast<u32>(static_cast<s32>(v) >> (s & 31u)); }
static inline u32 _cfg_add_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    u32 r = static_cast<u32>(wide);
    N = (r >> 31) != 0; Z = (r == 0); C = (wide >> 32) != 0;
    V = (((~(a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline u32 _cfg_sub_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u32 r = a - b;
    N = (r >> 31) != 0; Z = (r == 0); C = (a >= b);
    V = ((((a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline void _cfg_logic_f(u32 r, bool& N, bool& Z) { N = (r >> 31) != 0; Z = (r == 0); }
static inline u32 _cfg_clz32(u32 v) { return v ? static_cast<u32>(__builtin_clz(v)) : 32u; }
static inline u32 _cfg_rev32(u32 v) { return __builtin_bswap32(v); }
static inline u32 _cfg_rev16(u32 v) { return ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8); }
static inline u32 _cfg_sbfx(u32 v, u32 lsb, u32 w) { return static_cast<u32>((static_cast<s32>(v << (32u - lsb - w))) >> (32u - w)); }
static inline u32 _cfg_uhadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) >> 1u;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 x = (a >> (i * 8u)) & 0xFFu;
        u32 y = (b >> (i * 8u)) & 0xFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        r |= ((s > 255u ? 255u : s) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


// Literal-pool words following each unconditional return are kept in place.
// DECOMP_FUNC(0x002003f8, 24)
extern "C" int camp_func_002003f8() {
    return *reinterpret_cast<uint32_t*>(0x0043db10) != 0 ? 1 : 0;
}
// DECOMP_FUNC(0x00200860, 28)
extern "C" void func_00200860(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);
    *reinterpret_cast<int32_t*>(p + 0x14) = 3;
    *reinterpret_cast<uint16_t*>(p + 0x18) = static_cast<uint16_t>(a0);
}

// DECOMP_FUNC(0x00200b1c, 28)
extern "C" uint8_t* func_00200b1c(int32_t a0) {
    int32_t idx = (a0 >= 0x0e) ? 0 : a0;
    return reinterpret_cast<uint8_t*>(0x00433a70) + idx * 0x30;
}

// DECOMP_FUNC(0x002013d4, 20)
extern "C" void camp_func_002013d4(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e278))[0x25] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00201440, 24)
extern "C" int32_t script_vm_func_00201440() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dcb4);
    return *reinterpret_cast<int16_t*>(p + 0x670);
}

// DECOMP_FUNC(0x00201458, 20)
extern "C" uint32_t script_vm_func_00201458() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e128);
    return *reinterpret_cast<uint32_t*>(p + 0x10);
}

// DECOMP_FUNC(0x0020146c, 20)
extern "C" void script_vm_func_0020146c(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e128);
    *reinterpret_cast<uint32_t*>(p + 0x10) = a0;
}

// DECOMP_FUNC(0x0020194c, 24)
extern "C" int func_0020194c() {
    return *reinterpret_cast<uint32_t*>(0x0043dcf0) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00208a70, 20)
extern "C" int ui_func_00208a70() {
    reinterpret_cast<uint8_t*>(0x0049f91c)[0x2f8] = 0;
    return 0;
}

// DECOMP_FUNC(0x0020ce84, 36)
extern "C" void script_vm_func_0020ce84(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447600);
    *reinterpret_cast<int32_t*>(p + 8) = 0;
    *reinterpret_cast<int32_t*>(p + 4) = 1;
    *reinterpret_cast<uint32_t*>(p + 0x0c) = a0;
    *reinterpret_cast<uint32_t*>(p + 0x10) = a1;
}

// DECOMP_FUNC(0x0020ced4, 44)
extern "C" void script_vm_func_0020ced4(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447a48);
    *reinterpret_cast<uint16_t*>(p + 0x0a) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x0c) = 0;
    *reinterpret_cast<uint16_t*>(p + 6) = static_cast<uint16_t>(a0);
    *reinterpret_cast<uint16_t*>(p + 8) = static_cast<uint16_t>(a1);
    *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
    p[0x14] = 0;
}

// DECOMP_FUNC(0x0020cf00, 36)
extern "C" void script_vm_func_0020cf00(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447a60);
    *reinterpret_cast<uint16_t*>(p + 8) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x0a) = 0;
    *reinterpret_cast<uint16_t*>(p + 4) = static_cast<uint16_t>(a0);
    *reinterpret_cast<uint16_t*>(p + 6) = static_cast<uint16_t>(a1);
}

// DECOMP_FUNC(0x0020e5a4, 24)
extern "C" uint32_t engine_func_0020e5a4(int32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00448c58);
    return *reinterpret_cast<uint32_t*>(p + a0 * 8 + 0x780);
}

// DECOMP_FUNC(0x0020e5bc, 24)
extern "C" int script_vm_func_0020e5bc() {
    (*reinterpret_cast<uint8_t**>(0x0044cda0))[0x0c] = 1;
    return 1;
}

// DECOMP_FUNC(0x0020fdc8, 24)
extern "C" uint32_t script_vm_func_0020fdc8(uint32_t a0) {
    if (a0 < 0x0bu) {
        return reinterpret_cast<const uint8_t*>(0x0040780c)[a0];
    }
    return 0x30;
}

// DECOMP_FUNC(0x002107b4, 16)
extern "C" int32_t func_002107b4() {
    return *reinterpret_cast<const int8_t*>(0x004d4880 + 0x92);
}

// DECOMP_FUNC(0x00210f94, 28)
extern "C" int camp_func_00210f94() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dad0);
    return p[0x125] != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00211688, 28)
extern "C" int camp_func_00211688() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043db10);
    return p[0x15c] != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x0021176c, 32)
extern "C" void func_0021176c(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);
    *reinterpret_cast<int32_t*>(p + 0x14) = 2;
    *reinterpret_cast<uint16_t*>(p + 0x18) = static_cast<uint16_t>(a0);
    p[0x11] = static_cast<uint8_t>(a1);
}

// DECOMP_FUNC(0x002117e8, 60)
extern "C" int func_002117e8(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e190);
    p[0x7c] = 3;
    *reinterpret_cast<uint32_t*>(p + 0x70) = a0;
    *reinterpret_cast<uint32_t*>(p + 0x74) = a0;
    p[0x81] = 0;
    *reinterpret_cast<uint32_t*>(p + 0x64) = 0;
    return 1;
}

// DECOMP_FUNC(0x00211b44, 40)
extern "C" void func_00211b44(const uint32_t* a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<uint32_t*>(p + 0x508) = a0[0];
    *reinterpret_cast<uint32_t*>(p + 0x50c) = a0[1];
    *reinterpret_cast<uint32_t*>(p + 0x510) = a0[2];
}

// DECOMP_FUNC(0x00211b6c, 40)
extern "C" void func_00211b6c(const uint32_t* a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<uint32_t*>(p + 0x514) = a0[0];
    *reinterpret_cast<uint32_t*>(p + 0x518) = a0[1];
    *reinterpret_cast<uint32_t*>(p + 0x51c) = a0[2];
}

// DECOMP_FUNC(0x00215918, 16)
extern "C" int32_t ui_func_00215918() {
    return *reinterpret_cast<const int8_t*>(0x0044de28);
}

// DECOMP_FUNC(0x00215928, 16)
extern "C" int32_t engine_func_00215928() {
    return *reinterpret_cast<const int8_t*>(0x0044de29);
}

// DECOMP_FUNC(0x00215b60, 64)
extern "C" uint32_t func_00215b60(uint32_t a0) {
    uint8_t* base = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    uint32_t* val = reinterpret_cast<uint32_t*>(base + 0x9870);
    uint32_t cur = *val;
    uint32_t res = (cur < a0) ? 0u : (cur - a0);
    *val = res;
    return res;
}

// DECOMP_FUNC(0x00215ba0, 32)
extern "C" int script_vm_func_00215ba0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<uint32_t*>(p + 4) == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00215bc0, 24)
extern "C" int32_t camp_func_00215bc0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<const int8_t*>(p + 0x5c5);
}

// DECOMP_FUNC(0x002168b4, 28)
extern "C" int ui_func_002168b4() {
    return *reinterpret_cast<uint32_t*>(0x0044dc50) == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x0021e668, 24)
extern "C" int script_vm_func_0021e668() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447e70);
    *reinterpret_cast<uint32_t*>(p + 0x6d4) = 0;
    return 0;
}

// DECOMP_FUNC(0x0021f3f8, 24)
extern "C" uint32_t script_vm_func_0021f3f8(uint32_t a0) {
    if (a0 < 0x0bu) {
        return reinterpret_cast<const uint8_t*>(0x00407801)[a0];
    }
    return 0x50;
}

// DECOMP_FUNC(0x00220bf8, 24)
extern "C" int32_t func_00220bf8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<const int8_t*>(p + 0x4c5);
}

// DECOMP_FUNC(0x00220c10, 24)
extern "C" int32_t camp_func_00220c10() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<const int8_t*>(p + 0x55c);
}

// DECOMP_FUNC(0x00220c28, 20)
extern "C" void ui_func_00220c28(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    p[0x55c] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00221678, 72)
extern "C" int func_00221678() {
    uint8_t* p1 = reinterpret_cast<uint8_t*>(0x0044ea80);
    *reinterpret_cast<uint32_t*>(p1 + 0x60) = 0;
    *reinterpret_cast<uint32_t*>(p1 + 0x64) = 0;
    *reinterpret_cast<uint32_t*>(p1 + 0x68) = 0;

    uint8_t* p2 = reinterpret_cast<uint8_t*>(0x0044fd88);
    *reinterpret_cast<uint32_t*>(p2 + 0x10) |= 0x10u;
    *reinterpret_cast<uint32_t*>(p2 + 0x80) |= 0x10u;
    *reinterpret_cast<uint32_t*>(p2 + 0x0c) = 0;
    *reinterpret_cast<uint32_t*>(p2 + 0x7c) = 0;
    return 0;
}

// DECOMP_FUNC(0x00221a60, 24)
extern "C" void func_00221a60(float s0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<float*>(p + 0x520) = s0;
}

// DECOMP_FUNC(0x002227dc, 32)
extern "C" uint32_t camp_func_002227dc() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    return p[0x00024baf];
}

// DECOMP_FUNC(0x00223a18, 28)
extern "C" void func_00223a18(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    *reinterpret_cast<uint32_t*>(p + 0x1f4dc) = a0;
}

// DECOMP_FUNC(0x00223be8, 24)
extern "C" int32_t camp_func_00223be8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<const int8_t*>(p + 0x5c6);
}

// DECOMP_FUNC(0x00223fa0, 36)
extern "C" int func_00223fa0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd68);
    return p[0x956c] == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00225134, 32)
extern "C" int camp_func_00225134(const uint8_t* a0) {
    return *reinterpret_cast<const uint32_t*>(a0 + 0x2180) != 2u ? 1 : 0;
}

// DECOMP_FUNC(0x002253c8, 24)
extern "C" int ui_func_002253c8() {
    return *reinterpret_cast<uint32_t*>(0x00434210) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x002253e0, 28)
extern "C" int32_t camp_func_002253e0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00434210);
    if (p == nullptr) {
        return 0;
    }
    return *reinterpret_cast<const int8_t*>(p + 0x2f5);
}

// DECOMP_FUNC(0x00225704, 76)
extern "C" float func_00225704(float s0, float s1, float s2, float s3, float s4, float s5) {
    float t = s4 / s5;
    float tm1 = t - 1.0f;
    return s0 + (s0 - s2) * (2.0f * t - 3.0f) * (t * t) + (s4 * tm1) * (tm1 * s1 + t * s3);
}

// DECOMP_FUNC(0x00228b14, 28)
extern "C" float func_00228b14(float s0, int32_t a0, int32_t a1) {
    (void)a0;
    union {
        uint32_t u;
        float f;
    } c = {0x3f2aaaabU};
    float scale = (a1 != 0) ? 1.5f : c.f;
    return s0 * scale;
}

// DECOMP_FUNC(0x00229c68, 60)
extern "C" void func_00229c68(const uint8_t* const* a0) {
    const uint8_t* obj = *a0;
    uint32_t idx = *reinterpret_cast<const uint32_t*>(obj + 0x84);
    uint32_t flags = *reinterpret_cast<const uint32_t*>(obj + 0x7c);
    uint8_t* base = *reinterpret_cast<uint8_t**>(0x0043427c);
    base[idx * 0xf1c + 9] = (flags & 1u) ? 0x0a : 0x0b;
}

// DECOMP_FUNC(0x0022a018, 16)
extern "C" uint32_t camp_func_0022a018() {
    return *reinterpret_cast<uint32_t*>(0x0043e2b4);
}

// DECOMP_FUNC(0x0022af18, 24)
extern "C" void ui_func_0022af18(uint32_t a0, uint32_t a1) {
    uint32_t* p = *reinterpret_cast<uint32_t**>(0x00464fac);
    if (p != nullptr) {
        p[0] = a0;
        p[1] = a1;
    }
}

// DECOMP_FUNC(0x0022b130, 20)
extern "C" void engine_func_0022b130(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e128))[0x20] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x0022cb04, 24)
extern "C" uint8_t* unite_func_0022cb04(int32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044ea28);
    return p + a0 * 0x18;
}

// DECOMP_FUNC(0x0022e614, 36)
extern "C" void engine_func_0022e614(uint8_t* a0) {
    float* f = reinterpret_cast<float*>(a0);
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    *reinterpret_cast<int32_t*>(a0 + 0x10) = -1;
}

// DECOMP_FUNC(0x0022e7c4, 24)
extern "C" int32_t func_0022e7c4() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd24);
    return *reinterpret_cast<const int8_t*>(p + 0x74d);
}

// DECOMP_FUNC(0x0023077c, 20)
extern "C" void engine_func_0023077c(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e140))[0x10] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00230f84, 20)
extern "C" void shop_func_00230f84(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e190))[0x32] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00231318, 32)
extern "C" int func_00231318() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<uint32_t*>(p + 0x10) != 1u ? 1 : 0;
}

// DECOMP_FUNC(0x00231b38, 28)
extern "C" void func_00231b38(uint32_t a0, const uint32_t* a1) {
    (void)a0;
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    *reinterpret_cast<uint32_t*>(p + 0x38) = a1[0];
    *reinterpret_cast<uint32_t*>(p + 0x3c) = a1[1];
}

// DECOMP_FUNC(0x00231f44, 20)
extern "C" float func_00231f44() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<float*>(p + 0x18);
}

// DECOMP_FUNC(0x00231f58, 20)
extern "C" uint8_t* func_00231f58() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return p + 0x38;
}

// DECOMP_FUNC(0x00231f6c, 20)
extern "C" uint32_t func_00231f6c() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x0c);
}

// DECOMP_FUNC(0x002327c4, 20)
extern "C" uint32_t func_002327c4() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x10);
}

// DECOMP_FUNC(0x002327d8, 20)
extern "C" uint32_t func_002327d8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x28);
}

// DECOMP_FUNC(0x002327ec, 20)
extern "C" uint8_t* func_002327ec() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447e88);
    return p + 0x1c;
}

// DECOMP_FUNC(0x00232800, 44)
extern "C" void unite_func_00232800(uint8_t* a0, int32_t a1, int32_t a2, int32_t a3) {
    float* f = reinterpret_cast<float*>(a0);
    f[0] = static_cast<float>(a1);
    f[1] = static_cast<float>(a2);
    f[2] = 0.0f;
    f[3] = 0.0f;
    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;
}

// DECOMP_FUNC(0x002333ac, 16)
extern "C" float func_002333ac() {
    return *reinterpret_cast<float*>(0x004d4680 + 0x84);
}

// DECOMP_FUNC(0x002333bc, 24)
extern "C" void unite_func_002333bc(u32 base) {
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x4221e4u);
    *reinterpret_cast<u16*>(base + 0x4u) = static_cast<u16>(0x0u);
}

// DECOMP_FUNC(0x002356d4, 24)
extern "C" u32 shop_func_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x2fu)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00235744, 20)
extern "C" u32 script_vm_func_00235744(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    *reinterpret_cast<u8*>((t0 + 0x33u)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x00235df8, 16)
extern "C" u32 func_00235df8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421960u);
    return a0;
}

// DECOMP_FUNC(0x00237a94, 64)
extern "C" u32 __h18_lift_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94");
extern "C" u32 __h18_lift_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x42000000u;
    r1 = 0x44e6a0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[0];
    r0 = ((r0) & 0xFFFFu);
    s[0] = r0;
    r0 = (r1) + ((r0 << 3u));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00239bec, 16)
extern "C" s32 engine_func_00239bec() {
    return *reinterpret_cast<const s8*>(0x472a40u);
}

// DECOMP_FUNC(0x00239bfc, 84)
extern "C" u32 func_00239bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0xcu);
    *reinterpret_cast<f32*>((a0 + 0x10u)) = f0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u16*>((a0 + 0x4u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((a0 + 0x6u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x2u);
    *reinterpret_cast<u8*>((a0 + 0xau)) = static_cast<u8>(0x2u);
    *reinterpret_cast<u8*>((a0 + 0xbu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x14u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x15u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x16u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x17u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x18u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x19u)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0023cd20, 60)
extern "C" u32 __h18_lift_0023cd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cd20");
extern "C" u32 __h18_lift_0023cd20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x400u);
    s[1] = 0x0u;
    _cfg_wr32((r3 + 0x1dcu), s[0]);
    _cfg_wr32((r0 + 0x69cu), r1);
    _cfg_wr32((r0 + 0x6a4u), r2);
    r12 = 0x0u;
    _cfg_wr32((r3 + 0x298u), s[1]);
    r1 = (r0) + (0x400u);
    _cfg_wr32((r0 + 0x6a0u), r12);
    r0 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) + (0x234u);
    r0 = (r0) | (0x200u);
    _cfg_wr32(r1, r0);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0023d448, 24)
extern "C" u32 func_0023d448(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1c400u);
    u32 t2 = (t1 + 0x22cu);
    return t2;
}

// DECOMP_FUNC(0x0023ec3c, 56)
extern "C" u32 script_vm_func_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x1u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435e48u));
    u32 t2 = (t1 * 0x41c64e6du);
    u32 t3 = (t2 + 0x3000u);
    u32 t4 = (t3 + 0x39u);
    *reinterpret_cast<u32*>(0x435e48u) = static_cast<u32>(t4);
    u32 t5 = (t4 >> 0x10u);
    u32 t6 = (t5 * t0);
    u32 t7 = (t6 >> 0x10u);
    return t7;
}

// DECOMP_FUNC(0x0023f554, 24)
extern "C" u32 battle_func_0023f554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9800u);
    u32 t2 = (t1 + 0x1eu);
    return t2;
}

// DECOMP_FUNC(0x00241ac0, 32)
extern "C" u32 camp_func_00241ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00241b28, 28)
extern "C" u32 camp_func_00241b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x434u)))) : (t0);
    u32 t2 = (t0 == 0x0u) ? ((~(0x0u))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00241b74, 32)
extern "C" u32 __h18_lift_00241b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b74");
extern "C" u32 __h18_lift_00241b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43d9e0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00244f20, 24)
extern "C" u32 camp_func_00244f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464af0u + 0x8u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x464af0u + 0x8u)) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x00245394, 80)
extern "C" u32 __h18_lift_00245394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245394");
extern "C" u32 __h18_lift_00245394(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x4a24u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = 0x0u;
    r12 = (r1) + (0x8u);
    _cfg_wr32((r1 + r0), r3);
    r4 = (r1) + (0x10u);
    r1 = (r1) - (0x18u);
    _cfg_wr32((r12 + r0), r3);
    _cfg_wr32((r4 + r0), r2);
    r2 = _cfg_rd32((r1 + r0));
    r1 = (r0) + (0x4800u);
    r1 = (r1) + (0x214u);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x21cu);
    _cfg_wr32(r1, r2);
    _cfg_wr32(r0, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00246d40, 84)
extern "C" u32 func_00246d40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4ea81cu + 0x110u);
    u32 t1 = (0x4ea81cu + 0x100u);
    f32 f0 = *reinterpret_cast<const f32*>(t0);
    f32 f1 = *reinterpret_cast<const f32*>(t1);
    f32 f2 = (f1 * f0);
    *reinterpret_cast<f32*>(t1) = f2;
    f32 f3 = *reinterpret_cast<const f32*>((t1 + 0x4u));
    f32 f4 = *reinterpret_cast<const f32*>((t0 + 0x4u));
    f32 f5 = (f3 * f4);
    *reinterpret_cast<f32*>((t1 + 0x4u)) = f5;
    f32 f6 = *reinterpret_cast<const f32*>((t1 + 0x8u));
    f32 f7 = *reinterpret_cast<const f32*>((t0 + 0x8u));
    f32 f8 = (f6 * f7);
    *reinterpret_cast<f32*>((t1 + 0x8u)) = f8;
    f32 f9 = *reinterpret_cast<const f32*>((t0 + 0xcu));
    f32 f10 = *reinterpret_cast<const f32*>((t1 + 0xcu));
    f32 f11 = (f10 * f9);
    *reinterpret_cast<f32*>((t1 + 0xcu)) = f11;
    return t1;
}

// DECOMP_FUNC(0x00248728, 28)
extern "C" u32 script_vm_func_00248728(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x7du)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002497d0, 84)
extern "C" u32 ui_func_002497d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4ea81cu + 0x110u);
    u32 t1 = (0x4ea81cu + 0x100u);
    f32 f0 = *reinterpret_cast<const f32*>(t0);
    f32 f1 = *reinterpret_cast<const f32*>(t1);
    f32 f2 = (f1 + f0);
    *reinterpret_cast<f32*>(t1) = f2;
    f32 f3 = *reinterpret_cast<const f32*>((t1 + 0x4u));
    f32 f4 = *reinterpret_cast<const f32*>((t0 + 0x4u));
    f32 f5 = (f3 + f4);
    *reinterpret_cast<f32*>((t1 + 0x4u)) = f5;
    f32 f6 = *reinterpret_cast<const f32*>((t1 + 0x8u));
    f32 f7 = *reinterpret_cast<const f32*>((t0 + 0x8u));
    f32 f8 = (f6 + f7);
    *reinterpret_cast<f32*>((t1 + 0x8u)) = f8;
    f32 f9 = *reinterpret_cast<const f32*>((t0 + 0xcu));
    f32 f10 = *reinterpret_cast<const f32*>((t1 + 0xcu));
    f32 f11 = (f10 + f9);
    *reinterpret_cast<f32*>((t1 + 0xcu)) = f11;
    return t1;
}

// DECOMP_FUNC(0x0024abfc, 20)
extern "C" u32 camp_func_0024abfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    u32 t1 = (t0 + 0xa0u);
    return t1;
}

// DECOMP_FUNC(0x0024ae60, 28)
extern "C" u32 __h18_lift_0024ae60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024ae60");
extern "C" u32 __h18_lift_0024ae60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44ea58u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r0 = _cfg_rd32((r1 + 0x4u));
    if (Z) { r0 = _cfg_rd32((r0 + 0x84u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x80u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ae7c, 20)
extern "C" u32 func_0024ae7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xedcu)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0024ae90, 20)
extern "C" u32 func_0024ae90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xe8cu)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0024b990, 64)
extern "C" u32 __h18_lift_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990");
extern "C" u32 __h18_lift_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4d9748u; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = (r2 << 2u);
    r12 = (r12 << 1u);
    r1 = (r4) | ((r1 >> 30u));
    r12 = (r12) | ((r3 >> 31u));
    r1 = (r1) ^ (r12);
    _cfg_wr32(r0, r1);
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024bd24, 40)
extern "C" u32 engine_func_0024bd24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x1u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea28u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + (t0 << 0x3u))));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (0x0u);
    return t3;
}

// DECOMP_FUNC(0x0024c5dc, 16)
extern "C" u32 engine_func_0024c5dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4d96f0u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x0024df00, 16)
extern "C" void battle_func_0024df00(u32 val) {
    *reinterpret_cast<u32*>(0x433d10u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0024df94, 16)
extern "C" u32 ui_func_0024df94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x409ab8u + a0)));
    return t0;
}

// DECOMP_FUNC(0x0024f1f8, 24)
extern "C" u32 func_0024f1f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0xcu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002526bc, 64)
extern "C" u32 __h18_lift_002526bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002526bc");
extern "C" u32 __h18_lift_002526bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    r0 = _b + 4u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00254228, 32)
extern "C" u32 __h18_lift_00254228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00254228");
extern "C" u32 __h18_lift_00254228(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x43da28u;
    r12 = _cfg_rd32((r12 + 0x4u));
    _cfg_wr32((r12 + 0x550u), r0);
    _cfg_wr8((r12 + 0x554u), r1);
    _cfg_wr8((r12 + 0x555u), r2);
    _cfg_wr8((r12 + 0x556u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00254248, 80)
extern "C" u32 script_vm_func_00254248(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0x6u)));
    u32 t2 = (static_cast<s32>(t0) < static_cast<s32>(0x3e7u)) ? (0x0u) : (0x1u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0x8u)));
    u32 t4 = (static_cast<s32>(t1) < static_cast<s32>(0x3e7u)) ? (0x0u) : (t2);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0xau)));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0xcu)));
    u32 t7 = (static_cast<s32>(t3) < static_cast<s32>(0x3e7u)) ? (0x0u) : (t4);
    u32 t8 = (static_cast<s32>(t5) < static_cast<s32>(0x3e7u)) ? (0x0u) : (t7);
    u32 t9 = (static_cast<s32>(t6) < static_cast<s32>(0x3e7u)) ? (0x0u) : (t8);
    return t9;
}

// DECOMP_FUNC(0x002544e4, 24)
extern "C" u32 camp_func_002544e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f400u);
    u32 t2 = (t1 + 0xe4u);
    return t2;
}

// DECOMP_FUNC(0x002544fc, 24)
extern "C" u32 ui_func_002544fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44de98u + 0x20u)));
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xd8u)));
    return t2;
}

// DECOMP_FUNC(0x00254514, 24)
extern "C" u32 ui_func_00254514(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44de98u + 0x20u)));
    u32 t1 = (t0 + (a0 << 0x2u));
    *reinterpret_cast<u32*>((t1 + 0xd8u)) = static_cast<u32>(a1);
    return t1;
}

// DECOMP_FUNC(0x00254674, 80)
extern "C" u32 __h18_lift_00254674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00254674");
extern "C" u32 __h18_lift_00254674(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4937a0u;
    r12 = 0x1u;
    r3 = (~(0x0u));
    _cfg_wr8(r2, r12);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((r2 + 0xcu), r12);
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r2 + 0x10u), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r2 + 0x14u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r2 + 0x18u), r12);
    r12 = _cfg_rd32((r1 + 0x10u));
    _cfg_wr32((r2 + 0x1cu), r12);
    r1 = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r2 + 0x20u), r1);
    r2 = (r2) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002547a8, 36)
extern "C" u32 func_002547a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (a1 + (a1 << 0x2u));
    u32 t3 = (0x478000u + (t1 << 0x3u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x13cu)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + (t2 << 0x2u))));
    return t5;
}
