#include "engine/leaf_matching.h"
#include <cstdint>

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

extern "C" u32 __h18_call_002355b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002355b8"); // 0x002355b8
extern "C" u32 __h18_call_0023a484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a484"); // 0x0023a484
extern "C" u32 __h18_call_0023a518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a518"); // 0x0023a518
extern "C" u32 __h18_call_0023a558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a558"); // 0x0023a558
extern "C" u32 __h18_call_0024c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024c74c"); // 0x0024c74c
extern "C" u32 __h18_call_0024c7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024c7c0"); // 0x0024c7c0
extern "C" u32 __h18_call_00250620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250620"); // 0x00250620
extern "C" u32 __h18_call_0037b958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b958"); // 0x0037b958
extern "C" u32 __h18_call_003ad8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ad8cc"); // 0x003ad8cc
extern "C" u32 __h18_call_003b2410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b2410"); // 0x003b2410
extern "C" u32 __h18_call_003c2b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2b10"); // 0x003c2b10
extern "C" u32 __h18_call_003f6b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6b50"); // 0x003f6b50



extern "C" {

// DECOMP_FUNC(0x0011b838, 24)
void engine_func_0011b838(u8* p) {
    *reinterpret_cast<volatile u32*>(p + 0x00) = 0;
    *reinterpret_cast<volatile u32*>(p + 0x04) = 0;
    *reinterpret_cast<volatile u16*>(p + 0x48) = 0;
    *reinterpret_cast<volatile u16*>(p + 0x4A) = 0;
}

// DECOMP_FUNC(0x00121ec4, 20)
void engine_func_00121ec4(u8* p) {
    *reinterpret_cast<volatile u32*>(p + 0x00) = 0;
    *reinterpret_cast<volatile u8*>(p + 0x04) = 1;
}

// DECOMP_FUNC(0x00130dcc, 12)
void engine_func_00130dcc(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x3C) = v + 8;
}

// DECOMP_FUNC(0x00130dd8, 12)
void engine_func_00130dd8(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x38) = v + 8;
}

// DECOMP_FUNC(0x001311a0, 12)
u32 engine_func_001311a0(void* self, u32 idx) {
    (void)self;
    return (idx * 3u) << 5;
}

// DECOMP_FUNC(0x00132fb8, 12)
void battle_func_00132fb8(u32* p) {
    *p = 1;
}

// DECOMP_FUNC(0x0015e7c0, 16)
u32 engine_func_0015e7c0(void** p) {
    void* v = p[1];
    if (v != nullptr) {
        v = reinterpret_cast<void*>(1);
    }
    return static_cast<u32>(reinterpret_cast<uintptr_t>(v));
}

// DECOMP_FUNC(0x0019de0c, 12)
u32 ui_func_0019de0c(u32** p) {
    return **(p - 1);
}

// DECOMP_FUNC(0x0022b3cc, 12)
u32 engine_func_0022b3cc(u8* p, u32 idx) {
    return *reinterpret_cast<u32*>(p + (idx << 2) + 0x530);
}

// DECOMP_FUNC(0x002347ac, 12)
u32 engine_func_002347ac(u32** p) {
    return (*p)[10];
}

// DECOMP_FUNC(0x0023abc0, 20)
void engine_func_0023abc0(volatile u32* src, u32* dst1, u32* dst2) {
    *dst1 = src[2];
    *dst2 = src[3];
}

// DECOMP_FUNC(0x0025503c, 20)
void engine_func_0025503c(volatile u16* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

// The original bodies of the next six ledger-defined leaf functions each
// consist of the single ARM return instruction `bx lr`.

// DECOMP_FUNC(0x001b0fdc, 4)
void func_001b0fdc() {}

// DECOMP_FUNC(0x001d2054, 4)
void func_001d2054() {}

// DECOMP_FUNC(0x001f66f8, 4)
void func_001f66f8() {}

// DECOMP_FUNC(0x00207304, 4)
void func_00207304() {}

// DECOMP_FUNC(0x00207308, 4)
void func_00207308() {}

// DECOMP_FUNC(0x002197d4, 4)
void func_002197d4() {}

// DECOMP_FUNC(0x001f66fc, 8)
void func_001f66fc(u8* p, u32 value) {
    *reinterpret_cast<u32*>(p + 0x10) = value;
}

// DECOMP_FUNC(0x001f68a8, 8)
void func_001f68a8(u8* p, f32 value) {
    *reinterpret_cast<f32*>(p + 0x14) = value;
}

// DECOMP_FUNC(0x002072fc, 8)
u32 func_002072fc(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xBC);
}

// DECOMP_FUNC(0x00219770, 8)
void func_00219770(u8* p, u32 value) {
    *reinterpret_cast<u32*>(p + 0x24) = value;
}

// DECOMP_FUNC(0x00219778, 8)
void func_00219778(u8* p, f32 value) {
    *reinterpret_cast<f32*>(p + 0x20) = value;
}

// DECOMP_FUNC(0x0021a278, 8)
void func_0021a278(u8* p, u32 value) {
    *reinterpret_cast<u32*>(p + 0x04) = value;
}

// DECOMP_FUNC(0x0035d1f4, 8)
u32 func_0035d1f4() {
    return 8;
}

// DECOMP_FUNC(0x0035d268, 8)
u32 func_0035d268() {
    return 5;
}

// DECOMP_FUNC(0x0035d718, 8)
u32 func_0035d718() {
    return 4;
}

// DECOMP_FUNC(0x003686e8, 8)
u8* func_003686e8(u8* p) {
    return p + 0x3C;
}

// DECOMP_FUNC(0x003686f0, 8)
u8* func_003686f0(u8* p) {
    return p + 0x5C;
}

// DECOMP_FUNC(0x003686f8, 8)
u8* func_003686f8(u8* p) {
    return p + 0x4C;
}

// DECOMP_FUNC(0x00368700, 8)
u8* func_00368700(u8* p) {
    return p + 0x1C;
}

// DECOMP_FUNC(0x00368708, 8)
u8* func_00368708(u8* p) {
    return p + 0x2C;
}


// DECOMP_FUNC(0x0025721c, 16)
void engine_func_0025721c(u8* p) {
    *reinterpret_cast<u32*>(p + 0x1c) += 1;
}

// DECOMP_FUNC(0x00263194, 16)
void camp_func_00263194(u8* p, u32 mask) {
    u16 val = *reinterpret_cast<u16*>(p + 0x44);
    *reinterpret_cast<u16*>(p + 0x44) = val & ~mask;
}

// DECOMP_FUNC(0x00269758, 16)
void engine_func_00269758(u32* p) {
    *p += 1;
}

// DECOMP_FUNC(0x00269e28, 12)
void camp_func_00269e28(u8* p) {
    *reinterpret_cast<u32*>(p + 0x178) = 0;
}

// DECOMP_FUNC(0x002a308c, 12)
u32 engine_func_002a308c(u8* p) {
    return *reinterpret_cast<u8*>(p + 0x10) & 1;
}

// DECOMP_FUNC(0x002b2808, 12)
void script_vm_func_002b2808(volatile u16* p, u16 v1, u16 v2) {
    p[12] = v1;
    p[13] = v2;
}

// DECOMP_FUNC(0x002bac28, 12)
void engine_func_002bac28(u32* p) {
    *p = 0;
}

// DECOMP_FUNC(0x002bef70, 12)
s32 shop_func_002bef70(u8* p) {
    return *reinterpret_cast<s32*>(p + 0x10) >> 12;
}

// DECOMP_FUNC(0x002bef7c, 12)
s32 ui_func_002bef7c(u8* p) {
    return *reinterpret_cast<s32*>(p + 0x0C) >> 12;
}

// DECOMP_FUNC(0x002c7bb8, 8)
u32 func_002c7bb8(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xbc);
}

// DECOMP_FUNC(0x002caeec, 4)
void func_002caeec() {
}

// DECOMP_FUNC(0x002cd95c, 8)
u32 func_002cd95c(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x2c);
}

// DECOMP_FUNC(0x002d12c8, 4)
void func_002d12c8() {
}

// DECOMP_FUNC(0x002d17f4, 8)
void func_002d17f4(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x24) = v;
}

// DECOMP_FUNC(0x002d17fc, 8)
void func_002d17fc(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x20) = v;
}

// DECOMP_FUNC(0x002d7adc, 8)
u32 func_002d7adc() {
    return 1;
}

// DECOMP_FUNC(0x002d8d44, 8)
u32 func_002d8d44() {
    return 1;
}

// DECOMP_FUNC(0x002de938, 8)
void func_002de938(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x30) = v;
}

// DECOMP_FUNC(0x002df460, 8)
void func_002df460(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x30) = v;
}

// DECOMP_FUNC(0x002e006c, 12)
void engine_func_002e006c(u8* p) {
    *p = 0;
}

// DECOMP_FUNC(0x002e3eec, 8)
u32 func_002e3eec() {
    return 1;
}

// DECOMP_FUNC(0x002e3ef4, 8)
u32 func_002e3ef4() {
    return 1;
}

// DECOMP_FUNC(0x002e40fc, 8)
u32 func_002e40fc() {
    return 1;
}

// DECOMP_FUNC(0x002e4b0c, 4)
void func_002e4b0c() {
}

// DECOMP_FUNC(0x002e6efc, 4)
void func_002e6efc() {
}

// DECOMP_FUNC(0x002e80f0, 8)
void func_002e80f0(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x30) = v;
}

// DECOMP_FUNC(0x002f0634, 8)
u32 func_002f0634() {
    return 1;
}

// DECOMP_FUNC(0x002f2a24, 4)
void func_002f2a24() {
}

// DECOMP_FUNC(0x002f88e8, 8)
void func_002f88e8(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 4) = v;
}

// DECOMP_FUNC(0x002f9edc, 8)
u32 func_002f9edc(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xbc);
}

// DECOMP_FUNC(0x002f9f44, 8)
void func_002f9f44(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x24) = v;
}

// DECOMP_FUNC(0x002f9f4c, 8)
void func_002f9f4c(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x20) = v;
}

// DECOMP_FUNC(0x002ffdbc, 8)
u32 func_002ffdbc() {
    return 1;
}

// DECOMP_FUNC(0x00304144, 8)
void func_00304144(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x24) = v;
}

// DECOMP_FUNC(0x0030414c, 8)
void func_0030414c(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x20) = v;
}

// DECOMP_FUNC(0x0031284c, 8)
u32 func_0031284c() {
    return 1;
}

// DECOMP_FUNC(0x00312c24, 8)
u32 func_00312c24() {
    return 1;
}

// DECOMP_FUNC(0x00318a0c, 8)
u32 func_00318a0c() {
    return 1;
}

// DECOMP_FUNC(0x00318df8, 12)
u32 ui_func_00318df8(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p + 0x30) + 4);
}

// DECOMP_FUNC(0x0031ccf8, 8)
u32 func_0031ccf8() {
    return 1;
}

// DECOMP_FUNC(0x0031f574, 8)
u32 func_0031f574() {
    return 1;
}

// DECOMP_FUNC(0x0032356c, 8)
u32 func_0032356c() {
    return 1;
}

// DECOMP_FUNC(0x0032aed8, 4)
void func_0032aed8() {
}

// DECOMP_FUNC(0x0032aedc, 4)
void func_0032aedc() {
}

// DECOMP_FUNC(0x0032aee0, 8)
u32 func_0032aee0() {
    return 0;
}

// DECOMP_FUNC(0x0032aee8, 4)
void func_0032aee8() {
}

// DECOMP_FUNC(0x0032aeec, 4)
void func_0032aeec() {
}

