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

extern "C" u32 __h18_call_003e8858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8858"); // 0x003e8858
extern "C" u32 __h18_call_003e8840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8840"); // 0x003e8840
extern "C" u32 __h18_call_003e884c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e884c"); // 0x003e884c
extern "C" u32 __h18_call_0035c2f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c2f8"); // 0x0035c2f8
extern "C" u32 __h18_call_0035c260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c260"); // 0x0035c260
extern "C" u32 __h18_call_0035e2a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e2a0"); // 0x0035e2a0
extern "C" u32 __h18_call_00237a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237a5c"); // 0x00237a5c
extern "C" u32 __h18_call_0036e5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036e5a0"); // 0x0036e5a0
extern "C" u32 __h18_call_0036e404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e404"); // 0x0036e404
extern "C" u32 __h18_call_003575b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003575b4"); // 0x003575b4
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8"); // 0x002b77b8
extern "C" u32 __h18_call_00365038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00365038"); // 0x00365038
extern "C" u32 __h18_call_003e2ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2ffc"); // 0x003e2ffc
extern "C" u32 __h18_call_002abbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abbb8"); // 0x002abbb8
extern "C" u32 __h18_call_002a4bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4bac"); // 0x002a4bac
extern "C" u32 __h18_call_002af648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af648"); // 0x002af648
extern "C" u32 __h18_call_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00235e08"); // 0x00235e08
extern "C" u32 __h18_call_0037c15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c15c"); // 0x0037c15c
extern "C" u32 __h18_call_0037b94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b94c"); // 0x0037b94c
extern "C" u32 __h18_call_003f6c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6c6c"); // 0x003f6c6c
extern "C" u32 __h18_call_003e8e64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8e64"); // 0x003e8e64
extern "C" u32 __h18_call_003e8d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8d58"); // 0x003e8d58
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002a3428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3428"); // 0x002a3428
extern "C" u32 __h18_call_0037ece4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ece4"); // 0x0037ece4
extern "C" u32 __h18_call_00351134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351134"); // 0x00351134
extern "C" u32 __h18_call_00237bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237bb8"); // 0x00237bb8
extern "C" u32 __h18_call_00237b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237b34"); // 0x00237b34
extern "C" u32 __h18_call_0035d9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035d9f8"); // 0x0035d9f8
extern "C" u32 __h18_call_003f7394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f7394"); // 0x003f7394
extern "C" u32 __h18_call_003f734c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f734c"); // 0x003f734c
extern "C" u32 __h18_call_0035dff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035dff0"); // 0x0035dff0
extern "C" u32 __h18_call_0035daec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035daec"); // 0x0035daec
extern "C" u32 __h18_call_0035e374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035e374"); // 0x0035e374
extern "C" u32 __h18_call_003fca08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fca08"); // 0x003fca08
extern "C" u32 __h18_call_0035e8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e8d0"); // 0x0035e8d0
extern "C" u32 __h18_call_003f737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f737c"); // 0x003f737c
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_002283b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002283b4"); // 0x002283b4
extern "C" u32 __h18_call_00228b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228b30"); // 0x00228b30


extern "C" u32 __h18_call_0015b498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b498"); // 0x0015b498
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_00351bc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00351bc8"); // 0x00351bc8
extern "C" u32 __h18_call_00351d38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d38"); // 0x00351d38
extern "C" u32 __h18_call_0036f338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f338"); // 0x0036f338
extern "C" u32 __h18_call_00370444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370444"); // 0x00370444
extern "C" u32 __h18_call_00373848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373848"); // 0x00373848
extern "C" u32 __h18_call_003ded0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ded0c"); // 0x003ded0c
extern "C" u32 __h18_call_003f5f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5f98"); // 0x003f5f98
extern "C" u32 __h18_call_003fba74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fba74"); // 0x003fba74
extern "C" u32 __h18_call_003fbe64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fbe64"); // 0x003fbe64


extern "C" u32 __h18_call_00236958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00236958"); // 0x00236958
extern "C" u32 __h18_call_00237738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237738"); // 0x00237738
extern "C" u32 __h18_call_003711b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003711b8"); // 0x003711b8
extern "C" u32 __h18_call_00371624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00371624"); // 0x00371624
extern "C" u32 __h18_call_00373e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373e14"); // 0x00373e14


extern "C" u32 __h18_call_002306ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002306ec"); // 0x002306ec
extern "C" u32 __h18_call_0023077c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023077c"); // 0x0023077c
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ddb0"); // 0x0024ddb0
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_0029a320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a320"); // 0x0029a320
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002b9100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9100"); // 0x002b9100
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_001f7090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f7090"); // 0x001f7090
extern "C" u32 __h18_call_0021a280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParticle_func_0021a280"); // 0x0021a280
extern "C" u32 __h18_call_00236350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236350"); // 0x00236350
extern "C" u32 __h18_call_002364e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364e8"); // 0x002364e8
extern "C" u32 __h18_call_00236710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236710"); // 0x00236710
extern "C" u32 __h18_call_00236834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236834"); // 0x00236834
extern "C" u32 __h18_call_00238b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238b30"); // 0x00238b30
extern "C" u32 __h18_call_00249508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00249508"); // 0x00249508
extern "C" u32 __h18_call_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8"); // 0x002ac5d8
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002b50c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b50c8"); // 0x002b50c8
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdbcc"); // 0x002bdbcc
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_002de3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002de3b0"); // 0x002de3b0
extern "C" u32 __h18_call_002e234c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e234c"); // 0x002e234c
extern "C" u32 __h18_call_002e7b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParticle_func_002e7b44"); // 0x002e7b44
extern "C" u32 __h18_call_00302674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00302674"); // 0x00302674
extern "C" u32 __h18_call_0030269c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030269c"); // 0x0030269c
extern "C" u32 __h18_call_0030ee5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee5c"); // 0x0030ee5c
extern "C" u32 __h18_call_0031d20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031d20c"); // 0x0031d20c
extern "C" u32 __h18_call_0034056c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034056c"); // 0x0034056c
extern "C" u32 __h18_call_00376988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376988"); // 0x00376988
extern "C" u32 __h18_call_00376c88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376c88"); // 0x00376c88
extern "C" u32 __h18_call_00376fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376fb4"); // 0x00376fb4
extern "C" u32 __h18_call_00379b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379b30"); // 0x00379b30
extern "C" u32 __h18_call_00379be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379be4"); // 0x00379be4
extern "C" u32 __h18_call_0037bfc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bfc4"); // 0x0037bfc4
extern "C" u32 __h18_call_00381040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381040"); // 0x00381040
extern "C" u32 __h18_call_003e4904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4904"); // 0x003e4904
extern "C" u32 __h18_call_003e4ebc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4ebc"); // 0x003e4ebc
extern "C" u32 __h18_call_003e72a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e72a8"); // 0x003e72a8
extern "C" u32 __h18_call_003e72fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e72fc"); // 0x003e72fc
extern "C" u32 __h18_call_003e741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e741c"); // 0x003e741c
extern "C" u32 __h18_call_003ea258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea258"); // 0x003ea258


extern "C" u32 __h18_call_0014c3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c3ac"); // 0x0014c3ac
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00234b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234b08"); // 0x00234b08
extern "C" u32 __h18_call_00234b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234b30"); // 0x00234b30
extern "C" u32 __h18_call_00235fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235fc8"); // 0x00235fc8
extern "C" u32 __h18_call_00236710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236710"); // 0x00236710
extern "C" u32 __h18_call_00236834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236834"); // 0x00236834
extern "C" u32 __h18_call_0023a4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a4e4"); // 0x0023a4e4
extern "C" u32 __h18_call_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a50c"); // 0x0023a50c
extern "C" u32 __h18_call_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a54c"); // 0x0023a54c
extern "C" u32 __h18_call_0023a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a620"); // 0x0023a620
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a13d0"); // 0x002a13d0
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780
extern "C" u32 __h18_call_002e11bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e11bc"); // 0x002e11bc
extern "C" u32 __h18_call_00354818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354818"); // 0x00354818
extern "C" u32 __h18_call_003e7324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7324"); // 0x003e7324
extern "C" u32 __h18_call_003f77ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f77ac"); // 0x003f77ac
extern "C" u32 __h18_call_003fb58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb58c"); // 0x003fb58c


extern "C" u32 __h18_call_00225704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225704"); // 0x00225704
extern "C" u32 __h18_call_00227414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227414"); // 0x00227414
extern "C" u32 __h18_call_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794"); // 0x00235794
extern "C" u32 __h18_call_00236834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236834"); // 0x00236834
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_003602b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003602b4"); // 0x003602b4
extern "C" u32 __h18_call_0036edd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036edd0"); // 0x0036edd0
extern "C" u32 __h18_call_00370454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370454"); // 0x00370454
extern "C" u32 __h18_call_003bb99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003bb99c"); // 0x003bb99c


extern "C" u32 __h18_call_00150e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150e28"); // 0x00150e28
extern "C" u32 __h18_call_0037b370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b370"); // 0x0037b370
extern "C" u32 __h18_call_0037bec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bec4"); // 0x0037bec4
extern "C" u32 __h18_call_003e6884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6884"); // 0x003e6884
extern "C" u32 __h18_call_003e68fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e68fc"); // 0x003e68fc
extern "C" u32 __h18_call_003e6934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6934"); // 0x003e6934
extern "C" u32 __h18_call_003e70c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e70c8"); // 0x003e70c8
extern "C" u32 __h18_call_003e70f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e70f8"); // 0x003e70f8


extern "C" u32 __h18_call_0022b430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b430"); // 0x0022b430
extern "C" u32 __h18_call_0022b818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b818"); // 0x0022b818
extern "C" u32 __h18_call_0022df64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022df64"); // 0x0022df64
extern "C" u32 __h18_call_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230e54"); // 0x00230e54
extern "C" u32 __h18_call_002310d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002310d8"); // 0x002310d8
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_0023347c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023347c"); // 0x0023347c
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794"); // 0x00235794
extern "C" u32 __h18_call_00235eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235eec"); // 0x00235eec
extern "C" u32 __h18_call_00235f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235f90"); // 0x00235f90
extern "C" u32 __h18_call_0023a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0023a2b0"); // 0x0023a2b0
extern "C" u32 __h18_call_0023db14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023db14"); // 0x0023db14
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bc58"); // 0x0024bc58
extern "C" u32 __h18_call_0024bd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bd00"); // 0x0024bd00
extern "C" u32 __h18_call_002546c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002546c4"); // 0x002546c4
extern "C" u32 __h18_call_002879c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002879c0"); // 0x002879c0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae4c4"); // 0x002ae4c4
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd9ec"); // 0x002bd9ec
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_0035a2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a2c4"); // 0x0035a2c4
extern "C" u32 __h18_call_00372ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372ee8"); // 0x00372ee8
extern "C" u32 __h18_call_00373f78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373f78"); // 0x00373f78
extern "C" u32 __h18_call_0037a5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a5dc"); // 0x0037a5dc
extern "C" u32 __h18_call_00380c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380c70"); // 0x00380c70
extern "C" u32 __h18_call_00380cb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380cb0"); // 0x00380cb0
extern "C" u32 __h18_call_003a11a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a11a4"); // 0x003a11a4
extern "C" u32 __h18_call_003a1f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a1f20"); // 0x003a1f20
extern "C" u32 __h18_call_003a211c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a211c"); // 0x003a211c
extern "C" u32 __h18_call_003a23d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a23d4"); // 0x003a23d4
extern "C" u32 __h18_call_003a2b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a2b7c"); // 0x003a2b7c
extern "C" u32 __h18_call_003b05cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b05cc"); // 0x003b05cc
extern "C" u32 __h18_call_003e8c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8c7c"); // 0x003e8c7c
extern "C" u32 __h18_call_003e9084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9084"); // 0x003e9084
extern "C" u32 __h18_call_003e919c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e919c"); // 0x003e919c



extern "C" u32 __h18_call_00225704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225704"); // 0x00225704
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_0022b3cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b3cc"); // 0x0022b3cc
extern "C" u32 __h18_call_0022b3d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b3d8"); // 0x0022b3d8
extern "C" u32 __h18_call_0022b9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b9d0"); // 0x0022b9d0
extern "C" u32 __h18_call_0022ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba54"); // 0x0022ba54
extern "C" u32 __h18_call_0022c968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c968"); // 0x0022c968
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002316a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002316a0"); // 0x002316a0
extern "C" u32 __h18_call_0023187c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023187c"); // 0x0023187c
extern "C" u32 __h18_call_00231b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231b38"); // 0x00231b38
extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_00231f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f6c"); // 0x00231f6c
extern "C" u32 __h18_call_002327d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327d8"); // 0x002327d8
extern "C" u32 __h18_call_00232800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00232800"); // 0x00232800
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_00233600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233600"); // 0x00233600
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00234e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234e70"); // 0x00234e70
extern "C" u32 __h18_call_0023509c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023509c"); // 0x0023509c
extern "C" u32 __h18_call_00235dbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235dbc"); // 0x00235dbc
extern "C" u32 __h18_call_00237c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c2c"); // 0x00237c2c
extern "C" u32 __h18_call_00237c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c74"); // 0x00237c74
extern "C" u32 __h18_call_00237e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237e94"); // 0x00237e94
extern "C" u32 __h18_call_00237efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237efc"); // 0x00237efc
extern "C" u32 __h18_call_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f10"); // 0x00237f10
extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238be8"); // 0x00238be8
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a50c"); // 0x0023a50c
extern "C" u32 __h18_call_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a54c"); // 0x0023a54c
extern "C" u32 __h18_call_0023a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a620"); // 0x0023a620
extern "C" u32 __h18_call_0023df18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023df18"); // 0x0023df18
extern "C" u32 __h18_call_0023ecd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ecd8"); // 0x0023ecd8
extern "C" u32 __h18_call_00240ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240ea4"); // 0x00240ea4
extern "C" u32 __h18_call_0024c48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c48c"); // 0x0024c48c
extern "C" u32 __h18_call_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025452c"); // 0x0025452c
extern "C" u32 __h18_call_00256078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256078"); // 0x00256078
extern "C" u32 __h18_call_00258020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00258020"); // 0x00258020
extern "C" u32 __h18_call_0025a318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a318"); // 0x0025a318
extern "C" u32 __h18_call_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00269e34"); // 0x00269e34
extern "C" u32 __h18_call_00275b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275b48"); // 0x00275b48
extern "C" u32 __h18_call_00276170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276170"); // 0x00276170
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_0027edf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027edf8"); // 0x0027edf8
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_0028f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f15c"); // 0x0028f15c
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a06a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06a0"); // 0x002a06a0
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b94"); // 0x002b5b94
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb1bc"); // 0x002bb1bc
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf0a8"); // 0x002bf0a8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c01b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c01b0"); // 0x002c01b0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_00337980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00337980"); // 0x00337980
extern "C" u32 __h18_call_0033b02c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033b02c"); // 0x0033b02c
extern "C" u32 __h18_call_00341c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00341c48"); // 0x00341c48
extern "C" u32 __h18_call_0034efbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034efbc"); // 0x0034efbc
extern "C" u32 __h18_call_0035ebd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ebd0"); // 0x0035ebd0
extern "C" u32 __h18_call_0035ec08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ec08"); // 0x0035ec08
extern "C" u32 __h18_call_0037c200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c200"); // 0x0037c200
extern "C" u32 __h18_call_0037c46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c46c"); // 0x0037c46c
extern "C" u32 __h18_call_0037c490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c490"); // 0x0037c490
extern "C" u32 __h18_call_0037cc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037cc10"); // 0x0037cc10
extern "C" u32 __h18_call_0037d3cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037d3cc"); // 0x0037d3cc
extern "C" u32 __h18_call_0038c248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038c248"); // 0x0038c248
extern "C" u32 __h18_call_00399e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00399e20"); // 0x00399e20
extern "C" u32 __h18_call_0039fa54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fa54"); // 0x0039fa54
extern "C" u32 __h18_call_0039fa68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fa68"); // 0x0039fa68
extern "C" u32 __h18_call_0039fa7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fa7c"); // 0x0039fa7c
extern "C" u32 __h18_call_003b9e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9e20"); // 0x003b9e20
extern "C" u32 __h18_call_003bb840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003bb840"); // 0x003bb840
extern "C" u32 __h18_call_003eb294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003eb294"); // 0x003eb294
extern "C" u32 __h18_call_003f7514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f7514"); // 0x003f7514


// Batch 34 A: exact ARM encodings; complete instruction coverage and terminal returns.

// DECOMP_FUNC(0x003a0d94, 228)
extern "C" u32 __h18_lift_003a0d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0d94");
extern "C" u32 __h18_lift_003a0d94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0e30; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a0e08; }
    r5 = (r4) + (0x3c8u);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0e08; }
    r0 = _cfg_rd32((r4 + 0x860u));
    r5 = 0x0u;
    r6 = 0xfu;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a0e48; case 1u: goto L_003a0e48; case 2u: goto L_003a0e48; case 3u: goto L_003a0e48; case 4u: goto L_003a0e48; case 5u: goto L_003a0e48; case 6u: goto L_003a0e48; case 7u: goto L_003a0e5c; case 8u: goto L_003a0e68; default: break; } }
L_003a0e08:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a0e30:;
    r1 = 0x0u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a0e48:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a0e08; }
L_003a0e5c:;
    _cfg_wr32((r4 + 0x4u), r6);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a0e68:;
    r4 = (r4) + (0x4u);
    r0 = 0x10u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00362e38, 232)
extern "C" u32 __h18_lift_00362e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00362e38");
extern "C" u32 __h18_lift_00362e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0xd0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00362ef8; }
    r4 = _cfg_rd32((r6 + 0x8u));
    r8 = (r5) + (0x20u);
    r0 = (r4) + (0x20u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0x30u);
    r1 = (r4) + (0x54u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r5) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = (r5) + (0x54u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r5) + (0x84u);
    r1 = (r4) + (0x84u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xb4u));
    r8 = (r5) + (0xb8u);
    _cfg_wr8((r5 + 0xb4u), r0);
    r0 = _cfg_rd16((r4 + 0xb5u));
    _cfg_wr16((r5 + 0xb5u), r0);
    r0 = _cfg_rd8((r4 + 0xb7u));
    _cfg_wr8((r5 + 0xb7u), r0);
    r0 = (r4) + (0xb8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd32((r4 + 0xc8u));
    _cfg_wr32((r5 + 0xc8u), r0);
    r0 = _cfg_rd8((r4 + 0xccu));
    _cfg_wr8((r5 + 0xccu), r0);
    r0 = _cfg_rd16((r4 + 0xcdu));
    _cfg_wr16((r5 + 0xcdu), r0);
    r0 = _cfg_rd8((r4 + 0xcfu));
    _cfg_wr8((r5 + 0xcfu), r0);
L_00362ef8:;
    _cfg_wr32((r6 + 0x148u), r5);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r0) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (r6) + (0x14cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r6 + 0x16cu), r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037ca7c, 232)
extern "C" u32 __h18_lift_0037ca7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ca7c");
extern "C" u32 __h18_lift_0037ca7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r8 = (r0) + (0x1cu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r5 = _cfg_rd32((r0 + 0x44u));
    r7 = _cfg_rd32((r0 + 0x3cu));
    s[16] = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd8((r5 + 0x4du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037cb58; }
    r0 = __h18_call_002bb1bc(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x14u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x2cu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037cb10; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0037cb34; }
L_0037cae0:;
    _cfg_wr8((r4 + 0x14u), r0);
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r6;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r6;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002bb0b4(r0, r1, r2, r3);
L_0037cb10:;
    _cfg_wr32(sp, s[16]);
    r3 = r7;
    r2 = r8;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0037cc10(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0037cae0;
L_0037cb34:;
    _cfg_wr32(sp, s[16]);
    r3 = r7;
    r2 = r8;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0037d3cc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0037cae0;
L_0037cb58:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c2e94, 232)
extern "C" u32 __h18_lift_003c2e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2e94");
extern "C" u32 __h18_lift_003c2e94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r5) + (0x10u);
    if (Z) { goto L_003c2f10; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
L_003c2eb0:;
    r4 = r0;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r5) + (0x10u);
    if (Z) { goto L_003c2f24; }
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
L_003c2ec8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = (r4) - (0x1u); }
    if (!Z && (N == V)) { goto L_003c2efc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { goto L_003c2efc; }
    r1 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r2) - (0x1u); }
    if (!Z && (N == V)) { r4 = (r1) - (r2); }
    if (Z || (N != V)) { r4 = 0x0u; }
    if (Z || (N != V)) { r0 = (r1) - (0x1u); }
L_003c2efc:;
    r1 = _cfg_rd8(r5);
    r6 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c2f50; }
    goto L_003c2f38;
L_003c2f10:;
    /* nop */
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c2eb0;
L_003c2f24:;
    /* nop */
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c2ec8;
L_003c2f38:;
    r1 = r4;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_003c2f50:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c2f78; }
    r1 = r4;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_0022a60c(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r5) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00299558(r0, r1, r2, r3);
L_003c2f78:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6c6c, 232)
extern "C" u32 __h18_lift_003f6c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6c6c");
extern "C" u32 __h18_lift_003f6c6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_003f6d2c; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_003b05cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x46u, N, Z, C, V);
    if (Z) { r0 = 0xcu; }
    if (Z) { goto L_003f6d30; }
    if (!Z && (N == V)) { goto L_003f6d08; }
    (void)_cfg_sub_f(r0, 0x41u, N, Z, C, V);
    if (Z) { goto L_003f6d34; }
    if (!Z && (N == V)) { goto L_003f6cdc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_003f6d30; }
    if (!Z && (N == V)) { goto L_003f6cc4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f6d30; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_003f6d30; }
    goto L_003f6d34;
L_003f6cc4:;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x11u; }
    if (Z) { goto L_003f6d30; }
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (!Z) { goto L_003f6d34; }
    goto L_003f6d2c;
L_003f6cdc:;
    (void)_cfg_sub_f(r0, 0x42u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_003f6d30; }
    (void)_cfg_sub_f(r0, 0x43u, N, Z, C, V);
    if (Z) { goto L_003f6d3c; }
    (void)_cfg_sub_f(r0, 0x44u, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { goto L_003f6d30; }
    (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V);
    if (!Z) { goto L_003f6d34; }
    goto L_003f6d3c;
L_003f6d08:;
    (void)_cfg_sub_f(r0, 0x4cu, N, Z, C, V);
    if (N == V) { goto L_003f6d34; }
    r0 = (r0) - (0x47u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003f6d44; case 1u: goto L_003f6d4c; case 2u: goto L_003f6d3c; default: break; } }
    goto L_003f6d34;
L_003f6d2c:;
    r0 = 0x1u;
L_003f6d30:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f6d34:;
    r0 = 0x4u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f6d3c:;
    r0 = 0x6u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f6d44:;
    r0 = 0xeu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f6d4c:;
    r0 = 0xfu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6380, 236)
extern "C" u32 __h18_lift_003e6380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6380");
extern "C" u32 __h18_lift_003e6380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r6 = r1;
    r5 = r3;
    r7 = r0;
    r2 = 0x8u;
    r1 = sp;
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e63e8; }
    r0 = _cfg_rd32(sp);
    r12 = (r7) + (r0);
    r0 = _cfg_rd8(r12);
    _cfg_wr8(r6, r0);
    r3 = _cfg_rd8((r12 + 0x1u));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (C && !Z) { r3 = 0x2u; }
    if (C && !Z) { goto L_003e63d4; }
    r0 = (r3) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003e6454; }
L_003e63d4:;
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r1 = (r4) - (0x1u);
    r0 = (r12) + (0x1u);
    if (!Z) { goto L_003e642c; }
    goto L_003e6424;
L_003e63e8:;
    r0 = 0x7fu;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr8(r6, r0);
    if (Z) { goto L_003e6420; }
    r0 = (r4) - (0x1u);
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r2 = 0x0u;
    if (!Z) { _cfg_wr8((r0 + 0x1u), r2); r0 = (r0 + 0x1u); }
    r1 = (((r5 >> 1u)) >= 32u ? 0u : ((r1) >> (((r5 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003e6420; }
L_003e6410:;
    _cfg_wr8((r0 + 0x1u), r2);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x2u), r2);
    r0 = (r0 + 0x2u);
    if (!Z) { goto L_003e6410; }
L_003e6420:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003e6424:;
    r2 = _cfg_rd8((r0 + 0x1u));
    r0 = (r0 + 0x1u);
    _cfg_wr8((r1 + 0x1u), r2);
    r1 = (r1 + 0x1u);
L_003e642c:;
    r5 = _cfg_rd8((r0 + 0x1u));
    r2 = (r3) - (0x1u);
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003e6454; }
L_003e643c:;
    r6 = _cfg_rd8((r0 + 0x2u));
    r0 = (r0 + 0x2u);
    _cfg_wr8((r1 + 0x1u), r5);
    r5 = _cfg_rd8((r0 + 0x1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8((r1 + 0x2u), r6);
    r1 = (r1 + 0x2u);
    if (!Z) { goto L_003e643c; }
L_003e6454:;
    r0 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (N) { goto L_003e6420; }
    r1 = (r12) + (r0);
    r1 = _cfg_rd8((r1 + 0x2u));
    _cfg_wr8((r4 + r0), r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00367b24, 240)
extern "C" u32 __h18_lift_00367b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00367b24");
extern "C" u32 __h18_lift_00367b24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0xe8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00367bec; }
    r4 = _cfg_rd32((r6 + 0x8u));
    r8 = (r5) + (0x20u);
    r0 = (r4) + (0x20u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0x30u);
    r1 = (r4) + (0x54u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r5) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = (r5) + (0x54u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r5) + (0x84u);
    r1 = (r4) + (0x84u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xb4u));
    r8 = (r5) + (0xb8u);
    _cfg_wr8((r5 + 0xb4u), r0);
    r0 = _cfg_rd16((r4 + 0xb5u));
    _cfg_wr16((r5 + 0xb5u), r0);
    r0 = _cfg_rd8((r4 + 0xb7u));
    _cfg_wr8((r5 + 0xb7u), r0);
    r0 = (r4) + (0xb8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0xc8u);
    r8 = (r5) + (0xc8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0xd8u);
    r3 = (r5) + (0xd8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0xe4u));
    _cfg_wr32((r5 + 0xe4u), r0);
L_00367bec:;
    _cfg_wr32((r6 + 0x148u), r5);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r0) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (r6) + (0x14cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r6 + 0x16cu), r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e66ec, 240)
extern "C" u32 __h18_lift_003e66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e66ec");
extern "C" u32 __h18_lift_003e66ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r6 = r1;
    r4 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { r0 = 0x3u; }
    _cfg_wr8(r6, r0);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    _cfg_wr8((r6 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r6 + 0xcu), r0);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r6 + 0x10u), r0);
    goto L_003e67c4;
