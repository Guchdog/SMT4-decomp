#include "camp/camp_main.h"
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


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_001893fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001893fc"); // 0x001893fc
extern "C" u32 __h18_call_001909b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001909b0"); // 0x001909b0
extern "C" u32 __h18_call_00191cf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00191cf4"); // 0x00191cf4
extern "C" u32 __h18_call_00196c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00196c70"); // 0x00196c70
extern "C" u32 __h18_call_00198fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00198fcc"); // 0x00198fcc
extern "C" u32 __h18_call_0019931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019931c"); // 0x0019931c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a14e4"); // 0x001a14e4
extern "C" u32 __h18_call_001e034c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001e034c"); // 0x001e034c
extern "C" u32 __h18_call_001ee97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ee97c"); // 0x001ee97c
extern "C" u32 __h18_call_001ee99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ee99c"); // 0x001ee99c
extern "C" u32 __h18_call_002013d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002013d4"); // 0x002013d4
extern "C" u32 __h18_call_002034ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002034ac"); // 0x002034ac
extern "C" u32 __h18_call_00210030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00210030"); // 0x00210030
extern "C" u32 __h18_call_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ccb0"); // 0x0028ccb0
extern "C" u32 __h18_call_0028cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd04"); // 0x0028cd04
extern "C" u32 __h18_call_0028cd5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetField2384"); // 0x0028cd5c
extern "C" u32 __h18_call_0028cd78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsInactiveOrState0"); // 0x0028cd78
extern "C" u32 __h18_call_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd9c"); // 0x0028cd9c
extern "C" u32 __h18_call_0028cde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cde4"); // 0x0028cde4
extern "C" u32 __h18_call_0028d090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d090"); // 0x0028d090
extern "C" u32 __h18_call_0028d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d1d4"); // 0x0028d1d4
extern "C" u32 __h18_call_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d260"); // 0x0028d260
extern "C" u32 __h18_call_0028d27c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d27c"); // 0x0028d27c
extern "C" u32 __h18_call_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d498"); // 0x0028d498
extern "C" u32 __h18_call_0028d4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d4f0"); // 0x0028d4f0
extern "C" u32 __h18_call_0028d58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d58c"); // 0x0028d58c
extern "C" u32 __h18_call_0028d5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d5b4"); // 0x0028d5b4
extern "C" u32 __h18_call_0028d5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d5c4"); // 0x0028d5c4
extern "C" u32 __h18_call_0028d838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d838"); // 0x0028d838
extern "C" u32 __h18_call_0028d850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028d850"); // 0x0028d850
extern "C" u32 __h18_call_0028dce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028dce4"); // 0x0028dce4
extern "C" u32 __h18_call_0028de4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028de4c"); // 0x0028de4c
extern "C" u32 __h18_call_0028ec44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec44"); // 0x0028ec44
extern "C" u32 __h18_call_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec78"); // 0x0028ec78
extern "C" u32 __h18_call_0028ec90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec90"); // 0x0028ec90
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_00293074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00293074"); // 0x00293074
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002931f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002931f0"); // 0x002931f0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00297e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297e30"); // 0x00297e30
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_00298a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298a74"); // 0x00298a74
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029b0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSubState"); // 0x0029b0e0
extern "C" u32 __h18_call_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc"); // 0x0029b0fc
extern "C" u32 __h18_call_0029b18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029b18c"); // 0x0029b18c
extern "C" u32 __h18_call_0029b310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029b310"); // 0x0029b310
extern "C" u32 __h18_call_0029b3cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Unite_Init"); // 0x0029b3cc
extern "C" u32 __h18_call_0029ba58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ba58"); // 0x0029ba58
extern "C" u32 __h18_call_0029bb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bb8c"); // 0x0029bb8c
extern "C" u32 __h18_call_0029bc1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bc1c"); // 0x0029bc1c
extern "C" u32 __h18_call_0029bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_Init"); // 0x0029bc38
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_0029be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029be68"); // 0x0029be68
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Close"); // 0x0029bfec
extern "C" u32 __h18_call_0029c084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c084"); // 0x0029c084
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c178"); // 0x0029c178
extern "C" u32 __h18_call_0029c360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c360"); // 0x0029c360
extern "C" u32 __h18_call_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c468"); // 0x0029c468
extern "C" u32 __h18_call_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c49c"); // 0x0029c49c
extern "C" u32 __h18_call_0029c538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c538"); // 0x0029c538
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c"); // 0x0029c68c
extern "C" u32 __h18_call_0029c6ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6ac"); // 0x0029c6ac
extern "C" u32 __h18_call_0029c6c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetFlag412"); // 0x0029c6c4
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_0029c70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState1"); // 0x0029c70c
extern "C" u32 __h18_call_0029c72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState2"); // 0x0029c72c
extern "C" u32 __h18_call_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c74c"); // 0x0029c74c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_0029c7c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c7c8"); // 0x0029c7c8
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cbec"); // 0x0029cbec
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029db40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db40"); // 0x0029db40
extern "C" u32 __h18_call_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db94"); // 0x0029db94
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029e01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e01c"); // 0x0029e01c
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e248"); // 0x0029e248
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2cc"); // 0x0029e2cc
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_0029e344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e344"); // 0x0029e344
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c"); // 0x0029e48c
extern "C" u32 __h18_call_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8"); // 0x0029e5c8
extern "C" u32 __h18_call_0029e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SortMenu_Init"); // 0x0029e63c
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029e990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e990"); // 0x0029e990
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029eb30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb30"); // 0x0029eb30
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029ed44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed44"); // 0x0029ed44
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029ee60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee60"); // 0x0029ee60
extern "C" u32 __h18_call_0029ef34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ef34"); // 0x0029ef34
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_0029f0cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0cc"); // 0x0029f0cc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_0029f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f878"); // 0x0029f878
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_0029fcac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fcac"); // 0x0029fcac
extern "C" u32 __h18_call_0029feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029feac"); // 0x0029feac
extern "C" u32 __h18_call_002a02c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a02c8"); // 0x002a02c8
extern "C" u32 __h18_call_002a043c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a043c"); // 0x002a043c
extern "C" u32 __h18_call_002a05fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a05fc"); // 0x002a05fc
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a06dc"); // 0x002a06dc
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a0de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0de8"); // 0x002a0de8
extern "C" u32 __h18_call_002a0ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0ea8"); // 0x002a0ea8
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b8794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8794"); // 0x002b8794
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b90a8"); // 0x002b90a8
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002ce234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ce234"); // 0x002ce234
extern "C" u32 __h18_call_002cf754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf754"); // 0x002cf754
extern "C" u32 __h18_call_002d9654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d9654"); // 0x002d9654
extern "C" u32 __h18_call_002e315c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("UniteEffect_Init"); // 0x002e315c
extern "C" u32 __h18_call_002e32b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e32b4"); // 0x002e32b4
extern "C" u32 __h18_call_002fecc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fecc0"); // 0x002fecc0
extern "C" u32 __h18_call_00338e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00338e08"); // 0x00338e08
extern "C" u32 __h18_call_00338e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338e6c"); // 0x00338e6c
extern "C" u32 __h18_call_003c31b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c31b4"); // 0x003c31b4
extern "C" u32 __h18_call_003c8ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8ba8"); // 0x003c8ba8
extern "C" u32 __h18_call_003c8df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8df4"); // 0x003c8df4


namespace smt4::camp {

//
void Camp_MainProc_Decompiled(void* task_ctx) {
    (void)task_ctx;
    // Master Demonica Camp menu state machine:
    // 1. Manages Demonica visor OS animations and tab switches:
    //    - Items (Healing, Attack, Incense, Key Items, Relics)
    //    - Skills (Flynn & Demon skill inspection, affinity icons)
    //    - Gauntlet Apps (Stat bonuses, fusion enhancements, scout perks)
    //    - Party (Stock order, summoning/returning demons, whispering)
    //    - Quests (Main Quests, Challenge Quests, delivery checklists)
    //    - System (Save, Load, Game Settings, Difficulty)
    // 2. Polls Nintendo 3DS touch coordinates, Circle Pad / D-Pad navigation,
    //    and L/R trigger page flips.
    // 3. Dispatches transitions into Cathedral of Shadows (Unite) and Compendium (Bible).
}

//
void Camp_DrawStereoViews_Decompiled(void* task_ctx) {
    (void)task_ctx;
    // Dual-screen stereoscopic Demonica UI rendering pipeline:
    // 1. Upper stereoscopic 3D LCD (800x240, 400px per eye):
    //    - Left-eye & Right-eye holographic HUD passes with parallax offset
    //    - Real-time 3D demon portrait models and idle breathing animations
    //    - HP / MP status gauges and elemental affinity resistance grids
    // 2. Lower touchscreen LCD (320x240):
    //    - Interactive tab buttons with press states
    //    - Scrolling inventory item lists with description panes
    //    - Party formation quick-summon demon slots
}
// DECOMP_FUNC(0x0017fe9c, 27308)


//
extern "C" u32 __h18_lift_0017fe9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_MainProc");
extern "C" u32 __h18_lift_0017fe9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[4800];
    _cfg_zero_sp(sp_buf, 4800u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 4800));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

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
    r6 = 0x43dd68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1240u);
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r9 = 0x0u;
    r5 = (r0) + (0x1cu);
    r11 = r9;
    r8 = r9;
    r0 = (r4) + (0x24u);
    _cfg_wr8((sp + 0x604u), r9);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xb0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x13cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x254u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r6 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0017ff98; }
    r0 = _cfg_rd8((r6 + 0x430u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0017ff98; }
    r0 = _cfg_rd32((r6 + 0x42cu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0017ff98; }
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0017ff98; }
    r0 = _cfg_rd32((r6 + 0x434u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_0017ff44; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_0017ff44; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (!Z) { goto L_0017ff64; }
L_0017ff44:;
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_0017ff64:;
    r0 = _cfg_rd32((r6 + 0x434u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_002a0f68(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x478u));
    r7 = (r6) + (0x400u);
    r7 = (r7) + (0x78u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r6 + 0x430u), r9);
    if (N != V) { goto L_0017ff98; }
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32(r7, r0);
L_0017ff98:;
    r0 = _cfg_rd32((r4 + 0x400u));
    r6 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V); }
    if (Z) { goto L_00180174; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V); }
    if (Z) { goto L_00180174; }
    r7 = (r4) + (0x9400u);
    r7 = (r7) + (0x1d8u);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0017ffec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001800e4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002a0de8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00180174;
L_0017ffec:;
    r0 = (r4) + (0x9400u);
    r0 = (r0) + (0x1c8u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180174; }
    r10 = (r4) + (0x9400u);
    r10 = (r10) + (0x1ccu);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180174; }
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180174; }
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180074; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180074; }
    r1 = 0x0u;
    r0 = (0x180068u) + (0x380u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
L_00180074:;
    r0 = 0x95d0u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0xau;
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = 0x1000067u;
    r2 = 0x3cu;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x47cu), r0);
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002013d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00180174;
L_001800e4:;
    r10 = (r4) + (0x9400u);
    r10 = (r10) + (0x1dcu);
    r0 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r0, 0x1e0u, N, Z, C, V);
    if (N != V) { goto L_00180160; }
    r0 = 0x95c8u;
    s[16] = 0x42700000u;
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00210030(r0, r1, r2, r3);
    r0 = 0x95ccu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_00210030(r0, r1, r2, r3); }
    r0 = 0x95d0u;
    s[2] = s[16];
    r0 = _cfg_rd32((r0 + r4));
    r7 = _cfg_rd32((r0 + 0x4u));
    r1 = (r7) + (0x44u);
    r0 = _cfg_rd32((r7 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x38u));
    r1 = 0x3cu;
    _cfg_wr32((r7 + 0x3cu), r0);
    _cfg_wr32((r7 + 0x38u), s[0]);
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x58u), r0);
    _cfg_wr32(r10, r1);
L_00180160:;
    /* nop/hint */
    r0 = __h18_call_002a0de8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r10, r0);
L_00180174:;
    r1 = _cfg_rd32((r4 + 0x5bcu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x5bcu), r1);
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_001801ec; }
    r1 = 0x9450u;
    r1 = _cfg_rd8((r1 + r4));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r5 + 0x13u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001801ec; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001801dc; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x9450u;
    _cfg_wr8((r0 + r4), r9);
    _cfg_wr32((r4 + 0x5b4u), r9);
L_001801dc:;
    sp = (sp) + (0x1240u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001801ec:;
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00180288; case 1u: goto L_00186928; case 2u: goto L_00186928; case 3u: goto L_001805a4; case 4u: goto L_001808a4; case 5u: goto L_001808e4; case 6u: goto L_001813d4; case 7u: goto L_00186928; case 8u: goto L_001834cc; case 9u: goto L_00181ba4; case 10u: goto L_00181bc0; case 11u: goto L_00181c58; case 12u: goto L_00182298; case 13u: goto L_001822ec; case 14u: goto L_00183418; case 15u: goto L_001834e8; case 16u: goto L_00183c2c; case 17u: goto L_00183d54; case 18u: goto L_00183dfc; case 19u: goto L_00183e50; case 20u: goto L_00186928; case 21u: goto L_001843a4; case 22u: goto L_00184404; case 23u: goto L_0018489c; case 24u: goto L_0018493c; case 25u: goto L_00186928; case 26u: goto L_001849d0; case 27u: goto L_00185160; case 28u: goto L_00185ea4; case 29u: goto L_00185ed0; case 30u: goto L_0018608c; case 31u: goto L_001863ec; case 32u: goto L_00186408; case 33u: goto L_0018686c; case 34u: goto L_00186340; case 35u: goto L_001863c0; default: break; } }
    goto L_00186928;
L_00180288:;
    r0 = _cfg_rd8((r4 + 0x420u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001802d8; }
    r0 = __h18_call_002a043c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a02c8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
L_001802d8:;
    r0 = _cfg_rd8((r4 + 0x420u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001803d4; }
    r1 = (r4) + (0x9000u);
    r0 = _cfg_rd32(r4);
    r1 = (r1) + (0x33cu);
    r0 = __h18_call_0029fcac(r0, r1, r2, r3);
    r8 = (r4) + (0x9300u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r8 + 0x38u), r0);
    if (Z) { goto L_001803d4; }
    r1 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0018041c; }
    if (Z || (N != V)) { goto L_001803d4; }
    r5 = 0x1u;
    r1 = r0;
    r0 = (r4) + (0x9000u);
    r3 = r5;
    r2 = 0xau;
    r0 = (r0) + (0x270u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = (r4) + (0x9000u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r1 = _cfg_rd16((r8 + 0x38u));
    r3 = 0x4u;
    r2 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r6 = (r4) + (0x6000u);
    r6 = (r6) + (0x670u);
    r5 = 0x0u;
    _cfg_wr32(r6, r9);
    r0 = _cfg_rd16((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001803ac; }
L_00180374:;
    r0 = 0x933cu;
    r7 = (r4) + ((r5 << 1u));
    r0 = _cfg_rd16((r0 + r7));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x1au));
    r0 = 0x6278u;
    r5 = (r5) + (0x1u);
    _cfg_wr16((r0 + r7), r1);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd16((r8 + 0x38u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00180374; }
L_001803ac:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x1au;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00191cf4(r0, r1, r2, r3);
L_001803d4:;
    r0 = _cfg_rd8((r4 + 0x420u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0018047c; }
    goto L_0018043c;
L_0018041c:;
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001803d4;
L_0018043c:;
    r0 = (r4) + (0x9400u);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x38u), r9);
    _cfg_wr32((r0 + 0x3cu), r9);
    _cfg_wr32((r0 + 0x40u), r9);
    _cfg_wr32((r0 + 0x44u), r9);
    _cfg_wr32((r0 + 0x48u), r9);
    _cfg_wr32((r0 + 0x4cu), r9);
    r0 = 0x2u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r2 = 0x9460u;
    r0 = 0x1u;
    r1 = (~(0x0u));
    r3 = (r2) - ((r0 << 4u));
    _cfg_wr32((r2 + r4), r1);
    _cfg_wr8((r3 + r4), r0);
L_0018047c:;
    r0 = _cfg_rd8((r4 + 0x420u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { r6 = r7; }
    if (!Z) { goto L_0018055c; }
L_00180490:;
    r1 = 0x1u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!C || Z) { goto L_00180500; }
L_001804c0:;
    r3 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!Z) { goto L_0018056c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00180500; }
    r0 = _cfg_rd16((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001804f0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180500; }
L_001804f0:;
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x9400u);
    r7 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x68u), r6);
L_00180500:;
    r0 = (r6) + (0x1u);
    r6 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x50u, N, Z, C, V);
    if (!C) { goto L_00180490; }
    r0 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r4) + (0x9400u);
    r2 = 0xau;
    r1 = r7;
    r0 = (r0) + (0x108u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
L_0018055c:;
    r0 = _cfg_rd8((r4 + 0x420u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    goto L_00180580;
L_0018056c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r5 = (r5) + (0x40u);
    if (C && !Z) { goto L_001804c0; }
    goto L_00180500;
L_00180580:;
    r1 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001805a4:;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r5 = r0;
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0x1c8u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00180630; }
L_001805dc:;
    r1 = (r5) + (0x2eu);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_001805dc; }
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f1u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f2u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_00180630:;
    /* nop/hint */
    r0 = __h18_call_002d9654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001806b4; }
    r0 = __h18_call_002034ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001806b4; }
    r0 = 0x4u;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (~(0x0u));
L_00180670:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_00180670; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
L_001806b4:;
    r0 = _cfg_rd8((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9eu, N, Z, C, V);
    if (Z) { r0 = 0x5cu; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r1 = 0x1f0u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r6 + 0x74u));
    r1 = 0x1u;
    r3 = (sp) + (0x400u);
    r5 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x10u), r1);
    r3 = (r3) + (0x204u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r1 = r0;
    r2 = _cfg_rd16s((r6 + 0x72u));
    r0 = (r4) + (0x9400u);
    r0 = (r0) + (0x108u);
    _cfg_wr32(sp, r2);
    r2 = (r4) + (0x400u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r2 = (r2) + (0x38u);
    r5 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00180814; }
    r0 = r5;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9400u);
    r6 = _cfg_rd16((r0 + 0x68u));
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!C || Z) { goto L_00186928; }
L_001807b4:;
    r2 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z) { goto L_00180800; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00180800:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r5 = (r5) + (0x40u);
    if (C && !Z) { goto L_001807b4; }
    goto L_00186928;
L_00180814:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x24u;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (~(0x0u));
L_00180848:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_00180848; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001808a4:;
    /* nop/hint */
    r0 = __h18_call_002d9654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    goto L_00181bb8;
L_001808e4:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00186928; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0018099c; }
    r0 = 0x51u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r3 = 0x1u;
    r2 = 0x2du;
    r1 = 0x8u;
    r0 = 0x0u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r3 = 0x1u;
    r2 = 0x0u;
    r1 = r2;
    r0 = r3;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r2 = 0x0u;
    r3 = 0x1u;
    r1 = r2;
    r0 = 0x2u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xe8u);
    r7 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r7 = (r10) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r11 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r10 = r0;
    r0 = r11;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C) { r0 = (r7) + ((r7 << 3u)); }
    r1 = 0x323232ffu;
    if (!C) { r0 = (r10) + ((r0 << 4u)); }
    if (C) { r0 = r9; }
    if (!C) { r0 = (r0) + (0x40u); }
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_0018099c:;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r7 = r0;
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0x1c8u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r10 = (r4) + (0x400u); }
    if (Z) { r10 = (r10) + (0xe8u); }
    if (!Z) { goto L_00180a44; }
L_001809dc:;
    r0 = r10;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00180a14; }
    r1 = (r7) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_001809dc; }
