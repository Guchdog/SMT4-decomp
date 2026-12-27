#include "script/script_exec.h"
#include "script/flowscript.h"
#include "ui/status_down.h"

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


extern "C" u32 __h18_call_001041d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001041d8"); // 0x001041d8
extern "C" u32 __h18_call_0010bb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010bb08"); // 0x0010bb08
extern "C" u32 __h18_call_0017fac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0017fac4"); // 0x0017fac4
extern "C" u32 __h18_call_0018aba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapIf_func_0018aba8"); // 0x0018aba8
extern "C" u32 __h18_call_0019db70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019db70"); // 0x0019db70
extern "C" u32 __h18_call_0019dce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019dce0"); // 0x0019dce0
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a85b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a85b0"); // 0x001a85b0
extern "C" u32 __h18_call_001a8924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapEnemy_func_001a8924"); // 0x001a8924
extern "C" u32 __h18_call_001a8b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8b4c"); // 0x001a8b4c
extern "C" u32 __h18_call_001a8bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8bf0"); // 0x001a8bf0
extern "C" u32 __h18_call_001a8e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8e6c"); // 0x001a8e6c
extern "C" u32 __h18_call_001a8ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8ffc"); // 0x001a8ffc
extern "C" u32 __h18_call_001a9408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a9408"); // 0x001a9408
extern "C" u32 __h18_call_001a946c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a946c"); // 0x001a946c
extern "C" u32 __h18_call_001aba94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001aba94"); // 0x001aba94
extern "C" u32 __h18_call_001b3c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b3c68"); // 0x001b3c68
extern "C" u32 __h18_call_001b41ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b41ac"); // 0x001b41ac
extern "C" u32 __h18_call_001b41e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b41e0"); // 0x001b41e0
extern "C" u32 __h18_call_001b427c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b427c"); // 0x001b427c
extern "C" u32 __h18_call_001b45e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b45e0"); // 0x001b45e0
extern "C" u32 __h18_call_001b481c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b481c"); // 0x001b481c
extern "C" u32 __h18_call_001d1728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001d1728"); // 0x001d1728
extern "C" u32 __h18_call_001d2e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d2e24"); // 0x001d2e24
extern "C" u32 __h18_call_001d2e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d2e4c"); // 0x001d2e4c
extern "C" u32 __h18_call_001d33ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d33ac"); // 0x001d33ac
extern "C" u32 __h18_call_001d3598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d3598"); // 0x001d3598
extern "C" u32 __h18_call_001d371c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d371c"); // 0x001d371c
extern "C" u32 __h18_call_001e266c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e266c"); // 0x001e266c
extern "C" u32 __h18_call_001e29e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e29e8"); // 0x001e29e8
extern "C" u32 __h18_call_001e2a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e2a68"); // 0x001e2a68
extern "C" u32 __h18_call_001e3190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e3190"); // 0x001e3190
extern "C" u32 __h18_call_001e3874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e3874"); // 0x001e3874
extern "C" u32 __h18_call_001e38a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e38a0"); // 0x001e38a0
extern "C" u32 __h18_call_001e38c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e38c0"); // 0x001e38c0
extern "C" u32 __h18_call_001e444c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e444c"); // 0x001e444c
extern "C" u32 __h18_call_001f9020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f9020"); // 0x001f9020
extern "C" u32 __h18_call_001f9290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f9290"); // 0x001f9290
extern "C" u32 __h18_call_001fa408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapEpl_func_001fa408"); // 0x001fa408
extern "C" u32 __h18_call_001fa5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fa5dc"); // 0x001fa5dc
extern "C" u32 __h18_call_001fa614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fa614"); // 0x001fa614
extern "C" u32 __h18_call_001fb224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb224"); // 0x001fb224
extern "C" u32 __h18_call_001fb24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb24c"); // 0x001fb24c
extern "C" u32 __h18_call_001fb2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb2fc"); // 0x001fb2fc
extern "C" u32 __h18_call_001fc20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fc20c"); // 0x001fc20c
extern "C" u32 __h18_call_001fde18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001fde18"); // 0x001fde18
extern "C" u32 __h18_call_00201440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00201440"); // 0x00201440
extern "C" u32 __h18_call_00205628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00205628"); // 0x00205628
extern "C" u32 __h18_call_0020592c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020592c"); // 0x0020592c
extern "C" u32 __h18_call_00207ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00207ffc"); // 0x00207ffc
extern "C" u32 __h18_call_00208a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208a28"); // 0x00208a28
extern "C" u32 __h18_call_00208a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208a64"); // 0x00208a64
extern "C" u32 __h18_call_00208b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208b44"); // 0x00208b44
extern "C" u32 __h18_call_00208c28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00208c28"); // 0x00208c28
extern "C" u32 __h18_call_0020ce84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020ce84"); // 0x0020ce84
extern "C" u32 __h18_call_0020cea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020cea8"); // 0x0020cea8
extern "C" u32 __h18_call_0020ced4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020ced4"); // 0x0020ced4
extern "C" u32 __h18_call_0020cf00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020cf00"); // 0x0020cf00
extern "C" u32 __h18_call_0020d54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d54c"); // 0x0020d54c
extern "C" u32 __h18_call_0020d7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d7b8"); // 0x0020d7b8
extern "C" u32 __h18_call_0020d9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d9ac"); // 0x0020d9ac
extern "C" u32 __h18_call_0020dbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020dbd0"); // 0x0020dbd0
extern "C" u32 __h18_call_002147e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002147e8"); // 0x002147e8
extern "C" u32 __h18_call_0021b9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021b9f8"); // 0x0021b9f8
extern "C" u32 __h18_call_0021bb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021bb08"); // 0x0021bb08
extern "C" u32 __h18_call_0021bd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021bd04"); // 0x0021bd04
extern "C" u32 __h18_call_0021df78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021df78"); // 0x0021df78
extern "C" u32 __h18_call_0021e3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021e3c0"); // 0x0021e3c0
extern "C" u32 __h18_call_0021e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e668"); // 0x0021e668
extern "C" u32 __h18_call_0021e8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e8b0"); // 0x0021e8b0
extern "C" u32 __h18_call_00220f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("collision_func_00220f20"); // 0x00220f20
extern "C" u32 __h18_call_002235ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002235ac"); // 0x002235ac
extern "C" u32 __h18_call_002235e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002235e8"); // 0x002235e8
extern "C" u32 __h18_call_00223644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223644"); // 0x00223644
extern "C" u32 __h18_call_0026ba2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ba2c"); // 0x0026ba2c
extern "C" u32 __h18_call_0026bc28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026bc28"); // 0x0026bc28
extern "C" u32 __h18_call_0026bed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026bed8"); // 0x0026bed8
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_0026c480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c480"); // 0x0026c480
extern "C" u32 __h18_call_0026c6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c6d0"); // 0x0026c6d0
extern "C" u32 __h18_call_0026c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026c7e8"); // 0x0026c7e8
extern "C" u32 __h18_call_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetFlag1E63"); // 0x0026c8a8
extern "C" u32 __h18_call_0026c8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c8c0"); // 0x0026c8c0
extern "C" u32 __h18_call_0026c97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c97c"); // 0x0026c97c
extern "C" u32 __h18_call_0026c9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c9e8"); // 0x0026c9e8
extern "C" u32 __h18_call_0026ca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca0c"); // 0x0026ca0c
extern "C" u32 __h18_call_0026ca24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca24"); // 0x0026ca24
extern "C" u32 __h18_call_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca8c"); // 0x0026ca8c
extern "C" u32 __h18_call_0026cad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cad4"); // 0x0026cad4
extern "C" u32 __h18_call_0026cc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cc2c"); // 0x0026cc2c
extern "C" u32 __h18_call_0026ce10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ce10"); // 0x0026ce10
extern "C" u32 __h18_call_0026d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026d080"); // 0x0026d080
extern "C" u32 __h18_call_0026d1b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026d1b8"); // 0x0026d1b8
extern "C" u32 __h18_call_0026d3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d3b0"); // 0x0026d3b0
extern "C" u32 __h18_call_0026d64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d64c"); // 0x0026d64c
extern "C" u32 __h18_call_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810"); // 0x0026d810
extern "C" u32 __h18_call_0026d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetVisibility"); // 0x0026d8c0
extern "C" u32 __h18_call_0026d8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_ResetAffinityView"); // 0x0026d8dc
extern "C" u32 __h18_call_0026d910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d910"); // 0x0026d910
extern "C" u32 __h18_call_0026dd50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026dd50"); // 0x0026dd50
extern "C" u32 __h18_call_0026dd68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026dd68"); // 0x0026dd68
extern "C" u32 __h18_call_0026ddc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ddc4"); // 0x0026ddc4
extern "C" u32 __h18_call_0026fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fbc0"); // 0x0026fbc0
extern "C" u32 __h18_call_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fbd0"); // 0x0026fbd0
extern "C" u32 __h18_call_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fc24"); // 0x0026fc24
extern "C" u32 __h18_call_0026fca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fca0"); // 0x0026fca0
extern "C" u32 __h18_call_0026fcb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fcb4"); // 0x0026fcb4
extern "C" u32 __h18_call_0026fd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fd14"); // 0x0026fd14
extern "C" u32 __h18_call_0027007c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027007c"); // 0x0027007c
extern "C" u32 __h18_call_002701c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002701c4"); // 0x002701c4
extern "C" u32 __h18_call_00270250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270250"); // 0x00270250
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_00270340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270340"); // 0x00270340
extern "C" u32 __h18_call_00270404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270404"); // 0x00270404
extern "C" u32 __h18_call_00270458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270458"); // 0x00270458
extern "C" u32 __h18_call_00270514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270514"); // 0x00270514
extern "C" u32 __h18_call_0027054c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027054c"); // 0x0027054c
extern "C" u32 __h18_call_002705c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002705c8"); // 0x002705c8
extern "C" u32 __h18_call_002705f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002705f4"); // 0x002705f4
extern "C" u32 __h18_call_002706e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002706e4"); // 0x002706e4
extern "C" u32 __h18_call_00270770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270770"); // 0x00270770
extern "C" u32 __h18_call_0027079c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027079c"); // 0x0027079c
extern "C" u32 __h18_call_00270f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270f34"); // 0x00270f34
extern "C" u32 __h18_call_002710a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002710a4"); // 0x002710a4
extern "C" u32 __h18_call_002711e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002711e0"); // 0x002711e0
extern "C" u32 __h18_call_00271280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00271280"); // 0x00271280
extern "C" u32 __h18_call_0027154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_OpcodeEvaluator"); // 0x0027154c
extern "C" u32 __h18_call_002735c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002735c8"); // 0x002735c8
extern "C" u32 __h18_call_00273610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273610"); // 0x00273610
extern "C" u32 __h18_call_00273640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273640"); // 0x00273640
extern "C" u32 __h18_call_0027368c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027368c"); // 0x0027368c
extern "C" u32 __h18_call_002736fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002736fc"); // 0x002736fc
extern "C" u32 __h18_call_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c"); // 0x0027375c
extern "C" u32 __h18_call_00273760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273760"); // 0x00273760
extern "C" u32 __h18_call_002738b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002738b4"); // 0x002738b4
extern "C" u32 __h18_call_0027390c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027390c"); // 0x0027390c
extern "C" u32 __h18_call_00273958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273958"); // 0x00273958
extern "C" u32 __h18_call_00273a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a78"); // 0x00273a78
extern "C" u32 __h18_call_00273a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a98"); // 0x00273a98
extern "C" u32 __h18_call_00273ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ab0"); // 0x00273ab0
extern "C" u32 __h18_call_00273bdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bdc"); // 0x00273bdc
extern "C" u32 __h18_call_00273bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bfc"); // 0x00273bfc
extern "C" u32 __h18_call_00273de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273de8"); // 0x00273de8
extern "C" u32 __h18_call_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4"); // 0x00273ec4
extern "C" u32 __h18_call_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4"); // 0x00273fa4
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_002741f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002741f4"); // 0x002741f4
extern "C" u32 __h18_call_00274200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274200"); // 0x00274200
extern "C" u32 __h18_call_00274230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274230"); // 0x00274230
extern "C" u32 __h18_call_00274a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274a08"); // 0x00274a08
extern "C" u32 __h18_call_0027521c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027521c"); // 0x0027521c
extern "C" u32 __h18_call_0027549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027549c"); // 0x0027549c
extern "C" u32 __h18_call_002755d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002755d4"); // 0x002755d4
extern "C" u32 __h18_call_00275818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275818"); // 0x00275818
extern "C" u32 __h18_call_00275984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275984"); // 0x00275984
extern "C" u32 __h18_call_00275a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a18"); // 0x00275a18
extern "C" u32 __h18_call_00275a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a38"); // 0x00275a38
extern "C" u32 __h18_call_00275a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a8c"); // 0x00275a8c
extern "C" u32 __h18_call_00275b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275b48"); // 0x00275b48
extern "C" u32 __h18_call_00275c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275c2c"); // 0x00275c2c
extern "C" u32 __h18_call_00275ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275ca0"); // 0x00275ca0
extern "C" u32 __h18_call_00275e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e38"); // 0x00275e38
extern "C" u32 __h18_call_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e58"); // 0x00275e58
extern "C" u32 __h18_call_00276034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276034"); // 0x00276034
extern "C" u32 __h18_call_0027605c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027605c"); // 0x0027605c
extern "C" u32 __h18_call_00276088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276088"); // 0x00276088
extern "C" u32 __h18_call_002760bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002760bc"); // 0x002760bc
extern "C" u32 __h18_call_00276170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276170"); // 0x00276170
extern "C" u32 __h18_call_002761fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002761fc"); // 0x002761fc
extern "C" u32 __h18_call_002762d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762d0"); // 0x002762d0
extern "C" u32 __h18_call_002762e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762e8"); // 0x002762e8
extern "C" u32 __h18_call_0027636c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027636c"); // 0x0027636c
extern "C" u32 __h18_call_002763a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002763a8"); // 0x002763a8
extern "C" u32 __h18_call_00276488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276488"); // 0x00276488
extern "C" u32 __h18_call_002764a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002764a8"); // 0x002764a8
extern "C" u32 __h18_call_002764d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002764d4"); // 0x002764d4
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_00276580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276580"); // 0x00276580
extern "C" u32 __h18_call_002765b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002765b8"); // 0x002765b8
extern "C" u32 __h18_call_002766cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002766cc"); // 0x002766cc
extern "C" u32 __h18_call_002766f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002766f0"); // 0x002766f0
extern "C" u32 __h18_call_00276718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276718"); // 0x00276718
extern "C" u32 __h18_call_002767b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002767b0"); // 0x002767b0
extern "C" u32 __h18_call_00276840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276840"); // 0x00276840
extern "C" u32 __h18_call_00276b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276b74"); // 0x00276b74
extern "C" u32 __h18_call_00276ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276ba4"); // 0x00276ba4
extern "C" u32 __h18_call_00276bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276bc0"); // 0x00276bc0
extern "C" u32 __h18_call_00276bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276bd8"); // 0x00276bd8
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_00276cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276cac"); // 0x00276cac
extern "C" u32 __h18_call_00277dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00277dcc"); // 0x00277dcc
extern "C" u32 __h18_call_00277e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00277e4c"); // 0x00277e4c
extern "C" u32 __h18_call_00277f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_InitRuntimeMemory"); // 0x00277f9c
extern "C" u32 __h18_call_0027af3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027af3c"); // 0x0027af3c
extern "C" u32 __h18_call_0027b100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b100"); // 0x0027b100
extern "C" u32 __h18_call_0027b424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b424"); // 0x0027b424
extern "C" u32 __h18_call_0027b4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b4ec"); // 0x0027b4ec
extern "C" u32 __h18_call_0027b524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("02d_func_0027b524"); // 0x0027b524
extern "C" u32 __h18_call_0027b8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b8cc"); // 0x0027b8cc
extern "C" u32 __h18_call_0027c640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027c640"); // 0x0027c640
extern "C" u32 __h18_call_0027ceb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ceb8"); // 0x0027ceb8
extern "C" u32 __h18_call_0027cedc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027cedc"); // 0x0027cedc
extern "C" u32 __h18_call_0027d010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d010"); // 0x0027d010
extern "C" u32 __h18_call_0027d334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d334"); // 0x0027d334
extern "C" u32 __h18_call_0027d35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d35c"); // 0x0027d35c
extern "C" u32 __h18_call_0027d67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d67c"); // 0x0027d67c
extern "C" u32 __h18_call_0027d6e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d6e4"); // 0x0027d6e4
extern "C" u32 __h18_call_0027d700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d700"); // 0x0027d700
extern "C" u32 __h18_call_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d77c"); // 0x0027d77c
extern "C" u32 __h18_call_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d81c"); // 0x0027d81c
extern "C" u32 __h18_call_0027d830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d830"); // 0x0027d830
extern "C" u32 __h18_call_0027d884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d884"); // 0x0027d884
extern "C" u32 __h18_call_0027d9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d9b8"); // 0x0027d9b8
extern "C" u32 __h18_call_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027da20"); // 0x0027da20
extern "C" u32 __h18_call_0027db00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db00"); // 0x0027db00
extern "C" u32 __h18_call_0027db24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db24"); // 0x0027db24
extern "C" u32 __h18_call_0027db38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db38"); // 0x0027db38
extern "C" u32 __h18_call_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78"); // 0x0027db78
extern "C" u32 __h18_call_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbb8"); // 0x0027dbb8
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dd94"); // 0x0027dd94
extern "C" u32 __h18_call_0027de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de00"); // 0x0027de00
extern "C" u32 __h18_call_0027de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de14"); // 0x0027de14
extern "C" u32 __h18_call_0027ee10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ee10"); // 0x0027ee10
extern "C" u32 __h18_call_0027ee6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapDepart_func_0027ee6c"); // 0x0027ee6c
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_0027f13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f13c"); // 0x0027f13c
extern "C" u32 __h18_call_0027f150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f150"); // 0x0027f150
extern "C" u32 __h18_call_0027fd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fd08"); // 0x0027fd08
extern "C" u32 __h18_call_0027fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fe84"); // 0x0027fe84
extern "C" u32 __h18_call_0027ff10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ff10"); // 0x0027ff10
extern "C" u32 __h18_call_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028075c"); // 0x0028075c
extern "C" u32 __h18_call_00280d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FrameTex_func_00280d30"); // 0x00280d30
extern "C" u32 __h18_call_00280f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280f3c"); // 0x00280f3c
extern "C" u32 __h18_call_002819f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f4"); // 0x002819f4
extern "C" u32 __h18_call_002819f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f8"); // 0x002819f8
extern "C" u32 __h18_call_00282f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282f24"); // 0x00282f24
extern "C" u32 __h18_call_00282f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282f3c"); // 0x00282f3c
extern "C" u32 __h18_call_002830e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002830e0"); // 0x002830e0
extern "C" u32 __h18_call_00284aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00284aa8"); // 0x00284aa8
extern "C" u32 __h18_call_00284c14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00284c14"); // 0x00284c14
extern "C" u32 __h18_call_002854ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002854ec"); // 0x002854ec
extern "C" u32 __h18_call_0028550c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028550c"); // 0x0028550c
extern "C" u32 __h18_call_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002857e4"); // 0x002857e4
extern "C" u32 __h18_call_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00285f14"); // 0x00285f14
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00287b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b10"); // 0x00287b10
extern "C" u32 __h18_call_00287b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b4c"); // 0x00287b4c
extern "C" u32 __h18_call_00287e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287e9c"); // 0x00287e9c
extern "C" u32 __h18_call_00289654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289654"); // 0x00289654
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897dc"); // 0x002897dc
extern "C" u32 __h18_call_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810"); // 0x00289810
extern "C" u32 __h18_call_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870"); // 0x00289870
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ac0"); // 0x00289ac0
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289fdc"); // 0x00289fdc
extern "C" u32 __h18_call_0028a04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a04c"); // 0x0028a04c
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_0028a688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Init"); // 0x0028a688
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d498"); // 0x0028d498
extern "C" u32 __h18_call_0028d908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028d908"); // 0x0028d908
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029066c"); // 0x0029066c
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00291000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291000"); // 0x00291000
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_00291a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a08"); // 0x00291a08
extern "C" u32 __h18_call_00291cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("naviMain_func_00291cac"); // 0x00291cac
extern "C" u32 __h18_call_00292e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e70"); // 0x00292e70
extern "C" u32 __h18_call_00292e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e88"); // 0x00292e88
extern "C" u32 __h18_call_0029350c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029350c"); // 0x0029350c
extern "C" u32 __h18_call_0029357c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029357c"); // 0x0029357c
extern "C" u32 __h18_call_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002935ec"); // 0x002935ec
extern "C" u32 __h18_call_002937c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002937c4"); // 0x002937c4
extern "C" u32 __h18_call_00293a30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a30"); // 0x00293a30
extern "C" u32 __h18_call_00293a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a74"); // 0x00293a74
extern "C" u32 __h18_call_00293a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00293a84"); // 0x00293a84
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294ad8"); // 0x00294ad8
extern "C" u32 __h18_call_002958e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958e0"); // 0x002958e0
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00297c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297c9c"); // 0x00297c9c
extern "C" u32 __h18_call_00298a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298a74"); // 0x00298a74
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a368"); // 0x0029a368
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029b0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSubState"); // 0x0029b0e0
extern "C" u32 __h18_call_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc"); // 0x0029b0fc
extern "C" u32 __h18_call_0029be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029be68"); // 0x0029be68
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Close"); // 0x0029bfec
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c178"); // 0x0029c178
extern "C" u32 __h18_call_0029c360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c360"); // 0x0029c360
extern "C" u32 __h18_call_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c468"); // 0x0029c468
extern "C" u32 __h18_call_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c49c"); // 0x0029c49c
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c"); // 0x0029c68c
extern "C" u32 __h18_call_0029c6ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6ac"); // 0x0029c6ac
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_0029c70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState1"); // 0x0029c70c
extern "C" u32 __h18_call_0029c72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState2"); // 0x0029c72c
extern "C" u32 __h18_call_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c74c"); // 0x0029c74c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db94"); // 0x0029db94
extern "C" u32 __h18_call_0029e01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e01c"); // 0x0029e01c
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e248"); // 0x0029e248
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2cc"); // 0x0029e2cc
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029eb30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb30"); // 0x0029eb30
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b89d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b89d4"); // 0x002b89d4
extern "C" u32 __h18_call_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b70"); // 0x002b8b70
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd348"); // 0x002bd348
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4"); // 0x002c2ba4
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c8750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c8750"); // 0x002c8750
extern "C" u32 __h18_call_002c8a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c8a78"); // 0x002c8a78
extern "C" u32 __h18_call_002c9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9ad8"); // 0x002c9ad8
extern "C" u32 __h18_call_002c9b3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9b3c"); // 0x002c9b3c
extern "C" u32 __h18_call_002c9c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9c1c"); // 0x002c9c1c
extern "C" u32 __h18_call_002d27f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d27f8"); // 0x002d27f8
extern "C" u32 __h18_call_002d2a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d2a94"); // 0x002d2a94
extern "C" u32 __h18_call_002d3a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d3a74"); // 0x002d3a74
extern "C" u32 __h18_call_002d3d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d3d6c"); // 0x002d3d6c
extern "C" u32 __h18_call_002d3ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d3ddc"); // 0x002d3ddc
extern "C" u32 __h18_call_002d3f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d3f60"); // 0x002d3f60
extern "C" u32 __h18_call_002df7f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df7f8"); // 0x002df7f8
extern "C" u32 __h18_call_002dfa04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfa04"); // 0x002dfa04
extern "C" u32 __h18_call_002dfab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfab4"); // 0x002dfab4
extern "C" u32 __h18_call_002dfdf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfdf0"); // 0x002dfdf0
extern "C" u32 __h18_call_002e0594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e0594"); // 0x002e0594
extern "C" u32 __h18_call_002e3304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e3304"); // 0x002e3304
extern "C" u32 __h18_call_002eb0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eb0f4"); // 0x002eb0f4
extern "C" u32 __h18_call_002eb144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eb144"); // 0x002eb144
extern "C" u32 __h18_call_002eff60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002eff60"); // 0x002eff60
extern "C" u32 __h18_call_002f364c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f364c"); // 0x002f364c
extern "C" u32 __h18_call_002f3fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f3fc4"); // 0x002f3fc4
extern "C" u32 __h18_call_002f49a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f49a4"); // 0x002f49a4
extern "C" u32 __h18_call_002faf3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002faf3c"); // 0x002faf3c
extern "C" u32 __h18_call_002fb090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb090"); // 0x002fb090
extern "C" u32 __h18_call_002fb2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb2f4"); // 0x002fb2f4
extern "C" u32 __h18_call_002fb4a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb4a0"); // 0x002fb4a0
extern "C" u32 __h18_call_00307978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_MessageWindowHook"); // 0x00307978
extern "C" u32 __h18_call_0030f534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f534"); // 0x0030f534
extern "C" u32 __h18_call_0030f558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f558"); // 0x0030f558
extern "C" u32 __h18_call_0030f904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f904"); // 0x0030f904
extern "C" u32 __h18_call_00316e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00316e44"); // 0x00316e44
extern "C" u32 __h18_call_00316f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00316f2c"); // 0x00316f2c
extern "C" u32 __h18_call_0031d6d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031d6d4"); // 0x0031d6d4
extern "C" u32 __h18_call_00328d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00328d50"); // 0x00328d50
extern "C" u32 __h18_call_0032b5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032b5a0"); // 0x0032b5a0
extern "C" u32 __h18_call_0032c8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032c8d0"); // 0x0032c8d0
extern "C" u32 __h18_call_003338b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003338b4"); // 0x003338b4
extern "C" u32 __h18_call_003422b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003422b0"); // 0x003422b0
extern "C" u32 __h18_call_00394eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00394eec"); // 0x00394eec
extern "C" u32 __h18_call_003a6738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6738"); // 0x003a6738
extern "C" u32 __h18_call_003a6810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6810"); // 0x003a6810
extern "C" u32 __h18_call_003ae56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ae56c"); // 0x003ae56c