// DECOMP_FUNC(0x0032aef0, 8)
u32 func_0032aef0() {
    return 1;
}

// DECOMP_FUNC(0x0032aef8, 8)
u32 func_0032aef8() {
    return 0;
}

// DECOMP_FUNC(0x0034242c, 8)
u32 func_0034242c() {
    return 0;
}

// DECOMP_FUNC(0x00342434, 8)
u32 func_00342434() {
    return 1;
}

// DECOMP_FUNC(0x00348aac, 4)
void func_00348aac() {
}

// DECOMP_FUNC(0x00348ad8, 8)
u32 func_00348ad8() {
    return 0;
}

// DECOMP_FUNC(0x0034b3bc, 4)
void func_0034b3bc() {
}

// DECOMP_FUNC(0x0034dd98, 8)
u32 func_0034dd98() {
    return 0x6d;
}

// DECOMP_FUNC(0x0034df94, 4)
void func_0034df94() {
}

// DECOMP_FUNC(0x00351dc8, 8)
u32 func_00351dc8() {
    return 2;
}

// DECOMP_FUNC(0x003558d4, 4)
void func_003558d4() {
}

// DECOMP_FUNC(0x00355f10, 4)
void func_00355f10() {
}

// DECOMP_FUNC(0x0035ae40, 4)
void func_0035ae40() {
}

// DECOMP_FUNC(0x003632c0, 4)
void func_003632c0() {
}

// DECOMP_FUNC(0x00365594, 4)
void func_00365594() {
}

// DECOMP_FUNC(0x003661bc, 4)
void func_003661bc() {
}

// DECOMP_FUNC(0x00367738, 4)
void func_00367738() {
}

// DECOMP_FUNC(0x00367fb4, 4)
void func_00367fb4() {
}

// DECOMP_FUNC(0x0036830c, 4)
void func_0036830c() {
}

// DECOMP_FUNC(0x003683b8, 4)
void func_003683b8() {
}

// DECOMP_FUNC(0x003684dc, 4)
void func_003684dc() {
}

// DECOMP_FUNC(0x00368528, 4)
void func_00368528() {
}

// DECOMP_FUNC(0x0036852c, 4)
void func_0036852c() {
}

// DECOMP_FUNC(0x00368530, 4)
void func_00368530() {
}

// DECOMP_FUNC(0x00368534, 4)
void func_00368534() {
}

// DECOMP_FUNC(0x00368538, 4)
void func_00368538() {
}

// DECOMP_FUNC(0x0036853c, 4)
void func_0036853c() {
}

// DECOMP_FUNC(0x003685d0, 4)
void func_003685d0() {
}

// DECOMP_FUNC(0x003685d4, 4)
void func_003685d4() {
}

// DECOMP_FUNC(0x003685d8, 4)
void func_003685d8() {
}

// DECOMP_FUNC(0x003685dc, 4)
void func_003685dc() {
}

// DECOMP_FUNC(0x003685e0, 4)
void func_003685e0() {
}

// DECOMP_FUNC(0x00369a74, 8)
u32 func_00369a74(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x0036a310, 4)
void func_0036a310() {
}

// DECOMP_FUNC(0x0036a9a8, 8)
u32 func_0036a9a8(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x0036acd0, 8)
u32 func_0036acd0(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x0036b3a4, 8)
u32 func_0036b3a4(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x0036ce44, 8)
u32 func_0036ce44(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x0036d07c, 4)
void func_0036d07c() {
}

// DECOMP_FUNC(0x0036d970, 4)
void func_0036d970() {
}

// DECOMP_FUNC(0x0036e0c4, 8)
u32 func_0036e0c4(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x0036e2f8, 4)
void func_0036e2f8() {
}

// DECOMP_FUNC(0x0036e2fc, 4)
void func_0036e2fc() {
}

// DECOMP_FUNC(0x0036e300, 4)
void func_0036e300() {
}

// DECOMP_FUNC(0x0036e304, 4)
void func_0036e304() {
}

// DECOMP_FUNC(0x0036e308, 4)
void func_0036e308() {
}

// DECOMP_FUNC(0x0036f378, 8)
u32 func_0036f378() {
    return 0;
}

// DECOMP_FUNC(0x0036fa3c, 4)
void func_0036fa3c() {
}

// DECOMP_FUNC(0x0036fb40, 4)
void func_0036fb40() {
}

// DECOMP_FUNC(0x0036fe14, 4)
void func_0036fe14() {
}

// DECOMP_FUNC(0x003700c4, 4)
void func_003700c4() {
}

// DECOMP_FUNC(0x0037627c, 4)
void func_0037627c() {
}

// DECOMP_FUNC(0x00377004, 4)
void func_00377004() {
}

// DECOMP_FUNC(0x0037730c, 4)
void func_0037730c() {
}

// DECOMP_FUNC(0x00379bc8, 4)
void func_00379bc8() {
}

// DECOMP_FUNC(0x00379da0, 4)
void func_00379da0() {
}

// DECOMP_FUNC(0x0037a24c, 8)
u8* func_0037a24c(u8* p) {
    return p + 0xf4;
}

// DECOMP_FUNC(0x0037af80, 8)
u8* func_0037af80(u8* p) {
    return p + 0xf4;
}

// DECOMP_FUNC(0x0037b400, 4)
void func_0037b400() {
}

// DECOMP_FUNC(0x0037b404, 4)
void func_0037b404() {
}

// DECOMP_FUNC(0x0037b408, 4)
void func_0037b408() {
}

// DECOMP_FUNC(0x0037b9e8, 4)
void func_0037b9e8() {
}

// DECOMP_FUNC(0x0037b9ec, 4)
void func_0037b9ec() {
}

// DECOMP_FUNC(0x0037c48c, 4)
void func_0037c48c() {
}

// DECOMP_FUNC(0x0037d858, 8)
void func_0037d858(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x98) = v;
}

// DECOMP_FUNC(0x0037d8f4, 8)
void func_0037d8f4(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x54) = v;
}

// DECOMP_FUNC(0x0037d8fc, 8)
void func_0037d8fc(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x58) = v;
}

// DECOMP_FUNC(0x0037d904, 8)
void func_0037d904(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x18) = v;
}

// DECOMP_FUNC(0x0037da68, 8)
void func_0037da68(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x14) = v;
}

// DECOMP_FUNC(0x0037df44, 8)
void func_0037df44(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0x10) = v;
}

// DECOMP_FUNC(0x0037e010, 8)
void func_0037e010(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 0xc) = v;
}

// DECOMP_FUNC(0x0037e164, 8)
void func_0037e164(u8* p, f32 v) {
    *reinterpret_cast<f32*>(p + 8) = v;
}

// DECOMP_FUNC(0x0037f80c, 4)
void func_0037f80c() {
}

// DECOMP_FUNC(0x00380878, 4)
void func_00380878() {
}

// DECOMP_FUNC(0x0038087c, 8)
u8* func_0038087c(u8* p) {
    return p + 0xf4;
}

// DECOMP_FUNC(0x00380c54, 4)
void func_00380c54() {
}

// DECOMP_FUNC(0x00380c58, 4)
void func_00380c58() {
}

// DECOMP_FUNC(0x00380c5c, 4)
void func_00380c5c() {
}

// DECOMP_FUNC(0x00380c60, 4)
void func_00380c60() {
}

// DECOMP_FUNC(0x00380c64, 4)
void func_00380c64() {
}

// DECOMP_FUNC(0x00380c68, 4)
void func_00380c68() {
}

// DECOMP_FUNC(0x00380c6c, 4)
void func_00380c6c() {
}

// DECOMP_FUNC(0x0038f1c8, 4)
void func_0038f1c8() {
}

// DECOMP_FUNC(0x0038f1cc, 4)
void func_0038f1cc() {
}

// DECOMP_FUNC(0x00392ac8, 4)
void func_00392ac8() {
}

// DECOMP_FUNC(0x003954c8, 4)
void func_003954c8() {
}

// DECOMP_FUNC(0x003957f8, 4)
void func_003957f8() {
}

// DECOMP_FUNC(0x003957fc, 4)
void func_003957fc() {
}

// DECOMP_FUNC(0x00396088, 4)
void func_00396088() {
}

// DECOMP_FUNC(0x0039608c, 4)
void func_0039608c() {
}

// DECOMP_FUNC(0x0039648c, 4)
void func_0039648c() {
}

// DECOMP_FUNC(0x00398b58, 4)
void func_00398b58() {
}

// DECOMP_FUNC(0x00399168, 4)
void func_00399168() {
}

// DECOMP_FUNC(0x003aa72c, 4)
void func_003aa72c() {
}

// DECOMP_FUNC(0x003b3560, 4)
void func_003b3560() {
}

// DECOMP_FUNC(0x003bb808, 12)
void engine_func_003bb808(u8* p) {
    *reinterpret_cast<u32*>(p + 0x52c) = 0;
}

// DECOMP_FUNC(0x003decd0, 12)
u32 engine_func_003decd0(u8* p) {
    return *reinterpret_cast<u16*>(*reinterpret_cast<u8**>(p + 0x10) + 0x0c);
}

// DECOMP_FUNC(0x003df868, 12)
u32 script_vm_func_003df868(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p) + 0x28);
}

// DECOMP_FUNC(0x003e1340, 8)
u8* func_003e1340(u8* p) {
    return p + 0x8c;
}

// DECOMP_FUNC(0x003e1348, 8)
u8* func_003e1348(u8* p) {
    return p + 0x4c;
}

// DECOMP_FUNC(0x003e1350, 8)
u8* func_003e1350(u8* p) {
    return p + 0xbc;
}

// DECOMP_FUNC(0x003e1370, 8)
u8* func_003e1370(u8* p) {
    return p + 0x2c;
}

// DECOMP_FUNC(0x003e1378, 8)
u8* func_003e1378(u8* p) {
    return p + 8;
}

// DECOMP_FUNC(0x003e3948, 8)
u32 func_003e3948(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x003e395c, 8)
u32 func_003e395c() {
    return 2;
}

// DECOMP_FUNC(0x003e4170, 8)
u32 func_003e4170(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x003e4184, 8)
u32 func_003e4184() {
    return 0;
}

// DECOMP_FUNC(0x003e4708, 8)
u32 func_003e4708(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x003e4710, 8)
u32 func_003e4710() {
    return 1;
}

// DECOMP_FUNC(0x003e518c, 8)
u32 func_003e518c(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc);
}

// DECOMP_FUNC(0x003e51a0, 8)
u32 func_003e51a0() {
    return 1;
}

// DECOMP_FUNC(0x003e51b4, 8)
u32 func_003e51b4(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x003e51bc, 8)
u32 func_003e51bc() {
    return 2;
}

// DECOMP_FUNC(0x003e5ed4, 8)
u32 func_003e5ed4(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x003e5edc, 8)
u32 func_003e5edc() {
    return 0;
}

// DECOMP_FUNC(0x003e6350, 8)
u32 func_003e6350() {
    return 1;
}

// DECOMP_FUNC(0x003e6358, 8)
u32 func_003e6358() {
    return 1;
}

// DECOMP_FUNC(0x003e6360, 8)
u32 func_003e6360(u8* p) {
    return *reinterpret_cast<u32*>(p + 0x44);
}

// DECOMP_FUNC(0x003e6e60, 8)
u32 func_003e6e60() {
    return 0;
}

// DECOMP_FUNC(0x003e89c8, 8)
u32 func_003e89c8() {
    return 1;
}

// DECOMP_FUNC(0x003e89d0, 8)
u32 func_003e89d0() {
    return 1;
}