L_00180a14:;
    r1 = 0x1f0u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1eeu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1efu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_00180a44:;
    r0 = (r4) + (0x9400u);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r0 = __h18_call_0029f0cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00180b38; }
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x460u);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00180b38; }
    r1 = (~(0x0u));
    _cfg_wr32(r0, r1);
    r1 = (r4) + (0x5b0u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { goto L_00180ab4; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0xcu;
    /* nop/hint */
    goto L_00180b34;
L_00180ab4:;
    r0 = _cfg_rd8((r5 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00180afc; }
    r7 = (r4) + (0x6000u);
    r7 = (r7) + (0x670u);
    r3 = 0x0u;
    r1 = _cfg_rd32(r7);
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x19u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00180b28;
L_00180afc:;
    r0 = 0x6670u;
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = _cfg_rd32((r0 + r4));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x5b4u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x19u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
L_00180b28:;
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x2u;
L_00180b34:;
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
L_00180b38:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180c48; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x5b0u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_00180c10; }
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00180b80; }
    r0 = _cfg_rd32((r0 + 0x434u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00180c10; }
L_00180b80:;
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0029ef34(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r7 = 0x0u;
    r10 = (~(0x0u));
L_00180bc0:;
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r10);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00180bc0; }
    _cfg_wr16((r6 + 0x76u), r10);
    _cfg_wr16((r6 + 0x72u), r10);
    _cfg_wr16((r6 + 0x74u), r10);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_00180cac;
L_00180c10:;
    r0 = _cfg_rd8((r5 + 0x13u));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00180c34; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x10u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5bcu), r9);
L_00180c34:;
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018137c;
L_00180c48:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180cb4; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = (~(0x0u));
    _cfg_wr16((r0 + 0x1cu), r1);
    _cfg_wr16((r0 + 0x1eu), r1);
    _cfg_wr16((r0 + 0x20u), r9);
    _cfg_wr16((r0 + 0x22u), r9);
    _cfg_wr16((r0 + 0x24u), r9);
    _cfg_wr16((r0 + 0x26u), r9);
    _cfg_wr16((r0 + 0x28u), r9);
    _cfg_wr16((r0 + 0x2au), r1);
    _cfg_wr8((r0 + 0x2fu), r9);
    _cfg_wr8((r0 + 0x30u), r9);
    _cfg_wr8((r0 + 0x31u), r1);
    _cfg_wr8((r0 + 0x32u), r9);
    _cfg_wr8((r0 + 0x33u), r9);
    r0 = __h18_call_002a043c(r0, r1, r2, r3);
    r8 = 0x1u;
    _cfg_wr32((r4 + 0x5b4u), r9);
    goto L_0018134c;
L_00180cac:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_0018137c;
L_00180cb4:;
    r1 = 0x1f0u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r6 + 0x74u));
    r2 = (sp) + (0x400u);
    r3 = (sp) + (0x4u);
    r10 = 0x1u;
    r2 = (r2) + (0x204u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x38u);
    r0 = _cfg_rd16s((r6 + 0x72u));
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xe8u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r7 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180d7c; }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r10;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop/hint */
    if (!C) { goto L_00180d5c; }
L_00180d54:;
    r0 = r9;
    goto L_00180d68;
L_00180d5c:;
    r0 = (r6) + ((r6 << 3u));
    r0 = (r7) + ((r0 << 4u));
    r0 = (r0) + (0x40u);
L_00180d68:;
    r1 = 0x323232ffu;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018137c;
L_00180d7c:;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00180de0; }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r10;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop/hint */
    if (!C) { goto L_00180d5c; }
    goto L_00180d54;
L_00180de0:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001812cc; }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r11 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r11;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (C) { r11 = (~(0x0u)); }
    if (C) { goto L_00180e4c; }
    r0 = (r6) + ((r6 << 3u));
    r11 = _cfg_rd8((r7 + (r0 << 4u)));
L_00180e4c:;
    r0 = r11;
    r0 = __h18_call_0029ee60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r11, 0xeu, N, Z, C, V);
    r7 = r0;
    _cfg_wr32((sp + 0x8u), r0);
    if (!C) { switch (r11) { case 0u: goto L_00180ea8; case 1u: goto L_00180ffc; case 2u: goto L_001810a0; case 3u: goto L_00181114; case 4u: goto L_0018118c; case 5u: goto L_001811c0; case 6u: goto L_001811fc; case 7u: goto L_00181210; case 8u: goto L_00181224; case 9u: goto L_00181238; case 10u: goto L_0018124c; case 11u: goto L_00181278; case 12u: goto L_001812a8; case 13u: goto L_00180f68; default: break; } }
    goto L_00181270;
L_00180ea8:;
    r6 = 0x0u;
L_00180eac:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00180f2c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r11 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180f2c; }
    r1 = 0x2u;
    r0 = r11;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180f2c; }
    r7 = (r7) + (0x1u);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r1 = _cfg_rd16s(r5);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x8u), r7); }
L_00180f2c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00180eac; }
L_00180f38:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = (r7) + (0x1u);
    r6 = r0;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = r6;
    goto L_0018110c;
L_00180f68:;
    r6 = 0x0u;
L_00180f6c:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00180fec; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r11 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180fec; }
    r1 = 0x2u;
    r0 = r11;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00180fec; }
    r7 = (r7) + (0x1u);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r1 = _cfg_rd16s((r5 + 0x2u));
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x8u), r7); }
L_00180fec:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00180f6c; }
    goto L_00180f38;
L_00180ffc:;
    r7 = (r4) + (0x1000u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = _cfg_rd32((r7 + 0x37cu));
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r10 = r0;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00181078; }
    r0 = _cfg_rd32((r7 + 0x37cu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00181078; }
L_00181044:;
    r2 = (r4) + ((r1 << 1u));
    r2 = (r2) + (0x500u);
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd16((r2 + 0xc0u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z) { goto L_00181070; }
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181078;
L_00181070:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00181044; }
L_00181078:;
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = (r4) + (0x254u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181270;
L_001810a0:;
    r7 = (r4) + (0x1000u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = _cfg_rd32((r7 + 0x380u));
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r10 = r0;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00181078; }
    r0 = _cfg_rd32((r7 + 0x380u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00181078; }
L_001810e8:;
    r2 = (r4) + ((r1 << 1u));
    r2 = (r2) + (0xf00u);
    r2 = _cfg_rd16((r2 + 0x22u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (Z) { goto L_00181170; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001810e8; }
    goto L_00181078;
L_0018110c:;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    goto L_00181078;
L_00181114:;
    r7 = (r4) + (0x1000u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = _cfg_rd32((r7 + 0x384u));
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r10 = r0;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00181078; }
    r0 = _cfg_rd32((r7 + 0x384u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00181078; }
L_0018115c:;
    r2 = (r4) + ((r1 << 1u));
    r2 = (r2) + (0xf00u);
    r2 = _cfg_rd16((r2 + 0x92u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z) { goto L_0018117c; }
L_00181170:;
    r1 = (r1) + (0x1u);
    r0 = r10;
    goto L_0018110c;
L_0018117c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0018115c; }
    goto L_00181078;
L_0018118c:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = 0x15u;
    r7 = r0;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001811f0; }
    goto L_00181078;
L_001811c0:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14cu);
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = 0x9u;
    r7 = r0;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00181078; }
L_001811f0:;
    r1 = (r6) + (0x1u);
    r0 = r7;
    goto L_0018110c;
L_001811fc:;
    r0 = _cfg_rd8((r5 + 0x13u));
    r8 = 0x1u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r5 + 0x13u), r0);
    goto L_00181270;
L_00181210:;
    r0 = _cfg_rd8((r5 + 0x14u));
    r8 = 0x1u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r5 + 0x14u), r0);
    goto L_00181270;
L_00181224:;
    r0 = _cfg_rd8((r5 + 0x17u));
    r8 = 0x1u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r5 + 0x17u), r0);
    goto L_00181270;
L_00181238:;
    r0 = _cfg_rd8((r5 + 0x16u));
    r8 = 0x1u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r5 + 0x16u), r0);
    goto L_00181270;
L_0018124c:;
    r0 = _cfg_rd8((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018129c; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x10u), r10);
    r0 = __h18_call_002a02c8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x9u;
L_0018126c:;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
L_00181270:;
    r0 = 0x100016du;
    goto L_00180cac;
L_00181278:;
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018129c; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x11u), r10);
    r0 = __h18_call_002a02c8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x9u;
    goto L_0018126c;
L_0018129c:;
    r1 = 0x1u;
    r0 = 0xau;
    goto L_0018126c;
L_001812a8:;
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018129c; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x12u), r10);
    r0 = __h18_call_002a02c8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x9u;
    goto L_0018126c;
L_001812cc:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018137c; }
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r7 = 0x0u;
    r10 = (~(0x0u));
L_00181308:;
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r10);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00181308; }
    _cfg_wr16((r6 + 0x76u), r10);
    _cfg_wr16((r6 + 0x72u), r10);
    _cfg_wr16((r6 + 0x74u), r10);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
L_0018134c:;
    r0 = 0x100016eu;
    goto L_00180cac;
L_0018137c:;
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
    r1 = 0x9450u;
    r0 = (~(0x0u));
    r3 = 0x1u;
    r2 = (r1) - ((r0 << 4u));
    _cfg_wr8((r1 + r4), r3);
    _cfg_wr32((r2 + r4), r0);
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x10u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5bcu), r9);
    /* nop/hint */
    goto L_00186928;
L_001813d4:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00186928; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r10 = 0x0u;
    if (!Z) { goto L_00181440; }
    r0 = 0x52u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r8 = (r4) + (0x400u);
    r7 = 0x0u;
    r8 = (r8) + (0x14cu);
L_00181400:;
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0018143c; }
    r1 = (r7) + (0x200u);
    r1 = (r1) + (0x2au);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V);
    _cfg_wr16((r1 + 0x4cu), r0);
    if (N != V) { goto L_00181400; }
L_0018143c:;
    r10 = 0x1u;
L_00181440:;
    r1 = 0x1f0u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r6 + 0x74u));
    r1 = 0x1u;
    _cfg_wr32((sp + 0x10u), r1);
    r3 = (sp) + (0x400u);
    r1 = (sp) + (0x4u);
    r3 = (r3) + (0x204u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = (r4) + (0x400u);
    r1 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r2) + (0x4cu);
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = (r4) + (0x400u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r0 = (r0) + (0x14cu);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00181afc; }
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00181afc; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00181a8c; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xe8u);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r7) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (C) { r11 = (~(0x0u)); }
    if (C) { goto L_00181528; }
    r0 = (r6) + ((r6 << 3u));
    r11 = _cfg_rd8((r7 + (r0 << 4u)));
L_00181528:;
    r0 = r11;
    r0 = __h18_call_0029ee60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, 0xeu, N, Z, C, V);
    r0 = (r0) + (r6);
    if (!C) { switch (r11) { case 0u: goto L_00181590; case 1u: goto L_00181738; case 2u: goto L_00181754; case 3u: goto L_001818ac; case 4u: goto L_001818c8; case 5u: goto L_001819e8; case 6u: goto L_001819f0; case 7u: goto L_001819f0; case 8u: goto L_001819f0; case 9u: goto L_001819f0; case 10u: goto L_001819f0; case 11u: goto L_001819f0; case 12u: goto L_001819f0; case 13u: goto L_00181664; default: break; } }
    goto L_001819f0;
L_00181590:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001815f4; }
    r8 = 0x0u;
    r0 = (r0) - (0x1u);
    r6 = r8;
    _cfg_wr32((sp + 0x4u), r0);
L_001815a8:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018161c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018161c; }
    goto L_00181604;
L_001815f4:;
    r0 = (~(0x0u));
    _cfg_wr16(r5, r0);
    _cfg_wr16((r5 + 0x4u), r9);
    goto L_001819f0;
L_00181604:;
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018162c; }
L_0018161c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001815a8; }
    goto L_001819f0;
L_0018162c:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { r8 = (r8) + (0x1u); }
    if (!Z) { goto L_0018161c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    _cfg_wr16(r5, r0);
    if (!Z) { r0 = _cfg_rd16((r7 + 0x46u)); }
    if (!Z) { _cfg_wr16((r5 + 0x4u), r0); }
    if (Z) { _cfg_wr16((r5 + 0x4u), r9); }
    goto L_001819f0;
L_00181664:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001816c8; }
    r8 = 0x0u;
    r0 = (r0) - (0x1u);
    r6 = r8;
    _cfg_wr32((sp + 0x4u), r0);
L_0018167c:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001816f0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001816f0; }
    goto L_001816d8;
L_001816c8:;
    r0 = (~(0x0u));
    _cfg_wr16((r5 + 0x2u), r0);
    _cfg_wr16((r5 + 0x6u), r9);
    goto L_001819f0;
L_001816d8:;
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00181700; }
L_001816f0:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018167c; }
    goto L_001819f0;
L_00181700:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { r8 = (r8) + (0x1u); }
    if (!Z) { goto L_001816f0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    _cfg_wr16((r5 + 0x2u), r0);
    if (!Z) { r0 = _cfg_rd16((r7 + 0x46u)); }
    if (!Z) { _cfg_wr16((r5 + 0x6u), r0); }
    if (Z) { _cfg_wr16((r5 + 0x6u), r9); }
    goto L_001819f0;
L_00181738:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001818a4; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x500u);
    r0 = _cfg_rd16((r0 + 0xbeu));
    _cfg_wr16((r5 + 0xau), r0);
    goto L_001819f0;
L_00181754:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r5 + 0x8u), r9); }
    if (Z) { goto L_00181770; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0xf00u);
    r0 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr16((r5 + 0x8u), r0);
L_00181770:;
    r8 = 0x0u;
    r6 = r8;
L_00181778:;
    r0 = _cfg_rd32(r4);
    r1 = r6;
    r0 = __h18_call_0029ed44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001817ec; }
    r0 = r6;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001817c4; }
    r0 = _cfg_rd16(r7);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001817ec; }
L_001817c4:;
    r0 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r7 + 0x2u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_001817ec; }
    r0 = _cfg_rd16(r7);
    r1 = (r4) + ((r8 << 1u));
    r1 = (r1) + (0x500u);
    r8 = (r8) + (0x1u);
    _cfg_wr16((r1 + 0xc0u), r0);
L_001817ec:;
    r0 = (r6) + (0x1u);
    r6 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x4b0u, N, Z, C, V);
    if (!C || Z) { goto L_00181778; }
    r3 = 0x1f643cu;
    r2 = 0x2u;
    r1 = r8;
    r0 = (r4) + (0x5c0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x137cu;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((r1 + r4), r8);
    if (Z || (N != V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_00181858; }
    r1 = (r8) & (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = _cfg_rd16((r5 + 0xau)); }
    if (Z || (N != V)) { goto L_00181858; }
L_00181838:;
    r3 = (r4) + ((r0 << 1u));
    r3 = (r3) + (0x500u);
    r3 = _cfg_rd16((r3 + 0xc0u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_0018189c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00181838; }
L_00181858:;
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    r0 = r1;
    if (N != V) { r1 = _cfg_rd16((r5 + 0xau)); }
    if (N == V) { goto L_0018189c; }
L_00181868:;
    r2 = (r4) + ((r0 << 1u));
    r2 = (r2) + (0x500u);
    r3 = _cfg_rd16((r2 + 0xc0u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { goto L_0018189c; }
    r2 = _cfg_rd16((r2 + 0xc2u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00181890; }
    r0 = (r0) + (0x1u);
    goto L_0018189c;
L_00181890:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00181868; }
L_0018189c:;
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001819f0; }
L_001818a4:;
    _cfg_wr16((r5 + 0xau), r9);
    goto L_001819f0;
L_001818ac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001819e0; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0xf00u);
    r0 = _cfg_rd16((r0 + 0x90u));
    _cfg_wr16((r5 + 0xcu), r0);
    goto L_001819f0;
L_001818c8:;
    r8 = 0x40333cu;
    r0 = (r0) - (0x1u);
    r7 = 0x0u;
    r6 = r7;
    _cfg_wr8((r5 + 0x15u), r0);
L_001818dc:;
    r0 = r6;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018193c; }
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_0018193c; }
    r1 = _cfg_rd8s((r5 + 0x15u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00181918; }
    r1 = _cfg_rd32((r8 + (r1 << 2u)));
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0018193c; }
L_00181918:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r0 = __h18_call_001a14e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018193c; }
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0xf00u);
    r7 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x92u), r6);
L_0018193c:;
    r0 = (r6) + (0x1u);
    r6 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x1f4u, N, Z, C, V);
    if (!C || Z) { goto L_001818dc; }
    r0 = 0x1384u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x0u; }
    _cfg_wr32((r0 + r4), r7);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00181994; }
    r1 = (r7) & (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = _cfg_rd16((r5 + 0xcu)); }
    if (Z || (N != V)) { goto L_00181994; }
L_00181974:;
    r3 = (r4) + ((r0 << 1u));
    r3 = (r3) + (0xf00u);
    r3 = _cfg_rd16((r3 + 0x92u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_001819d8; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00181974; }
L_00181994:;
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    r0 = r1;
    if (N != V) { r1 = _cfg_rd16((r5 + 0xcu)); }
    if (N == V) { goto L_001819d8; }
L_001819a4:;
    r2 = (r4) + ((r0 << 1u));
    r2 = (r2) + (0xf00u);
    r3 = _cfg_rd16((r2 + 0x92u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { goto L_001819d8; }
    r2 = _cfg_rd16((r2 + 0x94u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_001819cc; }
    r0 = (r0) + (0x1u);
    goto L_001819d8;
L_001819cc:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001819a4; }
L_001819d8:;
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001819f0; }
L_001819e0:;
    _cfg_wr16((r5 + 0xcu), r9);
    goto L_001819f0;
L_001819e8:;
    r0 = (r0) - (0x1u);
    _cfg_wr16((r5 + 0xeu), r0);
L_001819f0:;
    r0 = r11;
    r0 = __h18_call_0029ee60(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00181a3c; }
    r2 = 0x9450u;
    r0 = (~(0x0u));
    r1 = 0x1u;
    r3 = (r2) - ((r0 << 4u));
    _cfg_wr8((r2 + r4), r1);
    _cfg_wr32((r3 + r4), r0);
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00181a3c; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x10u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5bcu), r9);
L_00181a3c:;
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = (r4) + (0x254u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r6 = (~(0x0u));
L_00181a60:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x4cu), r6); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00181a60; }
    r0 = 0x100016du;
    goto L_00181af0;
L_00181a8c:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00181af4; }
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = (r4) + (0x254u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r6 = (~(0x0u));
L_00181ac8:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x4cu), r6); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00181ac8; }
    r0 = 0x100016eu;
L_00181af0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_00181af4:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
L_00181afc:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xe8u);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r6) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (C) { r5 = (~(0x0u)); }
    if (C) { goto L_00181b54; }
    r0 = (r5) + ((r5 << 3u));
    r5 = _cfg_rd8((r6 + (r0 << 4u)));
L_00181b54:;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    r0 = (r0) + (r6);
    if (!Z) { goto L_00186928; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00181b8c; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0xf00u);
    r0 = _cfg_rd16((r0 + 0x90u));
    goto L_00183668;
L_00181b8c:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00181ba4:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00186928; }
L_00181bb0:;
    r1 = 0x1u;
    r0 = 0x5u;
L_00181bb8:;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    goto L_00186928;
L_00181bc0:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00186928; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xe8u);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r7) + (r0);
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_00181c44; }
    r0 = (r6) + ((r6 << 3u));
    r0 = _cfg_rd8((r7 + (r0 << 4u)));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x10u), r9); }
    if (Z) { goto L_00181c44; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x11u), r9); }
    if (Z) { goto L_00181c44; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x12u), r9); }
L_00181c44:;
    r0 = 0x1u;
    r0 = __h18_call_002a02c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181bb0;
L_00181c58:;
    r8 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r7 = r0;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00181d38; }
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_00181c94:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00181ca8; }
    r0 = _cfg_rd8((r6 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00181dc0; }
L_00181ca8:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r4) + (0x6000u); }
    if (!Z) { r10 = (r10) + (0x1b0u); }
    if (Z) { r10 = (r4) + (0x6000u); }
    if (Z) { r10 = (r10) + (0x214u); }
    if (Z) { goto L_00181d54; }