L_003e675c:;
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N == V) { goto L_003e67c0; }
    r1 = (r4) + ((r4 << 1u));
    r1 = (r6) + ((r1 << 4u));
    r7 = (r1) + (0x14u);
    r1 = r4;
    r0 = __h18_call_003e8858(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e67b0; }
    r0 = r8;
    r0 = __h18_call_003e8840(r0, r1, r2, r3);
    r9 = r0;
    r1 = r0;
    r2 = 0x26u;
    r0 = (r7) + (0x4u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = (r9) + (0x26u);
    r0 = (r7) + (0x2au);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
L_003e67b0:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r8;
    r0 = __h18_call_003e884c(r0, r1, r2, r3);
    _cfg_wr32(r7, r0);
L_003e67c0:;
    r4 = (r4) + (0x1u);
L_003e67c4:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e675c; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035d9f8, 244)
extern "C" u32 __h18_lift_0035d9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035d9f8");
extern "C" u32 __h18_lift_0035d9f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r5 = r1;
    r7 = (r1) + (0x4u);
    r6 = r0;
    r4 = _cfg_rd32((r1 + 0x8u));
    r8 = r2;
    r9 = 0x0u;
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_0035da3c; }
L_0035da1c:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = _cfg_rd32((r5 + 0x10u));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r4, r7, N, Z, C, V); }
    if (!Z) { goto L_0035da1c; }
L_0035da3c:;
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_0035dadc; }
    r7 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x3u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r4 = r9; }
    if (Z) { _cfg_wr32(sp, r9); }
    if (Z) { goto L_0035da88; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035c2f8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r7);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32(r7, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32(sp, r4);
L_0035da88:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dae4; }
    r1 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r5 + 0x10u));
    r0 = (r4) + (0x8u);
    r3 = 0x0u;
    r0 = __h18_call_0035c260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dae4; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = _cfg_rd32((r5 + 0x10u));
    r1 = r8;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = sp;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0035e2a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dae4; }
L_0035dadc:;
    _cfg_wr32(r6, r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035dae4:;
    _cfg_wr32(r6, r9);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036e30c, 248)
extern "C" u32 __h18_lift_0036e30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e30c");
extern "C" u32 __h18_lift_0036e30c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r7 = r0;
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r5 = (r0) | (r4);
    r0 = (r5) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N != V) { goto L_0036e3fc; }
    r1 = _cfg_rd32(r6);
    r0 = r6;
    r4 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x10u;
L_0036e35c:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r4);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0036e35c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x80000000u); }
    if (Z) { goto L_0036e3c4; }
    r0 = (r7) + (0x150u);
    r1 = sp;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    if (Z) { goto L_0036e3a4; }
    r3 = _cfg_rd32(r0);
    r1 = r2;
    r2 = r6;
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0x4u), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0036e3a4:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e3c4; }
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e3c4:;
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (N) { goto L_0036e3fc; }
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_0036e5a0(r0, r1, r2, r3);
    r0 = (r0) | (r5);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_0036e3fc; }
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_0036e404(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_0036e3fc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ba85c, 248)
extern "C" u32 __h18_lift_003ba85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ba85c");
extern "C" u32 __h18_lift_003ba85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_003ba93c; }
    r6 = 0x44ea00u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003ba8d4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_003ba8d4:;
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = (r5) + (0x9cu); }
    if (N == V) { r0 = __h18_call_003bb99c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003ba928; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_003ba928:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
L_003ba93c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c2d9c, 248)
extern "C" u32 __h18_lift_003c2d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2d9c");
extern "C" u32 __h18_lift_003c2d9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_003c2e28; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
L_003c2db8:;
    r5 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_003c2e3c; }
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
L_003c2dd0:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x4u));
    r3 = (r1) - (r2);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r5) + (0x1u); }
    if (!Z && (N == V)) { goto L_003c2e14; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r2) - (0x1u); }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r3, r0, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_003c2e10; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { r1 = (r1) - (0x1u); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (N == V) { r5 = 0x0u; }
    if (N == V) { r0 = r5; }
    if (N == V) { goto L_003c2e14; }
L_003c2e10:;
    r0 = (r0) + (0x1u);
L_003c2e14:;
    r1 = _cfg_rd8(r4);
    r6 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c2e68; }
    goto L_003c2e50;
L_003c2e28:;
    /* nop */
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c2db8;
L_003c2e3c:;
    /* nop */
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c2dd0;
L_003c2e50:;
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_003c2e68:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c2e90; }
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0022a60c(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r4) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00299558(r0, r1, r2, r3);
L_003c2e90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00370274, 252)
extern "C" u32 __h18_lift_00370274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00370274");
extern "C" u32 __h18_lift_00370274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = r1;
    r0 = _cfg_rd32(r1);
    r2 = 0x4u;
    r1 = 0x4cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = r0; }
    if (Z) { goto L_00370358; }
    r2 = 0x4cu;
    r1 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = (r5) + (0x8u);
    r7 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r7; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003702ec; }
    r0 = r6;
    r0 = __h18_call_0036edd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037035c; }
    r1 = (r4) + (0x8u);
    r0 = (r0) - (r1);
    _cfg_wr32((r4 + 0x8u), r0);
L_003702ec:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r5 = (r5 + 0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0) + (r5); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037030c; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    if (Z) { r7 = 0x0u; }
L_0037030c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370354; }
    r0 = _cfg_rd32(r6);
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037035c; }
    { u32 _b = r7;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (r4) + (0xcu);
    r2 = (r0) - (r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = (r0) + (0x4u);
    r1 = (r4) - (r0);
    _cfg_wr32((r4 + 0xcu), r2);
    _cfg_wr32(r0, r1);
L_00370354:;
    r0 = r4;
L_00370358:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0037035c:;
    r0 = r4;
    r1 = r6;
    r0 = __h18_call_00370454(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x003f9f60, 252)
extern "C" u32 __h18_lift_003f9f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9f60");
extern "C" u32 __h18_lift_003f9f60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[1] = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd16(r0);
    r1 = r0;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r12 = (r0) + (0x8u);
    r2 = (r0) + ((r3 << 4u));
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r0 = r12; }
    if (!Z && (N == V)) { goto L_003fa018; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r2 - 0x8u));
    r0 = (r2) - (0x8u);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003fa018; }
    r0 = (r3) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    s[1] = s[0];
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x8u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f9ffc; }
L_003f9fe0:;
    s[2] = s[0];
    r0 = (r0) - (0x10u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9fe0; }
    goto L_003fa018;
L_003f9ffc:;
    s[2] = s[0];
    r0 = (r0) + (0x10u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9ffc; }
    r0 = (r0) - (0x10u);
L_003fa018:;
    r1 = (r2) - (0x8u);
    s[5] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { s[0] = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_003fa058; }
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[6] = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) + (0x14u);
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = s[6];
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
L_003fa058:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360048, 260)
extern "C" u32 __h18_lift_00360048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00360048");
extern "C" u32 __h18_lift_00360048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = (r0) + (0x10u);
    r4 = r1;
    r7 = r2;
    r6 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r4) + (0x24u);
    r3 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r0;
    r12 = (r0) | (r2); _cfg_logic_f(r12, N, Z);
    if (Z) { _cfg_wr32((r5 + 0x4u), r3); }
    if (Z) { _cfg_wr32((r5 + 0x8u), r3); }
    if (Z) { goto L_003600b0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00360098; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x24u), r1);
    if (Z) { _cfg_wr32((r5 + 0x4u), r2); }
L_00360098:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003600b0; }
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x28u), r1);
    if (Z) { _cfg_wr32((r5 + 0x8u), r0); }
L_003600b0:;
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00360108; }
L_003600bc:;
    r0 = _cfg_rd32((r1 + 0x20u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003600e8; }
    r0 = _cfg_rd32((r1 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (!Z) { _cfg_wr32((r0 + 0x28u), r4); }
    if (Z) { _cfg_wr32((r4 + 0x24u), r3); }
    if (Z) { _cfg_wr32((r5 + 0x4u), r4); }
    _cfg_wr32((r1 + 0x24u), r4);
    goto L_00360118;
L_003600e8:;
    r0 = _cfg_rd32((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r0; }
    if (!Z) { goto L_003600bc; }
    r0 = (r4) + (0x24u);
    _cfg_wr32((r1 + 0x28u), r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_00360114;
L_00360108:;
    _cfg_wr32((r4 + 0x24u), r3);
    _cfg_wr32((r5 + 0x4u), r4);
    _cfg_wr32((r4 + 0x28u), r3);
L_00360114:;
    _cfg_wr32((r5 + 0x8u), r4);
L_00360118:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00360140; }
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = 0x4ead10u;
    return __h18_call_003602b4(r0, r1, r2, r3);
L_00360140:;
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

// DECOMP_FUNC(0x003f9c5c, 260)
extern "C" u32 __h18_lift_003f9c5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9c5c");
extern "C" u32 __h18_lift_003f9c5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[1] = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd16(r0);
    r1 = r0;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r12 = (r0) + (0x8u);
    r2 = (r3) + ((r3 << 1u));
    r2 = (r0) + ((r2 << 2u));
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r0 = r12; }
    if (!Z && (N == V)) { goto L_003f9d1c; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r2 - 0x4u));
    r0 = (r2) - (0x4u);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9d1c; }
    r0 = (r3) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    s[1] = s[0];
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 2u));
    r0 = (r0) + (0x8u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f9d00; }
L_003f9ce4:;
    s[1] = s[0];
    r0 = (r0) - (0xcu);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9ce4; }
    goto L_003f9d1c;
L_003f9d00:;
    s[2] = s[0];
    r0 = (r0) + (0xcu);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9d00; }
    r0 = (r0) - (0xcu);
L_003f9d1c:;
    r1 = (r2) - (0x4u);
    s[5] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { s[0] = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_003f9d5c; }
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[6] = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) + (0x10u);
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = s[6];
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
L_003f9d5c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0033ff9c, 264)
extern "C" u32 __h18_lift_0033ff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0033ff9c");
extern "C" u32 __h18_lift_0033ff9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00340014; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00340014; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x2u;
    r0 = (((r0 << 21u)) >= 32u ? 0u : ((r0) << (((r0 << 21u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V); }
    if (!Z) { r0 = 0x2u; }
    if (!Z) { goto L_00340018; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00340080; case 1u: goto L_00340080; case 2u: goto L_00340080; case 3u: goto L_0034001c; case 4u: goto L_0034001c; case 5u: goto L_00340080; case 6u: goto L_00340080; case 7u: goto L_0034001c; case 8u: goto L_0034001c; case 9u: goto L_0034001c; case 10u: goto L_00340080; default: break; } }
    goto L_0034001c;
L_00340014:;
    r0 = 0x1u;
L_00340018:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0034001c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_00340080; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00340088; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00340080; case 1u: goto L_00340080; case 2u: goto L_00340088; case 3u: goto L_00340080; case 4u: goto L_00340080; case 5u: goto L_00340080; case 6u: goto L_00340080; case 7u: goto L_00340088; case 8u: goto L_00340080; default: break; } }
    goto L_00340088;
L_00340080:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00340088:;
    r2 = r4;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0023db14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00362934, 272)
extern "C" u32 __h18_lift_00362934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00362934");
extern "C" u32 __h18_lift_00362934(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x100u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00362a1c; }
    r4 = _cfg_rd32((r6 + 0x8u));
    r8 = (r5) + (0x20u);
    r0 = (r4) + (0x20u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0x30u);
    r1 = (r4) + (0x54u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r5) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = (r5) + (0x54u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r5) + (0x84u);
    r1 = (r4) + (0x84u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xb4u));
    r8 = (r5) + (0xbcu);
    _cfg_wr8((r5 + 0xb4u), r0);
    r0 = _cfg_rd16((r4 + 0xb5u));
    _cfg_wr16((r5 + 0xb5u), r0);
    r0 = _cfg_rd8((r4 + 0xb7u));
    _cfg_wr8((r5 + 0xb7u), r0);
    r0 = _cfg_rd32((r4 + 0xb8u));
    _cfg_wr32((r5 + 0xb8u), r0);
    r0 = (r4) + (0xbcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0xccu);
    r8 = (r5) + (0xccu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0xdcu);
    r3 = (r5) + (0xdcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0xe8u);
    r3 = (r5) + (0xe8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0xf4u));
    _cfg_wr32((r5 + 0xf4u), r0);
    { u32 _a = (r4 + 0xf8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0xf8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00362a1c:;
    _cfg_wr32((r6 + 0x148u), r5);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r0) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (r6) + (0x14cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r6 + 0x16cu), r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034e230, 276)
extern "C" u32 __h18_lift_0034e230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e230");
extern "C" u32 __h18_lift_0034e230(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r4 = r0;
L_0034e23c:;
    r0 = (~(0x0u));
    r3 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = 0x2u;
    r1 = (r4) + (0x54u);
    r3 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_003575b4(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034e33c; }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    r0 = (0x40000u) - (r0);
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (C) { goto L_0034e2ac; }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0034e23c;
L_0034e2ac:;
    { u32 _a = (r4 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = _cfg_sub_f(r0, r2, N, Z, C, V);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r5, 0x10000u, N, Z, C, V);
    if (C && !Z) { r5 = 0x10000u; }
    r2 = 0x40000u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r0 = _cfg_sub_f(0x40000u, r2, N, Z, C, V);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    r6 = _cfg_rd32((r4 + 0x38u));
    if (C && !Z) { r5 = r0; }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = 0x40000u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = (r2) + (r0);
    r0 = _cfg_rd32(r6);
    r2 = r5;
    r3 = _cfg_rd32((r0 + 0x2cu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r6 = r0;
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_add_f(r0, r6, N, Z, C, V);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0034e23c;
L_0034e33c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00394338, 276)
extern "C" u32 __h18_lift_00394338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394338");
extern "C" u32 __h18_lift_00394338(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x900u);
    r2 = _cfg_rd8((r0 + 0xafu));
    r1 = _cfg_rd8s((r0 + 0xacu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039435c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00394378; }
    goto L_00394368;
L_0039435c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_00394378; }
L_00394368:;
    r0 = _cfg_rd8((r0 + 0xadu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { r0 = 0x1u; }
L_00394378:;
    return r0;
    r2 = 0x0u;
    r1 = (r0) + (0x9a0u);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x1cu);
    r3 = r2;
    r0 = (r0) + (0x800u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r5 = r2;
    r0 = (r0) + (0x1bcu);
    r0 = __h18_call_0038c248(r0, r1, r2, r3);
    r4 = (r0) - (0x800u);
    r4 = (r4) - (0x1bcu);
    r1 = 0x80u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x100u;
    r0 = (r4) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x800u;
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = 0x1u;
    r1 = 0x7b2u;
    r2 = r3;
    r0 = (sp) + (0x10u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32((sp + 0x8u), r5);
    _cfg_wr32((sp + 0xcu), r5);
    r0 = __h18_call_002b5b94(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r4 + 0x9a0u), r0);
    _cfg_wr32((r4 + 0x9a4u), r1);
    _cfg_wr8((r4 + 0x9acu), r5);
    _cfg_wr8((r4 + 0x9adu), r5);
    _cfg_wr8((r4 + 0x9aeu), r5);
    _cfg_wr8((r4 + 0x9afu), r5);
    _cfg_wr8((r4 + 0x9b0u), r5);
    _cfg_wr8((r4 + 0x9b1u), r5);
    _cfg_wr8((r4 + 0x9b2u), r5);
    _cfg_wr8((r4 + 0x9b3u), r5);
    sp = (sp) + (0x1cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e9084, 280)
extern "C" u32 __h18_lift_003e9084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9084");
extern "C" u32 __h18_lift_003e9084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r7 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32(r0);
    r8 = 0x0u;
    r6 = _cfg_rd32(r0);
    _cfg_logic_f((r6) & (0x10u), N, Z);
    if (!Z) { goto L_003e90dc; }
    s[0] = s[16];
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e90d4; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e90d4:;
    _cfg_wr32(r5, s[0]);
    r4 = (r4) | (0x1u);
L_003e90dc:;
    _cfg_logic_f((r6) & (0x20u), N, Z);
    if (!Z) { goto L_003e9118; }
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { goto L_003e9110; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9110:;
    _cfg_wr32((r5 + 0x4u), s[0]);
    r4 = (r4) | (0x2u);
L_003e9118:;
    _cfg_logic_f((r6) & (0x40u), N, Z);
    if (!Z) { goto L_003e9154; }
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { goto L_003e914c; }
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e914c:;
    _cfg_wr32((r5 + 0x8u), s[0]);
    r4 = (r4) | (0x4u);
L_003e9154:;
    _cfg_logic_f((r6) & (0x80u), N, Z);
    if (!Z) { goto L_003e9190; }
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x18u)); }
    if (!Z) { goto L_003e9188; }
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0 + 0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9188:;
    _cfg_wr32((r5 + 0xcu), s[0]);
    r4 = (r4) | (0x8u);
L_003e9190:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x0034bda0, 288)
extern "C" u32 __h18_lift_0034bda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034bda0");
extern "C" u32 __h18_lift_0034bda0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    sp = (sp) - (0x14u);
    r4 = r1;
    r0 = r1;
    r0 = __h18_call_002b77b8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r4;
    r0 = __h18_call_00365038(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r2 = sp;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r1 = 0x4000u;
    r0 = r4;
    r0 = __h18_call_003e2ffc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r4 + 0xacu));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    _cfg_wr32((r4 + 0xb8u), r1);
    r1 = _cfg_rd32((r4 + 0xa4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0034be7c; }
    _cfg_wr32((r4 + 0xa4u), r0);
    s[1] = 0x0u;
    s[0] = _cfg_rd32((r0 + 0x294u));
    r3 = 0x4720f0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32(r3, r0); }
    if (Z) { goto L_0034be7c; }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = (r0 << 1u);
    if (!Z) { r1 = 0x800000u; }
    r12 = (r2 >> 24u);
    r2 = (r0 << 9u);
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r2 = (r2 >> 9u);
    if (Z) { r2 = (r2 >> 7u); }
    if (Z) { goto L_0034be6c; }
    r0 = _cfg_sub_f(r12, 0x40u, N, Z, C, V);
    r2 = (r2 >> 7u);
    if (N) { goto L_0034be78; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7f0000u; }
    if (!Z && (N == V)) { goto L_0034be78; }
L_0034be6c:;
    r12 = (r0) & (0x7fu);
    r0 = (r2) | (r1);
    r1 = (r0) | ((r12 << 16u));
L_0034be78:;
    _cfg_wr32(r3, r1);
L_0034be7c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = _cfg_rd32((r4 + 0xa4u));
    r0 = r4;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002a4bac(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x14u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

// DECOMP_FUNC(0x0036725c, 288)
extern "C" u32 __h18_lift_0036725c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036725c");
extern "C" u32 __h18_lift_0036725c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x8u));
    r8 = r5;
    r2 = _cfg_rd32((r4 + 0x1cu));
    { u32 _a = (r4 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00367360; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (((r0 << 1u)) >= 32u ? 0u : ((r5) << (((r0 << 1u)) & 31u))); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00367360; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367378; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00367378; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x1cu);
    r6 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_00367328; }
L_003672fc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_003672fc; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_00367328:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367344; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367344:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r6);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x24u), r0);
L_00367360:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x20u), r0);
L_00367378:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003674d4, 288)
extern "C" u32 __h18_lift_003674d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003674d4");
extern "C" u32 __h18_lift_003674d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x8u));
    r8 = r5;
    r2 = _cfg_rd32((r4 + 0xccu));
    { u32 _a = (r4 + 0xd0u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_003675d8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (((r0 << 1u)) >= 32u ? 0u : ((r5) << (((r0 << 1u)) & 31u))); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003675d8; }
    r0 = _cfg_rd32((r4 + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003675f0; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003675f0; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0xccu);
    r6 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_003675a0; }
L_00367574:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00367574; }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r1 = _cfg_rd32((r4 + 0xccu));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_003675a0:;
    r1 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003675bc; }
    r0 = _cfg_rd32((r4 + 0xc8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003675bc:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0xd0u), r0);
    _cfg_wr32((r4 + 0xccu), r6);
    r0 = _cfg_rd32((r4 + 0xd4u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xd4u), r0);
L_003675d8:;
    r0 = _cfg_rd32((r4 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0xd0u), r0);
L_003675f0:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039ff60, 288)
extern "C" u32 __h18_lift_0039ff60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0039ff60");
extern "C" u32 __h18_lift_0039ff60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1;
    r7 = r0;
    r5 = _cfg_rd16(r0);
    r4 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0039ffc0; case 1u: goto L_0039ffd4; case 2u: goto L_0039ffac; case 3u: goto L_0039ffac; case 4u: goto L_0039ffac; case 5u: goto L_0039ffac; case 6u: goto L_0039ffac; case 7u: goto L_0039ffac; case 8u: goto L_0039ffac; default: break; } }
    goto L_0039ffe4;
L_0039ffac:;
    r0 = r5;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0xa6u));
    /* nop/hint */
    goto L_0039ffe4;
L_0039ffc0:;
    r0 = r5;
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r4 = _cfg_rd8((r0 + 0x55u));
    /* nop/hint */
    goto L_0039ffe4;
L_0039ffd4:;
    r0 = r5;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x70u));
    r4 = (r0) & (0xffu);
L_0039ffe4:;
    r8 = _cfg_rd16(r6);
    r5 = 0x0u;
    r0 = r8;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a0038; case 1u: goto L_003a004c; case 2u: goto L_003a0024; case 3u: goto L_003a0024; case 4u: goto L_003a0024; case 5u: goto L_003a0024; case 6u: goto L_003a0024; case 7u: goto L_003a0024; case 8u: goto L_003a0024; default: break; } }
    goto L_003a005c;
L_003a0024:;
    r0 = r8;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r5 = _cfg_rd16((r0 + 0xa6u));
    /* nop/hint */
    goto L_003a005c;
L_003a0038:;
    r0 = r8;
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r5 = _cfg_rd8((r0 + 0x55u));
    /* nop/hint */
    goto L_003a005c;
L_003a004c:;
    r0 = r8;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x70u));
    r5 = (r0) & (0xffu);
L_003a005c:;
    r0 = _cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_003a007c; }
    r0 = r7;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a007c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a0380, 288)
extern "C" u32 __h18_lift_003a0380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0380");
extern "C" u32 __h18_lift_003a0380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1;
    r7 = r0;
    r5 = _cfg_rd16(r0);
    r4 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a03e0; case 1u: goto L_003a03f4; case 2u: goto L_003a03cc; case 3u: goto L_003a03cc; case 4u: goto L_003a03cc; case 5u: goto L_003a03cc; case 6u: goto L_003a03cc; case 7u: goto L_003a03cc; case 8u: goto L_003a03cc; default: break; } }
    goto L_003a0404;
L_003a03cc:;
    r0 = r5;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0xa6u));
    /* nop/hint */
    goto L_003a0404;
L_003a03e0:;
    r0 = r5;
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r4 = _cfg_rd8((r0 + 0x55u));
    /* nop/hint */
    goto L_003a0404;
L_003a03f4:;
    r0 = r5;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x70u));
    r4 = (r0) & (0xffu);
L_003a0404:;
    r8 = _cfg_rd16(r6);
    r5 = 0x0u;
    r0 = r8;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a0458; case 1u: goto L_003a046c; case 2u: goto L_003a0444; case 3u: goto L_003a0444; case 4u: goto L_003a0444; case 5u: goto L_003a0444; case 6u: goto L_003a0444; case 7u: goto L_003a0444; case 8u: goto L_003a0444; default: break; } }
    goto L_003a047c;
L_003a0444:;
    r0 = r8;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r5 = _cfg_rd16((r0 + 0xa6u));
    /* nop/hint */
    goto L_003a047c;
L_003a0458:;
    r0 = r8;
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r5 = _cfg_rd8((r0 + 0x55u));
    /* nop/hint */
    goto L_003a047c;
L_003a046c:;
    r0 = r8;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x70u));
    r5 = (r0) & (0xffu);
L_003a047c:;
    r0 = _cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { goto L_003a049c; }
    r0 = r7;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a049c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8fcc, 288)
extern "C" u32 __h18_lift_003a8fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a8fcc");
extern "C" u32 __h18_lift_003a8fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a90e8; }
    r0 = (r4) + (0x96u);
    r0 = __h18_call_0022df64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a90e8; }
    r0 = _cfg_rd8((r4 + 0x5a4u));
    r6 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a9018; }
    r0 = __h18_call_002879c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a90e8; }
L_003a9018:;
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2eu; }
    if (Z) { goto L_003a9054; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x46u; }
    if (!Z) { goto L_003a9058; }
L_003a9054:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_003a9058:;
    r0 = _cfg_rd16((r6 + 0xa8u));
    r5 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a90dc; }
    r6 = (r5) + (0x400u);
    r6 = (r6) + (0x1a8u);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r4 = _cfg_rd16((r0 + 0x4u));
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a90e8; }
    r0 = (r5) + (0xa500u);
    r1 = _cfg_rd16((r0 + 0xb0u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_003a90e8; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr16((r0 + 0xb0u), r4);
    if (Z) { goto L_003a90dc; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r1 = 0x1u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_0029d924(r0, r1, r2, r3);
L_003a90dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return __h18_call_0029e260(r0, r1, r2, r3);
L_003a90e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380530, 292)
extern "C" u32 __h18_lift_00380530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380530");
extern "C" u32 __h18_lift_00380530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00380598; }
    r5 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00380598; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x1cu);
    r3 = 0x2u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r5;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002af648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00380584; }
    r12 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003805f0; }
L_00380584:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = r5;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_00235e08(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x38u), r0);
L_00380598:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r0) + (0xcu); }
    if (Z) { r3 = 0x0u; }
    { u32 _a = (r4 + 0x38u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0037c15c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038062c; }
    r0 = (r4) + (0x1cu);
    r1 = (r4) + (0x38u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xcu);
    r0 = __h18_call_0037b94c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0038060c; }
    r12 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038060c; }
L_003805f0:;
    r3 = _cfg_rd32((r4 + 0x28u));
    r2 = 0x0u;
    sp = (sp) + (0x4u);
    r1 = r2;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = r2;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_0038060c:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r0) + (0xcu); }
    if (Z) { r3 = 0x0u; }
    { u32 _a = (r4 + 0x38u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0037c15c(r0, r1, r2, r3);
    r2 = r0;
L_0038062c:;
    r12 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00380650; }
    { u32 _a = (r4 + 0x28u); u32 _wb = (r4 + 0x28u); r3 = _cfg_rd32(_a); r4 = _wb; }
    r0 = 0x1u;
    r1 = _cfg_rd32((r4 + 0x10u));
    sp = (sp) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00380650:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00387d64, 292)
extern "C" u32 __h18_lift_00387d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00387d64");
extern "C" u32 __h18_lift_00387d64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    sp = (sp) - (0x8u);
    r1 = 0x0u;
    r0 = __h18_call_002a13d0(r0, r1, r2, r3);
    r4 = r0;
    r2 = r5;
    r1 = (r5) + (0x8u);
    r0 = sp;
    r0 = __h18_call_00354818(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    r6 = 0x64u;
    if (Z) { goto L_00387e10; }
    r0 = (r4) + (0x4u);
    _cfg_wr8(r4, r6);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc8813894u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00387de8; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc8813887u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00387de8; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9413915u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00387df8; }