// DECOMP_FUNC(0x003ead60, 8)
u32 func_003ead60() {
    return 0;
}

// DECOMP_FUNC(0x003ead68, 8)
u32 func_003ead68() {
    return 1;
}

// DECOMP_FUNC(0x001c34e0, 8)
u64 func_001c34e0(u8* p) {
    return *reinterpret_cast<u64*>(p + 0x10);
}

// DECOMP_FUNC(0x00211edc, 8)
u64 func_00211edc(u8* p) {
    return *reinterpret_cast<u64*>(p + 0x18);
}

// DECOMP_FUNC(0x0023a350, 8)
void engine_func_0023a350() {
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

}

// DECOMP_FUNC(0x0036a29c, 8)
void func_0036a29c() {
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

}

// DECOMP_FUNC(0x0037d90c, 8)
void func_0037d90c(u8* p, u8 v) {
    *reinterpret_cast<u8*>(p + 0x4d) = v;
}

// DECOMP_FUNC(0x0037d914, 8)
void func_0037d914(u8* p, u8 v) {
    *reinterpret_cast<u8*>(p + 0x88) = v;
}

// DECOMP_FUNC(0x0037dad0, 8)
void func_0037dad0(u8* p, u8 v) {
    *reinterpret_cast<u8*>(p + 0x85) = v;
}

// DECOMP_FUNC(0x00381464, 8)
void func_00381464() {
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

}

// DECOMP_FUNC(0x003ad7fc, 8)
s32 func_003ad7fc(u8* p) {
    return *reinterpret_cast<s8*>(p + 0x10);
}

// DECOMP_FUNC(0x0011cbf4, 12)
void func_0011cbf4(u8* p) {
    *reinterpret_cast<s32*>(p + 0x18) = -1;
}

// DECOMP_FUNC(0x0014bef8, 12)
void func_0014bef8(u8* p) {
    *reinterpret_cast<u8*>(p + 0x85) = 1;
}

// DECOMP_FUNC(0x0014dbc4, 12)
void func_0014dbc4(u8* p) {
    *reinterpret_cast<s32*>(p + 0x1c) = -1;
}

// DECOMP_FUNC(0x001b1a7c, 12)
void func_001b1a7c(u8* p) {
    *reinterpret_cast<u32*>(p + 0x1c) = 0;
}

// DECOMP_FUNC(0x00207c00, 12)
void func_00207c00(u8* p) {
    *reinterpret_cast<u32*>(p + 0x2c) = 0;
}

// DECOMP_FUNC(0x002abde8, 12)
void func_002abde8(u8* p) {
    *reinterpret_cast<u32*>(p + 8) = 0;
}

// DECOMP_FUNC(0x002aecd8, 12)
void func_002aecd8(u8* p) {
    *reinterpret_cast<u8*>(p + 0x12) = 0;
}

// DECOMP_FUNC(0x002b5058, 12)
void func_002b5058(u8* p) {
    *reinterpret_cast<s32*>(p + 0x1c) = -1;
}

// DECOMP_FUNC(0x002e8124, 12)
void func_002e8124(u8* p) {
    *reinterpret_cast<u32*>(p + 0x2c) = 0;
}

// DECOMP_FUNC(0x00368860, 12)
void func_00368860(u8* p) {
    *reinterpret_cast<u32*>(p + 8) = 0;
}

// DECOMP_FUNC(0x0036fb34, 12)
void func_0036fb34(u8* p) {
    *reinterpret_cast<u32*>(p + 0x0c) = 0;
}

// DECOMP_FUNC(0x0036ff08, 12)
void func_0036ff08(u8* p) {
    *reinterpret_cast<u32*>(p + 0x1c) = 0;
}

// DECOMP_FUNC(0x00379afc, 12)
void func_00379afc(u8* p) {
    *reinterpret_cast<u32*>(p + 4) = 0;
}

// DECOMP_FUNC(0x00379b08, 12)
void func_00379b08(u8* p) {
    *reinterpret_cast<u32*>(p + 0x14) = 0;
}

// DECOMP_FUNC(0x00379c08, 12)
void func_00379c08(u8* p) {
    *reinterpret_cast<u32*>(p + 0x18) = 0;
}

// DECOMP_FUNC(0x00379ed4, 12)
void func_00379ed4(u8* p) {
    *reinterpret_cast<u32*>(p + 4) = 0;
}

// DECOMP_FUNC(0x0038c2a0, 12)
void func_0038c2a0(u8* p) {
    *reinterpret_cast<u32*>(p + 0xb0) = 0;
}

// DECOMP_FUNC(0x0014d040, 12)
u8* func_0014d040(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 4);
}

// DECOMP_FUNC(0x0014d26c, 12)
u8* func_0014d26c(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x34);
}

// DECOMP_FUNC(0x0014d278, 12)
u8* func_0014d278(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x3c);
}

// DECOMP_FUNC(0x0014d284, 12)
u8* func_0014d284(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x2c);
}

// DECOMP_FUNC(0x0014d4c0, 12)
u8* func_0014d4c0(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 4);
}

// DECOMP_FUNC(0x00152170, 12)
u8* func_00152170(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x10);
}

// DECOMP_FUNC(0x001521a4, 12)
u8* func_001521a4(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x10);
}

// DECOMP_FUNC(0x001557b0, 12)
u8* func_001557b0(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x0c);
}

// DECOMP_FUNC(0x003e6374, 12)
u8* func_003e6374(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 4);
}

// DECOMP_FUNC(0x003e6a80, 12)
u8* func_003e6a80(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x1c);
}

// DECOMP_FUNC(0x003e6b74, 12)
u8* func_003e6b74(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x10);
}

// DECOMP_FUNC(0x003e84b8, 12)
u8* func_003e84b8(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x0c);
}

// DECOMP_FUNC(0x003e8840, 12)
u8* func_003e8840(u8* p) {
    return p + *reinterpret_cast<u32*>(p + 0x0c);
}

// DECOMP_FUNC(0x001e18d0, 12)
u32 func_001e18d0(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p + 0x24) + 0xb8);
}

// DECOMP_FUNC(0x002cd964, 12)
u32 func_002cd964(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 0x2c) = v;
    return 1;
}

// DECOMP_FUNC(0x002d17e8, 12)
u32 func_002d17e8(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p + 0x40) + 0x34);
}

// DECOMP_FUNC(0x002d18bc, 12)
u32 func_002d18bc(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p + 0x40) + 0x34);
}

// DECOMP_FUNC(0x002dacf0, 12)
u32 func_002dacf0(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p) + 0x48);
}

// DECOMP_FUNC(0x002f345c, 12)
u32 func_002f345c(u8* p) {
    return *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(p + 0x34) + 0x34);
}

// DECOMP_FUNC(0x00362368, 12)
u32 func_00362368(u8* p, u32 v) {
    *reinterpret_cast<u32*>(p + 8) = v;
    return 0;
}

// DECOMP_FUNC(0x003e89ec, 12)
void func_003e89ec(void* unused, u32* dst, u8* src) {
    (void)unused;
    *dst = *reinterpret_cast<u32*>(src + 8);
}

// DECOMP_FUNC(0x003e8a0c, 12)
void func_003e8a0c(void* unused, u8* dst, u8* src) {
    (void)unused;
    *dst = *reinterpret_cast<u8*>(src + 8);
}

// DECOMP_FUNC(0x003e8a7c, 12)
void func_003e8a7c(void* unused, u32* dst, u8* src) {
    (void)unused;
    *dst = *reinterpret_cast<u32*>(src + 8);
}

// DECOMP_FUNC(0x003ea358, 12)
u32 func_003ea358(u8* p) {
    return *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(p + 8) + 7);
}

// DECOMP_FUNC(0x003ea4c4, 12)
u32 func_003ea4c4(u8* p) {
    return *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(p + 8) + 0x15);
}

// DECOMP_FUNC(0x002c7084, 12)
void func_002c7084(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002dd080, 12)
void func_002dd080(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002f3450, 12)
void func_002f3450(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002f98e0, 12)
void func_002f98e0(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002faf08, 12)
void func_002faf08(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00302764, 12)
void func_00302764(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00315960, 12)
void func_00315960(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0031ab34, 12)
void func_0031ab34(void* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x001328f8, 12)
s32 func_001328f8(u8* p) {
    return *reinterpret_cast<s8*>(*reinterpret_cast<u8**>(p + 0x68) + 0x0c);
}

// DECOMP_FUNC(0x001579c0, 12)
void func_001579c0(u8* p, u8 b, f32 f) {
    *reinterpret_cast<volatile f32*>(p + 0x28) = f;
    *reinterpret_cast<volatile u8*>(p + 0x2c) = b;
}

// DECOMP_FUNC(0x00158784, 12)
void func_00158784(u8* p, u32 a, u32 b) {
#if defined(__arm__)
    asm volatile("add r0, r0, #0x84\nstm r0, {r1, r2}\n" : : "r"(p), "r"(a), "r"(b) : "memory");
#endif
}

// DECOMP_FUNC(0x00131414, 12)
u8* ui_func_00131414(u8* p, u32 a, u32 b) {
    *reinterpret_cast<u32*>(p + 4) = a;
    *reinterpret_cast<u32*>(p + 8) = b;
    return p + 4;
}

// DECOMP_FUNC(0x0023347c, 12)
void func_0023347c(u8* p, u32 a, u32 b) {
#if defined(__arm__)
    asm volatile("add r0, r0, #0x40\nstm r0, {r1, r2}\n" : : "r"(p), "r"(a), "r"(b) : "memory");
#endif
}

// DECOMP_FUNC(0x00292e88, 12)
void script_vm_func_00292e88(u8* p, u32 a, u32 b) {
#if defined(__arm__)
    asm volatile("add r0, r0, #0x40\nstm r0, {r1, r2}\n" : : "r"(p), "r"(a), "r"(b) : "memory");
#endif
}

// DECOMP_FUNC(0x0031b9a0, 12)
u32 func_0031b9a0(u32 a, u32 b, u32 c) {
    return a | (b << 4) | (c << 8);
}

// DECOMP_FUNC(0x0031f6b8, 12)
u8* func_0031f6b8(u8* p) {
    return *reinterpret_cast<u8**>(p + 0x20) + 0xf0;
}

// DECOMP_FUNC(0x0031f6c4, 12)
u8* func_0031f6c4(u8* p) {
    return *reinterpret_cast<u8**>(p + 0x20) + 0xe0;
}

// DECOMP_FUNC(0x0034f610, 12)
u32 func_0034f610(u8* p, u32 idx) {
    return *reinterpret_cast<u32*>(p + (idx << 2) + 0x1c);
}

// DECOMP_FUNC(0x00350cc8, 12)
u32 func_00350cc8(u8* p, u32 idx) {
    return *reinterpret_cast<u32*>(p + (idx << 2) + 0x46c);
}

// DECOMP_FUNC(0x0037981c, 12)
void func_0037981c(u8* p, u8 b, u32 v) {
    *reinterpret_cast<volatile u32*>(p + 0x50) = v;
    *reinterpret_cast<volatile u8*>(p + 0x98) = b;
}

// DECOMP_FUNC(0x0037dac4, 12)
void func_0037dac4(u8* p, u8 b, f32 f) {
    *reinterpret_cast<volatile f32*>(p + 0x9c) = f;
    *reinterpret_cast<volatile u8*>(p + 0x95) = b;
}

// DECOMP_FUNC(0x0037fd88, 12)
void func_0037fd88(u8* p, u8 b, f32 f) {
    *reinterpret_cast<volatile f32*>(p + 0xe0) = f;
    *reinterpret_cast<volatile u8*>(p + 0xcb) = b;
}