L_00181cc8:;
    r0 = r10;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00181d00; }
    r1 = (r7) + (0x2eu);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0xau, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00181cc8; }
L_00181d00:;
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f1u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f2u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
    /* nop/hint */
    goto L_00181dbc;
L_00181d38:;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    goto L_00181c94;
L_00181d54:;
    r0 = r10;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00181d8c; }
    r1 = (r7) + (0xe3u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00181d54; }
L_00181d8c:;
    r1 = 0x1f9u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f8u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f7u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_00181dbc:;
    _cfg_wr8((r4 + 0x480u), r9);
L_00181dc0:;
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0029ef34(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029f0cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00181ea0; }
    r1 = 0x1f9u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd16s((r6 + 0x74u));
    r0 = 0x1u;
    r3 = (sp) + (0x400u);
    r3 = (r3) + (0x204u);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x38u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x214u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r7 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00181e64; }
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00181e94; }
L_00181e64:;
    r0 = r7;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r9 = r0;
    r0 = r7;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r9) + (r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x1b0u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181f38;
L_00181e94:;
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00181f7c; }
L_00181ea0:;
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd16s((r6 + 0x74u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x10u), r0);
    r3 = (sp) + (0x400u);
    r0 = (sp) + (0x4u);
    r3 = (r3) + (0x204u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = (r4) + (0x400u);
    r0 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r2) + (0x38u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x1b0u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r7 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00181f14; }
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00181f7c; }
L_00181f14:;
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r9 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r9) + (r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x214u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
L_00181f38:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
L_00181f40:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r5 = 0x0u;
    r7 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182270; }
L_00181f54:;
    r0 = (r4) + ((r5 << 1u));
    r1 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r1 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r1 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_00181f54; }
    goto L_00184e08;
L_00181f7c:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00182168; }
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x214u);
    r7 = r0;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r1 = _cfg_rd8((r5 + 0x18u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r8 = _cfg_rd16((r0 + 0x78u));
    if (Z) { goto L_00181ffc; }
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x1b0u);
    r7 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    r8 = _cfg_rd16((r0 + 0x78u));
L_00181ffc:;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = (r4) + (0x6c00u);
    r1 = 0xbb8u;
    r0 = (r0) + (0xe2u);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r7 = (r4) + (0x7800u);
    r7 = (r7) + (0x9cu);
    r0 = 0x0u;
    _cfg_wr32(r7, r9);
    r1 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00182088; }
L_00182030:;
    r1 = (r4) + ((r0 << 3u));
    r12 = (r1) + (0x1000u);
    r12 = (r12) + (0x390u);
    r3 = 0x0u;
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r12 = (r12 << 15u);
    r1 = (r12) | ((r1 >> 17u));
    r12 = (r8) ^ ((r1 >> 17u));
    r1 = (r3) ^ (r3);
    r1 = (r1) | (r12); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00182078; }
    r1 = _cfg_rd32(r7);
    r1 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0x6c00u);
    _cfg_wr16((r1 + 0xe2u), r0);
    r1 = _cfg_rd32(r7);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r7, r1);
L_00182078:;
    r1 = _cfg_rd32((r4 + 0x5b4u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00182030; }
L_00182088:;
    /* nop/hint */
    r0 = __h18_call_00196c70(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0x17u));
    r2 = 0x5u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { _cfg_wr32(r7, r0); }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r0;
    r0 = (r4) + (0x6c00u);
    _cfg_wr32(sp, r9);
    r1 = _cfg_rd32(r7);
    r0 = (r0) + (0x7cu);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0x6ce0u;
    r1 = 0xdu;
    _cfg_wr8((r0 + r4), r9);
    _cfg_wr32((r4 + 0x40cu), r1);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r7 = (r4) + (0x6c00u);
    r1 = 0x1u;
    r0 = _cfg_rd8s((r7 + 0xe0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r7 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x418u), r0);
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182154; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x418u));
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
L_00182154:;
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181f40;
L_00182168:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001821a0; }
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_001821e8;
L_001821a0:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001821f0; }
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
L_001821e8:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_00181f40;
L_001821f0:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x11u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x31u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xcu;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00181f40;
L_00182270:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00182270; }
    goto L_00184e08;
L_00182298:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001822bc; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183494;
L_001822bc:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_00191cf4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0029ef34(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001822ec:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r11 = (r4) + (0x6c00u);
    r8 = r0;
    _cfg_wr32((sp + 0x24u), r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    _cfg_wr32((sp + 0x30u), r0);
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029e344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r7 = r0;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182510; }
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_00182378:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018238c; }
    r0 = _cfg_rd8((r6 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001824d0; }
L_0018238c:;
    r7 = 0x0u;
L_00182390:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001823cc; }
    r1 = (r7) + (0x100u);
    r1 = (r1) + (0x25u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x5u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00182390; }
L_001823cc:;
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f1u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f2u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
    r1 = 0x1feu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr16((r6 + 0x5cu), r0);
L_00182410:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001824cc; }
    r1 = (r7) + (0x100u);
    r1 = (r1) + (0x25u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = _cfg_rd16((r0 + 0x8u));
    r8 = _cfg_rd16((r0 + 0xau));
    r1 = 0x11au;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16((r0 + 0xau));
    r0 = _cfg_rd16((r0 + 0x8u));
    r1 = (r1) + (r8);
    r0 = (r0) + (r10);
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 2u));
    r1 = (r1) + (0x400u);
    _cfg_wr32((sp + 0x28u), r1);
    _cfg_wr16((r1 + 0x5eu), r0);
    r1 = 0x11bu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0xau));
    r1 = _cfg_rd16((r1 + 0x8u));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r0 = (r0) + (r8);
    r12 = (r1) + (r10);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = _cfg_rd16s(r2);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x5u, N, Z, C, V);
    _cfg_wr16((r1 + 0x60u), r0);
    if (N != V) { goto L_00182410; }
L_001824cc:;
    _cfg_wr8((r4 + 0x480u), r9);
L_001824d0:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182600; }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0018252c; }
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00182550;
L_00182510:;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    goto L_00182378;
L_0018252c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00182550; }
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00182550:;
    r0 = 0xdu;
    _cfg_wr32((r4 + 0x408u), r0);
    r1 = 0x0u;
    r0 = 0x1fu;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (~(0x0u));
L_0018256c:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0018256c; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x5cu), r7);
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = 0x0u;
L_001825c8:;
    r0 = (r4) + ((r5 << 2u));
    r6 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r6 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r6 + 0x5eu), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r0 = _cfg_rd16s((r6 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r6 + 0x60u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001825c8; }
    goto L_00186928;
L_00182600:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r10 = _cfg_rd16((r0 + 0xe2u));
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182658; }
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182658; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00182928;
L_00182658:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00182928; }
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00182720; }
    r0 = (r4) + ((r10 << 3u));
    r7 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = 0x0u;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = (r7) + (0x390u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r8 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { r0 = 0xcu; }
    if (!C) { r0 = __h18_call_0029e01c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x394u));
    r1 = _cfg_rd32((r7 + 0x390u));
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r1 = r8;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r7 = (r7) + (0x390u);
    r3 = r8;
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = 0x1u;
    r2 = (r0 >> 17u);
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_00182720:;
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00182830; }
    r0 = (r4) + ((r10 << 3u));
    r7 = (r0) + (0x1000u);
    r1 = 0x1u;
    r0 = _cfg_rd32((r7 + 0x390u));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_001827a8; }
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001827dc;
L_001827a8:;
    r1 = 0x3u;
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_001827cc; }
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001827dc;
L_001827cc:;
    r0 = (r0) & ~(0x8000u);
    r1 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
L_001827dc:;
    r0 = _cfg_rd32((r7 + 0x390u));
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00182818; }
    r0 = _cfg_rd32((r7 + 0x390u));
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r1 = r8;
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r3 = r8;
L_00182818:;
    r0 = _cfg_rd32((r7 + 0x390u));
    r1 = 0x1u;
    r2 = (r0 << 17u);
    r0 = 0x0u;
    r2 = (r2 >> 17u);
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_00182830:;
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00182910; }
    r0 = (r4) + ((r10 << 3u));
    r7 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r1 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2 << 30u);
    r0 = (r2) | ((r0 >> 2u));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_0018288c; }
    r0 = _cfg_rd32((r7 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001828bc;
L_0018288c:;
    r1 = 0x3u;
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    if (!Z) { goto L_001828b4; }
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001828bc;
L_001828b4:;
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
L_001828bc:;
    r0 = _cfg_rd32((r7 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (!Z) { goto L_001828f8; }
    r0 = _cfg_rd32((r7 + 0x390u));
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r1 = r8;
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r3 = r8;
L_001828f8:;
    r0 = _cfg_rd32((r7 + 0x390u));
    r1 = 0x1u;
    r0 = (r0 << 2u);
    r2 = (r0 >> 17u);
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_00182910:;
    r0 = _cfg_rd8s((r11 + 0xe0u));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_00182928:;
    r0 = _cfg_rd16s((r6 + 0x5cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { goto L_00182960; }
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182960; }
    r0 = 0x6ce0u;
    r1 = 0x1u;
    _cfg_wr32((sp + 0x14u), r1);
    _cfg_wr8((r0 + r4), r9);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
L_00182960:;
    r0 = _cfg_rd32((sp + 0x24u));
    r7 = 0x0u;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x6000u); }
    if (!Z && (N == V)) { r0 = (r0) + (0xce0u); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x8u), r0); }
    if (Z || (N != V)) { goto L_00182c5c; }
L_00182980:;
    r0 = (r4) + ((r7 << 2u));
    r8 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r8 + 0x5eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182aec; }
    r0 = _cfg_rd16s((r8 + 0x5eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { goto L_00182aec; }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = r7;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    /* nop/hint */
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r10);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x14u), r0); }
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = 0x3u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r2 = 0x0u;
    r10 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r10 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x28u), r2);
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00182a58; }
    r0 = (r0 << 17u);
    r3 = 0x0u;
    r0 = (r0 >> 17u);
    r2 = r3;
    r1 = 0x1u;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), r0);
L_00182a58:;
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x3u;
    r1 = (r1 << 30u);
    r1 = (r1) | ((r2 >> 2u));
    (void)_cfg_sub_f(r0, (r1 >> 30u), N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x28u)); }
    if (!Z) { goto L_00182aac; }
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(sp, r9);
    r3 = 0x0u;
    r2 = r3;
    r0 = _cfg_rd32(r0);
    r1 = 0x1u;
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x28u), r0);
L_00182aac:;
    _cfg_wr32((r4 + 0x418u), r0);
    r1 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182ac8; }
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
L_00182ac8:;
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00182aec; }
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr8(r1, r0);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
L_00182aec:;
    r0 = _cfg_rd16s((r8 + 0x60u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182c44; }
    r0 = _cfg_rd16s((r8 + 0x60u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { goto L_00182c44; }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = r7;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    /* nop/hint */
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x14u), r0); }
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r1 = 0x3u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r8 = 0x0u;
    r10 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r10 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00182bb8; }
    r0 = (r0 << 17u);
    r3 = 0x0u;
    r0 = (r0 >> 17u);
    r2 = r3;
    r1 = 0x1u;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r8 = r0;
L_00182bb8:;
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x3u;
    r1 = (r1 << 30u);
    r1 = (r1) | ((r2 >> 2u));
    (void)_cfg_sub_f(r0, (r1 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00182c00; }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32(sp, r9);
    r3 = 0x0u;
    r2 = r3;
    r0 = _cfg_rd32(r0);
    r1 = 0x1u;
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r8 = (r8) + (r0);
L_00182c00:;
    _cfg_wr32((r4 + 0x418u), r8);
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00182c1c; }
    r0 = (0x0u) - (r8);
    r1 = 0x0u;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
L_00182c1c:;
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00182c44; }
    r1 = 0x1u;
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = 0x2u;
    _cfg_wr8(r1, r0);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
L_00182c44:;
    r0 = _cfg_rd32((sp + 0x24u));
    r7 = (r7) + (0x1u);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00182980; }
L_00182c5c:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00183404; }
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r6 + 0x74u));
    r2 = (sp) + (0x400u);
    r7 = (sp) + (0x4u);
    r2 = (r2) + (0x204u);
    r12 = 0x1u;
    r3 = 0x0u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x38u);
    r0 = _cfg_rd16s((r6 + 0x72u));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00182cd4; }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182d58; }
L_00182cd4:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r6) + (r0);
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x14u), r0); }
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x418u), r0);
    r1 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183404; }
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182d58:;
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182db4; }
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r1 = _cfg_rd8((r11 + 0xe0u));
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0xce0u);
    r1 = (r1) - (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    if (N != V) { r1 = 0x2u; }
    if (N == V) { goto L_00182da0; }
L_00182d9c:;
    _cfg_wr8(r0, r1);
L_00182da0:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182db4:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182dfc; }
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r1 = _cfg_rd8((r11 + 0xe0u));
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0xce0u);
    r1 = (r1) + (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_00182da0; }
    goto L_00182d9c;
L_00182dfc:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00183284; }
    r7 = (r4) + ((r10 << 3u));
    r9 = (r7) + (0x1000u);
    r0 = _cfg_rd32((r9 + 0x394u));
    r1 = _cfg_rd32((r9 + 0x390u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) + (0x3cu);
    r12 = (r4) + (0x9000u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r12) + (0x10u);
    r8 = (r4) + (0x9000u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r7) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00182ea0; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182ea0:;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_00182edc; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182edc:;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00182f18; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182f18:;
    /* nop/hint */
    r0 = __h18_call_003c31b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00182f7c; }
    r0 = _cfg_rd32((r9 + 0x390u));
    r1 = 0x3u;
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00182f7c; }
    r2 = r0;
    r0 = _cfg_rd32((r9 + 0x394u));
    r0 = (r0 << 30u);
    r0 = (r0) | ((r2 >> 2u));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00182f7c; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183404;
L_00182f7c:;
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    r0 = (r5) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r10 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r10;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r10 = (sp) + (0x400u);
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r10 = (r10) + (0x20cu);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r5) + ((r0 << 3u));
    r5 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r5 + 0x390u));
    r1 = (r0 >> 30u);
    r0 = (r0 << 17u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0 >> 17u);
    if (Z) { goto L_00182ff0; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r1 = r10; }
    if (Z) { r0 = __h18_call_0029da10(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00183008;
L_00182ff0:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x604u;
    r0 = r10;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_00183008:;
    r0 = (r5) + (0x390u);
    r7 = (sp) + (0xc10u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 30u);
    r1 = (r1) | ((r0 >> 2u));
    r0 = (r0 << 2u);
    r1 = (r1 >> 30u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0 >> 17u);
    if (Z) { goto L_00183048; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { r0 = __h18_call_0029da10(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00183060;
L_00183048:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x604u;
    r0 = r7;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_00183060:;
    r5 = (r5) + (0x390u);
    r2 = r7;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = r10;
    r0 = (r0 >> 17u);
    r0 = __h18_call_001e034c(r0, r1, r2, r3);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0xe0u);
    r1 = 0xc0u;
    r10 = r0;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r5 = 0x0u;
L_00183098:;
    r0 = (r4) + ((r5 << 1u));
    r7 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r7 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001830e4; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001830e4; }
L_001830c4:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183124; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_001830c4; }
L_001830e4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00183098; }
    r5 = 0x0u;
L_001830f4:;
    r0 = (r4) + ((r5 << 1u));
    r7 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r7 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183164; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183138; }
    goto L_00183158;
L_00183124:;
    r1 = _cfg_rd16((r7 + 0x10u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_001830e4;
L_00183138:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183270; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00183138; }
L_00183158:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x60u, N, Z, C, V);
    if (N != V) { goto L_001830f4; }
L_00183164:;
    r0 = (r8) + (0xe8u);
    s[9] = _cfg_rd32((r8 + 0xe0u));
    s[8] = _cfg_rd32((r8 + 0xe4u));
    r2 = (r8) + (0x28u);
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
    r1 = 0x0u;
    r0 = r1;
    _cfg_wr32((r8 + 0x20u), s[9]);
    s[9] = _cfg_rd32((r8 + 0x108u));
    _cfg_wr32((r8 + 0x24u), s[8]);
    s[8] = _cfg_rd32((r8 + 0x10cu));
    _cfg_wr32((r8 + 0x48u), s[9]);
    _cfg_wr32((r8 + 0x4cu), s[8]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
L_0018319c:;
    r2 = (r4) + ((r0 << 1u));
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd16((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001831c0; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (N != V) { goto L_0018319c; }
L_001831c0:;
    r5 = 0x1u;
    r0 = (r4) + (0x9000u);
    r3 = r5;
    r2 = 0x8u;
    r0 = (r0) + (0x204u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r8 + 0x26cu), r7);
    r2 = 0x8u;
    r0 = (r4) + (0x9000u);
    r3 = 0x1u;
    r1 = r2;
    r0 = (r0) + (0x1a0u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xfu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183258; }
    r0 = 0x6ce0u;
    r9 = (r9) + (0x390u);
    _cfg_wr8((r0 + r4), r7);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = 0x0u;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_00183258:;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_00183300;
L_00183270:;
    r1 = _cfg_rd16((r7 + 0x20u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_00183158;
L_00183284:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183308; }
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001832b8; }
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x418u), r0);
L_001832b8:;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x100016eu;
L_00183300:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_0018337c;
L_00183308:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183404; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x13u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xeu;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
L_0018337c:;
    r5 = 0x0u;
    r7 = (~(0x0u));
L_00183384:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00183384; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x5cu), r7);
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = 0x0u;
L_001833d8:;
    r0 = (r4) + ((r5 << 2u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x5eu), r7);
    _cfg_wr16((r0 + 0x60u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001833d8; }
L_00183404:;
    r0 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (Z) { goto L_00186928; }
    goto L_001858f0;
L_00183418:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001834ac; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x418u), r0);
    r1 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183494; }
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
L_00183494:;
    r0 = _cfg_rd32((r4 + 0x404u));
    r1 = 0x1u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x480u), r0);
    goto L_00186928;
L_001834ac:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00196c70(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001834cc:;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = 0x24u; }
    if (Z) { goto L_00186928; }
    goto L_00181bb8;
L_001834e8:;
    /* nop/hint */
    r0 = __h18_call_0029e344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r5 = r0;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183548; }
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_00183534:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x9000u); }
    if (Z) { r7 = (r7) + (0x204u); }
    if (Z) { goto L_00183564; }
    goto L_001835d0;
L_00183548:;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00183534; }
    goto L_00186928;
L_00183564:;
    r0 = r7;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001835a0; }
    r1 = (r5) + (0x100u);
    r1 = (r1) + (0x85u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00183564; }
L_001835a0:;
    r1 = 0x1f6u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f4u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f5u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_001835d0:;
    r1 = 0x1f6u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r6 + 0x74u));
    r1 = 0x1u;
    _cfg_wr32((sp + 0x10u), r1);
    r3 = (sp) + (0x400u);
    r1 = (sp) + (0x4u);
    r3 = (r3) + (0x204u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = (r4) + (0x400u);
    r1 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r2) + (0x38u);
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x204u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r5 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00183644; }
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183670; }
L_00183644:;
    r0 = r5;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd16((r0 + 0x20u));
L_00183668:;
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    goto L_00186928;
L_00183670:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0018375c; }
    r0 = r5;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r1 = 0x8u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r0 + 0x20u));
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x10u);
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = 0x11u; }
    if (Z) { goto L_001836d8; }