namespace smt4::script {

// Semantic draft only; exact byte reproduction is provided by the wrapper.
[[maybe_unused]] static s32 FlowScript_DispatchNativeCommands_Draft(
    FlowScriptExecContext* ctx) {
    if (ctx == nullptr) {
        return -1;
    }

    // 0x72-entry (114 native command hooks) jump table dispatch:
    // Dispatches Atlus high-level game commands called from .bf FlowScript bytecode:
    // - Map control & door transitions (scr_keekaimap_indoor)
    // - Quest tracking & progress flags (scr_sq_mq_hajiki)
    // - Boss warning banners and audio triggers (scr_boss_warning)
    // - Party member HP/MP heals, alignment score modifications, and item acquisition
    u32 cmd = ctx->current_opcode;
    if (cmd >= 0x72) {
        return 0;
    }

    switch (cmd) {
        case 0x00: // scr_nop
            return 0;
        case 0x01: // scr_map_transition
        case 0x02: // scr_warp_player
        case 0x03: // scr_door_open
        case 0x04: // scr_fade_in
        case 0x05: // scr_fade_out
        case 0x06: // scr_bgm_play
        case 0x07: // scr_bgm_stop
        case 0x08: // scr_se_play
        case 0x09: // scr_camera_set
        case 0x0A: // scr_camera_reset
        case 0x0B: // scr_event_start
        case 0x0C: // scr_event_end
        case 0x0D: // scr_msg_sync
        case 0x0E: // scr_keekaimap_indoor
        case 0x0F: // scr_sq_mq_hajiki
        case 0x10: // scr_boss_warning
        default:
            break;
    }

    return 1;
}

//
// Readable partial reconstruction (intentionally not compiled). The incoming
// ctrl argument is not read by the binary. It loads the event-work pointer from
// global slot 0x0043DCF0 and immediately returns 0 when event_work[0x1c] is
// 0x17. Other states pass through a common prelude: camp_func_002a8a08,
// ui_func_002bf9f0 for event-work offsets +0x68, +0xf4, +0x20c, and +0x4c8,
// then script_vm_func_0026ddc4 and script_vm_func_0026dd68. A later 23-way
// dispatch uses event_work[0x1c]; the routine's detailed state effects are
// intentionally left unresolved here rather than guessing their semantics.
// All non-fast-exit paths converge on an increment of event_work[0x18] and
// return 0. See the raw wrapper below for the complete verified byte span.
#if 0
s32 FlowScript_EvalStateControl_ReadableDraft(FlowScriptStateControl* ctrl) {
    (void)ctrl; // The binary replaces the argument before dereferencing anything.
    auto* const event_work =
        *reinterpret_cast<volatile u8**>(0x0043DCF0);
    const u32 state =
        *reinterpret_cast<volatile u32*>(event_work + 0x1c);
    if (state == 0x17) {
        return 0;
    }

    // Remaining VM/UI/state handlers are deliberately not approximated.
    return 0;
}
#endif

// DECOMP_FUNC(0x001c3ed4, 18660)
extern "C" u32 __h18_lift_001c3ed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_EvalStateControl");
extern "C" u32 __h18_lift_001c3ed4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dcf0u;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001c87a4; }
    r10 = 0x0u;
    r9 = r10;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xf4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x20cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V); }
    if (Z) { goto L_001c3fac; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (Z) { goto L_001c3fac; }
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (Z) { goto L_001c3fac; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_001c3fac; }
L_001c3f74:;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V); }
    if (Z) { goto L_001c40f4; }
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (Z) { goto L_001c40f4; }
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c3fb4; }
    goto L_001c40f4;
L_001c3fac:;
    r0 = 0x1u;
    goto L_001c3f74;
L_001c3fb4:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c40f4; }
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c40f4; }
    r0 = 0x43dcf0u;
    r5 = 0x0u;
    r7 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r7 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c4008; }
L_001c3ff0:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c3ff0; }
L_001c4008:;
    r0 = (r7) + (0x400u);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    _cfg_wr32((r7 + 0x6b8u), r11);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    if (N == V) { goto L_001c4088; }
L_001c4044:;
    r0 = ((r5 << 3u)) - (r5);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x8u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c4044; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x8u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c40d4;
L_001c4088:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_001c40d4; }
L_001c409c:;
    r0 = ((r5 << 3u)) - (r5);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x7u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c409c; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001c40d4:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = __h18_call_00297128(r0, r1, r2, r3); }
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x1u;
    r0 = 0x15u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
L_001c40f4:;
    r8 = (~(0x0u));
    r5 = 0x0u;
L_001c40fc:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r0 + 0x7cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r7 = r0;
    if (!Z) { (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001c41b0; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1bu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c40fc; }
L_001c412c:;
    /* nop/hint */
    r0 = __h18_call_00282f3c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x3au), r0);
    /* nop/hint */
    r0 = __h18_call_002830e0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr8((r4 + 0x44u), r0);
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001c41b8; case 1u: goto L_001c42ec; case 2u: goto L_001c4330; case 3u: goto L_001c43b8; case 4u: goto L_001c4424; case 5u: goto L_001c8534; case 6u: goto L_001c48d4; case 7u: goto L_001c8534; case 8u: goto L_001c515c; case 9u: goto L_001c8534; case 10u: goto L_001c6a90; case 11u: goto L_001c6e7c; case 12u: goto L_001c8534; case 13u: goto L_001c7428; case 14u: goto L_001c7574; case 15u: goto L_001c7774; case 16u: goto L_001c8534; case 17u: goto L_001c7954; case 18u: goto L_001c7988; case 19u: goto L_001c7d0c; case 20u: goto L_001c8068; case 21u: goto L_001c8234; case 22u: goto L_001c84fc; default: break; } }
    goto L_001c8534;
L_001c41b0:;
    r8 = r5;
    goto L_001c412c;
L_001c41b8:;
    r5 = 0x0u;
L_001c41bc:;
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    if (Z) { goto L_001c41f4; }
    r1 = 0x0u;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c42a8; }
    goto L_001c4208;
L_001c41f4:;
    r1 = 0x1u;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c428c; }
L_001c4208:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c41bc; }
L_001c4214:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c8534; }
L_001c421c:;
    /* nop/hint */
    r0 = __h18_call_0026dd50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4240; }
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
L_001c4240:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
    r0 = (r4) + (0x940u);
    /* nop/hint */
    r0 = __h18_call_00293a74(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r0 = __h18_call_00293a74(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002937c4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c42d4; }
    goto L_001c42c4;
L_001c428c:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x3cu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c421c; }
    goto L_001c4214;
L_001c42a8:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x3cu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c421c; }
    goto L_001c4214;
L_001c42c4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r0);
L_001c42d4:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = 0x1u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c42ec:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001c8534; }
    r0 = 0x1u;
    r0 = __h18_call_0026d910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_00282f24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    goto L_001c6a7c;
L_001c4330:;
    /* nop/hint */
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = __h18_call_00201440(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c437c; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c43ac;
L_001c437c:;
    /* nop/hint */
    r0 = __h18_call_00201440(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001c43ac; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001c43ac:;
    r1 = 0x0u;
    r0 = 0x3u;
    goto L_001c756c;
L_001c43b8:;
    r0 = (r4) + (0x180u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4408; }
    r1 = 0x0u;
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
L_001c43e4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x1u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002937c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c4408:;
    r1 = 0x1u;
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    goto L_001c43e4;
L_001c4424:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x670u), r0);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xdcu);
    r9 = r0;
    r0 = _cfg_rd8s((r0 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c445c; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x93du), r11);
    /* nop/hint */
    goto L_001c4548;
L_001c445c:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4548; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c44c4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c44e8; }
    r0 = __h18_call_0026d8dc(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4508;
L_001c44c4:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4508;
L_001c44e8:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c4508:;
    r6 = 0x0u;
    r5 = r6;
L_001c4510:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c4510; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { r0 = 0x1u; }
    r0 = __h18_call_0026d8c0(r0, r1, r2, r3);
L_001c4548:;
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c45f8; }
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c4814; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r7 = 0x0u;
L_001c4574:;
    r5 = (r5) + (r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x3u; }
    if (N != V) { goto L_001c459c; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c4594; }
    r5 = 0x0u;
    goto L_001c45c0;
L_001c4594:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c45c0; }
L_001c459c:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r7 = (r7) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V); }
    if (N != V) { goto L_001c4574; }
L_001c45c0:;
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4814; }
    r1 = r5;
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4814;
L_001c45f8:;
    r0 = 0x43dcf0u;
    r6 = r9;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c4648; }
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c4648; }
    r5 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r5 + 0xb4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4658; }
    r0 = _cfg_rd16s((r5 + 0xb6u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c466c; }
L_001c4648:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001c46d4; }
    goto L_001c4694;
L_001c4658:;
    r0 = r6;
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4674;
L_001c466c:;
    r0 = r6;
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
L_001c4674:;
    /* nop/hint */
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_001c4804;
L_001c4694:;
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c46d4; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4814;
L_001c46d4:;
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4814; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4714; }
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001c4790; }
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c4790; }
L_001c4714:;
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c4800; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x66cu));
    _cfg_wr32((r4 + 0x670u), r0);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001c475c; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_001c475c:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001c4814; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4814;
L_001c4790:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c480c; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c47c4:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c47c4; }
    r5 = 0x0u;
L_001c47e4:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c47e4; }
L_001c4800:;
    r0 = 0x100016eu;
L_001c4804:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001c4814;
L_001c480c:;
    r0 = 0x1u;
    r0 = __h18_call_0026d910(r0, r1, r2, r3);
L_001c4814:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_001c4840; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_001c4858; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001c4858; }
    goto L_001c4864;
L_001c4840:;
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4864;
L_001c4858:;
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
L_001c4864:;
    r5 = 0x0u;
L_001c4868:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c4868; }
    r5 = 0x0u;
L_001c4888:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c4888; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026d1b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c48d4:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r9 = (r4) + (0x940u);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r4) + (0x800u); }
    if (!Z) { r9 = (r9) + (0x1a4u); }
    r0 = r9;
    _cfg_wr32(sp, r1);
    if (Z) { goto L_001c4914; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c4938;
L_001c4914:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = (r5) + (r0);
L_001c4938:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x674u), r0);
    r0 = r9;
    r0 = _cfg_rd8s((r0 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4968; }
    r0 = r9;
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c497c; }
L_001c4968:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    _cfg_wr8((r9 + 0x61u), r11);
    _cfg_wr8((r9 + 0x60u), r11);
    goto L_001c4a50;
L_001c497c:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4a50; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r9;
    if (Z) { goto L_001c49bc; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r10 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r10) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c49e0;
L_001c49bc:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r10 = (r0) + ((r1 << 2u));
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r10);
L_001c49e0:;
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c4a18; }
    r0 = __h18_call_0026d8dc(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4a38;
L_001c4a18:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c4a38:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { r0 = 0x0u; }
    r0 = __h18_call_0026d8c0(r0, r1, r2, r3);
L_001c4a50:;
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c4c20; }
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c5074; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r9;
    if (Z) { goto L_001c4a98; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c4abc;
L_001c4a98:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = (r5) + (r0);
L_001c4abc:;
    r8 = r5;
    r6 = 0x0u;
L_001c4ac4:;
    r5 = (r5) + (r7);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x17u; }
    if (N != V) { goto L_001c4adc; }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
L_001c4adc:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c4b04; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c4ac4; }
L_001c4b04:;
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    if (Z) { goto L_001c5074; }
    r0 = (r4) + ((r8 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c4b60; }
    r0 = _cfg_asr32(r5, 31u);
    _cfg_wr32((r4 + 0x2cu), r11);
    r6 = (r5) + ((r0 >> 30u));
    r0 = (r6) & ~(0x3u);
    r1 = (r5) - (r0);
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = r9;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4c0c;
L_001c4b60:;
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001c4ba4; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (r5) - (0xcu);
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r0) + ((r1 >> 30u));
    r1 = (r5) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r5, 2u);
    r0 = r9;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4bcc;
L_001c4ba4:;
    r0 = _cfg_asr32(r5, 31u);
    _cfg_wr32((r4 + 0x2cu), r11);
    r6 = (r5) + ((r0 >> 30u));
    r0 = (r6) & ~(0x3u);
    r1 = (r5) - (r0);
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = r9;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
L_001c4bcc:;
    r5 = 0x0u;
L_001c4bd0:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c4bd0; }
    r5 = 0x0u;
L_001c4bf0:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c4bf0; }
L_001c4c0c:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5074;
L_001c4c20:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c4c30; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001c4ca4; }
L_001c4c30:;
    r10 = (r8) - (0x4u);
    (void)_cfg_sub_f(r10, 0x17u, N, Z, C, V);
    if (C && !Z) { goto L_001c4ca4; }
    r0 = _cfg_rd32((r9 + 0x50u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c5074; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r5) + ((r0 << 2u));
    r0 = (r8) - (0x4u);
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r0) + ((r1 >> 30u));
    r1 = (r5) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r9;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r5, 2u);
    r0 = r9;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r10, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (Z) { goto L_001c5074; }
    goto L_001c4f40;
L_001c4ca4:;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c4cf0; }
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c4cf0; }
    r10 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r10 + 0xb4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4d28; }
    r0 = _cfg_rd16s((r10 + 0xb6u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4d3c; }
L_001c4cf0:;
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_0026d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4d7c; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_001c4f40;
L_001c4d28:;
    r0 = r9;
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c4d44;
L_001c4d3c:;
    r0 = r9;
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
L_001c4d44:;
    /* nop/hint */
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5074;
L_001c4d7c:;
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c4e24; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r9;
    if (Z) { goto L_001c4dd4; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c4dfc;
L_001c4dd4:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r1 << 2u);
    r0 = (r0) + ((r0 << 1u));
    r6 = (r1) + ((r0 << 2u));
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_001c4dfc:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_001c5074; }
    r0 = (r4) + ((r5 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5074;
L_001c4e24:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c4e50; }
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001c4f48; }
    r0 = (r8) - (0x4u);
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (C && !Z) { goto L_001c4f48; }
L_001c4e50:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r9;
    if (Z) { goto L_001c4e7c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c4ea0;
L_001c4e7c:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_001c4ea0:;
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N == V) { goto L_001c4f3c; }
    r1 = (r4) + ((r0 << 3u));
    r1 = (r1) + (0x700u);
    r1 = _cfg_rd16((r1 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c4f3c; }
    r1 = _cfg_rd8((r4 + 0x66cu));
    _cfg_wr32((r4 + 0x674u), r0);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001c4ee4; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_001c4ee4:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001c4f08; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_001c4f08:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001c5074; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5074;
L_001c4f3c:;
    r0 = 0x100016eu;
L_001c4f40:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001c5074;
L_001c4f48:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c504c; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_001c502c; }
    r0 = _cfg_rd32((r4 + 0x670u));
    r1 = (r6) + (0x9100u);
    r1 = (r1) + (0x7u);
    r0 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c4fc8; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
L_001c4f94:;
    r6 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c4fbc; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r7 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    if (Z) { _cfg_wr16((r0 + r6), r11); }
L_001c4fbc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c4f94; }
L_001c4fc8:;
    r5 = 0x0u;
L_001c4fcc:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c4fcc; }
    r5 = 0x0u;
L_001c4fec:;
    r1 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r2 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c4fec; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
L_001c502c:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x34u), r11); }
    if (Z) { r0 = __h18_call_0026d810(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = 0x100016eu;
    goto L_001c4f40;
L_001c504c:;
    r0 = 0x1u;
    r0 = __h18_call_0026d910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5074; }
    r0 = _cfg_rd8((r4 + 0x42u));
    r9 = (r4) + (0x940u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r4) + (0x800u); }
    if (!Z) { r9 = (r9) + (0x1a4u); }
L_001c5074:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_001c50a0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_001c50c4; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001c50c4; }
    goto L_001c50dc;
L_001c50a0:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c50dc; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c50dc;
L_001c50c4:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c50dc; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
L_001c50dc:;
    r5 = 0x0u;
L_001c50e0:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c50e0; }
    r5 = 0x0u;
L_001c5100:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c5100; }
    r0 = r9;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026d1b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c515c:;
    r10 = (r4) + (0x800u);
    r1 = (sp) + (0x8u);
    r0 = (r4) + (0x600u);
    r10 = (r10) + (0x208u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr16((r0 + 0xbcu), r11);
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r4) + (0x800u); }
    if (!Z) { r10 = (r10) + (0x26cu); }
    r0 = r10;
    r0 = _cfg_rd8s((r0 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c51ac; }
    r0 = r10;
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c51c8; }
L_001c51ac:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0029e260(r0, r1, r2, r3); }
    _cfg_wr8((r10 + 0x61u), r11);
    _cfg_wr8((r10 + 0x60u), r11);
    goto L_001c535c;
L_001c51c8:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c535c; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001c5204; }
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
L_001c51f4:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c5294; }
    goto L_001c5228;
L_001c5204:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_001c528c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_001c528c; }
L_001c5228:;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c5370; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c52d4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c52f8; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5318;
L_001c528c:;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    goto L_001c51f4;
L_001c5294:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0xb50u);
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c535c;
L_001c52d4:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5318;
L_001c52f8:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c5318:;
    r9 = 0x0u;
    r5 = r9;
L_001c5320:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r9 = (r9) + (0x1u); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c5320; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c5428; }
    goto L_001c5420;
L_001c5354:;
    /* nop/hint */
    r0 = __h18_call_0026d8c0(r0, r1, r2, r3);
L_001c535c:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V); }
    r5 = 0x0u;
    if (!Z) { goto L_001c5444; }
    goto L_001c5430;
L_001c5370:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r10;
    if (Z) { goto L_001c539c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c53c0;
L_001c539c:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = (r0 << 2u);
    r0 = (r1) + ((r1 << 1u));
    r5 = (r2) + ((r0 << 2u));
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_001c53c0:;
    r0 = (r0) - (0x4u);
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c53ec; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    goto L_001c540c;
L_001c53ec:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c540c:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001c5428; }
L_001c5420:;
    r0 = 0x1u;
    goto L_001c5354;
L_001c5428:;
    r0 = 0x0u;
    goto L_001c5354;
L_001c5430:;
    (void)_cfg_sub_f(r8, 0x1bu, N, Z, C, V);
    if (C && !Z) { goto L_001c5444; }
    r0 = _cfg_rd32((r10 + 0x50u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x1u; }
L_001c5444:;
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c5750; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c68cc; }
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c5564; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r7 = 0x0u;
L_001c5494:;
    r5 = (r5) + (r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x3u; }
    if (N != V) { goto L_001c54bc; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c54b4; }
    r5 = 0x0u;
    goto L_001c54e0;
L_001c54b4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c54e0; }
L_001c54bc:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r7 = (r7) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V); }
    if (N != V) { goto L_001c5494; }
L_001c54e0:;
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c68cc; }
    r1 = r5;
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c68cc; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_001c553c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r2 = 0x0u;
    r0 = _cfg_rd8s((r0 + 0x7u));
    r1 = r5;
    r0 = __h18_call_0026ce10(r0, r1, r2, r3);
L_001c553c:;
    (void)_cfg_sub_f(r8, r5, N, Z, C, V);
    if (Z) { goto L_001c68cc; }
    r0 = (r4) + ((r8 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c68cc;
L_001c5564:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r10;
    if (Z) { goto L_001c5590; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c55b4;
L_001c5590:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_001c55b4:;
    r5 = (r0) - (0x4u);
    r8 = r5;
    r7 = 0x0u;
L_001c55c0:;
    r5 = (r5) + (r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x17u; }
    if (N != V) { goto L_001c55d8; }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
L_001c55d8:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c5600; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c55c0; }
L_001c5600:;
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    if (Z) { goto L_001c68cc; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c564c; }
    r0 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0x2cu), r11);
    r1 = _cfg_asr32(r0, 31u);
    r6 = (r0) + ((r1 >> 30u));
    r1 = (r6) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c56fc;
L_001c564c:;
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001c5690; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (r5) - (0x8u);
    r1 = _cfg_asr32(r0, 31u);
    r6 = (r0) + ((r1 >> 30u));
    r1 = (r6) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c56bc;
L_001c5690:;
    r0 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0x2cu), r11);
    r1 = _cfg_asr32(r0, 31u);
    r6 = (r0) + ((r1 >> 30u));
    r1 = (r6) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
L_001c56bc:;
    r6 = 0x0u;
L_001c56c0:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c56c0; }
    r6 = 0x0u;
L_001c56e0:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c56e0; }
L_001c56fc:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c68cc; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_001c5730; }
    r0 = (r4) + ((r5 << 3u));
    r2 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x738u));
    r1 = r5;
    r0 = __h18_call_0026ce10(r0, r1, r2, r3);
L_001c5730:;
    r0 = (r4) + ((r8 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c68cc;
L_001c5750:;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c579c; }
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c579c; }
    r9 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r9 + 0xb4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c581c; }
    r0 = _cfg_rd16s((r9 + 0xb6u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5830; }
L_001c579c:;
    r9 = 0x43dcf0u;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001c588c; }
    r1 = 0x0u;
    r0 = r10;
    r0 = __h18_call_0026d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c588c; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c5804; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c57e4:;
    r2 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r1 = r2;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c57e4; }
L_001c5804:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_001c649c;
L_001c581c:;
    r0 = r10;
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5838;
L_001c5830:;
    r0 = r10;
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
L_001c5838:;
    /* nop/hint */
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
    r0 = r10;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001c5868; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0029e260(r0, r1, r2, r3); }
L_001c5868:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c68cc;
L_001c588c:;
    r1 = 0x1u;
    r0 = r10;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    r0 = (r0) | (r5); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c597c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c58f4; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r5) + ((r0 << 2u));
    r0 = _cfg_asr32(r8, 31u);
    r5 = (r8) + ((r0 >> 30u));
    r0 = (r5) & ~(0x3u);
    r1 = (r8) - (r0);
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r5, 2u);
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
L_001c58f4:;
    r5 = 0x0u;
L_001c58f8:;
    r2 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r1 = r2;
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c58f8; }
    r5 = 0x0u;
L_001c5928:;
    r2 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r1 = r2;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c5928; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0029e260(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001c68cc;
L_001c597c:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001c6580; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (Z) { goto L_001c65dc; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c59bc; }
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001c6574; }
    (void)_cfg_sub_f(r8, 0x1bu, N, Z, C, V);
    if (C && !Z) { goto L_001c6574; }
L_001c59bc:;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c60c4; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r7 = (r4) + (r5);
    r0 = _cfg_rd8((r7 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c60bc; }
    r8 = (r4) + ((r5 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r8 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001c5a58; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c5bc0; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001c5c18; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c5db0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001c5f34; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { goto L_001c5fdc; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_001c6020; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x670u), r5);
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c5a58:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    r1 = (r4) + (0xb40u);
    r7 = (r4) + (0x800u);
    r7 = (r7) + (0x33cu);
    _cfg_wr8((r0 + r1), r11);
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r2 = _cfg_rd16((r0 + 0x46u));
    r0 = (r4) + ((r1 << 2u));
    _cfg_wr32((r0 + 0xb34u), r2);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001c618c; }
    r0 = __h18_call_001d1728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5b84; }
    r6 = _cfg_rd32(r9);
    r5 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c5af0; }
L_001c5ad8:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c5ad8; }
L_001c5af0:;
    r0 = (r6) + (0x400u);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    _cfg_wr32((r6 + 0x6b8u), r11);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c5b0c:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x7u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c5b0c; }
L_001c5b34:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x5du;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr8((r4 + 0xb42u), r1);
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x1u;
    r0 = 0x15u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c5b84:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x4u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c618c; }
L_001c5b9c:;
    r1 = 0x1u;
    r0 = 0xdu;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c5bc0:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0026ca8c(r0, r1, r2, r3);
    r0 = (0x1c5bd4u) + (0x340u);
    /* nop/hint */
    r0 = __h18_call_0026ca24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ca0c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0026c9e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x670u), r5);
    goto L_001c5fd4;
L_001c5c18:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5c54; }
    r0 = (r6) + (r5);
    r5 = (r0) + (0x9100u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r5 + 0x7u));
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5d20; }
    goto L_001c618c;