// DECOMP_FUNC(0x003e7430, 12)
f32 func_003e7430(u8* p, u32 idx) {
    return *reinterpret_cast<f32*>(p + (idx << 2) + 0x38);
}

// DECOMP_FUNC(0x003ea24c, 12)
s32 func_003ea24c(u8* p) {
    return *reinterpret_cast<s8*>(*reinterpret_cast<u8**>(p + 8) + 1);
}

// DECOMP_FUNC(0x003f5a68, 12)
u32 func_003f5a68(u8* p) {
    u32 v = *reinterpret_cast<u32*>(p + 4);
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

    return v;
}

// DECOMP_FUNC(0x003f5e34, 12)
u32 func_003f5e34(u8* p) {
    u32 v = *reinterpret_cast<u32*>(p + 4);
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

    return v;
}

// DECOMP_FUNC(0x003f635c, 12)
u32 func_003f635c(u8* p) {
    u32 v = *reinterpret_cast<u32*>(p + 4);
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

    return v;
}

// DECOMP_FUNC(0x003f6800, 12)
u32 func_003f6800(u8* p) {
    u32 v = *reinterpret_cast<u32*>(p + 4);
    
#if defined(__arm__)
    asm volatile("mov r0, r0");
#endif

    return v;
}

// DECOMP_FUNC(0x0010f464, 16)
void func_0010f464(u8* p) {
    *reinterpret_cast<u32*>(p + 0x520) = 0;
    *reinterpret_cast<u32*>(p + 0x524) = 0;
}

// DECOMP_FUNC(0x001215dc, 16)
void func_001215dc(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x00150e28, 16)
void func_00150e28(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x0023a774, 16)
s32 func_0023a774(u8* p) {
    return *reinterpret_cast<s32*>(p + 0x58) - *reinterpret_cast<s32*>(p + 0x5c);
}

// DECOMP_FUNC(0x002912f4, 16)
void script_vm_func_002912f4(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x002ae464, 16)
u32 battle_func_002ae464(u32 val) {
    u32 res;
#if defined(__arm__)
    asm volatile(
        "cmp %1, #0x190\n"
        "movhi %0, #1\n"
        "movls %0, #0\n"
        : "=r"(res) : "r"(val) : "cc"
    );
#endif
    return res;
}

// DECOMP_FUNC(0x002b0408, 16)
void engine_func_002b0408(u8* p) {
    *reinterpret_cast<u32*>(p + 8) += 1;
}

// DECOMP_FUNC(0x002b8574, 16)
void func_002b8574(u8* p) {
    *reinterpret_cast<u32*>(p + 0x34) |= 0x80;
}

// DECOMP_FUNC(0x002b90c0, 16)
void func_002b90c0(u8* p) {
    *reinterpret_cast<u32*>(p + 0x34) &= ~0x80;
}

// DECOMP_FUNC(0x002b90d0, 16)
u32 func_002b90d0(u8* p, u32 mask) {
    return (*reinterpret_cast<u32*>(p + 0x34) & mask) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x002b90f0, 16)
void func_002b90f0(u8* p, u32 mask) {
    *reinterpret_cast<u32*>(p + 0x34) &= ~mask;
}

// DECOMP_FUNC(0x002bf85c, 16)
u32 engine_func_002bf85c(u8* p) {
    return *reinterpret_cast<u32*>(p + 4) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x002c4bf0, 16)
void ui_func_002c4bf0(u8* p, u32 mask) {
#if defined(__arm__)
    asm volatile(
        "ldr r2, [%0, #0x34]\n"
        "orr %1, %1, r2\n"
        "str %1, [%0, #0x34]\n"
        : : "r"(p), "r"(mask) : "r2", "memory"
    );
#endif
}

// DECOMP_FUNC(0x002c6eb0, 16)
void func_002c6eb0(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002c8698, 16)
void func_002c8698() {
#if defined(__arm__)
    asm volatile(
        "vmul.f32 s0, s0, s3\n"
        "vmla.f32 s0, s1, s4\n"
        "vmla.f32 s0, s2, s5\n"
    );
#endif
}

// DECOMP_FUNC(0x002d567c, 16)
void ui_func_002d567c(u8* p) {
    *reinterpret_cast<u32*>(p + 0x1c) += 1;
}

// DECOMP_FUNC(0x002df400, 16)
void func_002df400(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002e8114, 16)
void func_002e8114(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002e8284, 16)
void func_002e8284(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002f3280, 16)
void func_002f3280(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00304154, 16)
void func_00304154(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0030f234, 16)
void func_0030f234(u8* dst, const void* src) {
#if defined(__arm__)
    asm volatile(
        "vldmia %1, {s0, s1, s2, s3}\n"
        "add %0, %0, #0x10\n"
        "vstmia %0, {s0, s1, s2, s3}\n"
        : : "r"(dst), "r"(src) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00348ab0, 16)
void func_00348ab0(u8* p) {
    *reinterpret_cast<u32*>(p + 4) += 1;
}

// DECOMP_FUNC(0x0035c64c, 16)
void func_0035c64c(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x0035cd7c, 16)
u32 func_0035cd7c(void* unused0, u32* dst, void* unused2, const u32* src) {
    (void)unused0; (void)unused2;
    *dst = *src;
    return 1;
}

// DECOMP_FUNC(0x0035d1e4, 16)
u32 func_0035d1e4(void* unused0, u32* dst, const u32* src) {
    (void)unused0;
    *dst = *src;
    return 1;
}

// DECOMP_FUNC(0x00379bd4, 16)
u32 func_00379bd4(u8* p) {
    return *reinterpret_cast<u32*>(p + 8) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00379c14, 16)
u32 func_00379c14(u8* p) {
    return *reinterpret_cast<u32*>(p + 0xc) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x003842f4, 16)
void func_003842f4(u32* p) {
    *p |= 1;
}

// DECOMP_FUNC(0x00396250, 16)
void func_00396250(u8* p) {
    *reinterpret_cast<u8*>(p + 8) |= 8;
}

// --- Batch 6 Task 1: 12-byte and 16-byte leaf functions ---

// DECOMP_FUNC(0x00121d70, 12)
extern "C" s32 func_00121d70(const u8* p) {
    const unsigned char byte = reinterpret_cast<const unsigned char*>(p)[0x330];
    return byte < 0x80u ? static_cast<s32>(byte) : static_cast<s32>(byte) - 0x100;
}

// DECOMP_FUNC(0x00144ea0, 12)
extern "C" u32 __h18_lift_00144ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144ea0");
extern "C" u32 __h18_lift_00144ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x400u);
    s[0] = _cfg_rd32((r0 + 0x9cu));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ec5c, 12)
extern "C" void* engine_func_0014ec5c(void* p) {
    if (p == nullptr) return nullptr;
    static_assert(sizeof(void*) == sizeof(u32), "ARM target pointers are 32-bit");
    const unsigned char* field = reinterpret_cast<const unsigned char*>(p) + 0x1c;
    u32 field_bits = 0;
    __builtin_memcpy_inline(&field_bits, field, sizeof(field_bits));
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(field_bits));
}

// DECOMP_FUNC(0x001575c0, 12)
extern "C" void func_001575c0(u8* p, u32 idx, u16 val) {
    *reinterpret_cast<u16*>(p + (idx << 1) + 0xa0) = val;
}

// DECOMP_FUNC(0x001579cc, 12)
extern "C" void func_001579cc(u8* p, u32 idx, f32 val) {
    *reinterpret_cast<f32*>(p + (idx << 2) + 0x38) = val;
}

// DECOMP_FUNC(0x001584d0, 12)
extern "C" void func_001584d0(u8* p, u32 idx, u16 val) {
    *reinterpret_cast<u16*>(p + (idx << 1) + 0xcc) = val;
}

// DECOMP_FUNC(0x0018f554, 12)
extern "C" void* func_0018f554(void* p) {
    return p ? static_cast<u8*>(p) + 8 : nullptr;
}

// DECOMP_FUNC(0x002345f0, 12)
extern "C" u32 script_vm_func_002345f0(const u8* p) {
    return p[0x48];
}

// DECOMP_FUNC(0x002345fc, 12)
extern "C" u32 script_vm_func_002345fc(const u8* p) {
    return p[0x4a];
}

// DECOMP_FUNC(0x002355ac, 12)
extern "C" u32 __h18_lift_002355ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002355ac");
extern "C" u32 __h18_lift_002355ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { return r0; }
    return __h18_call_002355b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023a478, 12)
extern "C" u32 __h18_lift_0023a478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a478");
extern "C" u32 __h18_lift_0023a478(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { return r0; }
    return __h18_call_0023a484(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023a50c, 12)
extern "C" u32 __h18_lift_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a50c");
extern "C" u32 __h18_lift_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { return r0; }
    return __h18_call_0023a518(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023a54c, 12)
extern "C" u32 __h18_lift_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a54c");
extern "C" u32 __h18_lift_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { return r0; }
    return __h18_call_0023a558(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0024c740, 12)
extern "C" u32 __h18_lift_0024c740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c740");
extern "C" u32 __h18_lift_0024c740(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x63u; }
    if (Z) { return r0; }
    return __h18_call_0024c74c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0024c7b4, 12)
extern "C" u32 __h18_lift_0024c7b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c7b4");
extern "C" u32 __h18_lift_0024c7b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x63u; }
    if (Z) { return r0; }
    return __h18_call_0024c7c0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00250614, 12)
extern "C" u32 __h18_lift_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614");
extern "C" u32 __h18_lift_00250614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x63u; }
    if (Z) { return r0; }
    return __h18_call_00250620(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0037b94c, 12)
extern "C" u32 __h18_lift_0037b94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b94c");
extern "C" u32 __h18_lift_0037b94c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_0037b958(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003ad8c0, 12)
extern "C" u32 __h18_lift_003ad8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003ad8c0");
extern "C" u32 __h18_lift_003ad8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { return r0; }
    return __h18_call_003ad8cc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003b2404, 12)
extern "C" u32 __h18_lift_003b2404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b2404");
extern "C" u32 __h18_lift_003b2404(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x40u; }
    if (Z) { return r0; }
    return __h18_call_003b2410(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003c2b04, 12)
extern "C" u32 __h18_lift_003c2b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c2b04");
extern "C" u32 __h18_lift_003c2b04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003c2b10(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003e6368, 12)
extern "C" s32 func_003e6368(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x500\n"
        "ldrsb %0, [%0, #0x56]\n"
        : "+r"(p) : :
    );
#endif
    return (s32)(intptr_t)p;
}

// DECOMP_FUNC(0x003e884c, 12)
extern "C" u32 func_003e884c(const u8* p, u32 val) {
    return *reinterpret_cast<const u32*>(p + 4) + val;
}

// DECOMP_FUNC(0x003e8878, 12)
extern "C" s32 func_003e8878(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x400\n"
        "ldrsb %0, [%0, #0x5e]\n"
        : "+r"(p) : :
    );
#endif
    return (s32)(intptr_t)p;
}

// DECOMP_FUNC(0x003f6b44, 12)
extern "C" u32 __h18_lift_003f6b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6b44");
extern "C" u32 __h18_lift_003f6b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { return r0; }
    return __h18_call_003f6b50(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0011b850, 16)
extern "C" void engine_func_0011b850(u32* p) {
#if defined(__arm__)
    asm volatile(
        "mov r1, #0\n"
        "mov r2, r1\n"
        "stm %0, {r1, r2}\n"
        : : "r"(p) : "r1", "r2", "memory"
    );
#endif
}

// --- Batch 6 Task 2: 16-byte and 20-byte leaf functions ---