L_001836d0:;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    goto L_001838d8;
L_001836d8:;
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r5 = (sp) + (0x400u);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r5 = (r5) + (0x20cu);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x390u));
    r0 = _cfg_rd32((r0 + 0x394u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r1 = r5;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd16((r0 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_00183c24; }
    goto L_001838d8;
L_0018375c:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183878; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r8 = (sp) + (0x400u);
    r11 = (r4) + (0x9000u);
    r9 = (r4) + (0x6c00u);
    r5 = 0x0u;
    r8 = (r8) + (0x20cu);
    r11 = (r11) + (0x10u);
    r7 = (r4) + (0x9000u);
    r9 = (r9) + (0x7cu);
L_0018379c:;
    r0 = (r4) + ((r5 << 1u));
    r6 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r6 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183848; }
    r1 = 0x8u;
    r0 = r11;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00183848; }
    r0 = r9;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x390u));
    r0 = _cfg_rd32((r0 + 0x394u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r1 = r8;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00183848; }
L_00183828:;
    r2 = (r4) + ((r1 << 1u));
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd16((r2 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183858; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00183828; }
L_00183848:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018379c; }
    goto L_00186928;
L_00183858:;
    r0 = _cfg_rd16((r6 + 0x20u));
    r1 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0x9000u);
    _cfg_wr16((r1 + 0x10u), r0);
    r0 = _cfg_rd32((r7 + 0x26cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r7 + 0x26cu), r0);
    goto L_00183848;
L_00183878:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001838e0; }
    r7 = (r4) + (0x9000u);
    r0 = _cfg_rd16((r7 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001838c4; }
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_001839d4; }
    r0 = 0x9431u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00183a1c; }
    goto L_00183a48;
L_001838c4:;
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0xdu;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
L_001838d8:;
    r0 = 0x100016eu;
    goto L_001858f0;
L_001838e0:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x926cu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (!Z && (N == V)) { r0 = 0x12u; }
    if (!Z && (N == V)) { goto L_001836d0; }
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_00183928; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0xdu; }
    if (Z) { goto L_001839c0; }
L_00183928:;
    _cfg_wr32((r4 + 0x40cu), r0);
L_0018392c:;
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (~(0x0u));
L_00183940:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00183940; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = 0x6ce0u;
    r1 = 0x1u;
    r0 = _cfg_rd8s((r0 + r4));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001838d8;
L_001839c0:;
    r0 = 0x9431u;
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x40cu), r1);
    _cfg_wr8((r0 + r4), r9);
    goto L_0018392c;
L_001839d4:;
    r0 = 0x5210u;
    r1 = (r4) + (0x6400u);
    r1 = (r1) + (0x274u);
    r5 = r1;
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r1 = (r4) + (0x5000u);
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = (r1) + (0x210u);
    r0 = __h18_call_003c8ba8(r0, r1, r2, r3);
    r7 = (r7) + (0x10u);
    r12 = (r4) + (0x6400u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r12) + (0x2a8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = r5;
    goto L_00183b68;
L_00183a1c:;
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r0 = _cfg_rd16((r0 + 0xe2u));
L_00183a48:;
    r0 = (r4) + ((r0 << 3u));
    r5 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r5 + 0x394u));
    r1 = _cfg_rd32((r5 + 0x390u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r1 = (r4) + (0x6400u);
    r1 = (r1) + (0x274u);
    r0 = (r0 >> 17u);
    r9 = r1;
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x390u));
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r2 = (r1 << 17u);
    r0 = (r1 >> 30u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = (r2 >> 17u);
    if (Z) { goto L_00183aa0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00183ac4; }
    goto L_00183ad0;
L_00183aa0:;
    r0 = r2;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x604u;
    r0 = r8;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183ad0;
L_00183ac4:;
    r1 = r8;
    r0 = r2;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
L_00183ad0:;
    r5 = (r5) + (0x390u);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0xc10u);
    r2 = r0;
    r1 = (r1 << 30u);
    r0 = (r1) | ((r0 >> 2u));
    r1 = (r2 << 2u);
    r0 = (r0 >> 30u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = (r1 >> 17u);
    if (Z) { goto L_00183b08; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00183b2c; }
    goto L_00183b38;
L_00183b08:;
    r0 = r2;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x604u;
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183b38;
L_00183b2c:;
    r1 = r5;
    r0 = r2;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
L_00183b38:;
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r5;
    r1 = r8;
    r0 = __h18_call_0029c7c8(r0, r1, r2, r3);
    r7 = (r7) + (0x10u);
    r12 = (r4) + (0x6400u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r12) + (0x2a8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = r9;
L_00183b68:;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (~(0x0u));
L_00183b74:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00183b74; }
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = 0x66bau;
    r1 = 0x0u;
    r0 = _cfg_rd16s((r0 + r4));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = (r4) + (0x6400u);
    r1 = 0x0u;
    r0 = (r0) + (0x274u);
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = 0x13u;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x0u;
    r0 = 0x21u;
L_00183c24:;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    goto L_00183fa4;
L_00183c2c:;
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x204u);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x3fcu));
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (!Z) { goto L_00183cc8; }
L_00183c5c:;
    r2 = (r4) + ((r1 << 1u));
    r2 = (r2) + (0x9000u);
    r3 = _cfg_rd16((r2 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183c88; }
    r2 = _cfg_rd16((r2 + 0x12u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183d4c; }
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00183c5c; }
L_00183c88:;
    r0 = (r4) + ((r0 << 1u));
    r2 = (r0) + (0x9000u);
    r1 = (r4) + ((r1 << 1u));
    r2 = _cfg_rd16((r2 + 0x20u));
    r1 = (r1) + (0x9000u);
    r0 = (r4) + (0x9000u);
    _cfg_wr16((r1 + 0x10u), r2);
    r1 = _cfg_rd32((r0 + 0x26cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x26cu), r1);
    r1 = 0x2u;
    r0 = (r4) + (0x2e0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x36cu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_00183cc8:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00186928; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x36cu); }
    if (!Z && (N == V)) { r0 = __h18_call_002bf9f0(r0, r1, r2, r3); }
    r0 = (r4) + (0x2e0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = (r4) + (0x36cu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_00183d0c:;
    r1 = 0x0u;
    r0 = 0xfu;
    goto L_00181bb8;
L_00183d4c:;
    r1 = (r1) + (0x1u);
    goto L_00183c88;
L_00183d54:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x204u);
    r5 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r7) + (r0);
    r0 = 0x7u;
    r1 = (r4) + ((r1 << 1u));
    r2 = (r1) + (0x9000u);
    r1 = (r4) + (0x9000u);
L_00183d94:;
    r3 = (r4) + ((r0 << 1u));
    r6 = (r3) + (0x9000u);
    r3 = _cfg_rd16((r6 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183dcc; }
    r12 = _cfg_rd16((r2 + 0x20u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { _cfg_wr16((r6 + 0x10u), r9); }
    r3 = _cfg_rd32((r1 + 0x26cu));
    if (Z) { r3 = (r3) - (0x1u); }
    if (Z) { _cfg_wr32((r1 + 0x26cu), r3); }
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z || (N != V)) { goto L_00183dd8; }
L_00183dcc:;
    r0 = (r0) - (0x1u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00183d94; }
L_00183dd8:;
    r0 = (r4) + (0x9000u);
    r3 = 0x2c6dacu;
    r2 = 0x2u;
    r1 = 0x8u;
    r0 = (r0) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xfu;
    goto L_00181bb8;
L_00183dfc:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r1 = (r4) + (0x9000u);
    r0 = 0x7u;
    r2 = _cfg_rd32((r1 + 0x26cu));
    r2 = (r2) - (0x1u);
    _cfg_wr32((r1 + 0x26cu), r2);
L_00183e1c:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183e40; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0x10u), r9);
    goto L_00183d0c;
L_00183e40:;
    r0 = (r0) - (0x1u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00183e1c; }
    goto L_00183d0c;
L_00183e50:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183ec4; }
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00183ec4; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5du, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183ec4; }
    r0 = 0x5du;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x9431u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183ec4; }
    r3 = 0x1u;
    r2 = 0x44u;
    r1 = 0x9u;
    r0 = 0x2u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r2 = 0x0u;
    r3 = 0x1u;
    r1 = r2;
    r0 = 0x3u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
L_00183ec4:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029c70c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r5 = (r4) + (0x9400u);
    r0 = _cfg_rd8((r5 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00183f14; }
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00183ff4; }
L_00183f14:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00183ff4; }
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_00183fac; }
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x418u));
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x15u;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
L_00183f90:;
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
L_00183fa4:;
    r0 = 0x100016du;
    goto L_001858f0;
L_00183fac:;
    r0 = _cfg_rd32((r4 + 0x418u));
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x1cu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183f90;
L_00183ff4:;
    /* nop/hint */
    r0 = __h18_call_0029c6ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018413c; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018413c; }
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_001840c0; }
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x390u));
    r0 = _cfg_rd32((r0 + 0x394u));
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r1 = (r4) + (0x6400u);
    r0 = (r0 >> 17u);
    r1 = (r1) + (0x274u);
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
L_00184080:;
    r0 = _cfg_rd8((r5 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x2u;
    if (Z) { goto L_001840e0; }
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x43dd68u;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001840b4; }
    _cfg_wr8((r0 + 0x420u), r1);
    _cfg_wr32((r0 + 0x400u), r9);
    _cfg_wr32((r0 + 0x3fcu), r9);
L_001840b4:;
    r0 = 0x9431u;
    _cfg_wr8((r0 + r4), r9);
    goto L_00184128;
L_001840c0:;
    r0 = 0x5210u;
    r1 = (r4) + (0x6400u);
    r1 = (r1) + (0x274u);
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00184080;
L_001840e0:;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r4) + (0x6400u);
    r1 = r2;
    r0 = (r0) + (0x274u);
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = 0xfu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x0u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
L_00184128:;
    r0 = 0x100016eu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_0018413c:;
    r0 = _cfg_rd8((r5 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029c6ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r7 = (r4) + (0x6600u);
    r0 = _cfg_rd16((r7 + 0xbau));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = (r0) + (0x3cu);
    r0 = _cfg_rd32((r0 + 0x48u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x9000u);
    r5 = (r4) + (0x9000u);
    _cfg_wr32((r6 + 0x1cu), r0);
    r5 = (r5) + (0x10u);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0xe0u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = 0xc0u;
    r10 = r0;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r5 = 0x0u;
L_001841d4:;
    r0 = (r4) + ((r5 << 1u));
    r8 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r8 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184220; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00184220; }
L_00184200:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184260; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00184200; }
L_00184220:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001841d4; }
    r5 = 0x0u;
L_00184230:;
    r0 = (r4) + ((r5 << 1u));
    r8 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r8 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001842a0; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00184274; }
    goto L_00184294;
L_00184260:;
    r1 = _cfg_rd16((r8 + 0x10u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_00184220;
L_00184274:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184390; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00184274; }
L_00184294:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00184230; }
L_001842a0:;
    r0 = (r6) + (0xe8u);
    s[9] = _cfg_rd32((r6 + 0xe0u));
    s[8] = _cfg_rd32((r6 + 0xe4u));
    r2 = (r6) + (0x28u);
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
    r1 = 0x0u;
    r0 = r1;
    _cfg_wr32((r6 + 0x20u), s[9]);
    s[9] = _cfg_rd32((r6 + 0x108u));
    _cfg_wr32((r6 + 0x24u), s[8]);
    s[8] = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((r6 + 0x48u), s[9]);
    _cfg_wr32((r6 + 0x4cu), s[8]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
L_001842d8:;
    r2 = (r4) + ((r0 << 1u));
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd16((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001842fc; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (N != V) { goto L_001842d8; }
L_001842fc:;
    r5 = 0x1u;
    r0 = (r4) + (0x9000u);
    r3 = r5;
    r2 = 0x8u;
    r0 = (r0) + (0x204u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x10u));
    r2 = 0x8u;
    r3 = 0x1u;
    _cfg_wr16((r7 + 0xa8u), r0);
    r0 = _cfg_rd16((r6 + 0x12u));
    r1 = r2;
    _cfg_wr16((r7 + 0xaau), r0);
    r0 = _cfg_rd16((r6 + 0x14u));
    _cfg_wr16((r7 + 0xacu), r0);
    r0 = _cfg_rd16((r6 + 0x16u));
    _cfg_wr16((r7 + 0xaeu), r0);
    r0 = _cfg_rd16((r6 + 0x18u));
    _cfg_wr16((r7 + 0xb0u), r0);
    r0 = _cfg_rd16((r6 + 0x1au));
    _cfg_wr16((r7 + 0xb2u), r0);
    r0 = _cfg_rd16((r6 + 0x1cu));
    _cfg_wr16((r7 + 0xb4u), r0);
    r0 = _cfg_rd16((r6 + 0x1eu));
    _cfg_wr16((r7 + 0xb6u), r0);
    _cfg_wr32((r6 + 0x26cu), r9);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x1a0u);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xfu;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x40cu), r0);
    goto L_001863e4;
L_00184390:;
    r1 = _cfg_rd16((r8 + 0x20u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_00184294;
L_001843a4:;
    r0 = _cfg_rd32((r4 + 0x418u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001843c0; }
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
L_001843c0:;
    r0 = _cfg_rd8((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
L_001843cc:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x16u;
    goto L_00181bb8;
L_00184404:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x1u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x3fcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00186928; }
    r0 = 0x95d0u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    r6 = (r4) + (0x9400u);
    r6 = (r6) + (0x1c8u);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r5 = (r4) + (0x9400u);
    r5 = (r5) + (0x1ccu);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r6, r9);
    _cfg_wr32(r5, r9);
    r0 = __h18_call_002e315c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (Z) { r7 = (sp) + (0x400u); }
    if (Z) { r5 = 0x0u; }
    if (Z) { r7 = (r7) + (0x20cu); }
    if (Z) { goto L_001844b0; }
    r0 = 0x9431u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184750; }
    goto L_0018477c;
L_001844b0:;
    r0 = (r4) + ((r5 << 1u));
    r6 = (r0) + (0x5200u);
    r0 = _cfg_rd16((r6 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001844ec; }
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x12u)); }
    if (Z) { r1 = r7; }
    if (!Z) { goto L_001844e0; }
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = r7;
L_001844e0:;
    r1 = _cfg_rd8((r0 + 0x48u));
    r0 = _cfg_rd16((r6 + 0x12u));
    r0 = __h18_call_0029c538(r0, r1, r2, r3);
L_001844ec:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001844b0; }
    r0 = 0x43dd68u;
    r8 = 0x604u;
    r5 = 0x0u;
    r7 = sp;
    r6 = _cfg_rd32(r0);
L_0018450c:;
    r0 = (r6) + ((r5 << 1u));
    r0 = (r0) + (0x5200u);
    r0 = _cfg_rd16((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184534; }
    r1 = (r6) + (r5);
    r1 = (r1) + (0x5000u);
    r1 = _cfg_rd8((r1 + 0x22au));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00184714; }
L_00184534:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0018450c; }
    r0 = __h18_call_0029c49c(r0, r1, r2, r3);
    r5 = (r6) + (0x6600u);
    r8 = r0;
    r0 = _cfg_rd16((r5 + 0xbau));
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r5 + 0xbau));
    if (Z) { r7 = 0x1u; }
    if (!Z) { r7 = 0x0u; }
    r2 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029c468(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xbau));
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = (r6) + (0x4000u);
    r1 = (r1) + (0x26c0u);
    r5 = r0;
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
    r1 = (r5) + (0x4cu);
    r0 = (r6) + (0x6000u);
    r0 = (r0) + (0x6e0u);
    r3 = (r5) + (0x6cu);
    r2 = 0x500u;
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
    r1 = (r6) + (0x6700u);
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
    r0 = (r5) + (0x8cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x901cu;
    r1 = (r6) + (0x9000u);
    r1 = (r1) + (0x10u);
    r10 = (r5) + (0x34u);
    r0 = _cfg_rd32((r0 + r6));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r5 + 0x40u), r0);
    r0 = r5;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r0 = __h18_call_0029c360(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + (0x9400u);
    r0 = (r0) + (0x58u);
    r6 = (r6) + (0x9400u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd8((r5 + 0x48u));
    r6 = (r6) + (0x5cu);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd16((r5 + 0xeu));
    _cfg_wr16((r5 + 0x2au), r0);
    r0 = _cfg_rd16((r5 + 0x10u));
    _cfg_wr16((r5 + 0x2cu), r0);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x46u)); }
    if (!Z) { r0 = __h18_call_0029c178(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = 0x26u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029c084(r0, r1, r2, r3);
    r5 = (r4) + (0x5200u);
    r0 = _cfg_rd16((r5 + 0x10u));
    r0 = __h18_call_002cf754(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002e32b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x47cu));
    r0 = 0x100006au;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = (r0) - (0x3u); }
    _cfg_wr32((r4 + 0x47cu), r0);
    r0 = 0x6c78u;
    r1 = _cfg_rd16((r5 + 0x10u));
    _cfg_wr32((r0 + r4), r1);
L_00184684:;
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x418u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x18u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001846c4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x418u));
    r2 = _cfg_rd32(r0);
    r1 = (r2) - (r1);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32(r5);
    r0 = 0x28u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    _cfg_wr32(r5, r9);
L_001846c4:;
    r0 = 0x2u;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001ee99c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x17u;
    goto L_00181bb8;
L_00184714:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = r8;
    r0 = r7;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x46u));
    /* nop/hint */
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029be68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00184534;
L_00184750:;
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r11 = _cfg_rd16((r0 + 0xe2u));
L_0018477c:;
    r0 = (r4) + ((r11 << 3u));
    r5 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r5 + 0x390u));
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001847c0; }
    r0 = _cfg_rd32((r5 + 0x390u));
    r6 = (sp) + (0x400u);
    r6 = (r6) + (0x20cu);
    r1 = r6;
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = r6;
L_001847c0:;
    r2 = _cfg_rd32((r5 + 0x390u));
    r1 = _cfg_rd8((r0 + 0x48u));
    r0 = (r2 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029c538(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00184810; }
    r0 = _cfg_rd32((r5 + 0x390u));
    r6 = (sp) + (0x400u);
    r6 = (r6) + (0x20cu);
    r1 = r6;
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = r6;
L_00184810:;
    r2 = _cfg_rd32((r5 + 0x390u));
    r1 = _cfg_rd8((r0 + 0x48u));
    r0 = (r2 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029c538(r0, r1, r2, r3);
    r0 = r11;
    /* nop/hint */
    r0 = __h18_call_001893fc(r0, r1, r2, r3);
    r1 = (r5) + (0x390u);
    r6 = r0;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002cf754(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002e32b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x47cu));
    r0 = 0x1000067u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x1u); }
    if (Z) { goto L_00184878; }
    r2 = (r1) + (0xff000000u);
    r2 = _cfg_sub_f(r2, 0x68u, N, Z, C, V);
    if (Z) { r0 = 0x1000069u; }
L_00184878:;
    r5 = (r5) + (0x390u);
    _cfg_wr32((r4 + 0x47cu), r0);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = 0x6c78u;
    r0 = (r0 >> 17u);
    _cfg_wr32((r1 + r4), r0);
    goto L_00184684;
L_0018489c:;
    /* nop/hint */
    r0 = __h18_call_001ee97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_002fecc0(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = (0x1848c0u) + (0x34cu);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r5 = (r4) + (0x9400u);
    r5 = (r5) + (0x1c8u);
    r1 = 0x1u;
    _cfg_wr32(r5, r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[16] = 0x0u;
    r0 = _cfg_rd32(r5);
    s[0] = s[16];
    r0 = __h18_call_00210030(r0, r1, r2, r3);
    r0 = 0x95dcu;
    _cfg_wr32((r0 + r4), r9);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { goto L_00184918; }
    r1 = (r1) | (0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x74u), s[16]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00184918:;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x18u;
    goto L_00181bb8;
L_0018493c:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x1u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_002a043c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029bc38(r0, r1, r2, r3);
    r0 = (r4) + (0x9400u);
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002ce234(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001849b8; }
    r0 = 0x0u;
    r0 = __h18_call_0029bc1c(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029bb8c(r0, r1, r2, r3);
L_001849b8:;
    r0 = _cfg_rd32((r4 + 0x404u));
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (Z) { r0 = 0x1eu; }
    if (!Z) { r0 = 0x1du; }
    goto L_00181bb8;
L_001849d0:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r7 = r0;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00184ab4; }
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_00184a10:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184a24; }
    r0 = _cfg_rd8((r6 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184b3c; }
L_00184a24:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r4) + (0x9000u); }
    if (!Z) { r8 = (r8) + (0x270u); }
    if (Z) { r8 = (r4) + (0x9000u); }
    if (Z) { r8 = (r8) + (0x2d4u); }
    if (Z) { goto L_00184ad0; }