L_001c5c54:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c618c; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r2 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x36u));
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x678u), r11); }
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r1 = 0xffu;
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x160u);
    r2 = 0x8cu;
    r5 = r0;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029a368(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x13u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6498;
L_001c5d20:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r5 + 0x7u));
    r2 = 0x0u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0x7u));
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r5 + 0x7u));
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r7 + 0x678u), r11); }
    r0 = _cfg_rd8s((r5 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x1ecu);
    r2 = 0x604u;
    r5 = r0;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c5ee8;
L_001c5db0:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5df0; }
    r0 = (r6) + (r5);
    r5 = (r0) + (0x9100u);
    r2 = _cfg_rd16((r4 + 0x36u));
    r1 = _cfg_rd8s((r5 + 0x7u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c5e88; }
    goto L_001c618c;
L_001c5df0:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r1 = (~(0x0u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c618c; }
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x0u;
    r1 = (~(0x0u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r1 = (~(0x0u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x678u), r11); }
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r1 = 0xffu;
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x13u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6498;
L_001c5e88:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r1 = _cfg_rd8s((r5 + 0x7u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x0u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0x7u));
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x7u));
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r7 + 0x678u), r11); }
L_001c5ee8:;
    r0 = _cfg_rd32((r8 + 0x6c8u));
    r1 = 0xffu;
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x13u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6498;
L_001c5f34:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    _cfg_wr32((r4 + 0x670u), r5);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c5f90; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
    r8 = 0x1u;
L_001c5f5c:;
    r6 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c5f84; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r7 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    if (Z) { _cfg_wr16((r0 + r6), r8); }
L_001c5f84:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c5f5c; }
L_001c5f90:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002eff60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { r0 = 0x6u; }
    if (Z) { goto L_001c5fd4; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x24u), r0);
    goto L_001c618c;
L_001c5fd4:;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    goto L_001c618c;
L_001c5fdc:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c618c; }
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x674u), r0);
    _cfg_wr32((r4 + 0x670u), r5);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c618c; }
    goto L_001c64e4;
L_001c6020:;
    /* nop/hint */
    r0 = __h18_call_0026c8a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (r5);
    if (Z) { goto L_001c608c; }
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = 0x1u;
    _cfg_wr16((r4 + 0x3cu), r0);
    r0 = 0x16u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c608c:;
    r5 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r5 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    _cfg_wr16((r4 + 0x3eu), r0);
    r0 = _cfg_rd8s((r5 + 0x7u));
    _cfg_wr16((r4 + 0x40u), r0);
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x16u;
    goto L_001c5fd4;
L_001c60bc:;
    r0 = 0x100016eu;
    goto L_001c649c;
L_001c60c4:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r10;
    if (Z) { goto L_001c60f0; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c6114;
L_001c60f0:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_001c6114:;
    r5 = (r0) - (0x4u);
    r6 = (r4) + ((r5 << 3u));
    r7 = (r6) + (0x700u);
    r0 = _cfg_rd16((r7 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c60bc; }
    r8 = (r4) + ((r5 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r8 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001c6194; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c628c; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001c62f0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c63ac; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001c6460; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { goto L_001c64a4; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_001c64f8; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x674u), r5);
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
L_001c618c:;
    r0 = 0x100016du;
    goto L_001c649c;
L_001c6194:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    r2 = (r4) + (0xb40u);
    r1 = 0x1u;
    r5 = (r4) + (0x800u);
    _cfg_wr8((r0 + r2), r1);
    r0 = _cfg_rd32((r6 + 0x738u));
    r5 = (r5) + (0x33cu);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = (r4) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xb34u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001c618c; }
    r0 = __h18_call_001d1728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6270; }
    r6 = _cfg_rd32(r9);
    r5 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c6228; }
L_001c6210:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c6210; }
L_001c6228:;
    r0 = (r6) + (0x400u);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    _cfg_wr32((r6 + 0x6b8u), r11);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c6244:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x7u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c6244; }
    goto L_001c5b34;
L_001c6270:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x4u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c5b9c; }
    goto L_001c618c;
L_001c628c:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0026ca8c(r0, r1, r2, r3);
    r0 = (0x1c62a0u) - (0x38cu);
    /* nop/hint */
    r0 = __h18_call_0026ca24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ca0c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0026c9e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x674u), r5);
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c62f0:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r5 = (r6) + (0x400u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd32((r6 + 0x738u));
    r5 = (r5) + (0x338u);
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c618c; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd32((r6 + 0x738u));
    r2 = 0x0u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd32(r5);
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr16((r7 + 0x3cu), r11); }
    r0 = _cfg_rd32((r6 + 0x738u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x1ecu);
    r2 = 0x604u;
    r5 = r0;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c643c;
L_001c63ac:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r5 = (r6) + (0x400u);
    r1 = _cfg_rd32((r6 + 0x738u));
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r5 = (r5) + (0x338u);
    r3 = 0x1u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c618c; }
    r1 = _cfg_rd32((r6 + 0x738u));
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x0u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr16((r7 + 0x3cu), r11); }
L_001c643c:;
    r0 = _cfg_rd32((r8 + 0x6d8u));
    r1 = 0xffu;
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x13u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6498;
L_001c6460:;
    r0 = (r4) + (0x800u);
    r1 = 0x1u;
    r0 = (r0) + (0xdcu);
    _cfg_wr32((r4 + 0x674u), r5);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c618c; }
L_001c6498:;
    r0 = 0x100017cu;
L_001c649c:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001c68cc;
L_001c64a4:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c618c; }
    r1 = (r4) + (0x670u);
    r0 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c618c; }
L_001c64e4:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x12u;
    goto L_001c5fd4;
L_001c64f8:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6540; }
    r0 = _cfg_rd32((r6 + 0x738u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = 0x1u;
    _cfg_wr16((r4 + 0x3cu), r0);
    r0 = 0x16u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c618c;
L_001c6540:;
    r5 = (r6) + (0x400u);
    r0 = _cfg_rd32((r6 + 0x738u));
    r5 = (r5) + (0x338u);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    _cfg_wr16((r4 + 0x3eu), r0);
    r0 = _cfg_rd32(r5);
    _cfg_wr16((r4 + 0x40u), r0);
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x16u;
    goto L_001c5fd4;
L_001c6574:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { goto L_001c65dc; }
L_001c6580:;
    r0 = 0x401u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c65dc; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c65bc; }
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001c65dc; }
    (void)_cfg_sub_f(r8, 0x1bu, N, Z, C, V);
    if (C && !Z) { goto L_001c65dc; }
L_001c65bc:;
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x1u;
    _cfg_wr16((r0 + 0xbcu), r1);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_001c649c;
L_001c65dc:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x66cu));
    if (Z) { goto L_001c689c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001c6638; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c6784; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001c6870; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x34u), r11); }
    if (!Z) { r0 = __h18_call_0026d810(r0, r1, r2, r3); }
L_001c6618:;
    r0 = 0x100016eu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c68cc;
L_001c6638:;
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r7 = (r4) + (0xb40u);
    r0 = (~(0x0u));
    r5 = (r4) + (0x800u);
    _cfg_wr8((r1 + r7), r0);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r5 = (r5) + (0x33cu);
    r1 = (r4) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xb34u), r0);
    r0 = _cfg_rd32((r4 + 0xb3cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0xb3cu), r0);
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r5 = 0x0u;
    r0 = _cfg_rd8((r0 + r7));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c66dc; }
L_001c6680:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c66cc; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xb3cu));
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = (r4) + ((r2 << 2u));
    r0 = _cfg_rd32((r0 + 0xb34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001c66cc; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6730;
L_001c66cc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c6680; }
    goto L_001c6730;
L_001c66dc:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c6724; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xb3cu));
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = (r4) + ((r2 << 2u));
    r0 = _cfg_rd32((r0 + 0xb34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001c6724; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6730;
L_001c6724:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c66dc; }
L_001c6730:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c675c; }
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6618;
L_001c675c:;
    r0 = (r0) + (0x1u);
    r1 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6618;
L_001c6784:;
    r6 = _cfg_rd32(r9);
    r5 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c67b0; }
L_001c6798:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c6798; }
L_001c67b0:;
    r0 = (r6) + (0x400u);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    _cfg_wr32((r6 + 0x6b8u), r11);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c67cc:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x7u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c67cc; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    r0 = 0x5du;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r2 = 0xau;
    r1 = 0x2u;
    _cfg_wr8((r4 + 0x66cu), r2);
    _cfg_wr8((r4 + 0xb42u), r1);
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x1u;
    r0 = 0x15u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6618;
L_001c6870:;
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026c7e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6618;
L_001c689c:;
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r0 = __h18_call_0026d910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c68cc; }
    r0 = _cfg_rd8((r4 + 0x42u));
    r10 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r4) + (0x800u); }
    if (!Z) { r10 = (r10) + (0x26cu); }
L_001c68cc:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_001c6a14; }
L_001c68dc:;
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c68dc; }
    r5 = 0x0u;
L_001c68fc:;
    r1 = 0x0u;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c68fc; }
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c6950; }
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c69b4;
L_001c6950:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r10;
    if (Z) { goto L_001c697c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c69a0;
L_001c697c:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r10;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_001c69a0:;
    r0 = (r0) - (0x4u);
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
L_001c69b4:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_001c69f0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_001c6a08; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001c6a08; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r0 = __h18_call_0026cc2c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001c6a14;
L_001c69f0:;
    r1 = 0x0u;
    r0 = r10;
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6a14;
L_001c6a08:;
    r1 = 0x0u;
    r0 = r10;
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
L_001c6a14:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001c6a7c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xc5u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_001c6a60; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xc5u; }
    if (!Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r5, 0xc4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
L_001c6a60:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc4u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c6a7c:;
    /* nop/hint */
    r0 = __h18_call_0026d1b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c6a90:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6af0; }
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c6ac8; }
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6adc;
L_001c6ac8:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
L_001c6adc:;
    r0 = 0xau;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c6af0:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x670u), r0);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x674u), r0);
L_001c6b00:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6b38; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6b38; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x27u), r1);
L_001c6b38:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c6b00; }
    r5 = 0x0u;
L_001c6b48:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6b80; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6b80; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x27u), r1);
L_001c6b80:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c6b48; }
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c6a7c; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6bf0; }
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c6bf0; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6d6c; }
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    goto L_001c6dec;
L_001c6bf0:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001c6c2c; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c6ce0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_001c6d2c; }
    r0 = 0x270fu;
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x670u), r0);
    _cfg_wr8((r4 + 0x34u), r1);
    _cfg_wr32((r4 + 0x674u), r0);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
L_001c6c24:;
    r0 = 0x100016du;
    goto L_001c6cd0;
L_001c6c2c:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x36u));
    r1 = 0x1u;
    r0 = __h18_call_00394eec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6d04; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r1 = 0x0u;
    r0 = __h18_call_00394eec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c6c94; }
L_001c6c64:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6cc0;
L_001c6c94:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026ddc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026dd68(r0, r1, r2, r3);
L_001c6cc0:;
    r1 = 0x1u;
    r0 = 0x14u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100017cu;
L_001c6cd0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    goto L_001c6a7c;
L_001c6ce0:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r2 = 0x1u;
    r0 = __h18_call_0026c6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6d0c; }
L_001c6d04:;
    r0 = 0x100016eu;
    goto L_001c6cd0;
L_001c6d0c:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r2 = 0x0u;
    r0 = __h18_call_0026c6d0(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c6c94; }
    goto L_001c6c64;
L_001c6d2c:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r2 = 0x0u;
    r0 = __h18_call_0026c6d0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x36u));
    /* nop/hint */
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x11u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6c24;
L_001c6d6c:;
    r6 = 0x43dcf0u;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c6db8; }
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c6db8; }
    r5 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r5 + 0xb4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6e28; }
    r0 = _cfg_rd16s((r5 + 0xb6u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6e54; }
L_001c6db8:;
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_0026d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6ddc; }
    goto L_001c6df4;
L_001c6dd4:;
    /* nop/hint */
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
L_001c6ddc:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x100016fu;
L_001c6dec:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001c6a7c;
L_001c6df4:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c6e68; }
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c6e68; }
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6e3c; }
L_001c6e28:;
    r0 = r9;
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6dd4;
L_001c6e3c:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6e68; }
L_001c6e54:;
    r0 = r9;
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6dd4;
L_001c6e68:;
    r0 = 0x1u;
    r0 = __h18_call_0026d910(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6a7c;
L_001c6e7c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c6eb0; }
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6eb0; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5du, N, Z, C, V);
    if (!Z) { r0 = 0x5du; }
    if (!Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
L_001c6eb0:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c6f30; }
    r5 = (r4) + (0xb00u);
    r0 = _cfg_rd8s((r5 + 0x42u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001c6fd4; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xb34u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r5 + 0x42u));
    r1 = 0x1u;
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r7;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c6f30:;
    /* nop/hint */
    r0 = __h18_call_002958e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0029c70c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c7048; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xb42u));
    r0 = (r0) + (r5);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xb42u), r0);
    if (N != V) { r0 = 0x2u; }
    if (N != V) { _cfg_wr8((r4 + 0xb42u), r0); }
    if (N != V) { goto L_001c8534; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0xb42u), r11); }
    goto L_001c8534;
L_001c6fd4:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x96u));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xb50u);
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0xb98u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { r0 = 0xau; }
    if (C) { r0 = 0x9u; }
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c6f30;
L_001c7048:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7248; }
    r0 = _cfg_rd32((r4 + 0xb4cu));
    r1 = _cfg_rd32((r4 + 0xb48u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { r5 = 0x0u; }
    if (C) { goto L_001c70b0; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x2u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7240; }
    goto L_001c7124;
L_001c70b0:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c70f4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x348u);
    r0 = _cfg_rd16((r0 + 0x46u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = 0x0u;
    r3 = (r3 << 15u);
    r1 = (r3) | ((r1 >> 17u));
    r0 = (r0) ^ ((r1 >> 17u));
    r1 = (r12) ^ (r12);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001c7104; }
L_001c70f4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c70b0; }
    goto L_001c7148;
L_001c7104:;
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N == V) { goto L_001c7148; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x3u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7240; }
L_001c7124:;
    r1 = 0x1u;
    r0 = 0xdu;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7240;
L_001c7148:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0xb50u);
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026d8dc(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c7198:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x4u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c7198; }
    r0 = _cfg_rd8((r4 + 0x42u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c71e8; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x6u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c71f4;
L_001c71e8:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x4u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001c71f4:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026c480(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x1u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7240; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
L_001c7240:;
    r0 = 0x100016du;
    goto L_001c7420;
L_001c7248:;
    /* nop/hint */
    r0 = __h18_call_0029c6ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r2 = (r4) + (0xb40u);
    r5 = 0x0u;
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0xb3cu), r1);
    r0 = _cfg_rd8((r1 + r2));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c72f0; }
L_001c7294:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c72e0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0xb34u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001c72e0; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7344;
L_001c72e0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c7294; }
    goto L_001c7344;
L_001c72f0:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7338; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0xb34u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001c7338; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7344;
L_001c7338:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c72f0; }
L_001c7344:;
    /* nop/hint */
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    r5 = 0x0u;
L_001c738c:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x4u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c738c; }
    r0 = _cfg_rd8((r4 + 0x42u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c73dc; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x6u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c73e8;
L_001c73dc:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x4u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001c73e8:;
    r1 = 0xau;
    _cfg_wr8((r4 + 0x66cu), r1);
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026c480(r0, r1, r2, r3);
    r0 = 0x100016eu;
L_001c7420:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001c8534;
L_001c7428:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_001c7550; }
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r7 = (r4) + (0xb40u);
    r0 = (~(0x0u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0xb3cu), r1);
    _cfg_wr8((r1 + r7), r0);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x33cu);
    r1 = (r4) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xb34u), r0);
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r5 = 0x0u;
    r0 = _cfg_rd8((r0 + r7));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c74e8; }
L_001c748c:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c74d8; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r2 = _cfg_rd16((r0 + 0x46u));
    r0 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0xb34u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001c74d8; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c753c;
L_001c74d8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c748c; }
    goto L_001c753c;
L_001c74e8:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7530; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xb3cu));
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0xb34u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001c7530; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001c753c;
L_001c7530:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c74e8; }
L_001c753c:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
L_001c7550:;
    /* nop/hint */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x1u;
L_001c756c:;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    goto L_001c8534;
L_001c7574:;
    r0 = 0x43dcf0u;
    r6 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r6 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_001c7620; }
L_001c758c:;
    r0 = (r6) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c75c0; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c75c0; }
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001c75cc; }
    goto L_001c75ec;
L_001c75c0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c758c; }
L_001c75cc:;
    r0 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001c7620; }
    r0 = (r6) + (0x940u);
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7600;
L_001c75ec:;
    r0 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c7620; }
    r0 = (r6) + (0x940u);
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
L_001c7600:;
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x24u), r0);
L_001c7620:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_001c7678; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x154u);
    r5 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x5e0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c8534; }
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_0017fac4(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    goto L_001c7f80;
L_001c7678:;
    r3 = 0x0u;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r2 = r3;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    r6 = 0x0u;
    r5 = r6;
L_001c769c:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c76cc; }
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c76cc; }
    r6 = r5;
    goto L_001c76d8;
L_001c76cc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c769c; }
L_001c76d8:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c7714; }
    r0 = (r4) + (0x400u);
    r2 = (r6) + (0x5bu);
    r1 = 0x19u;
    r0 = (r0) + (0x154u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r2 = (r6) + (0x5bu);
    r1 = 0x19u;
    r0 = (r4) + (0x5e0u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7740;
L_001c7714:;
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (N == V) { r6 = (r6) - (0xcu); }
    r0 = (r4) + (0x400u);
    r2 = (r6) + (0x31u);
    r1 = 0x19u;
    r0 = (r0) + (0x154u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r2 = (r6) + (0x31u);
    r1 = 0x19u;
    r0 = (r4) + (0x5e0u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
L_001c7740:;
    r0 = (r4) + (0x400u);
    r1 = 0x3u;
    r0 = (r0) + (0x154u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r4) + (0x5e0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x10001e1u;
    /* nop/hint */
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c7774:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c77bc; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0026c480(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x1u;
    goto L_001c756c;
L_001c77bc:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = _cfg_rd32((r4 + 0x674u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_001c77f8; }
    r0 = _cfg_rd32((r4 + 0x670u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x0u; }
    if (!Z && (N == V)) { goto L_001c7854; }
    goto L_001c7840;
L_001c77f8:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x27u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7834; }
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    goto L_001c788c;
L_001c7834:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c77f8; }
L_001c7840:;
    /* nop/hint */
    r0 = __h18_call_0026bed8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7928;
L_001c7854:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x27u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c78e4; }
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = _cfg_rd32((r4 + 0x670u));
    r6 = r0;
L_001c788c:;
    /* nop/hint */
    r0 = __h18_call_0026bed8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x674u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N != V) { goto L_001c790c; }
L_001c78a4:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7928; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r6 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    if (!Z) { goto L_001c78f4; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x27u), r1);
    _cfg_wr32((r4 + 0x674u), r5);
    /* nop/hint */
    goto L_001c78fc;
L_001c78e4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c7854; }
    goto L_001c7840;
L_001c78f4:;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
L_001c78fc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c78a4; }
    goto L_001c7928;
L_001c790c:;
    r0 = _cfg_rd32((r4 + 0x670u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c7928; }
    r0 = (r4) + ((r7 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr8((r0 + 0x27u), r1);
L_001c7928:;
    r0 = (r4) + (0x400u);
    r1 = 0x70u;
    r0 = (r0) + (0x3fcu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r1 = 0x70u;
    r0 = (r0) + (0x6cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c7954:;
    /* nop/hint */
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x1u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xau;
    goto L_001c756c;
L_001c7988:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x800u); }
    if (!Z) { r5 = (r5) + (0x26cu); }
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c7b50; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001c79d8; }
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
L_001c79c8:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001c7a68; }
    goto L_001c79fc;
L_001c79d8:;
    r0 = _cfg_rd32((r4 + 0xb3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_001c7a60; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_001c7a60; }
L_001c79fc:;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c7acc; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c7aa8; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c7b30; }
L_001c7a3c:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7b50;
L_001c7a60:;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    goto L_001c79c8;
L_001c7a68:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0xb50u);
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7b50;
L_001c7aa8:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7b50;
L_001c7acc:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_001c7af8; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c7b1c;
L_001c7af8:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_001c7b1c:;
    r0 = (r0) - (0x4u);
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7a3c; }
L_001c7b30:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001c7b50:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8534; }
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_001c7c04; }
L_001c7b84:;
    r6 = (r4) + ((r5 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c7b84; }
    r5 = 0x0u;
L_001c7bbc:;
    r1 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c7bbc; }
L_001c7bf0:;
    /* nop/hint */
    r0 = __h18_call_0026c480(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    goto L_001c756c;
L_001c7c04:;
    r0 = _cfg_rd32((r4 + 0x670u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c7c34; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x670u));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7c54;
L_001c7c34:;
    r0 = _cfg_rd32((r4 + 0x674u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7bf0; }
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c7bf0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
L_001c7c54:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c7bf0; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029be68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xdcu);
    r7 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r5) + ((r0 << 2u));
    r2 = 0x0u;
    r1 = r2;
    r0 = 0xfu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r0 = _cfg_asr32(r5, 31u);
    r6 = (r5) + ((r0 >> 30u));
    r0 = (r6) & ~(0x3u);
    r1 = (r5) - (r0);
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = _cfg_asr32(r6, 2u);
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    r0 = 0x100017fu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c7bf0;
L_001c7d0c:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c8534; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001c7d40; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c7ed8; }
    goto L_001c8534;
L_001c7d40:;
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001c7d74; }
L_001c7d54:;
    _cfg_wr8((r4 + 0x34u), r11);
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c7d74:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x800u); }
    if (!Z) { r0 = (r0) + (0x26cu); }
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x208u); }
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x800u); }
    if (!Z) { r5 = (r5) + (0x26cu); }
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c7e1c; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7dfc; }
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r0 + 0x7u));
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7ec4; }
    goto L_001c7e8c;
L_001c7dfc:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7ec4; }
    goto L_001c7e8c;
L_001c7e1c:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_001c7e48; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c7e6c;
L_001c7e48:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_001c7e6c:;
    r0 = (r0) - (0x4u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = (r4) + ((r0 << 3u));
    r2 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x738u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c7ec4; }
L_001c7e8c:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = 0x0u;
    r0 = __h18_call_003a6738(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7ec4; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00205628(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
L_001c7ec4:;
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c805c;
L_001c7ed8:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7f7c; }
    r0 = _cfg_rd8((r4 + 0x42u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x208u); }
    if (!Z) { r0 = (r4) + (0x800u); }
    if (!Z) { r0 = (r0) + (0x26cu); }
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x800u); }
    if (!Z) { r5 = (r5) + (0x26cu); }
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c7fac; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7f88; }
    r1 = 0x9107u;
    r0 = (r0) + (r6);
    r2 = _cfg_rd16((r4 + 0x36u));
    r3 = 0x1u;
    r1 = _cfg_rd8s((r0 + r1));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c805c; }
    goto L_001c8020;
L_001c7f7c:;
    _cfg_wr8((r4 + 0x34u), r11);
L_001c7f80:;
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    goto L_001c8534;
L_001c7f88:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r1 = (~(0x0u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c805c; }
    goto L_001c8020;
L_001c7fac:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_001c7fd8; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c7ffc;
L_001c7fd8:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_001c7ffc:;
    r0 = (r0) - (0x4u);
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = (r4) + ((r0 << 3u));
    r3 = 0x1u;
    r1 = _cfg_rd32((r0 + 0x738u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c805c; }
L_001c8020:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = 0x0u;
    r0 = __h18_call_003a6810(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c805c; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00205628(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
L_001c805c:;
    r1 = 0x1u;
    r0 = 0x8u;
    goto L_001c756c;
L_001c8068:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c8534; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001c809c; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001c8150; }
    goto L_001c8534;
L_001c809c:;
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001c7d54; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { _cfg_wr8((r4 + 0x678u), r11); }
L_001c80cc:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r0 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr8((r0 + 0x679u), r11); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c80cc; }
    r5 = 0x0u;
L_001c8100:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r6 = (r4) + ((r5 << 3u));
    r2 = 0x1u;
    r0 = _cfg_rd32((r6 + 0x738u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr16((r0 + r6), r11); }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c8100; }
    r0 = __h18_call_0020592c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xau;
    goto L_001c756c;
L_001c8150:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c7f7c; }
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x1u;
    r1 = (~(0x0u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c81b8; }
    _cfg_wr8((r4 + 0x678u), r11);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c81b8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x678u), r0); }
L_001c81b8:;
    r5 = 0x0u;
L_001c81bc:;
    r1 = 0x9108u;
    r0 = (r6) + (r5);
    r2 = _cfg_rd16((r4 + 0x36u));
    r3 = 0x1u;
    r1 = _cfg_rd8s((r0 + r1));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr8((r0 + 0x679u), r11); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c81bc; }
    r5 = 0x0u;
L_001c81f4:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r6 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r1 = _cfg_rd32((r6 + 0x738u));
    r3 = 0x1u;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr16((r0 + r6), r11); }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001c81f4; }
    r0 = __h18_call_0026ba2c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xau;
    goto L_001c756c;
