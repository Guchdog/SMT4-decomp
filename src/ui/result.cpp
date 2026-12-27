#include "ui/result.h"
#include "ui/status_down.h"
#include "engine/asd_symbols.h"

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

extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001cdffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001cdffc"); // 0x001cdffc
extern "C" u32 __h18_call_001ce98c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_StatusScreenSkills"); // 0x001ce98c
extern "C" u32 __h18_call_001e255c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e255c"); // 0x001e255c
extern "C" u32 __h18_call_002034ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002034ac"); // 0x002034ac
extern "C" u32 __h18_call_002041f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002041f4"); // 0x002041f4
extern "C" u32 __h18_call_00216d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00216d68"); // 0x00216d68
extern "C" u32 __h18_call_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8"); // 0x002954b8
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_00295624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295624"); // 0x00295624
extern "C" u32 __h18_call_0029565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029565c"); // 0x0029565c
extern "C" u32 __h18_call_002956ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetField53C"); // 0x002956ac
extern "C" u32 __h18_call_002956c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002956c0"); // 0x002956c0
extern "C" u32 __h18_call_00295760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295760"); // 0x00295760
extern "C" u32 __h18_call_00295780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295780"); // 0x00295780
extern "C" u32 __h18_call_00295798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295798"); // 0x00295798
extern "C" u32 __h18_call_002958a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958a0"); // 0x002958a0
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_002958e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958e0"); // 0x002958e0
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002959c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlTalkBustUp_func_002959c4"); // 0x002959c4
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc"); // 0x00295cbc
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00295eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295eac"); // 0x00295eac
extern "C" u32 __h18_call_00295f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f04"); // 0x00295f04
extern "C" u32 __h18_call_00295f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f90"); // 0x00295f90
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00295fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fcc"); // 0x00295fcc
extern "C" u32 __h18_call_00296020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296020"); // 0x00296020
extern "C" u32 __h18_call_002960c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002960c8"); // 0x002960c8
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_002961f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961f8"); // 0x002961f8
extern "C" u32 __h18_call_00296390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296390"); // 0x00296390
extern "C" u32 __h18_call_00296528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00296528"); // 0x00296528
extern "C" u32 __h18_call_00296690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296690"); // 0x00296690
extern "C" u32 __h18_call_00296718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296718"); // 0x00296718
extern "C" u32 __h18_call_00296a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296a18"); // 0x00296a18
extern "C" u32 __h18_call_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296bd8"); // 0x00296bd8
extern "C" u32 __h18_call_00296cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296cbc"); // 0x00296cbc
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a368"); // 0x0029a368
extern "C" u32 __h18_call_0029a384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a384"); // 0x0029a384
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Close"); // 0x0029bfec
extern "C" u32 __h18_call_0029c084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c084"); // 0x0029c084
extern "C" u32 __h18_call_0029c178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c178"); // 0x0029c178
extern "C" u32 __h18_call_0029c6c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetFlag412"); // 0x0029c6c4
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_0029c72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState2"); // 0x0029c72c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db94"); // 0x0029db94
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aa504"); // 0x002aa504
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b85bc"); // 0x002b85bc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002d9618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState3_Alt"); // 0x002d9618
extern "C" u32 __h18_call_002efde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetPartyMaxIndex"); // 0x002efde0
extern "C" u32 __h18_call_002efe0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState4"); // 0x002efe0c
extern "C" u32 __h18_call_002efe2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetField2388"); // 0x002efe2c
extern "C" u32 __h18_call_002efe48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetSubIdsB"); // 0x002efe48
extern "C" u32 __h18_call_002efea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState4"); // 0x002efea4
extern "C" u32 __h18_call_002f6524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsState7"); // 0x002f6524
extern "C" u32 __h18_call_002f65d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsCursorAtLastPartySlot"); // 0x002f65d4
extern "C" u32 __h18_call_002f6620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SelectLastPartySlotAndEnterState11"); // 0x002f6620
extern "C" u32 __h18_call_002f66e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState3"); // 0x002f66e8
extern "C" u32 __h18_call_00308c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00308c7c"); // 0x00308c7c
extern "C" u32 __h18_call_0030aa98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState6_Simple"); // 0x0030aa98
extern "C" u32 __h18_call_0030aac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsState15"); // 0x0030aac0
extern "C" u32 __h18_call_0030aae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsState10"); // 0x0030aae0
extern "C" u32 __h18_call_0030ab00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState14"); // 0x0030ab00
extern "C" u32 __h18_call_0030ab34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_EnterState6"); // 0x0030ab34
extern "C" u32 __h18_call_0030f518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f518"); // 0x0030f518
extern "C" u32 __h18_call_00317f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_RequestClose"); // 0x00317f80
extern "C" u32 __h18_call_0032303c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetSelectedPartyIndex"); // 0x0032303c
extern "C" u32 __h18_call_0033b9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b9d4"); // 0x0033b9d4
extern "C" u32 __h18_call_0033ba6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033ba6c"); // 0x0033ba6c
extern "C" u32 __h18_call_0033bb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033bb28"); // 0x0033bb28
extern "C" u32 __h18_call_0033c074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c074"); // 0x0033c074
extern "C" u32 __h18_call_0033c0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c0c4"); // 0x0033c0c4
extern "C" u32 __h18_call_0033c308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c308"); // 0x0033c308
extern "C" u32 __h18_call_003c1d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c1d40"); // 0x003c1d40
extern "C" u32 __h18_call_003c1e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c1e6c"); // 0x003c1e6c
extern "C" u32 __h18_call_003c2010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c2010"); // 0x003c2010
extern "C" u32 __h18_call_003c2254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c2254"); // 0x003c2254
extern "C" u32 __h18_call_003c2538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c2538"); // 0x003c2538



extern "C" u32 __h18_call_00296cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296cbc"); // 0x00296cbc
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_003b35a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_ShopInventoryCatalog"); // 0x003b35a8


extern "C" {
    void script_vm_func_002a755c(void*);
    void engine_func_002c4360(void*);
    void script_vm_func_002c0128();
    void script_vm_func_002a497c(u32);
    void script_vm_func_002aeb2c(u32, u32);
}

namespace smt4::ui {

ResultManager g_ResultManager = {nullptr};
extern "C" {
    void  CommonBg_func_00289b4c(void* work);                                                     // 0x00289b4c
    void* engine_func_002c4b84(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count);     // 0x002c4b84
    void* engine_func_002c5978(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work); // 0x002c5978
    void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work); // 0x002c4c00
    void  ui_func_003b7d78(void* work);                                                           // 0x003b7d78
    void  script_vm_func_00296a18(void* ctx, u32 state);                                          // 0x00296a18
}

void Result_Calc(void*);
void Result_DrawUp(void*);
void Result_DrawDown(void*);
void func_001c8874(void*);

// DECOMP_FUNC(0x0029bc38, 368)
void Result_Init(s32 mode) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kWorkSize = 0xD658;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x80;
    static constexpr s32 kDrawUpRightTag = 0xDE;
    static constexpr s32 kDrawDownTag = 0xE6;
    static constexpr u32 kCalcTaskOffset = 0xD644;
    static constexpr u32 kDdrawTaskOffset = 0xD64C;
    static constexpr u32 kModeOffset = 0x3560;

    if (g_ResultManager.work != nullptr) {
        return;
    }

    CommonBg_func_00289b4c(nullptr);

    u8* const work = static_cast<u8*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kWorkSize, 1));
    g_ResultManager.work = reinterpret_cast<ResultWork*>(work);

    void* const calc_task = engine_func_002c5978(
        "Result CALC",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_Calc),
        reinterpret_cast<const void*>(&Result_DrawDown),
        nullptr);
    *reinterpret_cast<void**>(work + kCalcTaskOffset) = calc_task;

    camp_func_002c4c00(
        "Result DrawUpLeft",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    camp_func_002c4c00(
        "Result DrawUpRight",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    *reinterpret_cast<void**>(work + kDdrawTaskOffset) = camp_func_002c4c00(
        "Result DDRAW",
        kDrawDownTag,
        0,
        0,
        reinterpret_cast<const void*>(&func_001c8874),
        nullptr,
        nullptr,
        calc_task);

    ui_func_003b7d78(work);
    work[kModeOffset] = static_cast<u8>(mode);

    script_vm_func_00296a18(work, 1);
}

#if 0 // Unverified behavioral sketch; not byte-equivalent.
[[maybe_unused]] static void Result_Calc_Draft(void* task_ctx) {
    (void)task_ctx;
    // Master Result sequence calculation state machine:
    // 1. Tally encounter EXP, Macca, and App Points (AP)
    // 2. Animate experience bars for Flynn and demon allies
    // 3. Process Level-Up stat distributions, demon skill mutations, and Whisper events
    // 4. Calculate demon negotiation item/relic loot drops and quest item rewards
    // 5. Handle user touch/A-button dismissal back to world map or dungeon exploration
}
#endif

// The full span contains its switch table and trailing literal pool.
// DECOMP_FUNC(0x0018bfec, 12684)
extern "C" u32 __h18_lift_0018bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_Calc");
extern "C" u32 __h18_lift_0018bfec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44dc20u;
    sp = (sp) - (0x7cu);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0018f148; }
    r0 = r4;
    r0 = __h18_call_00296cbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f148; }
    r0 = (r4) + (0x3f4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x480u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = 0x352cu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018c08c; case 1u: goto L_0018c0d4; case 2u: goto L_0018c3e8; case 3u: goto L_0018c4d8; case 4u: goto L_0018c5c4; case 5u: goto L_0018c674; case 6u: goto L_0018d53c; case 7u: goto L_0018d618; case 8u: goto L_0018f130; case 9u: goto L_0018d6e4; case 10u: goto L_0018d834; case 11u: goto L_0018d848; case 12u: goto L_0018e770; case 13u: goto L_0018dda0; case 14u: goto L_0018e230; case 15u: goto L_0018e784; case 16u: goto L_0018ed0c; case 17u: goto L_0018ee28; case 18u: goto L_0018ee3c; case 19u: goto L_0018f0f8; default: break; } }
    goto L_0018f130;