L_00387de8:;
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c583c(r0, r1, r2, r3);
L_00387df8:;
    r1 = 0x6au;
    r0 = 0x96u;
    _cfg_wr8(r4, r1);
    _cfg_wr32((r4 + 0x10u), r0);
L_00387e08:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00387e10:;
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r2 = (r0) + (0x18u);
    r1 = (r0) + (0x28u);
    r0 = sp;
    r0 = __h18_call_00234b30(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { _cfg_wr8(r4, r6); }
    if (!Z) { goto L_00387e08; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_00234b08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) | (0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f73b8, 296)
extern "C" u32 __h18_lift_003f73b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f73b8");
extern "C" u32 __h18_lift_003f73b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r12 = 0x1u;
    r4 = _cfg_rd8((r1 + 0x4u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_003f73e8; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_003f73f8; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { goto L_003f7410; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!Z) { goto L_003f74d8; }
    goto L_003f74c0;
L_003f73e8:;
    r1 = _cfg_rd32(r2);
    _cfg_wr8((r0 + 0x4u), r12);
    _cfg_wr32(r0, r1);
    goto L_003f74d8;
L_003f73f8:;
    r1 = _cfg_rd16((r1 + 0x6u));
    r2 = _cfg_rd32(r2);
    r3 = 0x2u;
    _cfg_wr8((r0 + 0x4u), r3);
    _cfg_wr16((r0 + 0x6u), r1);
    goto L_003f74d4;
L_003f7410:;
    r2 = _cfg_rd32(r2);
    r12 = 0x3u;
    _cfg_wr8((r0 + 0x4u), r12);
    _cfg_wr32(r0, r2);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r4 = (r0) + (0x8u);
    r6 = (r1) + (0x8u);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r3);
    if (Z) { goto L_003f7470; }
    r5 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_003f7464; }
L_003f7444:;
    r1 = r5;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003f7444; }
L_003f7464:;
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr32(r4, r4);
    _cfg_wr32((r4 + 0x4u), r4);
L_003f7470:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x8u), r0);
    r5 = _cfg_rd32((r6 + 0x4u));
L_003f747c:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_003f74d8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003f74dc; }
    r2 = _cfg_rd32(r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r5 = _cfg_rd32((r5 + 0x4u));
    goto L_003f747c;
L_003f74c0:;
    r1 = _cfg_rd8((r1 + 0x6u));
    r2 = _cfg_rd32(r2);
    r3 = 0x4u;
    _cfg_wr8((r0 + 0x4u), r3);
    _cfg_wr8((r0 + 0x6u), r1);
L_003f74d4:;
    _cfg_wr32(r0, r2);
L_003f74d8:;
    r0 = 0x1u;
L_003f74dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035d580, 300)
extern "C" u32 __h18_lift_0035d580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d580");
extern "C" u32 __h18_lift_0035d580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, r9);
    _cfg_wr32(sp + 36u, r10);
    _cfg_wr32(sp + 40u, r11);
    _cfg_wr32(sp + 44u, lr);
    sp = (sp) - (0x10u);
    r1 = r0;
    r6 = r0;
    r0 = sp;
    r11 = r2;
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d6a0; }
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd16((r0 + 0xau));
    r0 = __h18_call_00238be8(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r11);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d6a0; }
    r2 = _cfg_rd32(sp);
    r1 = (sp) + (0x8u);
    r0 = (r0) + (0x8u);
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd32(r6);
    r2 = _cfg_rd16((r2 + 0xau));
    r0 = __h18_call_003f7514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (!Z) { r10 = r7; }
    if (Z) { goto L_0035d67c; }
L_0035d600:;
    r9 = (r8) + ((r7 << 1u));
    r0 = _cfg_rd16((r9 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d67c; }
    r0 = _cfg_rd32(r11);
    r1 = 0x2u;
    r5 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r4 = r10; }
    if (Z) { goto L_0035d64c; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
L_0035d64c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r4);
    if (Z) { goto L_0035d6a0; }
    r0 = _cfg_rd32(sp);
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0xcu), r0);
    r2 = _cfg_rd16((r9 + 0x2u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_003f7514(r0, r1, r2, r3);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0035d600; }
L_0035d67c:;
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32(sp);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035d6a0:;
    sp = (sp) + (0x1cu);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bcc8, 300)
extern "C" u32 __h18_lift_0037bcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bcc8");
extern "C" u32 __h18_lift_0037bcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = r1;
    r0 = _cfg_rd32(r0);
    r6 = r2;
    r2 = 0x0u;
    sp = (sp) - (0xa8u);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x40u));
    r1 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r3 = _cfg_rd32(r4);
    r5 = (sp) + (0x5fu);
    r1 = (r5) & ~(0x1fu);
    r2 = 0x40u;
    r0 = _cfg_rd32(r3);
    r12 = _cfg_rd32((r0 + 0x24u));
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (!Z) { goto L_0037bd94; }
    r5 = (r5) & ~(0x1fu);
    r0 = (sp) + (0xa0u);
    r0 = __h18_call_00150e28(r0, r1, r2, r3);
    r1 = r5;
    r0 = (sp) + (0xa0u);
    r0 = __h18_call_003e70c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037bd98; }
    r0 = r5;
    r0 = __h18_call_003e68fc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r5;
    r0 = __h18_call_003e6884(r0, r1, r2, r3);
    r5 = (r8) + (r0);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (C && !Z) { goto L_0037bd94; }
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x40u));
    r1 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x24u));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0037bda0; }
L_0037bd94:;
    r0 = 0x0u;
L_0037bd98:;
    sp = (sp) + (0xa8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037bda0:;
    r1 = r7;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_0037bec4(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = (r4) + (0x4u);
    r0 = __h18_call_003e70f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037bd98; }
    r0 = _cfg_rd8((sp + 0x8u));
    r0 = __h18_call_0037b370(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0037bde8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003e6934(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0xcu), r0);
L_0037bde8:;
    sp = (sp) + (0xa8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366a58, 304)
extern "C" u32 __h18_lift_00366a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366a58");
extern "C" u32 __h18_lift_00366a58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r1 + 0xcu));
    r1 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x38u)); }
    if (!Z) { _cfg_wr32((r5 + 0x38u), r0); }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(sp, r5);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x8u));
    r8 = r5;
    r2 = _cfg_rd32((r4 + 0xbcu));
    { u32 _a = (r4 + 0xc0u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00366b6c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00366b6c; }
    r0 = _cfg_rd32((r4 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366b84; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00366b84; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0xbcu);
    r6 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_00366b34; }
L_00366b08:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00366b08; }
    r0 = _cfg_rd32((r4 + 0xc0u));
    r1 = _cfg_rd32((r4 + 0xbcu));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_00366b34:;
    r1 = _cfg_rd32((r4 + 0xbcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366b50; }
    r0 = _cfg_rd32((r4 + 0xb8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366b50:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0xc0u), r0);
    _cfg_wr32((r4 + 0xbcu), r6);
    r0 = _cfg_rd32((r4 + 0xc4u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xc4u), r0);
L_00366b6c:;
    r0 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0xc0u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0xc0u), r0);
L_00366b84:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00340790, 308)
extern "C" u32 __h18_lift_00340790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00340790");
extern "C" u32 __h18_lift_00340790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
L_003407a0:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003407c0; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00340870; }
L_003407c0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003407a0; }
    r4 = 0x0u;
    s[16] = 0x3f800000u;
L_003407d4:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340804; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_002e11bc(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x10u));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00340804:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003407d4; }
    r4 = 0x0u;
    s[16] = 0x0u;
L_00340818:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340858; }
    r0 = (r4) + ((r4 << 1u));
    s[0] = s[16];
    r0 = (r5) + ((r0 << 2u));
    s[1] = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
L_00340858:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00340818; }
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = 0x1u;
L_00340870:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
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

// DECOMP_FUNC(0x003fca6c, 312)
extern "C" u32 __h18_lift_003fca6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fca6c");
extern "C" u32 __h18_lift_003fca6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r7 = r2;
    r3 = _cfg_rd32((r1 + 0x14u));
    sp = (sp) - (0x10u);
    r4 = (sp) + (0x8u);
    r8 = r3;
    r2 = _cfg_rd32((r3 + 0x4u));
    r12 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r7); }
    if (Z) { goto L_003fcac0; }
L_003fca9c:;
    r12 = _cfg_rd32((r2 + 0x10u));
    r3 = r2;
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!C) { r2 = _cfg_rd32((r3 + 0x8u)); }
    if (C) { r2 = _cfg_rd32((r3 + 0xcu)); }
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fca9c; }
L_003fcac0:;
    r0 = _cfg_rd8((r1 + 0x1cu));
    r6 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fcb6c; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = r3;
    if (Z) { goto L_003fcb5c; }
    r12 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (Z) { goto L_003fcb6c; }
    r12 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fcb08; }
    r12 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r3 + 0xcu)); }
    if (Z) { goto L_003fcb5c; }
L_003fcb08:;
    r12 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fcb38; }
    r0 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fcb30; }
L_003fcb20:;
    r12 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fcb20; }
L_003fcb30:;
    r0 = r12;
    goto L_003fcb5c;
L_003fcb38:;
    r0 = _cfg_rd32((r3 + 0x4u));
    r8 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (!Z) { goto L_003fcb5c; }
L_003fcb48:;
    r12 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r8 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (Z) { goto L_003fcb48; }
L_003fcb5c:;
    r8 = _cfg_rd32(r7);
    r12 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (C) { goto L_003fcb88; }
L_003fcb6c:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_003fb58c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr8((r4 + 0x4u), r6);
    goto L_003fcb94;
L_003fcb88:;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr8((r4 + 0x4u), r1);
L_003fcb94:;
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00348ae4, 316)
extern "C" u32 __h18_lift_00348ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348ae4");
extern "C" u32 __h18_lift_00348ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r5 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd8((r5 + 0x200u));
    r5 = (r5 + 0x200u);
    r0 = (r0) & (0x2u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00348c1c; }
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8(r5);
    r1 = _cfg_rd8((r5 + 0x2u));
    r0 = (r0) & ~(0x2u);
    r1 = (r1) & ~(0x4u);
    r0 = (r0) | (0x1cu);
    _cfg_wr8((r5 + 0x2u), r1);
    _cfg_wr8(r5, r0);
    r0 = r4;
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00348b84; }
    r0 = r4;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00348c18; }
    r0 = (r6) + (0x800u);
    r1 = _cfg_rd16((r0 + 0x42u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x42u), r5); }
    r1 = _cfg_rd16((r0 + 0x50u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x50u), r5); }
    r1 = _cfg_rd16((r0 + 0x5eu));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x5eu), r5); }
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x6cu), r5); }
    goto L_00348c18;
L_00348b84:;
    /* nop */
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r0 = _cfg_rd16((r0 + 0x40u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_00348bec; }
    r0 = 0x840u;
    r4 = 0x500u;
    r7 = 0x1u;
    _cfg_wr16((r0 + r6), r5);
L_00348bac:;
    r6 = 0x0u;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r5 = r0;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0023df18(r0, r1, r2, r3);
    r1 = (r4) & (0x7u);
    r0 = (((r4 >> 3u)) >= 32u ? 0u : ((r0) >> (((r4 >> 3u)) & 31u)));
    r1 = (~(((r1 >= 32u) ? 0u : (r7 << (r1 & 31u)))));
    r2 = _cfg_rd8((r5 + r0));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x520u, N, Z, C, V);
    r1 = (r1) & (r2);
    _cfg_wr8((r5 + r0), r1);
    if (!C) { goto L_00348bac; }
    goto L_00348c18;
L_00348bec:;
    r0 = r4;
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00348c18; }
    r0 = r4;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_0028f15c(r0, r1, r2, r3); }
L_00348c18:;
    r0 = 0x1u;
L_00348c1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003668f8, 324)
extern "C" u32 __h18_lift_003668f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003668f8");
extern "C" u32 __h18_lift_003668f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x24u);
    r7 = r0;
    r6 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = (sp) + (0xcu);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r4 = _cfg_rd32((r7 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x4cu));
    { u32 _a = (r4 + 0x50u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_003669fc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003669fc; }
    r0 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366a14; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00366a14; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x4cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_003669c4; }
L_00366998:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00366998; }
    r0 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_003669c4:;
    r1 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003669e0; }
    r0 = _cfg_rd32((r4 + 0x48u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003669e0:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x4cu), r8);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x54u), r0);
L_003669fc:;
    r0 = _cfg_rd32((r4 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r6); }
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x50u), r0);
L_00366a14:;
    r0 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366a34; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00366a34:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003675f4, 324)
extern "C" u32 __h18_lift_003675f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003675f4");
extern "C" u32 __h18_lift_003675f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x24u);
    r7 = r0;
    r6 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = (sp) + (0xcu);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r4 = _cfg_rd32((r7 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x5cu));
    { u32 _a = (r4 + 0x60u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_003676f8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003676f8; }
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367710; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00367710; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x5cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_003676c0; }
L_00367694:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00367694; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_003676c0:;
    r1 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003676dc; }
    r0 = _cfg_rd32((r4 + 0x58u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003676dc:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x5cu), r8);
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x64u), r0);
L_003676f8:;
    r0 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r6); }
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x60u), r0);
L_00367710:;
    r0 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367730; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00367730:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00324db0, 328)
extern "C" u32 __h18_lift_00324db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00324db0");
extern "C" u32 __h18_lift_00324db0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V);
    r6 = r0;
    r7 = r2;
    r5 = 0x26u;
    r4 = 0x0u;
    if (!C) { switch (r1) { case 0u: goto L_00324e60; case 1u: goto L_00324e04; case 2u: goto L_00324e0c; case 3u: goto L_00324e14; case 4u: goto L_00324e1c; case 5u: goto L_00324e24; case 6u: goto L_00324e2c; case 7u: goto L_00324e34; case 8u: goto L_00324e3c; case 9u: goto L_00324e44; case 10u: goto L_00324e4c; case 11u: goto L_00324e54; case 12u: goto L_00324e5c; default: break; } }
    goto L_00324ef0;
L_00324e04:;
    r4 = 0x3u;
    goto L_00324e60;
L_00324e0c:;
    r4 = 0x6u;
    goto L_00324e60;
L_00324e14:;
    r4 = 0x9u;
    goto L_00324e60;
L_00324e1c:;
    r4 = 0xcu;
    goto L_00324e60;
L_00324e24:;
    r4 = 0xfu;
    goto L_00324e60;
L_00324e2c:;
    r4 = 0x12u;
    goto L_00324e60;
L_00324e34:;
    r4 = 0x15u;
    goto L_00324e60;
L_00324e3c:;
    r4 = 0x18u;
    goto L_00324e60;
L_00324e44:;
    r4 = 0x1bu;
    goto L_00324e60;
L_00324e4c:;
    r4 = 0x1eu;
    goto L_00324e60;
L_00324e54:;
    r4 = 0x21u;
    goto L_00324e60;
L_00324e5c:;
    r4 = 0x24u;
L_00324e60:;
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r4 = (r4) + (0x1u); }
    if (Z) { goto L_00324e74; }
    (void)_cfg_sub_f(r3, 0x6u, N, Z, C, V);
    if (Z) { r4 = (r4) + (0x2u); }
L_00324e74:;
    r0 = 0x7u;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_0024bd00(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V);
    if (!C || Z) { r5 = 0x0u; }
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_0024bc58(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002546c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r4 = 0x0u; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (0x1u) - (r0); }
    r2 = 0x67u;
    r0 = (r0) * (r2);
    r0 = (r1) + ((r0 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00324ef0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037749c, 328)
extern "C" u32 __h18_lift_0037749c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037749c");
extern "C" u32 __h18_lift_0037749c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    sp = (sp) - (0x24u);
    r7 = r0;
    r5 = r1;
    r8 = r2;
    r0 = _cfg_rd32((r0 + 0x218u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00377500; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (C && !Z) { r12 = 0x4u; }
    if (!C || Z) { goto L_00377500; }
L_003774d4:;
    r2 = _cfg_rd32((r7 + 0x218u));
    r3 = (r12) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    r1 = _cfg_rd32((r2 + r3));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r1, r8, N, Z, C, V); }
    if (!C || Z) { _cfg_wr32((r2 + r3), r10); }
    r1 = _cfg_rd32((r7 + 0x218u));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_003774d4; }
L_00377500:;
    r0 = _cfg_rd32((r7 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_003775dc; }
    r0 = __h18_call_003e7324(r0, r1, r2, r3);
    r9 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (C && !Z) { r11 = (~(0x0u)); }
    if (!C || Z) { goto L_003775dc; }
L_00377524:;
    r0 = _cfg_rd32(sp);
    r1 = (r6) | (0x5000000u);
    r2 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr8((sp + 0xcu), r10);
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003775d0; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003775d0; }
    r1 = r0;
    r2 = 0x1u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003775d0; }
L_00377588:;
    r1 = r4;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003775c0; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (C && !Z) { goto L_003775c0; }
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (C && !Z) { goto L_003775c0; }
    r2 = 0x0u;
    r1 = r4;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0014c3ac(r0, r1, r2, r3);
L_003775c0:;
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00377588; }
L_003775d0:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    if (C && !Z) { goto L_00377524; }
L_003775dc:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037efe4, 328)
extern "C" u32 __h18_lift_0037efe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037efe4");
extern "C" u32 __h18_lift_0037efe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x78u);
    r8 = r0;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037f124; }
    r0 = _cfg_rd32((r8 + 0xd4u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f0a0; }
L_0037f00c:;
    r5 = (r8) + ((r7 << 5u));
    r5 = (r5) + (0x1800u);
    r5 = (r5) + (0x2d8u);
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f090; }
    r0 = _cfg_rd8((r8 + 0x7cu));
    r4 = 0x0u;
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd8((r5 + 0xcu));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r8 + 0x80u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037f090; }
L_0037f04c:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0x30u)); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037f080; }
    r2 = 0x0u;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_0037c200(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_0037c46c(r0, r1, r2, r3);
L_0037f080:;
    r0 = _cfg_rd8((r5 + 0xcu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037f04c; }
L_0037f090:;
    r0 = _cfg_rd32((r8 + 0xd4u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C && !Z) { goto L_0037f00c; }
L_0037f0a0:;
    r0 = _cfg_rd8((r8 + 0xeu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r8 + 0x54u));
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r8 + 0x53u));
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0037f108; }
    r0 = _cfg_rd32((r8 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f104; }
L_0037f0d8:;
    r0 = (r4) + ((r4 << 2u));
    r1 = (r0) + ((r4 << 3u));
    r0 = (r8) + ((r1 << 6u));
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r5; }
    if (!Z) { r0 = __h18_call_00235dbc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r8 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037f0d8; }
L_0037f104:;
    _cfg_wr8((r8 + 0x53u), r5);
L_0037f108:;
    /* nop */
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r8) + (0x44u);
    /* nop */
    r0 = __h18_call_0037c490(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r8 + 0xdu), r0);
L_0037f124:;
    sp = (sp) + (0x78u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c2b10, 328)
extern "C" u32 __h18_lift_003c2b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2b10");
extern "C" u32 __h18_lift_003c2b10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0xau));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c2b3c; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003c2b60; }
    goto L_003c2b90;
L_003c2b3c:;
    r2 = _cfg_rd8s((r4 + 0xbu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0xbu), r2); }
    if (!Z && (N == V)) { goto L_003c2b90; }
    r0 = _cfg_rd8(r4);
    r0 = (r0) & ~(0x1u);
    _cfg_wr8(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003c2b60:;
    r2 = _cfg_rd8s((r4 + 0xbu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { r2 = (r2) + (0x1u); }
    if (N != V) { _cfg_wr8((r4 + 0xbu), r2); }
    if (N == V) { r2 = _cfg_rd8(r4); }
    if (N == V) { r2 = (r2) & ~(0x1u); }
    if (N == V) { _cfg_wr8(r4, r2); }
    r2 = _cfg_rd8s((r4 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2b90; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r1 = (~(0xffu)); }
L_003c2b90:;
    s[0] = r0;
    s[1] = 0x437f0000u;
    r0 = _cfg_rd8s((r4 + 0xbu));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r5 = (r1) + ((r0) & 0xFFu);
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd8((r4 + 0xcu));
    r3 = r5;
    s[4] = s[0];
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = r3;
    s[1] = s[0];
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r2;
    s[2] = 0x43c80000u;
    s[3] = 0x43700000u;
    if (Z) { s[2] = 0x43a00000u; }
    r0 = r1;
    return __h18_call_002c0b1c(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003ea374, 336)
extern "C" u32 __h18_lift_003ea374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ea374");
extern "C" u32 __h18_lift_003ea374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r4 = r0;
    r1 = r2;
    r0 = __h18_call_003ea258(r0, r1, r2, r3);
    r1 = (r0) - (0xff00u);
    r1 = _cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    r1 = r5;
    if (Z) { r0 = _cfg_rd16((r0 + 0x2u)); }
    r2 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    r7 = r2;
    r4 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd16((r4 + 0xcu));
    r1 = _cfg_rd16((r4 + 0xeu));
    r1 = (r0) * (r1);
    r0 = r2;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = r0;
    r0 = r1 + (r3 * r2);
    _cfg_wr32(r5, r0);
    r3 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ea434; }
L_003ea3fc:;
    r12 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r12, r7, N, Z, C, V);
    if (!C || Z) { r12 = _cfg_rd16((r0 + 0x2u)); }
    if (!C || Z) { (void)_cfg_sub_f(r7, r12, N, Z, C, V); }
    if (C && !Z) { goto L_003ea428; }
    r3 = _cfg_rd16(r0);
    r1 = (r7) - (r3);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + (r1);
    r0 = (r0) + (0x8u);
    goto L_003ea438;
L_003ea428:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ea3fc; }
L_003ea434:;
    r0 = (r3) + (0x4u);
L_003ea438:;
    r1 = _cfg_rd16(r0);
    _cfg_wr16((r5 + 0x4u), r1);
    r0 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr8((r5 + 0x6u), r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r2) + ((r2 << 2u)); }
    if (!Z) { r0 = (r0) + ((r1 << 2u)); }
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = _cfg_rd16((r4 + 0xeu));
    r6 = _cfg_rd16((r4 + 0xcu));
    r1 = (r6) * (r0);
    r0 = r7;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r0 = r1;
    r1 = r6;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x1u));
    r3 = _cfg_rd8(r4);
    _cfg_wr8((r5 + 0x7u), r2);
    r6 = (r2) + (0x1u);
    r12 = _cfg_rd16((r4 + 0xau));
    r2 = (r3) + (0x1u);
    r0 = (r6) * (r0);
    r1 = (r2) * (r1);
    _cfg_wr16((r5 + 0x10u), r12);
    r2 = _cfg_rd16((r4 + 0x10u));
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0x8u), r2);
    r2 = _cfg_rd16((r4 + 0x12u));
    _cfg_wr16((r5 + 0xau), r2);
    _cfg_wr16((r5 + 0xcu), r1);
    _cfg_wr16((r5 + 0xeu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366b88, 344)
extern "C" u32 __h18_lift_00366b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366b88");
extern "C" u32 __h18_lift_00366b88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x68u);
    r0 = __h18_call_00236710(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x8cu));
    { u32 _a = (r4 + 0x90u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00366ca0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_00366ca0; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366cb8; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00366cb8; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x8cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_00366c68; }
L_00366c3c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00366c3c; }
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd32((r4 + 0x8cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00366c68:;
    r1 = _cfg_rd32((r4 + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366c84; }
    r0 = _cfg_rd32((r4 + 0x88u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366c84:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x8cu), r8);
    r0 = _cfg_rd32((r4 + 0x94u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0x94u), r0);
L_00366ca0:;
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x90u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x90u), r0);
L_00366cb8:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366cd8; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00366cd8:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366ce0, 344)
extern "C" u32 __h18_lift_00366ce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366ce0");
extern "C" u32 __h18_lift_00366ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x68u);
    r0 = __h18_call_00236710(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    { u32 _a = (r4 + 0xb0u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00366df8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_00366df8; }
    r0 = _cfg_rd32((r4 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366e10; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00366e10; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0xacu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_00366dc0; }
L_00366d94:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00366d94; }
    r0 = _cfg_rd32((r4 + 0xb0u));
    r1 = _cfg_rd32((r4 + 0xacu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00366dc0:;
    r1 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366ddc; }
    r0 = _cfg_rd32((r4 + 0xa8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366ddc:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0xb0u), r0);
    _cfg_wr32((r4 + 0xacu), r8);
    r0 = _cfg_rd32((r4 + 0xb4u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0xb4u), r0);
L_00366df8:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0xb0u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0xb0u), r0);
L_00366e10:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366e30; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00366e30:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366e38, 344)
extern "C" u32 __h18_lift_00366e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366e38");
extern "C" u32 __h18_lift_00366e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x68u);
    r0 = __h18_call_00236710(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x7cu));
    { u32 _a = (r4 + 0x80u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00366f50; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_00366f50; }
    r0 = _cfg_rd32((r4 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366f68; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00366f68; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x7cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_00366f18; }
L_00366eec:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00366eec; }
    r0 = _cfg_rd32((r4 + 0x80u));
    r1 = _cfg_rd32((r4 + 0x7cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00366f18:;
    r1 = _cfg_rd32((r4 + 0x7cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366f34; }
    r0 = _cfg_rd32((r4 + 0x78u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366f34:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x80u), r0);
    _cfg_wr32((r4 + 0x7cu), r8);
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0x84u), r0);
L_00366f50:;
    r0 = _cfg_rd32((r4 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x80u), r0);
L_00366f68:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366f88; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00366f88:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366f90, 344)
extern "C" u32 __h18_lift_00366f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366f90");
extern "C" u32 __h18_lift_00366f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_003f77ac(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xdcu));
    { u32 _a = (r4 + 0xe0u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_003670a8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_003670a8; }
    r0 = _cfg_rd32((r4 + 0xd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003670c0; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003670c0; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0xdcu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_00367070; }
L_00367044:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00367044; }
    r0 = _cfg_rd32((r4 + 0xe0u));
    r1 = _cfg_rd32((r4 + 0xdcu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00367070:;
    r1 = _cfg_rd32((r4 + 0xdcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036708c; }
    r0 = _cfg_rd32((r4 + 0xd8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036708c:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0xe0u), r0);
    _cfg_wr32((r4 + 0xdcu), r8);
    r0 = _cfg_rd32((r4 + 0xe4u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0xe4u), r0);
L_003670a8:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0xe0u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0xe0u), r0);
L_003670c0:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003670e0; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_003670e0:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003670e8, 344)
extern "C" u32 __h18_lift_003670e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003670e8");
extern "C" u32 __h18_lift_003670e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_003f77ac(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x3cu));
    { u32 _a = (r4 + 0x40u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00367200; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_00367200; }
    r0 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367218; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00367218; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x3cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_003671c8; }
L_0036719c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0036719c; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_003671c8:;
    r1 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003671e4; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003671e4:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr32((r4 + 0x3cu), r8);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0x44u), r0);
