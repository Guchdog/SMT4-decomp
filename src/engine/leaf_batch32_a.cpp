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

extern "C" u32 __h18_call_0036f674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f674"); // 0x0036f674
extern "C" u32 __h18_call_002f2a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2a5c"); // 0x002f2a5c
extern "C" u32 __h18_call_00246a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246a4c"); // 0x00246a4c
extern "C" u32 __h18_call_002f2e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2e3c"); // 0x002f2e3c
extern "C" u32 __h18_call_00250368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250368"); // 0x00250368
extern "C" u32 __h18_call_00235924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235924"); // 0x00235924


extern "C" u32 __h18_call_00225fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225fa0"); // 0x00225fa0
extern "C" u32 __h18_call_00235938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235938"); // 0x00235938
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_002adbe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adbe4"); // 0x002adbe4
extern "C" u32 __h18_call_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770"); // 0x002b7770
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_003e42c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e42c0"); // 0x003e42c0
extern "C" u32 __h18_call_003e439c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e439c"); // 0x003e439c
extern "C" u32 __h18_call_003e4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4450"); // 0x003e4450
extern "C" u32 __h18_call_003e4508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e4508"); // 0x003e4508
extern "C" u32 __h18_call_003e6e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6e68"); // 0x003e6e68


extern "C" u32 __h18_call_002bb5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5c4"); // 0x002bb5c4
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bb88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb88c"); // 0x002bb88c
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_00361b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361b14"); // 0x00361b14


extern "C" u32 __h18_call_0014d04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d04c"); // 0x0014d04c
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_003e6374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6374"); // 0x003e6374
extern "C" u32 __h18_call_003e6380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6380"); // 0x003e6380
extern "C" u32 __h18_call_003e646c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e646c"); // 0x003e646c
extern "C" u32 __h18_call_003e64a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64a4"); // 0x003e64a4
extern "C" u32 __h18_call_003e64cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64cc"); // 0x003e64cc
extern "C" u32 __h18_call_003e64f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64f0"); // 0x003e64f0


extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_003e6e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6e68"); // 0x003e6e68


extern "C" u32 __h18_call_00238e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238e40"); // 0x00238e40
extern "C" u32 __h18_call_002390e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390e4"); // 0x002390e4
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002a463c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a463c"); // 0x002a463c
extern "C" u32 __h18_call_0035c00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c00c"); // 0x0035c00c


extern "C" u32 __h18_call_00237ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00237ad4"); // 0x00237ad4
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_0023963c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023963c"); // 0x0023963c
extern "C" u32 __h18_call_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eb7c"); // 0x0023eb7c
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbcdc"); // 0x002bbcdc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_00356a40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356a40"); // 0x00356a40
extern "C" u32 __h18_call_00356b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356b98"); // 0x00356b98
extern "C" u32 __h18_call_0035fb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fb6c"); // 0x0035fb6c
extern "C" u32 __h18_call_003f6fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6fe0"); // 0x003f6fe0