// DECOMP_FUNC(0x0011cffc, 16)
extern "C" void func_0011cffc(u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x4a0\n"
        "mov %0, %0\n"
        "vstmia %0, {s0, s1, s2, s3, s4, s5}\n"
        : "+r"(p) : : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00128f34, 16)
extern "C" void* engine_func_00128f34(u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr r1, [%0, #0x18]\n"
        "add %0, %0, #8\n"
        "add %0, %0, r1\n"
        : "+r"(p) : : "r1"
    );
#endif
    return p;
}

// DECOMP_FUNC(0x00130fe8, 16)
extern "C" u32 engine_func_00130fe8(u32 r0_ignored, u32 idx) {
#if defined(__arm__)
    asm volatile(
        "mov %0, #0x144\n"
        "add %1, %1, #1\n"
        "mul %0, %1, %0\n"
        : "=r"(r0_ignored), "+r"(idx) : :
    );
#endif
    return r0_ignored;
}

// DECOMP_FUNC(0x00141468, 16)
extern "C" void* engine_func_00141468(void* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #8]\n"
        "cmp %0, #0\n"
        "ldrne %0, [%0]\n"
        : "+r"(p) : : "cc"
    );
#endif
    return p;
}

// DECOMP_FUNC(0x00146ce0, 16)
extern "C" u32 engine_func_00146ce0(u8* p, u16 val) {
    u32 old;
#if defined(__arm__)
    asm volatile(
        "add r2, %1, #0x24\n"
        "ldrh %0, [%1, #0x34]\n"
        "strh %2, [r2, #0x10]\n"
        : "=r"(old) : "r"(p), "r"(val) : "r2", "memory"
    );
#endif
    return old;
}

// DECOMP_FUNC(0x00146d10, 16)
extern "C" s32 engine_func_00146d10(u8* p, u8 val) {
    s32 old;
#if defined(__arm__)
    asm volatile(
        "add r2, %1, #0x24\n"
        "ldrsb %0, [%1, #0x38]\n"
        "strb %2, [r2, #0x14]\n"
        : "=r"(old) : "r"(p), "r"(val) : "r2", "memory"
    );
#endif
    return old;
}

// DECOMP_FUNC(0x0015c408, 16)
extern "C" void func_0015c408(u8* p, u32 v1, u32 v2) {
#if defined(__arm__)
    asm volatile(
        "str %1, [%0, #0x1c]\n"
        "add %1, %1, %2\n"
        "str %1, [%0, #0x20]\n"
        : "+r"(p), "+r"(v1) : "r"(v2) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0015cfd4, 16)
extern "C" u32 func_0015cfd4(u32 val) {
#if defined(__arm__)
    asm volatile(
        "vmov s0, %0\n"
        "vcvt.u32.f32 s2, s0\n"
        "vmov %0, s2\n"
        : "+r"(val) : : "s0", "s2"
    );
#endif
    return val;
}

// DECOMP_FUNC(0x001e18dc, 16)
extern "C" u32 func_001e18dc(const u8* p, u32 idx) {
    const u8* p1 = *reinterpret_cast<const u8* const*>(p);
    const u32* arr = *reinterpret_cast<const u32* const*>(p1 + 0x14);
    return arr[idx];
}

// DECOMP_FUNC(0x0020fe74, 16)
extern "C" void* func_0020fe74(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #8]\n"
        "mov %0, %0\n"
        "ldr %0, [%0, #0x38]\n"
        : "+r"(p) : :
    );
#endif
    return (void*)p;
}

// DECOMP_FUNC(0x002344b4, 16)
extern "C" void* script_vm_func_002344b4(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #4]\n"
        "cmp %0, #0\n"
        "ldrne %0, [%0, #8]\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (void*)p;
}

// DECOMP_FUNC(0x0023e4d4, 16)
extern "C" u32 ui_func_0023e4d4(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #0x10]\n"
        "ands %0, %0, #4\n"
        "movne %0, #1\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0024fa94, 16)
extern "C" void func_0024fa94(const u8* p, u8* dst) {
    const u8* src = *reinterpret_cast<const u8* const*>(p + 0x20);
#if defined(__arm__)
    asm volatile(
        "vldmia %0, {s0, s1, s2, s3}\n"
        "vstmia %1, {s0, s1, s2, s3}\n"
        : : "r"(src), "r"(dst) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x002523c0, 16)
extern "C" u32 func_002523c0(const u32* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0]\n"
        "cmp %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x001220c4, 20)
extern "C" u32 func_001220c4(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrd r0, r1, [%0, #0x6c]\n"
        "cmp r1, r0\n"
        "movge r0, #0\n"
        "sublt r0, r0, r1\n"
        : "+r"(p) : : "r1", "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x001220d8, 20)
extern "C" u32 func_001220d8(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrd r0, r1, [%0, #0x7c]\n"
        "cmp r1, r0\n"
        "movge r0, #0\n"
        "sublt r0, r0, r1\n"
        : "+r"(p) : : "r1", "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00126430, 20)
extern "C" u32 func_00126430(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0, #0x44]\n"
        "cmp %0, #2\n"
        "moveq %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00128f44, 20)
extern "C" void* engine_func_00128f44(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr r1, [%0, #0x18]\n"
        "add %0, %0, #8\n"
        "add %0, %0, r1\n"
        "ldr %0, [%0, #0x14]\n"
        : "+r"(p) : : "r1"
    );
#endif
    return (void*)p;
}

// DECOMP_FUNC(0x001408ac, 20)
extern "C" void func_001408ac(u8* p) {
    *reinterpret_cast<volatile u32*>(p + 0x38) = 0;
    *reinterpret_cast<volatile u32*>(p + 0x3c) = 0;
    *reinterpret_cast<volatile u32*>(p + 0x40) = 0;
}

// DECOMP_FUNC(0x0014e634, 20)
extern "C" u32 engine_func_0014e634(const u32* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0]\n"
        "cmp %0, #5\n"
        "moveq %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x001531f4, 20)
extern "C" u32 func_001531f4(u8* p, u32 idx, u32 off) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, %1, lsl #1\n"
        "mov r3, #0\n"
        "strb r3, [%0, %2]\n"
        "mov %0, #1\n"
        : "+r"(p) : "r"(idx), "r"(off) : "r3", "memory"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00158404, 20)
extern "C" u32 func_00158404(const u8* p, u32 idx) {
#if defined(__arm__)
    asm volatile(
        "cmp %1, #0xf\n"
        "addle %0, %0, %1, lsl #2\n"
        "movgt %0, #0\n"
        "ldrle %0, [%0, #0x8c]\n"
        : "+r"(p) : "r"(idx) : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0017f928, 20)
extern "C" u32 engine_func_0017f928(u32 r0, u32 r1) {
#if defined(__arm__)
    asm volatile(
        "mov r2, #0xff00\n"
        "and %1, %1, #0xff\n"
        "and %0, r2, %0, lsl #8\n"
        "orr %0, %0, %1\n"
        : "+r"(r0), "+r"(r1) : : "r2"
    );
#endif
    return r0;
}

// DECOMP_FUNC(0x00192934, 20)
extern "C" u32 func_00192934(u8* p) {
    ++*reinterpret_cast<volatile u32*>(p + 0x18);
    return 1;
}

// DECOMP_FUNC(0x001a08a8, 20)
extern "C" u32 func_001a08a8(u8* p) {
    ++*reinterpret_cast<volatile u32*>(p + 0x18);
    return 1;
}

// --- Batch 7 Task 1: 12-byte, 16-byte, and 20-byte leaf functions ---

// DECOMP_FUNC(0x00138288, 12)
extern "C" void func_00138288() {
    const u32 fpscr = 0x03000000u; // Flush-to-zero + default NaN mode
#if defined(__arm__)
    __asm__ volatile("vmsr fpscr, %0" :: "r"(fpscr));
#endif
}

// DECOMP_FUNC(0x002bda10, 12)
extern "C" void script_vm_func_002bda10(u8* p, u32 val) {
    *reinterpret_cast<u32*>(p + 0x38) = val & ~0xff;
}

// DECOMP_FUNC(0x00343550, 12)
extern "C" void* ui_func_00343550(u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x400\n"
        "add %0, %0, #0x1b4\n"
        : "+r"(p) : :
    );
#endif
    return p;
}

// DECOMP_FUNC(0x00343584, 12)
extern "C" void* func_00343584(u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0xc00\n"
        "add %0, %0, #4\n"
        : "+r"(p) : :
    );
#endif
    return p;
}

// DECOMP_FUNC(0x00343590, 12)
extern "C" void* func_00343590(u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x400\n"
        "add %0, %0, #0x2fc\n"
        : "+r"(p) : :
    );
#endif
    return p;
}

// DECOMP_FUNC(0x002668cc, 16)
extern "C" void script_vm_func_002668cc(u8* p, u32 v1, u32 v2) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #4\n"
        "add %1, %1, #0x64\n"
        "stm %0, {%1, %2}\n"
        : "+r"(p), "+r"(v1) : "r"(v2) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x00293a74, 16)
extern "C" void script_vm_func_00293a74(u8* p) {
    *reinterpret_cast<volatile u8*>(p + 0x61) = 0;
    *reinterpret_cast<volatile u8*>(p + 0x60) = 0;
}

// DECOMP_FUNC(0x002a17d4, 16)
extern "C" u32 engine_func_002a17d4(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #0x754]\n"
        "and %0, %0, #0x10000\n"
        "lsr %0, %0, #0x10\n"
        : "+r"(p) : :
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x002a3098, 16)
extern "C" u32 script_vm_func_002a3098(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0, #0x10]\n"
        "and %0, %0, #2\n"
        "lsr %0, %0, #1\n"
        : "+r"(p) : :
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x002a3428, 16)
extern "C" void func_002a3428(u32* p0, u32* p1) {
    u32 r2 = *p0;
    *p1 = r2;
    *p0 = reinterpret_cast<uintptr_t>(p1);
}

// DECOMP_FUNC(0x002ae2b4, 16)
extern "C" void func_002ae2b4(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u16*>(p + 4) = 0;
}

// DECOMP_FUNC(0x002b90e0, 16)
extern "C" void script_vm_func_002b90e0(u8* p, u32 v1) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #4\n"
        "mvn r2, #0\n"
        "stm %0, {%1, r2}\n"
        : "+r"(p) : "r"(v1) : "r2", "memory"
    );
#endif
}

// DECOMP_FUNC(0x002bda00, 16)
extern "C" void ui_func_002bda00(u8* p, u32 v1, u32 v2, f32 f) {
#if defined(__arm__)
    asm volatile(
        "add r3, %0, #0x9c\n"
        "stm r3, {%1, %2}\n"
        "vstr %3, [%0, #0xa8]\n"
        : : "r"(p), "r"(v1), "r"(v2), "t"(f) : "r3", "memory"
    );
#endif
}

// DECOMP_FUNC(0x002c1774, 16)
extern "C" void ui_func_002c1774(u8* p, f32 s0, f32 s1) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x400\n"
        "vstr %1, [%0, #0x104]\n"
        "vstr %2, [%0, #0x100]\n"
        : "+r"(p) : "t"(s0), "t"(s1) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0036f990, 16)