L_00367200:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x40u), r0);
L_00367218:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367238; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00367238:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036737c, 344)
extern "C" u32 __h18_lift_0036737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036737c");
extern "C" u32 __h18_lift_0036737c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x18u), r5);
    r0 = (r0) + (0x68u);
    r0 = __h18_call_00236710(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x9cu));
    { u32 _a = (r4 + 0xa0u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00367494; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_00367494; }
    r0 = _cfg_rd32((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003674ac; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003674ac; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x9cu);
    r8 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_0036745c; }
L_00367430:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00367430; }
    r0 = _cfg_rd32((r4 + 0xa0u));
    r1 = _cfg_rd32((r4 + 0x9cu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0036745c:;
    r1 = _cfg_rd32((r4 + 0x9cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367478; }
    r0 = _cfg_rd32((r4 + 0x98u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367478:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0xa0u), r0);
    _cfg_wr32((r4 + 0x9cu), r8);
    r0 = _cfg_rd32((r4 + 0xa4u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0xa4u), r0);
L_00367494:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0xa0u), r0);
L_003674ac:;
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003674cc; }
    r1 = sp;
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_003674cc:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b40c, 344)
extern "C" u32 __h18_lift_0037b40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037b40c");
extern "C" u32 __h18_lift_0037b40c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = r1;
    r0 = _cfg_rd32((r0 + 0x54u));
    r5 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r4 + 0x58u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037b47c; }
    r1 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((r4 + 0x60u)); }
    if (N == V) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (N != V) { goto L_0037b488; }
    r12 = (r1) + (r3);
    r3 = (r2) + (r5);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { goto L_0037b488; }
    r1 = (r2) - (r1);
    r1 = (r1) + (r0);
    r2 = r5;
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (r5);
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037b47c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0037a5dc(r0, r1, r2, r3);
L_0037b488:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x60u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037b4ac; }
    r2 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0037b4b0; }
L_0037b4ac:;
    r1 = r0;
L_0037b4b0:;
    r2 = 0x0u;
    r0 = (r4) + (0x38u);
    r0 = __h18_call_00235eec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x54u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r0);
    r2 = _cfg_rd32((r4 + 0x58u));
    r7 = (~(0x0u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!C) { goto L_0037b51c; }
    r1 = _cfg_rd32((r4 + 0x54u));
    r0 = r4;
    r0 = __h18_call_0037a5dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0037b538; }
    r1 = _cfg_rd32((r4 + 0x54u));
    r2 = r5;
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (r5);
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037b51c:;
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0037a5dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0037b540; }
L_0037b538:;
    _cfg_wr32((r4 + 0x5cu), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037b540:;
    r0 = (r4) + (0x54u);
    r1 = r6;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (r5);
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030f244, 348)
extern "C" u32 __h18_lift_0030f244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030f244");
extern "C" u32 __h18_lift_0030f244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030f274; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_001f7090(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x4cu), r1);
L_0030f274:;
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_0030f394; case 1u: goto L_0030f2a8; case 2u: goto L_0030f2d0; case 3u: goto L_0030f394; case 4u: goto L_0030f2f8; case 5u: goto L_0030f320; case 6u: goto L_0030f338; case 7u: goto L_0030f350; case 8u: goto L_0030f394; case 9u: goto L_0030f378; default: break; } }
    goto L_0030f394;
L_0030f2a8:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32(r4);
    r2 = r5;
    r0 = __h18_call_00249508(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_0030269c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f2d0:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32(r4);
    r2 = r5;
    r0 = __h18_call_00249508(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_00302674(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f2f8:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32(r4);
    r2 = r5;
    r0 = __h18_call_00249508(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0031d20c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f320:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_0021a280(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f338:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_002e7b44(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f350:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32(r4);
    r2 = r5;
    r0 = __h18_call_00249508(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_002de3b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0030f394;
L_0030f378:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32(r4);
    r2 = r5;
    r0 = __h18_call_00249508(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = r6;
    r0 = __h18_call_0030ee5c(r0, r1, r2, r3);
L_0030f394:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr16((r0 + 0xcu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035004c, 352)
extern "C" u32 __h18_lift_0035004c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035004c");
extern "C" u32 __h18_lift_0035004c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = r0;
    sp = (sp) - (0x2cu);
    r0 = _cfg_rd32((r0 + 0x484u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003501a4; }
    r0 = _cfg_rd32((r4 + 0x548u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32((sp + 0x10u), r6); }
    if (N != V) { goto L_003501a4; }
    r0 = (r4) + ((r0 << 2u));
    r2 = (sp) + (0x10u);
    r1 = _cfg_rd32((r0 + 0x528u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a620(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003501a4; }
    r7 = (sp) + (0x18u);
    r8 = (sp) + (0x24u);
    r9 = 0x1u;
    r5 = (r4) + (0x500u);
L_003500ac:;
    r0 = _cfg_rd32((r4 + 0x548u));
    r3 = (sp) + (0xcu);
    r2 = (sp) + (0x8u);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x528u));
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a54c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = _cfg_rd32((r4 + 0x130u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003500f0; }
    { u32 _a = (sp + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r4) + (0x130u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_003500f0:;
    r0 = _cfg_rd32((r4 + 0x548u));
    r1 = (r4) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + 0x4acu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00350158; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x488u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350158; }
    r1 = _cfg_rd8((r5 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350138; }
    r1 = _cfg_rd32(r0);
    r12 = (sp) + (0x8u);
    r3 = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x54cu), r9);
L_00350138:;
    r0 = _cfg_rd32((r4 + 0x548u));
    r2 = (sp) + (0xcu);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x488u));
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x14u));
    r1 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00350158:;
    r0 = _cfg_rd32((r4 + 0x1c0u));
    r12 = (sp) + (0x8u);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003501a4; }
    _cfg_wr8((r4 + 0x54cu), r6);
    r1 = _cfg_rd32((r4 + 0x548u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x528u));
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (!Z) { goto L_003500ac; }
L_003501a4:;
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00373e14, 356)
extern "C" u32 __h18_lift_00373e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373e14");
extern "C" u32 __h18_lift_00373e14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r5 = r3;
    r7 = r0;
    r0 = _cfg_rd32(r3);
    r6 = r1;
    r4 = r2;
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x58u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373f40; }
    r3 = r6;
    r2 = r7;
    r1 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00373f78(r0, r1, r2, r3);
    r4 = r0;
    r1 = r5;
    r6 = 0x0u;
    r0 = __h18_call_00372ee8(r0, r1, r2, r3);
    r0 = (r0) | (r6);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00373f44; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = 0x4u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r1 = 0x8u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = 0x10u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x38u), r0);
    r1 = 0x20u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3cu), r0);
    r1 = 0x80u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x40u), r0);
    r1 = 0x100u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
    r1 = 0x200u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r0);
    r1 = 0x400u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4cu), r0);
    r1 = 0x800u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r0);
    r1 = 0x1000u;
    r0 = r4;
    r0 = __h18_call_00235f90(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x54u), r0);
    r0 = r4;
L_00373f40:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00373f44:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373f70; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373f70:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003800cc, 360)
extern "C" u32 __h18_lift_003800cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003800cc");
extern "C" u32 __h18_lift_003800cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, r9);
    _cfg_wr32(sp + 36u, r10);
    _cfg_wr32(sp + 40u, r11);
    _cfg_wr32(sp + 44u, lr);
    sp = (sp) - (0x8u);
    r7 = r0;
    r10 = r1;
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038022c; }
    r11 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    r8 = r0;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_0038022c; }
L_00380104:;
    r0 = (r8) + ((r8 << 1u));
    r4 = 0x0u;
    r6 = (r0 << 4u);
L_00380110:;
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = (r4) + ((r4 << 1u));
    r1 = (r6) + ((r1 << 3u));
    r5 = (r1) + (r0);
    r1 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00380174; }
    r9 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x134u));
    r0 = __h18_call_003e741c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0037bfc4(r0, r1, r2, r3);
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (C && !Z) { goto L_00380174; }
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00380174; }
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    goto L_00380180;
L_00380174:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00380110; }
L_00380180:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00380104; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038022c; }
    r0 = _cfg_rd32((r7 + 0xcu));
    r5 = 0x0u;
    r3 = _cfg_rd32((r0 + 0x12cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003801c0; }
    r2 = _cfg_rd32((r0 + 0x130u));
    r1 = 0x3u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0xcu));
    _cfg_wr32((r0 + 0x12cu), r5);
L_003801c0:;
    r4 = _cfg_rd32((r7 + 0xcu));
    r0 = _cfg_rd32((r4 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038022c; }
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    /* nop/hint */
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x12cu));
    _cfg_wr32((r4 + 0x134u), r5);
    _cfg_wr8((r4 + 0xc5u), r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xc6u), r5);
    if (Z) { goto L_00380208; }
    r2 = _cfg_rd32((r4 + 0x130u));
    r1 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00380208:;
    r0 = _cfg_rd8((r4 + 0xc7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038022c; }
    _cfg_wr8((r4 + 0xc7u), r5);
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002ac5d8(r0, r1, r2, r3);
L_0038022c:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003505e0, 364)
extern "C" u32 __h18_lift_003505e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003505e0");
extern "C" u32 __h18_lift_003505e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00350744; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { r7 = 0x0u; }
    if (!Z) { r5 = r7; }
    if (Z) { goto L_003506a8; }
L_00350614:;
    r6 = (r4) + ((r5 << 2u));
    { u32 _a = (r6 + 0x46cu); u32 _wb = (r6 + 0x46cu); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350694; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r2 = (sp) + (0x4u);
    r0 = (r0) - (r1);
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x44cu));
    r0 = __h18_call_0023a620(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350694; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = 0x1u; }
L_00350694:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00350614; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350744; }
L_003506a8:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003f6c6c(r0, r1, r2, r3);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00350744; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_00350744; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { r0 = 0x7u; }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r0); }
    if (!Z) { goto L_00350744; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r3 = 0x8u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r3); }
    if (!Z) { goto L_00350744; }
L_003506f0:;
    r1 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r1 + 0x46cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350738; }
    r2 = (r2) + ((r2 << 2u));
    r2 = (r4) + ((r2 << 3u));
    r2 = _cfg_add_f(r2, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00350724; }
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x1u; }
L_00350724:;
    r12 = _cfg_rd32((r1 + 0x474u));
    r1 = _cfg_rd32((r1 + 0x47cu));
    r1 = (r12) - (r1);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0xcu), r3); }
L_00350738:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003506f0; }
L_00350744:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376d14, 376)
extern "C" u32 __h18_lift_00376d14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376d14");
extern "C" u32 __h18_lift_00376d14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r6 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x58u);
    r0 = _cfg_rd8((r0 + 0x81u));
    s[16] = _cfg_rd32((sp + 0x78u));
    r7 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_00376e68; }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00376fb4(r0, r1, r2, r3);
    r0 = (r4) + (0x68u);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x74u);
    r3 = (sp) + (0x14u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x64u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376de8; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r8 = r0;
    r2 = (sp) + (0x34u);
    r1 = r6;
    r0 = __h18_call_003e72a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376dd8; }
    r1 = _cfg_rd32((sp + 0x34u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x20u), r1);
    r1 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((sp + 0x2cu), r1);
    r1 = _cfg_rd8((sp + 0x3du));
    _cfg_wr8((sp + 0x31u), r1);
    r1 = _cfg_rd8((sp + 0x3cu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00376dd4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr8((sp + 0x30u), r0); }
    if (Z) { goto L_00376dd8; }
L_00376dd4:;
    _cfg_wr8((sp + 0x30u), r0);
L_00376dd8:;
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_003e72fc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), r0);
L_00376de8:;
    r1 = 0x40b820u;
    r8 = (sp) + (0x44u);
    r2 = (r4) + (0x58u);
    r0 = (r1) + (0x4u);
    r1 = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x50u), r1);
    r1 = (sp) + (0x40u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = r7;
    r0 = _cfg_rd32((r4 + 0x5cu));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r6;
    r0 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) + (0x4u); }
    if (Z) { r1 = 0x0u; }
    _cfg_wr32((sp + 0x48u), r1);
    r0 = (sp) + (0x40u);
    r1 = (sp) + (0x8u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4cu), r1);
    _cfg_wr32((sp + 0x4u), s[16]);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00376988(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (!Z) { r0 = __h18_call_002b50c8(r0, r1, r2, r3); }
    r0 = (r4) & (0xffu);
L_00376e68:;
    sp = (sp) + (0x58u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379c24, 380)
extern "C" u32 __h18_lift_00379c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379c24");
extern "C" u32 __h18_lift_00379c24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379d9c; }
    r0 = _cfg_rd8((r4 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379c94; }
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x6u;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = _cfg_rd8((r4 + 0x88u));
    r0 = r6;
    _cfg_wr8((r5 + 0x14u), r1);
    r1 = r5;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
L_00379c94:;
    r7 = 0x0u;
    r0 = 0x2u;
    _cfg_wr8((r4 + 0x89u), r7);
    _cfg_wr8((r4 + 0x8au), r0);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x9cu), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdbcc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdbcc(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379cec; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00379cec:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379d04; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r4;
    r0 = __h18_call_00376c88(r0, r1, r2, r3);
L_00379d04:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (!Z) { r0 = __h18_call_00379b30(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (!Z) { r0 = __h18_call_00379be4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379d48; }
    r1 = _cfg_rd32(r0);
    r2 = r4;
    r3 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r7);
L_00379d48:;
    _cfg_wr8((r4 + 0x86u), r7);
    _cfg_wr8((r4 + 0x88u), r7);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x4u;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x84u), r7);
L_00379d9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b8624, 380)
extern "C" u32 __h18_lift_003b8624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b8624");
extern "C" u32 __h18_lift_003b8624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r2 = 0x5u;
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32((r4 + 0x28u), r2);
    _cfg_wr16(sp, r0);
    _cfg_wr16((sp + 0x2u), r0);
    _cfg_wr16((sp + 0x4u), r0);
    r0 = _cfg_rd8((r1 + 0x21u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003b86e8; case 1u: goto L_003b8688; case 2u: goto L_003b86a8; case 3u: goto L_003b8724; case 4u: goto L_003b8738; case 5u: goto L_003b8710; case 6u: goto L_003b8704; case 7u: goto L_003b86f0; case 8u: goto L_003b874c; case 9u: goto L_003b8770; case 10u: goto L_003b8784; default: break; } }
    goto L_003b86e8;
L_003b8688:;
    r0 = _cfg_rd16((r1 + 0x54u));
    r1 = sp;
    _cfg_wr16(sp, r0);
    r0 = (r4) + (0x42u);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x10u);
    goto L_003b8794;
L_003b86a8:;
    r0 = _cfg_rd16((r1 + 0x54u));
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd16((r1 + 0x56u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd16((r1 + 0x58u));
    r1 = sp;
    _cfg_wr16((sp + 0x4u), r0);
    r0 = (r4) + (0x42u);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = 0x0u;
    r0 = (r0) | (0x100000u);
    r0 = (r0) | (0x10u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x5u;
    { u32 _a = (r4 + 0x28u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003b86e8:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003b86f0:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x200000u);
    goto L_003b8794;
L_003b8704:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x800000u);
    goto L_003b8794;
L_003b8710:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x4000000u);
    goto L_003b8794;
L_003b8724:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x1000000u);
    goto L_003b8794;
L_003b8738:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x2000000u);
    goto L_003b8794;
L_003b874c:;
    r2 = _cfg_rd16((r1 + 0x54u));
    r1 = _cfg_rd16s((r4 + 0x3cu));
    r0 = r4;
    r0 = __h18_call_0022b430(r0, r1, r2, r3);
    r0 = 0x4u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x28u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003b8770:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x8000000u);
    goto L_003b8794;
L_003b8784:;
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x20000000u);
L_003b8794:;
    _cfg_wr32((r4 + 0x20u), r0);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350ea8, 384)
extern "C" u32 __h18_lift_00350ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350ea8");
extern "C" u32 __h18_lift_00350ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_00350f24; }
L_00350ec8:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x46cu));
    r6 = (r6 + 0x46cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350f2c; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00350f18; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x1u; }
L_00350f18:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00350f2c; }
L_00350f24:;
    r0 = 0x0u;
L_00350f28:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00350f2c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00350ec8; }
    r6 = 0x0u;
L_00350f3c:;
    r10 = (r4) + ((r6 << 2u));
    r11 = (r10) + (0x400u);
    r0 = _cfg_rd32((r10 + 0x46cu));
    r11 = (r11) + (0x6cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00351014; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00351014; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r9 = 0x2u; }
    if (!Z) { r9 = 0x1u; }
L_00350f7c:;
    r0 = _cfg_rd32((r4 + 0x1bcu));
    r8 = (r5) + ((r6 << 1u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00351008; }
    r0 = _cfg_rd32((r10 + 0x46cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x24u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x158u);
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32((r4 + 0x1bcu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r11);
    r3 = r7;
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x2ecu));
    r0 = (r4) + ((r0 << 3u));
    r2 = (r0) + (0x30cu);
    r0 = (r4) + (0x158u);
    r0 = __h18_call_0034efbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00350f28; }
L_00351008:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (N != V) { goto L_00350f7c; }
L_00351014:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00350f3c; }
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003735f4, 392)
extern "C" u32 __h18_lift_003735f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003735f4");
extern "C" u32 __h18_lift_003735f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x4u);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373774; }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0015b498(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r6 = 0x0u;
    { u32 _a = (r0 + 0x288u); u32 _wb = (r0 + 0x288u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r6; }
    r0 = r5;
    r0 = __h18_call_00373848(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = r0;
    { u32 _a = (r0 + 0x280u); u32 _wb = (r0 + 0x280u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373670; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x280u);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0036f338(r0, r1, r2, r3);
L_00373670:;
    r4 = 0x0u;
    r7 = 0x274u;
L_00373678:;
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r7) + ((r4 << 2u));
    r2 = (r1) + (r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003736b8; }
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00370444(r0, r1, r2, r3);
L_003736b8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00373678; }
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = (r0) + (0x294u);
    r1 = _cfg_rd32((r0 + 0x294u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_00373760; }
    r0 = _cfg_rd32((r0 + 0x290u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037373c; }
L_003736ec:;
    r0 = _cfg_rd32((sp + 0x8u));
    { u32 _a = (r0 + 0x294u); u32 _wb = (r0 + 0x294u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r6; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373728; }
    r2 = _cfg_rd32(r5);
    r0 = r5;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373728:;
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x290u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003736ec; }
L_0037373c:;
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = r5;
    { u32 _a = (r1 + 0x294u); u32 _wb = (r1 + 0x294u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r2) + (r1); }
    r2 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373760:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373774:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a140c, 392)
extern "C" u32 __h18_lift_003a140c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a140c");
extern "C" u32 __h18_lift_003a140c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r7 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003a1534; }
    r10 = _cfg_rd32((r7 + 0x37cu));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0xau;
    r0 = (r7) + (0x380u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r9 = (r7) + (0x9c00u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r9 = (r9) + (0xa8u);
    if (Z) { r5 = 0x1u; }
    r0 = r9;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r8 = r0;
    r0 = r9;
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a14b4; }
L_003a1478:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1494; }
    r0 = r9;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a14a8; }
L_003a1494:;
    r3 = (r8) + (r4);
    r2 = 0x0u;
    r1 = (r4) + (0x1u);
    r0 = r7;
    r0 = __h18_call_003a23d4(r0, r1, r2, r3);
L_003a14a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a1478; }
L_003a14b4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003a14ec; }
    r0 = r9;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = r0;
    r0 = r9;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r3 = r4;
    r2 = 0x1u;
    r0 = r7;
    r0 = __h18_call_003a23d4(r0, r1, r2, r3);
L_003a14ec:;
    r0 = r9;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r3 = _cfg_rd32((r7 + 0x85cu));
    r4 = (r7) + (0x800u);
    r1 = r0;
    r4 = (r4) + (0x5cu);
    r2 = r5;
    r0 = r3;
    r0 = __h18_call_0023347c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003a1578;
L_003a1534:;
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_003a1550; }
    r0 = r7;
    r0 = __h18_call_003a2b7c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a1578;
L_003a1550:;
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003a156c; }
    r0 = r7;
    r0 = __h18_call_003a1f20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a1578;
L_003a156c:;
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (!Z) { r0 = r7; }
    if (!Z) { r0 = __h18_call_003a211c(r0, r1, r2, r3); }
L_003a1578:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_003a1590; }
    r0 = r7;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_003a11a4(r0, r1, r2, r3);
L_003a1590:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e117c, 392)
extern "C" u32 __h18_lift_003e117c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e117c");
extern "C" u32 __h18_lift_003e117c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r2;
    r0 = _cfg_rd32(r0);
    r6 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e1280; }
    r3 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    r1 = _cfg_rd32((r3 + 0x8u));
    { u32 _a = (r1 + 0x14u); u32 _wb = (r1 + 0x14u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = r0; }
    if (!Z) { r1 = (r1) + (r2); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e11e0; }
    r1 = (r1) + ((r5 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = r0; }
    if (!Z) { r1 = (r1) + (r2); }
L_003e11e0:;
    r2 = _cfg_rd32((r3 + 0x10u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r12 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r2) + ((r1 << 2u));
    r2 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r12 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + (r5 << 2u)));
    if (Z) { goto L_003e1210; }
    r2 = _cfg_rd8((r4 + 0x58u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e1284; }
L_003e1210:;
    r2 = _cfg_rd32((r4 + 0x54u));
    { u32 _a = (r2 + 0x1cu); u32 _wb = (r2 + 0x1cu); r7 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r7); }
    if (Z) { r2 = r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003e1240; }
    r1 = (r2) + ((r1 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r2) + (r1); }
L_003e1240:;
    _cfg_wr32(sp, r0);
    { u32 _a = (r3 + 0x54u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (r1) - (r0);
    r1 = _cfg_asr32(r1, 2u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r3 = _cfg_rd32((r0 + (r5 << 2u))); }
    if (Z) { r3 = 0x0u; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e12e8; }
    r2 = _cfg_rd32((r6 + 0x4u));
    r5 = r6;
    s[0] = _cfg_rd32((r4 + 0x38u));
    r1 = (r6) + (0x8u);
    r0 = sp;
    r0 = __h18_call_003e8e64(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = r5;
L_003e1280:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003e1284:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x68u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + (r1 << 2u))); }
    if (!Z) { goto L_003e1280; }
    r2 = _cfg_rd32((r4 + 0x54u));
    { u32 _a = (r2 + 0x1cu); u32 _wb = (r2 + 0x1cu); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003e12c4; }
    r2 = (r2) + ((r1 << 4u));
    { u32 _a = (r2 + 0x28u); u32 _wb = (r2 + 0x28u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (r2); }
L_003e12c4:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x68u));
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_003e8d58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e12fc;
L_003e12e8:;
    s[0] = _cfg_rd32((r4 + 0x38u));
    r2 = 0x0u;
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_003e8e64(r0, r1, r2, r3);
L_003e12fc:;
    r0 = r6;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x00363e78, 396)
extern "C" u32 __h18_lift_00363e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00363e78");
extern "C" u32 __h18_lift_00363e78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x134u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00363fdc; }
    r4 = _cfg_rd32((r6 + 0x8u));
    r8 = (r5) + (0x20u);
    r0 = (r4) + (0x20u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r4) + (0x30u);
    r1 = (r4) + (0x54u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r5) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = (r5) + (0x54u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r5) + (0x84u);
    r1 = (r4) + (0x84u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xb4u));
    r3 = (r4) + (0xbcu);
    r2 = (r4) + (0x100u);
    _cfg_wr8((r5 + 0xb4u), r0);
    r0 = _cfg_rd16((r4 + 0xb5u));
    r2 = (r2) + (0x1u);
    _cfg_wr16((r5 + 0xb5u), r0);
    r0 = _cfg_rd8((r4 + 0xb7u));
    _cfg_wr8((r5 + 0xb7u), r0);
    r1 = _cfg_rd32((r4 + 0xb8u));
    r0 = (r5) + (0x100u);
    _cfg_wr32((r5 + 0xb8u), r1);
    r1 = (r5) + (0x100u);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r3 = (r5) + (0xbcu);
    r1 = (r1) + (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r3 = (r4) + (0xccu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r3 = (r5) + (0xccu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r3 = (r4) + (0xdcu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r3 = (r5) + (0xdcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r3 = (r4) + (0xecu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r3 = (r5) + (0xecu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r3 = _cfg_rd32((r4 + 0xfcu));
    _cfg_wr32((r5 + 0xfcu), r3);
    r3 = _cfg_rd32((r4 + 0x100u));
    _cfg_wr32((r5 + 0x100u), r3);
    r3 = _cfg_rd32((r4 + 0x104u));
    _cfg_wr32((r5 + 0x104u), r3);
    r3 = _cfg_rd32((r4 + 0x108u));
    _cfg_wr32((r5 + 0x108u), r3);
    r3 = (r4) + (0x10cu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r5) + (0x10cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r3 = _cfg_rd32((r4 + 0x118u));
    _cfg_wr32((r5 + 0x118u), r3);
    r3 = _cfg_rd32((r4 + 0x11cu));
    _cfg_wr32((r0 + 0x1cu), r3);
    r3 = _cfg_rd32((r4 + 0x120u));
    _cfg_wr32((r5 + 0x120u), r3);
    r3 = _cfg_rd32((r4 + 0x124u));
    _cfg_wr32((r5 + 0x124u), r3);
    r3 = _cfg_rd32((r4 + 0x128u));
    _cfg_wr32((r5 + 0x128u), r3);
    r3 = _cfg_rd32((r4 + 0x12cu));
    _cfg_wr32((r5 + 0x12cu), r3);
    r3 = _cfg_rd8((r4 + 0x130u));
    _cfg_wr8((r0 + 0x30u), r3);
    r0 = _cfg_rd16((r2 + 0x30u));
    _cfg_wr16((r1 + 0x30u), r0);
    r0 = _cfg_rd8((r4 + 0x133u));
    _cfg_wr8((r5 + 0x133u), r0);
L_00363fdc:;
    _cfg_wr32((r6 + 0x148u), r5);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r0) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (r6) + (0x14cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r6 + 0x16cu), r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e476c, 408)
extern "C" u32 __h18_lift_003e476c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e476c");
extern "C" u32 __h18_lift_003e476c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r2;
    r0 = _cfg_rd32(r0);
    r6 = r1;
    r7 = r3;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4900; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_003e47f8; }
    r0 = _cfg_rd8((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e47f8; }
    r0 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e47f8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = (r1) + ((r0 << 6u));
    r1 = (r6) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (0x20u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    }
    _cfg_wr32((r6 + 0x3cu), s[7]);
    goto L_003e48fc;
L_003e47f8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r1 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd32((r4 + 0x54u));
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e48d4; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    r2 = _cfg_rd32((r1 + (r5 << 2u)));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_003e4850; }
    r0 = (r0) + ((r2 << 4u));
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r1; }
L_003e4850:;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003e4870; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003e4890; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_003e48fc; }
    goto L_003e48b0;
L_003e4870:;
    _cfg_wr32(sp, r7);
    s[0] = _cfg_rd32((r4 + 0x38u));
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003e4904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e48fc;
L_003e4890:;
    _cfg_wr32(sp, r7);
    s[0] = _cfg_rd32((r4 + 0x38u));
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003e4ebc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e48fc;
L_003e48b0:;
    r3 = _cfg_rd32((r2 + 0xcu));
    r2 = (r2 + 0xcu);
    r0 = r6;
    s[0] = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r2); }
    r0 = __h18_call_00381040(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e48fc;
L_003e48d4:;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r5 = (r6) + (0x30u);
    r0 = r6;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r3) + (0x18u);
    r1 = (r3) + (0xcu);
    r0 = __h18_call_002364e8(r0, r1, r2, r3);
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00236350(r0, r1, r2, r3);
L_003e48fc:;
    r0 = r6;
L_003e4900:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x0036e404, 412)
extern "C" u32 __h18_lift_0036e404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e404");
extern "C" u32 __h18_lift_0036e404(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r6 = 0x0u;
    r7 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = r6; }
    if (Z) { goto L_0036e59c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r8 = 0x0u;
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r10 = 0x0u; }
    if (Z) { goto L_0036e454; }
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r3) + (r0); }
    if (Z) { r10 = r8; }