extern "C" u32 NkmGrowEvent_func_0033bb94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033bb94
extern "C" u32 PlaceWin_ShowMessage(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00263978
extern "C" u32 battle_func_0022a76c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a76c
extern "C" u32 battle_func_0027de94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027de94
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f68
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_00385d34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00385d34
extern "C" u32 crt_func_00100c90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00100c90
extern "C" u32 effBehavior_func_00269404(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269404
extern "C" u32 effP2A_func_0025722c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025722c
extern "C" u32 effPolygonTrack_func_0024fab8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024fab8
extern "C" u32 engine_func_002273f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002273f0
extern "C" u32 engine_func_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023af8c
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c60c
extern "C" u32 engine_func_0024fd10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024fd10
extern "C" u32 engine_func_0025721c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025721c
extern "C" u32 engine_func_0025733c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025733c
extern "C" u32 engine_func_00269594(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269594
extern "C" u32 engine_func_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e92c
extern "C" u32 engine_func_0028549c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028549c
extern "C" u32 engine_func_0028c880(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c880
extern "C" u32 engine_func_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c8a8
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bb270(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb270
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a44
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4000(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4000
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 engine_func_0037e8cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e8cc
extern "C" u32 engine_func_0037e958(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e958
extern "C" u32 func_001f3600(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f3600
extern "C" u32 func_002273bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002273bc
extern "C" u32 func_00235eec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235eec
extern "C" u32 func_00240618(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240618
extern "C" u32 func_002546ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002546ec
extern "C" u32 func_00259490(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259490
extern "C" u32 func_0027f3d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027f3d4
extern "C" u32 func_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a49d0
extern "C" u32 func_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6d28
extern "C" u32 func_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6d58
extern "C" u32 func_0034f628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f628
extern "C" u32 func_00356930(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00356930
extern "C" u32 func_0035698c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035698c
extern "C" u32 func_00357698(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00357698
extern "C" u32 func_003592c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003592c4
extern "C" u32 func_00359380(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359380
extern "C" u32 func_003593f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003593f0
extern "C" u32 func_00359448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359448
extern "C" u32 func_003595c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003595c4
extern "C" u32 func_00359668(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359668
extern "C" u32 func_0035973c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035973c
extern "C" u32 func_003597f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003597f8
extern "C" u32 func_00359868(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359868
extern "C" u32 func_003598c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003598c0
extern "C" u32 func_00359a3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359a3c
extern "C" u32 func_00359ae0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359ae0
extern "C" u32 func_00360320(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00360320
extern "C" u32 func_0037bb60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037bb60
extern "C" u32 func_003b3380(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003b3380
extern "C" u32 func_003d6eb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003d6eb4
extern "C" u32 func_003da0b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003da0b4
extern "C" u32 func_003e6974(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6974
extern "C" u32 func_003e69c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e69c0
extern "C" u32 func_003e6a10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6a10
extern "C" u32 func_003e6a8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6a8c
extern "C" u32 func_003e6aac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6aac
extern "C" u32 func_003e6acc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6acc
extern "C" u32 func_003e6af4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6af4
extern "C" u32 func_003e6b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6b4c
extern "C" u32 func_003e6b74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6b74
extern "C" u32 nn_sdk_func_002273ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002273ac
extern "C" u32 nn_sdk_func_00239f84(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00239f84
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_002356ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002356ec
extern "C" u32 script_vm_func_00235744(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235744
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287afc
extern "C" u32 script_vm_func_0028f15c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028f15c
extern "C" u32 script_vm_func_0029565c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029565c
extern "C" u32 script_vm_func_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295b9c
extern "C" u32 script_vm_func_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f50
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd9ec
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 shop_func_002356d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002356d4
extern "C" u32 shop_func_00297178(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297178
extern "C" u32 ui_func_00257390(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257390
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8
extern "C" u32 ui_func_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7fc
extern "C" u32 ui_func_002c540c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c540c
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58


extern "C" u32 func_002a17e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a17e4


// Batch 32 A: raw ARM encodings with explicit bounded return/data tails.

// DECOMP_FUNC(0x003e5ee4, 80)
extern "C" u32 __h18_lift_003e5ee4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e5ee4");
extern "C" u32 __h18_lift_003e5ee4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r6 = r1;
    r7 = r0;
    r4 = _cfg_rd32((sp + 0x18u));
    r5 = r3;
    r2 = r3;
    s[0] = _cfg_rd32(r4);
    r0 = __h18_call_003e439c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_003e42c0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_00225fa0(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x003e5f54, 80)
extern "C" u32 __h18_lift_003e5f54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e5f54");
extern "C" u32 __h18_lift_003e5f54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r6 = r1;
    r7 = r0;
    r4 = _cfg_rd32((sp + 0x18u));
    r5 = r3;
    r2 = r3;
    s[0] = _cfg_rd32(r4);
    r0 = __h18_call_003e4450(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_003e42c0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_00225fa0(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x003e5fb4, 80)
extern "C" u32 __h18_lift_003e5fb4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e5fb4");
extern "C" u32 __h18_lift_003e5fb4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r6 = r1;
    r7 = r0;
    r4 = _cfg_rd32((sp + 0x18u));
    r5 = r3;
    r2 = r3;
    s[0] = _cfg_rd32(r4);
    r0 = __h18_call_003e439c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_003e4508(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8u));
    r2 = r5;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_00225fa0(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x003e71c4, 80)
extern "C" u32 engine_func_003e71c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r1;
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r2;
    r4 = r3;
    r0 = func_003e69c0(r0, r1, r2, r3);
    r1 = r4;
    r0 = func_003e6a10(r0, r1, r2, r3);
    r0 = func_003e6974(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003e7210; }
    r1 = r0;
    r2 = 0x26u;
    r0 = r6;
    r0 = engine_func_002c5ff4(r0, r1, r2, r3);
    r1 = (r4) + (0x26u);
    r0 = r5;
    r0 = script_vm_func_002bd9ec(r0, r1, r2, r3);
    r0 = 0x1u;
L_003e7210:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f5a74, 80)
extern "C" u32 func_003f5a74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x44e918u;
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f5abc; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r5 + 0x4u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003f5abc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6188, 80)
extern "C" u32 nn_sdk_func_003f6188(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x44e948u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003f61d0; }
    r0 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f61d0; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r4, r0);
    r0 = 0x1u;
L_003f61d0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f680c, 80)
extern "C" u32 func_003f680c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44e978u;
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f6854; }
    r4 = r0;
    r0 = func_001f3600(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003f6854:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6f90, 80)
extern "C" u32 __h18_lift_003f6f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f6f90");
extern "C" u32 __h18_lift_003f6f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x7f800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    r0 = s[16];
    r0 = (r0) & ~(0x80000000u);
    r0 = (r1) - (r0);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003f6fd0; }
    r0 = s[0];
    r0 = (r0) & ~(0x80000000u);
    r0 = (r1) - (r0);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002a463c(r0, r1, r2, r3); }
L_003f6fd0:;
    r0 = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00348c20, 84)
extern "C" u32 engine_func_00348c20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r4 << 2u));
    r1 = 0x0u;
    r2 = _cfg_rd8((r0 + 0x202u));
    r3 = _cfg_rd8((r0 + 0x200u));
    _cfg_wr8((r0 + 0x201u), r1);
    r2 = (r2) & ~(0x1u);
    r1 = (r3) & ~(0xc0u);
    r1 = (r1) | (0x21u);
    _cfg_wr8((r0 + 0x202u), r2);
    _cfg_wr8((r0 + 0x200u), r1);
    r0 = r4;
    r0 = script_vm_func_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00348c70; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_0028f15c(r0, r1, r2, r3);
L_00348c70:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358728, 84)
extern "C" u32 __h18_lift_00358728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358728");
extern "C" u32 __h18_lift_00358728(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = 0xbu;
    r12 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00238e40(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r1 = 0x0u;
    r0 = __h18_call_002390e4(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003685e4, 84)
extern "C" u32 __h18_lift_003685e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003685e4");
extern "C" u32 __h18_lift_003685e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421024u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r0) + (0x8u);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036862c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036862c:;
    r0 = (r5) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038f628, 84)
extern "C" u32 __h18_lift_0038f628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038f628");
extern "C" u32 __h18_lift_0038f628(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (!Z) { goto L_0038f674; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r5 = 0x0u;
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f674; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_0038f674:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a81b8, 84)
extern "C" u32 script_vm_func_003a81b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a8204; }
    r0 = 0x0u;
    r0 = shop_func_002356d4(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = camp_func_002a0f68(r0, r1, r2, r3);
    r1 = 0xa5b0u;
    r0 = 0x0u;
    r2 = 0x2u;
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r2);
    _cfg_wr8((r1 + r4), r0);
    r0 = script_vm_func_002a0f50(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_003a8204:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d6654, 84)
extern "C" u32 func_003d6654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = r1;
    r0 = (r0) + (0x30u);
    r0 = engine_func_002273f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x30u); }
    if (Z) { r0 = func_002273bc(r0, r1, r2, r3); }
    r1 = 0x439960u;
    r0 = (r5) + ((r5 << 1u));
    r2 = 0x0u;
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd16s((r0 + 0x8u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x30u);
    r0 = func_002546ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x634u));
    r1 = (r1) | (0x40000u);
    _cfg_wr32((r4 + 0x634u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dfbe4, 84)
extern "C" u32 __h18_lift_003dfbe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dfbe4");
extern "C" u32 __h18_lift_003dfbe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r0 = (r0) + (0x4u);
    r1 = sp;
    r0 = __h18_call_002bb88c(r0, r1, r2, r3);
    r1 = 0x3dfc00u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    r2 = _cfg_rd32((r0 + 0x14u));
    r12 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_sub_f(r3, r12, N, Z, C, V);
    r0 = (r2) - (r0) - (C ? 0u : 1u);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x0u;
    _cfg_wr32(r1, r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e4718, 84)
extern "C" u32 func_003e4718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4744; }
    r0 = _cfg_rd32((r0 + 0x14u));
    r2 = 0x4091f4u;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_003e4760; }
L_003e473c:;
    r0 = 0x1u;
    return r0;
L_003e4744:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003e4760; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e473c; }
L_003e4760:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e67dc, 84)
extern "C" u32 __h18_lift_003e67dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e67dc");
extern "C" u32 __h18_lift_003e67dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x42c00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x60u; }
    if (!Z && (N == V)) { goto L_003e6800; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_003e6800:;
    r1 = 0x410a18u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r2, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r2 + 0x8u), r0);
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

// DECOMP_FUNC(0x003e6830, 84)
extern "C" u32 __h18_lift_003e6830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6830");
extern "C" u32 __h18_lift_003e6830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x42de0000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x6fu, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x6fu; }
    if (!Z && (N == V)) { goto L_003e6854; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_003e6854:;
    r1 = 0x4105b8u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r2, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r2 + 0x8u), r0);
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

// DECOMP_FUNC(0x003e72a8, 84)
extern "C" u32 func_003e72a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x3cu));
    r4 = r2;
    r0 = func_002a6d58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e72f8; }
    r0 = func_003e6b4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e72f8; }
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_wr8((r4 + 0x8u), r1);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_wr8((r4 + 0x9u), r0);
    r0 = 0x1u;