L_001c8234:;
    r5 = 0x0u;
L_001c8238:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c8238; }
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8534; }
    r0 = 0x43dcf0u;
    r5 = 0x0u;
    r7 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r7 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c829c; }
L_001c8284:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c8284; }
L_001c829c:;
    r0 = (r7) + (0x400u);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    _cfg_wr32((r7 + 0x6b8u), r11);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_001c82e8; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { goto L_001c756c; }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_001c8304; }
    goto L_001c84f0;
L_001c82e8:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x43u), r0);
    goto L_001c8540;
L_001c8304:;
    r0 = _cfg_rd32((r4 + 0xb48u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x348u);
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32(r5);
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r5 = 0x439ca8u;
    r9 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c8358; }
    r1 = r10;
    r0 = __h18_call_003ae56c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = r9;
    r0 = __h18_call_003ae56c(r0, r1, r2, r3);
L_001c8358:;
    r7 = 0x0u;
L_001c835c:;
    r0 = (r4) + (r7);
    r0 = _cfg_rd8((r0 + 0xb40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r8 = (r4) + ((r7 << 2u)); }
    if (!Z) { goto L_001c83a8; }
L_001c8374:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c839c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = _cfg_rd32((r8 + 0xb34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001c83a8; }
L_001c839c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001c8374; }
L_001c83a8:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001c835c; }
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029be68(r0, r1, r2, r3);
    r0 = _cfg_rd16((r9 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029be68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029c49c(r0, r1, r2, r3);
    r5 = (r4) + (0xb00u);
    r6 = r0;
    r0 = _cfg_rd16((r5 + 0x96u));
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r5 + 0x96u));
    if (Z) { r7 = 0x1u; }
    if (!Z) { r7 = 0x0u; }
    r2 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029c468(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x384u);
    r8 = (r5) + (0x34u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    lr = (r5) + (0x4cu);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x39cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r9 = _cfg_rd32(_b + 20u);
    r10 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r4) + (0xbc0u);
    r8 = (r4) + (0xbd0u);
    r10 = (r5) + (0x70u);
    r1 = _cfg_rd32((r4 + 0xbd8u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    r6 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r9 = _cfg_rd32((r4 + 0xbbcu));
    _cfg_wr32((r5 + 0x88u), r1);
    r1 = (r4) + (0x800u);
    _cfg_wr32((r5 + 0x6cu), r9);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (r5) + (0x80u);
    r2 = 0x500u;
    r1 = (r1) + (0x3dcu);
    r0 = (r5) + (0x8cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xeu));
    r6 = (r4) + (0x1000u);
    r1 = r5;
    _cfg_wr16((r5 + 0x2au), r0);
    r0 = _cfg_rd16((r5 + 0x10u));
    _cfg_wr16((r5 + 0x2cu), r0);
    r0 = _cfg_rd32((r6 + 0x15cu));
    r0 = __h18_call_0029c360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x154u), r0);
    r0 = _cfg_rd8((r5 + 0x48u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x158u), r0);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x46u)); }
    if (!Z) { r0 = __h18_call_0029c178(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = 0x26u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002e3304(r0, r1, r2, r3);
L_001c84f0:;
    r1 = 0x1u;
    r0 = 0x17u;
    goto L_001c756c;
L_001c84fc:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x800u); }
    if (!Z) { r5 = (r5) + (0x26cu); }
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8558; }
    r0 = __h18_call_002958e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r4 + 0x3eu)); }
    if (!Z) { _cfg_wr16((r4 + 0x3cu), r0); }
L_001c8534:;
    r0 = _cfg_rd8((r4 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c8794; }
L_001c8540:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c8794; }
    goto L_001c8670;
L_001c8558:;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001c85e0; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001c85bc; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001c8644; }
L_001c8598:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c85bc:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c85e0:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_001c860c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop/hint */
    goto L_001c8630;
L_001c860c:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_001c8630:;
    r0 = (r0) - (0x4u);
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001c8598; }
L_001c8644:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8534;
L_001c8670:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8794; }
    _cfg_wr8((r4 + 0x43u), r11);
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    if (N == V) { goto L_001c86e8; }
L_001c8698:;
    r0 = ((r5 << 3u)) - (r5);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x5u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c8698; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c8730; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c875c;
L_001c86e8:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_001c875c; }
L_001c86fc:;
    r0 = ((r5 << 3u)) - (r5);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x4u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c86fc; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c874c; }
L_001c8730:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x6u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c875c;
L_001c874c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001c875c:;
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026c480(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002935ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001c8794; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x1u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_001c8794:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x0u;
L_001c87a4:;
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

// Exact ARMv6K span [0x001B7E78, 0x001C05F4), including dispatch table
// and embedded literals/data.
// DECOMP_FUNC(0x001b7e78, 34684)
extern "C" u32 __h18_lift_001b7e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_DispatchNativeCommands");
extern "C" u32 __h18_lift_001b7e78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[552];
    _cfg_zero_sp(sp_buf, 552u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 552));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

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
    r0 = 0x447e28u;
    sp = (sp) - (0x1a4u);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x72u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b8068; case 1u: goto L_001b85f4; case 2u: goto L_001b8608; case 3u: goto L_001b8900; case 4u: goto L_001b8914; case 5u: goto L_001b8944; case 6u: goto L_001b8974; case 7u: goto L_001b8988; case 8u: goto L_001b89a8; case 9u: goto L_001b89bc; case 10u: goto L_001b89dc; case 11u: goto L_001b89fc; case 12u: goto L_001b8a1c; case 13u: goto L_001b8a3c; case 14u: goto L_001b8a5c; case 15u: goto L_001b8a7c; case 16u: goto L_001b8a9c; case 17u: goto L_001b8b30; case 18u: goto L_001b8b7c; case 19u: goto L_001b8ba0; case 20u: goto L_001b8fd4; case 21u: goto L_001b9388; case 22u: goto L_001bff04; case 23u: goto L_001bb4cc; case 24u: goto L_001bb664; case 25u: goto L_001bb888; case 26u: goto L_001bb8dc; case 27u: goto L_001bb95c; case 28u: goto L_001bb9d8; case 29u: goto L_001bbc4c; case 30u: goto L_001bbcd4; case 31u: goto L_001bbdb0; case 32u: goto L_001bbdd8; case 33u: goto L_001bbe70; case 34u: goto L_001bbf40; case 35u: goto L_001bbfa0; case 36u: goto L_001bc09c; case 37u: goto L_001bc0c8; case 38u: goto L_001bc21c; case 39u: goto L_001bc27c; case 40u: goto L_001bc30c; case 41u: goto L_001bc3a4; case 42u: goto L_001bc50c; case 43u: goto L_001bc58c; case 44u: goto L_001bc788; case 45u: goto L_001bc810; case 46u: goto L_001bc904; case 47u: goto L_001bc9ac; case 48u: goto L_001bca5c; case 49u: goto L_001bca88; case 50u: goto L_001bcb40; case 51u: goto L_001bcbe8; case 52u: goto L_001bcc98; case 53u: goto L_001bcd1c; case 54u: goto L_001bcd48; case 55u: goto L_001bcdfc; case 56u: goto L_001bce3c; case 57u: goto L_001bcf58; case 58u: goto L_001bd228; case 59u: goto L_001bd270; case 60u: goto L_001bd2b4; case 61u: goto L_001bd304; case 62u: goto L_001bff04; case 63u: goto L_001bd414; case 64u: goto L_001bd494; case 65u: goto L_001bd590; case 66u: goto L_001bd7ec; case 67u: goto L_001bdd20; case 68u: goto L_001bdd94; case 69u: goto L_001bde64; case 70u: goto L_001bdec4; case 71u: goto L_001bdeec; case 72u: goto L_001be020; case 73u: goto L_001be2f4; case 74u: goto L_001be394; case 75u: goto L_001be440; case 76u: goto L_001be4e0; case 77u: goto L_001be570; case 78u: goto L_001be778; case 79u: goto L_001be7dc; case 80u: goto L_001be918; case 81u: goto L_001be978; case 82u: goto L_001bea04; case 83u: goto L_001bf0d8; case 84u: goto L_001bf194; case 85u: goto L_001bf25c; case 86u: goto L_001bf264; case 87u: goto L_001bf300; case 88u: goto L_001bf354; case 89u: goto L_001bf38c; case 90u: goto L_001bf3ac; case 91u: goto L_001bf3c0; case 92u: goto L_001bf3e0; case 93u: goto L_001bf3f4; case 94u: goto L_001bf414; case 95u: goto L_001bf434; case 96u: goto L_001bf454; case 97u: goto L_001bf474; case 98u: goto L_001bf494; case 99u: goto L_001bf4b4; case 100u: goto L_001bf4d4; case 101u: goto L_001bf500; case 102u: goto L_001bf524; case 103u: goto L_001bf698; case 104u: goto L_001bf89c; case 105u: goto L_001bf930; case 106u: goto L_001bf9c4; case 107u: goto L_001bfa58; case 108u: goto L_001bfb5c; case 109u: goto L_001bfbbc; case 110u: goto L_001bfc28; case 111u: goto L_001bfc50; case 112u: goto L_001bfdec; case 113u: goto L_001bff10; default: break; } }
    goto L_001bff04;
L_001b8068:;
    r7 = 0x49f91cu;
    r8 = 0x1u;
    r9 = 0x0u;
    _cfg_wr8((r7 + 0x24u), r8);
    _cfg_wr8((r7 + 0x25u), r8);
    _cfg_wr8((r7 + 0x284u), r9);
    r0 = __h18_call_0019db70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002819f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e38a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a9408(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_0018aba8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xbau), r9);
    _cfg_wr8((r4 + 0x44u), r9);
    r0 = 0x18u;
    _cfg_wr8((r4 + 0x45u), r9);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b80e4; }
    r2 = 0x1u;
    r0 = 0x52au;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_001b80e4:;
    r0 = 0x49f91cu;
    _cfg_wr32((r7 + 0x14u), r8);
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8374; }
    r6 = 0x0u;
    r10 = r6;
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b812c; case 1u: goto L_001b81b8; case 2u: goto L_001b81e8; case 3u: goto L_001b812c; case 4u: goto L_001b8200; case 5u: goto L_001b81c8; case 6u: goto L_001b820c; default: break; } }
    goto L_001b8220;
L_001b812c:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b814c; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x40u), r8); }
L_001b814c:;
    r0 = _cfg_rd16((r5 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8178; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8198; }
    r2 = 0x1u;
    r0 = _cfg_rd16s((r5 + 0x22u));
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_001b8178:;
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r10 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_001fb2fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x45u), r8); }
    goto L_001b8220;
L_001b8198:;
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8178;
L_001b81b8:;
    /* nop/hint */
    r0 = __h18_call_0027db38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x48u), r8); }
L_001b81c8:;
    r0 = 0x1u;
    r0 = __h18_call_00285f14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r6 = 0x1u;
    _cfg_wr32((r7 + 0x280u), r9);
    goto L_001b8220;
L_001b81e8:;
    r6 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8220;
L_001b8200:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x40u), r0);
    goto L_001b8220;
L_001b820c:;
    r0 = 0x2u;
    r0 = __h18_call_00285f14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
L_001b8220:;
    _cfg_wr16((r5 + 0x22u), r9);
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    if (!Z) { goto L_001b823c; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8260; }
L_001b823c:;
    _cfg_wr8((r7 + 0x145u), r9);
    _cfg_wr8((r7 + 0xacu), r9);
    _cfg_wr8((r7 + 0x11cu), r8);
    _cfg_wr8((r7 + 0x11du), r8);
    r0 = __h18_call_0027de00(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0xfeu), r9);
L_001b8260:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b82d4; }
    r0 = _cfg_rd32((r7 + 0x31cu));
    r2 = (r7) + (0x328u);
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r7 + 0x320u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r7 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x304u));
    _cfg_wr32((r7 + 0x8u), r0);
    r0 = 0x447e88u;
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r7 + 0x324u));
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x34u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = (r0) + (0x1cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = (r0) + (0x28u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r7 + 0x330u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = 0x4474f4u;
    r0 = _cfg_rd32((r7 + 0x334u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    goto L_001b8348;
L_001b82d4:;
    r0 = _cfg_rd32((r7 + 0x2fcu));
    r1 = (r7) + (0x30cu);
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r7 + 0x300u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r7 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x304u));
    _cfg_wr32((r7 + 0x8u), r0);
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r7 + 0x308u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x38u);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x1cu), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (r0) + (0x20u);
    _cfg_wr32((r0 + 0x28u), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (r0) + (0x2cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((r7 + 0x314u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = 0x4474f4u;
    r0 = _cfg_rd32((r7 + 0x318u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
L_001b8348:;
    r0 = 0x49fa1cu;
    _cfg_wr8((r7 + 0x2f8u), r9);
    _cfg_wr8((r4 + 0x3du), r8);
    r1 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b836c; }
    r0 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0027db00(r0, r1, r2, r3); }
L_001b836c:;
    r0 = 0x2u;
    goto L_001b85dc;
L_001b8374:;
    r0 = 0x49fd14u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (Z) { goto L_001b8460; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b85c0; }
L_001b838c:;
    _cfg_wr32((r7 + 0x280u), r9);
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r7, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r7 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r7 + 0x8u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b84ec; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b844c; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = 0x447e88u;
    s[0] = r2;
    r1 = _cfg_rd32(r1);
    r5 = (r1) + (0x34u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x1cu), s[0]);
    r2 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x20u), s[0]);
    r2 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x24u), s[0]);
    r12 = s[0];
    { u32 _a = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r5 = (r1) + (0x28u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x4cu), s[0]);
    _cfg_wr32((r1 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
L_001b844c:;
    r5 = 0x49fa1cu;
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8550; }
    goto L_001b8544;
L_001b8460:;
    r2 = _cfg_rd8((r7 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b838c; }
    _cfg_wr32((r7 + 0x280u), r9);
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r7, r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x49fa1cu;
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r7 + 0x4u), r2);
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b84b0; }
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b84b0; }
    r0 = __h18_call_0027db00(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x24u), r0);
L_001b84b0:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b85e0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b85e0; }
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    r0 = _cfg_rd8((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    goto L_001b85b8;
L_001b84ec:;
    r1 = 0x447e88u;
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = _cfg_rd32(r1);
    r5 = (r1) + (0x34u);
    _cfg_wr32((r1 + 0x1cu), r2);
    r2 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r1 + 0x20u), r2);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r1 + 0x24u), r2);
    r2 = (r1) + (0x1cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r5 = (r1) + (0x28u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r1 + 0x4cu), r2);
    _cfg_wr32((r1 + 0x50u), r2);
    r1 = 0x4474f4u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    goto L_001b844c;
L_001b8544:;
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0027db00(r0, r1, r2, r3); }
L_001b8550:;
    r1 = _cfg_rd8((r4 + 0x48u));
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x24u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b85e0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b85e0; }
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    r0 = _cfg_rd8((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b85e0; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_001e266c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b85e0; }
    { u32 _a = r7; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d884(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b85e0; }
L_001b85b8:;
    _cfg_wr8((r4 + 0x44u), r8);
    goto L_001b85e0;
L_001b85c0:;
    r0 = 0x4474f4u;
    _cfg_wr32((r7 + 0x280u), r9);
    s[0] = 0xc2b40000u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x18u), s[0]);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
L_001b85dc:;
    _cfg_wr32((r4 + 0x24u), r0);
L_001b85e0:;
    /* nop/hint */
    r0 = __h18_call_0027d830(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b85f4:;
    /* nop/hint */
    r0 = __h18_call_0027db00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8fc8;
L_001b8608:;
    r7 = 0x49f91cu;
    r0 = _cfg_rd8((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8624; }
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_001b8660; }
L_001b8624:;
    r0 = _cfg_rd32((r7 + 0x3dcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8660; }
    r0 = 0x447e28u;
    r6 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8660; }
    r0 = _cfg_rd8((r6 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8660; }
    r1 = 0x30000u;
    r0 = 0x100u;
    r0 = __h18_call_0010bb08(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x3cu), r0);
L_001b8660:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0021bb08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f364c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_001b8718; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x792u), r0);
    _cfg_wr8((r7 + 0x26u), r0);
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002854ec(r0, r1, r2, r3);
L_001b869c:;
    r0 = r4;
    r0 = __h18_call_001fde18(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    /* nop/hint */
    r0 = __h18_call_0027d77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r7 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r7 + 0x10u), r0);
    r0 = _cfg_rd8((r7 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b87e0; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b8748; case 1u: goto L_001b8754; case 2u: goto L_001b8760; case 3u: goto L_001b876c; case 4u: goto L_001b8778; case 5u: goto L_001b8784; case 6u: goto L_001b8790; case 7u: goto L_001b8798; case 8u: goto L_001b87a4; case 9u: goto L_001b87ac; case 10u: goto L_001b87b8; case 11u: goto L_001b87c4; default: break; } }
    goto L_001b87d4;
L_001b8718:;
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x26u), r5);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r7 + 0x4u), r5);
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr32((r4 + 0x30u), r0); }
    if (!Z) { _cfg_wr32((r7 + 0x4u), r0); }
    if (Z) { _cfg_wr32((r4 + 0x30u), r5); }
    if (Z) { _cfg_wr32((r7 + 0x4u), r5); }
    goto L_001b869c;
L_001b8748:;
    r0 = 0x18u;
    r1 = 0x1u;
    goto L_001b87cc;
L_001b8754:;
    r0 = 0xau;
    r1 = 0xbu;
    goto L_001b87cc;
L_001b8760:;
    r0 = 0x4u;
    r1 = 0x6u;
    goto L_001b87cc;
L_001b876c:;
    r0 = 0x1u;
    r1 = 0xfu;
    goto L_001b87cc;
L_001b8778:;
    r0 = 0x4u;
    r1 = 0x7u;
    goto L_001b87cc;
L_001b8784:;
    r0 = 0x13u;
    r1 = 0xeu;
    goto L_001b87cc;
L_001b8790:;
    r0 = 0x1bu;
    goto L_001b879c;
L_001b8798:;
    r0 = 0x1cu;
L_001b879c:;
    r1 = 0x3u;
    goto L_001b87cc;
L_001b87a4:;
    r0 = 0x20u;
    goto L_001b87b0;
L_001b87ac:;
    r0 = 0x21u;
L_001b87b0:;
    r1 = 0x4u;
    goto L_001b87cc;
L_001b87b8:;
    r0 = 0x22u;
    r1 = 0x3u;
    goto L_001b87cc;
L_001b87c4:;
    r0 = 0x11u;
    r1 = 0x5u;