L_0036e454:;
    r0 = _cfg_rd32(r1);
    r2 = (r2) & ~(0xffu);
    r5 = r1;
    r9 = (r2) | (0x1u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x4u;
    r1 = 0x68u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e4e0; }
    r2 = r4;
    r3 = r5;
    r1 = r10;
    r0 = __h18_call_00237738(r0, r1, r2, r3);
    r5 = r0;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r9)));
    r0 = __h18_call_00236958(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (N) { goto L_0036e4b4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036e4e8; }
    goto L_0036e4e4;
L_0036e4b4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e4e0; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e4e0:;
    r5 = r8;
L_0036e4e4:;
    r6 = (r6) | (0x80000000u);
L_0036e4e8:;
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r6;
    if (N) { goto L_0036e59c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036e58c; }
L_0036e508:;
    r1 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r1 + 0x14u); u32 _wb = (r1 + 0x14u); r3 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    if (Z) { r1 = r8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_0036e53c; }
    r1 = (r1) + ((r0 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r3 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r1); }
    if (Z) { r3 = r8; }
L_0036e53c:;
    r1 = _cfg_rd32((r3 + 0x10u));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0036e578; }
    r12 = _cfg_rd32((r5 + 0x34u));
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r12 + (r0 << 2u)), r1);
    r12 = _cfg_rd32((r3 + 0x8u));
    r1 = (r1) + (r12);
    r12 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r12 + (r0 << 2u)), r1);
    r3 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x168u));
    r1 = (r1) + (r3);
    r3 = _cfg_rd32((r5 + 0x54u));
    _cfg_wr32((r3 + (r0 << 2u)), r1);
L_0036e578:;
    r1 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r1 + (r0 << 2u)), r8);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_0036e508; }
L_0036e58c:;
    r0 = _cfg_rd32((r7 + 0xcu));
    _cfg_wr32(r0, r5);
    r0 = r6;
    _cfg_wr32((r4 + 0x164u), r5);
L_0036e59c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037143c, 416)
extern "C" u32 __h18_lift_0037143c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037143c");
extern "C" u32 __h18_lift_0037143c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0xcu);
    r6 = r0;
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_003715d0; }
    r8 = _cfg_rd32((r6 + 0x8u));
    r4 = 0x0u;
    r10 = _cfg_rd32((r8 + 0x28u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003715d0; }
L_00371470:;
    r1 = _cfg_rd32((r8 + 0x2cu));
    r0 = (r8) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = r4;
    if (Z) { goto L_003714a4; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
L_003714a4:;
    r5 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_003714bc; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_003714cc; }
    goto L_003715c4;
L_003714bc:;
    r2 = _cfg_rd8((r6 + 0x1f7u));
    r1 = 0x1u;
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003715c4; }
L_003714cc:;
    r9 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) & ~(0xffu);
    r11 = (r1) | (0x1u);
    r0 = _cfg_rd32(r9);
    r2 = 0x4u;
    r1 = 0x68u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037155c; }
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = r6;
    r3 = r9;
    r0 = __h18_call_00237738(r0, r1, r2, r3);
    r9 = r0;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11)));
    r0 = __h18_call_00236958(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (N) { goto L_00371530; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00371564; }
    goto L_00371560;
L_00371530:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371560; }
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037155c:;
    r9 = 0x0u;
L_00371560:;
    r7 = (r7) | (0x80000000u);
L_00371564:;
    r0 = (r7) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_003715d0; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_00371580; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003715c4; }
    goto L_003715a4;
L_00371580:;
    r1 = r9;
    r0 = r6;
    r0 = __h18_call_003711b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r0 + (r4 << 2u)), r9);
    _cfg_wr32((r6 + 0x14cu), r4);
    _cfg_wr32((r6 + 0x148u), r9);
    goto L_003715c4;
L_003715a4:;
    r1 = r9;
    r0 = r6;
    r0 = __h18_call_00371624(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r0 + (r4 << 2u)), r9);
    _cfg_wr32((r6 + 0x154u), r4);
    _cfg_wr32((r6 + 0x150u), r9);
L_003715c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r10, N, Z, C, V);
    if (N != V) { goto L_00371470; }
L_003715d0:;
    sp = (sp) + (0x14u);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037f12c, 424)
extern "C" u32 __h18_lift_0037f12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f12c");
extern "C" u32 __h18_lift_0037f12c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) - (0x44u);
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = _cfg_rd32((r0 + 0x60u));
    r0 = (r7) + (0x84u);
    r6 = _cfg_rd32((r7 + 0x84u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_0037f1a4; }
L_0037f150:;
    r0 = _cfg_rd8((r6 - 0x34u));
    r5 = (r6) - (0x48u);
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0037f1a4; }
    r0 = (r7) + (0x80u);
    r1 = (r5) + (0x48u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r8 = (r7) + (0x8cu);
    if (Z) { goto L_0037f198; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002a3428(r0, r1, r2, r3);
L_0037f198:;
    r0 = (r7) + (0x84u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_0037f150; }
L_0037f1a4:;
    r0 = _cfg_rd8((r4 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f218; }
    r2 = _cfg_rd32((r4 + 0xd0u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f1e4; }
L_0037f1c0:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 3u));
    r1 = (r4) + ((r1 << 6u));
    r1 = _cfg_rd32((r1 + 0x108u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f23c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_0037f1c0; }
L_0037f1e4:;
    r0 = _cfg_rd32((r4 + 0xd4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f218; }
L_0037f1f4:;
    r0 = (r4) + ((r5 << 5u));
    r1 = (r0) + (0x1800u);
    r1 = (r1) + (0x2d8u);
    r0 = r4;
    r0 = __h18_call_0037ece4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0037f1f4; }
L_0037f218:;
    r0 = _cfg_rd8((r4 + 0x54u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f2c4; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd8((r0 + 0x4du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037f264; }
    goto L_0037f258;
L_0037f23c:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xfu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037f258:;
    r0 = _cfg_rd32((r0 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037f2c4; }
L_0037f264:;
    _cfg_wr8((r4 + 0x54u), r7);
    r0 = _cfg_rd8((r4 + 0xeu));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r4 + 0x53u));
    if (!Z) { r6 = 0x1u; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_0037f2c4; }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f2c0; }
L_0037f294:;
    r0 = (r5) + ((r5 << 2u));
    r1 = (r0) + ((r5 << 3u));
    r0 = (r4) + ((r1 << 6u));
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (!Z) { r0 = __h18_call_00235dbc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0037f294; }
L_0037f2c0:;
    _cfg_wr8((r4 + 0x53u), r6);
L_0037f2c4:;
    r0 = _cfg_rd8((r4 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x56u), r7); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003009c0, 436)
extern "C" u32 __h18_lift_003009c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003009c0");
extern "C" u32 __h18_lift_003009c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r5 = r0;
    r7 = (r0) + (0x5400u);
    r7 = (r7) + (0x358u);
    r8 = r2;
    r1 = _cfg_rd32(r7);
    r9 = r3;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00300a58; }
    r2 = (r1) & (0x1u);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { goto L_00300a04; }
    r12 = 0x5788u;
    r3 = 0x0u;
    r0 = 0x1u;
    _cfg_wr8((r12 + r5), r3);
L_00300a04:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x0u; }
    if (Z || (N != V)) { goto L_00300a58; }
L_00300a10:;
    r12 = (r0) + ((r0 << 1u));
    r12 = (r12) + ((r0 << 3u));
    r1 = (r0) + (0x1u);
    r12 = (r5) + ((r12 << 2u));
    r0 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    r12 = (r12) + (0x5400u);
    r0 = (r5) + ((r0 << 2u));
    r12 = (r12) + (0x388u);
    r0 = (r0) + (0x5400u);
    r0 = (r0) + (0x388u);
    _cfg_wr8(r12, r3);
    _cfg_wr8(r0, r3);
    r0 = (r1) + (0x1u);
    r1 = _cfg_rd32(r7);
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00300a10; }
L_00300a58:;
    r0 = _cfg_rd32(r7);
    r6 = 0x0u;
    r10 = (r5) + (0x5400u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = (r10) + (0x35cu);
    r4 = r6;
    if (!Z && (N == V)) { r11 = 0x1u; }
    if (Z || (N != V)) { goto L_00300af8; }
L_00300a78:;
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = r4;
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r0 = (r0) & (r8);
    r1 = (r1) & (r9);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r2 = _cfg_rd32(r7); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00300adc; }
L_00300aa0:;
    r1 = (r0) + ((r0 << 1u));
    r3 = 0x577cu;
    r1 = (r1) + ((r0 << 3u));
    r1 = (r5) + ((r1 << 2u));
    r3 = _cfg_rd32((r3 + r1));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00300acc; }
    r1 = (r1) + (0x5400u);
    r1 = (r1) + (0x388u);
    r6 = (r6) + (0x1u);
    _cfg_wr8(r1, r11);
L_00300acc:;
    r2 = (r2) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z && (N == V)) { goto L_00300aa0; }
L_00300adc:;
    r0 = _cfg_rd32(r7);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00300a78; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8(r10, r11); }
    if (!Z && (N == V)) { goto L_00300b00; }
L_00300af8:;
    r0 = 0x0u;
    _cfg_wr8(r10, r0);
L_00300b00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_0022c294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c294"); // 0x0022c294
extern "C" u32 __h18_call_0022c238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c238"); // 0x0022c238
// DECOMP_FUNC(0x003fb8c0, 436)
extern "C" u32 __h18_lift_003fb8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb8c0");
extern "C" u32 __h18_lift_003fb8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    sp = (sp) - (0x14u);
    r7 = r0;
    r9 = r1;
    r11 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((r7 + 0x18u), r1);
    if (!C || Z) { goto L_003fba18; }
    r0 = _cfg_rd32(r9);
    r2 = sp;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r9 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((r0 + 0x8u), sp);
    r0 = (r7) + (0x10u);
    _cfg_wr32((sp + 0x8u), r9);
    _cfg_wr32((r9 + 0xcu), sp);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r10 = _cfg_rd32((r7 + 0xcu));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!C) { goto L_003fb9f8; }
    r1 = (r1) + (r0);
    r0 = r7;
    r0 = __h18_call_0022c294(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r11; }
    if (Z) { goto L_003fba00; }
    r0 = _cfg_rd32((r7 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb9e4; }
    r4 = _cfg_rd32((r7 + 0x4u));
    r8 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r5 = (r4) + ((r10 << 4u));
    if (Z) { goto L_003fb9e4; }
L_003fb960:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_003fb9d4; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r6 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_003fb99c; }
    r1 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb9b4; }
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003fb9b4;
L_003fb99c:;
    r1 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r6 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r6 + 0x8u), r11);
    _cfg_wr32((r6 + 0xcu), r11);
L_003fb9b4:;
    _cfg_wr32((r6 + 0x4u), r11);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r5 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r5 + 0xcu), r1);
    _cfg_wr32((r1 + 0x8u), r5);
    _cfg_wr32((r5 + 0x8u), r4);
    _cfg_wr32((r4 + 0xcu), r5);
L_003fb9d4:;
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r5 = (r5) + (0x10u);
    if (!Z) { goto L_003fb960; }
L_003fb9e4:;
    r1 = _cfg_rd32((r7 + 0x14u));
    r0 = 0x1u;
    r2 = (r1) + (r10);
    _cfg_wr32((r7 + 0x14u), r2);
    goto L_003fba00;
L_003fb9f8:;
    r0 = r7;
    r0 = __h18_call_0022c294(r0, r1, r2, r3);
L_003fba00:;
    r4 = (r0) ^ (0x1u);
    r0 = sp;
    r0 = __h18_call_0022c238(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003fba6c; }
L_003fba18:;
    r0 = _cfg_rd32((r7 + 0x14u));
    r1 = _cfg_rd32((r7 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r7 + 0x14u), r11); }
    r0 = _cfg_rd32((r7 + 0x14u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r7 + 0x14u), r1);
    r1 = _cfg_rd32((r7 + 0x4u));
    r4 = (r1) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (Z) { goto L_003fba68; }
    r0 = r4;
    r0 = __h18_call_0022c238(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r4 + 0x8u), r9);
    _cfg_wr32((r9 + 0xcu), r4);
L_003fba68:;
    r0 = 0x1u;
L_003fba6c:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0034f0a8, 440)
extern "C" u32 __h18_lift_0034f0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f0a8");
extern "C" u32 __h18_lift_0034f0a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    sp = (sp) - (0x88u);
    r0 = _cfg_rd32((r0 + 0x58u));
    r1 = _cfg_rd32((r5 + 0x5cu));
    r8 = (r0) - (r1);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (C && !Z) { r10 = 0x0u; }
    if (C && !Z) { r9 = 0x1u; }
    if (!C || Z) { goto L_0034f210; }
L_0034f0d4:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (r4);
    r6 = (r0) & (0x3u);
    r0 = (r6) + ((r6 << 2u));
    r7 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = (sp) + (0x54u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034f204; }
    r0 = _cfg_rd32((sp + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034f204; }
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f1d8; }
    r0 = (r6) + ((r6 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { r4 = _cfg_rd32((sp + 0x54u)); }
    if (Z) { goto L_0034f21c; }
L_0034f140:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x18u));
    r1 = (sp) + (0x28u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0034f168; }
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f22c; }
L_0034f168:;
    r0 = (sp) + (0x28u);
L_0034f16c:;
    r2 = (r0) + (0x14u);
    r7 = (r7) + (0x10u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r6 = (sp) + (0x1cu);
    r3 = _cfg_rd32((r0 + 0x10u));
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) - ((r12 >> 1u));
    r3 = (r3) - ((r12 >> 1u));
    r4 = (r4) - (r12);
    _cfg_wr32((sp + 0x18u), r2);
    _cfg_wr32((sp + 0x14u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r6 = (sp) + (0x4u);
    r3 = _cfg_rd32((r0 + 0xcu));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    }
    r3 = (r3) - (r12);
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32(sp, r9);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    r2 = 0x1u;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r3 = _cfg_rd8((r5 + 0x4u));
    r0 = r12;
    r0 = __h18_call_00351bc8(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x6u), r9);
    /* nop/hint */
    goto L_0034f210;
L_0034f1d8:;
    /* nop/hint */
    r0 = __h18_call_00351d38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034f210; }
    _cfg_wr8((r7 + 0x18u), r9);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x6u), r10);
L_0034f204:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!C) { goto L_0034f0d4; }
L_0034f210:;
    sp = (sp) + (0x88u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0034f21c:;
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = (r0) + (0x1u);
    r4 = _cfg_asr32(r0, 1u);
    goto L_0034f140;
L_0034f22c:;
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (N == V) { r3 = 0x0u; }
    if (N != V) { r3 = 0x1u; }
    r2 = (sp) + (0x58u);
    r1 = (sp) + (0x28u);
    r0 = __h18_call_003f5f98(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (sp) + (0x58u); }
    if (Z) { goto L_0034f16c; }
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034fe60, 452)
extern "C" u32 __h18_lift_0034fe60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034fe60");
extern "C" u32 __h18_lift_0034fe60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r4 = 0x0u;
L_0034fe6c:;
    r6 = (r5) + ((r4 << 2u));
    { u32 _a = (r6 + 0x46cu); u32 _wb = (r6 + 0x46cu); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0034fec8; }
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_0034febc; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x1u; }
L_0034febc:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r1, (r0 << 1u), N, Z, C, V);
    if (N != V) { goto L_00350020; }
L_0034fec8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034fe6c; }
    r8 = 0x0u;
L_0034fed8:;
    r6 = (r5) + ((r8 << 2u));
    r7 = (r6) + (0x400u);
    r0 = _cfg_rd32((r6 + 0x46cu));
    r7 = (r7) + (0x6cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0034ff50; }
    r0 = (r0) + ((r0 << 2u));
    r4 = 0x0u;
    r0 = (r5) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_0034ff50; }
L_0034ff04:;
    r0 = _cfg_rd32((r6 + 0x46cu));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = (r4) + (0x1u);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_0034ff48; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x1u; }
L_0034ff48:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0034ff04; }
L_0034ff50:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034fed8; }
    r0 = 0x0u;
    r2 = (r5) + (0x148u);
    r3 = _cfg_rd32((r5 + 0x1cu));
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_0034ff70:;
    r2 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r2 + 0x46cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350008; }
    r1 = (r5) + (0x148u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) | (r12); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0034ffbc; }
    r1 = _cfg_rd32((r2 + 0x47cu));
    r12 = (r5) + ((r0 << 7u));
    r4 = _cfg_asr32(r1, 31u);
    r4 = (r1) + ((r4 >> 28u));
    r4 = (r4) & ~(0xfu);
    r1 = (r1) - (r4);
    r4 = (r5) + (0x148u);
    r12 = (r12) + ((r1 << 3u));
    r12 = (r12) + (0x30u);
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
L_0034ffbc:;
    r1 = _cfg_rd32((r2 + 0x46cu));
    r1 = (r1) + ((r1 << 2u));
    r1 = (r5) + ((r1 << 3u));
    r1 = _cfg_add_f(r1, 0x30cu, N, Z, C, V);
    if (Z) { goto L_0034ffe4; }
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { r1 = 0x2u; }
    if (!Z) { r1 = 0x1u; }
L_0034ffe4:;
    r12 = (r2) + (0x400u);
    r2 = _cfg_rd32((r2 + 0x47cu));
    r12 = (r12) + (0x7cu);
    r2 = (r2) + (r1);
    _cfg_wr32(r12, r2);
    r2 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r1 = (r1) + (r2); }
    if (Z) { _cfg_wr32((r5 + 0x1cu), r1); }
L_00350008:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034ff70; }
    r0 = r5;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00351134(r0, r1, r2, r3);
L_00350020:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e9e34, 452)
extern "C" u32 __h18_lift_003e9e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e9e34");
extern "C" u32 __h18_lift_003e9e34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003e9e7c; case 1u: goto L_003e9e9c; case 2u: goto L_003e9eb4; case 3u: goto L_003e9ed8; case 4u: goto L_003e9efc; case 5u: goto L_003e9f20; case 6u: goto L_003e9f44; case 7u: goto L_003e9f68; case 8u: goto L_003e9f8c; case 9u: goto L_003e9fb0; case 10u: goto L_003e9fd4; default: break; } }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9e7c:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r4;
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb0u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9e9c:;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9eb4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x20u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x2cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9ed8:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x30u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x3cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xbcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9efc:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x40u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x4cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc0u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9f20:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x50u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x5cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x50u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9f44:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x60u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x6cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x60u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9f68:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x70u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x7cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x70u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xccu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9f8c:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x80u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x8cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x80u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd0u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9fb0:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x90u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0x9cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x90u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003e9fd4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0xa0u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0xacu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0xa0u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d6300, 460)
extern "C" u32 __h18_lift_003d6300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6300");
extern "C" u32 __h18_lift_003d6300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x314u);
    r0 = _cfg_rd32((r0 + 0x71cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x308u);
    r1 = 0x493530u;
    s[2] = _cfg_rd32(r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x30cu);
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32(r1);
    r2 = (r4) + (0x400u);
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x5f0u);
    r2 = (r2) + (0x2fcu);
    r4 = (r4) + (0x400u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    r4 = (r4) + (0x2e4u);
    s[7] = _cfg_rd32(r2);
    s[10] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((r2 + 0x8u));
    s[9] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[10]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[8]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    _cfg_wr32((r4 + 0x8u), s[1]);
    s[1] = _cfg_rd32(r4);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[7]));
    _cfg_wr32(r4, s[1]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0035e374, 468)
extern "C" u32 __h18_lift_0035e374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035e374");
extern "C" u32 __h18_lift_0035e374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    sp = (sp) - (0xcu);
    r9 = r0;
    r11 = r1;
    r0 = _cfg_rd32(r1);
    r10 = 0x1u;
    r7 = (r0) + (0x14u);
    r6 = _cfg_rd32((r0 + 0x18u));
    goto L_0035e528;
L_0035e398:;
    r0 = _cfg_rd32((r9 + 0x10u));
    r0 = (r0) + (0xfu);
    r0 = (r0 >> 4u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(sp);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e53c; }
    r0 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r9 + 0x10u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r8;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r8 + r0), r10);
    r1 = _cfg_rd32((r7 + 0x4u));
    goto L_0035e448;
L_0035e3e8:;
    r0 = r1;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_0035e448; }
    r0 = _cfg_rd8((r6 + 0xeu));
    r2 = _cfg_rd8((r1 + 0xeu));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { goto L_0035e448; }
    r5 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r8 + r0), r10);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r4);
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(r1, r0);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = r5;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r1 = r4;
L_0035e448:;
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z) { goto L_0035e3e8; }
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_00237b34(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r9 + 0x10u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e4ec; }
    r2 = r8;
    r1 = r9;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0035d9f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e534; }
    r0 = _cfg_rd32(r11);
    r1 = 0x2u;
    r5 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e53c; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003f7394(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = (sp) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r2 = _cfg_rd32((sp + 0x4u));
    r0 = (r4) + (0x8u);
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd8((r6 + 0xeu));
    r0 = __h18_call_003f734c(r0, r1, r2, r3);
L_0035e4ec:;
    r0 = _cfg_rd32(r9);
    r2 = _cfg_rd32(sp);
    r1 = r8;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r4);
    { u32 _a = r6; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(r1, r0);
    r0 = (r6) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = r6;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r6 = r4;
L_0035e528:;
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (!Z) { goto L_0035e398; }
    r0 = 0x1u;
L_0035e534:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035e53c:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bb61c, 492)
extern "C" u32 __h18_lift_003bb61c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bb61c");
extern "C" u32 __h18_lift_003bb61c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r4) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xdc0u));
    r0 = _cfg_rd32((r0 + 0xdc4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bb64c; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003bb668; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bb668; }
L_003bb64c:;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_003bb660; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_003bb660:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003bb668:;
    r0 = (r4) + (0x9cu);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x631u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bb6a4; }
    r0 = _cfg_rd32((r5 + 0xc5cu));
    r0 = (r0) + (0x1u);
    r2 = _cfg_asr32(r0, 31u);
    r2 = (r0) + ((r2 >> 28u));
    r2 = (r2) & ~(0xfu);
    r0 = (r0) - (r2);
    _cfg_wr32((r5 + 0xc5cu), r0);
L_003bb6a4:;
    r1 = _cfg_rd32((r5 + 0xc74u));
    r4 = (r5) + (0xc00u);
    r8 = (r5) + (0x800u);
    r7 = (r5) + (0xc00u);
    r6 = (r5) + (0xc00u);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    r4 = (r4) + (0x74u);
    r8 = (r8) + (0x3ccu);
    r7 = (r7) + (0x6cu);
    r6 = (r6) + (0x68u);
    r9 = (~(0x0u));
    if (Z) { goto L_003bb744; }
    r0 = 0x2au;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bb744; }
    r0 = r8;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bb744; }
    r0 = r5;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r5 + 0xc74u));
    r0 = _cfg_rd32((r0 + 0x530u));
    r0 = _cfg_rd16((r0 + 0x5au));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003bb744; }
    r2 = _cfg_rd32((r5 + 0xc70u));
    _cfg_wr32((r5 + 0xc6cu), r1);
    _cfg_wr32((r5 + 0xc70u), r9);
    _cfg_wr32((r5 + 0xc68u), r2);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r8;
    _cfg_wr32(r4, r9);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
L_003bb744:;
    r0 = _cfg_rd32((r5 + 0xc68u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003bb77c; }
    r0 = r8;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bb77c; }
    r0 = _cfg_rd32((r5 + 0xc68u));
    _cfg_wr32((r5 + 0xc60u), r0);
    r0 = _cfg_rd32((r5 + 0xc6cu));
    _cfg_wr32((r5 + 0xc64u), r0);
    _cfg_wr32(r6, r9);
    _cfg_wr32(r7, r9);
L_003bb77c:;
    r4 = 0x0u;
    r7 = r4;
L_003bb784:;
    r6 = (r5) + (r4);
    r0 = _cfg_rd8((r6 + 0xc78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bb7f8; }
    r0 = _cfg_rd32((r5 + 0xc64u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003bb7a8; }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_003bb7f8; }
L_003bb7a8:;
    r0 = _cfg_rd32((r5 + 0xc6cu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003bb7bc; }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_003bb7f8; }
L_003bb7bc:;
    r0 = _cfg_rd32((r5 + 0xc74u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003bb7d0; }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_003bb7f8; }
L_003bb7d0:;
    r1 = r4;
    r0 = 0x2au;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bb7f8; }
    r1 = r4;
    r0 = 0x2au;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0xc78u), r7);
L_003bb7f8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_003bb784; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a16c8, 496)
extern "C" u32 __h18_lift_003a16c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a16c8");
extern "C" u32 __h18_lift_003a16c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r4) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a16f8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003a1714; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1714; }
L_003a16f8:;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_003a170c; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_003a170c:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003a1714:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r0) + (0x15c00u);
    r5 = (r5) + (0x124u);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a1740; case 1u: goto L_003a1758; case 2u: goto L_003a1740; case 3u: goto L_003a1828; case 4u: goto L_003a1860; default: break; } }
L_003a1740:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a1758:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1740; }
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    r2 = (r0) + ((r0 << 1u));
    r1 = (r0) + ((r0 << 11u));
    r0 = ((r0 << 5u)) - (r2);
    r1 = (r4) + ((r1 << 1u));
    r0 = (r4) + ((r0 << 2u));
    r4 = (r1) + (0xc00u);
    r0 = (r0) + (0x880u);
    r4 = (r4) + (0x94u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r4 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a181c; }
    r0 = r4;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a17dc; }
    r1 = ((r4) & 0xFFFFu);
    r0 = 0x0u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
L_003a17dc:;
    r0 = r4;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a17fc; }
    r1 = ((r4) & 0xFFFFu);
    r0 = 0x1u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