L_00184a44:;
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00184a7c; }
    r1 = (r7) + (0x2eu);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0xau, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00184a44; }
L_00184a7c:;
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f1u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f2u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
    /* nop/hint */
    goto L_00184b38;
L_00184ab4:;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    goto L_00184a10;
L_00184ad0:;
    r0 = r8;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00184b08; }
    r1 = (r7) + (0xe3u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 1u));
    r1 = (r1) + (0x400u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_00184ad0; }
L_00184b08:;
    r1 = 0x1f9u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1f8u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1f7u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_00184b38:;
    _cfg_wr8((r4 + 0x480u), r9);
L_00184b3c:;
    r0 = _cfg_rd32((r4 + 0x434u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (!Z) { goto L_00184b70; }
    r0 = __h18_call_0029e344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
L_00184b70:;
    r0 = 0x0u;
    r8 = (r4) + (0x9300u);
    r7 = r0;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd16((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x9000u); }
    if (!Z && (N == V)) { r0 = (r0) + (0x270u); }
    if (!Z && (N == V)) { _cfg_wr32(sp, r0); }
    if (Z || (N != V)) { goto L_00184c4c; }
L_00184b98:;
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = _cfg_rd16((r11 + 0x1au));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r0 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00184c3c; }
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr32((sp + 0x1cu), r0);
    goto L_00184c4c;
L_00184c3c:;
    r0 = _cfg_rd16((r8 + 0x38u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00184b98; }
L_00184c4c:;
    r11 = (sp) + (0x30u);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = r11;
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00184d2c; }
    r0 = __h18_call_0029ef34(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00184d2c; }
    r1 = 0x1f9u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd16s((r6 + 0x74u));
    r0 = 0x1u;
    r3 = (sp) + (0x400u);
    r3 = (r3) + (0x204u);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x38u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x2d4u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r7 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00184cf0; }
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00184d20; }
L_00184cf0:;
    r0 = r7;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r8) + (r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x270u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00184dc4;
L_00184d20:;
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184e3c; }
L_00184d2c:;
    r1 = 0x1f3u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r6 + 0x74u));
    r2 = 0x1u;
    r3 = (sp) + (0x400u);
    r7 = (sp) + (0x4u);
    r3 = (r3) + (0x204u);
    _cfg_wr32((sp + 0x10u), r2);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = (r4) + (0x400u);
    r0 = _cfg_rd16s((r6 + 0x72u));
    r2 = (r2) + (0x38u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x270u);
    r3 = _cfg_rd16s((r6 + 0x76u));
    r7 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00184da0; }
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00184e3c; }
L_00184da0:;
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r8) + (r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
L_00184dc4:;
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186928; }
L_00184dd0:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r5 = 0x0u;
    r7 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185138; }
L_00184de4:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_00184de4; }
L_00184e08:;
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00184e3c:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0018504c; }
    r0 = (r4) + (0x5000u);
    r7 = (r4) + (0x400u);
    r0 = (r0) + (0x210u);
    _cfg_wr32((r4 + 0x5b4u), r9);
    r7 = (r7) + (0x1b4u);
    r1 = 0x320u;
    r10 = r0;
    _cfg_wr16((r8 + 0x3au), r9);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = r10;
    r0 = __h18_call_003c8df4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r2 = r11;
    r11 = r9;
    r0 = 0x0u;
    r9 = 0x1u;
    r3 = 0x3u;
L_00184eac:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x5200u);
    r1 = _cfg_rd16((r1 + 0x12u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00184f18; }
    r1 = (r2) + ((r0 << 1u));
    r12 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00184edc; }
    r12 = (r4) + (r0);
    r12 = (r12) + (0x5000u);
    _cfg_wr8((r12 + 0x22au), r11);
L_00184edc:;
    r12 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00184ef4; }
    r12 = (r4) + (r0);
    r12 = (r12) + (0x5000u);
    _cfg_wr8((r12 + 0x22au), r9);
L_00184ef4:;
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00184f0c; }
    r1 = (r4) + (r0);
    r1 = (r1) + (0x5000u);
    _cfg_wr8((r1 + 0x22au), r3);
L_00184f0c:;
    r1 = _cfg_rd16((r8 + 0x3au));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r8 + 0x3au), r1);
L_00184f18:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_00184eac; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r0 = 0x5210u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = (r4) + (0x6c00u);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r11);
    r1 = _cfg_rd32(r7);
    r3 = 0x1u;
    r2 = 0x5u;
    r0 = (r0) + (0x7cu);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0x6ce0u;
    r1 = 0x1bu;
    _cfg_wr8((r0 + r4), r11);
    _cfg_wr32((r4 + 0x40cu), r1);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x6ce0u;
    r1 = 0x1u;
    r0 = _cfg_rd8s((r0 + r4));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x43dd68u;
    r8 = 0x0u;
    r7 = r8;
    r0 = _cfg_rd32(r0);
    r9 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r9 + 0x3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018500c; }
L_00184fcc:;
    r0 = (r10) + (r7);
    r0 = _cfg_rd8((r0 + 0x1au));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00184ffc; }
    r0 = (r10) + ((r7 << 1u));
    r3 = 0x0u;
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd16((r0 + 0x2u));
    r2 = r3;
    r1 = 0x1u;
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r8 = (r8) + (r0);
L_00184ffc:;
    r0 = _cfg_rd16((r9 + 0x3au));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00184fcc; }
L_0018500c:;
    r7 = (r4) + (0x400u);
    r7 = (r7) + (0x18u);
    r1 = 0x0u;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x418u), r8);
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00184dd0;
L_0018504c:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185084; }
    r0 = 0x1au;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_00185130;
L_00185084:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185104; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x12u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x31u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0xcu;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00184dd0;
L_00185104:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r1 = 0x1u;
    r0 = 0x24u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = 0x100016eu;
    _cfg_wr32((r4 + 0x418u), r9);
L_00185130:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_00184dd0;
L_00185138:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r0 + 0x38u), r7); }
    if (N == V) { r0 = __h18_call_002b9008(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00185138; }
    goto L_00184e08;
L_00185160:;
    r0 = (r4) + (0x5200u);
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = (r4) + (0x9300u);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = _cfg_rd16((r7 + 0x38u));
    r11 = 0x0u;
    r5 = r11;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x9000u); }
    if (!Z && (N == V)) { r0 = (r0) + (0x270u); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x4u), r0); }
    if (Z || (N != V)) { goto L_001851fc; }
L_00185198:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = _cfg_rd16((r8 + 0x1au));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r0 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001851ec; }
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r11 = _cfg_rd16((r0 + 0x3cu));
    goto L_001851fc;
L_001851ec:;
    r0 = _cfg_rd16((r7 + 0x38u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00185198; }
L_001851fc:;
    r5 = (sp) + (0x20u);
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = r11;
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x44u), r0);
    r11 = 0x1u;
    r0 = 0x0u;
L_0018521c:;
    r1 = (r5) + ((r0 << 1u));
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018526c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0018521c; }
L_00185238:;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029e344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185274; }
    goto L_00186928;
L_0018526c:;
    r11 = 0x0u;
    goto L_00185238;
L_00185274:;
    r0 = (r4) + (0x1c8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001852ac; }
    r1 = 0x0u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_001852a0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001852c8; }
    goto L_0018532c;
L_001852ac:;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    goto L_001852a0;
L_001852c8:;
    r1 = 0x151u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x38u), r0);
    r1 = 0x1feu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr16((r6 + 0x5cu), r0);
L_001852ec:;
    r1 = (r5) + (0x100u);
    r1 = (r1) + (0x57u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    _cfg_wr16((r1 + 0x5eu), r0);
    if (N != V) { goto L_001852ec; }
L_0018532c:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001853e0; }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0018536c; }
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00185390;
L_0018536c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00185390; }
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00185390:;
    r0 = 0x1bu;
    _cfg_wr32((r4 + 0x408u), r0);
    r1 = 0x0u;
    r0 = 0x1fu;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r7 = (~(0x0u));
    _cfg_wr16((r6 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x5cu), r7);
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = 0x0u;
L_001853c0:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x5eu), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001853c0; }
    goto L_00186928;
L_001853e0:;
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    _cfg_wr32((sp + 0x48u), r0);
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185420; }
    r0 = 0x6ce0u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185420; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00185678;
L_00185420:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185444; }
    r0 = 0x9430u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185678; }
L_00185444:;
    r0 = 0x9430u;
    r5 = (r4) + (0x6c00u);
    r8 = 0x0u;
    _cfg_wr8((r0 + r4), r9);
    r0 = _cfg_rd8s((r5 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001854a4; }
    r10 = (r4) + (0x5200u);
    r10 = (r10) + (0x29u);
    r1 = _cfg_rd8((r0 + r10));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001854ec; }
    r0 = (r4) + ((r0 << 1u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    r0 = (r0) + (0x5200u);
    if (Z) { goto L_00185514; }
    r0 = _cfg_rd16s((r0 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r0 = _cfg_rd8((r0 + r10));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185528; }
    goto L_00185530;
L_001854a4:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x10u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185528; }
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { r8 = 0x1u; }
    if (!C || Z) { goto L_00185530; }
    r0 = 0xcu;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r8 = 0x1u;
    /* nop/hint */
    goto L_00185530;
L_001854ec:;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5200u);
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00185530;
L_00185514:;
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00185530;
L_00185528:;
    r0 = 0xdu;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
L_00185530:;
    r0 = _cfg_rd8s((r5 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185570; }
    r1 = (r4) + (0x5200u);
    r1 = (r1) + (0x29u);
    r1 = _cfg_rd8((r0 + r1));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5200u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001855cc; }
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_0018560c; }
    goto L_00185630;
L_00185570:;
    r0 = _cfg_rd32((sp + 0x38u));
    r10 = (sp) + (0x400u);
    r10 = (r10) + (0x20cu);
    r1 = r10;
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x38u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r3 = r10;
    r2 = _cfg_rd16((r0 + 0x10u));
    if (Z) { goto L_001855b4; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018564c;
L_001855b4:;
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018564c;
L_001855cc:;
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r0 = _cfg_rd16((r0 + 0x10u));
    r1 = r8;
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r3 = r8;
    r1 = 0x2u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5200u);
    r2 = _cfg_rd16((r0 + 0x10u));
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018564c;
L_0018560c:;
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r8 = (sp) + (0x400u);
    r8 = (r8) + (0x20cu);
    r1 = r8;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5200u);
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r3 = r8;
L_00185630:;
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5200u);
    r2 = _cfg_rd16((r0 + 0x10u));
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_0018564c:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00185678; }
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_00185678:;
    r0 = (r4) + (0x6c00u);
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd8s((r0 + 0xe0u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r6 + 0x5cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r10 = r0;
    if (!Z) { goto L_001856bc; }
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001856bc; }
    r0 = 0x6ce0u;
    _cfg_wr8((r0 + r4), r9);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
L_001856bc:;
    r0 = _cfg_rd16((r7 + 0x3au));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x6000u); }
    if (!Z && (N == V)) { r0 = (r0) + (0xce0u); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x8u), r0); }
    if (Z || (N != V)) { goto L_0018573c; }
L_001856d8:;
    r0 = (r4) + ((r5 << 1u));
    r8 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r8 + 0x5eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018572c; }
    r0 = _cfg_rd16s((r8 + 0x5eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r10 = r0;
    if (!Z) { goto L_0018572c; }
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = (r5) + (0x1u);
    r0 = _cfg_rd8s((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0018572c; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr8(r0, r1);
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
L_0018572c:;
    r0 = _cfg_rd16((r7 + 0x3au));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001856d8; }
L_0018573c:;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd8s((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r3 = (sp) + (0x400u);
    r5 = (sp) + (0x4u);
    r0 = (~(0x0u));
    r3 = (r3) + (0x204u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (sp) + (0xcu);
    r2 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    r0 = _cfg_rd32((sp + 0x48u));
    r2 = (r2) + (0x38u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185820; }
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd8((r0 + 0xe0u));
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0xce0u);
    r1 = (r1) - (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    if (N != V) { r1 = _cfg_rd16((r7 + 0x3au)); }
    if (N == V) { goto L_0018580c; }
L_00185808:;
    _cfg_wr8(r0, r1);
L_0018580c:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00185820:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185870; }
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd8((r0 + 0xe0u));
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0xce0u);
    r1 = (r1) + (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    _cfg_wr8(r0, r1);
    r2 = _cfg_rd16((r7 + 0x3au));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_0018580c; }
    goto L_00185808;
L_00185870:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = (sp) + (0x600u);
    r1 = _cfg_rd8s((r1 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00185dc0; }
    r0 = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001858d8; }
    r0 = 0x43dd68u;
    r7 = (r4) + (0x5000u);
    r8 = 0x0u;
    r7 = (r7) + (0x210u);
    r0 = _cfg_rd32(r0);
    r5 = r8;
    r9 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r9 + 0x3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_00185928; }
L_001858c4:;
    r0 = (r7) + (r5);
    r0 = _cfg_rd8((r0 + 0x1au));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00185918; }
    goto L_001858f8;
L_001858d8:;
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
L_001858f0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_00186928;
L_001858f8:;
    r0 = (r7) + ((r5 << 1u));
    r3 = 0x0u;
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd16((r0 + 0x2u));
    r2 = r3;
    r1 = 0x1u;
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r8 = (r8) + (r0);
L_00185918:;
    r0 = _cfg_rd16((r9 + 0x3au));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001858c4; }
L_00185928:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00185964; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00185964:;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_001859a4; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001859a4:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001859e4; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001859e4:;
    /* nop/hint */
    r0 = __h18_call_003c31b4(r0, r1, r2, r3);
    r0 = (r11) & ~(r0); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_00185a20; }
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00185a20:;
    r0 = 0x43dd68u;
    r11 = 0x0u;
    r10 = _cfg_rd32(r0);
    r0 = 0x5210u;
    r0 = _cfg_rd16((r0 + r10));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = (r10) + (0x9000u);
    r0 = (r0) + (0x20u);
    r1 = 0xc0u;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r9 = 0x0u;
L_00185a54:;
    r0 = (r10) + ((r9 << 1u));
    r0 = (r0) + (0x5200u);
    r2 = _cfg_rd16((r0 + 0x12u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185b40; }
    r0 = (r10) + (r9);
    r0 = (r0) + (0x5000u);
    r8 = (sp) + (0x400u);
    r0 = _cfg_rd8((r0 + 0x22au));
    r8 = (r8) + (0x20cu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00185a90; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00185ab4; }
    goto L_00185ac0;
L_00185a90:;
    r0 = r2;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x604u;
    r0 = r8;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00185ac0;
L_00185ab4:;
    r1 = r8;
    r0 = r2;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
L_00185ac0:;
    r5 = 0x0u;
L_00185ac4:;
    r7 = (r8) + ((r5 << 1u));
    r0 = _cfg_rd16((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185b34; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00185b34; }
    r2 = _cfg_rd16((r7 + 0x34u));
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x60u;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00185b34; }
    r0 = _cfg_rd32((sp + 0x44u));
    r2 = _cfg_rd16((r7 + 0x34u));
    r1 = 0x8u;
    r0 = (r0) + (0x3cu);
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00185b34; }
    r0 = _cfg_rd16((r7 + 0x34u));
    r1 = (r10) + ((r11 << 1u));
    r1 = (r1) + (0x9000u);
    r11 = (r11) + (0x1u);
    _cfg_wr16((r1 + 0x20u), r0);
L_00185b34:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00185ac4; }
L_00185b40:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, 0xcu, N, Z, C, V);
    if (N != V) { goto L_00185a54; }
    r8 = 0x1u;
    r0 = (r10) + (0x9000u);
    r3 = r8;
    r2 = 0x8u;
    r1 = r11;
    r0 = (r0) + (0x204u);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = (r10) + (0x5000u);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = (r3) + (0x210u);
    r2 = 0x0u;
    r1 = r11;
    r0 = __h18_call_0029b3cc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r9 = (r4) + (0x9000u);
    r5 = (r4) + (0x9000u);
    r1 = (r0) + (0x3cu);
    r0 = _cfg_rd32((r0 + 0x48u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r5 = (r5) + (0x10u);
    _cfg_wr32((r9 + 0x1cu), r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0xe0u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = 0xc0u;
    r10 = r0;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r5 = 0x0u;
L_00185bc4:;
    r0 = (r4) + ((r5 << 1u));
    r7 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r7 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185c10; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00185c10; }
L_00185bf0:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185c50; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00185bf0; }
L_00185c10:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00185bc4; }
    r5 = 0x0u;
L_00185c20:;
    r0 = (r4) + ((r5 << 1u));
    r7 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r7 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185c90; }
    r1 = 0x18u;
    r0 = r10;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185c64; }
    goto L_00185c84;
L_00185c50:;
    r1 = _cfg_rd16((r7 + 0x10u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_00185c10;
L_00185c64:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0xe0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185dac; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00185c64; }
L_00185c84:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x60u, N, Z, C, V);
    if (N != V) { goto L_00185c20; }
L_00185c90:;
    r0 = (r4) + (0x9000u);
    r2 = 0xc0u;
    r1 = r10;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
L_00185cac:;
    r2 = (r4) + ((r0 << 1u));
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd16((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185cd0; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (N != V) { goto L_00185cac; }
L_00185cd0:;
    r0 = (r4) + (0x9000u);
    r3 = 0x1u;
    r2 = 0x8u;
    r0 = (r0) + (0x204u);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r10 = 0x0u;
    _cfg_wr32((r9 + 0x26cu), r10);
    r2 = 0x8u;
    r0 = (r4) + (0x9000u);
    r3 = 0x1u;
    r1 = r2;
    r0 = (r0) + (0x1a0u);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xfu;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r7 = (~(0x0u));
    _cfg_wr16((r6 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x5cu), r7);
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = 0x0u;
L_00185d44:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x5eu), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00185d44; }
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00185d94; }
    r0 = 0x6ce0u;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r10);
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd16s((r0 + 0x10u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_00185d94:;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00183fa4;
L_00185dac:;
    r1 = _cfg_rd16((r7 + 0x20u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    _cfg_wr16((r0 + 0xe0u), r1);
    goto L_00185c84;
L_00185dc0:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = 0x1au;
    _cfg_wr32((r4 + 0x40cu), r0);
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r7 = (~(0x0u));
    _cfg_wr16((r6 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x5cu), r7);
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = 0x0u;
L_00185e38:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x5eu), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00185e38; }
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x418u), r0);
    r0 = 0x100016eu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00185ea4:;
    r0 = _cfg_rd32((r4 + 0x418u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00185ec0; }
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00186928; }
L_00185ec0:;
    r0 = _cfg_rd8((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    goto L_001843cc;
L_00185ed0:;
    /* nop/hint */
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029b310(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x47cu));
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    r0 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00185f3c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185f30; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00185f3c; }
L_00185f30:;
    r0 = (~(0x0u));
    _cfg_wr16(r5, r0);
    _cfg_wr16((r5 + 0x4u), r9);