L_0018c08c:;
    /* nop/hint */
    r0 = __h18_call_002034ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_00308c7c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0030f518(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018c0d4:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x30u));
    r1 = 0x0u;
    r2 = (r4) + (0xd000u);
    r12 = (r1 << 12u);
    r1 = (r0 << 12u);
    _cfg_wr32((r2 + 0x3a0u), r1);
    r2 = (r2 + 0x3a0u);
    r0 = (r12) | ((r0 >> 20u));
    r5 = 0x0u;
    _cfg_wr32((r2 + 0x4u), r0);
L_0018c100:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = 0x90f0u;
    r0 = (r0) + (r5);
    r6 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018c170; }
    r0 = r6;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018c158; }
    r0 = _cfg_rd32((r0 + 0x30u));
    r1 = (r4) + ((r6 << 3u));
    r3 = (r1) + (0xd000u);
    r2 = 0x0u;
    r1 = (r0 >> 20u);
    r3 = (r3) + (0x3a8u);
    r0 = (r0 << 12u);
    r1 = (r1) | ((r2 << 12u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_0018c170;
L_0018c158:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0xd000u);
    r1 = 0x0u;
    r0 = (r0) + (0x3a8u);
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0018c170:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018c100; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x76u));
    r0 = 0xd530u;
    r5 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
L_0018c190:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = 0x90f0u;
    r0 = (r0) + (r5);
    r6 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018c1d4; }
    r0 = r6;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018c1d4; }
    r1 = _cfg_rd8((r0 + 0x48u));
    r0 = (r4) + (r6);
    r0 = (r0) + (0xd500u);
    r0 = (r0) + (0x31u);
    _cfg_wr8(r0, r1);
L_0018c1d4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018c190; }
    r0 = r4;
    r0 = __h18_call_00296718(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r0 = 0x3650u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r5 = 0x0u;
    r0 = r5;
    goto L_0018c254;
L_0018c21c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0018c254; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018c3a0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = (r0) + (0x1u);
L_0018c254:;
    r9 = 0xf4240u;
    r11 = (r4) + ((r0 << 2u));
    r11 = (r11) + (0x3400u);
    r11 = (r11) + (0x1b4u);
    r8 = 0x0u;
    r10 = _cfg_rd32(r11);
    r6 = r8;
    r0 = 0x1u;
L_0018c274:;
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r6) + (0x0u) + (C ? 1u : 0u);
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { goto L_0018c274; }
    r1 = 0x2eu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r6) - ((r6 << 2u));
    r1 = 0x54u;
    r0 = (r1) + ((r0 << 2u));
    r7 = 0x0u;
    r0 = (r0) + ((r0 >> 31u));
    r6 = r9;
    r0 = (r2) + (_cfg_asr32(r0, 1u));
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = ((r5 << 3u)) - (r5);
    _cfg_wr32((sp + 0x1cu), r0);
L_0018c2c4:;
    r0 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_0018c384; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = r6;
    r0 = (r0) - (r7);
    r9 = (r0) + (0x24u);
    r0 = r10;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) + (0x800u);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = ((r9 << 3u)) - (r9);
    r1 = (r1) + (0xcu);
    r0 = (r0) + ((r0 << 2u));
    r9 = (r4) + ((r0 << 2u));
    r0 = (r9) + (0x20u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = (r5) + (0x30u);
    r0 = (r0) * (r6);
    r10 = (r10) - (r0);
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r9) + (0x20u);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    r1 = 0x2eu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = r0;
    r12 = (r9) + (0x20u);
    r9 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s(r1);
    r1 = _cfg_rd16s((r1 + 0x2u));
    r2 = _cfg_rd16((r2 + 0xau));
    r3 = (r8) + ((r8 << 1u));
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) + ((r1 >> 31u));
    r3 = (r9) + ((r3 << 2u));
    r0 = (r3) + (_cfg_asr32(r0, 1u));
    r2 = (r2) + (_cfg_asr32(r1, 1u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r0 = r12;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
    r8 = (r8) + (0x1u);
L_0018c384:;
    r0 = 0x66666667u;
    r7 = (r7) + (0x1u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r6))); r0 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_asr32(r1, 2u);
    r6 = (r0) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0018c2c4; }
L_0018c3a0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0018c21c; }
    r0 = 0x3560u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018c3cc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018f130; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0018f130; }
L_0018c3cc:;
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = (r2) + (0x1000000u);
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018c3e8:;
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00296528(r0, r1, r2, r3);
    r6 = (r4) + (0x3400u);
    r5 = 0x0u;
    r6 = (r6) + (0x144u);
L_0018c404:;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018c428; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_0018c428:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0018c404; }
    r0 = (r4) + (0x20u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0xacu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0x138u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0x1c4u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0x250u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0x2dcu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = (r4) + (0x368u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r1 = 0x3u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018c4d8:;
    r0 = r4;
    r0 = __h18_call_00296390(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002961f8(r0, r1, r2, r3);
    r7 = 0x0u;
L_0018c4f0:;
    r5 = 0x0u;
    r6 = ((r7 << 3u)) - (r7);
L_0018c4f8:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x1eu);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0018c4f8; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0018c4f0; }
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x88u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x3544u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N == V) { r7 = 0x0u; }
    if (N != V) { goto L_0018f130; }
L_0018c558:;
    r5 = 0x0u;
    r6 = ((r7 << 3u)) - (r7);