L_003a17fc:;
    r0 = r4;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a181c; }
    r1 = ((r4) & 0xFFFFu);
    r0 = 0x2u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
L_003a181c:;
    r0 = 0x2u;
L_003a1820:;
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a1828:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1740; }
    r0 = 0x0u;
    _cfg_wr32(r5, r6);
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_0023077c(r0, r1, r2, r3);
L_003a1860:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003a1740; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_003a1820; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    r0 = __h18_call_002306ec(r0, r1, r2, r3);
    r4 = (r4) + (0x15c00u);
    r4 = (r4) + (0x148u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1740; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003afaf0, 496)
extern "C" u32 __h18_lift_003afaf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003afaf0");
extern "C" u32 __h18_lift_003afaf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003afcd8; }
    r1 = _cfg_rd32((r6 + 0x2cu));
    r10 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003afc48; }
    r2 = _cfg_rd32((r6 + 0x24u));
    r3 = (~(0xfu));
    r1 = (r3) + ((r1 << 4u));
    r0 = (r6) + (0x4cu);
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003afb7c; }
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_003afb5c; }
    r12 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r2 + 0xcu), r12);
    r12 = (r0) + (0x8u);
    { u32 _b = r12;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r12 + 0x8u), r2);
    _cfg_wr32((r0 + 0x8u), r10);
    _cfg_wr32((r0 + 0xcu), r10);
L_003afb5c:;
    _cfg_wr32((r0 + 0x4u), r10);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r2 + 0x8u), r0);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r1 + 0xcu), r0);
L_003afb7c:;
    r2 = _cfg_rd32((r6 + 0x2cu));
    r0 = _cfg_rd32((r6 + 0x24u));
    r8 = (r6) + (0x20u);
    r9 = (r2) - (0x1u);
    r1 = (r3) + ((r2 << 4u));
    r1 = (r1) + (r0);
    r3 = (r1) + (0x10u);
    r1 = (r1) - (r0);
    r0 = (r3) - (r0);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 4u)) >= 32u ? 31u : (_cfg_asr32(r1, 4u)));
    r3 = (r2) - (_cfg_asr32(r0, 4u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    r0 = r8;
    r0 = __h18_call_0022c968(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r8 + 0xcu));
    r5 = (r1) + ((r9 << 4u));
    r7 = (r1) + ((r0 << 4u));
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (C) { goto L_003afc28; }
L_003afbcc:;
    r4 = r5;
    r5 = (r5) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003afc04; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003afc1c; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003afc1c;
L_003afc04:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
L_003afc1c:;
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r10);
    if (!C) { goto L_003afbcc; }
L_003afc28:;
    _cfg_wr32((r8 + 0xcu), r9);
    r0 = _cfg_rd32((r6 + 0x50u));
    _cfg_wr32((r0 + 0x8u), r10);
    r0 = _cfg_rd32((r6 + 0x50u));
    _cfg_wr32((r0 + 0xcu), r10);
    r0 = _cfg_rd32((r6 + 0x50u));
    _cfg_wr8((r0 + 0x14u), r10);
    goto L_003afcd8;
L_003afc48:;
    r0 = _cfg_rd32(r6);
    r4 = (r6) + (0x4cu);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x18u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003afc74; }
    _cfg_wr32((r0 + 0x8u), r10);
    _cfg_wr32((r0 + 0xcu), r10);
    _cfg_wr8((r0 + 0x14u), r10);
L_003afc74:;
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003afca8; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003afcc0; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003afcc0;
L_003afca8:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
L_003afcc0:;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0xcu), r4);
    _cfg_wr32((r4 + 0x8u), r4);
    r0 = _cfg_rd32((r6 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003afcdc; }
L_003afcd8:;
    r0 = 0x1u;
L_003afcdc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350ac4, 516)
extern "C" u32 __h18_lift_00350ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00350ac4");
extern "C" u32 __h18_lift_00350ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r4 = r0;
    sp = (sp) - (0x24u);
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a4e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350ba4; }
    r0 = _cfg_rd32((r4 + 0x1c4u));
    r11 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00350cbc; }
    r9 = 0x1u;
    r5 = 0x0u;
    r10 = 0x7u;
    r8 = (r4) + (0x550u);
L_00350b0c:;
    r0 = (r5) + ((r5 << 1u));
    r6 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r6 + 0x1d8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350ca4; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r7 = (r4) + ((r5 << 2u));
    r2 = (sp) + (0x14u);
    r1 = _cfg_rd32((r7 + 0x2c8u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a620(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_00350ca4; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r7 + 0x2c8u));
    r3 = (sp) + (0x18u);
    r2 = (sp) + (0x20u);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32(r0);
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0xcu);
    r0 = __h18_call_0023a54c(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0xffu), N, Z);
    /* nop/hint */
    if (Z) { goto L_00350b88; }
    _cfg_wr32((r4 + 0xcu), r10);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x80u);
    goto L_00350ba0;
L_00350b88:;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (C) { goto L_00350bac; }
    _cfg_wr32((r4 + 0xcu), r10);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x100u);
L_00350ba0:;
    _cfg_wr32(r8, r0);
L_00350ba4:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_00350bac:;
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r6 + 0x1c8u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r6 + 0x1ccu), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r6 + 0x1d0u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (0x10u);
    _cfg_wr32((r6 + 0x1d4u), r1);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = (r0) - (0x10u);
    _cfg_wr32((sp + 0x8u), r1);
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x1d8u), r0);
    if (Z) { goto L_00350c6c; }
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r7 + 0x2c8u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x2e8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r4) + ((r5 << 3u)); }
    if (!Z && (N == V)) { r2 = _cfg_rd32((r1 + 0x28cu)); }
    if (Z || (N != V)) { goto L_00350ca4; }
L_00350c38:;
    r1 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00350c98; }
    r1 = (r0) + ((r0 << 2u));
    r1 = (r4) + ((r1 << 3u));
    r1 = _cfg_add_f(r1, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00350c98; }
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00350c98; }
    goto L_00350c7c;
L_00350c6c:;
    _cfg_wr32((r4 + 0xcu), r10);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x200u);
    goto L_00350ba0;
L_00350c7c:;
    r1 = _cfg_rd32((r6 + 0x1ccu));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00350c98; }
    _cfg_wr32((r4 + 0xcu), r10);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x400u);
    goto L_00350ba0;
L_00350c98:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00350c38; }
L_00350ca4:;
    r0 = _cfg_rd32((r4 + 0x1c4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00350b0c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350ba4; }
L_00350cbc:;
    _cfg_wr32((r4 + 0xcu), r11);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00370ca4, 528)
extern "C" u32 __h18_lift_00370ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370ca4");
extern "C" u32 __h18_lift_00370ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r5 = 0x0u;
    r9 = r1;
    r10 = r5;
    r1 = _cfg_rd8((r0 + 0x1f7u));
    r0 = 0x1u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00370db8; }
    r7 = _cfg_rd32((r4 + 0x8u));
    r8 = _cfg_rd32((r7 + 0xbcu));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370eac; }
    r0 = _cfg_rd32(r9);
    r1 = (r8 << 2u);
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x80000000u); }
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00370eac; }
    r1 = _cfg_rd32((r4 + 0x164u));
    r6 = r0;
    _cfg_wr32((r4 + 0x168u), r1);
    r0 = _cfg_rd32((r4 + 0x160u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00370d28; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370d28:;
    r0 = _cfg_rd32((r4 + 0x16cu));
    _cfg_wr32((r4 + 0x164u), r6);
    _cfg_wr32((r4 + 0x160u), r9);
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r8);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x16cu), r0);
    _cfg_wr32((r4 + 0x168u), r6);
    r0 = _cfg_rd32((r4 + 0x188u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r11 = 0x1u; }
    if (Z) { r11 = 0x0u; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00370eac; }
L_00370d64:;
    r1 = _cfg_rd32((r7 + 0xc0u));
    r0 = (r7) + (0xc0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370d94; }
    r0 = (r0) + ((r6 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
L_00370d94:;
    r3 = r9;
    r2 = r4;
    r1 = r11;
    r0 = __h18_call_00373e14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x80000000u); }
    r1 = (r5 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00370eac; }
    goto L_00370e8c;
L_00370db8:;
    r0 = _cfg_rd32((r4 + 0x218u));
    r2 = 0x4u;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x188u));
    _cfg_wr32((r4 + 0x188u), r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0) + (0x164u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r1) - (r0);
    r6 = _cfg_asr32(r0, 2u);
    r0 = _cfg_rd32(r9);
    r1 = (r6 << 2u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x80000000u); }
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00370eac; }
    r1 = _cfg_rd32((r4 + 0x164u));
    r7 = r0;
    _cfg_wr32((r4 + 0x168u), r1);
    r0 = _cfg_rd32((r4 + 0x160u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00370e2c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370e2c:;
    r0 = _cfg_rd32((r4 + 0x16cu));
    _cfg_wr32((r4 + 0x164u), r7);
    _cfg_wr32((r4 + 0x160u), r9);
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r6);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x16cu), r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x168u), r7);
    if (Z || (N != V)) { goto L_00370eac; }
L_00370e58:;
    r1 = _cfg_rd32((r4 + 0x218u));
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = _cfg_rd32((r1 + 0x14u));
    r12 = (r2) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x164u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    _cfg_wr32((r4 + 0x168u), r12);
    r0 = (r0) + (0x1u);
    if (!Z) { _cfg_wr32(r2, r1); }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_00370e58; }
    goto L_00370eac;
L_00370e8c:;
    r1 = _cfg_rd32((r4 + 0x168u));
    r6 = (r6) + (0x1u);
    r3 = (r1) + (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x168u), r3);
    if (!Z) { _cfg_wr32(r1, r0); }
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (N != V) { goto L_00370d64; }
L_00370eac:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8e64, 544)
extern "C" u32 __h18_lift_003e8e64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8e64");
extern "C" u32 __h18_lift_003e8e64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r5 = r1;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003e8eb0; case 1u: goto L_003e8edc; case 2u: goto L_003e8f0c; case 3u: goto L_003e8f40; case 4u: goto L_003e8fbc; case 5u: goto L_003e8fd4; case 6u: goto L_003e8fe8; case 7u: goto L_003e9000; default: break; } }
    goto L_003e9078;
L_003e8eb0:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e8ed4; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8ed4:;
    _cfg_wr32(r5, s[0]);
    goto L_003e8f04;
L_003e8edc:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e8f00; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00380c70(r0, r1, r2, r3);
L_003e8f00:;
    _cfg_wr32(r5, r0);
L_003e8f04:;
    r4 = (r4) | (0x1u);
    goto L_003e9078;
L_003e8f0c:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r0 = (r1) & (0x2u); }
    if (!Z) { r0 = (((r0 >> 1u)) >= 32u ? 0u : ((r0) >> (((r0 >> 1u)) & 31u))); }
    if (!Z) { goto L_003e8f34; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00380cb0(r0, r1, r2, r3);
L_003e8f34:;
    r4 = (r4) | (0x1u);
    _cfg_wr8(r5, r0);
    goto L_003e9078;
L_003e8f40:;
    s[16] = s[0];
    r7 = _cfg_rd32(r0);
    _cfg_logic_f((r7) & (0x4u), N, Z);
    if (!Z) { goto L_003e8f7c; }
    s[0] = s[16];
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e8f74; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8f74:;
    _cfg_wr32(r5, s[0]);
    r4 = (r4) | (0x1u);
L_003e8f7c:;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    if (!Z) { goto L_003e9078; }
    r0 = _cfg_rd32(r6);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { goto L_003e8fb0; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8fb0:;
    _cfg_wr32((r5 + 0x4u), s[0]);
    r4 = (r4) | (0x2u);
    goto L_003e9078;
L_003e8fbc:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_003e8c7c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e8fe0;
L_003e8fd4:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_003e919c(r0, r1, r2, r3);
L_003e8fe0:;
    r4 = r0;
    goto L_003e9078;
L_003e8fe8:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_003e9084(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_003e9078;
L_003e9000:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e9024; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9024:;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003e9078; }
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003e9078; }
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    r1 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = (r0 + (r1 << 2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r5); }
    if (Z) { _cfg_wr32(r5, r8); }
    if (!Z) { _cfg_wr32(r5, r0); }
    goto L_003e8f04;
L_003e9078:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c7f18, 560)
extern "C" u32 __h18_lift_003c7f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c7f18");
extern "C" u32 __h18_lift_003c7f18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    sp = (sp) - (0x10u);
    r3 = 0x0u;
    r0 = _cfg_rd32((r0 + 0xa0u));
    lr = 0x2u;
L_003c7f30:;
    r4 = (r3) + ((r3 << 1u));
    r12 = (r0) + ((r4 << 3u));
    r12 = _cfg_rd16s(r12);
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c8100; }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003c8108; }
    r12 = (lr) + ((r4 << 3u));
    r12 = _cfg_rd16s((r0 + r12));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { goto L_003c8108; }
    r3 = (r3) + ((r3 << 1u));
    r1 = 0xau;
    r2 = 0x8u;
    r1 = (r1) + ((r3 << 3u));
    r12 = 0x7u;
    r2 = (r2) + ((r4 << 3u));
    r12 = (r12) + ((r4 << 3u));
    r3 = _cfg_rd16s((r0 + r2));
    r1 = _cfg_rd16s((r0 + r1));
    r2 = _cfg_rd8((r0 + r12));
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = 0xcu;
    r12 = (r1) + ((r4 << 3u));
    r3 = 0x6u;
    r2 = 0x5u;
    r1 = 0x4u;
    r3 = (r3) + ((r4 << 3u));
    r2 = (r2) + ((r4 << 3u));
    r1 = (r1) + ((r4 << 3u));
    r12 = (r12) + (r0);
    r3 = _cfg_rd8((r0 + r3));
    r2 = _cfg_rd8((r0 + r2));
    r1 = _cfg_rd8((r0 + r1));
    s[0] = _cfg_rd32(r12);
    r0 = r5;
    r0 = __h18_call_0034056c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xa0u));
    r1 = 0x10u;
    r1 = (r1) + ((r4 << 3u));
    r2 = 0x15u;
    r12 = 0x14u;
    r1 = _cfg_rd32((r0 + r1));
    r2 = (r2) + ((r4 << 3u));
    lr = (r12) + ((r4 << 3u));
    r12 = _cfg_rd8((r0 + r2));
    r3 = 0x13u;
    r3 = (r3) + ((r4 << 3u));
    r2 = _cfg_rev32(r1);
    r6 = _cfg_rd8((r0 + r3));
    r0 = _cfg_rd8((r0 + lr));
    r1 = _cfg_rev32(r1);
    r3 = (r2) & ~(0xffu);
    r1 = (r1) & ~(0xffu);
    r2 = (r0) - (0x100u);
    r3 = (r3) | (r12);
    r1 = (r1) | (r6);
    r0 = r5;
    r0 = __h18_call_002e234c(r0, r1, r2, r3);
    r7 = _cfg_rd32((r5 + 0xa0u));
    r0 = 0x16u;
    r0 = (r0) + ((r4 << 3u));
    r6 = 0x80808081u;
    r3 = _cfg_rd8((r7 + r0));
    r1 = 0x17u;
    r2 = 0x0u;
    r10 = (r1) + ((r4 << 3u));
    r12 = ((r3 << 8u)) - (r3);
    r3 = r12;
    r4 = r12;
    lr = r12;
    r0 = r2;
    { u64 _p = ((static_cast<u64>(r12) << 32) | static_cast<u64>(r0)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r3))); r0 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r1 = r2;
    r9 = 0xc7u;
    r8 = 0x96u;
    r0 = _cfg_asr32(r12, 7u);
    r0 = (r0) - (_cfg_asr32(r12, 31u));
    r12 = lr;
    r5 = (r0 << 24u);
    r0 = r1;
    { u64 _p = ((static_cast<u64>(r12) << 32) | static_cast<u64>(r1)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(lr))); r1 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r0)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r4))); r0 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r12, 7u);
    r1 = (r1) - (_cfg_asr32(r12, 31u));
    lr = r2;
    r0 = _cfg_asr32(r3, 7u);
    r0 = (r0) - (_cfg_asr32(r3, 31u));
    r1 = (r5) + ((r1 << 16u));
    r0 = (r1) + ((r0 << 8u));
    r1 = 0x439cf8u;
    r0 = (r0) + (0xffu);
    r4 = lr;
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd8((r7 + r10));
    r12 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r9))));
    r7 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r8))));
    r1 = (r1) + ((r1 << 3u));
    { u64 _p = ((static_cast<u64>(r12) << 32) | static_cast<u64>(lr)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r12))); lr = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    { u64 _p = ((static_cast<u64>(r7) << 32) | static_cast<u64>(r4)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r7))); r4 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r3 = r12;
    r12 = _cfg_asr32(r12, 7u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r12 = 0x439ce0u;
    r5 = (r1 << 2u);
    r1 = 0x439ce2u;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r5))); r2 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    _cfg_wr8(r12, r3);
    r3 = _cfg_asr32(r7, 7u);
    r0 = (r3) - (_cfg_asr32(r7, 31u));
    r3 = 0x439ce1u;
    _cfg_wr8(r3, r0);
    r0 = _cfg_asr32(r5, 7u);
    r0 = (r0) - (_cfg_asr32(r5, 31u));
    _cfg_wr8(r1, r0);
L_003c8100:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003c8108:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x50u, N, Z, C, V);
    if (N != V) { goto L_003c7f30; }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// DECOMP_FUNC(0x0039c2b8, 568)
extern "C" u32 __h18_lift_0039c2b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039c2b8");
extern "C" u32 __h18_lift_0039c2b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c318; }
    r6 = (r4) + (0x800u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r7 = 0x2u;
    r6 = (r6) + (0x48u);
    if (Z) { goto L_0039c414; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0039c314; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_0039c498; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = (r4) + (0x4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
L_0039c314:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0039c318:;
    r2 = 0x0u;
    r1 = (r2) - (0x140u);
    r0 = (r4) + (0x164u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x251u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c358; }
    r0 = 0x49f91cu;
    _cfg_wr8((r0 + 0x251u), r8);
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039c3f0; }
    r0 = __h18_call_0025a318(r0, r1, r2, r3);
L_0039c358:;
    /* nop */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x178u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r7 = 0x1u;
    r0 = (r0) & ~(0x2u);
    r0 = (r0) | (0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    r6 = r0;
    _cfg_wr32((r4 + 0x8u), r7);
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039c314; }
    r0 = r6;
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    r5 = r0;
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_0039fa54(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0039fa7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x64u, N, Z, C, V);
    r0 = r4;
    _cfg_wr32((r4 + 0x18u), r8);
    if (N != V) { goto L_0039c404; }
    r1 = r5;
    _cfg_wr8((r0 + 0xcu), r8);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0023187c(r0, r1, r2, r3);
L_0039c3f0:;
    /* nop */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0039c358;
L_0039c404:;
    r1 = r5;
    _cfg_wr8((r0 + 0xcu), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002316a0(r0, r1, r2, r3);
L_0039c414:;
    r5 = (r4) + (0x198u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (!Z) { _cfg_wr32((r4 + 0x8u), r7); }
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r7;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_0039c314; }
L_0039c464:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_0039c488; }
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0039c488:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0039c464; }
    goto L_0039c4c8;
L_0039c498:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_0039c4bc; }
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0039c4bc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0039c498; }
L_0039c4c8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039c944, 576)
extern "C" u32 __h18_lift_0039c944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c944");
extern "C" u32 __h18_lift_0039c944(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r5 = (r4) + (0x5a00u);
    r6 = (r4) + (0x100u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r0 + 0x10u));
    s[16] = 0x0u;
    r7 = 0x1u;
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    r5 = (r5) + (0x8du);
    r6 = (r6) + (0x62u);
    if (Z) { goto L_0039c9e8; }
    r1 = sp;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002c01b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c99c; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039ca9c; }
L_0039c99c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x30000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd8s((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x3cu), s[16]); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x40u), s[16]); }
    if (!Z && (N == V)) { goto L_0039c9dc; }
    s[2] = _cfg_rd32((r4 + 0x44u));
    s[3] = _cfg_rd32((r4 + 0x4cu));
    s[0] = _cfg_rd32((r4 + 0x48u));
    s[1] = _cfg_rd32((r4 + 0x50u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x3cu), s[2]);
    _cfg_wr32((r4 + 0x40u), s[0]);
L_0039c9dc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (!Z) { goto L_0039ca90; }
L_0039c9e8:;
    s[0] = _cfg_rd32((r4 + 0x3cu));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039ca18; }
    s[1] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x3cu), s[16]); }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x40u), s[16]); }
    if (Z || (N != V)) { goto L_0039ca90; }
L_0039ca18:;
    r0 = 0x44cdc8u;
    s[1] = _cfg_rd32(r0);
    r0 = r6;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x40u), s[0]);
    r0 = __h18_call_0039fa68(r0, r1, r2, r3);
    s[16] = s[0];
    r0 = r6;
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((r4 + 0x3cu));
    s[2] = r1;
    r1 = sp;
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r4 + 0x40u));
    s[0] = r0;
    r0 = r6;
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = __h18_call_00231b38(r0, r1, r2, r3);
    _cfg_wr8(r5, r7);
L_0039ca90:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0039ca9c:;
    r0 = r6;
    r0 = __h18_call_0039fa68(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[3] = _cfg_rd32((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x34u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = (sp) + (0x8u);
    r0 = r6;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x8u), s[1]);
    s[1] = _cfg_rd32(sp);
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[2] = _cfg_rd32((r4 + 0x38u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = __h18_call_00231b38(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_rd32((r4 + 0x44u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0039cb34; }
    s[2] = _cfg_rd32(sp);
    s[3] = _cfg_rd32((r4 + 0x48u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0039cb34; }
    r0 = _cfg_rd8s((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr8((r4 + 0x54u), r0); }
    goto L_0039cb5c;
L_0039cb34:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32((r4 + 0x4cu), s[1]);
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x44u), s[0]);
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x48u), s[0]);
L_0039cb5c:;
    _cfg_wr8(r5, r7);
    goto L_0039c9dc;
    return r0;
}

// DECOMP_FUNC(0x0035e548, 588)
extern "C" u32 __h18_lift_0035e548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e548");
extern "C" u32 __h18_lift_0035e548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r6 = r3;
    _cfg_wr32(r0, r1);
    r3 = _cfg_rd32((r2 + 0x4u));
    r4 = r0;
    r12 = r1;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    r5 = r2;
    r0 = 0x0u;
    if (Z) { goto L_0035e584; }
L_0035e574:;
    r3 = _cfg_rd32((r3 + 0x4u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_0035e574; }
L_0035e584:;
    r1 = 0xfu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = (r1) + ((r0 << 2u));
    r1 = (r0 >> 4u);
    r0 = r12;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x14u), r0);
    if (Z) { goto L_0035e724; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r7 = 0x1u;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0035e5d8; }
L_0035e5bc:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r2 = (r2) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_0035e5bc; }
L_0035e5d8:;
    r0 = _cfg_rd32(r4);
    r8 = (r4) + (0x4u);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e720; }
    r0 = _cfg_add_f(r5, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035c2f8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r8);
    r3 = 0x1u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r8, r5);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x4u), r5);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0035c260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e720; }
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = r4;
    _cfg_wr8(r1, r7);
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = __h18_call_00237b34(r0, r1, r2, r3);
    r1 = (sp) + (0x4u);
    r0 = r4;
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0035e2a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((r4 + 0x8u)); }
    if (Z) { goto L_0035e724; }
    goto L_0035e6f0;
L_0035e668:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = (r5) + (0x14u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0035e6ec; }
    r1 = sp;
    r0 = r4;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0035dff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e720; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = (r5) + (0x14u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0035e6ec; }
    r1 = sp;
    r0 = r4;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0035daec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e720; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = (r5) + (0x14u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0035e6ec; }
    r1 = sp;
    r0 = r4;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0035e374(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e720; }
L_0035e6ec:;
    r7 = _cfg_rd32((r7 + 0x4u));
L_0035e6f0:;
    r0 = (r4) + (0x4u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    r5 = r7;
    if (!Z) { goto L_0035e668; }
    r12 = _cfg_rd32((r4 + 0x8u));
    r0 = r12;
L_0035e708:;
    r1 = (r4) + (0x4u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { goto L_0035e708; }
    r5 = _cfg_rd32(r6);
    goto L_0035e77c;
L_0035e720:;
    r0 = 0x0u;
L_0035e724:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035e72c:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r6 = 0x0u;
    r0 = r6;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (C && !Z) { r1 = _cfg_rd32((r12 + 0x24u)); }
    if (!C || Z) { goto L_0035e774; }
L_0035e744:;
    r3 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e768; }
    r3 = _cfg_rd32((r4 + 0x14u));
    r3 = _cfg_rd32((r3 + (r0 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_0035e768; }
    r6 = 0x1u;
    goto L_0035e774;
L_0035e768:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_0035e744; }
L_0035e774:;
    _cfg_wr8((r12 + 0x2cu), r6);
    r12 = _cfg_rd32((r12 + 0x4u));
L_0035e77c:;
    r0 = (r4) + (0x4u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_0035e72c; }
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003afce0, 600)
extern "C" u32 __h18_lift_003afce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003afce0");
extern "C" u32 __h18_lift_003afce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aff2c; }
    r0 = _cfg_rd32((r5 + 0x48u));
    r2 = (r5) + (0x30u);
    lr = _cfg_rd32((r5 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { r1 = 0x0u; }
    r4 = 0x0u;
    if (!Z) { r1 = (r0) + ((lr << 4u)); }
    r0 = _cfg_rd32((r2 + 0x18u));
    r12 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x14u)); }
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_003afd60; }
    r0 = _cfg_rd32((r12 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r12 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (Z) { r3 = _cfg_rd32((r12 + 0x4u)); }
    if (Z) { r0 = _cfg_rd32((r2 + 0xcu)); }
    if (Z) { goto L_003afd60; }
    r7 = _cfg_rd32((r12 + 0x10u));
    r12 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r3 = (r12) + ((r0 << 4u));
    if (!C || Z) { r0 = (r0) + (r6); }
L_003afd60:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(lr, r0, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (Z) { goto L_003afe14; }
L_003afd78:;
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r2 + 0x4u));
    r1 = (r1) + (0x10u);
    lr = (lr) + (0x1u);
    r0 = _cfg_rd32((r0 + 0xcu));
    r4 = (r4) + (r0);
    r0 = _cfg_rd32((r2 + 0xcu));
    r0 = (r3) + ((r0 << 4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = _cfg_rd32((r2 + 0x18u));
    if (Z) { r1 = r3; }
    r3 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r2 + 0x14u));
    if (Z) { r12 = 0x0u; }
    if (Z) { goto L_003afdf0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r3 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (Z) { { u32 _a = (r3 + 0x4u); u32 _wb = (r3 + 0x4u); r12 = _cfg_rd32(_a); r3 = _wb; } }
    if (Z) { r0 = _cfg_rd32((r3 + 0x8u)); }
    if (Z) { goto L_003afdf0; }
    r7 = _cfg_rd32((r3 + 0x10u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C && !Z) { r6 = _cfg_rd32((r3 + 0x4u)); }
    if (C && !Z) { r12 = (r6) + ((r0 << 4u)); }
    if (C && !Z) { goto L_003afdf0; }
    r7 = _cfg_rd32((r3 + 0x4u));
    r12 = (r7) + ((r0 << 4u));
    r0 = (r0) + (r6);
L_003afdf0:;
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(lr, r0, N, Z, C, V); }
    if (!Z) { goto L_003afe08; }
    (void)_cfg_sub_f(r2, r2, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003afe0c; }
L_003afe08:;
    r0 = 0x0u;
L_003afe0c:;
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { goto L_003afd78; }
L_003afe14:;
    r1 = (r5) + (0x4cu);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_003fbe64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003aff30; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = (r5) + (0x4u);
    r2 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    r3 = _cfg_rd32((r0 + 0xcu));
    r12 = _cfg_rd32((r0 + 0x4u));
    if (Z) { r1 = 0x0u; }
    if (!Z) { r1 = (r1) + (r2); }
    r1 = (r1) + (r4);
    r12 = (r12) + (r3);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!C || Z) { r1 = (r1) - (r3); }
    r3 = _cfg_rd32((r5 + 0x50u));
    r6 = _cfg_rd32((r0 + 0x4u));
    lr = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) + (r4);
    r3 = _cfg_rd32((r3 + 0xcu));
    r12 = (r1) + (r3);
    r1 = (r6) + (lr);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x18u));
    if (!C || Z) { r12 = (r12) - (lr); }
    lr = (r2) + (r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = r0;
    if (Z) { r3 = 0x0u; }
    if (!Z) { r3 = (r6) + (r1); }
    r7 = _cfg_rd32((r2 + 0xcu));
    r3 = (r3) + (r4);
    r1 = (r1) + (r4);
    r6 = (r6) + (r7);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    r6 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    _cfg_wr32(_b + 8u, lr);
    }
    if (!C || Z) { r3 = (r3) - (r7); }
    r1 = r2;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_003fba74(r0, r1, r2, r3);
    r4 = (r5) + (0x4cu);
    r5 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003aff08; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aff20; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003aff20;