L_00185f3c:;
    r0 = _cfg_rd16s((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00185f74; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00185f68; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00185f74; }
L_00185f68:;
    r0 = (~(0x0u));
    _cfg_wr16((r5 + 0x2u), r0);
    _cfg_wr16((r5 + 0x6u), r9);
L_00185f74:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0029b18c(r0, r1, r2, r3);
    r1 = 0x9464u;
    r2 = (r1) + (0x10cu);
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr32((r2 + r4), r9);
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x11u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x22u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = (0x185fb4u) + (0x358u);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r6 = (r4) + (0x9400u);
    r6 = (r6) + (0x1ccu);
    r1 = 0x1u;
    _cfg_wr32(r6, r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r5 = (r4) + (0x9000u);
    r5 = (r5) + (0x5d0u);
    r1 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[2] = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r1 = (r5) + (0x44u);
    r0 = _cfg_rd32((r5 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), s[0]);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x58u), r0);
    r0 = 0x95c8u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_00186044; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00186044:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_00186074; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00186074:;
    /* nop/hint */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    goto L_001862e8;
L_0018608c:;
    /* nop/hint */
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = __h18_call_0029b310(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x47cu));
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    r0 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001860ec; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001860e0; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001860ec; }
L_001860e0:;
    r0 = (~(0x0u));
    _cfg_wr16(r5, r0);
    _cfg_wr16((r5 + 0x4u), r9);
L_001860ec:;
    r0 = _cfg_rd16s((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00186124; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186118; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00186124; }
L_00186118:;
    r0 = (~(0x0u));
    _cfg_wr16((r5 + 0x2u), r0);
    _cfg_wr16((r5 + 0x6u), r9);
L_00186124:;
    r1 = (r4) + (0x9000u);
    r0 = _cfg_rd32(r4);
    r1 = (r1) + (0x33cu);
    r0 = __h18_call_0029fcac(r0, r1, r2, r3);
    r8 = (r4) + (0x9300u);
    r10 = 0x1u;
    _cfg_wr16((r8 + 0x38u), r0);
    r1 = r0;
    r0 = (r4) + (0x9000u);
    r3 = r10;
    r2 = 0xau;
    r0 = (r0) + (0x270u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = (r4) + (0x9000u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r1 = _cfg_rd16((r8 + 0x38u));
    r3 = 0x4u;
    r2 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r6 = (r4) + (0x6000u);
    r6 = (r6) + (0x670u);
    r5 = 0x0u;
    _cfg_wr32(r6, r9);
    r0 = _cfg_rd16((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001861d4; }
L_0018619c:;
    r0 = 0x933cu;
    r7 = (r4) + ((r5 << 1u));
    r0 = _cfg_rd16((r0 + r7));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r1 = 0x6278u;
    r0 = _cfg_rd16((r0 + 0x1au));
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + r7), r0);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd16((r8 + 0x38u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0018619c; }
L_001861d4:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0029b18c(r0, r1, r2, r3);
    r1 = 0x9464u;
    _cfg_wr32((r1 + r4), r0);
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x9570u;
    _cfg_wr32((r0 + r4), r9);
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x11u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x23u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = (0x186218u) + (0xf4u);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r6 = (r4) + (0x9400u);
    r6 = (r6) + (0x1ccu);
    r1 = 0x1u;
    _cfg_wr32(r6, r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r5 = (r4) + (0x9000u);
    r5 = (r5) + (0x5d0u);
    r1 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[2] = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r1 = (r5) + (0x44u);
    r0 = _cfg_rd32((r5 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = 0x95c8u;
    _cfg_wr32((r5 + 0x38u), s[0]);
    _cfg_wr8((r5 + 0x58u), r10);
    r0 = _cfg_rd32((r0 + r4));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_001862a4; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_001862a4:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_001862d4; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_001862d4:;
    /* nop/hint */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00186928; }
L_001862e8:;
    r0 = 0x1u;
    r0 = __h18_call_0029bc1c(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029b0fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_00186340:;
    r0 = _cfg_rd8((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r0 = 0x9431u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186388; }
    r0 = 0x43dd68u;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018637c; }
    _cfg_wr8((r0 + 0x420u), r1);
    _cfg_wr32((r0 + 0x400u), r9);
    _cfg_wr32((r0 + 0x3fcu), r9);
L_0018637c:;
    r0 = 0x9431u;
    _cfg_wr8((r0 + r4), r9);
    goto L_00186928;
L_00186388:;
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186928;
L_001863c0:;
    r0 = _cfg_rd8((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00186928; }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x40cu), r9);
L_001863e4:;
    r0 = 0x21u;
    goto L_00181bb8;
L_001863ec:;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = 0x20u; }
    if (Z) { goto L_00186928; }
    goto L_00181bb8;
L_00186408:;
    /* nop/hint */
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    /* nop/hint */
    if (Z) { goto L_001867a4; }
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { goto L_0018660c; }
    r5 = (r4) + (0x6c00u);
    r1 = (r4) + (0x6000u);
    r0 = _cfg_rd8((r5 + 0xe0u));
    r1 = (r1) + (0xce0u);
    r0 = (r0) + (r8);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r1, r0);
    if (N != V) { r0 = 0x2u; }
    if (N != V) { _cfg_wr8(r1, r0); }
    if (N != V) { goto L_0018645c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8(r1, r9); }
L_0018645c:;
    r0 = (r4) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r1 = _cfg_rd8((r5 + 0xe0u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = _cfg_rd16((r0 + 0xe2u));
    if (!Z) { goto L_001864f0; }
    r0 = (r4) + ((r6 << 3u));
    r7 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = 0x0u;
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r7 = (r7) + (0x390u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0x3u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { r0 = 0xcu; }
    if (!C) { r0 = __h18_call_0029e01c(r0, r1, r2, r3); }
L_001864f0:;
    r0 = _cfg_rd8((r5 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018656c; }
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x390u));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00186538; }
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018656c;
L_00186538:;
    r1 = 0x3u;
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_0018655c; }
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018656c;
L_0018655c:;
    r0 = (r0) & ~(0x8000u);
    r1 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
L_0018656c:;
    r0 = _cfg_rd8((r5 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001865f4; }
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r0) + (0x390u);
    r2 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3 << 30u);
    r1 = (r3) | ((r1 >> 2u));
    (void)_cfg_sub_f(r2, (r1 >> 30u), N, Z, C, V);
    if (!Z) { goto L_001865c4; }
    r0 = _cfg_rd32((r0 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001865f4;
L_001865c4:;
    r0 = _cfg_rd32((r0 + 0x390u));
    r2 = 0x3u;
    (void)_cfg_sub_f(r2, (r1 >> 30u), N, Z, C, V);
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    if (!Z) { goto L_001865ec; }
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001865f4;
L_001865ec:;
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
L_001865f4:;
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_0018660c:;
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (!Z) { goto L_001867a4; }
    r0 = (r4) + (0x5200u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = (r4) + (0x9300u);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd16((r7 + 0x38u));
    r11 = 0x0u;
    r5 = r11;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x9000u); }
    if (!Z && (N == V)) { r0 = (r0) + (0x270u); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x14u), r0); }
    if (Z || (N != V)) { goto L_001866b4; }
L_00186650:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = _cfg_rd16((r6 + 0x1au));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r0 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001866a4; }
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r11 = _cfg_rd16((r0 + 0x3cu));
    goto L_001866b4;
L_001866a4:;
    r0 = _cfg_rd16((r7 + 0x38u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00186650; }
L_001866b4:;
    r0 = _cfg_rd32(r4);
    r2 = (sp) + (0x18u);
    r1 = r11;
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    r5 = (r4) + (0x6c00u);
    r6 = r0;
    r1 = _cfg_rd8((r5 + 0xe0u));
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0xce0u);
    r1 = (r1) + (r8);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    if (N != V) { r1 = _cfg_rd16((r7 + 0x3au)); }
    if (N != V) { _cfg_wr8(r0, r1); }
    r1 = _cfg_rd8s((r5 + 0xe0u));
    r2 = _cfg_rd16((r7 + 0x3au));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8(r0, r9); }
    if (!Z && (N == V)) { goto L_00186754; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00186754; }
    r6 = (r4) + (0x5200u);
    r6 = (r6) + (0x29u);
    r0 = _cfg_rd8((r1 + r6));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001867d0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r0 = (r4) + ((r1 << 1u));
    r0 = (r0) + (0x5200u);
    if (Z) { goto L_001867f8; }
    r0 = _cfg_rd16s((r0 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_00186788; }
    goto L_0018678c;
L_00186754:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x10u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001867bc; }
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r0 = 0xcu; }
    if (!C || Z) { goto L_0018678c; }
L_00186788:;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
L_0018678c:;
    r0 = _cfg_rd8s((r5 + 0xe0u));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001867a4:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018680c; }
    goto L_00186928;
L_001867bc:;
    r0 = 0xdu;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018678c;
L_001867d0:;
    r0 = (r4) + ((r1 << 1u));
    r0 = (r0) + (0x5200u);
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018678c;
L_001867f8:;
    r0 = _cfg_rd16((r0 + 0x10u));
    r0 = __h18_call_0029db40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018678c;
L_0018680c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0018683c; }
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00186860;
L_0018683c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00186860; }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00186860:;
    r0 = _cfg_rd32((r4 + 0x408u));
    r1 = 0x0u;
    goto L_00181bb8;
L_0018686c:;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1c8u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00186928; }
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001868a4; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { goto L_001868b4; }
    goto L_001868cc;
L_001868a4:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001868cc; }
    goto L_001868c0;
L_001868b4:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!Z) { goto L_001868cc; }
L_001868c0:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r5 + 0x18u), r0);
L_001868cc:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0xcu);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { goto L_001868f8; }
    r0 = (r4) + (0x9000u);
    _cfg_wr32((r0 + 0x10u), r9);
    _cfg_wr32((r0 + 0x14u), r9);
    _cfg_wr32((r0 + 0x18u), r9);
    _cfg_wr32((r0 + 0x1cu), r9);
    _cfg_wr32((r0 + 0x26cu), r9);
L_001868f8:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x1c8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40cu));
    r1 = 0x0u;
    r0 = __h18_call_0029feac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002a0f68(r0, r1, r2, r3); }
L_00186928:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x3fcu), r0);
    sp = (sp) + (0x1240u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
// DECOMP_FUNC(0x0019a3ec, 12900)


//
extern "C" u32 __h18_lift_0019a3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_DrawStereoViews");
extern "C" u32 __h18_lift_0019a3ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r9 = 0x0u;
    r11 = r9;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x4cu);
    _cfg_wr8((sp + 0x18u), r9);
    _cfg_wr8((sp + 0x1cu), r9);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r8 = 0x435de0u;
    r1 = _cfg_rd32(r0);
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x218u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd8(r8);
    _cfg_logic_f((r1) & (0x40u), N, Z);
    r10 = 0x1u;
    r5 = (r4) + (0x3000u);
    if (Z) { goto L_0019a4e0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019a4d8; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019a4ac; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019a4ac; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0019a4ac; }
    r3 = 0x1u;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x6u;
    r1 = (r3) + (0x190u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = (r0) + (0x2u);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    goto L_0019a4d8;
L_0019a4ac:;
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = 0x190u;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
L_0019a4d8:;
    _cfg_wr8(r8, r10);
    goto L_0019a608;
L_0019a4e0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019a604; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019a560; }
    r6 = (r4) + ((r0 << 4u));
    r0 = (r6) + (0x3400u);
    r0 = (r0) + (0x1au);
    r1 = 0x1u;
    r2 = _cfg_rd16((r0 + 0x2u));
    r0 = (r6) + (0x3400u);
    r0 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r1 = 0x2u; }
    r2 = 0x0u;
    r12 = 0x3u;
L_0019a524:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r3 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r2 = (r2) + (0x1u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019a524; }
    r0 = 0x342au;
    r1 = (r1) + (r2);
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019a5f0; }
L_0019a558:;
    r1 = (r1) + (0x1u);
    goto L_0019a5f0;
L_0019a560:;
    r6 = 0x2u;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019a590; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019a594; }
L_0019a590:;
    r6 = 0x1u;
L_0019a594:;
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x1au);
    r3 = 0x0u;
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r6 = (r6) + (0x1u); }
    r2 = 0x3u;
L_0019a5bc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r3 = (r3) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019a5bc; }
    r0 = 0x342au;
    r1 = (r6) + (r3);
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019a558; }
L_0019a5f0:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = 0x1u;
    r2 = 0x6u;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_0019a604:;
    _cfg_wr8(r8, r9);
L_0019a608:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r1 = (r4) + (0x3000u);
    r0 = (r0) + (0xa8u);
    r1 = (r1) + (0x344u);
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    r0 = _cfg_rd8((r8 + 0x1u));
    if (Z) { goto L_0019a660; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019a6a8; }
    r2 = 0x6u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x1u;
    r1 = r2;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x1u), r10);
    /* nop/hint */
    goto L_0019a6a8;
L_0019a660:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (!Z) { r6 = r7; }
    if (Z) { goto L_0019a6a8; }
L_0019a670:;
    r0 = (r6) + (0x2eu);
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (0x1u); }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0019a670; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = r7;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x1u), r9);
L_0019a6a8:;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x224u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x6b0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x22cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x24u), r0);
L_0019a6f4:;
    /* nop/hint */
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + ((r7 << 1u));
    r0 = (r0) + (0x5700u);
    r0 = _cfg_rd16s((r0 + 0x16u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0019a724; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0019a6f4; }
    r7 = (~(0x0u));
L_0019a724:;
    r0 = 0x20u;
    r6 = 0x0u;
    _cfg_wr8((r5 + 0x60u), r0);
L_0019a730:;
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0019a754; }
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0019a754:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0019a730; }
    r0 = _cfg_rd32((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x2eu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0019ccc4; case 1u: goto L_0019a828; case 2u: goto L_0019ccc4; case 3u: goto L_0019ab4c; case 4u: goto L_0019ab98; case 5u: goto L_0019ac88; case 6u: goto L_0019ccc4; case 7u: goto L_0019ccc4; case 8u: goto L_0019acd8; case 9u: goto L_0019acbc; case 10u: goto L_0019b818; case 11u: goto L_0019b7fc; case 12u: goto L_0019bbd8; case 13u: goto L_0019bbbc; case 14u: goto L_0019be7c; case 15u: goto L_0019bf80; case 16u: goto L_0019bfa8; case 17u: goto L_0019c0a8; case 18u: goto L_0019c0d0; case 19u: goto L_0019c110; case 20u: goto L_0019ccc4; case 21u: goto L_0019ccc4; case 22u: goto L_0019c28c; case 23u: goto L_0019ccc4; case 24u: goto L_0019c2cc; case 25u: goto L_0019ccc4; case 26u: goto L_0019ccc4; case 27u: goto L_0019ccc4; case 28u: goto L_0019c2f4; case 29u: goto L_0019ccc4; case 30u: goto L_0019ccc4; case 31u: goto L_0019c328; case 32u: goto L_0019ccc4; case 33u: goto L_0019ccc4; case 34u: goto L_0019c3b4; case 35u: goto L_0019c7f4; case 36u: goto L_0019c934; case 37u: goto L_0019c9ec; case 38u: goto L_0019ccc4; case 39u: goto L_0019ca24; case 40u: goto L_0019ccc4; case 41u: goto L_0019ccc4; case 42u: goto L_0019ca58; case 43u: goto L_0019caec; case 44u: goto L_0019cb58; case 45u: goto L_0019cba0; default: break; } }
    goto L_0019ccc4;
L_0019a828:;
    r0 = 0x59bcu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r2 = (sp) + (0x4u);
    r0 = (~(0x0u));
    r1 = (sp) + (0x1cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x10u), r10);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r3 = (~(0x0u));
    r2 = (r2) + (0x16u);
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019a934; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019a908; }
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0019a9d0; }
    goto L_0019ccc4;
L_0019a908:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019a9cc; }
    goto L_0019ccc4;
L_0019a934:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019a9d8; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    if (Z) { goto L_0019a9b8; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_00293074(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019a9b8:;
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019a9cc:;
    r0 = 0x0u;
L_0019a9d0:;
    r0 = __h18_call_00293074(r0, r1, r2, r3);
    goto L_0019ccc4;
L_0019a9d8:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x1cu));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019aa14; }
    r0 = r4;
    r0 = __h18_call_001909b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019c8cc; }
    goto L_0019c684;
L_0019aa14:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019aa60; }
    _cfg_wr8((r5 + 0x60u), r6);
    r0 = _cfg_rd8((r5 + 0x82u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019aa80; }
    r2 = 0x1u;
    r1 = 0x2du;
    r0 = r4;
    _cfg_wr8((r5 + 0x83u), r10);
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    goto L_0019c8d0;
L_0019aa60:;
    r6 = 0x9u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019bd1c; }
    goto L_0019aafc;
L_0019aa80:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0019ccc4; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00293074(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c684;
L_0019aafc:;
    r0 = 0x7fu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r6 = 0xau;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019ab2c:;
    r2 = 0x1u;
    r1 = 0x3u;
    r0 = r4;
    _cfg_wr8((r5 + 0x60u), r6);
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019ab4c:;
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ab98:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019abfc; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4cu));
    r0 = (r0) - (0x8u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_0019abd4; }
    r0 = r4;
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ca3c;
L_0019abd4:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ca3c;
L_0019abfc:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ac1c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    goto L_0019ac58;
L_0019ac1c:;
    r0 = _cfg_rd32((r5 + 0x4cu));
    r2 = 0x0u;
    r1 = 0x7u;
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d850(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ac58:;
    /* nop/hint */
    r0 = __h18_call_0028d850(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ac88:;
    r0 = (r4) + (0x1000u);
    r1 = 0x0u;
    r0 = (r0) + (0x1a0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x5918u;
    r2 = 0x0u;
    r1 = 0x6u;
    _cfg_wr32((r0 + r4), r10);
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x33u;
    /* nop/hint */
    goto L_0019c108;
L_0019acbc:;
    r2 = 0x1u;
    r1 = 0x8u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
L_0019acd8:;
    /* nop/hint */
    r0 = __h18_call_0028d838(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_002931f0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r0 = 0x525u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ad34; }
    r0 = 0x572cu;
    r0 = _cfg_rd16s((r0 + r4));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { _cfg_wr8((sp + 0x18u), r10); }
    goto L_0019adb4;
L_0019ad34:;
    r1 = 0xc8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x5700u);
    r6 = (sp) + (0x4u);
    r2 = _cfg_rd16s((r0 + 0x2au));
    r3 = (sp) + (0x18u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
    r6 = (r4) + (0x3400u);
    r6 = (r6) + (0xcu);
    r2 = _cfg_rd16s((r0 + 0x28u));
    _cfg_wr32(sp, r2);
    r3 = _cfg_rd16s((r0 + 0x26u));
    r2 = (r4) + (0x5400u);
    r0 = _cfg_rd32(r6);
    r2 = (r2) + (0x32cu);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ad9c; }
L_0019ad88:;
    r0 = r4;
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ad9c:;
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ad88; }
L_0019adb4:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019b2b4; }
    r7 = 0x0u;
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0xcu);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = _cfg_rd32(r0);
    r11 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ae40; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b0fc; }
    goto L_0019c684;
L_0019ae40:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ae84; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x68u), r9); }
    if (Z) { goto L_0019b1ec; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0019aff8; }
    r0 = (r6) - (0x1u);
    _cfg_wr32((r5 + 0x68u), r6);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0x68u));
    goto L_0019b010;
L_0019ae84:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x68u), r10); }
    if (Z) { goto L_0019b1ec; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019aecc; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019aecc; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr32((r5 + 0x68u), r0); }
    if (!Z) { goto L_0019b1ec; }
L_0019aecc:;
    r7 = 0x2u;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019aefc; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019af00; }
L_0019aefc:;
    r7 = 0x1u;
L_0019af00:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0019af34; }
    r0 = (r6) - (r7);
    r1 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x68u), r1);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0x68u));
    goto L_0019af50;