L_0018c560:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x1eu);
    r2 = 0x0u;
    r0 = ((r0 << 3u)) - (r0);
    r1 = 0x2u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0018c560; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0018c558; }
    r0 = 0x3650u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018c5c4:;
    r0 = r4;
    r0 = __h18_call_00296390(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002961f8(r0, r1, r2, r3);
    r7 = 0x0u;
L_0018c5dc:;
    r5 = 0x0u;
    r6 = ((r7 << 3u)) - (r7);
L_0018c5e4:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x1eu);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0018c5e4; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0018c5dc; }
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x88u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r1 = 0x5u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    r1 = 0xd558u;
    r0 = 0x0u;
    r2 = (r1) + (0x4u);
    r3 = (r1) | (_cfg_asr32(r1, 12u));
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr8((r2 + r4), r0);
    _cfg_wr8((r3 + r4), r0);
    r0 = 0x3560u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_001e255c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018c674:;
    r0 = r4;
    r0 = __h18_call_00296390(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = r4;
    r0 = __h18_call_002961f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r11 = r0;
    r0 = (r4) + (0xd500u);
    r0 = (r0) + (0x17u);
    r1 = 0x0u;
    r6 = (r4) + (0xd400u);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd8((r6 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018c70c; }
    r0 = _cfg_rd16((r6 + 0xccu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0xccu), r0);
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x3d8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xccu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018c928; }
    r12 = 0xd4feu;
    r2 = 0x0u;
    r5 = (r4) + (0xd000u);
    r5 = (r5) + (0x3a0u);
    r3 = r2;
    _cfg_wr8((r12 + r4), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r12) + (0x56u);
    _cfg_wr16((r6 + 0xccu), r2);
    _cfg_wr8((r1 + r4), r2);
    goto L_0018c928;
L_0018c70c:;
    r1 = 0x35b4u;
    r7 = (r4) + (0xd000u);
    r7 = (r7) + (0x2d8u);
    r0 = 0x0u;
    r9 = _cfg_rd32((r1 + r4));
    { u32 _b = r7;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r2 = (r0 << 12u);
    r5 = (r4) + (0xd000u);
    r1 = (r9 << 12u);
    r1 = _cfg_sub_f(r7, r1, N, Z, C, V);
    r0 = (r2) | ((r9 >> 20u));
    { u32 _sa = (r8), _sb = (r0), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (!C) { goto L_0018c750; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    goto L_0018c928;
L_0018c750:;
    r0 = 0x0u;
    r3 = 0x0u;
    r2 = (r0 << 12u);
    r1 = (r2) | ((r9 >> 20u));
    r0 = (r9 << 12u);
    r2 = 0x3cu;
    r0 = __h18_call_002aa504(r0, r1, r2, r3);
    r2 = 0x0u;
    r12 = _cfg_add_f(r7, r0, N, Z, C, V);
    r3 = (r2 << 12u);
    r2 = (r9 << 12u);
    r10 = (r8) + (r1) + (C ? 1u : 0u);
    r2 = _cfg_sub_f(r12, r2, N, Z, C, V);
    r3 = (r3) | ((r9 >> 20u));
    { u32 _sa = (r10), _sb = (r3), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { goto L_0018c7a8; }
    r0 = 0x0u;
    r2 = (r0 << 12u);
    r0 = (r9 << 12u);
    r0 = _cfg_sub_f(r0, r7, N, Z, C, V);
    r1 = (r2) | ((r9 >> 20u));
    r1 = (r1) - (r8) - (C ? 0u : 1u);
L_0018c7a8:;
    r2 = (r5) + (0x3a0u);
    r7 = (r5) + (0x3a0u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_add_f(r2, r0, N, Z, C, V);
    r3 = (r3) + (r1) + (C ? 1u : 0u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = (r5) + (0x2d8u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r2 = (r5) + (0x2d8u);
    r1 = (r1) + (r3) + (C ? 1u : 0u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = _cfg_rd8((r11 + 0x76u));
    r1 = _cfg_rd16s((r6 + 0x9au));
    r0 = (r0) + (r1);
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r11 + 0x76u));
    r2 = _cfg_rd16s((r6 + 0x9au));
    r0 = (r0 << 12u);
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    r2 = 0x0u;
    if (N != V) { goto L_0018c82c; }
    r1 = 0xd4feu;
    r3 = 0x0u;
    r5 = (r5) + (0x3a0u);
    r12 = 0x1u;
    _cfg_wr8((r1 + r4), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr16((r6 + 0xccu), r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr8(r0, r12);
    goto L_0018c928;
L_0018c82c:;
    r1 = (r5) + (0x3a0u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_sub_f(r1, r0, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r2), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r1 = static_cast<u32>(_sw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r1)) >> 31) != 0); }
    if (!C) { goto L_0018c928; }
    r1 = 0x0u;
    _cfg_wr16((r11 + 0x72u), r1);
    r2 = _cfg_rd32((r5 + 0x3a0u));
    r7 = (r5) + (0x2d8u);
    r1 = _cfg_rd32((r5 + 0x3a4u));
    { u32 _b = r7;
    r7 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_sub_f(r2, r0, N, Z, C, V);
    r3 = (r1) - (0x0u) - (C ? 0u : 1u);
    r1 = _cfg_sub_f(r7, r2, N, Z, C, V);
    r7 = (r5) + (0x3a0u);
    r2 = 0x0u;
    r5 = (r5) + (0x2d8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r12) - (r3) - (C ? 0u : 1u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = 0x1u;
    r0 = _cfg_rd16((r6 + 0x9au));
    r1 = (r0) + (0x1u);
    r0 = 0xd4feu;
    _cfg_wr16((r6 + 0x9au), r1);
    _cfg_wr8((r0 + r4), r5);
    r0 = (r4) + (0xcf00u);
    r1 = _cfg_rd16s((r0 + 0x96u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0018c8b4; }
    r2 = _cfg_rd16((r0 + 0xcau));
    r1 = (r2) + (0x1u);
    _cfg_wr16((r0 + 0x96u), r2);
    _cfg_wr16((r0 + 0xcau), r1);
L_0018c8b4:;
    r0 = 0xd554u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018c8d4; }
    r0 = 0x100017eu;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = 0xd55cu;
    _cfg_wr8((r0 + r4), r5);
L_0018c8d4:;
    r0 = 0xd554u;
    r1 = 0x2u;
    _cfg_wr8((r0 + r4), r5);
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x3d8u);
    r5 = r0;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x1au;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r2 = 0x2fu;
    r1 = 0x28u;
    r0 = r5;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x30u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = r5;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
L_0018c928:;
    r0 = (r4) + (0xcf00u);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = (r4) + (0xd500u);
    _cfg_wr32((sp + 0x38u), r0);
    r0 = (r4) + (0xd400u);
    r0 = (r0) + (0x15cu);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (r4) + (0xd400u);
    r0 = (r0) + (0x154u);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
L_0018c954:;
    r0 = (r4) + ((r7 << 2u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x1b4u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018c980; }
    r1 = (r4) + (r7);
    r1 = (r1) + (0xd500u);
    r1 = (r1) + (0x17u);
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
L_0018c980:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = 0x90f0u;
    r0 = (r0) + (r7);
    r6 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0018c9b4; }
    r1 = (r4) + (r7);
    r1 = (r1) + (0xd400u);
    r0 = 0x1u;
    r1 = (r1) + (0x118u);
L_0018c9ac:;
    _cfg_wr8(r1, r0);
    goto L_0018ce04;
L_0018c9b4:;
    r5 = (r4) + (r6);
    r0 = (r5) + (0xd400u);
    r0 = (r0) + (0x118u);
    r9 = 0x0u;
    _cfg_wr32((sp + 0x44u), r0);
    _cfg_wr8(r0, r9);
    r0 = r6;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    /* nop/hint */
    if (Z) { goto L_0018ce04; }
    r0 = 0xd4ffu;
    r0 = _cfg_rd8((r0 + r5));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ca98; }
    r0 = (r4) + ((r6 << 1u));
    r10 = (r0) + (0xd400u);
    r2 = 0xd531u;
    r0 = _cfg_rd8((r8 + 0x48u));
    r1 = _cfg_rd16s((r10 + 0x9cu));
    r3 = _cfg_rd16((r8 + 0x46u));
    r2 = _cfg_rd8s((r2 + r5));
    r1 = (r1) + (r0);
    r0 = r3;
    r0 = __h18_call_002960c8(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = (r4) + ((r6 << 3u));
    r8 = (r2) + (0xd000u);
    r2 = (r1 << 12u);
    r1 = (r0 >> 20u);
    r1 = (r1) | (r2);
    r2 = (r8) + (0x3a8u);
    r0 = (r0 << 12u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = _cfg_rd16((r10 + 0xceu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r10 + 0xceu), r0);
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x2000u);
    r0 = (r0) + (0x64u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r10 + 0xceu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018ce04; }
    r5 = (r5) + (0xd400u);
    r5 = (r5) + (0xffu);
    r0 = 0x0u;
    r8 = (r8) + (0x3a8u);
    r1 = r0;
    _cfg_wr8(r5, r9);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    _cfg_wr16((r10 + 0xceu), r9);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr8(r0, r9);
    goto L_0018ce04;
L_0018ca98:;
    r0 = (r4) + ((r6 << 2u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x1b8u);
    r2 = (r4) + ((r6 << 3u));
    r0 = _cfg_rd32(r0);
    r2 = (r2) + (0xd000u);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x48u), r0);
    { u32 _a = (r2 + 0x2e0u); u32 _wb = (r2 + 0x2e0u); r11 = _cfg_rd32(_a); r2 = _wb; }
    r1 = 0x0u;
    r10 = _cfg_rd32((r2 + 0x4u));
    r3 = (r1 << 12u);
    r2 = (r0 << 12u);
    r1 = (r3) | ((r0 >> 20u));
    r0 = _cfg_sub_f(r11, r2, N, Z, C, V);
    { u32 _sa = (r10), _sb = (r1), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (C) { r1 = _cfg_rd32((sp + 0x44u)); }
    if (C) { r0 = 0x1u; }
    if (C) { goto L_0018c9ac; }
    r3 = _cfg_rd32((sp + 0x48u));
    r0 = 0x0u;
    r2 = (r0 << 12u);
    r1 = (r2) | ((r3 >> 20u));
    r0 = (r3 << 12u);
    r2 = 0x3cu;
    r3 = 0x0u;
    r0 = __h18_call_002aa504(r0, r1, r2, r3);
    r12 = _cfg_rd32((sp + 0x48u));
    r2 = 0x0u;
    r3 = r0;
    r2 = (r2 << 12u);
    r2 = (r2) | ((r12 >> 20u));
    r0 = (r12 << 12u);
    r12 = _cfg_add_f(r11, r3, N, Z, C, V);
    lr = (r10) + (r1) + (C ? 1u : 0u);
    r0 = _cfg_sub_f(r12, r0, N, Z, C, V);
    { u32 _sa = (lr), _sb = (r2), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (!C) { goto L_0018cb4c; }
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = 0x0u;
    r2 = (r1 << 12u);
    r3 = (r0 << 12u);
    r3 = _cfg_sub_f(r3, r11, N, Z, C, V);
    r0 = (r2) | ((r0 >> 20u));
    r1 = (r0) - (r10) - (C ? 0u : 1u);
L_0018cb4c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (r0) + (0x3a8u);
    lr = (r0) + (0x3a8u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_add_f(r2, r3, N, Z, C, V);
    r12 = (r12) + (r1) + (C ? 1u : 0u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_add_f(r11, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0x2e0u), r2);
    r0 = (r0 + 0x2e0u);
    r1 = (r1) + (r10) + (C ? 1u : 0u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r4) + ((r6 << 1u));
    r1 = _cfg_rd8((r8 + 0x48u));
    r0 = (r0) + (0xd400u);
    _cfg_wr32((sp + 0x28u), r0);
    r2 = _cfg_rd16s((r0 + 0x9cu));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (N != V) { goto L_0018cbd0; }
    r12 = _cfg_rd32((sp + 0x4u));
    r5 = (r5) + (0xd400u);
    r5 = (r5) + (0xffu);
    r1 = 0x0u;
    r12 = (r12) + (0x3a8u);
    r2 = r1;
    _cfg_wr8(r5, r9);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x1u;
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr16((r0 + 0xceu), r9);
    r0 = _cfg_rd32((sp + 0x44u));
    _cfg_wr8(r0, r3);
    goto L_0018ce04;
L_0018cbd0:;
    r2 = 0xd531u;
    r0 = _cfg_rd16((r8 + 0x46u));
    r2 = _cfg_rd8s((r2 + r5));
    r0 = __h18_call_002960c8(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x4u));
    r12 = 0x0u;
    r3 = r0;
    r2 = (r2) + (0x3a8u);
    r12 = (r12 << 12u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3 << 12u);
    r0 = (r12) | ((r0 >> 20u));
    r1 = _cfg_sub_f(r1, r3, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r0), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r1 = static_cast<u32>(_sw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r1)) >> 31) != 0); }
    if (!C) { goto L_0018ce04; }
    _cfg_wr16((r8 + 0x44u), r9);
    r1 = _cfg_rd32((sp + 0x4u));
    r5 = (r5) + (0xd400u);
    r5 = (r5) + (0xffu);
    r2 = (r1) + (0x3a8u);
    r11 = _cfg_rd32((r1 + 0x2e4u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x1u;
    r10 = _cfg_sub_f(r2, r3, N, Z, C, V);
    r2 = (r12) - (r0) - (C ? 0u : 1u);
    r12 = _cfg_rd32((r1 + 0x2e0u));
    r12 = _cfg_sub_f(r12, r10, N, Z, C, V);
    _cfg_wr32((r1 + 0x2e0u), r12);
    r1 = (r1 + 0x2e0u);
    r2 = (r11) - (r2) - (C ? 0u : 1u);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0xc8u), r3);
    _cfg_wr32((r1 + 0xccu), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd16((r0 + 0x9cu));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x9cu), r1);
    r1 = (r6) + (0x1u);
    _cfg_wr8(r5, r9);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = (r4) + ((r1 << 1u));
    r0 = (r0) + (0xcf00u);
    r1 = _cfg_rd16s((r0 + 0x96u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0018cc98; }
    r2 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd16((r2 + 0xcau));
    _cfg_wr16((r0 + 0x96u), r1);
    r0 = _cfg_rd16((r2 + 0xcau));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r2 + 0xcau), r0);
L_0018cc98:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ccb8; }
    r0 = 0x100017eu;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr8(r0, r9);
L_0018ccb8:;
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr8(r0, r9);
    r0 = r8;
    r0 = __h18_call_00296020(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    r5 = 0x0u;
    if (Z) { goto L_0018cd58; }
L_0018ccd8:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_0018cd00; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0018ccd8; }
L_0018cd00:;
    r0 = ((r6 << 3u)) - (r6);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r1 << 2u));
    r6 = (r0) + (0x2000u);
    r6 = (r6) + (0x64u);
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x1au;
    r0 = r6;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r2 = 0x2fu;
    r1 = 0x28u;
    r0 = r6;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = (r5) + (0x31u);
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = r6;
    goto L_0018ce00;