L_001b87cc:;
    { u32 _a = (r7 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001b87e0;
L_001b87d4:;
    r0 = 0x18u;
    r1 = 0x1u;
    { u32 _a = (r7 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_001b87e0:;
    r2 = 0x1u;
    { u32 _a = (r7 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_003422b0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0xcu));
    r0 = 0x1u;
    r0 = __h18_call_00291cac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0xcu));
    /* nop/hint */
    r0 = __h18_call_0021e8b0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r7 + 0x8u));
    s[0] = 0x0u;
    { u32 _a = (r7 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = _cfg_rd32((r7 + 0x8u));
    r3 = r5;
    r2 = r5;
    r0 = (r0) & (0xffu);
    r1 = r5;
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_001b8874; }
    r0 = 0x81001401u;
    r0 = __h18_call_0027d67c(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x1u;
    r0 = 0x43u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
L_001b8874:;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { goto L_001b88a4; }
    r0 = 0x81801401u;
    r0 = __h18_call_0027d67c(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x1u;
    r0 = 0x59u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
L_001b88a4:;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00289ae8(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r7 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8fc8; }
    r0 = _cfg_rd32((r7 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0027d35c(r0, r1, r2, r3); }
    r0 = 0x5u;
    /* nop/hint */
    goto L_001bf2f8;
L_001b8900:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001d2e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8914:;
    /* nop/hint */
    r0 = __h18_call_00207ffc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0027d35c(r0, r1, r2, r3); }
L_001b8944:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x364u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8968; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d334(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
L_001b8968:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8974:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001e3874(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8988:;
    /* nop/hint */
    r0 = __h18_call_0021e3c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b89a8:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0020ced4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b89bc:;
    /* nop/hint */
    r0 = __h18_call_0027d010(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b89dc:;
    /* nop/hint */
    r0 = __h18_call_0027cedc(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0027ceb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b89fc:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8a1c:;
    /* nop/hint */
    r0 = __h18_call_001a8e6c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0020cf00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8a3c:;
    /* nop/hint */
    r0 = __h18_call_002d3a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8a5c:;
    /* nop/hint */
    r0 = __h18_call_001e3190(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_002d3ddc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8a7c:;
    /* nop/hint */
    r0 = __h18_call_002f3fc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8a9c:;
    r1 = 0x49f91cu;
    r0 = _cfg_rd32((r1 + 0x288u));
    _cfg_wr32((r4 + 0x4cu), r0);
    r1 = _cfg_rd32((r1 + 0x28cu));
    _cfg_wr32((r4 + 0x50u), r1);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = (0x1b8accu) + (0x39cu);
    r0 = (sp) + (0x20u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x58u), r0);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = (0x1b8af0u) + (0x38cu);
    r0 = (sp) + (0x20u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r0);
    r2 = _cfg_rd32((r4 + 0x58u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8b30:;
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8b50; }
    r0 = __h18_call_00220f20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001aba94(r0, r1, r2, r3);
L_001b8b50:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_001a8924(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x364u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x13u; }
    if (!Z) { goto L_001bf2f8; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0020ce84(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001b8b7c:;
    /* nop/hint */
    r0 = __h18_call_002dfab4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_001b41e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8fc8;
L_001b8ba0:;
    /* nop/hint */
    r0 = __h18_call_001b481c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021b9f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00208c28(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8cec; }
    r0 = _cfg_rd8((r4 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x34u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001b8ca8; }
    r0 = _cfg_rd8((r5 + 0x27u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8ca0; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r2 = 0x49fd14u;
    r3 = _cfg_rd32((r4 + 0x2cu));
    r1 = r0;
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = r3;
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8ca8; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = r0;
    r0 = 0x447e88u;
    s[0] = r2;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r6 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r2 = _cfg_rd16s((r1 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r2 = _cfg_rd16s((r1 + 0x8u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r12 = s[0];
    { u32 _a = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r6 = (r0) + (0x28u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = _cfg_rd16s((r1 + 0xau));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
    goto L_001b8ca8;
L_001b8ca0:;
    /* nop/hint */
    r0 = __h18_call_00223644(r0, r1, r2, r3);
L_001b8ca8:;
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x21u), r1);
    _cfg_wr32((r5 + 0x34cu), r0);
    _cfg_wr8((r5 + 0x27u), r0);
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8dec; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0027b8cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8dec;
L_001b8cec:;
    r0 = _cfg_rd32((r5 + 0x360u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b8f28; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001b8d38; }
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b8d80; }
    r0 = 0xc6u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8d38; }
    r0 = 0x108u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8d50; }
L_001b8d38:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x30u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_001b8d80; }
    goto L_001b8d6c;
L_001b8d50:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8d90;
L_001b8d6c:;
    r0 = 0x719u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8f18; }
L_001b8d80:;
    r3 = 0x0u;
    r2 = r3;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001b8d8c:;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
L_001b8d90:;
    /* nop/hint */
    r0 = __h18_call_0027b4ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027b424(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027b100(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027af3c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_00277f9c(r0, r1, r2, r3);
    r0 = 0x1u;
L_001b8dcc:;
    _cfg_wr8((r5 + 0x21u), r0);
    { u32 _a = (r4 + 0x2cu); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00297c9c(r0, r1, r2, r3);
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0027b8cc(r0, r1, r2, r3);
    r0 = __h18_call_00277e4c(r0, r1, r2, r3);
    r0 = __h18_call_00284aa8(r0, r1, r2, r3);
L_001b8dec:;
    r0 = _cfg_rd8((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x44u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (!Z) { r0 = __h18_call_00277dcc(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021bd04(r0, r1, r2, r3);
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_002d27f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00208a28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b8e60; }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
L_001b8e60:;
    /* nop/hint */
    goto L_001b8e94;
L_001b8e94:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002f49a4(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = 0x1u;
    r0 = __h18_call_00276bd8(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r5 + 0x8u));
    r3 = _cfg_rd32(r0);
    { u32 _a = (r5 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8edc; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_0030f904(r0, r1, r2, r3); }
L_001b8edc:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_00276bc0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x25u), r0);
    r0 = 0x18u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8f50; }
    r0 = 0x1au;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b8f3c; }
    goto L_001b8f50;
L_001b8f18:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    goto L_001b8d8c;
L_001b8f28:;
    /* nop/hint */
    r0 = __h18_call_00220f20(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    goto L_001b8dcc;
L_001b8f3c:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { _cfg_wr8((r4 + 0x46u), r0); }
L_001b8f50:;
    r0 = _cfg_rd32((r5 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8fc8; }
    r0 = 0x49fa1cu;
    r1 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8fc8; }
    r0 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b8fc8; }
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8fc8; }
    r0 = _cfg_rd8((r4 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b8fc8; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d884(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b8fc8; }
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b8fc8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001b8fc8:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    goto L_001bf2f8;
L_001b8fd4:;
    /* nop/hint */
    r0 = __h18_call_001fb224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_0020d9ac(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0019dce0(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_001fa408(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020d54c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r6 = 0x1u;
    r0 = r6;
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_001b41ac(r0, r1, r2, r3);
    r9 = 0x447e88u;
    r0 = _cfg_rd32(r9);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0xa4u), r6);
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r8 = (r5) + (0x100u);
    r0 = _cfg_rd8((r8 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b9110; }
    r0 = _cfg_rd8((r8 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9110; }
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b9110; }
    r0 = _cfg_rd8((r4 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b9110; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d884(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b9110; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b90e0; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001b90e0:;
    r0 = _cfg_rd32((r5 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b911c; }
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b9110; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001b9110:;
    r0 = _cfg_rd32((r5 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0027d35c(r0, r1, r2, r3); }
L_001b911c:;
    r7 = 0x0u;
    _cfg_wr32((r5 + 0x280u), r7);
    _cfg_wr8((r5 + 0x11cu), r6);
    _cfg_wr8((r5 + 0x24u), r7);
    _cfg_wr8((r5 + 0x18u), r7);
    _cfg_wr8((r5 + 0x20u), r7);
    _cfg_wr8((r5 + 0x229u), r6);
    r0 = 0x15u;
    _cfg_wr8((r5 + 0x22au), r6);
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd8((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x44u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { _cfg_wr8((r4 + 0x44u), r7); }
    if (!Z) { r0 = __h18_call_00276b74(r0, r1, r2, r3); }
    _cfg_wr8((r5 + 0x34u), r7);
    r0 = _cfg_rd8((r5 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b91a4; }
    _cfg_wr8((r5 + 0xfeu), r7);
    r1 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = 0x36u;
    _cfg_wr8((r5 + 0x20u), r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (r5) + (0x104u);
    r0 = _cfg_rd16s(r8);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b91a4:;
    r0 = _cfg_rd8((r4 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b91e4; }
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = 0xeu;
    _cfg_wr8((r5 + 0x20u), r6);
    r2 = (r4) + (0x24u);
    _cfg_wr32((r4 + 0x64u), r0);
    r1 = 0x36u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (0x1b91d4u) + (0x308u);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b91e4:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9240; }
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = 0x4bu;
    _cfg_wr8((r5 + 0x20u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b9228; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001b9228:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    goto L_001bd20c;
L_001b9240:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b9288; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b9288; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_001e266c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b92a0; }
    _cfg_wr8((r5 + 0xfeu), r7);
    _cfg_wr8((r5 + 0x18u), r6);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x20u), r6);
    r0 = 0x41u;
    _cfg_wr8((r5 + 0x24cu), r7);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001bff04;
L_001b9288:;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = 0x49u;
    _cfg_wr8((r5 + 0x20u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001bff04;
L_001b92a0:;
    r0 = _cfg_rd8((r8 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b92e4; }
    _cfg_wr8((r5 + 0x145u), r7);
    r1 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = 0x36u;
    _cfg_wr8((r5 + 0x20u), r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (r5) + (0x14cu);
    r0 = _cfg_rd32((r5 + 0x148u));
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b92e4:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d884(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b9340; }
    r2 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r6);
    r1 = 0x36u;
    _cfg_wr8((r5 + 0x20u), r6);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = _cfg_rd16s((r0 + 0x6u));
    _cfg_wr32((r4 + 0x64u), r1);
    r1 = (r0) + (0x8u);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r8 = (r5) + (0x94u);
    r1 = (r0) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((r5 + 0x90u), r0);
    goto L_001bff04;
L_001b9340:;
    /* nop/hint */
    r0 = __h18_call_00276840(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { _cfg_wr32((r5 + 0x1cu), r0); }
    if (Z) { goto L_001bff04; }
    _cfg_wr8((r5 + 0x18u), r6);
    _cfg_wr8((r5 + 0x20u), r6);
    _cfg_wr32((r5 + 0x54u), r7);
    _cfg_wr8((r5 + 0x24fu), r6);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1b9374u) + (0x170u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r4 = (r4) + (0x24u);
    r1 = 0x34u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001bff04;
L_001b9388:;
    r8 = 0x49f91cu;
    r0 = _cfg_rd32((r8 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r8 + 0x1cu), r0); }
    r0 = __h18_call_001a8ffc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b93f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b9410; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001b93d4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001b9430; }
    r6 = 0x49fa1cu;
    r0 = _cfg_rd16((r6 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b949c; }
L_001b93d4:;
    r2 = 0x47u;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    goto L_001bff04;
L_001b93f4:;
    r2 = 0x43u;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    goto L_001ba850;
L_001b9410:;
    r2 = 0x45u;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    goto L_001bff04;
L_001b9430:;
    r4 = (r4) + (0x24u);
    r1 = 0x31u;
    r2 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = 0x447e88u;
    r1 = r2;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r8 + 0x90u), r0);
    r0 = _cfg_rd32((r8 + 0xb0u));
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0xa0u);
    /* nop/hint */
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0xa0u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r2 = 0x16u;
    r1 = (0x1b948cu) + (0x6cu);
    r0 = (r8) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b949c:;
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0xc1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9514; }
    r1 = 0x0u;
    r0 = (r0) + (0xa8u);
    _cfg_wr8((r0 + 0x19u), r1);
    r4 = (r4) + (0x24u);
    r1 = 0x1eu;
    r2 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    goto L_001b957c;
L_001b9514:;
    r0 = _cfg_rd16((r6 + 0x7au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9550; }
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    r1 = 0x1du;
    _cfg_wr16((r6 + 0x7au), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b9550:;
    r0 = _cfg_rd16((r6 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9584; }
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    r0 = 0x1cu;
    _cfg_wr16((r6 + 0x78u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r1);
    _cfg_wr8((r8 + 0x20u), r1);
L_001b957c:;
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    goto L_001bff04;
L_001b9584:;
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00276718(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b95c8; }
    r4 = (r4) + (0x24u);
    r1 = 0x20u;
    r2 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b95c8:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_001b95f4; }
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r8 + 0x8u));
    r3 = _cfg_rd32(r0);
    { u32 _a = (r8 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
L_001b95f4:;
    r0 = _cfg_rd8((r4 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9610; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x38cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b962c; }
L_001b9610:;
    r7 = 0x49fc1cu;
    r0 = _cfg_rd8((r7 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r7 + 0x8cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001b9670; }
    goto L_001b9650;
L_001b962c:;
    r2 = 0x0u;
    _cfg_wr8((r4 + 0xb8u), r2);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x24u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001b9650:;
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x28u);
    s[3] = _cfg_rd32((r0 + 0x4cu));
    r0 = (r0) + (0x34u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00280f3c(r0, r1, r2, r3);
L_001b9670:;
    r0 = _cfg_rd8((r7 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r7 + 0xccu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r8 + 0x370u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x27u, N, Z, C, V);
    if (Z) { goto L_001b9800; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001b9878; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2cu, N, Z, C, V); }
    if (Z) { goto L_001b9950; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001b9a9c; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_001b9b18; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001b9bc8; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_001b9c2c; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_001b9ccc; }
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (Z) { goto L_001b9d90; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { goto L_001b9df4; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r7 = r8;
    if (Z) { goto L_001b9f48; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001b9fc4; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001ba044; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001ba090; }
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (Z) { goto L_001ba104; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001ba154; }
    (void)_cfg_sub_f(r0, 0x3bu, N, Z, C, V);
    if (Z) { goto L_001ba1d8; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001ba26c; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_001ba2ec; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { goto L_001ba348; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V); }
    if (Z) { goto L_001ba39c; }
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (Z) { goto L_001ba4cc; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_001ba608; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V); }
    if (Z) { goto L_001ba64c; }
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (Z) { goto L_001ba6d8; }
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_001ba720; }
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_001ba758; }
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (Z) { goto L_001ba7a0; }
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (Z) { goto L_001ba914; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z) { goto L_001ba9fc; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { goto L_001baa44; }
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { goto L_001baab8; }
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (Z) { goto L_001bab1c; }
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (Z) { goto L_001bab90; }
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_001bac00; }
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_001bacc0; }
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_001bad70; }
    (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V);
    if (Z) { goto L_001badbc; }
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (Z) { goto L_001bade0; }
    (void)_cfg_sub_f(r0, 0x29u, N, Z, C, V);
    if (Z) { goto L_001bae78; }
    (void)_cfg_sub_f(r0, 0x3au, N, Z, C, V);
    if (Z) { goto L_001baf90; }
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (Z) { goto L_001bafc8; }
    goto L_001bb0d4;
L_001b9800:;
    r1 = _cfg_rd8((r8 + 0xfdu));
    r0 = _cfg_rd8((r8 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r8 + 0xfbu));
    r2 = _cfg_rd8((r8 + 0xfau));
    r1 = _cfg_rd8((r8 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9850; }
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r8 + 0x7cu));
    r3 = 0x0u;
    r0 = (r0) & (0xffu);
    r1 = (r1) & (0xffu);
    r2 = r3;
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
L_001b9850:;
    r2 = _cfg_rd32((r8 + 0x74u));
    _cfg_wr32((r8 + 0x8u), r2);
    { u32 _a = (r8 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002766f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0xcu));
    /* nop/hint */
    r0 = __h18_call_00276bc0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001b9878:;
    r6 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r6);
    r0 = 0x25u;
    _cfg_wr8((r8 + 0x20u), r6);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0xb9u), r6);
    r1 = _cfg_rd8((r8 + 0xfdu));
    r0 = _cfg_rd8((r8 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r8 + 0xfbu));
    r2 = _cfg_rd8((r8 + 0xfau));
    r1 = _cfg_rd8((r8 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x74u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_001bff04; }
    s[0] = _cfg_rd32((r8 + 0x90u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x2cu), r0);
    r0 = _cfg_rd32(r8);
    _cfg_wr16((r5 + 0x2eu), r0);
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr16((r5 + 0x30u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r5 + 0xddcu), r0);
    s[0] = _cfg_rd32((r8 + 0x94u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x32u), r0);
    s[0] = _cfg_rd32((r8 + 0x98u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x34u), r0);
    s[0] = _cfg_rd32((r8 + 0x9cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x36u), r0);
    s[0] = _cfg_rd32((r8 + 0xa0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x38u), r0);
    r0 = _cfg_rd32((r8 + 0xa4u));
    _cfg_wr16((r5 + 0x28u), r0);
    r0 = _cfg_rd32((r8 + 0xa8u));
    _cfg_wr16((r5 + 0x2au), r0);
    goto L_001bff04;
L_001b9950:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = _cfg_rd32((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r8 + 0x74u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V); }
    if (Z) { goto L_001b99e4; }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd8((r8 + 0xfdu));
    r0 = _cfg_rd8((r8 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r8 + 0xfbu));
    r2 = _cfg_rd8((r8 + 0xfau));
    r1 = _cfg_rd8((r8 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b99e4:;
    s[0] = _cfg_rd32((r8 + 0x90u));
    r6 = 0x0u;
    r0 = 0x1u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x2cu), r1);
    r1 = _cfg_rd32(r8);
    _cfg_wr16((r5 + 0x2eu), r1);
    r1 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr16((r5 + 0x30u), r1);
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r5 + 0xddcu), r1);
    s[0] = _cfg_rd32((r8 + 0x94u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x32u), r1);
    s[0] = _cfg_rd32((r8 + 0x98u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x34u), r1);
    s[0] = _cfg_rd32((r8 + 0x9cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x36u), r1);
    s[0] = _cfg_rd32((r8 + 0xa0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x38u), r1);
    _cfg_wr16((r5 + 0x28u), r6);
    _cfg_wr16((r5 + 0x2au), r6);
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    _cfg_wr32((r8 + 0x54u), r6);
    _cfg_wr8((r8 + 0x250u), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1b9a78u) + (0x2f8u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r0 = 0x447e88u;
    r1 = _cfg_rd32((r8 + 0x90u));
    r4 = (r4) + (0x24u);
    r2 = _cfg_rd32(r0);
    r0 = 0x34u;
    _cfg_wr32((r2 + 0x50u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001b9a9c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x3fu;
    r2 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd8((r8 + 0xfdu));
    r0 = _cfg_rd8((r8 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r8 + 0xfbu));
    r2 = _cfg_rd8((r8 + 0xfau));
    r1 = _cfg_rd8((r8 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b9b18:;
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x0u;
    r0 = (r8) + (0x74u);
    _cfg_wr32((r8 + 0x4cu), r5);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b9ba4; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_001b9b9c; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r8 + 0x4cu), r5); }
    if (Z) { goto L_001b9ba4; }
L_001b9b9c:;
    r0 = 0x1u;
    _cfg_wr32((r8 + 0x4cu), r0);
L_001b9ba4:;
    r0 = 0xbu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x42u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001b9bc8:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = (r4) + (0x24u);
    r1 = 0x36u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r8) + (0x5cu);
    r0 = _cfg_rd32((r8 + 0x54u));
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b9c2c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r5);
    _cfg_wr8((r8 + 0x20u), r5);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r8 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001b9c8c; }
    r1 = (r0) - (0x19u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (C && !Z) { r0 = (r0) - (0x1fu); }
    if (C && !Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (C && !Z) { r0 = 0x63u; }
    if (C && !Z) { _cfg_wr32((r8 + 0xb4u), r0); }
L_001b9c8c:;
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r8 + 0x74u));
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr8((r4 + 0xfu), r5);
    r1 = _cfg_rd8((r8 + 0xfdu));
    r0 = _cfg_rd8((r8 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r8 + 0xfbu));
    r2 = _cfg_rd8((r8 + 0xfau));
    r1 = _cfg_rd8((r8 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    goto L_001ba394;
L_001b9ccc:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x22u;
    r2 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r8 + 0x3cu));
    r0 = __h18_call_002765b8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b9d38; }
    r1 = 0x1u;
    r0 = __h18_call_00316f2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276580(r0, r1, r2, r3);
L_001b9d38:;
    r1 = 0x447e88u;
    r0 = _cfg_rd32((r8 + 0x90u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x50u), r0);
    r1 = 0x4474f4u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = 0x1cu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b9d90:;
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0xfu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x42u;
    r2 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001b9df4:;
    r7 = 0x4474f4u;
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b9e14; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b9ebc; }
    goto L_001bb0d4;
L_001b9e14:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001b9e5c; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b9e5c; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x22u;
    r2 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001b9e5c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001b9e88; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b9e9c; }
L_001b9e88:;
    /* nop/hint */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
L_001b9e9c:;
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32((r0 + 0xacu), r2);
    _cfg_wr8((r0 + 0xa4u), r1);
    goto L_001bff04;
L_001b9ebc:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x13u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r3 = 0x447e88u;
    r0 = 0x1u;
    r2 = (r8) + (0x88u);
    _cfg_wr32((r1 + 0xacu), r0);
    _cfg_wr8((r1 + 0xa4u), r0);
    r0 = _cfg_rd32(r3);
    r12 = _cfg_rd32((r8 + 0x84u));
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r2 = (r0) + (0x38u);
    _cfg_wr32((r0 + 0x34u), r12);
    _cfg_wr32((r0 + 0x1cu), r12);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = (r0) + (0x20u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r0) + (0x2cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = _cfg_rd32((r8 + 0x90u));
    _cfg_wr32((r1 + 0x18u), r2);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr32((r0 + 0x50u), r2);
    goto L_001bff04;
L_001b9f48:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3au;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r7 + 0x74u));
    _cfg_wr32((r4 + 0x38u), r0);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001b9fc4:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    r0 = 0x26u;
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x11u), r5);
    r0 = _cfg_rd32((r7 + 0x74u));
    _cfg_wr32((r4 + 0x38u), r0);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba044:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = 0x25u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba090:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba104:;
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    r0 = 0x25u;
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0xb9u), r5);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba154:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bae38; }
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x12u), r5);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba1d8:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ba230; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ba230; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    goto L_001bae38;
L_001ba230:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    _cfg_wr8((r7 + 0x24eu), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1ba24cu) + (0x308u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r3 = 0x447e88u;
    _cfg_wr32((r4 + 0xb4u), r0);
    r2 = _cfg_rd32((r7 + 0x90u));
    r0 = 0x34u;
    r3 = _cfg_rd32(r3);
    r1 = 0x0u;
    _cfg_wr32((r3 + 0x50u), r2);
    goto L_001be9fc;
L_001ba26c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    r0 = 0x26u;
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x13u), r5);
    r0 = _cfg_rd32((r7 + 0x74u));
    _cfg_wr32((r4 + 0x38u), r0);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba2ec:;
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ba620; }
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x12u), r5);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba348:;
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ba620; }
    r0 = 0x25u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x14u), r5);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
L_001ba394:;
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    goto L_001bff04;
L_001ba39c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = _cfg_rd16s((r7 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ba430; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ba400; }
    r3 = (0x1ba3f8u) + (0x16cu);
    r5 = (r7) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001ba400:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ba53c; }
L_001ba40c:;
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = 0x31u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba430:;
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bae38; }
    r0 = _cfg_rd32((r7 + 0x3cu));
    r0 = __h18_call_00328d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ba488; }
L_001ba450:;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    _cfg_wr8((r7 + 0x24eu), r5);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1ba468u) + (0xecu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r3 = 0x447e88u;
    _cfg_wr32((r4 + 0xb4u), r0);
    r2 = _cfg_rd32((r7 + 0x90u));
    r0 = 0x34u;
    r3 = _cfg_rd32(r3);
    r1 = 0x0u;
    _cfg_wr32((r3 + 0x50u), r2);
    goto L_001be9fc;
L_001ba488:;
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x3cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x14u), r5);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba4cc:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r5);
    _cfg_wr8((r7 + 0x20u), r5);
    r0 = _cfg_rd16s((r7 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ba57c; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ba530; }
    r3 = (0x1ba528u) + (0x3cu);
    r5 = (r7) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001ba530:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001ba40c; }
L_001ba53c:;
    r0 = (0x1ba544u) + (0x2cu);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r7 + 0x64u), r0);
    { u32 _a = (r7 + 0x5cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001ba40c;
L_001ba57c:;
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bae38; }
    r0 = _cfg_rd32((r7 + 0x3cu));
    r0 = __h18_call_00328d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001ba450; }
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ba5d0; }
    _cfg_wr32((r4 + 0x64u), r0);
    r1 = (r7) + (0x5cu);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x1cu), r5);
L_001ba5d0:;
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba608:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ba68c; }
L_001ba620:;
    r2 = 0x11u;
    r1 = (0x1ba62cu) + (0x2d0u);
    r0 = (r8) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x31u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba64c:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bae38; }
L_001ba68c:;
    r0 = 0x36u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x54u));
    r1 = (r7) + (0x5cu);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001ba6d8:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x2fu;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001ba720:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r8 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x2fu;
    /* nop/hint */
    goto L_001bb370;
L_001ba758:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x28u;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001ba7a0:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (!Z) { (void)_cfg_sub_f(r6, 0x7u, N, Z, C, V); }
    if (Z) { goto L_001ba81c; }
    (void)_cfg_sub_f(r6, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0xau, N, Z, C, V); }
    if (Z) { goto L_001ba81c; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ba81c; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r2 = 0x11u;
    r1 = (0x1ba80cu) + (0xf0u);
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x31u;
    r1 = 0x0u;
    goto L_001bb0cc;
L_001ba81c:;
    r8 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r8);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    _cfg_wr8((r7 + 0x20u), r8);
    if (Z) { goto L_001ba858; }
    _cfg_wr8((r7 + 0x24eu), r8);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1ba840u) - (0x2ecu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = 0x2au;
    _cfg_wr32((r4 + 0xb4u), r0);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r2);
L_001ba850:;
    _cfg_wr32((r4 + 0x28u), r1);
    goto L_001bff04;
L_001ba858:;
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002763a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = r0;
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002854ec(r0, r1, r2, r3);
    r0 = 0x10000bcu;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x2au));
    /* nop/hint */
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x12u));
    _cfg_wr32((r7 + 0x54u), r1);
    r1 = (r0) + (0x14u);
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = 0x6cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x14u), r8);
    goto L_001bff04;
L_001ba914:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    s[0] = _cfg_rd32((r7 + 0x90u));
    r0 = 0x1u;
    r6 = 0x0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x2cu), r1);
    r1 = _cfg_rd32(r7);
    _cfg_wr16((r5 + 0x2eu), r1);
    r1 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr16((r5 + 0x30u), r1);
    r1 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32((r5 + 0xddcu), r1);
    s[0] = _cfg_rd32((r7 + 0x94u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x32u), r1);
    s[0] = _cfg_rd32((r7 + 0x98u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x34u), r1);
    s[0] = _cfg_rd32((r7 + 0x9cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x36u), r1);
    s[0] = _cfg_rd32((r7 + 0xa0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r5 + 0x38u), r1);
    r1 = _cfg_rd32((r7 + 0xa4u));
    _cfg_wr16((r5 + 0x28u), r1);
    r1 = _cfg_rd32((r7 + 0xa8u));
    _cfg_wr16((r5 + 0x2au), r1);
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    _cfg_wr32((r7 + 0x54u), r6);
    _cfg_wr8((r7 + 0x24du), r0);
    r1 = 0x1b9d70u;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = 0x447e88u;
    _cfg_wr32((r4 + 0xb4u), r0);
    r0 = _cfg_rd32((r7 + 0x90u));
    r4 = (r4) + (0x24u);
    r2 = _cfg_rd32(r1);
    r1 = 0x34u;
    _cfg_wr32((r2 + 0x50u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001ba9fc:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x2fu;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bb3f0;
L_001baa44:;
    r9 = 0x4474f4u;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001baa80; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001baa80; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001baa90; }
L_001baa80:;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
L_001baa90:;
    r0 = 0x7u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x42u;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001baab8:;
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x9u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x42u;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bab1c:;
    r9 = 0x4474f4u;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bab58; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bab58; }
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bab68; }
L_001bab58:;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
L_001bab68:;
    r0 = 0x13u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x42u;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bab90:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x4fu;
    r2 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bac00:;
    r9 = 0x4474f4u;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bac3c; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bac3c; }
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bac4c; }
L_001bac3c:;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
L_001bac4c:;
    r5 = 0x0u;
    r0 = (r7) + (0x74u);
    _cfg_wr32((r7 + 0x4cu), r5);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bac9c; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_001bac94; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r7 + 0x4cu), r5); }
    if (Z) { goto L_001bac9c; }
L_001bac94:;
    r0 = 0x1u;
    _cfg_wr32((r7 + 0x4cu), r0);
L_001bac9c:;
    r0 = 0x15u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x42u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bacc0:;
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r5 = 0x0u;
    r0 = (r7) + (0x74u);
    _cfg_wr32((r7 + 0x4cu), r5);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bad4c; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_001bad44; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r7 + 0x4cu), r5); }
    if (Z) { goto L_001bad4c; }
L_001bad44:;
    r0 = 0x1u;
    _cfg_wr32((r7 + 0x4cu), r0);
L_001bad4c:;
    r0 = 0xdu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r0);
    r1 = 0x42u;
    _cfg_wr8((r7 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bad70:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x50u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ba5d0;
L_001badbc:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x51u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ba5d0;
L_001bade0:;
    r9 = 0x4474f4u;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bae1c; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bae1c; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bae2c; }
L_001bae1c:;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
L_001bae2c:;
    r0 = _cfg_rd8((r7 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bae58; }
L_001bae38:;
    r1 = 0x1ba8fcu;
    r2 = 0x11u;
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x31u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001bb3f0;
L_001bae58:;
    r0 = 0x11u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r2 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r2);
    r0 = 0x42u;
    r1 = 0x0u;
    _cfg_wr8((r7 + 0x20u), r2);
    goto L_001be9fc;
L_001bae78:;
    r0 = _cfg_rd32((r8 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z) { goto L_001baea0; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { goto L_001baedc; }
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { goto L_001baf18; }
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (!Z) { goto L_001bb0d4; }
    goto L_001baf54;
L_001baea0:;
    /* nop/hint */
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r1 = 0x7d3u;
    s[1] = s[0];
    r3 = r7;
    r0 = 0x0u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001baedc:;
    /* nop/hint */
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r1 = 0xbbbu;
    s[1] = s[0];
    r3 = r7;
    r0 = 0x0u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001baf18:;
    /* nop/hint */
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r1 = 0x61e6cu;
    s[1] = s[0];
    r3 = r7;
    r0 = 0x0u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001baf54:;
    /* nop/hint */
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r1 = 0x61ec8u;
    s[1] = s[0];
    r3 = r7;
    r0 = 0x0u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001baf90:;
    r0 = _cfg_rd32((r7 + 0x78u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_001fc20c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r0 = _cfg_rd32((r7 + 0x74u));
    r0 = __h18_call_001f9020(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x78u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002762e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bb0d4;
L_001bafc8:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb0d4; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0d4; }
    r1 = 0x447e88u;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x18u), r0);
    _cfg_wr8((r7 + 0x20u), r0);
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32((r7 + 0x90u));
    _cfg_wr32((r1 + 0x50u), r0);
    r1 = 0x4474f4u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = 0x1cu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_001bb070; }
    r0 = _cfg_rd32((r7 + 0xa8u));
    r0 = __h18_call_002762d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb0ac; }
    r0 = _cfg_rd32((r7 + 0xa8u));
    r1 = 0x1u;
    r0 = __h18_call_002fb090(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276580(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002761fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdba0;
L_001bb070:;
    r0 = (0x1bb078u) + (0x17cu);
    r5 = (r0) + (0x8u);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x24u);
    r0 = _cfg_rd32((r0 + 0x10u));
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x31u;
    _cfg_wr32((r7 + 0x6cu), r0);
    r0 = (r7) + (0x5cu);
    r7 = (r7) + (0x64u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x0u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bb3f0;
L_001bb0ac:;
    r2 = (0x1bb0b4u) + (0x154u);
    r0 = 0x31u;
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r7 + 0x64u), r2);
    r7 = (r7) + (0x5cu);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
L_001bb0cc:;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001bb3f0;
L_001bb0d4:;
    r0 = 0x447e58u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xe0cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb128; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bb128; }
    r0 = _cfg_rd16((r6 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb128; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb128; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb138; }
L_001bb128:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { goto L_001bb304; }
    goto L_001bb158;
L_001bb138:;
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r8 + 0x18u), r0);
    r1 = 0x2du;
    r2 = 0x0u;
    _cfg_wr8((r8 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bb158:;
    r0 = _cfg_rd32((r8 + 0x370u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bb304; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bb304; }
    r7 = 0x4474f4u;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb304; }
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb218; }
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb218; }
    r1 = _cfg_rd32(r7);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x188u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { _cfg_wr32((r0 + 0x188u), r1); }
    goto L_001bb304;