L_003aff08:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
L_003aff20:;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0xcu), r4);
    _cfg_wr32((r4 + 0x8u), r4);
L_003aff2c:;
    r0 = 0x1u;
L_003aff30:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035729c, 604)
extern "C" u32 __h18_lift_0035729c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0035729c");
extern "C" u32 __h18_lift_0035729c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x4u);
    r4 = r0;
    r12 = r2;
    r0 = (~(0x0u));
    r2 = r3;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((sp + 0x38u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = r12;
    r0 = __h18_call_003ded0c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357334; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r2 = 0x0u;
    lr = 0x2u;
    r12 = (r0) + (0x2u);
    r5 = (r0) + (0x4u);
    r6 = (r0) + (0x6u);
    r7 = (r0) + (0x8u);
    r8 = (r0) + (0xau);
L_003572f4:;
    r1 = (~(0x0u));
    r1 = (r1) & ((r2 << 2u));
    r10 = 0x1u;
    r9 = (lr) + ((r2 << 2u));
    r10 = (r10) + ((r2 << 2u));
    _cfg_wr16(r0, r1);
    r0 = (r0 + 0xcu);
    _cfg_wr16(r12, r9);
    r12 = (r12 + 0xcu);
    r11 = 0x3u;
    _cfg_wr16(r5, r10);
    r5 = (r5 + 0xcu);
    r11 = (r11) + ((r2 << 2u));
    _cfg_wr16(r6, r9);
    r6 = (r6 + 0xcu);
    _cfg_wr16(r7, r10);
    r7 = (r7 + 0xcu);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr16(r8, r11);
    r8 = (r8 + 0xcu);
    if (!Z) { goto L_003572f4; }
L_00357334:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + ((r1 << 3u));
    r1 = (r1 << 4u);
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r1 << 2u);
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    /* nop/hint */
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x7a0u), r0);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x7a8u), r1);
    r0 = (r2) + ((r2 << 1u));
    r0 = (r0 << 1u);
    _cfg_wr32((r4 + 0x7a4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = r0;
    sp = (sp) + (0x14u);
    r0 = (r4) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r0 = r0;
    r12 = 0x0u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r3 = r12;
L_003573b0:;
    r4 = ((r3 << 3u)) - (r3);
    r4 = (r0) + ((r4 << 4u));
    r4 = _cfg_rd32((r4 + 0x160u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357468; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (N != V) { goto L_003573b0; }
L_003573d0:;
    r3 = 0x0u;
    r5 = (~(0x0u));
L_003573d8:;
    r4 = (r1) + ((r3 << 2u));
    r4 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r12) + ((r3 << 2u)); }
    if (Z) { _cfg_wr32((r4 + 0x40u), r5); }
    if (Z) { goto L_00357400; }
    r6 = _cfg_rd8((r4 + 0x2u));
    r4 = (r12) + ((r3 << 2u));
    _cfg_wr32((r4 + 0x40u), r6);
    _cfg_wr32(r12, r2);
L_00357400:;
    r4 = (r1) + (r3);
    r6 = (r12) + (r3);
    r4 = _cfg_rd8((r4 + 0x4u));
    _cfg_wr8((r6 + 0x4u), r4);
    r6 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_003574b8; }
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_00357478; case 1u: goto L_00357478; case 2u: goto L_00357480; case 3u: goto L_00357488; case 4u: goto L_00357480; case 5u: goto L_00357480; case 6u: goto L_00357488; case 7u: goto L_00357490; case 8u: goto L_00357498; case 9u: goto L_00357498; case 10u: goto L_003574a0; case 11u: goto L_003574a8; case 12u: goto L_00357488; case 13u: goto L_00357488; case 14u: goto L_00357490; case 15u: goto L_003574b0; default: break; } }
    goto L_003574b8;
L_00357468:;
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r0) + ((r3 << 4u));
    r12 = (r3) + (0x160u);
    goto L_003573d0;
L_00357478:;
    r4 = 0x1u;
    goto L_003574bc;
L_00357480:;
    r4 = 0x2u;
    goto L_003574bc;
L_00357488:;
    r4 = 0x4u;
    goto L_003574bc;
L_00357490:;
    r4 = 0x8u;
    goto L_003574bc;
L_00357498:;
    r4 = 0x3u;
    goto L_003574bc;
L_003574a0:;
    r4 = 0x6u;
    goto L_003574bc;
L_003574a8:;
    r4 = 0xcu;
    goto L_003574bc;
L_003574b0:;
    r4 = 0x10u;
    goto L_003574bc;
L_003574b8:;
    r4 = 0x0u;
L_003574bc:;
    r6 = (r12) + ((r3 << 2u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    _cfg_wr32((r6 + 0x10u), r4);
    if (!C) { goto L_003573d8; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    r1 = 0x0u;
    _cfg_wr8(r0, r1);
    return r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035f71c, 616)
extern "C" u32 __h18_lift_0035f71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f71c");
extern "C" u32 __h18_lift_0035f71c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = 0x1u;
    r4 = r1;
    r5 = r2;
    _cfg_wr32(r2, r6);
    r0 = __h18_call_0035a2c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r7 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_0035f760; case 1u: goto L_0035f778; case 2u: goto L_0035f7fc; case 3u: goto L_0035f97c; case 4u: goto L_0035f928; case 5u: goto L_0035f940; case 6u: goto L_0035f95c; default: break; } }
    goto L_0035f97c;
L_0035f760:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8(r4, r7); }
    if (Z) { goto L_0035f7c0; }
    goto L_0035f97c;
L_0035f778:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8(r4, r6); }
    if (Z) { goto L_0035f7c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035f7a8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_0035f7c4; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_0035f97c; }
    goto L_0035f7e0;
L_0035f7a8:;
    r0 = 0x2u;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r6);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_0035f7c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f7c4:;
    r0 = 0x3u;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r6);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f7e0:;
    r0 = 0xeu;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r6);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f7fc:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0035f97c; case 1u: goto L_0035f83c; case 2u: goto L_0035f848; case 3u: goto L_0035f888; case 4u: goto L_0035f8a8; case 5u: goto L_0035f868; case 6u: goto L_0035f97c; case 7u: goto L_0035f97c; case 8u: goto L_0035f908; case 9u: goto L_0035f8c8; case 10u: goto L_0035f8e8; default: break; } }
    goto L_0035f97c;
L_0035f83c:;
    r0 = 0x4u;
    _cfg_wr8(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f848:;
    r1 = 0x5u;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f868:;
    r1 = 0x8u;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f888:;
    r1 = 0x6u;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f8a8:;
    r1 = 0x7u;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f8c8:;
    r1 = 0xcu;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f8e8:;
    r1 = 0xdu;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f908:;
    r1 = 0x9u;
    r0 = 0x4u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f928:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r0 = 0xbu; }
    if (Z) { goto L_0035f954; }
    goto L_0035f97c;
L_0035f940:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { r0 = 0xau; }
    if (!Z) { goto L_0035f97c; }
L_0035f954:;
    _cfg_wr8(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035f95c:;
    /* nop/hint */
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0035f954; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = 0xfu; }
    if (Z) { goto L_0035f954; }
L_0035f97c:;
    _cfg_wr32(r5, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003372e0, 632)
extern "C" u32 __h18_lift_003372e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003372e0");
extern "C" u32 __h18_lift_003372e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[784];
    _cfg_zero_sp(sp_buf, 784u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 784));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    sp = (sp) - (0x290u);
    r0 = _cfg_rd32((sp + 0x290u));
    r1 = _cfg_rd16((r0 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0033b02c(r0, r1, r2, r3); }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x290u));
    r4 = (sp) + (0x8u);
    r1 = (sp) + (0xd4u);
    r0 = __h18_call_00337980(r0, r1, r2, r3);
    r10 = 0x0u;
    r0 = _cfg_rd32((sp + 0x290u));
    r3 = r10;
    r2 = r10;
    r1 = (r4) + (0xccu);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_00256078(r0, r1, r2, r3);
    r8 = 0x0u;
    r11 = 0xfc00u;
L_0033733c:;
    r0 = (r9) + (r8);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00337540; }
    r6 = (sp) + (0xd4u);
    r0 = r8;
    r0 = __h18_call_0025452c(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x2u;
    _cfg_wr8((sp + 0xd4u), r0);
    r0 = r7;
    r0 = __h18_call_0023ecd8(r0, r1, r2, r3);
    _cfg_wr16((sp + 0xdcu), r0);
    r0 = _cfg_rd16((r7 + 0x46u));
    r1 = (~(0x0u));
    _cfg_wr16((sp + 0xd8u), r1);
    _cfg_wr16((sp + 0xd6u), r0);
    _cfg_wr16((sp + 0xdau), r1);
    _cfg_wr8((sp + 0x1a8u), r10);
    r1 = _cfg_rd16((r7 + 0x2au));
    r0 = (sp) + (0x100u);
    r4 = 0x0u;
    _cfg_wr16((r0 + 0xaau), r1);
    r1 = _cfg_rd16((r7 + 0xeu));
    _cfg_wr16((r0 + 0xacu), r1);
    r1 = _cfg_rd16((r7 + 0x2cu));
    _cfg_wr16((r0 + 0xaeu), r1);
    r1 = _cfg_rd16((r7 + 0x10u));
    _cfg_wr16((r0 + 0xb0u), r1);
    r1 = _cfg_rd16((r7 + 0x12u));
    _cfg_wr16((r0 + 0xb2u), r1);
    r1 = _cfg_rd16((r7 + 0x14u));
    _cfg_wr16((r0 + 0xb4u), r1);
    r1 = _cfg_rd16((r7 + 0x16u));
    _cfg_wr16((r0 + 0xb6u), r1);
    r1 = _cfg_rd16((r7 + 0x18u));
    _cfg_wr16((r0 + 0xb8u), r1);
    r1 = _cfg_rd16((r7 + 0x1au));
    _cfg_wr16((r0 + 0xbau), r1);
    r0 = _cfg_rd32((sp + 0x1aau));
    _cfg_wr32((sp + 0x1bcu), r0);
    r0 = _cfg_rd32((sp + 0x1aeu));
    _cfg_wr32((sp + 0x1c0u), r0);
    r0 = _cfg_rd32((sp + 0x1b2u));
    _cfg_wr32((sp + 0x1c4u), r0);
    r0 = _cfg_rd32((sp + 0x1b6u));
    _cfg_wr32((sp + 0x1c8u), r0);
    r0 = (sp) + (0x100u);
    r1 = _cfg_rd16((r0 + 0xbau));
    _cfg_wr16((r0 + 0xccu), r1);
    r1 = _cfg_rd16((r7 + 0x44u));
    _cfg_wr16((r0 + 0xceu), r1);
    _cfg_wr16((r0 + 0xd0u), r10);
    _cfg_wr16((r0 + 0xd2u), r10);
    r1 = _cfg_rd8((r7 + 0x48u));
    _cfg_wr16((r0 + 0xd4u), r1);
    _cfg_wr32((sp + 0x258u), r10);
    _cfg_wr32((sp + 0x220u), r10);
    _cfg_wr32((sp + 0x224u), r10);
    _cfg_wr32((sp + 0x228u), r10);
    _cfg_wr32((sp + 0x22cu), r10);
    _cfg_wr32((sp + 0x230u), r10);
    _cfg_wr32((sp + 0x234u), r10);
    _cfg_wr32((sp + 0x238u), r10);
    _cfg_wr32((sp + 0x23cu), r10);
    _cfg_wr32((sp + 0x240u), r10);
    _cfg_wr32((sp + 0x244u), r10);
    _cfg_wr32((sp + 0x248u), r10);
    _cfg_wr32((sp + 0x24cu), r10);
    _cfg_wr32((sp + 0x250u), r10);
    _cfg_wr32((sp + 0x254u), r10);
L_0033745c:;
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00258020(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r5 = (r1) + (0x100u);
    r0 = (r0) & ~(0xfc00u);
    r1 = _cfg_rd16((r5 + 0x2u));
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = (r11) & ((r0 << 10u));
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00258020(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) & ~(0xfc00u);
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r11) & ((r0 << 10u));
    r4 = (r4) + (0x1u);
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r4, 0x12u, N, Z, C, V);
    _cfg_wr16((r5 + 0x26u), r0);
    if (N != V) { goto L_0033745c; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x33u));
    _cfg_wr8((r6 + 0x14au), r1);
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00337524; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r10); }
    if (Z) { goto L_00337528; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_00337528; }
L_00337524:;
    _cfg_wr8((r6 + 0x14bu), r0);
L_00337528:;
    r0 = _cfg_rd32((sp + 0x290u));
    r3 = (r8) + (0x1u);
    r2 = 0x0u;
    r1 = (sp) + (0xd4u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_00256078(r0, r1, r2, r3);
L_00337540:;
    r0 = (r8) + (0x1u);
    r8 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (!C) { goto L_0033733c; }
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035cd8c, 636)
extern "C" u32 __h18_lift_0035cd8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035cd8c");
extern "C" u32 __h18_lift_0035cd8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x4cu);
    r5 = r0;
    r8 = r3;
    r9 = r2;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cf30; }
    r0 = _cfg_rd32(r9);
    r11 = 0x1u;
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32(r5);
    r10 = _cfg_rd32(r8);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = 0x0u; }
    if (Z || (N != V)) { goto L_0035cee4; }
L_0035cdd4:;
    r2 = _cfg_rd32((r5 + 0x14u));
    r1 = (r5) + (0x4u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0035ec08(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r7);
    r0 = _cfg_rd32(r9);
    r2 = (sp) + (0x34u);
    r3 = sp;
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32(r8);
    r1 = (sp) + (0x20u);
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00237c74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035cf70; }
    r0 = _cfg_rd32((r10 + 0x10u));
    r6 = (r10) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035cfbc; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r1 = sp;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    r2 = sp;
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32(r8);
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x38u);
    r0 = __h18_call_0035ebd0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x38u));
    r6 = (sp) + (0xcu);
    r10 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ced0; }
    r4 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_0035cec8; }
L_0035cea8:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x14u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035cea8; }
L_0035cec8:;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((sp + 0xcu), r6);
L_0035ced0:;
    r0 = _cfg_rd32(r5);
    r11 = (r11) + (0x1u);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035cdd4; }
L_0035cee4:;
    r1 = (r10) + (0x8u);
    r0 = (sp) + (0x30u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cffc; }
    r2 = _cfg_rd32((sp + 0x44u));
    r1 = (sp) + (0x24u);
    r0 = (r0) + (0x8u);
    _cfg_wr32((sp + 0x24u), r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x50u));
    _cfg_wr32(r0, r10);
L_0035cf18:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x5cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035cf30:;
    r0 = _cfg_rd32(r3);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cffc; }
    r2 = _cfg_rd32(r9);
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x50u));
    r1 = _cfg_rd32(r9);
    _cfg_wr32(r0, r1);
    goto L_0035cf18;
L_0035cf70:;
    r0 = _cfg_rd32((sp + 0x14u));
    r5 = (sp) + (0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cffc; }
    r4 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035cfac; }
L_0035cf8c:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x14u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035cf8c; }
L_0035cfac:;
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_0035cffc;
L_0035cfbc:;
    r0 = _cfg_rd32((sp + 0x14u));
    r5 = (sp) + (0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cffc; }
    r4 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035cfac; }
L_0035cfd8:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x14u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035cfd8; }
    goto L_0035cfac;
L_0035cffc:;
    sp = (sp) + (0x5cu);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035d2ec, 660)
extern "C" u32 __h18_lift_0035d2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d2ec");
extern "C" u32 __h18_lift_0035d2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x24u);
    r6 = r0;
    r7 = r3;
    r11 = r2;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d458; }
    r0 = _cfg_rd32(r6);
    r9 = _cfg_rd32(r7);
    r10 = 0x1u;
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (Z || (N != V)) { goto L_0035d438; }
L_0035d32c:;
    r2 = _cfg_rd32((r6 + 0x14u));
    r1 = (r6) + (0x4u);
    r0 = sp;
    r0 = __h18_call_0035ec08(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r8);
    r0 = _cfg_rd32(r11);
    r2 = (sp) + (0x1cu);
    r3 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32(r7);
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_00237c74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035d4e8; }
    r0 = _cfg_rd32((r9 + 0x10u));
    r5 = (r9) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035d534; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = (sp) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r2 = (sp) + (0x14u);
    r1 = sp;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_0035ebd0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    r5 = sp;
    r9 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d424; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035d418; }
L_0035d3f8:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035d3f8; }
L_0035d418:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
L_0035d424:;
    r10 = (r10) + (0x1u);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035d32c; }
L_0035d438:;
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32(r0, r9);
L_0035d440:;
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    sp = (sp) + (0x34u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035d458:;
    r0 = _cfg_rd32(r2);
    r5 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0035d4ac; }
L_0035d46c:;
    r2 = _cfg_rd32(r0);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r1;
    _cfg_wr32((r2 + 0x4u), r0);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(r1, r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = r4;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_0035d46c; }
L_0035d4ac:;
    r1 = r5;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d574; }
    r2 = _cfg_rd32(r7);
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd32(r7);
    _cfg_wr32(r0, r1);
    goto L_0035d440;
L_0035d4e8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d574; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035d524; }
L_0035d504:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035d504; }
L_0035d524:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_0035d574;
L_0035d534:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d574; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035d524; }
L_0035d550:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035d550; }
    goto L_0035d524;
L_0035d574:;
    sp = (sp) + (0x34u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035dff0, 688)
extern "C" u32 __h18_lift_0035dff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035dff0");
extern "C" u32 __h18_lift_0035dff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0xcu);
    r9 = r0;
    r10 = 0x1u;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32(r0);
    r4 = (r0) + (0x14u);
    r7 = _cfg_rd32((r0 + 0x18u));
    goto L_0035e024;
L_0035e014:;
    r0 = _cfg_rd8((r7 + 0xcu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((r7 + 0x4u)); }
    if (Z) { goto L_0035e038; }
L_0035e024:;
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z) { goto L_0035e014; }
    r0 = 0x1u;
L_0035e030:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035e038:;
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = (r0) + (0xfu);
    r1 = (r1 >> 4u);
    _cfg_wr32(sp, r1);
    r11 = _cfg_rd16((r7 + 0xeu));
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e294; }
    r0 = _cfg_rd32((r9 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e0a0; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r8) - (0x1u);
    if (Z) { goto L_0035e080; }
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x1u), r1);
    r0 = (r0 + 0x1u);
L_0035e080:;
    r1 = _cfg_rd32((r9 + 0x10u));
    r1 = (r1 >> 1u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_0035e0a0; }
L_0035e090:;
    _cfg_wr8((r0 + 0x1u), r2);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x2u), r2);
    r0 = (r0 + 0x2u);
    if (!Z) { goto L_0035e090; }
L_0035e0a0:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r0 + r8), r10);
    r5 = _cfg_rd32((r4 + 0x4u));
    goto L_0035e1bc;
L_0035e0b4:;
    r0 = r5;
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_0035e1bc; }
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035e0dc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0035e12c; }
    goto L_0035e1b8;
L_0035e0dc:;
    r0 = _cfg_rd16((r5 + 0xeu));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (!Z) { goto L_0035e1b8; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r6 = r5;
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r0 + r8), r10);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r5);
    { u32 _a = r6; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(r1, r0);
    r0 = (r6) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r6;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035e1bc;
L_0035e12c:;
    r0 = (r5) + (0x8u);
    r1 = r11;
    r0 = __h18_call_003fca08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e1b8; }
    r1 = r11;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_0035e8d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e030; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = r5;
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = (r5) + (0x10u);
    _cfg_wr8((r3 + r8), r10);
    r2 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0035e1b8; }
    r6 = r5;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r5);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32(r1, r0);
    r0 = (r6) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r6;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035e1bc;
L_0035e1b8:;
    r5 = _cfg_rd32((r5 + 0x4u));
L_0035e1bc:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { goto L_0035e0b4; }
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_00237b34(r0, r1, r2, r3);
    r2 = r8;
    r1 = r9;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0035d9f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e030; }
    r0 = _cfg_rd32(r9);
    r2 = _cfg_rd32(sp);
    r1 = r8;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    r6 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e294; }
    r0 = _cfg_add_f(r5, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003f7394(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r1 = (sp) + (0x8u);
    r2 = r11;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r5);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x4u), r5);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_003f737c(r0, r1, r2, r3);
    r1 = r7;
    r5 = r7;
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r7);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32(r1, r0);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035e024;
L_0035e294:;
    sp = (sp) + (0x14u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003951f4, 688)
extern "C" u32 __h18_lift_003951f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003951f4");
extern "C" u32 __h18_lift_003951f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r8 = r2;
    r0 = 0x0u;
L_00395208:;
    r1 = (r4) + ((r0 << 1u));
    r2 = (r5) + ((r0 << 1u));
    r3 = _cfg_rd16((r1 + 0xf0u));
    r12 = _cfg_rd16((r2 + 0xf0u));
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    r3 = (r3) + (r12);
    _cfg_wr16((r1 + 0xf0u), r3);
    r2 = _cfg_rd16((r2 + 0xf2u));
    r3 = _cfg_rd16((r1 + 0xf2u));
    r2 = (r2) + (r3);
    _cfg_wr16((r1 + 0xf2u), r2);
    if (N != V) { goto L_00395208; }
    r6 = 0x0u;
L_00395240:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x100u);
    r1 = (r5) + ((r6 << 1u));
    r0 = 0x168u;
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x68u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x68u), r0);
    r0 = (r6) + (0x3du);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x68u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x68u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_00395240; }
    r6 = 0x0u;
L_00395284:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x200u);
    r1 = (r5) + ((r6 << 1u));
    r0 = 0x258u;
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x58u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x58u), r0);
    r0 = (r6) + (0xb5u);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x58u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x58u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_00395284; }
    r6 = 0x0u;
L_003952c8:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x300u);
    r1 = (r5) + ((r6 << 1u));
    r0 = 0x348u;
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x48u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x48u), r0);
    r0 = (r6) + (0x100u);
    r0 = (r0) + (0x2du);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x48u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x48u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_003952c8; }
    r6 = 0x0u;
L_00395310:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x400u);
    r0 = 0x438u;
    r1 = (r5) + ((r6 << 1u));
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x38u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x38u), r0);
    r0 = (r6) + (0x100u);
    r0 = (r0) + (0xa5u);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x38u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x38u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_00395310; }
    r6 = 0x0u;
L_00395358:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x500u);
    r0 = 0x528u;
    r1 = (r5) + ((r6 << 1u));
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x28u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x28u), r0);
    r0 = (r6) + (0x200u);
    r0 = (r0) + (0x1du);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x28u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x28u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_00395358; }
    r6 = 0x0u;
L_003953a0:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x600u);
    r0 = 0x618u;
    r1 = (r5) + ((r6 << 1u));
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x18u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x18u), r0);
    r0 = (r6) + (0x200u);
    r0 = (r0) + (0x95u);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x18u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x18u), r0); }
    (void)_cfg_sub_f(r6, 0x78u, N, Z, C, V);
    if (!C) { goto L_003953a0; }
    r6 = 0x0u;
L_003953e8:;
    r0 = (r4) + ((r6 << 1u));
    r7 = (r0) + (0x700u);
    r0 = 0x708u;
    r1 = (r5) + ((r6 << 1u));
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r7 + 0x8u));
    r0 = (r0) + (r1);
    _cfg_wr16((r7 + 0x8u), r0);
    r0 = (r6) + (0x300u);
    r0 = (r0) + (0xdu);
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x8u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0x8u), r0); }
    (void)_cfg_sub_f(r6, 0x32u, N, Z, C, V);
    if (!C) { goto L_003953e8; }
    r1 = (r5) + (0xf00u);
    r0 = (r4) + (0xf00u);
    r2 = 0x101u;
    r1 = (r1) + (0x49u);
    r0 = (r0) + (0x49u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00395480; }
    r0 = 0x79fu;
    r2 = 0x64u;
    r12 = 0x1u;
L_0039545c:;
    r3 = (r0) - (0x1u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r4) + (_cfg_asr32(r3, 3u));
    r3 = (r3) & (0x7u);
    r5 = _cfg_rd8((r1 + 0xf49u));
    r0 = (r0) + (0x1u);
    r3 = (r5) & ~(((r3 >= 32u) ? 0u : (r12 << (r3 & 31u))));
    _cfg_wr8((r1 + 0xf49u), r3);
    if (!Z) { goto L_0039545c; }