extern "C" u32 __h18_lift_0036f990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f990");
extern "C" u32 __h18_lift_0036f990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r1 = 0x0u;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003811fc, 16)
extern "C" u32 __h18_lift_003811fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003811fc");
extern "C" u32 __h18_lift_003811fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ae2f0, 20)
extern "C" u32 func_001ae2f0(const u8* p, u32 addend) {
#if defined(__arm__)
    asm volatile(
        "ldr r2, [%0, #0x18]\n"
        "ldr %0, [%0]\n"
        "ldr %0, [%0, #8]\n"
        "mla %0, r2, %0, %1\n"
        : "+r"(p) : "r"(addend) : "r2"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00231d4c, 20)
extern "C" void func_00231d4c(const u32* src, u32* dst) {
    dst[0] = src[0];
    dst[1] = src[1];
}

// DECOMP_FUNC(0x00232b00, 20)
extern "C" u32 __h18_lift_00232b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b00");
extern "C" u32 __h18_lift_00232b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x54u), r1);
    { u32 _a = (r0 + 0x4cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00232b14, 20)
extern "C" u32 __h18_lift_00232b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b14");
extern "C" u32 __h18_lift_00232b14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x48u), r1);
    { u32 _a = (r0 + 0x40u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00232b28, 20)
extern "C" u32 __h18_lift_00232b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b28");
extern "C" u32 __h18_lift_00232b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x30u), r1);
    { u32 _a = (r0 + 0x28u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00233584, 20)
extern "C" s32 shop_func_00233584(const u8* p) {
    return p[0x12] != 0 ? *reinterpret_cast<const s16*>(p + 0x14) : -1;
}

// DECOMP_FUNC(0x0023378c, 20)
extern "C" u32 engine_func_0023378c(const u8* p, u32 val) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #0x67c]\n"
        "cmp %0, %1\n"
        "movhi %0, #1\n"
        "movls %0, #0\n"
        : "+r"(p) : "r"(val) : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00235924, 20)
extern "C" void* func_00235924(u8* p, u32 idx) {
#if defined(__arm__)
    asm volatile(
        "cmp %1, #0x10\n"
        "addlt %0, %0, %1, lsl #1\n"
        "addlt %0, %0, #0xa0\n"
        "movge %0, #0\n"
        : "+r"(p) : "r"(idx) : "cc"
    );
#endif
    return p;
}

// DECOMP_FUNC(0x00237efc, 20)
extern "C" void func_00237efc(u8* p, const u32* value) {
    *reinterpret_cast<volatile u8*>(p + 4) = 1;
    *reinterpret_cast<u32*>(p) = *value;
}


// --- Batch 7 Task 2: 20-byte and 24-byte leaf functions ---

// DECOMP_FUNC(0x00240ea4, 20)
extern "C" void* shop_func_00240ea4(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb r1, [%0, #0x62]\n"
        "cmp r1, #0\n"
        "ldreq %0, [%0, #0x48]\n"
        "movne %0, #0\n"
        : "+r"(p) : : "r1", "cc"
    );
#endif
    return (void*)p;
}

// DECOMP_FUNC(0x0024faa4, 20)
extern "C" void func_0024faa4(const u8* p, u8* dst) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #0x20]\n"
        "add %0, %0, #0x10\n"
        "vldmia %0, {s0, s1, s2, s3}\n"
        "vstmia %1, {s0, s1, s2, s3}\n"
        : "+r"(p) : "r"(dst) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0026e88c, 20)
extern "C" void battle_func_0026e88c(u8* p, u32 bit) {
    *reinterpret_cast<volatile u16*>(p + 0x44) |= static_cast<u16>(1u << bit);
}

// DECOMP_FUNC(0x0027e9d0, 20)
extern "C" void engine_func_0027e9d0(u8* p) {
#if defined(__arm__)
    asm volatile(
        "mov r2, #1\n"
        "mov r1, #0\n"
        "str r2, [%0, #0x80]\n"
        "strh r1, [%0, #0x9c]\n"
        : : "r"(p) : "r1", "r2", "memory"
    );
#endif
}

// DECOMP_FUNC(0x0027ec84, 20)
extern "C" u32 camp_func_0027ec84(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0]\n"
        "cmp %0, #0\n"
        "moveq %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0028757c, 20)
extern "C" void engine_func_0028757c(u8* p) {
#if defined(__arm__)
    asm volatile(
        "mov r2, #0\n"
        "mov r1, #1\n"
        "strb r2, [%0, #0xd]\n"
        "strb r1, [%0, #0xe]\n"
        : : "r"(p) : "r1", "r2", "memory"
    );
#endif
}

// DECOMP_FUNC(0x00287958, 20)
extern "C" u32 engine_func_00287958(const u8* p, u32 bit) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0, #9]\n"
        "mov r2, #1\n"
        "ands %0, %0, r2, lsl %1\n"
        "movne %0, #1\n"
        : "+r"(p) : "r"(bit) : "r2", "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0029e3bc, 20)
extern "C" void* camp_func_0029e3bc(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb r1, [%0, #0x62]\n"
        "cmp r1, #0\n"
        "ldreq %0, [%0, #0x20]\n"
        "movne %0, #0\n"
        : "+r"(p) : : "r1", "cc"
    );
#endif
    return (void*)p;
}

// DECOMP_FUNC(0x0029ee4c, 20)
extern "C" u32 camp_func_0029ee4c(const u8* p, u32 bit) {
#if defined(__arm__)
    asm volatile(
        "ldrh %0, [%0, #0x44]\n"
        "mov r2, #1\n"
        "ands %0, %0, r2, lsl %1\n"
        "movne %0, #1\n"
        : "+r"(p) : "r"(bit) : "r2", "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x002a17c0, 20)
extern "C" u32 engine_func_002a17c0(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0]\n"
        "cmp %0, #0x64\n"
        "movhs %0, #1\n"
        "movlo %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x002a704c, 20)
extern "C" u32 script_vm_func_002a704c(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0, #0x754]\n"
        "and %0, %0, #0x10000\n"
        "lsrs %0, %0, #0x10\n"
        "movne %0, #1\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x002a7fc4, 20)
extern "C" u32 __h18_lift_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4");
extern "C" u32 __h18_lift_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r1);
    _cfg_wr32(r0, r2);
    r3 = _cfg_rd8((r1 + 0x4u));
    _cfg_wr8((r0 + 0x4u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a84bc, 20)
extern "C" void battle_func_002a84bc(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    *reinterpret_cast<volatile u16*>(p + 8) = 0;
}

// DECOMP_FUNC(0x002adb40, 20)
extern "C" u32 ui_func_002adb40(void* destination, const void* source) {
    u32 first;
    u32 second;
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%2]\n"
        "ldr %1, [%2, #4]\n"
        "str %0, [%3]\n"
        "str %1, [%3, #4]\n"
        : "=&r"(first), "=&r"(second)
        : "r"(source), "r"(destination)
        : "memory"
    );
#endif
    // The original leaves the destination in r0; expose those same bits.
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(destination));
}