L_0018cd58:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018cda0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00296020(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018ce50; }
L_0018cda0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018cd58; }
L_0018cdac:;
    r0 = ((r6 << 3u)) - (r6);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r1 << 2u));
    r5 = (r0) + (0x2000u);
    r5 = (r5) + (0x64u);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x62u;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r2 = 0x67u;
    r1 = 0x28u;
    r0 = r5;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = (r8) + (0x68u);
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = r5;
L_0018ce00:;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
L_0018ce04:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018c954; }
    r0 = r4;
    r0 = __h18_call_00296718(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r5 = 0x1u;
    r1 = 0x19u;
L_0018ce24:;
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r2 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018ce24; }
    r0 = (r4) + (0xd500u);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ce90; }
    goto L_0018ce74;
L_0018ce50:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { r8 = (r8) + (0x1u); }
    if (!Z) { goto L_0018cda0; }
    goto L_0018cdac;
L_0018ce74:;
    r0 = 0x100017du;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r2 = 0xd558u;
    r1 = 0x1u;
    r3 = (r2) | (_cfg_asr32(r2, 12u));
    _cfg_wr32((r2 + r4), r0);
    _cfg_wr8((r3 + r4), r1);
L_0018ce90:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018cec0; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018cf50; }
L_0018cec0:;
    r5 = 0x1u;
    r0 = 0x0u;
    r2 = 0x19u;
    r6 = 0x1eu;
    r1 = r0;
    _cfg_wr32((sp + 0x1cu), r5);
L_0018ced8:;
    r3 = (r4) + ((r0 << 1u));
    r12 = (r4) + (r0);
    r12 = (r12) + (0xd400u);
    r3 = (r3) + (0xd400u);
    r12 = (r12) + (0xfeu);
    _cfg_wr16((r3 + 0x9au), r1);
    _cfg_wr8(r12, r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r3 + 0xccu), r6);
    if (!Z) { goto L_0018ced8; }
    goto L_0018cf58;
L_0018cf50:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018cf64; }
L_0018cf58:;
    r0 = 0xd558u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295fcc(r0, r1, r2, r3);
L_0018cf64:;
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x35b4u;
    r1 = _cfg_rd32((r5 + 0x30u));
    r0 = _cfg_rd32((r0 + r4));
    r7 = (r1) + (r0);
    _cfg_wr32((r5 + 0x30u), r7);
    r0 = _cfg_rd8((r5 + 0x76u));
    r1 = (r5) + (0x30u);
    r0 = __h18_call_003c2010(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018cfd8; }
    r0 = 0x2u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018cfd8; }
    r0 = 0xau;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018cfe0; }
L_0018cfd8:;
    r6 = 0x0u;
    _cfg_wr32((r5 + 0x30u), r7);
L_0018cfe0:;
    r7 = (r4) + (0x3400u);
    r7 = (r7) + (0x254u);
    r0 = (r4) + (0x3400u);
    r8 = r4;
    r1 = 0x8cu;
    r0 = (r0) + (0x258u);
    _cfg_wr32((sp + 0x20u), r7);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r8) + (0x3800u);
    r0 = (r0) + (0x254u);
    r10 = 0x0u;
    _cfg_wr32((r0 + 0x208u), r10);
    _cfg_wr32((r0 + 0x20cu), r10);
    _cfg_wr32((r0 + 0x210u), r10);
    _cfg_wr32((r0 + 0x214u), r10);
    r2 = (r8) + (0x3000u);
    r2 = (r2) + (0xc70u);
    r1 = (r8) + (0x3c00u);
    r1 = (r1) + (0x71u);
    r0 = (r8) + (0x3c00u);
    _cfg_wr8(r2, r10);
    r0 = (r0) + (0x72u);
    _cfg_wr8(r1, r10);
    r8 = (r8) + (0x3c00u);
    _cfg_wr8(r0, r10);
    r8 = (r8) + (0x6cu);
    r9 = 0x7fu;
    r0 = (r4) + (0x3400u);
    _cfg_wr32(r8, r10);
    r2 = 0x8cu;
    r1 = r5;
    r0 = (r0) + (0x258u);
    _cfg_wr8(r7, r9);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r2 = 0xd54cu;
    r3 = (r0 << 12u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r2) + (0x4u);
    _cfg_wr32((r2 + r4), r0);
    _cfg_wr32((r1 + r4), r3);
    if (Z) { goto L_0018d0c8; }
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = 0xffu;
    r2 = 0x0u;
    _cfg_wr8(r0, r1);
    r0 = r5;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r6)));
    r0 = __h18_call_003c1d40(r0, r1, r2, r3);
    r0 = 0xcfccu;
    r3 = 0x36cau;
    r1 = (r6) + ((r6 << 2u));
    r2 = (r0) + (0x4u);
    _cfg_wr32((r0 + r4), r1);
    _cfg_wr32((r2 + r4), r1);
    _cfg_wr16((r3 + r4), r10);
L_0018d0c8:;
    r0 = _cfg_rd8((r5 + 0x76u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (C) { _cfg_wr32((r5 + 0x30u), r10); }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r4) + (0xcc00u);
    r0 = (r0) + (0x37cu);
    _cfg_wr32((sp + 0x38u), r0);
    r0 = (r4) + (0xd600u);
    r0 = (r0) + (0x41u);
    _cfg_wr32((sp + 0x30u), r0);
    r0 = (r4) + (0xd600u);
    r0 = (r0) + (0x42u);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x34u), r0);
L_0018d104:;
    r0 = (r7) + ((r7 << 4u));
    r1 = (r0) + ((r7 << 5u));
    r8 = (r4) + ((r1 << 5u));
    r5 = (r8) + (0x3c00u);
    r0 = (r8) + (0x3c00u);
    r5 = (r5) + (0x74u);
    r1 = 0x8cu;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x608u), r10);
    _cfg_wr32((r5 + 0x60cu), r10);
    _cfg_wr32((r5 + 0x610u), r10);
    _cfg_wr32((r5 + 0x614u), r10);
    _cfg_wr8((r5 + 0x61cu), r10);
    _cfg_wr8((r5 + 0x61du), r10);
    _cfg_wr8((r5 + 0x61eu), r10);
    r1 = 0x7fu;
    _cfg_wr32((r5 + 0x618u), r10);
    _cfg_wr8(r5, r1);
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = (r0) + (r7);
    r9 = (r0) + (0x9000u);
    r1 = _cfg_rd8s((r9 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018d3b4; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8s((r9 + 0xf0u));
    r1 = _cfg_rd32((r6 + 0x30u));
    r2 = (r6) + (0x30u);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x1b8u);
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((r6 + 0x30u), r0);
    r1 = _cfg_rd8((r6 + 0x48u));
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_003c1e6c(r0, r1, r2, r3);
    r11 = r0;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018d1f8; }
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018d1f8; }
    r1 = 0xau;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d208; }
L_0018d1f8:;
    s[0] = _cfg_rd32((sp + 0x4u));
    r11 = 0x0u;
    _cfg_wr32((r6 + 0x30u), s[0]);
    goto L_0018d210;