L_003e72f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eafc0, 84)
extern "C" u32 func_003eafc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 - 0x4u);
    u32 t1 = (a1 != 0x2cu) ? (0x0u) : (t0);
    if (a1 != 0x2cu) return t1;
    u32 t2 = (t1 + 0x8u);
    u32 t3 = func_002a17e4(t2, a1, a2, a3);
    u32 t4 = (t3 == 0x0u) ? (0x0u) : (t3);
    if (t3 == 0x0u) return t4;
    *reinterpret_cast<u32*>((t4 + 0x18u)) = static_cast<u32>(0x0u);
    u32 t5 = 0x3f000000u; f32 f0; __builtin_memcpy(&f0, &t5, 4);
    *reinterpret_cast<u32*>((t4 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t4 + 0x20u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<f32*>((t4 + 0x24u)) = f0;
    *reinterpret_cast<u8*>((t4 + 0x28u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t4 + 0x29u)) = static_cast<u8>(0x0u);
    return t4;
}

// DECOMP_FUNC(0x00318e04, 88)
extern "C" u32 script_vm_func_00318e04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd16((r1 + 0xcu));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00318e50; }
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = script_vm_func_002a7aa0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = 0x0u;
    r0 = engine_func_0028549c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x54u), r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x220u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x28u), r1);
L_00318e50:;
    r0 = _cfg_rd16((r4 + 0xcu));
    _cfg_wr16((r5 + 0xcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b97c, 88)
extern "C" u32 __h18_lift_0033b97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033b97c");
extern "C" u32 __h18_lift_0033b97c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp = (sp) - (0x38u);
    r1 = 0x1u;
    r0 = 0x14u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1b1700u;
    r2 = r0;
    r3 = 0x34u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033c398, 88)
extern "C" u32 __h18_lift_0033c398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c398");
extern "C" u32 __h18_lift_0033c398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp = (sp) - (0x10u);
    r1 = 0x0u;
    r0 = 0x14u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x2dcae8u;
    r2 = r0;
    r3 = 0x6u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035912c, 88)
extern "C" u32 func_0035912c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x47384cu;
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359150; }
    _cfg_wr32(sp, r12);
    r0 = func_00359868(r0, r1, r2, r3);
L_0035914c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00359150:;
    r4 = 0x473848u;
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (!Z) { _cfg_wr32(sp, r12); }
    if (!Z) { r0 = func_003593f0(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    if (Z) { goto L_0035914c; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359b3c, 88)
extern "C" u32 func_00359b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x47384cu;
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359b60; }
    _cfg_wr32(sp, r12);
    r0 = func_00359a3c(r0, r1, r2, r3);
L_00359b5c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00359b60:;
    r4 = 0x473848u;
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (!Z) { _cfg_wr32(sp, r12); }
    if (!Z) { r0 = func_003595c4(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    if (Z) { goto L_00359b5c; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359bd0, 88)
extern "C" u32 func_00359bd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x47384cu;
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359bf4; }
    _cfg_wr32(sp, r12);
    r0 = func_00359ae0(r0, r1, r2, r3);
L_00359bf0:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00359bf4:;
    r4 = 0x473848u;
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (!Z) { _cfg_wr32(sp, r12); }
    if (!Z) { r0 = func_00359668(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    if (Z) { goto L_00359bf0; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036fb44, 88)
extern "C" u32 __h18_lift_0036fb44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fb44");
extern "C" u32 __h18_lift_0036fb44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { goto L_0036fb64; }
    r2 = _cfg_rd32(r1);
    r3 = 0x80000001u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = 0x0u; }
L_0036fb64:;
    { u32 _a = (r1 + 0x1cu); u32 _wb = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fb8c; }
    r2 = _cfg_rd32(r1);
    r3 = 0x80000002u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = 0x0u; }
L_0036fb8c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0036f674(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037c314, 88)
extern "C" u32 func_0037c314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    _cfg_wr32((r0 + 0x40u), r1);
    r0 = engine_func_002bb270(r0, r1, r2, r3);
    r1 = r5;
    r0 = engine_func_0037e958(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0037c368; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037c368; }
L_0037c348:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = func_00360320(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037c348; }
L_0037c368:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381fbc, 88)
extern "C" u32 script_vm_func_00381fbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x24u;
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = script_vm_func_00235744(r0, r1, r2, r3); }
    r0 = func_00259490(r0, r1, r2, r3);
    r1 = (0x381fe4u) + (0x24u);
    r0 = r4;
    r0 = script_vm_func_002356ec(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x10u));
    r0 = (r4) + (0x20u);
    r0 = camp_func_00385d34(r0, r1, r2, r3);
    r0 = PlaceWin_ShowMessage(r0, r1, r2, r3);
    r0 = 0x6u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (V) { (void)_cfg_sub_f(0x382010u, 0xc4000001u, N, Z, C, V); }
    if (V) { { u32 _b = r6; _cfg_wr32(_b - 44u, r0); _cfg_wr32(_b - 40u, r1); _cfg_wr32(_b - 36u, r2); _cfg_wr32(_b - 32u, r3); _cfg_wr32(_b - 28u, r5); _cfg_wr32(_b - 24u, r6); _cfg_wr32(_b - 20u, r9); _cfg_wr32(_b - 16u, r10); _cfg_wr32(_b - 12u, r11); _cfg_wr32(_b - 8u, sp); _cfg_wr32(_b - 4u, lr); r6 = _b - 44u; } }
    if (Z) { r6 = (r0) & (_cfg_ror32(r2, sp)); }
    return r0;
}

// DECOMP_FUNC(0x00394e88, 88)
extern "C" u32 __h18_lift_00394e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00394e88");
extern "C" u32 __h18_lift_00394e88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x1fc8u;
    r1 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00394ed8; }
    r0 = (r0) + (0x1fc0u);
    r2 = (r1) + ((r1 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_00394ed8; }
    r0 = _cfg_rd16s((r0 + 0xceu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00394ed8; }
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002954cc(r0, r1, r2, r3);
L_00394ed8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e0738, 88)
extern "C" u32 __h18_lift_003e0738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0738");
extern "C" u32 __h18_lift_003e0738(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = r2;
    sp = (sp) - (0x8u);
    r2 = r3;
    r0 = __h18_call_0023963c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x20u, N, Z, C, V); }
    if (Z) { r0 = 0xc8810befu; }
    if (Z) { goto L_003e0784; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e0780; }
    r1 = (r0) + (0x20u);
    r0 = sp;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
L_003e0780:;
    r0 = 0x0u;