L_001bb218:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb298; }
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb298; }
    r0 = _cfg_rd32(r7);
    r1 = 0xau;
    _cfg_wr32((r0 + 0xa8u), r1);
    r1 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { _cfg_wr32((r0 + 0xacu), r1); }
    if (Z) { goto L_001bb280; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bb28c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_001bb280; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb2fc; }
    goto L_001bb304;
L_001bb280:;
    r0 = 0xdau;
L_001bb284:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_001bb304;
L_001bb28c:;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xacu), r1);
    goto L_001bb2fc;
L_001bb298:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb304; }
    r0 = 0x6u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb304; }
    r0 = _cfg_rd32(r7);
    r1 = 0xau;
    _cfg_wr32((r0 + 0xa8u), r1);
    r1 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_001bb28c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = (~(0x0u)); }
    if (Z) { _cfg_wr32((r0 + 0xacu), r1); }
    if (!Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0xdbu; }
    if (Z) { goto L_001bb284; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb304; }
L_001bb2fc:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
L_001bb304:;
    r0 = _cfg_rd32((r8 + 0x368u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r8 + 0x370u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r6 + 0x7cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bb378; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r8); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V); }
    if (Z) { goto L_001bb378; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb378; }
    r0 = __h18_call_002c9c1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb378; }
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = 0x1cu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x17u;
L_001bb370:;
    r1 = 0x0u;
    goto L_001be9fc;
L_001bb378:;
    r0 = _cfg_rd8((r4 + 0xbau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb394; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001d33ac(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xbau), r0);
L_001bb394:;
    r0 = _cfg_rd8((r5 + 0xdc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb3f8; }
    r6 = 0x0u;
    r0 = 0x2u;
    _cfg_wr8((r5 + 0xdc8u), r6);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x18u), r0);
    _cfg_wr8((r8 + 0x20u), r0);
    r0 = 0x447e88u;
    r1 = (~(0x0u));
    _cfg_wr32((r8 + 0x38u), r1);
    r2 = 0xeu;
    r0 = _cfg_rd32(r0);
    r1 = (0x1bb3d8u) + (0x3bcu);
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r8 + 0x90u), r0);
    r0 = (r8) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x31u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_001bb3f0:;
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    goto L_001bff04;
L_001bb3f8:;
    /* nop/hint */
    r0 = __h18_call_002d2a94(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd8((r6 + 0x99u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb428; }
    r0 = __h18_call_001d2e4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bb428:;
    r0 = _cfg_rd32((r8 + 0x36cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb4a4; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002760bc(r0, r1, r2, r3);
    r2 = 0x1u;
    _cfg_wr32((r4 + 0xb0u), r5);
    r0 = 0x6eu;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xdu), r2);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x1b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb4b8; }
    r0 = 0x4du;
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((r8 + 0x1b8u));
    r3 = (r8) + (0x94u);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = _cfg_rd32((r8 + 0x1bcu));
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = (r8) + (0x324u);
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
    r0 = _cfg_rd32((r8 + 0x334u));
    _cfg_wr32((r8 + 0x90u), r0);
    goto L_001bff04;
L_001bb4a4:;
    /* nop/hint */
    r0 = __h18_call_00276088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bb4b8:;
    /* nop/hint */
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bb4cc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb520; }
    r5 = 0x447e28u;
    r1 = 0x55555556u;
    r0 = _cfg_rd32((r5 + 0x4u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 2u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x1000241u; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = 0x447e88u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1cu);
    r0 = (r0) + (0x28u);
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
L_001bb520:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_001bb554; }
    r1 = 0x49f91cu;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x22cu), r0);
    r0 = __h18_call_00276034(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275e38(r0, r1, r2, r3);
L_001bb554:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001bb58c; }
    r2 = 0x49f91cu;
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r2 + 0x22u), r1);
    r1 = 0x4474d8u;
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r0);
    r0 = __h18_call_00275ca0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027de14(r0, r1, r2, r3);
L_001bb58c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z || (N != V)) { goto L_001b957c; }
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275b48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275a8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275a38(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xbbu), r0);
    r0 = r1;
    r0 = __h18_call_0028a688(r0, r1, r2, r3);
    r2 = 0x447e88u;
    r4 = (r4) + (0x24u);
    r3 = 0x0u;
    r0 = 0x18u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = 0x96u;
    s[2] = 0x0u;
    r2 = _cfg_rd32(r2);
    r0 = 0x1eu;
    s[6] = s[2];
    s[5] = s[2];
    _cfg_wr32((r2 + 0x54u), r3);
    _cfg_wr32((r2 + 0x58u), s[2]);
    r2 = 0x82u;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x18u), r1);
    r3 = r2;
    _cfg_wr32((sp + 0x1cu), r1);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    s[4] = s[2];
    s[3] = s[2];
    r2 = 0xc8u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    s[8] = 0x3fc00000u;
    s[7] = 0x41f00000u;
    s[1] = 0xbf000000u;
    s[0] = 0x42b40000u;
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00294ad8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b957c;
L_001bb664:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002b89d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r10 = 0x49f91cu;
    r9 = 0x0u;
    r0 = 0x1u;
    _cfg_wr8((r10 + 0x22cu), r9);
    r0 = __h18_call_00280d30(r0, r1, r2, r3);
    _cfg_wr8((r10 + 0x22u), r9);
    /* nop/hint */
    r0 = __h18_call_00275a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275984(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275818(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027549c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027521c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r0 = 0x4474d8u;
    r7 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0xau), r7);
    r0 = __h18_call_00275ca0(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = __h18_call_0029b0fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020d7b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274200(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r0 = 0x19u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002741f4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb7d0; }
    r0 = _cfg_rd16((r6 + 0x8u));
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    r8 = (r10) + (0x100u);
    _cfg_wr16((r8 + 0x66u), r1);
    r1 = (r0) + (0x138u);
    r0 = (r10) + (0x168u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    _cfg_wr16((r8 + 0x64u), r7);
    /* nop/hint */
    goto L_001bb7e4;
L_001bb7d0:;
    r0 = _cfg_rd8((r6 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb7e4; }
    r0 = 0x49fa1cu;
    _cfg_wr16((r0 + 0x7au), r7);
L_001bb7e4:;
    _cfg_wr16((r5 + 0x22u), r9);
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb818; }
    r0 = 0x49fa1cu;
    _cfg_wr16((r0 + 0x78u), r7);
L_001bb818:;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bb834; }
    r4 = (r4) + (0x24u);
    r0 = 0x1bu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_001bff04;
L_001bb834:;
    r0 = _cfg_rd16((r6 + 0x6u));
    _cfg_wr16((r5 + 0x1eu), r0);
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xbbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bb86c; }
    r0 = 0x1u;
    r0 = __h18_call_001f9290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bb874; }
L_001bb86c:;
    /* nop/hint */
    r0 = __h18_call_00276088(r0, r1, r2, r3);
L_001bb874:;
    /* nop/hint */
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bbe68;
L_001bb888:;
    /* nop/hint */
    r0 = __h18_call_002d3f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x0u;
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bbdd0; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bb8d4; }
    r0 = 0x447e88u;
    r1 = _cfg_rd32(r0);
    r0 = 0x14u;
    _cfg_wr32((r1 + 0x4u), r0);
L_001bb8d4:;
    r0 = 0x1au;
    goto L_001bb370;
L_001bb8dc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bb918; }
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { r0 = 0x3e7u; }
    if (N == V) { _cfg_wr32((r4 + 0x28u), r0); }
    if (N == V) { goto L_001bb924; }
L_001bb918:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001bff04; }
L_001bb924:;
    r0 = 0x4474f4u;
    r1 = 0xdu;
    r4 = (r4) + (0x24u);
    r5 = 0x0u;
    r2 = _cfg_rd32(r0);
    r0 = 0x15u;
    _cfg_wr16((r2 + 0xb2u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    goto L_001bff04;
L_001bb95c:;
    /* nop/hint */
    r0 = __h18_call_002d3f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_00275e58(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (!Z) { goto L_001bb9a8; }
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
L_001bb9a8:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (!Z) { goto L_001bff04; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002760bc(r0, r1, r2, r3);
    r2 = 0x1u;
    r0 = 0x6eu;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xdu), r2);
    goto L_001be9fc;
L_001bb9d8:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bbac4; }
    r6 = 0x432fc8u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273bfc(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001bbc00; }
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00291a08(r0, r1, r2, r3);
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001bbaf4; }
    r0 = 0x49f91cu;
    s[0] = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r2);
    r2 = _cfg_rd32(r0);
    r1 = 0x447e88u;
    r7 = 0x0u;
    _cfg_wr8((sp + 0x1u), r2);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8((sp + 0x2u), r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr8((sp + 0x3u), r0);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r0 = 0x6fu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001bbbf8;
L_001bbac4:;
    r0 = 0x432fc8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0028d908(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_001bff04;
L_001bbaf4:;
    r8 = 0x49f91cu;
    r0 = _cfg_rd32((r8 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bbbb0; }
    r7 = 0x1u;
    s[0] = 0x0u;
    r1 = 0x447e88u;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r7);
    r0 = _cfg_rd32(r8);
    r9 = 0x0u;
    _cfg_wr8((sp + 0x1u), r0);
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr8((sp + 0x2u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr8((sp + 0x3u), r0);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002760bc(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r0 = 0x6fu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr8((r4 + 0x14u), r7);
    goto L_001bbbf8;
L_001bbbb0:;
    /* nop/hint */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r1);
    r0 = 0x15u;
    _cfg_wr8((r8 + 0x20u), r1);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r1;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
L_001bbbf8:;
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_001bbc1c; }
L_001bbc00:;
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32((r0 + 0x754u));
    r1 = (r2) & (0x10u);
    r2 = (r2) & ~(0x70u);
    r1 = (r1 >> 4u); _cfg_logic_f(r1, N, Z);
    _cfg_wr32((r0 + 0x754u), r2);
    if (Z) { goto L_001bff04; }
L_001bbc1c:;
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r2 = 0x21u;
    r3 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = r1;
L_001bbc44:;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    goto L_001bff04;
L_001bbc4c:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00273a98(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x432fc8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x6fu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r1;
    r0 = __h18_call_00291000(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bbcd4:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bbd6c; }
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273958(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027390c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    r6 = 0x4474f4u;
    r5 = 0x1u;
    r0 = _cfg_rd32(r6);
    _cfg_wr8((r0 + 0xa4u), r5);
    r0 = r5;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x47u), r5);
    r3 = _cfg_rd32(r6);
    r1 = 0x49f91cu;
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r3 + 0xa4u), r5);
    _cfg_wr8((r1 + 0x18u), r2);
    r0 = 0x15u;
    _cfg_wr8((r1 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bbe68;
L_001bbd6c:;
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_002738b4(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_001bff04;
L_001bbdb0:;
    r0 = 0x432fc8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
L_001bbdd0:;
    r0 = 0x6fu;
    goto L_001bb370;
L_001bbdd8:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bbe3c; }
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273760(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_002736fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bbf08; }
    goto L_001bbee0;
L_001bbe3c:;
    r0 = 0x432fc8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027368c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    goto L_001bceec;
L_001bbe68:;
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    goto L_001bff04;
L_001bbe70:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_001bff04; }
    r2 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bbee8; }
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027375c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bbf08; }
L_001bbee0:;
    r0 = 0x1du;
    goto L_001bb370;
L_001bbee8:;
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289870(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    goto L_001bceec;
L_001bbf08:;
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    r0 = 0x15u;
    _cfg_wr8((r1 + 0x18u), r2);
    _cfg_wr8((r1 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r2;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bbe68;
L_001bbf40:;
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    r5 = 0x0u;
    _cfg_wr32(sp, r5);
    r1 = 0x20u;
    r0 = _cfg_rd32((r6 + 0x3cu));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = sp;
    r0 = __h18_call_0027ee6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r1 = 0x1u;
    r4 = (r4) + (0x24u);
    r0 = 0x23u;
    _cfg_wr8((r6 + 0x22bu), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bbfa0:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027ee10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bc030; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1000000u); }
    if (N != V) { r0 = (r0) + (0xafu); }
    if (N != V) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = _cfg_rd16s((r5 + 0x28u));
    r1 = _cfg_rd16s((r5 + 0x2au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bc01c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001bc028; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0027d81c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001bc504;
L_001bc01c:;
    r0 = r1;
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x8u));
L_001bc028:;
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    goto L_001bc504;
L_001bc030:;
    r0 = 0x447e88u;
    r5 = 0x0u;
    r6 = 0x1u;
    r1 = _cfg_rd32(r0);
    r0 = 0x4474f4u;
    r1 = _cfg_rd32((r1 + 0x50u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0xacu), r5);
    _cfg_wr8((r0 + 0xa4u), r6);
    r0 = r5;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    _cfg_wr8((r4 + 0x47u), r6);
    r4 = (r4) + (0x24u);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x22bu), r5);
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc09c:;
    r0 = 0x5u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r1 = 0x0u;
    r0 = 0x25u;
    _cfg_wr8((r2 + 0x229u), r1);
    goto L_001be9fc;
L_001bc0c8:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002eb0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = 0x49fa1cu;
    r1 = _cfg_rd8((r0 + 0x1eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bc148; }
    r0 = 0x4474f4u;
    r5 = 0x0u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0xacu), r5);
    _cfg_wr8((r0 + 0xa4u), r1);
    r0 = r5;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x26u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc148:;
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bc1bc; }
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x140u));
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0xa0u);
    /* nop/hint */
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0xa0u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (0x1bc198u) + (0x30cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r2 = _cfg_rd32((r4 + 0x54u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x27u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001bff04;
L_001bc1bc:;
    r0 = 0x2u;
    r0 = __h18_call_00273610(r0, r1, r2, r3);
    r0 = 0x4474f4u;
    r5 = 0x0u;
    r6 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0xacu), r5);
    _cfg_wr8((r0 + 0xa4u), r6);
    r0 = r5;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r4 = (r4) + (0x24u);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x229u), r6);
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc21c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z || (N != V)) { goto L_001bff04; }
    r5 = 0x49f91cu;
    r1 = (r5) + (0x124u);
    r0 = _cfg_rd32((r5 + 0x120u));
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x11eu), r2);
    _cfg_wr8((r5 + 0x18u), r1);
    r3 = 0x38u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x20u), r1);
    r0 = 0x36u;
    _cfg_wr32((r5 + 0x38u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bc27c:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r6 = 0x49f91cu;
    r5 = 0x0u;
    r0 = 0x2u;
    _cfg_wr8((r6 + 0x13cu), r5);
    _cfg_wr32((r6 + 0x140u), r5);
    r0 = __h18_call_00273610(r0, r1, r2, r3);
    r0 = 0x4474f4u;
    r7 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0xacu), r5);
    _cfg_wr8((r0 + 0xa4u), r7);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x229u), r7);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r6 + 0x18u), r5);
    r0 = 0x15u;
    _cfg_wr8((r6 + 0x20u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc30c:;
    r0 = 0x447e88u;
    r6 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r6 + 0x90u));
    _cfg_wr32((r1 + 0x50u), r0);
    r1 = 0x4474f4u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r6 + 0x229u), r5);
    _cfg_wr8((r6 + 0x22au), r5);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc3a4:;
    /* nop/hint */
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bc434; }
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = (~(0x0u));
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x1u;
    r3 = 0x0u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r0 + 0x229u), r2);
    _cfg_wr8((r0 + 0x22au), r2);
    _cfg_wr8((r0 + 0x18u), r3);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x20u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001bff04;
L_001bc434:;
    /* nop/hint */
    r0 = r0;
    r6 = 0x49f91cu;
    r0 = _cfg_rd32((r6 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bcfdc; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bc4bc; }
    r1 = _cfg_rd8((r6 + 0xfdu));
    r0 = _cfg_rd8((r6 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r6 + 0xfbu));
    r2 = _cfg_rd8((r6 + 0xfau));
    r1 = _cfg_rd8((r6 + 0xf9u));
    r0 = _cfg_rd8((r6 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002235ac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bc504;
L_001bc4bc:;
    r7 = _cfg_rd16s((r5 + 0x32u));
    r3 = _cfg_rd16s((r5 + 0x38u));
    r12 = _cfg_rd16s((r5 + 0x36u));
    s[3] = r7;
    r6 = _cfg_rd16s((r5 + 0x34u));
    s[0] = r3;
    s[2] = r12;
    s[1] = r6;
    r2 = _cfg_rd32((r5 + 0xddcu));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    r1 = _cfg_rd16s((r5 + 0x30u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd16s((r5 + 0x2eu));
    s[0] = s[5];
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
L_001bc504:;
    r0 = 0x6cu;
    goto L_001bb370;
L_001bc50c:;
    r0 = 0x447e88u;
    r6 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r6 + 0x90u));
    _cfg_wr32((r1 + 0x50u), r0);
    r1 = 0x4474f4u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r6 + 0x229u), r5);
    _cfg_wr8((r6 + 0x22au), r5);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc58c:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r7 = 0x49f91cu;
    r8 = 0x0u;
    _cfg_wr8((r7 + 0x24eu), r8);
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bc608; }
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = (~(0x0u));
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x229u), r0);
    _cfg_wr8((r7 + 0x22au), r0);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r7 + 0x18u), r8);
    r1 = 0x15u;
    _cfg_wr8((r7 + 0x20u), r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_001bff04;
L_001bc608:;
    r1 = _cfg_rd8((r7 + 0xfdu));
    r0 = _cfg_rd8((r7 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r7 + 0xfbu));
    r2 = _cfg_rd8((r7 + 0xfau));
    r1 = _cfg_rd8((r7 + 0xf9u));
    r0 = _cfg_rd8((r7 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r6 = _cfg_rd16s((r5 + 0x28u));
    r10 = _cfg_rd16s((r5 + 0x2au));
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bc674; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002763a8(r0, r1, r2, r3);
    r9 = 0x1u;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    _cfg_wr8((r5 + 0x790u), r9);
    if (Z) { goto L_001bc6d8; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_001bc714; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { goto L_001bc754; }
    goto L_001bff04;
L_001bc674:;
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002763a8(r0, r1, r2, r3);
    r1 = 0x71u;
    r0 = (0x1bc694u) + (0x2f0u);
    _cfg_wr32((r7 + 0x54u), r1);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r7 + 0x5cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r0;
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002854ec(r0, r1, r2, r3);
    r0 = 0x10000bcu;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r2 = (r4) + (0x24u);
    r1 = 0x6cu;
    r0 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_001bd500;
L_001bc6d8:;
    r0 = r10;
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x12u));
    _cfg_wr32((r7 + 0x54u), r1);
    r1 = (r0) + (0x14u);
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = 0x10000bcu;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r0 = 0x6cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr8((r4 + 0x14u), r9);
    goto L_001bff04;
L_001bc714:;
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = r10;
    _cfg_wr8((r4 + 0xdu), r9);
    r0 = __h18_call_00287b10(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x6eu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr8((r7 + 0xacu), r9);
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bc754:;
    r0 = 0x10000bcu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r2 = 0x382u;
    r1 = (0x1bc768u) + (0x22cu);
    r0 = 0x6cu;
    _cfg_wr32((r7 + 0x54u), r2);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r7 + 0x5cu), r1);
    r1 = (r4) + (0x24u);
    _cfg_wr32((r7 + 0x60u), r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr8((r4 + 0x14u), r9);
    goto L_001bff04;
L_001bc788:;
    r6 = 0x49f91cu;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x10000b6u; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { r0 = 0x10000beu; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x18u;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x6cu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r5 + 0x28u));
    r0 = _cfg_rd16s((r5 + 0x2au));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bc7fc; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001bc808; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0027d81c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bc7fc:;
    /* nop/hint */
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x8u));
L_001bc808:;
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    goto L_001bff04;
L_001bc810:;
    r6 = 0x447e58u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xe00u);
    r1 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x1du)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001bc8d0; }
    r0 = 0x21u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00271280(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r5);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x229u), r5);
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = (r1) + (0xc00u);
    r1 = (r1) + (0x21cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r2 = _cfg_rd32((r4 + 0x60u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bc8d0:;
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r2);
    r3 = 0x0u;
    _cfg_wr8((r0 + 0x229u), r2);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r0 + 0x18u), r3);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x20u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001bff04;
L_001bc904:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00271280(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x4474f4u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    r3 = 0x0u;
    r12 = _cfg_rd32(r0);
    r0 = 0x49f91cu;
    r2 = 0x15u;
    _cfg_wr8((r12 + 0xa4u), r1);
    _cfg_wr8((r0 + 0x229u), r1);
    _cfg_wr8((r0 + 0x18u), r3);
    _cfg_wr8((r0 + 0x20u), r3);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001bff04;
L_001bc9ac:;
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r5 = 0x49f91cu;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r6);
    _cfg_wr8((r5 + 0x229u), r6);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x22au), r6);
    _cfg_wr8((r5 + 0x18u), r0);
    r2 = (~(0x0u));
    _cfg_wr8((r5 + 0x20u), r0);
    r1 = r2;
    r0 = r2;
    _cfg_wr32((r5 + 0x54u), r6);
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = (r5) + (0x200u);
    r0 = _cfg_rd8s((r0 + 0x28u));
    _cfg_wr32((r5 + 0x48u), r0);
    _cfg_wr32((r5 + 0x54u), r6);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = (r5) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdff4;
L_001bca5c:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    goto L_001bcbd4;
L_001bca88:;
    r0 = 0x447e88u;
    r5 = 0x49f91cu;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r6);
    _cfg_wr8((r5 + 0x229u), r6);
    r0 = _cfg_rd32((r5 + 0x38u));
    r2 = (~(0x0u));
    r1 = r2;
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r5 + 0x22bu), r0); }
    r0 = 0x1u;
    if (!Z) { _cfg_wr8((r5 + 0x22au), r6); }
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr8((r5 + 0x20u), r0);
    r0 = r2;
    _cfg_wr32((r5 + 0x54u), r6);
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49fb1cu;
    r0 = _cfg_rd8s((r0 + 0x28u));
    _cfg_wr32((r5 + 0x48u), r0);
    _cfg_wr32((r5 + 0x54u), r6);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = (r5) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdff4;
L_001bcb40:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x49f91cu;
    r1 = _cfg_rd8((r0 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bcbd4; }
    r1 = _cfg_rd8s((r0 + 0xb9u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (Z) { goto L_001bcb90; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_001bcba4; }
    goto L_001bcbd4;
L_001bcb90:;
    /* nop/hint */
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdeb4;
L_001bcba4:;
    r2 = _cfg_rd8((r0 + 0xbcu));
    r1 = _cfg_rd8((r0 + 0xbbu));
    r0 = _cfg_rd8s((r0 + 0xbau));
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = 0x0u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r1);
    goto L_001bceec;
L_001bcbd4:;
    /* nop/hint */
    r0 = __h18_call_0031d6d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bcbe8:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r4 = 0x49f91cu;
    r0 = _cfg_rd8((r4 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bcc78; }
    r0 = _cfg_rd8((r4 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001bcc78; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xb8u), r0);
    r0 = (r4) + (0x94u);
    r0 = __h18_call_002711e0(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r1 = (r4) + (0x94u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x34u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = (r0) + (0x1cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = (r0) + (0x28u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r4 + 0x90u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = 0x4474f4u;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x18u), r0);
L_001bcc78:;
    /* nop/hint */
    r0 = __h18_call_0031d6d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bcc98:;
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r6);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x229u), r6);
    _cfg_wr8((r5 + 0x22au), r6);
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr8((r5 + 0x20u), r0);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r0 = (r5) + (0x200u);
    r0 = _cfg_rd8s((r0 + 0x28u));
    _cfg_wr32((r5 + 0x48u), r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdff4;
L_001bcd1c:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    goto L_001bcbd4;
L_001bcd48:;
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00273ab0(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49fb1cu;
    r0 = _cfg_rd8s((r0 + 0x28u));
    _cfg_wr32((r5 + 0x48u), r0);
    r0 = __h18_call_002710a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bcddc; }
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r6);
    _cfg_wr8((r5 + 0x229u), r6);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x22au), r6);
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr8((r5 + 0x20u), r0);
    _cfg_wr32((r5 + 0x54u), r6);
    _cfg_wr32((r5 + 0x50u), r6);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdff4;