L_0018d208:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018d270; }
L_0018d210:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018d230; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018d270; }
L_0018d230:;
    r1 = _cfg_rd32((sp + 0x40u));
    r0 = _cfg_rd32((r6 + 0x30u));
    r1 = _cfg_rd32(r1);
    r1 = (r0) - (r1);
    _cfg_wr32((r6 + 0x30u), r1);
    r1 = _cfg_rd8((r6 + 0x48u));
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x30u));
    r2 = (r6) + (0x30u);
    r1 = (r1) + (r0);
    _cfg_wr32((r6 + 0x30u), r1);
    r1 = _cfg_rd8((r6 + 0x48u));
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_003c1e6c(r0, r1, r2, r3);
    r11 = r0;
L_0018d270:;
    r0 = (r8) + (0x3c00u);
    r2 = 0x604u;
    r0 = (r0) + (0x78u);
    r1 = r6;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d338; }
    r0 = _cfg_rd8((r9 + 0xf0u));
    r2 = (r8) + (0x4000u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11)));
    _cfg_wr8(r5, r0);
    r2 = (r2) + (0x27cu);
    r5 = r1;
    r0 = r6;
    r0 = __h18_call_003c2254(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d2d8; }
    r1 = _cfg_rd8((r6 + 0x4bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018d468; }
    r2 = _cfg_rd8s((r9 + 0xf0u));
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0x1u;
    _cfg_wr8((r2 + r0), r1);
L_0018d2d8:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_003c2538(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_0033c074(r0, r1, r2, r3);
    r9 = (r8) + (0x4000u);
    r2 = 0x0u;
    _cfg_wr32((r9 + 0x28cu), r0);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0033ba6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r9 + 0x291u), r1); }
    r2 = 0x0u;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0033b9d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x3cbcu;
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r9 + 0x292u), r1); }
    _cfg_wr16((r0 + r8), r10);
L_0018d338:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018d370; }
    r2 = 0x1u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_0033ba6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d370; }
    r2 = 0x4291u;
    r1 = 0x1u;
    _cfg_wr8((r2 + r8), r1);
L_0018d370:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018d3a8; }
    r2 = 0x1u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_0033b9d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d3a8; }
    r1 = 0x4292u;
    r0 = 0x1u;
    _cfg_wr8((r1 + r8), r0);
L_0018d3a8:;
    r0 = _cfg_rd8((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (C) { _cfg_wr32((r6 + 0x30u), r10); }
L_0018d3b4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018d104; }
    r0 = 0x3650u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295eac(r0, r1, r2, r3);
    r0 = (r4) + (0xd400u);
    r1 = 0x32u;
    r0 = (r0) + (0x9au);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x30u));
    r1 = 0x0u;
    r2 = (r4) + (0xd000u);
    r12 = (r1 << 12u);
    r1 = (r0 << 12u);
    _cfg_wr32((r2 + 0x3a0u), r1);
    r2 = (r2 + 0x3a0u);
    r0 = (r12) | ((r0 >> 20u));
    r5 = 0x0u;
    _cfg_wr32((r2 + 0x4u), r0);
L_0018d40c:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = 0x90f0u;
    r0 = (r0) + (r5);
    r6 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018d490; }
    r0 = r6;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018d478; }
    r0 = _cfg_rd32((r0 + 0x30u));
    r1 = 0x0u;
    r2 = (r4) + ((r6 << 3u));
    r3 = (r1 << 12u);
    r1 = (r0 >> 20u);
    r2 = (r2) + (0xd000u);
    r2 = (r2) + (0x3a8u);
    r0 = (r0 << 12u);
    r1 = (r1) | (r3);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_0018d490;
L_0018d468:;
    r2 = 0x4290u;
    r1 = 0x1u;
    _cfg_wr8((r2 + r8), r1);
    goto L_0018d2d8;
L_0018d478:;
    r2 = (r4) + ((r6 << 3u));
    r2 = (r2) + (0xd000u);
    r0 = 0x0u;
    r2 = (r2) + (0x3a8u);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_0018d490:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0018d40c; }
    r0 = r4;
    r0 = __h18_call_00296718(r0, r1, r2, r3);
    r0 = 0xcf78u;
    r5 = (r4) + (0xcc00u);
    r5 = (r5) + (0x374u);
    r3 = 0x217590u;
    _cfg_wr32(r5, r10);
    _cfg_wr32((r0 + r4), r10);
    r0 = _cfg_rd32((sp + 0x20u));
    r2 = 0x620u;
    r1 = 0x19u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = 0x0u;
L_0018d4d0:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r1 = (r4) + ((r1 << 5u));
    r1 = (r1) + (0x3600u);
    r1 = _cfg_rd8((r1 + 0x54u));
    (void)_cfg_sub_f(r1, 0x7fu, N, Z, C, V);
    if (Z) { goto L_0018d504; }
    r1 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r5, r1);
    if (N != V) { goto L_0018d4d0; }
L_0018d504:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018d524; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x100017eu; }
    if (!Z) { r0 = __h18_call_002b91c4(r0, r1, r2, r3); }
L_0018d524:;
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d53c:;
    r0 = r4;
    r0 = __h18_call_00296390(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002961f8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
    r5 = 0x0u;
L_0018d57c:;
    r1 = 0x3618u;
    r0 = (r4) + ((r5 << 2u));
    r2 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018d5a4; }
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x630u);
    r1 = _cfg_rd32(r0);
    r0 = r2;
    r0 = __h18_call_00295cbc(r0, r1, r2, r3);
L_0018d5a4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0018d57c; }
    r1 = 0x7u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0018d5d0:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0018d5d0; }
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d618:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0018d624:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0018d624; }
    r0 = (r4) + (0x20u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    r5 = 0x0u;
L_0018d670:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0018d694; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_0018d694:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0018d670; }
    r0 = 0xcf74u;
    r1 = (r0) + (0x4u);
    r0 = _cfg_rd32((r0 + r4));
    r1 = _cfg_rd32((r1 + r4));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0018f0cc; }
    r0 = 0x1u;
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    r1 = 0x9u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d6e4:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r5 = (r4) + (0xcc00u);
    r5 = (r5) + (0x378u);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x3600u);
    r0 = _cfg_rd8s((r0 + 0x54u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018d7a4; }
    r0 = 0x6u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r1 = r2;
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x3600u);
    r0 = _cfg_rd8s((r0 + 0x54u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r1 = 0xbu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d7a4:;
    r0 = 0x5u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_0029a384(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029a368(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r1;
    r2 = 0x5u;
    r0 = (r4) + (0xcc00u);
    r1 = r2;
    r0 = (r0) + (0x3d4u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d834:;
    r0 = r4;
    r0 = __h18_call_002041f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018d848:;
    r0 = 0xcf78u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r6 = (r4) + ((r1 << 5u));
    r6 = (r6) + (0x3400u);
    r6 = (r6) + (0x254u);
    r0 = _cfg_rd8s(r6);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x3534u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018d8b0; case 1u: goto L_0018d9f0; case 2u: goto L_0018da34; case 3u: goto L_0018db08; case 4u: goto L_0018dce4; case 5u: goto L_0018dd3c; case 6u: goto L_0018f130; case 7u: goto L_0018f130; case 8u: goto L_0018f130; case 9u: goto L_0018f130; case 10u: goto L_0018dd60; default: break; } }
    goto L_0018f130;
L_0018d8b0:;
    /* nop/hint */
    r0 = __h18_call_002959c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd16((r8 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16((r8 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16((r8 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x30u));
    r1 = 0x0u;
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = 0x25u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!C || Z) { goto L_0018d978; }
L_0018d95c:;
    r2 = _cfg_rd8s(r5);
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (Z) { goto L_0018d97c; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r5 = (r5) + (0x20u);
    if (C && !Z) { goto L_0018d95c; }
L_0018d978:;
    r5 = 0x0u;
L_0018d97c:;
    r2 = (r5) + (0x1u);
    r1 = (0x18d988u) + (0x2d8u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0x38u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = 0x3578u;
    _cfg_wr32((r1 + r4), r0);
    r1 = (r1) - (0x8u);
    r2 = _cfg_rd32((r1 + r4));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x3574u;
    r3 = 0x0u;
    r2 = (~(0x0u));
    _cfg_wr32((r0 + r4), r1);
    r0 = _cfg_rd8((r8 + 0x48u));
    r1 = _cfg_rd8((r6 + 0x4cu));
    r1 = (r0) - (r1);
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x134u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
L_0018d9f0:;
    /* nop/hint */
    r0 = __h18_call_002958e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x3568u;
    r1 = 0x2u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
L_0018da20:;
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x134u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    goto L_0018dd58;
L_0018da34:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x134u);
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    r3 = 0x3u;
    r5 = (sp) + (0x10u);
    r2 = (r2) + (0x1u);
    _cfg_wr32(r0, r2);
    r0 = (r6) + (0x600u);
    r0 = (r0) + (0x6u);
    r12 = (r0) + (0x2u);
    r2 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((sp + 0x10u), r2); }
    r0 = _cfg_rd16((r0 + 0x4u));
    if (!Z) { r1 = 0x1u; }
L_0018da94:;
    { u32 _a = (r12 + 0x4u); u32 _wb = (r12 + 0x4u); r2 = _cfg_rd16(_a); r12 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018dab0; }
    r7 = (r1) + (0x1u);
    r8 = (r5) + ((r1 << 1u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r7)));
    _cfg_wr16(r8, r0);
L_0018dab0:;
    r0 = _cfg_rd16((r12 + 0x2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018dacc; }
    r7 = (r1) + (0x1u);
    r8 = (r5) + ((r1 << 1u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r7)));
    _cfg_wr16(r8, r2);
L_0018dacc:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018da94; }
    r0 = 0x616u;
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018daf4; }
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 1u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    _cfg_wr16(r3, r0);
L_0018daf4:;
    r0 = r5;
    r0 = __h18_call_002efe48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018db08:;
    r0 = 0x0u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r8;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r2 = (r6) + (0x600u);
    r2 = (r2) + (0x6u);
    r3 = 0x0u;
    r0 = _cfg_rd16((r2 + 0x2u));
    r2 = (r6) + (0x400u);
    r2 = (r2) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r2 + 0x2u));
    if (!Z) { r3 = 0x1u; }
    r1 = 0x0u;
    r12 = 0x3u;
L_0018db4c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _a = (r2 + 0x4u); u32 _wb = (r2 + 0x4u); r0 = _cfg_rd16(_a); r2 = _wb; }
    if (!Z) { r3 = (r3) + (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r2 + 0x2u));
    if (!Z) { r1 = (r1) + (0x1u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018db4c; }
    r0 = (r3) + (r1);
    r1 = 0x616u;
    r1 = _cfg_rd16((r1 + r6));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018dca0; }
    r5 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r12 = r0;
    if (Z || (N != V)) { goto L_0018dbf0; }
    _cfg_logic_f((r12) & (0x1u), N, Z);
    r0 = (r8) + (0x32u);
    if (!Z) { goto L_0018dbbc; }
    { u32 _a = (r0 + 0x2u); u32 _wb = (r0 + 0x2u); r2 = _cfg_rd16(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
L_0018dbbc:;
    r3 = _cfg_asr32(r1, 1u); _cfg_logic_f(r3, N, Z);
    r1 = _cfg_rd16((r0 + 0x2u));
    r2 = 0x0u;
    if (Z) { goto L_0018dbec; }
L_0018dbcc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    if (Z) { r5 = (r5) + (0x1u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (Z) { r2 = (r2) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018dbcc; }
L_0018dbec:;
    r5 = (r5) + (r2);
L_0018dbf0:;
    r0 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (N) { goto L_0018dc08; }
    r0 = (r8) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) + (0x1u); }
L_0018dc08:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018dc88; }
    r1 = 0xdu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018dc88:;
    r1 = 0xeu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018dca0:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r6);
    r0 = (r4) + (0xcc00u);
    r0 = (r0) + (0x37cu);
    r0 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018dcd4; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018da20;