L_003e0784:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e7340, 88)
extern "C" u32 func_003e7340(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = func_002a6d58(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003e7394; }
    r0 = func_002a6d28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003e7394; }
    r0 = r5;
    r0 = func_003e6b74(r0, r1, r2, r3);
    r1 = _cfg_rd16(r0);
    _cfg_wr16(r4, r1);
    r1 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr16((r4 + 0x2u), r1);
    r0 = func_003e6acc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x1u;
L_003e7394:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00302708, 92)
extern "C" u32 __h18_lift_00302708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00302708");
extern "C" u32 __h18_lift_00302708(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r5 = 0x472608u;
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r4;
    _cfg_wr32((r4 + 0x34u), r1);
    if (Z || (N != V)) { goto L_0030275c; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x14u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0030275c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00305a74, 92)
extern "C" u32 engine_func_00305a74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = engine_func_0024c60c(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) + (0x1cu);
    r0 = engine_func_0024fd10(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0xcu));
    r4 = r0;
    r2 = r6;
    r0 = effPolygonTrack_func_0024fab8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    r5 = _cfg_rd16((r5 + 0xcu));
    r6 = (r6) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { r0 = engine_func_00269594(r0, r1, r2, r3); }
    r0 = ((r5) & 0xFFFFu);
    r1 = _cfg_rd32(r4);
    r2 = r6;
    r0 = effBehavior_func_00269404(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033e2dc, 92)
extern "C" u32 __h18_lift_0033e2dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033e2dc");
extern "C" u32 __h18_lift_0033e2dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x0u;
    r2 = 0x433d98u;
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[1]);
    r0 = _cfg_rd32((r0 + 0x10u));
    s[5] = _cfg_rd32(r2);
    s[4] = 0x430f0000u;
    r2 = _cfg_rd16s((r0 + 0x14u));
    r0 = _cfg_rd16s((r0 + 0x1au));
    s[2] = r2;
    s[3] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x4u), s[0]);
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

// DECOMP_FUNC(0x0033e338, 92)
extern "C" u32 __h18_lift_0033e338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033e338");
extern "C" u32 __h18_lift_0033e338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x0u;
    r2 = 0x433d98u;
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[1]);
    r0 = _cfg_rd32((r0 + 0x10u));
    s[5] = _cfg_rd32(r2);
    s[4] = 0x430f0000u;
    r2 = _cfg_rd16s((r0 + 0x14u));
    r0 = _cfg_rd16s((r0 + 0x18u));
    s[2] = r2;
    s[3] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x4u), s[0]);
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

// DECOMP_FUNC(0x00354e14, 92)
extern "C" u32 __h18_lift_00354e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354e14");
extern "C" u32 __h18_lift_00354e14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r0 = __h18_call_003f6fe0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    if (Z) { goto L_00354e60; }
    r12 = (sp) + (0x18u);
    { u32 _a = (r0 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = 0x44e650u;
    r4 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r1 = (sp) + (0x1cu);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x14u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_00356a40(r0, r1, r2, r3);
L_00354e60:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356220, 92)
extern "C" u32 func_00356220(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    sp = (sp) - (0x14u);
    r4 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r4, 0x200u, N, Z, C, V);
    if (C && !Z) { r0 = 0xe0e046bfu; }
    if (C && !Z) { goto L_00356270; }
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x0u;
    { u32 _a = (r0 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r9 = r2;
    r7 = r3;
    r0 = nn_sdk_func_00239f84(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r4);
    r2 = r9;
    r3 = r7;
    r1 = r8;
    r0 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = func_0035698c(r0, r1, r2, r3);
L_00356270:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x0035f3a8, 92)
extern "C" u32 func_0035f3a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x19u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40b5d4u; }
    if (!Z) { r0 = engine_func_002c4000(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x4u); }
    if (!Z) { r0 = func_00357698(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    _cfg_wr8((r4 + 0x19u), r0);
    _cfg_wr8((r4 + 0x1au), r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr8((r4 + 0x30u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00361b14, 92)
extern "C" u32 __h18_lift_00361b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361b14");
extern "C" u32 __h18_lift_00361b14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_002bb5c4(r0, r1, r2, r3);
    r1 = 0x361b34u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8s(sp);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r2 = 0x0u;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr8((r0 + 0xcu), r2);
    _cfg_wr8((r0 + 0xdu), r2);
    _cfg_wr16((r0 + 0x10u), r2);
    _cfg_wr16((r0 + 0x12u), r2);
    _cfg_wr16((r0 + 0x14u), r2);
    _cfg_wr16((r0 + 0x16u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376a34, 92)
extern "C" u32 ui_func_00376a34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421540u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x4u;
    r1 = 0x37bbb8u;
    r2 = 0x10u;
    r0 = (r0) + (0x8u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r0 = (r0) - (0x8u);
    s[0] = 0x3f800000u;
    s[1] = 0x0u;
    _cfg_wr32((r0 + 0x48u), s[0]);
    r1 = (r0) + (0x4cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x54u), r4);
    _cfg_wr8((r0 + 0x55u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad254, 92)
extern "C" u32 func_003ad254(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd8((r1 + 0x2u));
    r3 = _cfg_rd8((r2 + 0x2u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ad284; }
    r0 = _cfg_rd8((r1 + 0xcu));
    r3 = _cfg_rd8((r2 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ad284; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003ad284:;
    return r0;
    r0 = 0x43d9f8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad554, 92)
extern "C" u32 ui_func_003ad554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
L_003ad55c:;
    r1 = r4;
    r0 = 0x22u;
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003ad584; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003ad55c; }
    r0 = 0x1u;
L_003ad584:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = 0x43d9f8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c0460, 92)
extern "C" u32 ui_func_003c0460(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x100u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003c04b8; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r0 = 0x1au; }
    if (Z) { goto L_003c04a8; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1bu; }
L_003c04a8:;
    r2 = r6;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_0022a76c(r0, r1, r2, r3);
L_003c04b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6ea8, 92)
extern "C" u32 __h18_lift_003f6ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6ea8");
extern "C" u32 __h18_lift_003f6ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea91cu;
    r1 = (r0) + (0x8u);
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[7] = s[0];
    s[6] = s[3];
    s[5] = s[4];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    _cfg_wr32(r0, s[5]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f72c8, 92)
extern "C" u32 engine_func_003f72c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    sp = (sp) - (0x8u);
    r6 = r1;
    r7 = r2;
    r5 = _cfg_rd32((r0 + 0x4u));
    r10 = _cfg_rd8((r0 + 0x8u));
    r8 = _cfg_rd8((r0 + 0x9u));
    r9 = _cfg_rd8s((r0 + 0xau));
    r4 = (r5) + (0x58u);
    r0 = r4;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r3 = r10;
    r2 = r7;
    r1 = r6;
    r0 = r5;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = engine_func_002c3a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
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

// DECOMP_FUNC(0x003004bc, 96)
extern "C" u32 ui_func_003004bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    r4 = r0;
    if (N == V) { goto L_003004ec; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x27cu));
    goto L_003004f4;
L_003004ec:;
    r0 = (r0) - (0x6du);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
L_003004f4:;
    /* nop */
    r0 = NkmGrowEvent_func_0033bb94(r0, r1, r2, r3);
    r4 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4))); }
    if (!Z && (N == V)) { r0 = script_vm_func_0029565c(r0, r1, r2, r3); }
    r0 = r4;
    /* nop */
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003158e0, 96)
extern "C" u32 __h18_lift_003158e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003158e0");
extern "C" u32 __h18_lift_003158e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4727a8u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x28u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r4;
    _cfg_wr32((r4 + 0x28u), r1);
    if (Z || (N != V)) { goto L_00315938; }
    r1 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r5) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00315938:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031d4c0, 96)