L_0019af34:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r6) - (r7);
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + ((r1 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16((r0 + 0x1cu));
    _cfg_wr32((r5 + 0x68u), r0);
L_0019af50:;
    /* nop/hint */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r7 = _cfg_rd32((r5 + 0x68u));
    r6 = r0;
    r0 = (~(0x0u));
    r1 = r7;
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019af8c; }
    r0 = r7;
    r0 = __h18_call_0028d5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
    if (Z) { goto L_0019af90; }
L_0019af8c:;
    r7 = 0x0u;
L_0019af90:;
    r8 = (r4) + (0x3400u);
    r8 = (r8) + (0x104u);
    r1 = 0x1u;
    _cfg_wr32(r8, r9);
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x5cu));
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r2 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_0019afd8; }
    r0 = __h18_call_0028d5b4(r0, r1, r2, r3);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r8, r0);
L_0019afd8:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_0019b1a8; }
    r0 = __h18_call_0028d5b4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r8, r0);
    goto L_0019b1a8;
L_0019aff8:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16((r0 + 0x1au));
    _cfg_wr32((r5 + 0x68u), r0);
L_0019b010:;
    /* nop/hint */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019b080; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r7 = _cfg_rd32((r5 + 0x68u));
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r1 = r7;
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b07c; }
    r0 = r7;
    r0 = __h18_call_0028d5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
    if (Z) { goto L_0019b080; }
L_0019b07c:;
    r7 = 0x0u;
L_0019b080:;
    r8 = (r4) + (0x3400u);
    r8 = (r8) + (0x104u);
    _cfg_wr32(r8, r9);
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x5cu));
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r2 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0019b0dc; }
    r1 = _cfg_rd16s((r0 + 0x2au));
    r1 = (0x0u) - (r1);
    _cfg_wr32(r8, r1);
L_0019b0dc:;
    r1 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_0019b1a8; }
    r0 = _cfg_rd16s((r0 + 0x2au));
    r0 = (r0) - (0x1u);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r8, r0);
    goto L_0019b1a8;
L_0019b0fc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0019b138; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_0028d58c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    _cfg_wr32((r8 + 0xcu), r6);
    r0 = _cfg_rd32((r5 + 0x68u));
    goto L_0019b150;
L_0019b138:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d4f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
L_0019b150:;
    /* nop/hint */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0019b194; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = _cfg_rd32(r0);
    r0 = _cfg_rd16((r6 + 0x20u));
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0019b1a8; }
L_0019b194:;
    r0 = _cfg_rd32((r5 + 0x68u));
    r7 = 0x1u;
    r0 = __h18_call_0028d5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
L_0019b1a8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019b1dc; }
    r0 = _cfg_rd32((r6 + 0x28u));
    _cfg_logic_f((r0) & (0x1e0u), N, Z);
    if (!Z) { r1 = (r0 << 23u); }
    r0 = (r0) & (0x1e0u);
    if (!Z) { (void)_cfg_sub_f(r10, (r1 >> 28u), N, Z, C, V); }
    if (!Z) { r2 = 0x6u; }
    if (!Z) { (void)_cfg_sub_f(r2, (r1 >> 28u), N, Z, C, V); }
    if (Z) { r11 = 0x1u; }
    (void)_cfg_sub_f(r0, 0xa0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
L_0019b1dc:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019c684; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019b218; }
L_0019b1ec:;
    r0 = (r4) + (0x1000u);
    r1 = 0x0u;
    r0 = (r0) + (0x1a0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x12u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019b218:;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019b298; }
    r1 = 0x1010101u;
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x5cu);
    r6 = 0x0u;
    _cfg_wr32(r0, r1);
L_0019b238:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0019b264; }
    r0 = (r4) + (r6);
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x5du);
    _cfg_wr8(r0, r9);
L_0019b264:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0019b238; }
    r2 = 0x1u;
    r1 = 0x16u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x38u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019b298:;
    r2 = 0x1u;
    r1 = 0x14u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019b2b4:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019b370; }
    r0 = 0x3504u;
    r1 = 0x1u;
    _cfg_wr32((r0 + r4), r9);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32(r0, r9);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r9);
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c684;
L_0019b370:;
    r6 = 0x9u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019b3a8; }
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_0019c8d0;
L_0019b3a8:;
    r0 = 0x7fu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b3d8; }
    r6 = 0xau;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ab2c; }
L_0019b3d8:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r2 = (sp) + (0x4u);
    r0 = (~(0x0u));
    r1 = (sp) + (0x1cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x10u), r10);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r3 = (~(0x0u));
    r2 = (r2) + (0x16u);
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    if (Z) { goto L_0019b470; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019b484; }
    goto L_0019b508;
L_0019b470:;
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b508; }
L_0019b484:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = 0x3504u;
    r2 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r9);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32(r0, r9);
    _cfg_wr32((r1 + r4), r9);
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0019be68; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0019be68; }
    goto L_0019ccc4;
L_0019b508:;
    r6 = (r4) + (0x3400u);
    r6 = (r6) + (0xcu);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r7 = (r4) + (0x3400u);
    r7 = (r7) + (0x104u);
    r6 = (r8) + (r1);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    r1 = 0x1u;
    _cfg_wr32(r0, r9);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32(r0, r9);
    r0 = r4;
    _cfg_wr32(r7, r9);
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ccc4; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019b5a8; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0019b6fc; }
    goto L_0019b710;
L_0019b5a8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019b5e4; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b5e4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019ccc4; }
L_0019b5e4:;
    r8 = 0x2u;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b614; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019b618; }
L_0019b614:;
    r8 = 0x1u;
L_0019b618:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = (r6) - (r8); }
    if (!Z) { r6 = (r0) + (0x1u); }
    if (!Z) { goto L_0019b654; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r6) - (r8);
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + ((r1 << 1u));
    r0 = (r0) + (0x3400u);
    r6 = _cfg_rd16((r0 + 0x1cu));
L_0019b654:;
    r0 = r6;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r8 = r0;
    r0 = (~(0x0u));
    r1 = r6;
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (!Z) { r0 = __h18_call_0028d5c4(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x5cu));
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r2 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_0019b6c8; }
    r0 = __h18_call_0028d5b4(r0, r1, r2, r3);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x460u);
    _cfg_wr32(r1, r0);
L_0019b6c8:;
    r0 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_0019ccc4; }
    r0 = __h18_call_0028d5b4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x460u);
    _cfg_wr32(r1, r0);
    goto L_0019ccc4;
L_0019b6fc:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x3400u);
    r6 = _cfg_rd16((r0 + 0x1au));
L_0019b710:;
    r0 = r6;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019b764; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r1 = r6;
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (!Z) { r0 = __h18_call_0028d5c4(r0, r1, r2, r3); }
L_0019b764:;
    r0 = r6;
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x5cu));
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r2 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x470u);
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0019b7c8; }
    r1 = _cfg_rd16s((r0 + 0x2au));
    r1 = (0x0u) - (r1);
    _cfg_wr32(r7, r1);
    r2 = _cfg_rd32((r5 + 0x5cu));
    r2 = (r4) + ((r2 << 2u));
    r2 = (r2) + (0x3000u);
    r2 = (r2) + (0x460u);
    _cfg_wr32(r2, r1);
L_0019b7c8:;
    r1 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_0019ccc4; }
    r0 = _cfg_rd16s((r0 + 0x2au));
    r0 = (r0) - (0x1u);
    r0 = (0x0u) - (r0);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x460u);
    _cfg_wr32(r1, r0);
    goto L_0019ccc4;
L_0019b7fc:;
    r2 = 0x1u;
    r1 = 0xau;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
L_0019b818:;
    /* nop/hint */
    r0 = __h18_call_0028d838(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_002931f0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r1 = 0xc8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x5700u);
    r6 = (sp) + (0x4u);
    r2 = _cfg_rd16s((r0 + 0x2au));
    r3 = (sp) + (0x18u);
    r8 = (r4) + (0x3400u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
    r8 = (r8) + (0xcu);
    r2 = _cfg_rd16s((r0 + 0x28u));
    _cfg_wr32(sp, r2);
    r3 = _cfg_rd16s((r0 + 0x26u));
    r2 = (r4) + (0x5400u);
    r0 = _cfg_rd32(r8);
    r2 = (r2) + (0x32cu);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ad88; }
    r0 = _cfg_rd32(r8);
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ad88; }
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r7 = 0x0u; }
    if (!Z) { r6 = 0x1u; }
    if (Z) { goto L_0019b9ac; }
L_0019b8d0:;
    r0 = r6;
    r0 = __h18_call_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019b8f4; }
    r0 = r6;
    r0 = __h18_call_0028ec44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (0x1u); }
L_0019b8f4:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3cu, N, Z, C, V);
    if (!C || Z) { goto L_0019b8d0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019b990; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x3400u);
    r6 = _cfg_rd16((r0 + 0x80u));
    r0 = r6;
    r0 = __h18_call_0028d27c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019c684; }
    r0 = r6;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019b974; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_logic_f((r0) & (0x1e0u), N, Z);
    if (!Z) { r0 = (r0 << 23u); }
    if (!Z) { (void)_cfg_sub_f(r10, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { r1 = 0x6u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 28u), N, Z, C, V); }
    if (Z) { goto L_0019b1ec; }
L_0019b974:;
    r2 = 0x1u;
    r1 = 0x15u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019b990:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019b9ac:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019ba00; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    goto L_0019c8d0;
L_0019ba00:;
    r6 = 0x9u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019ba44; }
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ba44:;
    r0 = 0x7fu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019baa0; }
    r6 = 0xau;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019baa0; }
L_0019ba74:;
    r2 = 0x1u;
    r1 = 0x3u;
    r0 = r4;
    _cfg_wr8((r5 + 0x60u), r6);
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019baa0:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r2 = (sp) + (0x4u);
    r0 = (~(0x0u));
    r1 = (sp) + (0x1cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x10u), r10);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r3 = (~(0x0u));
    r2 = (r2) + (0x16u);
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bb3c; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019bb68; }
    goto L_0019ccc4;
L_0019bb3c:;
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019bb68:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0019be68; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0019be68; }
    goto L_0019ccc4;
L_0019bbbc:;
    r2 = 0x1u;
    r1 = 0xcu;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
L_0019bbd8:;
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r1 = 0xc8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x5700u);
    r6 = (sp) + (0x4u);
    r2 = _cfg_rd16s((r0 + 0x2au));
    r3 = (sp) + (0x18u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
    r6 = (r4) + (0x3400u);
    r6 = (r6) + (0xcu);
    r2 = _cfg_rd16s((r0 + 0x28u));
    _cfg_wr32(sp, r2);
    r3 = _cfg_rd16s((r0 + 0x26u));
    r2 = (r4) + (0x5400u);
    r0 = _cfg_rd32(r6);
    r2 = (r2) + (0x32cu);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ad88; }
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ad88; }
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019bcac; }
    r0 = (r4) + (0x1000u);
    r1 = 0x0u;
    r0 = (r0) + (0x1a0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x12u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019bcac:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019bd00; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c684;
L_0019bd00:;
    r6 = 0x9u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bd3c; }
L_0019bd1c:;
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = r4;
    _cfg_wr8((r5 + 0x60u), r6);
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019bd3c:;
    r0 = 0x7fu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bd6c; }
    r6 = 0xau;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ba74; }
L_0019bd6c:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r2 = (sp) + (0x4u);
    r0 = (~(0x0u));
    r1 = (sp) + (0x1cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x10u), r10);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r3 = (~(0x0u));
    r2 = (r2) + (0x16u);
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    if (Z) { goto L_0019be04; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019be18; }
    goto L_0019ccc4;
L_0019be04:;
    r1 = 0x1u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019be18:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0019be68; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0019ccc4; }
L_0019be68:;
    r0 = r4;
    r0 = __h18_call_001909b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019be7c:;
    r0 = _cfg_rd32((r5 + 0x40u));
    r0 = __h18_call_0028de4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bee8; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bee8; }
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0019beec; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x16cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_0019beec; }
    r0 = _cfg_rd32((r5 + 0x40u));
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (Z) { r0 = __h18_call_00338e6c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0019beec;
L_0019bee8:;
    r11 = 0x1u;
L_0019beec:;
    r6 = 0x0u;
L_0019bef0:;
    r0 = _cfg_rd32((r5 + 0x44u));
    r1 = (r6) + ((r6 << 1u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019bf28; }
    r0 = ((r6 << 3u)) - (r6);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x33cu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019bf38; }
L_0019bf28:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0019bef0; }
    goto L_0019ccc4;
L_0019bf38:;
    r0 = (r4) + (0x8e0u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r2 = 0x1u;
    r1 = 0xfu;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x2000000u);
    _cfg_wr32(r1, r2);
    goto L_0019ccc4;
L_0019bf80:;
    r0 = _cfg_rd8((r5 + 0x7fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r2 = 0x1u;
    r1 = 0x1eu;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019bfa8:;
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r8 = r0;
    r6 = 0x0u;
L_0019bfe4:;
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (N == V) { goto L_0019bffc; }
    r0 = _cfg_rd32((r5 + 0x44u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0019c014; }
L_0019bffc:;
    r0 = ((r6 << 3u)) - (r6);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x138u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_0019c014:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0019bfe4; }
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019ccc4; }
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019ccc4; }
    r0 = ((r7 << 3u)) - (r7);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xacu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r0 = _cfg_rd32((r5 + 0x44u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019ccc4; }
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x1ccu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r1 = _cfg_rd32((r5 + 0x54u));
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c0a8:;
    r0 = _cfg_rd8((r5 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r2 = _cfg_rd8s((r5 + 0x7eu));
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_0028d1d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c0d0:;
    r0 = r4;
    r0 = __h18_call_00198fcc(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r1 = 0x0u;
    r0 = (r0) + (0x1a0u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r2 = 0x0u;
    r1 = 0x13u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x38u;
L_0019c108:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_0019ccc4;
L_0019c110:;
    r6 = (r4) + (0x5700u);
    r6 = (r6) + (0x5du);
    _cfg_wr8(r6, r9);
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019c160; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c180; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c180; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c24c; }
L_0019c160:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019c2c4; }
    goto L_0019c258;
L_0019c180:;
    (void)_cfg_sub_f(r7, 0x11u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x60u), r10); }
    if (Z) { goto L_0019ccc4; }
    r0 = 0x575cu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r1 = (r4) + (0x5400u);
    r1 = (r1) + (0x358u);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019c21c; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r3 = 0x0u;
    if (!Z) { goto L_0019c1cc; }
    r12 = 0x5788u;
    r3 = 0x1u;
    _cfg_wr8((r12 + r4), r9);
L_0019c1cc:;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019c21c; }
L_0019c1d4:;
    r2 = (r3) + (0x1u);
    r12 = (r3) + ((r3 << 1u));
    r3 = (r12) + ((r3 << 3u));
    r12 = (r2) + ((r2 << 1u));
    r3 = (r4) + ((r3 << 2u));
    r12 = (r12) + ((r2 << 3u));
    r3 = (r3) + (0x5400u);
    r12 = (r4) + ((r12 << 2u));
    r3 = (r3) + (0x388u);
    r12 = (r12) + (0x5400u);
    r12 = (r12) + (0x388u);
    _cfg_wr8(r3, r9);
    r3 = (r2) + (0x1u);
    _cfg_wr8(r12, r9);
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019c1d4; }
L_0019c21c:;
    r0 = (r7) + ((r7 << 1u));
    r1 = 0x5460u;
    r0 = (r0) + ((r7 << 3u));
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r0 = (r0) + (0x5000u);
    r0 = (r0) + (0x470u);
    _cfg_wr8(r0, r10);
    _cfg_wr8(r6, r10);
    goto L_0019ccc4;
L_0019c24c:;
    (void)_cfg_sub_f(r7, 0x11u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r9); }
    goto L_0019ccc4;
L_0019c258:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019c2c4; }
    goto L_0019ccc4;
L_0019c28c:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019c2c4; }
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019c2c4:;
    _cfg_wr8((r5 + 0x60u), r6);
    goto L_0019ccc4;
L_0019c2cc:;
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019ccc4; }
    r1 = _cfg_rd32((r5 + 0x54u));
    r2 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c2f4:;
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019ccc4; }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1du;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c328:;
    r0 = _cfg_rd8((r5 + 0x81u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019c398; }
    r0 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V);
    if (N == V) { goto L_0019c35c; }
    r0 = (r4) + (0x1000u);
    r1 = 0x0u;
    r0 = (r0) + (0x344u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c35c:;
    /* nop/hint */
    if (!Z) { goto L_0019c380; }
    r0 = (r4) + (0x1000u);
    r1 = 0xau;
    r0 = (r0) + (0x344u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c380:;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x344u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019c398:;
    r2 = 0x1u;
    r1 = 0x20u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c3b4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_0019c428; }
    r0 = 0x1fc4u;
    r0 = _cfg_rd16s((r0 + r2));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_0019c428; }
    r2 = (r2) + (0x1fc0u);
    r0 = 0x0u;
    r12 = _cfg_rd32(r2);
    r3 = (~(0x0u));
    r1 = (r0) + (0x4u);
L_0019c3ec:;
    r2 = (r0) + ((r0 << 4u));
    r2 = (r2) + ((r0 << 6u));
    r2 = _cfg_rd32((r12 + (r2 << 3u)));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_0019c408; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (Z) { r3 = r0; }
L_0019c408:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019c3ec; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (C) { goto L_0019c428; }
    r0 = (r3) + (0x1u);
    _cfg_wr32((r5 + 0x3f8u), r0);
    _cfg_wr32((r5 + 0x3ecu), r0);
L_0019c428:;
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r8 = r0;
    r7 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = r0;
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    r2 = (r2) + (0x4eu);
    r1 = 0x0u;
    r0 = r7;
    _cfg_wr32((sp + 0x10u), r10);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c5a0; }
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r0 = (r4) + (0x3400u);
    _cfg_wr32((r0 + 0x60u), r9);
    _cfg_wr32((r0 + 0x64u), r9);
    _cfg_wr32((r0 + 0x68u), r9);
    _cfg_wr32((r0 + 0x6cu), r9);
    if (Z) { goto L_0019c4d8; }
    r0 = r4;
    r0 = __h18_call_0028d090(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c4d8:;
    _cfg_wr32((r0 + 0x70u), r9);
    _cfg_wr32((r0 + 0x74u), r9);
    _cfg_wr32((r0 + 0x78u), r9);
    _cfg_wr32((r0 + 0x7cu), r9);
    r2 = sp;
    r1 = (sp) + (0xcu);
    r0 = r4;
    _cfg_wr16((sp + 0xcu), r9);
    _cfg_wr16(sp, r9);
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_0019c578; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r12 = 0x9107u;
    r0 = (r0) + (r6);
    r1 = _cfg_rd16s(sp);
    r12 = _cfg_rd8s((r0 + r12));
    r0 = (r4) + ((r6 << 2u));
    r3 = (r0) + (0x3000u);
    r2 = (r0) + (0x3000u);
    r3 = (r3) + (0x470u);
    r2 = (r2) + (0x460u);
    r0 = r12;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd16s(sp); }
    if (N != V) { r0 = __h18_call_002b4854(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c578:;
    r3 = (r4) + (0x3000u);
    r2 = (r4) + (0x3000u);
    r1 = _cfg_rd16s(sp);
    r3 = (r3) + (0x470u);
    r2 = (r2) + (0x460u);
    r0 = (~(0x0u));
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c5a0:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019c634; }
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x5cu);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c8b0; }
    goto L_0019c88c;
L_0019c60c:;
    r0 = (r4) + (0x3400u);
    _cfg_wr32((r0 + 0x60u), r9);
    _cfg_wr32((r0 + 0x64u), r9);
    _cfg_wr32((r0 + 0x68u), r9);
    _cfg_wr32((r0 + 0x6cu), r9);
    _cfg_wr32((r0 + 0x70u), r9);
    _cfg_wr32((r0 + 0x74u), r9);
    _cfg_wr32((r0 + 0x78u), r9);
    _cfg_wr32((r0 + 0x7cu), r9);
    goto L_0019c8cc;