L_0018dcd4:;
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x134u);
    r1 = 0xau;
    goto L_0018dd58;
L_0018dce4:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018dd20; }
    r0 = _cfg_rd16((r8 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_0018dd20:;
    r0 = 0x3574u;
    r1 = 0x7u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018da20;
L_0018dd3c:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018dcd4; }
    goto L_0018f130;
L_0018dd58:;
    _cfg_wr32(r0, r1);
    goto L_0018f130;
L_0018dd60:;
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x61du));
    r0 = (r6) + (0x600u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018e530; }
    r1 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ecb0; }
    r1 = _cfg_rd32((r6 + 0x618u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018e58c; }
    r0 = _cfg_rd8((r0 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ecf4; }
    goto L_0018ee08;
L_0018dda0:;
    r6 = (r4) + (0xcc00u);
    r6 = (r6) + (0x378u);
    r0 = _cfg_rd32(r6);
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r5 = (r4) + ((r1 << 5u));
    r5 = (r5) + (0x3400u);
    r5 = (r5) + (0x254u);
    r0 = _cfg_rd8s(r5);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = (r4) + (0x3400u);
    r7 = (r7) + (0x134u);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018ddfc; case 1u: goto L_0018de10; case 2u: goto L_0018de68; case 3u: goto L_0018dea0; case 4u: goto L_0018e0b4; case 5u: goto L_0018e1a4; default: break; } }
    goto L_0018f130;
L_0018ddfc:;
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
L_0018de10:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018de4c; }
    r0 = _cfg_rd16((r8 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_0018de4c:;
    r0 = 0x3574u;
    r1 = 0x5u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    goto L_0018e694;
L_0018de68:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = __h18_call_002efea4(r0, r1, r2, r3);
    r0 = 0x1000179u;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    goto L_0018f130;
L_0018dea0:;
    /* nop/hint */
    r0 = __h18_call_002efe0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r6 = 0x0u;
    r9 = r6;
    r0 = r8;
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r10 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0018deec; }
L_0018ded0:;
    r0 = (r8) + ((r6 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018df2c; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r10, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0018ded0; }
L_0018deec:;
    r1 = 0x608u;
    r6 = 0x0u;
    r0 = r6;
    _cfg_wr16((r1 + r5), r6);
L_0018defc:;
    r1 = (0x7u) - (r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (!Z && (N == V)) { r3 = (0x7u) - (r0); }
    if (Z || (N != V)) { goto L_0018df5c; }
L_0018df10:;
    r2 = (r0) + (r1);
    r2 = (r5) + ((r2 << 1u));
    r2 = (r2) + (0x600u);
    r12 = _cfg_rd16((r2 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018df50; }
    goto L_0018df40;
L_0018df2c:;
    r0 = 0x608u;
    r1 = (r8) + ((r6 << 1u));
    r0 = _cfg_rd16((r0 + r5));
    _cfg_wr16((r1 + 0x34u), r0);
    goto L_0018deec;
L_0018df40:;
    r12 = _cfg_rd16((r2 + 0xau));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r2 + 0x8u), r12); }
    if (!Z) { _cfg_wr16((r2 + 0xau), r6); }
L_0018df50:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0018df10; }
L_0018df5c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0018defc; }
    r0 = (r5) + (0x600u);
    r0 = (r0) + (0x6u);
    r3 = 0x3u;
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x208u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r9 = (r9) + (0x1u); }
    r1 = 0x0u;
L_0018df90:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r2 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r9 = (r9) + (0x1u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r1 = (r1) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018df90; }
    r0 = (r5) + (0xeu);
    r0 = (r0) + (0x600u);
    r5 = (r9) + (r1);
    r0 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r0 = r8;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_00295760(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0018e084; }
    r1 = (r10) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_0018e044; }
    _cfg_logic_f((r10) & (0x1u), N, Z);
    r0 = (r8) + (0x32u);
    if (!Z) { goto L_0018e010; }
    { u32 _a = (r0 + 0x2u); u32 _wb = (r0 + 0x2u); r3 = _cfg_rd16(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
L_0018e010:;
    r3 = _cfg_asr32(r1, 1u); _cfg_logic_f(r3, N, Z);
    r1 = _cfg_rd16((r0 + 0x2u));
    r12 = 0x0u;
    if (Z) { goto L_0018e040; }
L_0018e020:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    if (Z) { r2 = (r2) + (0x1u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (Z) { r12 = (r12) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018e020; }
L_0018e040:;
    r2 = (r2) + (r12);
L_0018e044:;
    r0 = _cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (N) { goto L_0018e05c; }
    r0 = (r8) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x1u); }
L_0018e05c:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x2u; }
    if (!Z && (N == V)) { _cfg_wr32(r7, r0); }
    if (!Z && (N == V)) { goto L_0018e0ac; }
    r1 = 0xeu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e0ac;
L_0018e084:;
    /* nop/hint */
    r0 = __h18_call_002d9618(r0, r1, r2, r3);
    r0 = 0xe0u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
L_0018e0ac:;
    r0 = r8;
    goto L_0018e4c4;
L_0018e0b4:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x61du));
    r0 = (r5) + (0x600u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018e100; }
    r1 = 0xfu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e198;
L_0018e100:;
    r1 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018e124; }
    r1 = 0x11u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e198;
L_0018e124:;
    r1 = _cfg_rd32((r5 + 0x618u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018e148; }
    r1 = 0xcu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e198;
L_0018e148:;
    r0 = _cfg_rd8((r0 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018e16c; }
    r1 = 0x10u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e198;
L_0018e16c:;
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002956c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018e198; }
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
L_0018e198:;
    r0 = 0x100016du;
L_0018e19c:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_0018f130;
L_0018e1a4:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r1 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x258u);
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r1 << 5u));
    r0 = (r0) + (0x3600u);
    r0 = _cfg_rd8s((r0 + 0x54u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r1 = 0xbu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e230:;
    r5 = (r4) + (0xcc00u);
    r5 = (r5) + (0x378u);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r6 = (r4) + ((r1 << 5u));
    r6 = (r6) + (0x3400u);
    r6 = (r6) + (0x254u);
    r0 = _cfg_rd8s(r6);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = (r4) + (0x3400u);
    r7 = (r7) + (0x134u);
    r9 = r0;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018e298; case 1u: goto L_0018e2ac; case 2u: goto L_0018e304; case 3u: goto L_0018e35c; case 4u: goto L_0018e4cc; case 5u: goto L_0018e5d0; case 6u: goto L_0018e65c; case 7u: goto L_0018e69c; case 8u: goto L_0018e6e4; default: break; } }
    goto L_0018f130;