L_001bcddc:;
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r0);
    r1 = 0x21u;
    r2 = 0x0u;
    _cfg_wr8((r5 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bcdfc:;
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002767b0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x248u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bce24; }
    r0 = 0x41u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_001bce24:;
    /* nop/hint */
    r0 = __h18_call_00270f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001bcbd4;
L_001bce3c:;
    r0 = 0x4474f4u;
    r5 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0xa4u), r5);
    r0 = 0x3u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x1du;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002710a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_001bcef4; }
    r1 = 0x49f91cu;
    _cfg_wr8((r4 + 0x47u), r0);
    _cfg_wr8((r1 + 0x229u), r0);
    _cfg_wr8((r1 + 0x22au), r0);
    _cfg_wr8((r1 + 0x18u), r5);
    _cfg_wr8((r1 + 0x20u), r5);
    _cfg_wr32((r1 + 0x54u), r0);
    r1 = _cfg_rd32((r4 + 0x24u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r1);
L_001bceec:;
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_001bff04;
L_001bcef4:;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r4 = (r4) + (0x24u);
    r1 = 0x21u;
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bcf58:;
    /* nop/hint */
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a8bf0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275818(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bd000; }
L_001bcfdc:;
    /* nop/hint */
    r0 = __h18_call_002760bc(r0, r1, r2, r3);
    r3 = (r4) + (0x24u);
    r1 = 0x6cu;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r0);
    goto L_001bff04;
L_001bd000:;
    r0 = 0x49fd14u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bd178; }
    r3 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_001be23c; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r12 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (!Z) { goto L_001be23c; }
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r3;
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bd0c8; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = r0;
    r0 = 0x447e88u;
    s[0] = r2;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r6 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r2 = _cfg_rd16s((r1 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r2 = _cfg_rd16s((r1 + 0x8u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r12 = s[0];
    { u32 _a = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r6 = (r0) + (0x28u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = _cfg_rd16s((r1 + 0xau));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
L_001bd0c8:;
    /* nop/hint */
    r0 = __h18_call_00276088(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r3 = 0x4474f4u;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r0);
    r2 = 0x0u;
    r3 = _cfg_rd32(r3);
    r4 = (r4) + (0x24u);
    r1 = 0x15u;
    _cfg_wr8((r3 + 0xa4u), r0);
    _cfg_wr8((r5 + 0x229u), r0);
    _cfg_wr8((r5 + 0x22au), r0);
    _cfg_wr8((r5 + 0x18u), r2);
    _cfg_wr8((r5 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bd160; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001bd160:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    goto L_001bd20c;
L_001bd178:;
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r3 = 0x4474f4u;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r0);
    r2 = 0x0u;
    r3 = _cfg_rd32(r3);
    r4 = (r4) + (0x24u);
    r1 = 0x15u;
    _cfg_wr8((r3 + 0xa4u), r0);
    _cfg_wr8((r5 + 0x229u), r0);
    _cfg_wr8((r5 + 0x22au), r0);
    _cfg_wr8((r5 + 0x18u), r2);
    _cfg_wr8((r5 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bd1f8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001bd1f8:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
L_001bd20c:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bd228:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_00270770(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bd270:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x10u), r1);
    r0 = 0x6fu;
    r2 = _cfg_rd32((r2 + 0x74u));
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_001be9fc;
L_001bd2b4:;
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_00270770(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bd304:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r1 = _cfg_rd16s((r5 + 0xbeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001bd36c; }
    r2 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x13u), r2);
    _cfg_wr8((r4 + 0xeu), r0);
    _cfg_wr8((r4 + 0xfu), r0);
    _cfg_wr8((r4 + 0x11u), r0);
    _cfg_wr8((r4 + 0x12u), r0);
    _cfg_wr8((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x38u), r1);
    r0 = __h18_call_002706e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bd37c;
L_001bd36c:;
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_001bd38c; }
    r0 = __h18_call_002706e4(r0, r1, r2, r3);
L_001bd37c:;
    r0 = 0x6fu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001bff04;
L_001bd38c:;
    r0 = 0x49f91cu;
    r1 = 0x447e28u;
    r0 = _cfg_rd8((r0 + 0x284u));
    r6 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr8((r5 + 0x284u), r0); }
    if (!Z) { goto L_001bd37c; }
    r0 = (r5) + (0x94u);
    r0 = __h18_call_002711e0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x2f8u), r0);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r1 = (r5) + (0x94u);
    _cfg_wr32((r5 + 0x2fcu), r0);
    r0 = _cfg_rd32((r6 + 0x30u));
    _cfg_wr32((r5 + 0x300u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r5 + 0x304u), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r5) + (0x308u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r5 + 0x314u), r0);
    _cfg_wr32((r5 + 0x318u), r0);
    r12 = _cfg_rd32((r6 + 0x2cu));
    _cfg_wr32((r5 + 0x31cu), r12);
    r12 = _cfg_rd32((r6 + 0x30u));
    _cfg_wr32((r5 + 0x330u), r0);
    _cfg_wr32((r5 + 0x320u), r12);
    _cfg_wr32((r5 + 0x334u), r0);
    r5 = (r5) + (0x324u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    goto L_001bd37c;
L_001bd414:;
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = __h18_call_002fb2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c9b3c(r0, r1, r2, r3);
    r1 = (r0) + (0x4u);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bd494:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bd508; }
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002760bc(r0, r1, r2, r3);
    r3 = (r4) + (0x24u);
    r1 = 0x6du;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
L_001bd500:;
    _cfg_wr8((r4 + 0x14u), r0);
    goto L_001bff04;
L_001bd508:;
    r6 = 0x49fd14u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bd544; }
    r0 = 0x26u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r0 = 0x52u;
    r1 = 0x0u;
    _cfg_wr32((r5 + 0x74u), r2);
    r2 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r5 + 0x78u), r2);
    r2 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r5 + 0x7cu), r2);
    goto L_001be9fc;
L_001bd544:;
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x4474f4u;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r0);
    r6 = 0x0u;
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xa4u), r0);
    _cfg_wr8((r5 + 0x18u), r6);
    r0 = r6;
    _cfg_wr8((r5 + 0x20u), r6);
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x15u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bd590:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bd68c; }
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r0);
    _cfg_wr8((r5 + 0x229u), r0);
    _cfg_wr32((r4 + 0xc0u), r0);
    r0 = _cfg_rd32((r5 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x2cu));
    if (Z) { goto L_001bd69c; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_001bd5e0; }
    r0 = __h18_call_002705f4(r0, r1, r2, r3);
L_001bd5d4:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001bd68c; }
    goto L_001bd5f4;
L_001bd5e0:;
    r0 = 0x29u;
    r0 = __h18_call_002705f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bd5d4;
L_001bd5f4:;
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bd68c; }
    r0 = 0x4474f4u;
    s[1] = _cfg_rd32((r5 + 0x90u));
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_0027f150(r0, r1, r2, r3);
    r1 = 0x42700000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001bd658; }
    r0 = 0x447e88u;
    r1 = _cfg_rd32((r5 + 0x90u));
    r5 = (r5) + (0x84u);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = (r0) + (0x28u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287b4c(r0, r1, r2, r3);
    r1 = 0x43160000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_001bd66c; }
L_001bd658:;
    r0 = 0x5u;
    r0 = __h18_call_00273610(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0xc0u), r0);
    goto L_001bd68c;
L_001bd66c:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_001bd684; }
L_001bd678:;
    r1 = 0x2u;
    r0 = 0x29u;
    goto L_001bd688;
L_001bd684:;
    r1 = 0x2u;
L_001bd688:;
    r0 = __h18_call_002705c8(r0, r1, r2, r3);
L_001bd68c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001bd6a8; }
    goto L_001bd724;
L_001bd69c:;
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_001bd684; }
    goto L_001bd678;
L_001bd6a8:;
    r0 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001bd744; }
    r0 = 0x4474f4u;
    r3 = 0x49f91cu;
    r1 = 0x1u;
    r2 = _cfg_rd32(r0);
    r0 = 0x447e88u;
    _cfg_wr8((r2 + 0xa4u), r1);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r3 + 0x90u));
    r5 = (r0) + (0x38u);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r2 + 0x18u), r1);
    r2 = _cfg_rd32((r3 + 0x84u));
    r1 = _cfg_rd32((r3 + 0x88u));
    r3 = _cfg_rd32((r3 + 0x8cu));
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x28u), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (r0) + (0x2cu);
    _cfg_wr32((r0 + 0x1cu), r2);
    r0 = (r0) + (0x20u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = 0x2u;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { r0 = 0x29u; }
    r0 = __h18_call_002705c8(r0, r1, r2, r3);
L_001bd724:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!Z) { goto L_001bd744; }
    r0 = 0x22u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002fb4a0(r0, r1, r2, r3);
L_001bd744:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z || (N != V)) { goto L_001bff04; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_002eb144(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = 0x3u;
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { r0 = 0x29u; }
    r0 = __h18_call_002705c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0027d35c(r0, r1, r2, r3); }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bd7bc; }
    r0 = 0x2u;
    _cfg_wr32((r5 + 0x248u), r0);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x37u;
    /* nop/hint */
    goto L_001bb370;
L_001bd7bc:;
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    r2 = 0x0u;
    _cfg_wr8((r5 + 0x229u), r1);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r2);
    r0 = 0x15u;
    _cfg_wr8((r5 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bd7ec:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00273640(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bd8a4; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bd8e8; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bd92c; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdb5c; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdb98; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdba8; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdc04; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdca8; }
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdcf0; }
    goto L_001bff04;
L_001bd8a4:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x1du), r1);
    r2 = _cfg_rd8((r0 + 0xfdu));
    r1 = _cfg_rd8((r0 + 0xfcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd8((r0 + 0xfbu));
    r2 = _cfg_rd8((r0 + 0xfau));
    r1 = _cfg_rd8((r0 + 0xf9u));
    r0 = _cfg_rd8((r0 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r0 = 0x52u;
    /* nop/hint */
    goto L_001bb370;
L_001bd8e8:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x1fu), r1);
    r2 = _cfg_rd8((r0 + 0xfdu));
    r1 = _cfg_rd8((r0 + 0xfcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd8((r0 + 0xfbu));
    r2 = _cfg_rd8((r0 + 0xfau));
    r1 = _cfg_rd8((r0 + 0xf9u));
    r0 = _cfg_rd8((r0 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r0 = 0x52u;
    /* nop/hint */
    goto L_001bb370;
L_001bd92c:;
    r6 = 0x49f91cu;
    r1 = _cfg_rd8((r6 + 0xfdu));
    r0 = _cfg_rd8((r6 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r6 + 0xfbu));
    r2 = _cfg_rd8((r6 + 0xfau));
    r1 = _cfg_rd8((r6 + 0xf9u));
    r0 = _cfg_rd8((r6 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002761fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_001bdab4; }
    _cfg_wr8((r4 + 0x1du), r0);
    r0 = (r6) + (0x74u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x4u));
    r7 = 0x447e88u;
    r5 = r0;
    s[0] = r1;
    r0 = _cfg_rd32(r7);
    r8 = (r0) + (0x30u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r1 = _cfg_rd16s((r5 + 0x6u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r1 = _cfg_rd16s((r5 + 0x8u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    { u32 _a = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = s[0];
    { u32 _a = (r0 + 0x28u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r0 + 0x3cu), r1);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x4474f4u;
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd32(r2);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r2 + 0x18u), s[0]);
    r1 = _cfg_rd8s(r5);
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r6, r1);
    r1 = _cfg_rd8s((r5 + 0x1u));
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r6 + 0x4u), r1);
    r2 = _cfg_rd8((r5 + 0x3u));
    _cfg_wr32((r6 + 0x8u), r2);
    r3 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r6 + 0xcu), r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r6 + 0x10u), r1);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = r3;
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r6 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002766f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    r0 = __h18_call_00276bc0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_002e0594(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    { u32 _a = r6; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_00277dcc(r0, r1, r2, r3);
    r0 = 0x54u;
    /* nop/hint */
    goto L_001bb370;
L_001bdab4:;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r0);
    _cfg_wr8((r6 + 0x229u), r0);
    _cfg_wr8((r6 + 0x22au), r0);
    r5 = 0x0u;
    r0 = (r6) + (0x74u);
    _cfg_wr8((r6 + 0x18u), r5);
    _cfg_wr8((r6 + 0x20u), r5);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r0);
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r6, r1);
    r1 = _cfg_rd8s((r0 + 0x1u));
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r6 + 0x4u), r1);
    r2 = _cfg_rd8((r0 + 0x3u));
    _cfg_wr32((r6 + 0x8u), r2);
    r3 = _cfg_rd8s(r0);
    _cfg_wr32((r6 + 0xcu), r3);
    r1 = _cfg_rd8s((r0 + 0x1u));
    r0 = 0x447e88u;
    _cfg_wr32((r6 + 0x10u), r1);
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = r3;
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r6 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002766f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x15u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bdb5c:;
    r0 = 0x49f91cu;
    r2 = _cfg_rd8((r0 + 0xfdu));
    r1 = _cfg_rd8((r0 + 0xfcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd8((r0 + 0xfbu));
    r2 = _cfg_rd8((r0 + 0xfau));
    r1 = _cfg_rd8((r0 + 0xf9u));
    r0 = _cfg_rd8((r0 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r0 = 0x52u;
    r1 = 0x1u;
    goto L_001be9fc;
L_001bdb98:;
    r0 = 0x5u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
L_001bdba0:;
    r0 = 0x22u;
    goto L_001bb370;
L_001bdba8:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r1);
    r2 = _cfg_rd8((r0 + 0xfdu));
    r1 = _cfg_rd8((r0 + 0xfcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd8((r0 + 0xfbu));
    r2 = _cfg_rd8((r0 + 0xfau));
    r1 = _cfg_rd8((r0 + 0xf9u));
    r0 = _cfg_rd8((r0 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002706e4(r0, r1, r2, r3);
    r0 = 0x6fu;
    /* nop/hint */
    goto L_001bb370;
L_001bdc04:;
    r5 = 0x49f91cu;
    r0 = 0x3303001u;
    r1 = _cfg_rd32((r5 + 0x3cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001bdc64; }
    r0 = 0x292u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdc64; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr8((r5 + 0x20u), r0);
    r1 = 0x210u;
    _cfg_wr32((r4 + 0x64u), r1);
    r2 = 0x36u;
    r3 = 0x0u;
    r1 = (0x1bdc50u) + (0x328u);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bdc64:;
    r6 = 0x1u;
    _cfg_wr8((r4 + 0x20u), r6);
    r1 = _cfg_rd8((r5 + 0xfdu));
    r0 = _cfg_rd8((r5 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r5 + 0xfbu));
    r2 = _cfg_rd8((r5 + 0xfau));
    r1 = _cfg_rd8((r5 + 0xf9u));
    r0 = _cfg_rd8((r5 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x52u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bdca8:;
    r0 = 0x49f91cu;
    r5 = 0x1u;
    _cfg_wr8((r4 + 0x1fu), r5);
    r2 = _cfg_rd8((r0 + 0xfdu));
    r1 = _cfg_rd8((r0 + 0xfcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd8((r0 + 0xfbu));
    r2 = _cfg_rd8((r0 + 0xfau));
    r1 = _cfg_rd8((r0 + 0xf9u));
    r0 = _cfg_rd8((r0 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    r4 = (r4) + (0x24u);
    r0 = 0x52u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bdcf0:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    r3 = 0x0u;
    _cfg_wr8((r0 + 0x229u), r1);
    _cfg_wr8((r0 + 0x22au), r1);
    _cfg_wr8((r0 + 0x18u), r3);
    r2 = 0x15u;
    _cfg_wr8((r0 + 0x20u), r3);
    goto L_001be664;
L_001bdd20:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x1eu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = (0x1bdd64u) + (0x21cu);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bdd94:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = __h18_call_00275a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275a38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bde30; }
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276088(r0, r1, r2, r3);
L_001bde30:;
    r2 = 0x4474f4u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    r3 = 0x0u;
    r12 = _cfg_rd32(r2);
    r2 = 0x49f91cu;
    r4 = (r4) + (0x24u);
    r0 = 0x15u;
    _cfg_wr8((r12 + 0xa4u), r1);
    _cfg_wr8((r2 + 0x18u), r3);
    _cfg_wr8((r2 + 0x20u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001bff04;
L_001bde64:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bde80; }
    r0 = 0x1eu;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r0);
L_001bde80:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
L_001bdeb4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    goto L_001be9fc;
L_001bdec4:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bde30;
L_001bdeec:;
    r6 = 0x0u;
    r0 = 0x2u;
    _cfg_wr8((r4 + 0x45u), r6);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    _cfg_wr8((r4 + 0x47u), r6);
    _cfg_wr8((r5 + 0x229u), r6);
    _cfg_wr8((r5 + 0x22au), r6);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = (r5) + (0x100u);
    _cfg_wr32((r5 + 0x54u), r6);
    r1 = _cfg_rd16((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bdf94; }
    _cfg_wr16((r0 + 0x64u), r6);
    r0 = _cfg_rd16s((r0 + 0x66u));
    r1 = (r5) + (0x168u);
    _cfg_wr32((r5 + 0x54u), r0);
    r0 = (r5) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = (r5) + (0x5cu);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdfe0;
L_001bdf94:;
    /* nop/hint */
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bdfe0; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    r0 = ((r0) & 0xFFFFu);
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr32((r5 + 0x54u), r1);
    r1 = (r0) + (0x128u);
    r0 = (r5) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = (r5) + (0x5cu);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
L_001bdfe0:;
    /* nop/hint */
    r0 = __h18_call_002710a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001be004; }
L_001bdff4:;
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001be004:;
    r0 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x18u), r0);
    r1 = 0x21u;
    _cfg_wr8((r5 + 0x20u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001be020:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00270f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x49fd14u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001be244; }
    r3 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_001be23c; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_001be23c; }
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r3;
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001be118; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = r0;
    r0 = 0x447e88u;
    s[0] = r2;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = (r0) + (0x1cu);
    r5 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r2 = _cfg_rd16s((r1 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r2 = _cfg_rd16s((r1 + 0x8u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r2 = s[0];
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x3cu), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0x30u), r2);
    r2 = (r0) + (0x28u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_rd16s((r1 + 0xau));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
L_001be118:;
    /* nop/hint */
    r0 = __h18_call_00276088(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x4474f4u;
    r7 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r7);
    r6 = 0x49f91cu;
    r1 = _cfg_rd32(r1);
    r8 = 0x0u;
    r0 = 0x15u;
    _cfg_wr8((r1 + 0xa4u), r7);
    _cfg_wr8((r6 + 0x229u), r7);
    r1 = (r4) + (0x24u);
    _cfg_wr8((r6 + 0x18u), r8);
    _cfg_wr8((r6 + 0x20u), r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    r5 = (r6) + (0x100u);
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001be1e0; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001be1bc; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001be1bc:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001be1e0; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001be1e0:;
    _cfg_wr8((r6 + 0x11cu), r7);
    r0 = _cfg_rd8((r6 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001be228; }
    _cfg_wr8((r6 + 0xfeu), r8);
    r1 = (r4) + (0x24u);
    _cfg_wr8((r6 + 0x18u), r7);
    r0 = 0x36u;
    _cfg_wr8((r6 + 0x20u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r6) + (0x104u);
    r0 = _cfg_rd16s(r5);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001be228:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_001bff04; }
    goto L_001bbc44;
L_001be23c:;
    r0 = 0x6fu;
    goto L_001bf2f8;
L_001be244:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001be268; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001be268:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001be28c; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001be28c:;
    /* nop/hint */
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r3 = 0x4474f4u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    _cfg_wr8((r0 + 0x229u), r1);
    _cfg_wr8((r0 + 0x22au), r1);
    r12 = _cfg_rd32(r3);
    r2 = 0x0u;
    r3 = 0x15u;
    _cfg_wr8((r12 + 0xa4u), r1);
    _cfg_wr8((r0 + 0x18u), r2);
    _cfg_wr8((r0 + 0x20u), r2);
    _cfg_wr32((r4 + 0x24u), r3);
    r4 = (r4 + 0x24u);
    _cfg_wr32((r4 + 0x4u), r2);
    goto L_001bff04;
L_001be2f4:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001be320; }
    r5 = 0x0u;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x40u), r5);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x47u), r5);
L_001be320:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r5 = 0x0u;
    r1 = (0x1be364u) + (0x308u);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001be394:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001be3dc; }
    r0 = __h18_call_00275a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
L_001be3dc:;
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273de8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r6 = 0x4474f4u;
    r5 = 0x1u;
    r0 = _cfg_rd32(r6);
    _cfg_wr8((r0 + 0xa4u), r5);
    r0 = r5;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x47u), r5);
    r3 = _cfg_rd32(r6);
    r1 = 0x49f91cu;
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r3 + 0xa4u), r5);
    _cfg_wr8((r1 + 0x18u), r2);
    r0 = 0x15u;
    _cfg_wr8((r1 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001be440:;
    r0 = 0x2u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x48u), r5);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = (0x1be468u) + (0x214u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x9cu), r0);
    r0 = (0x1be478u) + (0x218u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xa0u), r0);
    r2 = _cfg_rd32((r4 + 0x9cu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0xa4u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x9cu));
    r1 = (0x1be4a4u) + (0x204u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xa4u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r5);
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001be4e0:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa4u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0xa4u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0xa4u), r5);
    r0 = _cfg_rd32((r4 + 0x9cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x9cu), r5);
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xa0u), r5);
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x4474f4u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x47u), r1);
    _cfg_wr8((r0 + 0x229u), r1);
    r3 = _cfg_rd32(r2);
    r4 = (r4) + (0x24u);
    r2 = 0x15u;
    _cfg_wr8((r3 + 0xa4u), r1);
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001be570:;
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0027fd08(r0, r1, r2, r3); }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x447e28u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x64u));
    r1 = (0x1be5acu) + (0x114u);
    r0 = (sp) + (0xa0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x64u));
    r1 = (0x1be5c0u) + (0x118u);
    r0 = (sp) + (0x120u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r6 = 0x433158u;
    r1 = _cfg_rd32((r5 + 0x64u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001be6f4; }
    r1 = _cfg_rd32((r5 + 0x64u));
    r0 = _cfg_rd32(r6);
    r2 = 0x0u;
    r0 = __h18_call_0028a04c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8cu), r0);
    r1 = _cfg_rd32((r5 + 0x64u));
    r0 = _cfg_rd32(r6);
    r2 = 0x0u;
    r0 = __h18_call_00289fdc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x90u), r0);
    r1 = _cfg_rd32((r5 + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001be634; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001be70c; }
    r0 = r1;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x8cu), r0);
L_001be634:;
    r0 = _cfg_rd32((r5 + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001be64c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x90u), r0);
L_001be64c:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r2 = 0x21u;
    r3 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
L_001be664:;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001bff04;
L_001be6f4:;
    r0 = (sp) + (0xa0u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8cu), r0);
    r0 = (sp) + (0x120u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x90u), r0);
L_001be70c:;
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0x8cu));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x94u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r5 + 0x94u));
    r1 = _cfg_rd32((r5 + 0x88u));
    r0 = __h18_call_00289ac0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x64u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x98u), r0);
    { u32 _a = (r5 + 0x88u); u32 _wb = (r5 + 0x88u); r1 = _cfg_rd32(_a); r5 = _wb; }
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x54u), r2);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001be778:;
    /* nop/hint */
    r0 = __h18_call_00270f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001be7b8; }
    r0 = 0x0u;
    r2 = 0x6cu;
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr8((r4 + 0x14u), r1);
    goto L_001be7d4;
L_001be7b8:;
    /* nop/hint */
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
    r3 = (r4) + (0x24u);
    r1 = 0x6eu;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
L_001be7d4:;
    _cfg_wr8((r4 + 0xdu), r0);
    goto L_001bff04;
L_001be7dc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001be850; }
    r0 = 0x49f990u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x4u));
    r2 = _cfg_rd16s((r0 + 0x6u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[2] = r1;
    s[1] = r2;
    s[0] = r0;
    r0 = 0x447e88u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = _cfg_rd32(r0);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002c9ad8(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
L_001be850:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z || (N != V)) { goto L_001bff04; }
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002761fc(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = (r5) + (0x74u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_001be8ec; }
    r2 = _cfg_rd32((r4 + 0x30u));
    r3 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_001be8ec; }
    r0 = 0x1u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r2);
    _cfg_wr8((r5 + 0x18u), r1);
    r0 = 0x15u;
    _cfg_wr8((r5 + 0x20u), r1);
    goto L_001be9fc;
L_001be8ec:;
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r5, r1);
    r2 = _cfg_rd8s((r0 + 0x1u));
    r0 = 0x1u;
    r1 = 0x54u;
    _cfg_wr32((r4 + 0x30u), r2);
    _cfg_wr32((r5 + 0x4u), r2);
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr8((r5 + 0x20u), r0);
    _cfg_wr32((r4 + 0x24u), r1);
    goto L_001bff04;