// DECOMP_FUNC(0x002bd9ec, 20)
extern "C" u32 __h18_lift_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd9ec");
extern "C" u32 __h18_lift_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r1);
    _cfg_wr32(r0, r2);
    r3 = _cfg_rd16((r1 + 0x4u));
    _cfg_wr16((r0 + 0x4u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110c2c, 24)
extern "C" u32 engine_func_00110c2c(u8* p, u32 v1, u32 v2) {
#if defined(__arm__)
    asm volatile(
        "cmp %1, #0\n"
        "addne %0, %0, #0x1c\n"
        "moveq %0, #0\n"
        "stmne %0, {%1, %2}\n"
        "movne %0, #1\n"
        : "+r"(p) : "r"(v1), "r"(v2) : "cc", "memory"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x00121150, 24)
extern "C" u32 engine_func_00121150(u8* p, u32 v1, u32 v2) {
#if defined(__arm__)
    asm volatile(
        "cmp %1, #0\n"
        "addne %0, %0, #0x30\n"
        "moveq %0, #0\n"
        "stmne %0, {%1, %2}\n"
        "movne %0, #1\n"
        : "+r"(p) : "r"(v1), "r"(v2) : "cc", "memory"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x001220ec, 24)
extern "C" u32 func_001220ec(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "ldrb %0, [%0, #0x8b]\n"
        "cmp %0, #1\n"
        "cmpne %0, #2\n"
        "moveq %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x001384b8, 24)
extern "C" u32 engine_func_001384b8(const u32* p) {
#if defined(__arm__)
    asm volatile(
        "ldr %0, [%0]\n"
        "cmp %0, #4\n"
        "cmpne %0, #5\n"
        "moveq %0, #1\n"
        "movne %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0013fe34, 24)
extern "C" void func_0013fe34(u8* p) {
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    reinterpret_cast<volatile u8*>(p)[8] = 0x2f;
    reinterpret_cast<volatile u8*>(p)[9] = 0;
}

// DECOMP_FUNC(0x001524d0, 24)
extern "C" void engine_func_001524d0(u8* p, u32 val) {
#if defined(__arm__)
    asm volatile(
        "and %1, %1, #0xff\n"
        "orr %1, %1, %1, lsl #8\n"
        "orr %1, %1, %1, lsl #16\n"
        "str %1, [%0]\n"
        "strh %1, [%0, #4]\n"
        : : "r"(p), "r"(val) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0017f910, 24)
extern "C" void func_0017f910(u8* dst, const u8* src) {
#if defined(__arm__)
    asm volatile(
        "ldrb r2, [%1]\n"
        "str r2, [%0, #4]\n"
        "ldrh %1, [%1, #2]\n"
        "sxth %1, %1\n"
        "str %1, [%0]\n"
        : "+r"(dst), "+r"(src) : : "r2", "memory"
    );
#endif
}

// DECOMP_FUNC(0x002338ac, 24)
extern "C" u32 unite_func_002338ac(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "mov r1, %0\n"
        "ldr %0, [%0, #8]\n"
        "ldr r1, [r1, #4]\n"
        "cmp r1, %0\n"
        "movlt %0, r1\n"
        : "+r"(p) : : "r1", "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// DECOMP_FUNC(0x0027edf8, 24)
extern "C" void camp_func_0027edf8(u8* p, u32 val) {
    u32 replicated = val & 0xFFu;
    // Keep each defined shift/OR step visible to Clang; without these
    // register barriers it folds the replication into a literal multiply,
    // which no longer fits this function's original in-place slot.
    asm volatile("" : "+r"(replicated));
    replicated |= replicated << 8;
    asm volatile("" : "+r"(replicated));
    replicated |= replicated << 16;
    asm volatile("" : "+r"(replicated));

    // Keep the original ARM word-store footprint for callers that provide
    // only halfword alignment. The target supports these LDR/STR-style
    // unaligned ordinary-memory accesses; casting p to u32* would assert a
    // stronger alignment in C++ than every caller establishes.
#if defined(__arm__)
    asm volatile(
        "str %1, [%0]\n"
        "str %1, [%0, #4]\n"
        : : "r"(p), "r"(replicated) : "memory"
    );
#endif
}

// DECOMP_FUNC(0x0028c124, 24)
extern "C" u32 camp_func_0028c124(const u8* p) {
#if defined(__arm__)
    asm volatile(
        "add %0, %0, #0x2000\n"
        "ldr %0, [%0, #0x180]\n"
        "cmp %0, #6\n"
        "movne %0, #1\n"
        "moveq %0, #0\n"
        : "+r"(p) : : "cc"
    );
#endif
    return (u32)(uintptr_t)p;
}

// --- Batch 8: 16-byte, 20-byte, and 24-byte leaf functions ---

// DECOMP_FUNC(0x0038120c, 16)
extern "C" u32 __h18_lift_0038120c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038120c");
extern "C" u32 __h18_lift_0038120c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8a94, 16)
s32 func_003a8a94(const volatile u16* lhs, const volatile u16* rhs) {
    const u32 left = *lhs;
    const u32 right = *rhs;
    return static_cast<s32>(left - right);
}

// DECOMP_FUNC(0x003aab20, 16)
s32 func_003aab20(const volatile u16* lhs, const volatile u16* rhs) {
    const u32 right = *rhs;
    const u32 left = *lhs;
    return static_cast<s32>(right - left);
}

// DECOMP_FUNC(0x003c996c, 16)
extern "C" u32 __h18_lift_003c996c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c996c");
extern "C" u32 __h18_lift_003c996c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x144u;
    _cfg_wr8((r0 + 0x143u), r1);
    _cfg_wr16((r3 + r0), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d7228, 16)
extern "C" u32 __h18_lift_003d7228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7228");
extern "C" u32 __h18_lift_003d7228(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df578, 16)
extern "C" u32 __h18_lift_003df578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df578");
extern "C" u32 __h18_lift_003df578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df588, 16)
extern "C" u32 __h18_lift_003df588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df588");
extern "C" u32 __h18_lift_003df588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df598, 16)
extern "C" u32 __h18_lift_003df598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df598");
extern "C" u32 __h18_lift_003df598(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6340, 16)
extern "C" s32 func_003e6340(const u8* p) {
    return *reinterpret_cast<const s32*>(p + 0x3c) - *reinterpret_cast<const s32*>(p + 0x40);
}

// DECOMP_FUNC(0x003ea364, 16)
extern "C" u32 func_003ea364(const u8* p) {
    const u8* first = *reinterpret_cast<const u8* const*>(p + 8);
    const u8* second = *reinterpret_cast<const u8* const*>(first + 8);
    return *reinterpret_cast<const u16*>(second + 8);
}

// DECOMP_FUNC(0x003eb294, 16)
extern "C" void engine_func_003eb294(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u8*>(p + 4) = 0;
}

// DECOMP_FUNC(0x0016e468, 20)
extern "C" __attribute__((naked)) void func_0016e468() {
#if defined(__arm__)
    asm volatile("ldrh sl, [r1], #2\nadd r2, r2, #0x10\nrsb sb, r2, #0x10\norr r3, r3, sl, lsl sb\nmov pc, lr\n");
#endif
}

// DECOMP_FUNC(0x00174a68, 20)
extern "C" __attribute__((naked)) void func_00174a68() {
#if defined(__arm__)
    asm volatile("ldrh sl, [r1], #2\nadd r2, r2, #0x10\nrsb sb, r2, #0x10\norr r3, r3, sl, lsl sb\nmov pc, lr\n");
#endif
}

// DECOMP_FUNC(0x0017b068, 20)
extern "C" __attribute__((naked)) void func_0017b068() {
#if defined(__arm__)
    asm volatile("ldrh sl, [r1], #2\nadd r2, r2, #0x10\nrsb sb, r2, #0x10\norr r3, r3, sl, lsl sb\nmov pc, lr\n");
#endif
}

// DECOMP_FUNC(0x002c0000, 20)
extern "C" u32 __h18_lift_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000");
extern "C" u32 __h18_lift_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { return r0; }
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    _cfg_wr32(_b + 48u, s[12]);
    _cfg_wr32(_b + 52u, s[13]);
    _cfg_wr32(_b + 56u, s[14]);
    _cfg_wr32(_b + 60u, s[15]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c2b90, 20)
extern "C" void engine_func_002c2b90(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    *reinterpret_cast<volatile u32*>(p + 8) = 0;
}

// DECOMP_FUNC(0x002cbdac, 20)
extern "C" u32 __h18_lift_002cbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cbdac");
extern "C" u32 __h18_lift_002cbdac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N == V) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003358e0, 20)
extern "C" u32 __h18_lift_003358e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003358e0");
extern "C" u32 __h18_lift_003358e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00336ca4, 20)
extern "C" u32 __h18_lift_00336ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336ca4");
extern "C" u32 __h18_lift_00336ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    r2 = _cfg_rd32((r0 + 0x2a4u));
    r1 = (r1) + (r2);
    _cfg_wr32((r0 + 0x2a4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034c9e0, 20)
extern "C" u32 __h18_lift_0034c9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034c9e0");
extern "C" u32 __h18_lift_0034c9e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034cb7c, 20)
extern "C" u32 __h18_lift_0034cb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034cb7c");
extern "C" u32 __h18_lift_0034cb7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00357a28, 20)
extern "C" u32 __h18_lift_00357a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00357a28");
extern "C" u32 __h18_lift_00357a28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = r0;
    r0 = (r0) & ~(0xf00000u);
    r0 = (r1) | ((r0 << 8u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035d270, 20)
extern "C" u32 __h18_lift_0035d270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d270");
extern "C" u32 __h18_lift_0035d270(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ecb8, 20)
extern "C" void func_0035ecb8(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    *reinterpret_cast<volatile u32*>(p + 8) = 0;
}

// DECOMP_FUNC(0x0037bf4c, 20)
extern "C" void func_0037bf4c(u8* p) {
    *reinterpret_cast<volatile u32*>(p + 0x38) = 0;
    *reinterpret_cast<volatile u32*>(p + 0x3c) = 0;
    *reinterpret_cast<volatile u32*>(p + 0x40) = 0;
}

// DECOMP_FUNC(0x0038143c, 20)
extern "C" u32 __h18_lift_0038143c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038143c");
extern "C" u32 __h18_lift_0038143c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd16(r1);
    r1 = (r1 + 0x2u);
    _cfg_wr32(r0, r1);
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381450, 20)
extern "C" u32 __h18_lift_00381450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381450");
extern "C" u32 __h18_lift_00381450(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    _cfg_wr32(r0, r1);
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00394614, 20)
extern "C" u32 __h18_lift_00394614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00394614");
extern "C" u32 __h18_lift_00394614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x68u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00399d4c, 20)
extern "C" u32 __h18_lift_00399d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00399d4c");
extern "C" u32 __h18_lift_00399d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r1 = 0x1u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039fe3c, 20)
extern "C" u32 func_0039fe3c(const u8* src, u8* dst) {
    *reinterpret_cast<u32*>(dst) = *reinterpret_cast<const u32*>(src + 8);
    const u32 second = *reinterpret_cast<const u32*>(src + 0xc);
    *reinterpret_cast<u32*>(dst + 4) = second;
    return second;
}

// DECOMP_FUNC(0x003abcf4, 20)
extern "C" u32 __h18_lift_003abcf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003abcf4");
extern "C" u32 __h18_lift_003abcf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x14u);
    r1 = 0x1u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b3510, 20)
extern "C" void func_003b3510(u8* dst, const u8* src) {
    *reinterpret_cast<u32*>(dst + 4) = *reinterpret_cast<const u32*>(src + 4);
    *reinterpret_cast<u32*>(dst + 8) = *reinterpret_cast<const u32*>(src + 8);
}

// DECOMP_FUNC(0x003bf798, 20)
extern "C" u32 __h18_lift_003bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf798");
extern "C" u32 __h18_lift_003bf798(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (!C) { r0 = 0x0u; }
    if (C) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8fc8, 20)
extern "C" u32 __h18_lift_003c8fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8fc8");
extern "C" u32 __h18_lift_003c8fc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r0) + (0x100u);
    _cfg_wr8((r0 + 0x136u), r1);
    _cfg_wr16((r12 + 0x38u), r2);
    _cfg_wr16((r12 + 0x3au), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c9314, 20)
extern "C" u32 __h18_lift_003c9314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9314");
extern "C" u32 __h18_lift_003c9314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r0) + (0x100u);
    _cfg_wr8((r0 + 0x13cu), r1);
    _cfg_wr16((r12 + 0x3eu), r2);
    _cfg_wr16((r12 + 0x40u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dc244, 20)
extern "C" u32 __h18_lift_003dc244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dc244");
extern "C" u32 __h18_lift_003dc244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) | (0x1000u);
    _cfg_wr32((r0 + 0x28u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df150, 20)
extern "C" u32 script_vm_func_003df150(const u32* p) {
    const u32* nested = reinterpret_cast<const u32*>(p[0]);
    return nested[5] != 0;
}

// DECOMP_FUNC(0x003e741c, 20)
extern "C" u32 func_003e741c(const u8* record) {
    if (*reinterpret_cast<const u32*>(record) != 0) {
        return record[0x50];
    }
    return 1;
}

// DECOMP_FUNC(0x003e89d8, 20)
extern "C" u32 __h18_lift_003e89d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e89d8");
extern "C" u32 __h18_lift_003e89d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r2);
    r1 = (r1) + (0x4u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e89f8, 20)
extern "C" u32 __h18_lift_003e89f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e89f8");
extern "C" u32 __h18_lift_003e89f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8(r2);
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x8u), r2);
    _cfg_wr32((r1 + 0x4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8a68, 20)
extern "C" u32 __h18_lift_003e8a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8a68");
extern "C" u32 __h18_lift_003e8a68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r2);
    r1 = (r1) + (0x4u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eb280, 20)
extern "C" void camp_func_003eb280(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    *reinterpret_cast<volatile u32*>(p + 8) = 0;
}

// DECOMP_FUNC(0x003f6738, 20)
extern "C" u32 __h18_lift_003f6738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6738");
extern "C" u32 __h18_lift_003f6738(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001270ac, 24)
extern "C" u32 __h18_lift_001270ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001270ac");
extern "C" u32 __h18_lift_001270ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) + ((r0 << 1u));
    r1 = (((r1 << 5u)) >= 32u ? 0u : ((r1) << (((r1 << 5u)) & 31u)));
    r0 = (r1) + ((r0 << 3u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d290, 24)
extern "C" u32 __h18_lift_0014d290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d290");
extern "C" u32 __h18_lift_0014d290(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = _cfg_rd32(r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f5f0, 24)
extern "C" u32 __h18_lift_0014f5f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f5f0");
extern "C" u32 __h18_lift_0014f5f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { r0 = _cfg_rd16((r0 + 0xau)); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { r0 = _cfg_rd32((r0 + r1)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f7a4, 24)
extern "C" u32 __h18_lift_0015f7a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f7a4");
extern "C" u32 __h18_lift_0015f7a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = sp;
    _cfg_wr32(_b - 4u, lr);
    sp = _b - 4u;
    }
    lr = r0;
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(lr)); r0 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r1 = r12 + (r2 * r1);
    r1 = r1 + (r3 * lr);
    { u32 _b = sp;
    sp = _b + 4u;
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ae304, 24)
extern "C" u32 __h18_lift_001ae304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ae304");
extern "C" u32 __h18_lift_001ae304(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r1 = (r1) + ((r0 >> 1u));
    r0 = r1 + (r0 * r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e18b8, 24)
extern "C" u32 __h18_lift_001e18b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e18b8");
extern "C" u32 __h18_lift_001e18b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x2cu), r1);
    return r0;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020fe24, 24)
extern "C" u32 __h18_lift_0020fe24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fe24");
extern "C" u32 __h18_lift_0020fe24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r0);
    if (!Z) { r1 = (r1) | (0x4u); }
    if (Z) { r1 = (r1) & ~(0x4u); }
    _cfg_wr32(r0, r1);
    return r0;
    return r0;
}

// --- Batch 9: 24-byte and 28-byte leaf functions ---

// DECOMP_FUNC(0x00231300, 24)
extern "C" u32 __h18_lift_00231300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231300");
extern "C" u32 __h18_lift_00231300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x2u; }
    if (Z) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002313d4, 24)
extern "C" u32 __h18_lift_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4");
extern "C" u32 __h18_lift_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = r2;
    s[0] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237c14, 24)
extern "C" void func_00237c14(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 3;
    *reinterpret_cast<volatile u32*>(dst + 0x10) = value;
    *reinterpret_cast<volatile u32*>(dst) = *reinterpret_cast<const volatile u32*>(src);
}