L_0018e298:;
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    goto L_0018e694;
L_0018e2ac:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018e2e8; }
    r0 = _cfg_rd16((r9 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_0018e2e8:;
    r0 = 0x3574u;
    r1 = 0x5u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e568;
L_0018e304:;
    r5 = (r4) + (0x3400u);
    r5 = (r5) + (0x174u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = _cfg_rd32(r5);
    r1 = 0x6u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0030ab34(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x67u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    goto L_0018e694;
L_0018e35c:;
    /* nop/hint */
    r0 = __h18_call_0030aae0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r5 = 0x0u;
    r8 = r5;
    r0 = r9;
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002956ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0018e3a8; }
    r1 = 0x608u;
    r0 = (r9) + ((r0 << 1u));
    r1 = _cfg_rd16((r1 + r6));
    _cfg_wr16((r0 + 0x34u), r1);
L_0018e3a8:;
    r0 = 0x608u;
    r12 = 0x0u;
    _cfg_wr16((r0 + r6), r12);
L_0018e3b4:;
    r0 = (0x7u) - (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { r2 = (0x7u) - (r5); }
    if (Z || (N != V)) { goto L_0018e3fc; }
L_0018e3c8:;
    r1 = (r5) + (r0);
    r1 = (r6) + ((r1 << 1u));
    r1 = (r1) + (0x600u);
    r3 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018e3f0; }
    r3 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r1 + 0x8u), r3); }
    if (!Z) { _cfg_wr16((r1 + 0xau), r12); }
L_0018e3f0:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_0018e3c8; }
L_0018e3fc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0018e3b4; }
    r0 = (r6) + (0x600u);
    r0 = (r0) + (0x6u);
    r3 = 0x0u;
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x208u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r8 = (r8) + (0x1u); }
    r2 = 0x3u;
L_0018e430:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r8 = (r8) + (0x1u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r3 = (r3) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0018e430; }
    r1 = 0x616u;
    r0 = (r8) + (r3);
    r1 = _cfg_rd16((r1 + r6));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018e494; }
    r0 = 0x3574u;
    r1 = 0x6u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0030ab34(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    goto L_0018e4a4;
L_0018e494:;
    /* nop/hint */
    r0 = __h18_call_002f66e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
L_0018e4a4:;
    _cfg_wr32(r7, r0);
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = r9;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = r9;
    r0 = __h18_call_00295760(r0, r1, r2, r3);
    r0 = r9;
L_0018e4c4:;
    r0 = __h18_call_0029c084(r0, r1, r2, r3);
    goto L_0018f130;
L_0018e4cc:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0xd640u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018e504; }
    r0 = _cfg_rd16((r9 + 0x46u));
    r0 = __h18_call_0029c178(r0, r1, r2, r3);
    r0 = 0xd640u;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
L_0018e504:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = 0x3530u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_0018e548; }
    r1 = _cfg_rd8((r6 + 0x61du));
    r0 = (r6) + (0x600u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018e574; }
L_0018e530:;
    r1 = 0xfu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e548:;
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002956c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
L_0018e568:;
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    goto L_0018e694;
L_0018e574:;
    r1 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ecb0; }
    r1 = _cfg_rd32((r6 + 0x618u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018e5a4; }
L_0018e58c:;
    r1 = 0xcu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e5a4:;
    r0 = _cfg_rd8((r0 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018ecf4; }
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002956c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018e568; }
    goto L_0018f130;
L_0018e5d0:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
L_0018e5e4:;
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r1 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x258u);
    r1 = r2;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r1 << 5u));
    r0 = (r0) + (0x3600u);
    r0 = _cfg_rd8s((r0 + 0x54u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r1 = 0xbu;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e65c:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f6524(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = 0x9au;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x7u;
L_0018e694:;
    _cfg_wr32(r7, r0);
    goto L_0018f130;
L_0018e69c:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002956ac(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002efde0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    r0 = 0x3568u;
    if (Z) { r1 = 0xau; }
    if (!Z) { r1 = 0x9u; }
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    goto L_0018e694;
L_0018e6e4:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018e758; }
    r0 = 0x6u;
    _cfg_wr32(r7, r0);
    r0 = 0x3574u;
    r1 = 0x6u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0030aa98(r0, r1, r2, r3);
    r0 = 0x67u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e758:;
    /* nop/hint */
    r0 = __h18_call_00317f80(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32(r7, r0);
    r0 = 0x67u;
    goto L_0018ec1c;
L_0018e770:;
    r0 = r4;
    r0 = __h18_call_00216d68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018e784:;
    r0 = 0xcf78u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r7 = (r4) + ((r0 << 5u));
    r7 = (r7) + (0x3400u);
    r7 = (r7) + (0x254u);
    r0 = _cfg_rd8s(r7);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = (r4) + (0x3400u);
    r5 = (r5) + (0x134u);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_0018eafc; }
    if (N == V) { goto L_0018e7ec; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018e838; case 1u: goto L_0018e888; case 2u: goto L_0018e8fc; case 3u: goto L_0018ea1c; case 4u: goto L_0018ea40; case 5u: goto L_0018ea84; case 6u: goto L_0018eabc; default: break; } }
    goto L_0018f130;
L_0018e7ec:;
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { goto L_0018ec24; }
    if (N == V) { goto L_0018e814; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_0018eb18; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_0018eb68; }
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!Z) { goto L_0018f130; }
    goto L_0018ebc8;
L_0018e814:;
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { goto L_0018f130; }
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x1u); }
    if (Z) { _cfg_wr32(r5, r0); }
    if (Z) { goto L_0018f130; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_0018ec80; }
    goto L_0018f130;
L_0018e838:;
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0033c308(r0, r1, r2, r3);
    r7 = (r4) + (0xd000u);
    r1 = r0;
    _cfg_wr32((r7 + 0x38u), r0);
    r2 = _cfg_rd16((r6 + 0x46u));
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0033c0c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r7 + 0x3cu), r0);
    if (Z) { r0 = 0x64u; }
    if (Z) { goto L_0018eb9c; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029565c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018e888:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018e8c4; }
    r0 = _cfg_rd16((r6 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_0018e8c4:;
    r0 = 0x3574u;
    r1 = 0x8u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = (r4) + (0xd000u);
    { u32 _a = (r0 + 0x38u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002f6620(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r0 = (r4) + (0x3400u);
    r1 = 0x0u;
    r2 = (r2) + (0x1u);
    r0 = (r0) + (0x144u);
    _cfg_wr32(r5, r2);
    goto L_0018dd58;
L_0018e8fc:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = 0x3544u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018f130; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018e940; }
    r0 = __h18_call_002efe2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018e9b4; }
L_0018e940:;
    /* nop/hint */
    r0 = __h18_call_0032303c(r0, r1, r2, r3);
    r6 = (r4) + (0xd000u);
    r1 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0018e968; }
    r0 = __h18_call_002f65d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x100016eu; }
    if (Z) { goto L_0018e19c; }
L_0018e968:;
    r0 = 0x1u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = 0x9au;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x3568u;
    r1 = 0x7u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = 0x14u;
    _cfg_wr32((r6 + 0x48u), r0);
    _cfg_wr32(r5, r1);
    goto L_0018f130;
L_0018e9b4:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x1u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = 0x9au;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x3568u;
    r1 = 0x8u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = 0xd048u;
    r2 = 0x15u;
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr32(r5, r2);
    goto L_0018f130;
L_0018ea1c:;
    r0 = 0xd048u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295624(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
L_0018ea34:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    goto L_0018eb9c;
L_0018ea40:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x1u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x3574u;
    r1 = 0xau;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x46u));
    r1 = 0x0u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018ea84:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x1u;
    r0 = __h18_call_0030ab00(r0, r1, r2, r3);
    r0 = 0x100017au;
    /* nop/hint */
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018eabc:;
    /* nop/hint */
    r0 = __h18_call_0030aac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = (r4) + (0xd000u);
    { u32 _a = (r0 + 0x38u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r6) + ((r0 << 1u));
    _cfg_wr16((r0 + 0x34u), r1);
    r0 = (r6) + (0x34u);
    r0 = __h18_call_001cdffc(r0, r1, r2, r3);
    r0 = 0x63u;
    /* nop/hint */
    goto L_0018eb9c;
L_0018eafc:;
    r0 = 0xd048u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295624(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    goto L_0018ea34;
L_0018eb18:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x1u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x3574u;
    r1 = 0xbu;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x46u));
    r1 = 0x3u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0030ab00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018eb68:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = __h18_call_0030aac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = 0x64u;
L_0018eb9c:;
    _cfg_wr32(r5, r0);
    goto L_0018f130;
L_0018ebc8:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018ec10; }
    r0 = 0x3u;
    _cfg_wr32(r5, r0);
    r0 = 0x65u;
    goto L_0018ec1c;
L_0018ec10:;
    r0 = 0xau;
    _cfg_wr32(r5, r0);
    r0 = 0x65u;
L_0018ec1c:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_0018f130;
L_0018ec24:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018ec10; }
    r0 = 0x2u;
    _cfg_wr32(r5, r0);
    r0 = 0x3574u;
    r1 = 0x8u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x68u;
    /* nop/hint */
    goto L_0018ec1c;
L_0018ec80:;
    r0 = 0x0u;
    r0 = __h18_call_0029c6c4(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_00295760(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0x61cu));
    r0 = (r7) + (0x600u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ecc8; }