extern "C" u32 engine_func_0031d4c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r1 + 0x144u));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d4f4; }
    r0 = _cfg_rd32((r5 + 0x144u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ui_func_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x144u));
    r0 = effP2A_func_0025722c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x144u), r0);
L_0031d4f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031d4f4:;
    r0 = _cfg_rd32((r4 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d4f0; }
    r0 = _cfg_rd32((r5 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x140u));
    /* nop */
    r0 = engine_func_0025721c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x140u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031ef10, 96)
extern "C" u32 __h18_lift_0031ef10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031ef10");
extern "C" u32 __h18_lift_0031ef10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r5 = r1;
    sp = (sp) - (0xcu);
    r1 = 0x2u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x300b50u;
    r2 = r0;
    _cfg_wr8((sp + 0x4u), r4);
    _cfg_wr32(sp, r1);
    r3 = 0x4u;
    r1 = r7;
    r0 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x5u), r5);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00323660, 96)
extern "C" u32 ui_func_00323660(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x30u));
    r12 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003236b4; }
    r1 = _cfg_rd32((r4 + 0x48u));
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032369c; }
    r3 = (r0) + (0xcu);
    r1 = 0x4100dcu;
    r0 = r12;
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
    goto L_003236ac;
L_0032369c:;
    r2 = (r0) + (0xcu);
    r1 = 0x4100e4u;
    r0 = r12;
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
L_003236ac:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32(r0);
L_003236b4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a498, 96)
extern "C" u32 __h18_lift_0033a498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033a498");
extern "C" u32 __h18_lift_0033a498(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4000u);
    r0 = _cfg_rd32((r4 + 0x398u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a4ec; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_0033a4d8; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_0033a4d8:;
    r0 = _cfg_rd32((r4 + 0x398u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = 0x0u;
    r1 = 0x0u;
    return __h18_call_0023eb7c(r0, r1, r2, r3);
L_0033a4ec:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376f24, 96)
extern "C" u32 func_00376f24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_00376a34(r0, r1, r2, r3);
    r1 = 0x421560u;
    r2 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32(r0, r1);
    r3 = (r1) + (0x24u);
    _cfg_wr32((r0 + 0x5cu), r2);
    _cfg_wr32((r0 + 0x58u), r3);
    _cfg_wr32((r0 + 0x60u), r2);
    _cfg_wr32((r0 + 0x64u), r2);
    _cfg_wr32((r0 + 0x68u), s[0]);
    _cfg_wr32((r0 + 0x6cu), s[0]);
    _cfg_wr32((r0 + 0x70u), s[0]);
    _cfg_wr32((r0 + 0x74u), s[0]);
    _cfg_wr32((r0 + 0x78u), s[0]);
    _cfg_wr32((r0 + 0x7cu), s[0]);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x80u), r1);
    _cfg_wr8((r0 + 0x81u), r2);
    _cfg_wr8((r0 + 0x82u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d66a8, 96)
extern "C" u32 func_003d66a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    r1 = (r0) + (0x400u);
    _cfg_wr32((r1 + 0x394u), s[0]);
    _cfg_wr32((r1 + 0x3acu), s[0]);
    _cfg_wr32((r1 + 0x3d0u), s[0]);
    _cfg_wr32((r1 + 0x3c4u), s[0]);
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0x3e8u);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32(r1, s[0]);
    r1 = (r0) + (0x800u);
    r1 = (r1) + (0x18u);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32(r1, s[0]);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x7a4u), r1);
    _cfg_wr32((r0 + 0x7bcu), r1);
    _cfg_wr32((r0 + 0x7e0u), r1);
    _cfg_wr32((r0 + 0x810u), r1);
    _cfg_wr32((r0 + 0x840u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003db108, 96)
extern "C" u32 __h18_lift_003db108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003db108");
extern "C" u32 __h18_lift_003db108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + ((r1 << 4u));
    r6 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x968u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db130; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x968u), r6);
L_003db130:;
    r0 = _cfg_rd32((r4 + 0x960u));
    r5 = (r4) + (0x960u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db160; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x960u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003db160:;
    _cfg_wr32((r4 + 0x96cu), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6d54, 96)
extern "C" u32 func_003f6d54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44e990u;
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x12u; }
    if (Z) { goto L_003f6dac; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003f6dac; }
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = func_003b3380(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
L_003f6dac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00339988, 100)
extern "C" u32 __h18_lift_00339988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00339988");
extern "C" u32 __h18_lift_00339988(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r4 + 0x398u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003399e0; }
    r0 = _cfg_rd32((r0 + 0x8u));
    s[16] = 0x0u;
    r1 = 0x0u;
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x398u));
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c880(r0, r1, r2, r3);
L_003399e0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003402c4, 100)
extern "C" u32 __h18_lift_003402c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003402c4");
extern "C" u32 __h18_lift_003402c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    s[16] = 0x0u;
L_003402d8:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340310; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { goto L_00340310; }
    r1 = (r1) | (0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x74u), s[16]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00340310:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003402d8; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034b33c, 100)
extern "C" u32 engine_func_0034b33c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420548u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r4) + (0x90u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = engine_func_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r4) + (0x9cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = engine_func_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r4) + (0xa8u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = engine_func_0023af8c(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return engine_func_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00355f14, 100)
extern "C" u32 __h18_lift_00355f14(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00355f14");
extern "C" u32 __h18_lift_00355f14(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r5 = r0; _cfg_logic_f(r5, N, Z);
    sp = (sp) - (0x10u);
    r0 = (sp) + (0x30u);
    r4 = r1;
    { u32 _b = r0;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    r6 = r2;
    if (!Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xe0e046bcu; }
    r7 = r3;
    if (Z) { goto L_00355f6c; }
    r0 = 0x0u;
    r0 = __h18_call_002adbe4(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = r6;
    r0 = _cfg_rd32(r4);
    r3 = r7;
    r1 = r5;
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00355f6c:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0037a6a8, 100)
extern "C" u32 func_0037a6a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x40u)); }
    if (Z) { goto L_0037a700; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x3cu)); }
    if (Z) { goto L_0037a700; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0037a708; }
    { u32 _a = (r0 + 0x40u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r1 = (r2) - (r1);
L_0037a6d4:;
    r2 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037a6f0; }
    r3 = _cfg_rd32((r0 + 0x44u));
    r2 = (r2) + (r3);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0037a6f4; }
L_0037a6f0:;
    r1 = r2;