L_001be918:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001be940; }
    r0 = 0x23u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r0);
    _cfg_wr8((r1 + 0x22au), r0);
    _cfg_wr8((r1 + 0x229u), r0);
L_001be940:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x5fu, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z) { r0 = __h18_call_00273a98(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001be9f4; }
    goto L_001bff04;
L_001be978:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001be9a4; }
    r0 = 0x24u;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x47u), r1);
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x22au), r1);
    _cfg_wr8((r0 + 0x20u), r2);
L_001be9a4:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z) { r0 = __h18_call_00273a98(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = 0x1u;
    if (Z) { _cfg_wr8((r4 + 0x1eu), r0); }
    if (!Z) { _cfg_wr8((r4 + 0x1du), r0); }
L_001be9f4:;
    r0 = 0x52u;
    r1 = 0x1u;
L_001be9fc:;
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001bff04;
L_001bea04:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bead4; }
    r6 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x229u), r0);
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001beaa8; }
    r0 = 0x2702001u;
    r1 = _cfg_rd32((r6 + 0x3cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001bea58; }
    r0 = 0x148u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bea7c; }
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001beaa8; }
L_001bea58:;
    r0 = _cfg_rd32((r6 + 0x3cu));
    r1 = 0x2802001u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001beaa8; }
    r0 = 0x291u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001beaa8; }
L_001bea7c:;
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bead4;
L_001beaa8:;
    /* nop/hint */
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x74u));
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001beacc; }
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_00270770(r0, r1, r2, r3);
L_001beacc:;
    r0 = 0x1u;
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
L_001bead4:;
    /* nop/hint */
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r6 = 0x49f91cu;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001beb74; }
    r0 = 0x2702001u;
    r1 = _cfg_rd32((r6 + 0x3cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001beb3c; }
    r0 = 0x148u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001beb30; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001beb88;
L_001beb30:;
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001beb74; }
L_001beb3c:;
    r0 = _cfg_rd32((r6 + 0x3cu));
    r1 = 0x2802001u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001beb74; }
    r0 = 0x291u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001beb74; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001beb88;
L_001beb74:;
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bff04; }
L_001beb88:;
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001bec4c; }
    r0 = 0x2702001u;
    r1 = _cfg_rd32((r6 + 0x3cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001bebf0; }
    r0 = 0x148u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bebf0; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x18u), r0);
    r2 = 0x36u;
    _cfg_wr8((r6 + 0x20u), r0);
    r1 = (r2) + (0x1d4u);
    _cfg_wr32((r4 + 0x64u), r1);
    r3 = 0x0u;
    r1 = (0x1bebdcu) + (0x2f4u);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bebf0:;
    r0 = 0x2802001u;
    r1 = _cfg_rd32((r6 + 0x3cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001bec4c; }
    r0 = 0x291u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bec4c; }
    r0 = 0x1u;
    r1 = 0x20bu;
    _cfg_wr8((r6 + 0x18u), r0);
    _cfg_wr8((r6 + 0x20u), r0);
    _cfg_wr32((r4 + 0x64u), r1);
    r2 = 0x36u;
    r3 = 0x0u;
    r1 = (0x1bec38u) + (0x2a4u);
    { u32 _a = (r4 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r4) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bec4c:;
    /* nop/hint */
    r0 = __h18_call_002761fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x74u));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001bec84; }
    r0 = 0x6fu;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((r6 + 0x74u));
    r1 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bec84:;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_001bed50; }
    r0 = 0x6fu;
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = (r6) + (0x74u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r6) + (0x74u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0x4u));
    r1 = 0x447e88u;
    r2 = (~(0x0u));
    s[0] = r3;
    r1 = _cfg_rd32(r1);
    r5 = (r1) + (0x28u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x1cu), s[0]);
    r3 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x20u), s[0]);
    r3 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r3;
    r3 = (r1) + (0x1cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x24u), s[0]);
    r4 = s[0];
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x30u), r4);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r5 = (r1) + (0x34u);
    _cfg_wr32((r1 + 0x3cu), r4);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x4cu), s[0]);
    _cfg_wr32((r1 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r6 + 0x8u), r2);
    goto L_001bff04;
L_001bed50:;
    r0 = 0x4474f4u;
    r11 = 0x49fb1cu;
    r9 = 0x1u;
    r8 = r6;
    r0 = _cfg_rd32(r0);
    r10 = _cfg_rd8s((r11 + 0x28u));
    _cfg_wr8((r0 + 0xa4u), r9);
    _cfg_wr8((r6 + 0x229u), r9);
    _cfg_wr8((r6 + 0x22au), r9);
    r0 = __h18_call_00273640(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r7 = 0x0u;
    r0 = 0x15u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r8 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r8 + 0x228u), r0);
    r0 = 0x447e88u;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x1cu));
    { u32 _a = (r1 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r2);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (r8) + (0x74u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x4u));
    r6 = r0;
    r0 = 0x447e88u;
    s[0] = r1;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r12 = (r0) + (0x28u);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r1 = _cfg_rd16s((r6 + 0x6u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r1 = _cfg_rd16s((r6 + 0x8u));
    s[0] = r1;
    r1 = (r0) + (0x1cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = s[0];
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r12 = (r0) + (0x34u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = 0x4474f4u;
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32(r2);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r2 + 0x18u), s[0]);
    r1 = _cfg_rd8((r6 + 0x3u));
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (Z) { r1 = (~(0x0u)); }
    _cfg_wr32((r8 + 0x8u), r1);
    r1 = _cfg_rd8s(r6);
    r2 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_001bef4c; }
    r0 = _cfg_rd32((r8 + 0x74u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_001beef4; }
    r1 = (r8) + (0x78u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001beeb0; }
    _cfg_wr8((r4 + 0x1cu), r7);
    r0 = 0x49fa1cu;
    _cfg_wr8((r8 + 0xfeu), r9);
    r1 = _cfg_rd32((r4 + 0x64u));
    _cfg_wr16(r0, r1);
    r1 = (r4) + (0x68u);
    r0 = (r8) + (0x104u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
L_001beeb0:;
    r4 = (r4) + (0x24u);
    r0 = 0x6cu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001bff04;
L_001beef4:;
    r2 = _cfg_rd32((r8 + 0x7cu));
    r1 = 0x1u;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x78u));
    /* nop/hint */
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x27u), r9);
    r0 = _cfg_rd8((r4 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00316e44(r0, r1, r2, r3); }
    _cfg_wr8((r4 + 0xb9u), r7);
    r0 = _cfg_rd32((r8 + 0x3cu));
    r0 = __h18_call_0030f558(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001beeb0; }
    _cfg_wr16((r5 + 0x28u), r9);
    _cfg_wr16((r5 + 0x2au), r0);
    r0 = __h18_call_002df7f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001beeb0;
L_001bef4c:;
    r2 = _cfg_rd32((r4 + 0x30u));
    r3 = _cfg_rd8s((r6 + 0x1u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r2 = _cfg_rd8s((r11 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r2, r10, N, Z, C, V); }
    if (!Z) { goto L_001bf048; }
    r0 = __h18_call_002dfa04(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bef88; }
    r1 = (r4) + (0x24u);
    r0 = 0x68u;
    _cfg_wr8((r4 + 0x1du), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001beff8;
L_001bef88:;
    r0 = _cfg_rd8((r4 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001befa8; }
    r1 = (r4) + (0x24u);
    r0 = 0x69u;
    _cfg_wr8((r4 + 0x1eu), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001beff8;
L_001befa8:;
    r0 = _cfg_rd8((r4 + 0x1fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001befc8; }
    r1 = (r4) + (0x24u);
    r0 = 0x6au;
    _cfg_wr8((r4 + 0x1fu), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001beff8;
L_001befc8:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001befe8; }
    r1 = (r4) + (0x24u);
    r0 = 0x6bu;
    _cfg_wr8((r4 + 0x20u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001beff8;
L_001befe8:;
    r1 = (r4) + (0x24u);
    r0 = 0x53u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002c8750(r0, r1, r2, r3);
L_001beff8:;
    r2 = _cfg_rd8((r6 + 0x3u));
    r3 = 0x447e88u;
    r5 = r8;
    _cfg_wr32((r8 + 0x8u), r2);
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r8 + 0xcu), r0);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r8 + 0x10u), r1);
    r3 = _cfg_rd32(r3);
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r5 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002766f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    /* nop/hint */
    r0 = __h18_call_00276bc0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bf0c0;
L_001bf048:;
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32(r8, r1);
    r1 = _cfg_rd8s((r6 + 0x1u));
    r5 = r8;
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r8 + 0x4u), r1);
    r2 = _cfg_rd8((r6 + 0x3u));
    _cfg_wr32((r8 + 0x8u), r2);
    r3 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r8 + 0xcu), r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r8 + 0x10u), r1);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = r3;
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r5 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002766f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    /* nop/hint */
    r0 = __h18_call_00276bc0(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002e0594(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
    r0 = 0x54u;
    _cfg_wr8((r5 + 0x20u), r9);
    _cfg_wr32((r4 + 0x24u), r0);
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00277dcc(r0, r1, r2, r3);
L_001bf0c0:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00276170(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001bff04;
L_001bf0d8:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z || (N != V)) { goto L_001bff04; }
    r0 = 0x0u;
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r6 = 0x4474f4u;
    r5 = 0x0u;
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0xacu), r5);
    r0 = r5;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = (~(0x0u));
    /* nop/hint */
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r6 = 0x1u;
    _cfg_wr8((r0 + 0xa4u), r6);
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf168; }
    _cfg_wr8((r4 + 0x1cu), r5);
    r4 = (r4) + (0x24u);
    r0 = 0x36u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bf168:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r4 = (r4) + (0x24u);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x18u), r5);
    _cfg_wr8((r0 + 0x20u), r5);
    _cfg_wr8((r0 + 0x229u), r6);
    _cfg_wr8((r0 + 0x22au), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bf194:;
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020dbd0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d3598(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001fa5dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270458(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001fa614(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e444c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020cea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b3c68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002235e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c8a78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002dfdf0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a946c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b8fc8;
L_001bf25c:;
    r0 = 0x56u;
    goto L_001bf2f8;
L_001bf264:;
    /* nop/hint */
    r0 = __h18_call_001fb24c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a85b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270404(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b45e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e29e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e2a68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d371c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002147e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021df78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d3d6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b427c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
L_001bf2f8:;
    _cfg_wr32((r4 + 0x24u), r0);
    goto L_001bff04;
L_001bf300:;
    r0 = _cfg_rd8((r4 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00316e44(r0, r1, r2, r3); }
    r1 = 0x4474f4u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xb9u), r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = __h18_call_001e38c0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001fde18(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_001d2e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf354:;
    /* nop/hint */
    r0 = __h18_call_00207ffc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = 0x49f91cu;
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002d27f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00208a28(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf38c:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0027d334(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf3ac:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001e3874(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf3c0:;
    /* nop/hint */
    r0 = __h18_call_0021e3c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf3e0:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0020ced4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf3f4:;
    /* nop/hint */
    r0 = __h18_call_0027d010(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf414:;
    /* nop/hint */
    r0 = __h18_call_0027cedc(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0027ceb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf434:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf454:;
    /* nop/hint */
    r0 = __h18_call_001a8e6c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0020cf00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf474:;
    /* nop/hint */
    r0 = __h18_call_002d3a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf494:;
    /* nop/hint */
    r0 = __h18_call_001e3190(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_002d3ddc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf4b4:;
    /* nop/hint */
    r0 = __h18_call_002f3fc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf4d4:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x364u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x24u)); }
    if (!Z) { r0 = (r0) + (0x2u); }
    if (!Z) { goto L_001bf2f8; }
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0020ce84(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf500:;
    /* nop/hint */
    r0 = __h18_call_002dfab4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_001b41e0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r0);
L_001bf524:;
    /* nop/hint */
    r0 = __h18_call_001b481c(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x360u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001bf614; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001bf580; }
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001bf5c8; }
    r0 = 0xc6u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bf580; }
    r0 = 0x108u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bf598; }
L_001bf580:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x30u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_001bf5c8; }
    goto L_001bf5b4;
L_001bf598:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bf5d8;
L_001bf5b4:;
    r0 = 0x719u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bf644; }
L_001bf5c8:;
    r3 = 0x0u;
    r2 = r3;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001bf5d4:;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
L_001bf5d8:;
    /* nop/hint */
    r0 = __h18_call_0027b4ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027b424(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027b100(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027af3c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_00277f9c(r0, r1, r2, r3);
    r0 = 0x1u;
L_001bf614:;
    _cfg_wr8((r5 + 0x21u), r0);
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf654; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0027b8cc(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00284c14(r0, r1, r2, r3);
    goto L_001bf684;
L_001bf644:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    goto L_001bf5d4;
L_001bf654:;
    r5 = (r4) + (0x2cu);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00297c9c(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0027b8cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00277e4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00284aa8(r0, r1, r2, r3);
L_001bf684:;
    /* nop/hint */
    r0 = __h18_call_0021bd04(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdeb4;
L_001bf698:;
    /* nop/hint */
    r0 = __h18_call_001fb224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r5 = 0x49f91cu;
    r7 = _cfg_rd32((r5 + 0x38u));
    r0 = __h18_call_0020d9ac(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_0019dce0(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_001fa408(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020d54c(r0, r1, r2, r3);
    r6 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((r5 + 0x22du), r6);
    _cfg_wr32((r5 + 0x38u), r0);
    r0 = __h18_call_0027d35c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r8 = 0x1u;
    r0 = r8;
    _cfg_wr8((r5 + 0x18u), r8);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_001b41ac(r0, r1, r2, r3);
    r9 = 0x4474f4u;
    r0 = _cfg_rd32(r9);
    _cfg_wr8((r0 + 0xa4u), r8);
    r0 = (~(0x0u));
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    _cfg_wr8((r0 + 0xa4u), r8);
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    r2 = 0x1u;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_003422b0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276b74(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf798; }
    _cfg_wr8((r4 + 0x1du), r6);
    r4 = (r4) + (0x24u);
    r0 = 0x68u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf798:;
    r0 = _cfg_rd8((r4 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf7b8; }
    _cfg_wr8((r4 + 0x1eu), r6);
    r4 = (r4) + (0x24u);
    r0 = 0x69u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf7b8:;
    r0 = _cfg_rd8((r4 + 0x1fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf7d8; }
    _cfg_wr8((r4 + 0x1fu), r6);
    r4 = (r4) + (0x24u);
    r0 = 0x6au;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf7d8:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf7f8; }
    _cfg_wr8((r4 + 0x20u), r6);
    r4 = (r4) + (0x24u);
    r0 = 0x6bu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf7f8:;
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = 0x0u;
    r0 = __h18_call_00276bd8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276840(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bf84c; }
    _cfg_wr8((r5 + 0x24fu), r8);
    r1 = 0x1b94e4u;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r0);
    r4 = (r4) + (0x24u);
    r1 = 0x34u;
    _cfg_wr32((r5 + 0x54u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf84c:;
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002c8750(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bf874; }
    _cfg_wr8((r4 + 0x1cu), r6);
    r4 = (r4) + (0x24u);
    r0 = 0x36u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf874:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
    _cfg_wr8((r5 + 0x20u), r6);
    r4 = (r4) + (0x24u);
    _cfg_wr8((r5 + 0x229u), r8);
    r0 = 0x15u;
    _cfg_wr8((r5 + 0x22au), r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001bff04;
L_001bf89c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bf904; }
    r5 = 0x4474f4u;
    r0 = 0x1u;
    r1 = _cfg_rd32(r5);
    _cfg_wr8((r1 + 0xa4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = (~(0x0u));
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x17u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
L_001bf904:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001bfb30;
L_001bf930:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bf998; }
    r5 = 0x4474f4u;
    r0 = 0x1u;
    r1 = _cfg_rd32(r5);
    _cfg_wr8((r1 + 0xa4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = (~(0x0u));
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x18u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
L_001bf998:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001bfb30;
L_001bf9c4:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bfa2c; }
    r5 = 0x4474f4u;
    r0 = 0x1u;
    r1 = _cfg_rd32(r5);
    _cfg_wr8((r1 + 0xa4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = (~(0x0u));
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x19u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
L_001bfa2c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    goto L_001bfb30;
L_001bfa58:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bfac0; }
    r5 = 0x4474f4u;
    r0 = 0x1u;
    r1 = _cfg_rd32(r5);
    _cfg_wr8((r1 + 0xa4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = (~(0x0u));
    r0 = __h18_call_002735c8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1au;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002766cc(r0, r1, r2, r3);
L_001bfac0:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_002767b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_00276840(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bfb30; }
    r5 = 0x49f91cu;
    r0 = 0x1u;
    r1 = 0x1b94e4u;
    _cfg_wr8((r5 + 0x24fu), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0xb4u), r1);
    r2 = 0x0u;
    r4 = (r4) + (0x24u);
    r0 = 0x34u;
    _cfg_wr32((r5 + 0x54u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001bff04;
L_001bfb30:;
    r0 = 0x49f91cu;
    r3 = 0x0u;
    r2 = 0x1u;
    r4 = (r4) + (0x24u);
    _cfg_wr8((r0 + 0x18u), r3);
    _cfg_wr8((r0 + 0x20u), r3);
    _cfg_wr8((r0 + 0x229u), r2);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x22au), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001bff04;
L_001bfb5c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bfb88; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001bfb88:;
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001bbdd0; }
    goto L_001bff04;
L_001bfbbc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001bfbe8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001bfbe8:;
    /* nop/hint */
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_002761fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bbdd0;
L_001bfc28:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_00270298(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bd37c;
L_001bfc50:;
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020dbd0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d3598(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001fa5dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270458(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001fa614(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e444c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020cea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b3c68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002235e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c8a78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002dfdf0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0032b5a0(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r5 = 0x0u;
    _cfg_wr8((r0 + 0x229u), r5);
    _cfg_wr8((r0 + 0x284u), r5);
    _cfg_wr8((r0 + 0x22du), r5);
    r0 = __h18_call_00208a64(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00208b44(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    /* nop/hint */
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x60u), r5);
    r0 = _cfg_rd32((r4 + 0x58u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x58u), r5);
    r0 = _cfg_rd32((r4 + 0x5cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r5);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x54u), r5);
    /* nop/hint */
    r0 = __h18_call_0027de14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0xeu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bfdd4; }
    r0 = _cfg_rd8((r4 + 0xfu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x10u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bfdd4; }
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x12u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bfdd4; }
    r0 = _cfg_rd8((r4 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001bfdd4; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N == V) { goto L_001bfdd4; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0032c8d0(r0, r1, r2, r3); }
L_001bfdd4:;
    /* nop/hint */
    r0 = __h18_call_001a946c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001bff04;
L_001bfdec:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z) { goto L_001bfe28; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001bff04; }
    r0 = __h18_call_0030f534(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001bff04; }
    r0 = __h18_call_001a8b4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001bdeb4;
L_001bfe28:;
    /* nop/hint */
    r0 = __h18_call_001fb24c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a85b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270404(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b45e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e29e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001e2a68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d371c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002147e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021df78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d3d6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270250(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001b427c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021e668(r0, r1, r2, r3);
    r0 = 0x447e28u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x3cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001bfef0; }
    r0 = __h18_call_001041d8(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x3cu), r0);
L_001bfef0:;
    /* nop/hint */
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003338b4(r0, r1, r2, r3);
L_001bff04:;
    sp = (sp) + (0x1a4u);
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
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001bff10:;
    r6 = 0x49f91cu;
    r0 = _cfg_rd8((r6 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bff64; }
    r0 = __h18_call_002701c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00287e9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027007c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026fd14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bff64; }
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001c0080; }
L_001bff64:;
    r0 = _cfg_rd8((r4 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0178; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_001bff90; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c00c4; }
L_001bff90:;
    r7 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8(sp, r7);
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16((sp + 0x8u), r0);
    _cfg_wr8((sp + 0xcu), r7);
    _cfg_wr16((sp + 0x2u), r0);
    _cfg_wr16((sp + 0x6u), r0);
    _cfg_wr16((sp + 0xau), r0);
    _cfg_wr16((sp + 0xeu), r7);
    _cfg_wr16((sp + 0x10u), r7);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0026fcb4(r0, r1, r2, r3);
    _cfg_wr8(sp, r7);
    /* nop/hint */
    r0 = __h18_call_002faf3c(r0, r1, r2, r3);
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd8((r6 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001bfffc; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    if (Z) { r0 = 0x7u; }
    if (!Z) { r0 = 0xbu; }
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
L_001bfffc:;
    r0 = 0x49fa1cu;
    r1 = _cfg_rd8((r0 + 0x9bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c001c; }
    r1 = _cfg_rd16((r0 + 0x9cu));
    _cfg_wr16((sp + 0xeu), r1);
    r1 = _cfg_rd16((r0 + 0x9eu));
    _cfg_wr16((sp + 0x10u), r1);
L_001c001c:;
    r1 = _cfg_rd8((r0 + 0x98u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_001c00e4; }
L_001c002c:;
    _cfg_wr8((sp + 0xcu), r0);
L_001c0030:;
    r0 = _cfg_rd16((sp + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c00fc; }
    r0 = 0x1u;
    _cfg_wr8(sp, r0);
    r0 = 0x0u;
    r0 = __h18_call_0026fca0(r0, r1, r2, r3);
L_001c004c:;
    r0 = _cfg_rd8((r6 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0158; }
L_001c0058:;
    r0 = _cfg_rd8s((r5 + 0x3au));
    _cfg_wr16((sp + 0x8u), r0);
    r0 = _cfg_rd8s((r5 + 0x3bu));
    goto L_001c0164;
L_001c0080:;
    /* nop/hint */
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x1u;
    r2 = (~(0x0u));
    _cfg_wr8((r6 + 0x34u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (0x1c00b0u) + (0x248u);
    r2 = 0x20u;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = sp;
    r0 = 0x4u;
    goto L_001c0198;
L_001c00c4:;
    r0 = r7;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = __h18_call_0026fbd0(r0, r1, r2, r3);
    sp = (sp) + (0x1a4u);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001c00e4:;
    r0 = _cfg_rd8((r0 + 0x9au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr8((sp + 0xcu), r7); }
    if (!Z) { goto L_001c002c; }
    goto L_001c0030;
L_001c00fc:;
    /* nop/hint */
    r0 = __h18_call_0026fbc0(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((sp + 0x2u), r0);
    if (Z) { goto L_001c0138; }
    r0 = __h18_call_0026fbc0(r0, r1, r2, r3);
    _cfg_wr16((sp + 0x2u), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8(sp, r1);
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c004c;
L_001c0138:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd8((r6 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (Z) { r0 = 0x1u; }
    _cfg_wr32((r6 + 0x280u), r0);
    if (!Z) { goto L_001c0058; }
L_001c0158:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr16((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
L_001c0164:;
    r2 = 0x12u;
    r1 = sp;
    _cfg_wr16((sp + 0xau), r0);
    r0 = 0x5u;
    goto L_001c0198;
L_001c0178:;
    r0 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c01a0; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = 0x4u;
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = 0xau;
L_001c0198:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_001c02ec;
L_001c01a0:;
    r0 = _cfg_rd8((r4 + 0xfu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c01c8; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) + (0x64u);
    _cfg_wr32(sp, r0);
    r0 = 0xau;
    goto L_001c0198;
L_001c01c8:;
    r0 = _cfg_rd8((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c01ec; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x4u;
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = 0xdu;
    goto L_001c0198;
L_001c01ec:;
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0218; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0xcu;
    r1 = sp;
    r0 = 0x10u;
    goto L_001c0198;
L_001c0218:;
    r0 = _cfg_rd8((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c024c; }
L_001c0224:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r1 = (~(0x0u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (r6) + (0x5cu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
    goto L_001c0198;
L_001c024c:;
    r0 = _cfg_rd8((r4 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0270; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = 0x2u;
    r1 = sp;
    _cfg_wr16(sp, r0);
    r0 = 0x12u;
    goto L_001c0198;
L_001c0270:;
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c0224; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001c02b8; }
    r0 = (r0) - (0xc8u);
    r2 = 0x4u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr16(sp, r0);
    if (Z) { r0 = 0xbu; }
    if (!Z) { r0 = 0x6u; }
    _cfg_wr16((sp + 0x2u), r0);
    r1 = sp;
    r0 = 0xeu;
    goto L_001c0198;
L_001c02b8:;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c02d8; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r2 = 0x0u;
    r1 = r2;
    if (N != V) { r0 = 0x6u; }
    if (N == V) { r0 = 0x8u; }
    goto L_001c0198;
L_001c02d8:;
    r0 = 0x447e28u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001c02ec:;
    sp = (sp) + (0x1a4u);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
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

} // namespace smt4::script