L_0019c634:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019c68c; }
    r0 = (r4) + (0x3400u);
    _cfg_wr32((r0 + 0x60u), r9);
    _cfg_wr32((r0 + 0x64u), r9);
    _cfg_wr32((r0 + 0x68u), r9);
    _cfg_wr32((r0 + 0x6cu), r9);
    _cfg_wr32((r0 + 0x70u), r9);
    _cfg_wr32((r0 + 0x74u), r9);
    _cfg_wr32((r0 + 0x78u), r9);
    _cfg_wr32((r0 + 0x7cu), r9);
L_0019c674:;
    r1 = _cfg_rd32((r5 + 0x4cu));
    r2 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
L_0019c684:;
    r0 = 0x100016eu;
    goto L_0019c8d0;
L_0019c68c:;
    r1 = 0x1u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r4) + (0x3400u); }
    if (Z) { goto L_0019ccc4; }
L_0019c6a4:;
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x60u), r9);
    _cfg_wr32((r6 + 0x64u), r9);
    _cfg_wr32((r6 + 0x68u), r9);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    _cfg_wr32((r6 + 0x6cu), r9);
    if (Z) { goto L_0019c6ec; }
    r0 = r4;
    r0 = __h18_call_0028d090(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c7dc; }
    goto L_0019ccc4;
L_0019c6ec:;
    _cfg_wr32((r6 + 0x70u), r9);
    _cfg_wr32((r6 + 0x74u), r9);
    _cfg_wr32((r6 + 0x78u), r9);
    _cfg_wr32((r6 + 0x7cu), r9);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x8u);
    r0 = r4;
    _cfg_wr16((sp + 0x8u), r9);
    _cfg_wr16((sp + 0x4u), r9);
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_0019c79c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = (r4) + ((r7 << 2u));
    r0 = (r0) + (r7);
    r0 = (r0) + (0x9100u);
    r3 = (r1) + (0x3000u);
    r2 = (r1) + (0x3000u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r1 = _cfg_rd16s((sp + 0x4u));
    r3 = (r3) + (0x470u);
    r2 = (r2) + (0x460u);
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0019ccc4; }
    r0 = _cfg_rd16s((sp + 0x4u));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r1 = _cfg_rd8((r0 + 0x6au));
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (Z) { goto L_0019c7c4; }
    goto L_0019ccc4;
L_0019c79c:;
    r3 = (r4) + (0x3000u);
    r2 = (r4) + (0x3000u);
    r1 = _cfg_rd16s((sp + 0x4u));
    r3 = (r3) + (0x470u);
    r2 = (r2) + (0x460u);
    r0 = (~(0x0u));
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019c7c4:;
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r0 = (r1) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019ccc4; }
L_0019c7dc:;
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c6a4;
L_0019c7f4:;
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r6 = 0x0u;
    r7 = r0;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0019c848; }
L_0019c814:;
    r0 = (r4) + ((r6 << 1u));
    r0 = (r0) + (0x5700u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c8a8; }
    r6 = (r6) + (0x1u);
    r0 = r7;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0019c814; }
L_0019c848:;
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019c8d8; }
    r0 = 0x270fu;
    r1 = 0x1u;
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019c8b0; }
L_0019c88c:;
    r2 = 0x1u;
    r1 = 0x26u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c60c;
L_0019c8a8:;
    _cfg_wr8((sp + 0x18u), r10);
    goto L_0019c848;
L_0019c8b0:;
    r2 = 0x1u;
    r1 = 0x25u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c60c;
L_0019c8cc:;
    r0 = 0x100016du;
L_0019c8d0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_0019ccc4;
L_0019c8d8:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (Z) { goto L_0019ccc4; }
    r0 = (r4) + (0x3400u);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x60u), r9);
    _cfg_wr32((r0 + 0x64u), r9);
    _cfg_wr32((r0 + 0x68u), r9);
    _cfg_wr32((r0 + 0x6cu), r9);
    _cfg_wr32((r0 + 0x70u), r9);
    _cfg_wr32((r0 + 0x74u), r9);
    _cfg_wr32((r0 + 0x78u), r9);
    _cfg_wr32((r0 + 0x7cu), r9);
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    goto L_0019c8d0;
L_0019c934:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x5700u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    if (Z) { _cfg_wr8((sp + 0x18u), r10); }
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019c9cc; }
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r2 = 0x1u;
    if (Z) { goto L_0019c9b4; }
    r1 = 0x26u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019c9b4:;
    r1 = 0x25u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019c9cc:;
    r6 = 0x1u;
    r1 = r6;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    if (!Z) { goto L_0019c674; }
    goto L_0019ccc4;
L_0019c9ec:;
    /* nop/hint */
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019ccc4; }
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x26u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ca24:;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019ca3c:;
    r1 = _cfg_rd32((r5 + 0x4cu));
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019ca58:;
    r0 = _cfg_rd8((r5 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r6 = 0x0u;
L_0019ca74:;
    r1 = 0x0u;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0019ca74; }
    r6 = 0x0u;
L_0019ca9c:;
    r2 = 0x0u;
    r0 = ((r6 << 3u)) - (r6);
    r1 = r2;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0019ca9c; }
    r0 = 0x11u;
    _cfg_wr32((r5 + 0x54u), r0);
    r2 = 0x1u;
    r1 = 0x10u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019caec:;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028cd78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r0 = __h18_call_0028cd5c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ((r0) & 0xFFFFu); }
    if (!Z) { r0 = __h18_call_0028cd04(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0028ccb0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r8 + 0x4u), r0);
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x2cu;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019cb58:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r4) + (0x1000u);
    r1 = r2;
    r0 = (r0) + (0x2b8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019cba0:;
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r7 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = r0;
    r2 = (r4) + (0x5700u);
    _cfg_wr32(sp, r0);
    r2 = (r2) + (0x4eu);
    r1 = 0x0u;
    r0 = r7;
    _cfg_wr32((sp + 0x10u), r10);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019cc34; }
    r0 = r7;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ccc4; }
L_0019cc04:;
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x5cu), r0);
    r0 = r4;
    r0 = __h18_call_0028ec90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ccc4;
L_0019cc34:;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019cc04; }
    r6 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x60u), r6); }
    r1 = _cfg_rd8s((sp + 0x18u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0019ccc4; }
    r0 = r7;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_0019ccb4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019ccc4; }
    r0 = (r4) + (r6);
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd8((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ccc4; }
    goto L_0019cd64;
L_0019ccb4:;
    r0 = 0x38ccu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019cd64; }
L_0019ccc4:;
    r0 = (r4) + (0x3800u);
    r0 = (r0) + (0xccu);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r4) + (0x3800u);
    r0 = (r0) + (0xd1u);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (r4) + (0x800u);
    s[16] = 0x3e20d97cu;
    s[17] = 0x3f800000u;
    s[18] = 0x3dcccccdu;
    r0 = (r0) + (0x1f8u);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x20u), r0);
L_0019ccf8:;
    r6 = (r4) + (r8);
    r10 = (r6) + (0x3700u);
    r0 = _cfg_rd8((r10 + 0xbcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019cdc0; }
    r0 = (r4) + ((r8 << 2u));
    r1 = (r0) + (0x3000u);
    r1 = (r1) + (0x7f0u);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    if (N != V) { r0 = (r2) + (0x1u); }
    if (N != V) { _cfg_wr32(r1, r0); }
    if (N != V) { goto L_0019cd54; }
    r3 = 0x37bcu;
    r12 = (r0) + (0x3400u);
    r2 = 0x0u;
    r12 = (r12) + (0x3c8u);
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x3dcu);
    _cfg_wr8((r3 + r6), r2);
    _cfg_wr32(r12, r2);
    _cfg_wr32(r0, r2);
    _cfg_wr32(r1, r2);
L_0019cd54:;
    r0 = _cfg_rd8((r10 + 0xbcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ce84; }
    goto L_0019cdc0;
L_0019cd64:;
    _cfg_wr32((r5 + 0x5cu), r6);
    r0 = r4;
    _cfg_wr8((r5 + 0x83u), r9);
    r0 = __h18_call_0019931c(r0, r1, r2, r3);
    r6 = 0x0u;
L_0019cd78:;
    r2 = 0x0u;
    r0 = ((r6 << 3u)) - (r6);
    r1 = r2;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0019cd78; }
    r1 = _cfg_rd32((r5 + 0x5cu));
    r2 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0028d1d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019c8cc;
L_0019cdc0:;
    r7 = (r6) + (0x3800u);
    r0 = _cfg_rd8((r7 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r7 + 0xd1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019ce84; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019cf18; }
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (Z) { goto L_0019ce84; }
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = (r0) + (r8);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019ce1c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ce1c; }
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0019ce30; }
L_0019ce1c:;
    r1 = 0x38ccu;
    r0 = 0x1u;
    _cfg_wr8((r1 + r6), r0);
    r0 = 0x1000188u;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
L_0019ce30:;
    r0 = _cfg_rd8((r7 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ce84; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019cf3c; }
    r0 = ((r8 << 3u)) - (r8);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x8u;
    r7 = (r4) + ((r0 << 2u));
    r0 = (r7) + (0x800u);
    r0 = (r0) + (0x1f8u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r0 = (r7) + (0xc00u);
    r0 = (r0) + (0x28u);
    r1 = 0x6u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_0019ce74:;
    r2 = 0x0u;
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0028dce4(r0, r1, r2, r3);
L_0019ce84:;
    r9 = (r4) + ((r8 << 2u));
    r0 = (r9) + (0x3800u);
    r0 = (r0) + (0x5cu);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r1) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32(r0, r1); }
    r0 = (r6) + (0x3800u);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd8((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019cedc; }
    r0 = (r9) + (0x3800u);
    r0 = (r0) + (0xa4u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (Z || (N != V)) { goto L_0019cedc; }
    r1 = 0x389cu;
    r0 = 0x0u;
    _cfg_wr8((r1 + r6), r0);
L_0019cedc:;
    r0 = (r4) + ((r8 << 1u));
    r7 = (r0) + (0x5900u);
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd16((r7 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019d248; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0019d248; case 1u: goto L_0019cf58; case 2u: goto L_0019cf84; case 3u: goto L_0019cfd8; case 4u: goto L_0019d0c8; case 5u: goto L_0019d23c; default: break; } }
    goto L_0019d248;
L_0019cf18:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0019ce30; }
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
    goto L_0019ce30;
L_0019cf3c:;
    r0 = _cfg_rd32((sp + 0x20u));
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019ce74;
L_0019cf58:;
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x3d0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { goto L_0019d248; }
L_0019cf7c:;
    _cfg_wr16((r7 + 0x50u), r0);
    goto L_0019d248;
L_0019cf84:;
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1600u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (Z) { goto L_0019d248; }
    goto L_0019cf7c;
L_0019cfd8:;
    r0 = (r9) + (0x5800u);
    s[0] = _cfg_rd32((r0 + 0x164u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((r0 + 0x164u), s[0]);
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((sp + 0x40u), r0);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x830u);
    r11 = r0;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d0b4; }
    r0 = _cfg_rd16((r7 + 0x5au));
    r0 = (r0) + (0x1u);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr16((r7 + 0x5au), r0);
    if (!C) { goto L_0019d248; }
    r0 = 0x0u;
    _cfg_wr16((r7 + 0x5au), r0);
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (0x1600u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (0x1600u);
    r0 = _cfg_rd16s((r0 + 0x18u));
    r0 = (r0) + (r11);
    _cfg_wr16((r7 + 0x7eu), r0);
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (0x1600u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (0x1600u);
    r0 = _cfg_rd16s((r0 + 0x1au));
    r1 = 0x4u;
    r0 = (r0) + (r11);
    _cfg_wr16((r7 + 0x50u), r1);
    _cfg_wr16((r7 + 0x88u), r0);
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = 0xcu;
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x3d0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = 0xfu;
    r0 = (r0) + (0x1600u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019d248;
L_0019d0b4:;
    r0 = r11;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019d248;
L_0019d0c8:;
    r0 = _cfg_rd16((r7 + 0x5au));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (C) { goto L_0019d1d4; }
    r1 = 0xbbau;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = r0;
    r0 = ((r8 << 3u)) - (r8);
    r1 = _cfg_rd16((r2 + 0x4u));
    r0 = (r0) + ((r0 << 2u));
    r3 = _cfg_rd16((r7 + 0x5au));
    r1 = (r1) & ~(0x8000u);
    r0 = (r4) + ((r0 << 2u));
    r1 = (r1 >> 1u);
    s[0] = r1;
    r0 = (r0) + (0x1400u);
    r3 = (r3) + (0x1u);
    s[2] = _cfg_rd32((r0 + 0x228u));
    s[1] = _cfg_rd32((r0 + 0x22cu));
    r0 = ((r3) & 0xFFFFu);
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r2 = _cfg_rd16((r2 + 0x6u));
    _cfg_wr16((r7 + 0x5au), r0);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r2 = (r2) & ~(0x8000u);
    s[5] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    r1 = (r2 >> 1u);
    r2 = _cfg_rd16s((r7 + 0x7eu));
    s[1] = r1;
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = r0;
    r0 = _cfg_rd16s((r7 + 0x92u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r0) - (r2);
    s[4] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    r0 = s[0];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = (r0) + (r1);
    s[0] = r0;
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r7 + 0xa6u), r0);
    r0 = _cfg_rd16s((r7 + 0x9cu));
    r1 = _cfg_rd16s((r7 + 0x88u));
    r0 = (r0) - (r1);
    r0 = (r0) - (r2);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r7 + 0xb0u), r0);
    if (!C) { goto L_0019d1d4; }
    r0 = 0x5978u;
    r1 = 0x1u;
    _cfg_wr8((r0 + r6), r1);
L_0019d1d4:;
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r11 = (r4) + ((r0 << 2u));
    r0 = (r11) + (0x1000u);
    r0 = (r0) + (0x3d0u);
    _cfg_wr32(sp, r0);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r11) + (0x1600u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d248; }
    r0 = (r11) + (0x1600u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d248; }
    r0 = 0x0u;
    r1 = 0x5u;
    _cfg_wr16((r7 + 0x5au), r0);
    _cfg_wr16((r7 + 0x50u), r1);
    goto L_0019d248;
L_0019d23c:;
    r0 = _cfg_rd16((r7 + 0x5au));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r7 + 0x5au), r0);
L_0019d248:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd8((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019d2dc; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019d334; }
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r11 = (r4) + ((r0 << 2u));
    r0 = (r11) + (0x800u);
    r0 = (r0) + (0x1f8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d2dc; }
    r0 = (r11) + (0xc00u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d2dc; }
    r11 = (r9) + (0x3400u);
    r11 = (r11) + (0xcu);
    r0 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019d2c4; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
L_0019d2c4:;
    r0 = 0x38ccu;
    r2 = 0x0u;
    r3 = 0x1u;
    r1 = (r0) + (0x5u);
    _cfg_wr8((r0 + r6), r2);
    _cfg_wr8((r1 + r6), r3);
L_0019d2dc:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019d4d0; }
    r0 = (r6) + (0x5900u);
    _cfg_wr32((sp + 0x40u), r0);
    r1 = _cfg_rd8((r0 + 0x25u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019d4d0; }
    r11 = (r9) + (0x5800u);
    r11 = (r11) + (0x12cu);
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r11, r0);
    r1 = _cfg_rd16s((r7 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019d474; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z) { goto L_0019d364; }
    goto L_0019d3f4;
L_0019d334:;
    r0 = _cfg_rd32((sp + 0x20u));
    r7 = 0x0u;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d4d0; }
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = 0x1u;
    _cfg_wr8(r1, r7);
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr8(r1, r0);
    goto L_0019d4d0;
L_0019d364:;
    r1 = (r9) + (0x3400u);
    r1 = (r1) + (0xcu);
    _cfg_wr32((sp + 0x44u), r1);
    r2 = _cfg_rd16((r0 + 0x46u));
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_0019d4d0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019d394; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_0019d394:;
    r2 = _cfg_rd32(sp);
    r1 = 0x1u;
    r0 = _cfg_rd16s((r2 + 0x46u));
    r0 = __h18_call_00294568(r0, r1, r2, r3);
    r2 = _cfg_rd32(sp);
    r0 = _cfg_rd32((sp + 0x44u));
    r3 = _cfg_rd32((sp + 0x38u));
    r12 = 0x0u;
    r2 = _cfg_rd16((r2 + 0x46u));
    r1 = (r3) + (0x3800u);
    r3 = 0x38d1u;
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd16((r7 + 0x40u));
    _cfg_wr16((r1 + 0xf4u), r0);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd16((r0 + 0x2au));
    _cfg_wr16((r1 + 0xd6u), r0);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd16((r0 + 0x2cu));
    _cfg_wr16((r1 + 0xe0u), r0);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd8((r0 + 0x48u));
    _cfg_wr16((r1 + 0xeau), r0);
    _cfg_wr8((r3 + r6), r12);
L_0019d3f4:;
    r1 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!Z) { goto L_0019d420; }
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = _cfg_rd8((r0 + 0x4au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019d4d0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    /* nop/hint */
    r0 = __h18_call_00338e08(r0, r1, r2, r3);
L_0019d420:;
    r0 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0019d4d0; }
    r2 = 0x5925u;
    r1 = 0x0u;
    _cfg_wr8((r2 + r6), r1);
    _cfg_wr32(r11, r1);
    r0 = _cfg_rd32(sp);
    r1 = 0x4u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019d4d0; }
    r0 = 0x5978u;
    r1 = 0x1u;
    r2 = 0x0u;
    r3 = 0x5u;
    _cfg_wr8((r0 + r6), r1);
    _cfg_wr16((r7 + 0x5au), r2);
    _cfg_wr16((r7 + 0x50u), r3);
    goto L_0019d4d0;
L_0019d474:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0019d4d0; }
    r7 = (r9) + (0x3400u);
    r7 = (r7) + (0xcu);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019d4a4; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r7, r0);
L_0019d4a4:;
    r1 = _cfg_rd32((sp + 0x38u));
    r2 = 0x38d1u;
    r0 = 0x0u;
    r7 = (r1) + (0x3800u);
    r1 = 0x5925u;
    r3 = (~(0x0u));
    r12 = 0x1u;
    _cfg_wr8((r1 + r6), r0);
    _cfg_wr32(r11, r0);
    _cfg_wr16((r7 + 0xf4u), r3);
    _cfg_wr8((r2 + r6), r12);
L_0019d4d0:;
    r0 = _cfg_rd8((r10 + 0xbcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019d524; }
    r0 = (r6) + (0x3500u);
    r1 = _cfg_rd8((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x35u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019d524; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd8((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019d524; }
    r0 = 0x5925u;
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019d524; }
    r2 = 0x1u;
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0028dce4(r0, r1, r2, r3);
L_0019d524:;
    r7 = 0x0u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r6 = r7;
    if (Z) { goto L_0019d608; }
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (Z) { goto L_0019d56c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0019d56c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x44u));
L_0019d56c:;
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = 0x5u;
    r3 = r0;
L_0019d57c:;
    _cfg_logic_f((r6) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r3 << (r0 & 31u)))), N, Z);
    r0 = (r0) + (0x1u);
    if (!Z) { r7 = (r7) + (0x1u); }
    _cfg_logic_f((r6) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r3 << (r0 & 31u)))), N, Z);
    if (!Z) { r1 = (r1) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_0019d57c; }
    r1 = (r1) + (r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019d5e4; }
    r6 = (r9) + (0x3400u);
    r6 = (r6) + (0x108u);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    if (N != V) { goto L_0019d5e4; }
    r9 = (r9) + (0x3400u);
    r9 = (r9) + (0x11cu);
    r0 = _cfg_rd32(r9);
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r9, r1);
    _cfg_wr32(r6, r0);
L_0019d5e4:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0019ccf8; }
    r0 = _cfg_rd32((r5 + 0x44u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x44u), r0);
    sp = (sp) + (0x4cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
L_0019d608:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_0019d56c;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

} // namespace smt4::camp