L_0037a6f4:;
    r2 = 0x0u;
    r0 = (r0) + (0x38u);
    return func_00235eec(r0, r1, r2, r3);
L_0037a700:;
    r1 = (r1) + (r2);
    goto L_0037a6d4;
L_0037a708:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e628c, 100)
extern "C" u32 __h18_lift_003e628c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e628c");
extern "C" u32 __h18_lift_003e628c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x21cu));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e62bc; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e62ec; }
L_003e62bc:;
    r1 = r5;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_003e6e68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003e62ec; }
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003e62ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6ce4, 100)
extern "C" u32 __h18_lift_003e6ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6ce4");
extern "C" u32 __h18_lift_003e6ce4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x40000000u;
    s[1] = 0x42f20000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x79u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x79u; }
    if (!Z && (N == V)) { goto L_003e6d14; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_003e6d14:;
    r1 = 0x410de2u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r2, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r2 + 0x8u), r0);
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

// DECOMP_FUNC(0x003e6e84, 100)
extern "C" u32 __h18_lift_003e6e84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6e84");
extern "C" u32 __h18_lift_003e6e84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x40000000u;
    s[1] = 0x42b80000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x5cu, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x5cu; }
    if (!Z && (N == V)) { goto L_003e6eb4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_003e6eb4:;
    r1 = 0x4112a6u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r2, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r2 + 0x8u), r0);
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

// DECOMP_FUNC(0x003e6ee8, 100)
extern "C" u32 __h18_lift_003e6ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6ee8");
extern "C" u32 __h18_lift_003e6ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x40000000u;
    s[1] = 0x42b80000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x5cu, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x5cu; }
    if (!Z && (N == V)) { goto L_003e6f18; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_003e6f18:;
    r1 = 0x411648u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r2, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r2 + 0x8u), r0);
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

// DECOMP_FUNC(0x003e7398, 100)
extern "C" u32 func_003e7398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = func_002a6d58(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003e73f8; }
    r0 = func_002a6d28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003e73f8; }
    r0 = r5;
    r0 = func_003e6b74(r0, r1, r2, r3);
    r5 = r0;
    r0 = func_003e6af4(r0, r1, r2, r3);
    _cfg_wr8(r4, r0);
    r0 = r5;
    r0 = func_003e6aac(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r5;
    r0 = func_003e6a8c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x1u;
L_003e73f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eaeb0, 100)
extern "C" u32 __h18_lift_003eaeb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eaeb0");
extern "C" u32 __h18_lift_003eaeb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x210u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003eaee0; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003eaf10; }
L_003eaee0:;
    r1 = r5;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_003e6e68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003eaf10; }
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003eaf10:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032af00, 104)
extern "C" u32 func_0032af00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0032af4c; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x528u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032af3c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0032af4c; }
    r0 = 0x4c3a50u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    return func_0034f628(r0, r1, r2, r3);
L_0032af3c:;
    r0 = 0x4c3a50u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return func_0034f628(r0, r1, r2, r3);
L_0032af4c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034d7d8, 104)
extern "C" u32 engine_func_0034d7d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x420618u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = 0x0u;
    r2 = 0x7u;
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr16((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359020, 104)
extern "C" u32 func_00359020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r6 = 0x47384cu;
    r12 = _cfg_rd32((sp + 0x20u));
    { u32 _a = (sp + 0x24u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359054; }
    _cfg_wr32(sp, r12);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = func_0035973c(r0, r1, r2, r3);
L_0035904c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00359054:;
    r6 = 0x473848u;
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (Z) { goto L_0035904c; }
    _cfg_wr32(sp, r12);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = func_003592c4(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003590c4, 104)
extern "C" u32 func_003590c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r5 = 0x47384cu;
    r4 = _cfg_rd32((sp + 0x1cu));
    r12 = _cfg_rd32((sp + 0x18u));
    r5 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003590f8; }
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r12);
    r0 = func_003597f8(r0, r1, r2, r3);
L_003590f0:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003590f8:;
    r5 = 0x473848u;
    r5 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (Z) { goto L_003590f0; }
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r12);
    r0 = func_00359380(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359220, 104)
extern "C" u32 func_00359220(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r6 = 0x47384cu;
    r12 = _cfg_rd32((sp + 0x20u));
    { u32 _a = (sp + 0x24u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359254; }
    _cfg_wr32(sp, r12);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = func_003598c0(r0, r1, r2, r3);
L_0035924c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00359254:;
    r6 = 0x473848u;
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (Z) { goto L_0035924c; }
    _cfg_wr32(sp, r12);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = func_00359448(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035f984, 104)
extern "C" u32 __h18_lift_0035f984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035f984");
extern "C" u32 __h18_lift_0035f984(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r7 = r1;
    r9 = r0;
    r0 = (sp) + (0x30u);
    r8 = r2;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r5 = r3;
    r0 = __h18_call_00237ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0d018u; }
    if (Z) { goto L_0035f9e0; }
    r0 = r9;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r12 = (sp) + (0x8u);
    r1 = (r0) + (0x1u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r3 = r8;
    r2 = r7;
    r0 = r9;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_0035fb6c(r0, r1, r2, r3);
L_0035f9e0:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x003769cc, 104)
extern "C" u32 func_003769cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_00376a28; }
L_003769e4:;
    r0 = (r5) + ((r4 << 4u));
    r0 = (r0) + (0x8u);
    r1 = r5;
    r0 = func_0037bb60(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003769e4; }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x55u), r1);
    _cfg_wr8((r5 + 0x54u), r0);
    _cfg_wr32((r5 + 0x4u), r0);
    s[0] = 0x3f800000u;
    s[1] = 0x0u;
    r0 = (r5) + (0x4cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r5 + 0x48u), s[0]);
L_00376a28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e420, 104)
extern "C" u32 func_0037e420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = engine_func_0037e8cc(r0, r1, r2, r3);
    r5 = 0x0u;
    s[0] = 0x3f800000u;
    _cfg_wr8((r4 + 0x5du), r5);
    r0 = 0x40u;
    _cfg_wr32((r4 + 0x60u), s[0]);
    _cfg_wr8((r4 + 0x5eu), r0);
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0x64u), r5);
    _cfg_wr32((r4 + 0x6cu), r1);
    _cfg_wr32((r4 + 0x68u), r5);
    _cfg_wr32((r4 + 0x88u), s[0]);
    _cfg_wr8((r4 + 0x91u), r0);
    _cfg_wr8((r4 + 0x92u), r5);
    _cfg_wr8((r4 + 0x94u), r5);
    r0 = 0x7fu;
    _cfg_wr8((r4 + 0x95u), r5);
    _cfg_wr8((r4 + 0x93u), r0);
    r0 = (r4) + (0x78u);
    r0 = func_002a49d0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5cu), r5);
    _cfg_wr32((r4 + 0x98u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad0d4, 104)
extern "C" u32 script_vm_func_003ad0d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x43d9e0u;
    r0 = _cfg_rd8((r5 + 0x1u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r5 + 0x1u), r0);
    if (!Z && (N == V)) { goto L_003ad134; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r1 = 0x1u; }
    if (N == V) { r0 = script_vm_func_00295b9c(r0, r1, r2, r3); }
    r4 = 0x0u;
L_003ad10c:;
    r1 = r4;
    r0 = 0x22u;
    r0 = script_vm_func_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003ad10c; }
    r0 = 0x22u;
    r0 = engine_func_002aea7c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x1u), r0);