L_0018ecb0:;
    r1 = 0x11u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018ecc8:;
    r1 = _cfg_rd32((r7 + 0x618u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018ece8; }
    r0 = 0x0u;
    r0 = __h18_call_002954b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e58c;
L_0018ece8:;
    r0 = _cfg_rd8((r0 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ee08; }
L_0018ecf4:;
    r1 = 0x10u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018ed0c:;
    r0 = 0xcf78u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = (r4) + (0x3400u);
    r5 = (r5) + (0x134u);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ed5c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0018ed88; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0018f130; }
    goto L_0018edf0;
L_0018ed5c:;
    r0 = r6;
    r0 = __h18_call_0033bb28(r0, r1, r2, r3);
    r1 = 0xd040u;
    _cfg_wr32((r1 + r4), r0);
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018ed88:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018edd4; }
    r0 = _cfg_rd16((r6 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_0018edd4:;
    r0 = 0x3574u;
    r1 = 0xdu;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018edf0:;
    r0 = 0x3574u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
L_0018ee08:;
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002956c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018ee28:;
    r0 = r4;
    r0 = __h18_call_001ce98c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018ee3c:;
    r5 = (r4) + (0x3400u);
    r5 = (r5) + (0x134u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018ee68; case 1u: goto L_0018eed4; case 2u: goto L_0018ef4c; case 3u: goto L_0018f078; case 4u: goto L_0018f094; default: break; } }
    goto L_0018f130;
L_0018ee68:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0xcf78u;
    r1 = _cfg_rd8((r1 + 0x76u));
    r3 = 0x0u;
    r0 = _cfg_rd32((r0 + r4));
    r2 = (r0) + ((r0 << 4u));
    r2 = (r2) + ((r0 << 5u));
    r0 = (r4) + ((r2 << 5u));
    r0 = (r0) + (0x3600u);
    r0 = (r0) + (0xceu);
    r2 = (~(0x0u));
    r0 = _cfg_rd8(r0);
    r0 = (r1) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r1 = (r0 << 1u);
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r4) + (0x400u);
    r1 = r2;
    r0 = (r0) + (0x198u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_0018eed4:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0x3568u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r0 = 0x100017du;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r2 = 0xd558u;
    r1 = r0;
    r3 = 0x1u;
    r0 = (r2) | (_cfg_asr32(r2, 12u));
    _cfg_wr32((r2 + r4), r1);
    _cfg_wr8((r0 + r4), r3);
    goto L_0018f130;
L_0018ef4c:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0xd54cu;
    r1 = 0x0u;
    r3 = 0x0u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = (r2) - (r0);
    r2 = (r1 << 12u);
    r1 = (r0 >> 20u);
    r1 = (r1) | (r2);
    r0 = (r0 << 12u);
    r2 = 0x14u;
    r0 = __h18_call_002aa504(r0, r1, r2, r3);
    r6 = (r4) + (0xd000u);
    r6 = (r6) + (0x550u);
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    _cfg_wr32(r6, r0);
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
    r2 = r0;
    r3 = (r0 << 12u);
    r0 = _cfg_rd32(r6);
    r3 = (r3) | ((r1 >> 20u));
    r1 = (r1 << 12u);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r3), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (!C) { goto L_0018f00c; }
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r1 = 0xd55du;
    r0 = (r0 << 12u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd8((r1 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f00c; }
    r0 = (r1) - (0x5u);
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295fcc(r0, r1, r2, r3);
    r0 = 0xd55du;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
L_0018f00c:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r0 = 0xd55du;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f048; }
    r0 = 0xd558u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295fcc(r0, r1, r2, r3);
    r0 = 0xd55du;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
L_0018f048:;
    /* nop/hint */
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r0 = (r0 << 12u);
    _cfg_wr32(r6, r0);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x198u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018ea34;
L_0018f078:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018ea34; }
    goto L_0018f130;
L_0018f094:;
    /* nop/hint */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f130; }
    r5 = (r4) + (0xcc00u);
    r5 = (r5) + (0x378u);
    r1 = 0xcf74u;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r1 + r4));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0018f0e4; }
L_0018f0cc:;
    r1 = 0x14u;
    r0 = r4;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f130;
L_0018f0e4:;
    r0 = 0x6u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018e5e4;
L_0018f0f8:;
    r0 = 0x3568u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f130; }
    r0 = 0x0u;
    r0 = __h18_call_002954b8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    r0 = 0x352cu;
    r1 = 0x14u;
    _cfg_wr32((r0 + r4), r1);
L_0018f130:;
    r4 = (r4) + (0x3400u);
    r4 = (r4) + (0x144u);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0018f148:;
    sp = (sp) + (0x7cu);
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

void Result_Calc(void* p) {
    __h18_lift_0018bfec(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

// DECOMP_FUNC(0x001a15b0, 932)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
extern "C" u32 __h18_lift_001a15b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_DrawUp");
extern "C" u32 __h18_lift_001a15b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44dc20u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a1810; }
    r0 = r4;
    r0 = __h18_call_00296cbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a1814; }
    r10 = 0x44ea00u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1638; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1638:;
    r9 = (r4) + (0x3400u);
    r9 = (r9) + (0x12cu);
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { goto L_001a17bc; }
    r0 = 0x3534u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001a17bc; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x33cu);
    r11 = r0;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a17bc; }
    r8 = (r4) + (0x3400u);
    r8 = (r8) + (0x144u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N == V) { goto L_001a1770; }
    r0 = (r0) - ((r0 << 4u));
    r5 = _cfg_rd32(r10);
    r6 = (r0 << 1u);
    (void)_cfg_add_f(r6, 0xf0u, N, Z, C, V);
    if (N != V) { r6 = (~(0xefu)); }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a16e4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a16e4:;
    (void)_cfg_add_f(r6, 0xf0u, N, Z, C, V);
    r5 = 0xf1u;
    if (Z || (N != V)) { goto L_001a170c; }
    r3 = 0x0u;
    r2 = (r5) + (0x22u);
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a170c:;
    r0 = (r6) + (0xf0u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = 0x0u;
    r2 = 0x114u;
    r1 = 0x28u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1770; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1770:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a17bc; }
    r0 = r11;
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xf2u;
    r2 = (r0) + (0x23u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a17bc:;
    r0 = _cfg_rd32(r10);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_001a1804; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1804:;
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (N != V) { goto L_001a181c; }
L_001a1810:;
    r0 = 0x0u;
L_001a1814:;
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
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001a181c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a18dc; }
    r5 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1874; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1874:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003b35a8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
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
    if (Z) { goto L_001a18dc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001a18dc:;
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1924; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001a1924:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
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

void Result_DrawUp(void* p) {
    __h18_lift_001a15b0(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Result_DrawUp_Draft(void* task_ctx) {
    (void)task_ctx;
    // Stereoscopic Upper Screen 3D result render pass:
    // Party victory poses, 3D demon models, level-up banners, and whisper effects.
}
#endif

[[maybe_unused]] static void Result_DrawDown_Draft(void* task_ctx) {
    (void)task_ctx;
    // Lower Touchscreen reward HUD render pass:
    // Numerical EXP counter tickers, Macca tally summary, and acquired item list.
}

// DECOMP_FUNC(0x001c87d8, 156)
void Result_DrawDown(void*) {
    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }

    script_vm_func_002a755c(*reinterpret_cast<void**>(work + 0x3568));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3564));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x356C));
    script_vm_func_002c0128();

    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3570));

    script_vm_func_002a497c(0x14);
    script_vm_func_002a497c(0x25);

    for (s32 i = 0; i < 2; ++i) {
        script_vm_func_002aeb2c(0x28, static_cast<u32>(i));
    }

    engine_func_002c4360(work);
    g_ResultManager.work = nullptr;
}

extern "C" {
    s32  script_vm_func_00296cbc(void* work);                                 // 0x00296cbc
    void ui_func_003b6150(void* work, u32 a1, u32 a2);                        // 0x003b6150
    u32  ui_func_002bef7c(void* slot);                                        // 0x002bef7c
    u32  shop_func_002bef70(void* slot);                                      // 0x002bef70
    void ui_func_003b72a4(void* work, u32 a1, u32 a2);                        // 0x003b72a4
    void ui_func_003b6c7c(void* work, u32 a1, u32 a2);                        // 0x003b6c7c
    void Ui_DemonCompendiumSearch(void* work, u32 a1, u32 a2);                // 0x003b4bc0
}

// DECOMP_FUNC(0x001c8874, 264)
void func_001c8874(void*) {
    static constexpr u32 kStateOffset = 0x352C;
    static constexpr s32 kPreStepMaxState = 7;
    static constexpr s32 kModeA = 0x0A;
    static constexpr s32 kModeB = 0x11;
    static constexpr s32 kModeC = 0x12;
    static constexpr u32 kSlotAOffset = 0x50C;
    static constexpr u32 kSlotBOffset = 0xAC;
    static constexpr u32 kSlotCOffset = 0x598;

    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }
    if (script_vm_func_00296cbc(work) == 0) {
        return;
    }

    auto* const state_ptr = reinterpret_cast<s32*>(work + kStateOffset);
    if (*state_ptr <= kPreStepMaxState) {
        ui_func_003b6150(work, 0, 0);
    }

    switch (*state_ptr) {
    case kModeA: {
        void* const slot = work + kSlotAOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b72a4(work, a, b);
        break;
    }
    case kModeB: {
        void* const slot = work + kSlotBOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        Ui_DemonCompendiumSearch(work, a, b);
        break;
    }
    case kModeC: {
        void* const slot = work + kSlotCOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b6c7c(work, a, b);
        break;
    }
    default:
        break;
    }
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void func_001c8874_Draft(void* task_ctx) {
    (void)task_ctx;
    // Separate Result DDRAW task callback registered by Result_Init.
}
#endif

} // namespace smt4::ui