L_00395480:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00399594, 704)
extern "C" u32 __h18_lift_00399594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00399594");
extern "C" u32 __h18_lift_00399594(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = __h18_call_00399e20(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x33u;
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r11 = (~(0x0u));
    r9 = 0x0u;
    _cfg_wr8((r4 + 0xcu), r11);
    _cfg_wr32((r4 + 0x14u), r9);
    _cfg_wr8(r4, r9);
    _cfg_wr8((r4 + 0x55u), r9);
    r1 = 0x100u;
    r0 = (r4) + (0x62u);
    _cfg_wr32((r4 + 0x10u), r9);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r2 = 0x0u;
    r3 = 0x1cu;
    r1 = r2;
    r0 = (r4) + (0x164u);
    _cfg_wr8((r4 + 0x60u), r9);
    r0 = __h18_call_00232800(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r9);
    r0 = (r4) + (0x56u);
    _cfg_wr32((r4 + 0x8u), r9);
    r0 = __h18_call_003eb294(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1f8u);
    r8 = r0;
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x404b44u;
    r0 = 0x8cu;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x24u;
    _cfg_wr32((sp + 0xcu), r9);
    _cfg_wr32((sp + 0x10u), r9);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = (r1) - (0x24u);
    r2 = 0x54u;
    r1 = (r3) - (0x54u);
    r0 = r8;
    _cfg_wr32((sp + 0x8u), r9);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r5 = 0x0u;
    r10 = 0x15u;
L_00399664:;
    r0 = ((r5 << 3u)) - (r5);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r2 = 0xfa1u;
    r0 = (r4) + ((r0 << 2u));
    r6 = (r0) + (0x400u);
    r6 = (r6) + (0x218u);
    r3 = r8;
    r1 = 0x1cu;
    r0 = r6;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00399664; }
    r0 = (r4) + (0x178u);
    r0 = __h18_call_00233600(r0, r1, r2, r3);
    r0 = 0x78u;
    r1 = 0xa0u;
    _cfg_wr32((r4 + 0xb84u), r0);
    _cfg_wr32((r4 + 0xb80u), r1);
    _cfg_wr32((r4 + 0xb7cu), r9);
    r0 = _cfg_rd8((r7 + 0xd5au));
    r12 = 0x61b0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xcu; }
    if (Z) { _cfg_wr8((r7 + 0xd5au), r0); }
    r0 = 0x5a88u;
    r1 = (r0) + (0x4u);
    _cfg_wr32((r0 + r4), r9);
    r2 = (r0) | (_cfg_asr32(r0, 12u));
    _cfg_wr32((r12 + r4), r9);
    _cfg_wr8((r1 + r4), r9);
    r3 = (r0) + (0x6u);
    _cfg_wr8((r2 + r4), r9);
    r0 = (r0) + (0x7u);
    _cfg_wr8((r3 + r4), r9);
    _cfg_wr8((r0 + r4), r9);
    r0 = 0x0u;
    r2 = 0x20u;
L_00399714:;
    r1 = (r4) + ((r0 << 3u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0xb88u), r9);
    _cfg_wr32((r1 + 0xb8cu), r9);
    _cfg_wr32((r1 + 0xc88u), r9);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r1 + 0xc8cu), r9);
    if (!Z) { goto L_00399714; }
    r5 = (r4) + (0x12000u);
    r0 = (r4) + (0x10000u);
    _cfg_wr32((r5 + 0x1ccu), r9);
    r0 = (r0) + (0x2100u);
    _cfg_wr8((r5 + 0x268u), r9);
    _cfg_wr8((r5 + 0x1bcu), r9);
    _cfg_wr16((r0 + 0xbeu), r9);
    _cfg_wr16((r0 + 0xc0u), r11);
    r0 = (r4) + (0x12000u);
    r0 = (r0) + (0x2e8u);
    r1 = 0x1u;
    r0 = __h18_call_0027edf8(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x20u;
L_0039976c:;
    r2 = (r4) + ((r0 << 2u));
    r2 = (r2) + (0x10000u);
    r2 = (r2) + (0x2100u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr16((r2 + 0xe4u), r9);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r2 + 0xe6u), r9);
    if (!Z) { goto L_0039976c; }
    _cfg_wr32((r5 + 0x264u), r9);
    _cfg_wr8((r4 + 0x9ecu), r9);
    _cfg_wr8((r4 + 0x9edu), r9);
    s[0] = s[16];
    r0 = (r4) + (0x800u);
    _cfg_wr8((r4 + 0x9eeu), r9);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((r4 + 0x9f0u), r9);
    r2 = 0x1121u;
    r3 = 0x1du;
    r1 = 0x1cu;
    r5 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xa84u), r9);
    _cfg_wr8((r4 + 0xa85u), r9);
    s[0] = s[16];
    r0 = (r4) + (0x800u);
    _cfg_wr8((r4 + 0xa86u), r9);
    r3 = 0x1cu;
    r0 = (r0) + (0x288u);
    r2 = 0x111au;
    r1 = r3;
    r4 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r1 = 0x5u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00373b40, 724)
extern "C" u32 __h18_lift_00373b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373b40");
extern "C" u32 __h18_lift_00373b40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r6 = r3;
    r7 = r0;
    r8 = r2;
    r0 = _cfg_rd32(r2);
    r9 = r1;
    sp = (sp) - (0x8u);
    r4 = 0x0u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x4u;
    r1 = 0x18u;
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373bc0; }
    r5 = r0;
    r10 = 0x0u;
    _cfg_wr32(r0, r10);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r10);
    _cfg_wr32((r5 + 0x8u), r10);
    _cfg_wr32((r5 + 0xcu), r10);
    _cfg_wr32((r5 + 0x10u), r10);
    _cfg_wr32((r5 + 0x14u), r10);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r6); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373c10; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00373bd4; }
    goto L_00373c10;
L_00373bc0:;
    r1 = (r4) | (0x80000000u);
    r0 = 0x0u;
    { u32 _a = r7; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00373bd4:;
    r0 = _cfg_rd32(r6);
    r2 = r8;
    r1 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r0) + (r6); }
    if (Z) { r3 = r10; }
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) - (r5); }
    if (Z) { _cfg_wr32(r5, r10); }
    if (!Z) { _cfg_wr32(r5, r1); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373c10:;
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = (r6) + (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373c74; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00373c74; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x4u);
    if (!Z) { r3 = (r1) + (r0); }
    if (Z) { r3 = r10; }
    r2 = r8;
    r1 = r9;
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = (r5) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r10); }
    if (!Z) { _cfg_wr32(r1, r0); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373c74:;
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = (r6) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373cd8; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00373cd8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x8u);
    if (!Z) { r3 = (r1) + (r0); }
    if (Z) { r3 = r10; }
    r2 = r8;
    r1 = r9;
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = (r5) + (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r10); }
    if (!Z) { _cfg_wr32(r1, r0); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373cd8:;
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373d3c; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00373d3c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r6) + (0xcu);
    if (!Z) { r3 = (r1) + (r0); }
    if (Z) { r3 = r10; }
    r2 = r8;
    r1 = r9;
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r0); }
    if (Z) { _cfg_wr32(r0, r10); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373d3c:;
    r1 = _cfg_rd32((r6 + 0x10u));
    r0 = (r6) + (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373da0; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00373da0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x10u);
    if (!Z) { r3 = (r1) + (r0); }
    if (Z) { r3 = r10; }
    r2 = r8;
    r1 = r9;
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = (r5) + (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r0); }
    if (Z) { _cfg_wr32(r0, r10); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373da0:;
    r1 = _cfg_rd32((r6 + 0x14u));
    r0 = (r6) + (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373e04; }
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00373e04; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x14u);
    if (!Z) { r3 = (r1) + (r0); }
    if (Z) { r3 = r10; }
    r2 = r8;
    r1 = r9;
    r0 = sp;
    r0 = __h18_call_00235fc8(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = (r5) + (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r0); }
    if (Z) { _cfg_wr32(r0, r10); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) | (r0);
L_00373e04:;
    _cfg_wr32((r7 + 0x4u), r4);
    _cfg_wr32(r7, r5);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0c30, 740)
extern "C" u32 __h18_lift_003b0c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0c30");
extern "C" u32 __h18_lift_003b0c30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    sp = (sp) - (0x24u);
    r0 = (r0) + (0x1400u);
    r1 = 0x1u;
    r0 = (r0) + (0x14u);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    r5 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_003b0f08; }
L_003b0c5c:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r10 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r10 + 0x50u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003b0ea8; }
    r0 = (r10) + (0x4cu);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = _cfg_rd32((r10 + 0x48u));
    r0 = _cfg_rd32((r10 + 0x3cu));
    r11 = (r10) + (0x30u);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((r10 + 0x48u), r1);
    if (!C || Z) { goto L_003b0de8; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (sp) + (0x8u);
    r3 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x8u), r3);
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0xcu), r3);
    r3 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x14u), r3);
    _cfg_wr32((r3 + 0x8u), r2);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((r0 + 0xcu), r2);
    r0 = (r11) + (0x10u);
    r12 = _cfg_rd32((r11 + 0xcu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x1cu), r12);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_003b0dc4; }
    r1 = (r1) + (r0);
    r0 = r11;
    r0 = __h18_call_0022c294(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b0dcc; }
    r0 = _cfg_rd32((r11 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0dac; }
    r4 = _cfg_rd32((r11 + 0x4u));
    r8 = (r4) + ((r0 << 4u));
    r0 = _cfg_rd32((sp + 0x1cu));
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r6 = (r4) + ((r0 << 4u));
    if (Z) { goto L_003b0dac; }
L_003b0d1c:;
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (Z) { goto L_003b0d9c; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r7 = r6;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_003b0d58; }
    r1 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0d78; }
    r0 = _cfg_rd32(r7);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003b0d78;
L_003b0d58:;
    r1 = _cfg_rd32((r7 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = (r7) + (0x8u);
    r0 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x8u), r1);
    _cfg_wr32((r7 + 0x8u), r0);
    _cfg_wr32((r7 + 0xcu), r0);
L_003b0d78:;
    r0 = 0x0u;
    _cfg_wr32((r7 + 0x4u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r6 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r6 + 0xcu), r1);
    _cfg_wr32((r1 + 0x8u), r6);
    _cfg_wr32((r6 + 0x8u), r4);
    _cfg_wr32((r4 + 0xcu), r6);
L_003b0d9c:;
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r6 = (r6) + (0x10u);
    if (!Z) { goto L_003b0d1c; }
L_003b0dac:;
    r2 = _cfg_rd32((r11 + 0x14u));
    r1 = _cfg_rd32((sp + 0x1cu));
    r0 = 0x1u;
    r2 = (r2) + (r1);
    _cfg_wr32((r11 + 0x14u), r2);
    goto L_003b0dcc;
L_003b0dc4:;
    r0 = r11;
    r0 = __h18_call_0022c294(r0, r1, r2, r3);
L_003b0dcc:;
    r4 = (r0) ^ (0x1u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0022c238(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32(sp, r0); }
    if (!Z) { goto L_003b0e3c; }
L_003b0de8:;
    r0 = _cfg_rd32((r11 + 0x14u));
    r1 = _cfg_rd32((r11 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    r1 = (r0) + (0x1u);
    if (Z) { _cfg_wr32((r11 + 0x14u), r0); }
    _cfg_wr32((r11 + 0x14u), r1);
    r1 = _cfg_rd32((r11 + 0x4u));
    r6 = _cfg_rd32((sp + 0x4u));
    r4 = (r1) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_003b0e3c; }
    r0 = r4;
    r0 = __h18_call_0022c238(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r6 + 0xcu), r4);
L_003b0e3c:;
    r0 = _cfg_rd32((r10 + 0x54u));
    r4 = (r10) + (0x4cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003b0e70; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0e90; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003b0e90;
L_003b0e70:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = (r4) + (0x8u);
    r0 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x8u), r1);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
L_003b0e90:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0xcu), r4);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r4);
    _cfg_wr8((r9 + 0x14u), r0);
L_003b0ea8:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0ec8; }
L_003b0eb4:;
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b0eb4; }
    goto L_003b0ef8;
L_003b0ec8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_003b0eec; }
L_003b0ed8:;
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_003b0ed8; }
L_003b0eec:;
    r1 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r5 = r0; }
L_003b0ef8:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_003b0c5c; }
L_003b0f08:;
    r0 = _cfg_rd32(sp);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d12cc, 744)
extern "C" u32 __h18_lift_003d12cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d12cc");
extern "C" u32 __h18_lift_003d12cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x54u);
    r4 = 0x0u;
    r5 = r2;
    r8 = r1;
    r7 = r3;
    r11 = 0x1u;
    r0 = _cfg_rd32((r1 + 0x20u));
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = r11;
    if (Z) { { u32 _b = r1; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r4); } }
    if (Z) { goto L_003d1328; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d1328; }
    r1 = 0x2u;
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x18u), r1);
L_003d1328:;
    r0 = (r8) + (0x38u);
    r10 = 0x0u;
    _cfg_wr32((sp + 0x4cu), r0);
L_003d1334:;
    r0 = _cfg_rd32((r8 + 0x28u));
    r9 = 0x0u;
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r11);
    r1 = _cfg_rd32((r8 + 0x28u));
    r0 = (sp) + (0x14u);
    r0 = _cfg_rd32((r0 + (r10 << 2u)));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4eu), r0);
    r0 = _cfg_rd32((sp + 0x54u));
    r2 = _cfg_rd32((r8 + 0x20u));
    r1 = _cfg_rd32(r0);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003d13a4; case 1u: goto L_003d13a0; case 2u: goto L_003d15a8; case 3u: goto L_003d15a8; case 4u: goto L_003d15a8; case 5u: goto L_003d13a4; case 6u: goto L_003d13a0; case 7u: goto L_003d15a8; case 8u: goto L_003d15a8; default: break; } }
    goto L_003d13a4;
L_003d13a0:;
    r9 = 0x1u;
L_003d13a4:;
    r0 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr8((sp + 0x24u), r0);
    if (!C || Z) { goto L_003d148c; }
L_003d13bc:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r6 = 0x0u;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_003d1480; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d1480; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r1 = 0x0u;
    r2 = _cfg_rd16s((r0 + 0x8u));
    r0 = (sp) + (0x24u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32((r8 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = r1;
    r0 = __h18_call_002283b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r6 = 0x1u; }
    _cfg_logic_f((r6) & (r9), N, Z);
    if (!Z) { goto L_003d15a8; }
    r0 = (r6) & ~(r9); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003d1480; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = 0x0u;
    r1 = r2;
    r0 = _cfg_rd16s((r0 + 0x8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd32((r8 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = r2;
    r0 = __h18_call_00228b30(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x88u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d1470; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003d1480; }
L_003d1470:;
    r0 = 0x1u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x20u), r0);
    if (Z) { goto L_003d14d8; }
L_003d1480:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003d13bc; }
L_003d148c:;
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_logic_f((r0) & (r9), N, Z);
    if (Z) { goto L_003d1598; }
    r0 = _cfg_rd32((r8 + 0x28u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r11);
    r1 = _cfg_rd32((r8 + 0x28u));
    r0 = (sp) + (0x14u);
    r0 = _cfg_rd32((r0 + (r10 << 2u)));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4eu), r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003d153c; }
    r0 = (r7) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_003d153c; }
    goto L_003d1514;
L_003d14d8:;
    r0 = _cfg_rd32((r8 + 0x28u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r11);
    r1 = _cfg_rd32((r8 + 0x28u));
    r0 = (sp) + (0x14u);
    r0 = _cfg_rd32((r0 + (r10 << 2u)));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4eu), r0);
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr8((r1 + r0), r11);
    sp = (sp) + (0x64u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_003d1514:;
    r3 = _cfg_rd32((r5 + (r1 << 2u)));
    r2 = _cfg_rd32(r3);
    _cfg_logic_f((r2) & (0x400u), N, Z);
    if (Z) { goto L_003d1530; }
    r3 = _cfg_rd16s((r3 + 0x6eu));
    r2 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr8((r3 + r2), r11);
L_003d1530:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003d1514; }
L_003d153c:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C) { goto L_003d158c; }
L_003d1544:;
    r1 = _cfg_rd32((r5 + (r0 << 2u)));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x400u), N, Z);
    if (Z) { goto L_003d1560; }
    r2 = _cfg_rd16s((r1 + 0x6eu));
    r1 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr8((r2 + r1), r11);
L_003d1560:;
    r1 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x400u), N, Z);
    if (Z) { goto L_003d1580; }
    r2 = _cfg_rd16s((r1 + 0x6eu));
    r1 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr8((r2 + r1), r11);
L_003d1580:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!C) { goto L_003d1544; }
L_003d158c:;
    sp = (sp) + (0x64u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_003d1598:;
    r0 = _cfg_rd32((sp + 0x10u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (N != V) { goto L_003d1334; }
L_003d15a8:;
    sp = (sp) + (0x64u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b897c, 780)
extern "C" u32 __h18_lift_003b897c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b897c");
extern "C" u32 __h18_lift_003b897c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r8 = 0x0u;
    r0 = (r0) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb840(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0xe58u));
    if (!Z) { r8 = 0x1u; }
    r6 = (r4) + (0xc00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = (r4) + (0xe00u);
    r6 = (r6) + (0x25cu);
    if (Z) { goto L_003b8a04; }
    r0 = _cfg_rd16s((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_003b8a04; }
    r0 = _cfg_rd16s((r7 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_003b89ec; }
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r0 = _cfg_rd8s((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b8b64; }
L_003b89ec:;
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r1 = 0x0u;
    r0 = __h18_call_0022b3d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
L_003b8a00:;
    r0 = __h18_call_0023509c(r0, r1, r2, r3);
L_003b8a04:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r10 = 0x0u;
    if (!Z) { goto L_003b8a24; }
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (Z) { goto L_003b8b44; }
L_003b8a24:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    r5 = _cfg_rd16s((r0 + 0x22u));
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x24u));
    s[0] = r5;
    r0 = _cfg_rd32((r4 + 0x20u));
    s[1] = r2;
    s[3] = 0x42f00000u;
    r0 = (r0) | (0x1000u);
    s[2] = 0x43480000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x20u), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = _cfg_rd32((r4 + 0x58u));
    r12 = (r4) + (0x68u);
    r3 = 0xau;
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r4) + (0x60u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x64u), r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r0 = r4;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_0022b9d0(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r4;
    r0 = __h18_call_0022b9d0(r0, r1, r2, r3);
    s[1] = r2;
    s[0] = r5;
    r0 = _cfg_rd32((r4 + 0x70u));
    _cfg_wr32((r4 + 0x78u), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r4 + 0x74u));
    _cfg_wr32((r4 + 0x7cu), r0);
    r0 = (r4) + (0x80u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x9cu);
    _cfg_wr32((r4 + 0x8cu), r3);
    _cfg_wr32((r4 + 0x88u), r10);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16((r4 + 0x4cu), r1);
    r0 = _cfg_rd8((r9 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b8b44; }
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022b3cc(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r4 + 0x3cu));
    r1 = _cfg_rd16s((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003b8b7c; }
L_003b8b08:;
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r2 = 0x0u;
    r0 = __h18_call_00234e70(r0, r1, r2, r3);
L_003b8b14:;
    r0 = _cfg_rd8s((r5 + 0x2bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b8b44; }
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r0 = __h18_call_00341c48(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0x2bu));
    r3 = _cfg_rd32(r6);
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xe60u));
    r0 = (r0 + 0xe60u);
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = r3;
    r0 = __h18_call_002a06a0(r0, r1, r2, r3);
L_003b8b44:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b8b9c; }
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (Z) { r0 = __h18_call_00232a48(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_003b8ba4;
L_003b8b64:;
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r1 = 0x1u;
    r0 = __h18_call_0022b3d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    goto L_003b8a00;
L_003b8b7c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_003b8b08; }
    r0 = _cfg_rd16s((r7 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_003b8b08; }
    goto L_003b8b14;
L_003b8b9c:;
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (Z) { goto L_003b8bc0; }
L_003b8ba4:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & ~(0x40000000u);
    r0 = (r0) | (0x2000u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x6ceu), r0);
L_003b8bbc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003b8bc0:;
    r1 = 0x49fa1cu;
    r1 = _cfg_rd16((r1 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b8be0; }
    r4 = (r4) + (0x28u);
    r0 = 0x8u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003b8be0:;
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_003b8c0c; }
    r0 = 0x404u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003b8c2c; }
    r0 = __h18_call_0024c48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003b8c2c; }
L_003b8c0c:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & ~(0x80u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = __h18_call_00275b48(r0, r1, r2, r3);
    r4 = (r4) + (0x28u);
    r0 = 0x7u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003b8c2c:;
    /* nop */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003b8bbc; }
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r0 = _cfg_rd16((r0 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b8bbc; }
    r0 = r4;
    r0 = __h18_call_003b9e20(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    /* nop */
    return __h18_call_002329dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0035c32c, 800)
extern "C" u32 __h18_lift_0035c32c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0035c32c");
extern "C" u32 __h18_lift_0035c32c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r0 = r2;
    _cfg_wr32(r4, r2);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r12 = _cfg_rd32((r5 + 0x4u));
    r2 = r0;
    r0 = _cfg_rd8((r12 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r12 + 0x4u)); }
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_0035c53c; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0035c380; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r12 + 0xau)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0035c5e0; }
    goto L_0035c484;
L_0035c380:;
    r0 = _cfg_rd8((r12 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r12 + 0x4u));
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r5 = _cfg_rd32((r0 + 0x4u));
    r3 = 0x0u;
    r6 = r5;
L_0035c3a8:;
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32((r5 + 0x4u)); }
    if (Z) { r3 = (r3) + (0x1u); }
    if (Z) { goto L_0035c3a8; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0035c3d0; }
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    goto L_0035c450;
L_0035c3d0:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035c5e0; }
    r0 = _cfg_rd8((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    r7 = r3;
    r5 = 0x0u;
    if (C && !Z) { goto L_0035c644; }
L_0035c414:;
    r1 = sp;
    r3 = r7;
    r2 = r5;
    r0 = r4;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = (r5) + (0x1u);
    r1 = (r5) + (r7);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_0035c414; }
    goto L_0035c644;
L_0035c450:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035c5e0; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!C) { goto L_0035c644; }
    r1 = sp;
    r2 = (r2) - (r3);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    goto L_0035c644;
L_0035c484:;
    r0 = _cfg_rd32((r12 + 0x4u));
    r3 = 0x0u;
    r12 = r0;
L_0035c490:;
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r3 = (r3) + (0x1u); }
    if (Z) { goto L_0035c490; }
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { goto L_0035c4b8; }
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    goto L_0035c508;
L_0035c4b8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035c5e0; }
    r1 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!Z) { goto L_0035c644; }
    r1 = sp;
    r2 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    goto L_0035c644;
L_0035c508:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035c5e0; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!Z) { goto L_0035c644; }
    r1 = sp;
    r2 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    goto L_0035c644;
L_0035c53c:;
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r3 = (r3) + (0x1u); }
    if (Z) { goto L_0035c53c; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_0035c56c; }
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { goto L_0035c5c4; }
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    goto L_0035c614;
L_0035c56c:;
    r1 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!C) { goto L_0035c644; }
    r1 = sp;
    r2 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    goto L_0035c644;
L_0035c5c4:;
    r1 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0035c5e0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (Z) { goto L_0035c5e8; }
L_0035c5e0:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035c5e8:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!Z) { goto L_0035c644; }
    r1 = sp;
    r2 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035c63c; }
    goto L_0035c644;
L_0035c614:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r0 = r4;
    if (!Z) { goto L_0035c644; }
    r1 = sp;
    r2 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00238b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035c644; }
L_0035c63c:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035c644:;
    r0 = 0x2u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c9bc, 840)
extern "C" u32 __h18_lift_0035c9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c9bc");
extern "C" u32 __h18_lift_0035c9bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x3cu);
    r1 = r0;
    r5 = r0;
    r8 = r3;
    r0 = (sp) + (0x28u);
    r11 = r2;
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r0 = _cfg_rd32(r5);
    r10 = _cfg_rd32(r8);
    r9 = 0x1u;
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (C && !Z) { r7 = 0x0u; }
    if (!C || Z) { goto L_0035cb6c; }
L_0035ca04:;
    r2 = _cfg_rd32((r5 + 0x14u));
    r1 = (r5) + (0x4u);
    r0 = sp;
    r0 = __h18_call_0035ec08(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r7);
    r0 = _cfg_rd32(r11);
    r2 = (sp) + (0x2cu);
    r3 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd32(r8);
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = sp;
    r0 = __h18_call_00237c74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0035cb80; }
    r0 = _cfg_rd32((r10 + 0x10u));
    r6 = (r10) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_0035cbcc; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r1 = (sp) + (0x18u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r2 = (sp) + (0x1cu);
    r1 = sp;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (sp) + (0x30u);
    r0 = __h18_call_0035ebd0(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r9) + (0x1u);
    r2 = _cfg_rd16((r2 + 0xau));
    r10 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_0035cb14; }
    r0 = _cfg_rd32((r10 + 0x10u));
    r6 = (r10) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_0035cc0c; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r1 = (sp) + (0x24u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
L_0035cb14:;
    r0 = _cfg_rd32((sp + 0x8u));
    r6 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cb58; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_0035cb50; }
L_0035cb30:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0035cb30; }
L_0035cb50:;
    _cfg_wr32(sp, r6);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
L_0035cb58:;
    r0 = _cfg_rd32(r5);
    r9 = (r9) + (0x1u);
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (C && !Z) { goto L_0035ca04; }
L_0035cb6c:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cc58; }
    goto L_0035cc88;
L_0035cb80:;
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r5 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_0035cbbc; }
L_0035cb9c:;
    r1 = r5;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0035cb9c; }
L_0035cbbc:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_0035ccf8;
L_0035cbcc:;
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r5 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_0035cbbc; }
L_0035cbe8:;
    r1 = r5;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0035cbe8; }
    goto L_0035cbbc;
L_0035cc0c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035cc48; }
L_0035cc28:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0035cc28; }
L_0035cc48:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_0035ccf8;
L_0035cc58:;
    r0 = _cfg_rd32(r11);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r2 = _cfg_rd32((sp + 0x28u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
L_0035cc88:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (C && !Z) { goto L_0035ccd4; }
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccd4; }
    r0 = _cfg_rd32(r8);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ccf8; }
    r2 = _cfg_rd32((sp + 0x28u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
L_0035ccd4:;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x4cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035ccf8:;
    sp = (sp) + (0x4cu);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00392d44, 840)
extern "C" u32 __h18_lift_00392d44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00392d44");
extern "C" u32 __h18_lift_00392d44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00393080; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[17] = 0x3f800000u;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r7 = 0x44ea00u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r6 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00392dd0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392dd0:;
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00392e24; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392e24:;
    r0 = _cfg_rd32(r7);
    s[0] = 0x3ec28f5cu;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r8 = 0xbu;
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x11u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r4 = s[0];
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x9cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r4;
    r2 = 0x7d0u;
    r1 = 0x1du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    s[0] = 0x3eb851ecu;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00392ef4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392ef4:;
    r4 = 0x0u;
L_00392ef8:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x37cu);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00392ef8; }
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00392f64; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392f64:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00392fac; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392fac:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00392ff4; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00392ff4:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r5) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00393048; }
    r2 = _cfg_rd32((r0 + 0xbcu));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_00393080; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00393080; }
L_00393048:;
    r0 = _cfg_rd32((r0 + 0xbcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r5) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_00393060; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_00393060:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00393080:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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