L_003ad134:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6268, 104)
extern "C" u32 func_003f6268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = 0x44e960u;
    r4 = r1;
    r5 = r2;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003f62c8; }
    r0 = 0x28u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f62c8; }
    r1 = 0x0u;
    r2 = (r0) + (0x18u);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    _cfg_wr32(r6, r0);
    r0 = 0x1u;
L_003f62c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031bb88, 108)
extern "C" u32 __h18_lift_0031bb88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031bb88");
extern "C" u32 __h18_lift_0031bb88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44ea80u;
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = __h18_call_002f2a5c(r0, r1, r2, r3);
    r0 = 0x44f858u;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00246a4c(r0, r1, r2, r3);
    r1 = (r0) + (0x9cu);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = __h18_call_002f2e3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { r0 = 0x200001u; }
    if (!Z) { goto L_0031bbe4; }
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = __h18_call_00250368(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x44u), r0);
L_0031bbe4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003369f8, 108)
extern "C" u32 func_003369f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x434290u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = engine_func_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_00336a54; }
    r4 = 0x435d18u;
    r0 = _cfg_rd32(r4);
    r0 = func_00240618(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336a54; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = func_003da0b4(r0, r1, r2, r3); }
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x4000u);
    _cfg_wr32((r0 + 0x634u), r1);
    r0 = nn_sdk_func_002273ac(r0, r1, r2, r3);
    r0 = 0x1u;
L_00336a54:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a2e4, 108)
extern "C" u32 func_0035a2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r2, 0x2fu, N, Z, C, V);
    if (!Z) { r0 = 0xe0e046c9u; }
    if (!Z) { goto L_0035a348; }
    r2 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r2, 0x2fu, N, Z, C, V);
    if (!Z) { goto L_0035a310; }
L_0035a300:;
    r1 = (r1) + (0x2u);
    r2 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r2, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0035a300; }
L_0035a310:;
    r3 = (r0) + (0x4u);
    r2 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r1, 0x2fu, N, Z, C, V);
    if (!Z) { goto L_0035a344; }
L_0035a32c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x2u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0035a32c; }
L_0035a344:;
    r0 = 0x0u;
L_0035a348:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bcf8, 108)
extern "C" u32 __h18_lift_0035bcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bcf8");
extern "C" u32 __h18_lift_0035bcf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r2);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_0035bd5c; }
    r3 = _cfg_rd32((r0 + 0xcu));
    r2 = (r3) + ((r2 << 1u));
    r2 = _cfg_rd16(r2);
    r3 = (r2) - (0x20u);
    (void)_cfg_sub_f(r3, 0x5eu, N, Z, C, V);
    if (C && !Z) { goto L_0035bd54; }
    r3 = 0x472f78u;
    r2 = (r3) + ((r2 << 3u));
    r3 = _cfg_rd32((r2 - 0xfcu));
    r2 = _cfg_rd32((r2 - 0x100u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r3, 1u));
    if (Z) { goto L_0035bd4c; }
    r3 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + r3));
L_0035bd4c:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0035bd54:;
    /* nop/hint */
    return __h18_call_0035c00c(r0, r1, r2, r3);
L_0035bd5c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036224c, 108)
extern "C" u32 __h18_lift_0036224c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036224c");
extern "C" u32 __h18_lift_0036224c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420c3cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x18u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362284; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362284:;
    r4 = (r4) - (0x10u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003622ac; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003622ac:;
    r0 = (r4) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036a2a4, 108)
extern "C" u32 __h18_lift_0036a2a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a2a4");
extern "C" u32 __h18_lift_0036a2a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x1b8u));
    r4 = r0;
    r0 = 0x421128u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_0036a2d0; }
    r0 = _cfg_rd32((r4 + 0x1b4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036a2d0:;
    r0 = 0x0u;
    r1 = r0;
L_0036a2d8:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r2 << 2u));
    r3 = _cfg_rd32((r2 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x10u), r1); }
    r2 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0xe4u), r1);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32((r2 + 0xe8u), r1);
    if (N != V) { goto L_0036a2d8; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00372e7c, 108)
extern "C" u32 __h18_lift_00372e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372e7c");
extern "C" u32 __h18_lift_00372e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x42149cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x40u);
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372eb4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372eb4:;
    r0 = _cfg_rd32((r4 - 0x28u));
    _cfg_wr32((r4 - 0x24u), r0);
    { u32 _a = (r4 - 0x2cu); u32 _wb = (r4 - 0x2cu); r0 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372edc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372edc:;
    r0 = (r4) - (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377384, 108)
extern "C" u32 ui_func_00377384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4215d4u;
    r3 = (r0) + (0x10u);
    r12 = (r0) + (0x18u);
    r2 = (r1) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x0u;
    r1 = (r0) + (0xcu);
    _cfg_wr32((r0 + 0x8u), r2);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = 0x4ea4b4u;
    _cfg_wr32((r0 + 0x14u), r3);
    r3 = 0x20u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r0) + (0x20u);
    s[0] = 0x3f666666u;
    s[1] = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x28u), r2);
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr8((r0 + 0x38u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00397730, 108)
extern "C" u32 script_vm_func_00397730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x654u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00397798; }
    r1 = 0x2u;
    r0 = r4;
    r0 = shop_func_00297178(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039776c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x97u;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_0039776c:;
    r0 = _cfg_rd8s((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0039778c; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_0039778c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x95u;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_0039778c:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x96u;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_00397798:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c7eac, 108)
extern "C" u32 script_vm_func_003c7eac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    s[0] = 0x0u;
    r4 = r1;
    _cfg_wr32((r0 + 0x98u), s[0]);
    _cfg_wr32((r0 + 0x94u), s[0]);
    _cfg_wr32((r0 + 0x90u), s[0]);
    r0 = (~(0x0u));
    _cfg_wr16((r5 + 0x8cu), r0);
    r0 = _cfg_rd32((r1 + 0x13cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x140u)); }
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N == V) { goto L_003c7f04; }
    r2 = 0x0u;
    r1 = (r4) + (0xc8u);
    r0 = r4;
    r0 = battle_func_0027de94(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0xe7u));
    r1 = _cfg_rd8s((r4 + 0xe8u));
    r2 = (r4) + (0x13cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_003c7f04:;
    r4 = (r4) + (0x13cu);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    { u32 _a = (r5 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d6120, 108)
extern "C" u32 engine_func_003d6120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32(r0, s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d8a60, 108)
extern "C" u32 func_003d8a60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4342c8u;
    r12 = _cfg_rd32((r3 + 0x28u));
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (N != V) { goto L_003d8a78; }
    r0 = _cfg_rd32(r3);
    return func_003d6eb4(r0, r1, r2, r3);
L_003d8a78:;
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x1c4u);
    r12 = (r0) + (0x6f0u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r3 = (r0) + (0x400u);
    s[0] = 0x0u;
    r3 = (r3) + (0x2e4u);
    _cfg_wr32((r3 + 0x8u), s[0]);
    _cfg_wr32((r3 + 0x4u), s[0]);
    _cfg_wr32(r3, s[0]);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x6f8u), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r0) + (0x400u);
    r0 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) + (0x234u);
    r0 = (r0) | (0x2000u);
    _cfg_wr32(r1, r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6f4c, 108)