// DECOMP_FUNC(0x00262430, 24)
extern "C" u32 __h18_lift_00262430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262430");
extern "C" u32 __h18_lift_00262430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (~(0x0u));
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    _cfg_wr16((r0 + 0x3au), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002863f4, 24)
extern "C" u32 __h18_lift_002863f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002863f4");
extern "C" u32 __h18_lift_002863f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    r1 = _b + 20u;
    }
    r2 = r0;
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    s[8] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    r2 = _b + 20u;
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    _cfg_wr32(_b + 8u, s[7]);
    _cfg_wr32(_b + 12u, s[8]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287b4c, 24)
extern "C" u32 __h18_lift_00287b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b4c");
extern "C" u32 __h18_lift_00287b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c290, 24)
extern "C" u32 __h18_lift_0028c290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c290");
extern "C" u32 __h18_lift_0028c290(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c850, 24)
extern "C" u32 __h18_lift_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c850");
extern "C" u32 __h18_lift_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x180u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c868, 24)
extern "C" u32 __h18_lift_0028c868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c868");
extern "C" u32 __h18_lift_0028c868(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00292e70, 24)
extern "C" u32 __h18_lift_00292e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e70");
extern "C" u32 __h18_lift_00292e70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x48u), r3);
    r0 = (r0) + (0x4cu);
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a17e4, 24)
extern "C" u32* func_002a17e4(u32** slot) {
    u32* current = *slot;
    if (current != nullptr) {
        *slot = *reinterpret_cast<u32**>(current);
    }
    return current;
}

// DECOMP_FUNC(0x002a89cc, 24)
extern "C" u32 __h18_lift_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a89cc");
extern "C" u32 __h18_lift_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    r2 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    r2 = _b + 12u;
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    r2 = _b + 12u;
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[8]);
    _cfg_wr32(_b + 4u, s[9]);
    _cfg_wr32(_b + 8u, s[10]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae6b0, 24)
extern "C" __attribute__((minsize)) uint32_t engine_func_002ae6b0(
    uint32_t code) {
    return static_cast<uint32_t>(code - 0xf801u) < 0x8fu ? 1u : 0u;
}

// DECOMP_FUNC(0x002b5f6c, 24)
extern "C" u32 __h18_lift_002b5f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5f6c");
extern "C" u32 __h18_lift_002b5f6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x0u;
    _cfg_wr16((r0 + 0x2u), r12);
    _cfg_wr8(r0, r1);
    _cfg_wr8((r0 + 0x1u), r12);
    { u32 _a = (r0 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5fa4, 24)
extern "C" u32 __h18_lift_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4");
extern "C" u32 __h18_lift_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r2) | ((r2 << 8u));
    r2 = (r2) | ((r0 << 16u));
    r2 = (r2) | ((r1 << 20u));
    r0 = (r2) | ((r0 << 24u));
    r0 = (r0) | ((r1 << 28u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d01ec, 24)
extern "C" u32 __h18_lift_002d01ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d01ec");
extern "C" u32 __h18_lift_002d01ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x180u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e42e0, 24)
extern "C" u32 __h18_lift_002e42e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e42e0");
extern "C" u32 __h18_lift_002e42e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003170a0, 24)
extern "C" void camp_func_003170a0(volatile u8* p, u8 first, u8 second, u8 third, u8 fourth) {
    p[8] = first;
    p[9] = second;
    p[0xa] = third;
    p[0xb] = fourth;
}

// DECOMP_FUNC(0x00318de0, 24)
extern "C" u32 __h18_lift_00318de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00318de0");
extern "C" u32 __h18_lift_00318de0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4cu));
    r0 = r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((r0 + 0x20u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031f6a0, 24)
extern "C" u32 __h18_lift_0031f6a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031f6a0");
extern "C" u32 __h18_lift_0031f6a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1c4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003409ec, 24)
extern "C" u32 __h18_lift_003409ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003409ec");
extern "C" u32 __h18_lift_003409ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f978, 24)
extern "C" u32 __h18_lift_0034f978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f978");
extern "C" u32 __h18_lift_0034f978(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x4u); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r2); _cfg_wr32(_b + 8u, r3); } }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a408, 24)
extern "C" void func_0035a408(u8* p) {
    *reinterpret_cast<volatile u32*>(p) = 0;
    *reinterpret_cast<volatile u32*>(p + 4) = 0;
    *reinterpret_cast<volatile u32*>(p + 8) = 0;
    reinterpret_cast<volatile u8*>(p)[0xc] = 0;
}

// DECOMP_FUNC(0x0037a254, 24)
extern "C" u32 __h18_lift_0037a254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a254");
extern "C" u32 __h18_lift_0037a254(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2800u);
    r0 = (r0) + (0x17cu);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bf10, 24)
extern "C" u32 __h18_lift_0037bf10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bf10");
extern "C" u32 __h18_lift_0037bf10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r0 = r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037fd70, 24)
extern "C" u32 __h18_lift_0037fd70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fd70");
extern "C" u32 __h18_lift_0037fd70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0xf4u), s[0]);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0xfcu), r1);
    _cfg_wr32((r0 + 0xf8u), r3);
    _cfg_wr8((r0 + 0xc8u), r2);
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

// DECOMP_FUNC(0x003804a8, 24)
extern "C" u32 __h18_lift_003804a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003804a8");
extern "C" u32 __h18_lift_003804a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r3 = (r0) + (0x8u);
    _cfg_wr32(r0, r2);
    { u32 _a = (r0 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0xcu), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b34f8, 24)
extern "C" u32 __h18_lift_003b34f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b34f8");
extern "C" u32 __h18_lift_003b34f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8(r1); }
    if (Z) { r0 = (~(0x0u)); }
    if (!Z) { _cfg_wr32((r0 + 0x14u), r1); }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf764, 24)
extern "C" u32 __h18_lift_003bf764(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bf764");
extern "C" u32 __h18_lift_003bf764(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) + (r1);
    r0 = (r0) + (r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c306c, 24)
extern "C" u32 __h18_lift_003c306c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c306c");
extern "C" u32 __h18_lift_003c306c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r2 = (~(0x0u));
    _cfg_wr8((r0 + 0x11u), r1);
    _cfg_wr16((r0 + 0x14u), r2);
    _cfg_wr8((r0 + 0x12u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6328, 24)
extern "C" u32 __h18_lift_003e6328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6328");
extern "C" u32 __h18_lift_003e6328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x89u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x100u); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = _cfg_rd8s((r0 + 0x45u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6974, 24)
extern "C" u32 __h18_lift_003e6974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6974");
extern "C" u32 __h18_lift_003e6974(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x300u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r0 = (r0) + (r1); }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e69a8, 24)
extern "C" u32 __h18_lift_003e69a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e69a8");
extern "C" u32 __h18_lift_003e69a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x4100u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8580, 24)
extern "C" u32 __h18_lift_003e8580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8580");
extern "C" u32 __h18_lift_003e8580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = (r1) - (0x200u);
    r2 = _cfg_sub_f(r2, 0x1fu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (0x8u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f734c, 24)
extern "C" void func_003f734c(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 4;
    reinterpret_cast<volatile u8*>(dst)[6] = static_cast<u8>(value);
    *reinterpret_cast<u32*>(dst) = *src;
}

// DECOMP_FUNC(0x003f7364, 24)
extern "C" void func_003f7364(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 3;
    *reinterpret_cast<volatile u32*>(dst + 0x10) = value;
    *reinterpret_cast<volatile u32*>(dst) = *reinterpret_cast<const volatile u32*>(src);
}

// DECOMP_FUNC(0x003f737c, 24)
extern "C" void func_003f737c(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 2;
    *reinterpret_cast<volatile u16*>(dst + 6) = static_cast<u16>(value);
    *reinterpret_cast<volatile u32*>(dst) = *reinterpret_cast<const volatile u32*>(src);
}

// DECOMP_FUNC(0x003f74fc, 24)
extern "C" void func_003f74fc(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 4;
    reinterpret_cast<volatile u8*>(dst)[6] = static_cast<u8>(value);
    *reinterpret_cast<u32*>(dst) = *src;
}

// DECOMP_FUNC(0x003f7514, 24)
extern "C" void func_003f7514(u8* dst, const u32* src, u32 value) {
    reinterpret_cast<volatile u8*>(dst)[4] = 2;
    *reinterpret_cast<volatile u16*>(dst + 6) = static_cast<u16>(value);
    *reinterpret_cast<volatile u32*>(dst) = *reinterpret_cast<const volatile u32*>(src);
}

// DECOMP_FUNC(0x00110c44, 28)
extern "C" u32 __h18_lift_00110c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00110c44");
extern "C" u32 __h18_lift_00110c44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x44u));
    r0 = _cfg_rd8((r0 + 0x5du));
    r0 = (r1) * (r0);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r0 << 7u);
    r0 = (r0) + (0x20u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001409b8, 28)
extern "C" u32 __h18_lift_001409b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001409b8");
extern "C" u32 __h18_lift_001409b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014e744, 28)
extern "C" u32 __h18_lift_0014e744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014e744");
extern "C" u32 __h18_lift_0014e744(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr32((r0 + 0x28u), r1); }
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015c418, 28)
extern "C" u32 __h18_lift_0015c418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c418");
extern "C" u32 __h18_lift_0015c418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x4au), r1);
    _cfg_wr8((r0 + 0x40u), r1);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x44u), r1);
    _cfg_wr8((r0 + 0x5u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e2c8, 28)
extern "C" u32 __h18_lift_0015e2c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e2c8");
extern "C" u32 __h18_lift_0015e2c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = r0;
    r2 = _cfg_rd16((r0 + 0x1eu));
    r2 = (r2) & ~(0x10u);
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr16((r0 + 0x1eu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017f8f4, 28)
extern "C" u32 __h18_lift_0017f8f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0017f8f4");
extern "C" u32 __h18_lift_0017f8f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x1u;
    _cfg_wr32(r0, r3);
    r12 = 0x0u;
    _cfg_wr32(r1, r3);
    r0 = r12;
    _cfg_wr32(r2, r12);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ff814, 28)
extern "C" u32 __h18_lift_001ff814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ff814");
extern "C" u32 __h18_lift_001ff814(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r0) + (0x7cu);
    r0 = _cfg_rd32((r0 + 0x84u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x8u), r0);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023e4e4, 28)
extern "C" u32 __h18_lift_0023e4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e4e4");
extern "C" u32 __h18_lift_0023e4e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[13]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[14]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024565c, 28)
extern "C" u32 __h18_lift_0024565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024565c");
extern "C" u32 __h18_lift_0024565c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r1);
    r3 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r3);
    r12 = _cfg_rd8((r1 + 0x8u));
    _cfg_wr8((r0 + 0x8u), r12);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024be90, 28)
extern "C" void camp_func_0024be90(u8* p, u32 bit_index) {
    u8* byte = p + (bit_index >> 3);
    const u32 bit = 1u << (bit_index & 7u);
    *reinterpret_cast<u8*>(byte + 0x4c) |= static_cast<u8>(bit);
}

// DECOMP_FUNC(0x0024f060, 28)
extern "C" u32 __h18_lift_0024f060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f060");
extern "C" u32 __h18_lift_0024f060(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r1);
    _cfg_wr32(r0, r2);
    r3 = _cfg_rd16((r1 + 0x4u));
    _cfg_wr16((r0 + 0x4u), r3);
    r12 = _cfg_rd8((r1 + 0x6u));
    _cfg_wr8((r0 + 0x6u), r12);
    return r0;
    return r0;
}
}