extern "C" u32 __h18_lift_003e6f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6f4c");
extern "C" u32 __h18_lift_003e6f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = r2;
    r0 = __h18_call_0014d04c(r0, r1, r2, r3);
    r0 = __h18_call_003e6374(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_003e64f0(r0, r1, r2, r3);
    _cfg_wr32(r4, s[0]);
    r0 = r5;
    r0 = __h18_call_003e64cc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x9u), r0);
    r0 = r5;
    r0 = __h18_call_003e64a4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xau), r0);
    r3 = 0x2u;
    r2 = (r4) + (0xcu);
    r1 = (r4) + (0xbu);
    r0 = r5;
    r0 = __h18_call_003e6380(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_003e646c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x003f6794, 108)
extern "C" u32 engine_func_003f6794(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x4d4674u;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f67ec; }
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x34u), r1);
    r1 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((r4 + 0x34u), r0); }
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = 0x4d4674u;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f67ec:;
    r0 = 0x4d4674u;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033f9bc, 112)
extern "C" u32 script_vm_func_0033f9bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x43e3b0u;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r12 = 0x7fau; }
    if (Z) { r2 = (r4) + (0x18u); }
    if (!Z) { goto L_0033fa14; }
L_0033f9d8:;
    r0 = (r2) + ((r1 << 4u));
    r3 = _cfg_rd16s((r0 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033f9fc; }
    r3 = r1;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    _cfg_wr16((r0 + 0xeu), r3);
    if (!Z && (N == V)) { goto L_0033f9d8; }
L_0033f9fc:;
    _cfg_wr32(r4, r1);
    r3 = 0x1e15ccu;
    r0 = 0x43e3c8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x10u;
    return func_0027f3d4(r0, r1, r2, r3);
L_0033fa14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003550f0, 112)
extern "C" u32 __h18_lift_003550f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003550f0");
extern "C" u32 __h18_lift_003550f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r3 = 0x0u;
    r2 = 0x1u;
    _cfg_wr16((sp + 0x2u), r3);
    _cfg_wr8(sp, r2);
    _cfg_wr8((sp + 0x1u), r3);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_002bbcdc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00356b98(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0035514c; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0xdcu, N, Z, C, V);
    if (N != V) { goto L_0035514c; }
    (void)_cfg_sub_f(r1, 0xe5u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xc8804482u; }
L_0035514c:;
    sp = (sp) + (0x14u);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003561b0, 112)
extern "C" u32 func_003561b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[292];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 292));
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
    sp = (sp) - (0x1cu);
    r7 = r2;
    r8 = r3;
    r4 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r4, 0x200u, N, Z, C, V);
    if (C && !Z) { r0 = 0xe0e046bfu; }
    if (C && !Z) { goto L_00356214; }
    { u32 _b = r1;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r11 = 0x0u;
    { u32 _a = (r0 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r5 = r2;
    r6 = r3;
    r0 = nn_sdk_func_00239f84(r0, r1, r2, r3);
    r2 = r5;
    r5 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x18u), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r5 = (sp) + (0x10u);
    r3 = r6;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = r11;
    r0 = (sp) + (0x18u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = func_00356930(r0, r1, r2, r3);
L_00356214:;
    sp = (sp) + (0x1cu);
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

extern "C" u32 __h18_call_00139c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139c9c"); // 0x00139c9c
// DECOMP_FUNC(0x0035a5a4, 112)
extern "C" u32 __h18_lift_0035a5a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a5a4");
extern "C" u32 __h18_lift_0035a5a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44e458u;
    r0 = _cfg_rd8s((r6 + 0x1u));
    r1 = _cfg_rd8s((r6 + 0x2u));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r5 = 0x4c6464u; }
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0035a604; }
L_0035a5c4:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0035a5c4; }
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a5f8; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_00139c9c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x1u), r0);
L_0035a5f8:;
    r1 = 0x1u;
    r0 = r1;
    _cfg_wr8((r6 + 0x2u), r1);
L_0035a604:;
    _cfg_wr8(r6, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0035ec28, 112)
extern "C" u32 func_0035ec28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r6 = r1;
    r7 = r2;
    r9 = r0;
    r8 = 0x417618u;
    r4 = 0x0u;
L_0035ec40:;
    r5 = (r8) + ((r4 << 3u));
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ec70; }
    r2 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (C && !Z) { goto L_0035ec70; }
    r0 = r9;
    r0 = crt_func_00100c90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0035ec84; }
L_0035ec70:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x84u, N, Z, C, V);
    if (N != V) { goto L_0035ec40; }
    r0 = 0x85u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035ec84:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r4) & (0xffu);
    _cfg_wr32(r7, r1);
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

// DECOMP_FUNC(0x003613d4, 112)
extern "C" u32 __h18_lift_003613d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003613d4");
extern "C" u32 __h18_lift_003613d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x407u;
    return __h18_call_00361b14(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037f770, 112)
extern "C" u32 __h18_lift_0037f770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f770");
extern "C" u32 __h18_lift_0037f770(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f798; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r5) + (0x50u);
    r0 = __h18_call_002b7770(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0xdu), r7);
L_0037f798:;
    r4 = 0x0u;
L_0037f79c:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037f7d0; }
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f7d0; }
    r0 = __h18_call_00235938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x80u));
    r1 = _cfg_rd32((r6 + 0x8cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x8cu), r7);
L_0037f7d0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037f79c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037f810, 112)
extern "C" u32 __h18_lift_0037f810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f810");
extern "C" u32 __h18_lift_0037f810(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r1 = _cfg_rd32((r4 + 0x84u));
    sp = (sp) - (0x10u);
    r0 = r2;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f874; }
    r1 = (r4) + (0xccu);
    _cfg_wr32(sp, r1);
    r1 = 0x4ea494u;
    r5 = (r0) + (0x1cu);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = 0x0u;
    r0 = __h18_call_00235924(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd8((r5 + 0x8u));
    r1 = sp;
    _cfg_wr8((sp + 0xcu), r0);
    { u32 _a = (r4 + 0x84u); u32 _wb = (r4 + 0x84u); r3 = _cfg_rd32(_a); r4 = _wb; }
    r0 = r6;
    r2 = _cfg_rd32((r4 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0xcu));
    _cfg_wr8((r5 + 0x8u), r0);
L_0037f874:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
