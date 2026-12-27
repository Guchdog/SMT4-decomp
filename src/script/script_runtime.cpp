#include "script/script_runtime.h"
#include "engine/map_runtime.h"
#include "script/script_vm_extras.h"
#include "ui/status_down.h"
#include "ui/ui_scene_extras.h"

#include <cmath>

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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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


extern "C" u32 __h18_call_00208b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208b00"); // 0x00208b00
extern "C" u32 __h18_call_0025a434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025a434"); // 0x0025a434
extern "C" u32 __h18_call_0025ab10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ab10"); // 0x0025ab10
extern "C" u32 __h18_call_0025b640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b640"); // 0x0025b640
extern "C" u32 __h18_call_0025b6b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b6b0"); // 0x0025b6b0
extern "C" u32 __h18_call_0025b6e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025b6e8"); // 0x0025b6e8
extern "C" u32 __h18_call_0027dc18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc18"); // 0x0027dc18
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_0030fb3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030fb3c"); // 0x0030fb3c


namespace smt4::script {

// Partial, disassembly-backed readable sketch; intentionally not compiled.
// The previous stack/local-bank description was unsupported. This routine
// saves its two arguments in r7/sb, calls 0x002c2b1c, then resets counters at
// 0x004bf898, 0x004c149c, 0x004c2480, and 0x004c3224 plus sixteen words at
// 0x0049faf0..0x0049fb2c. It then walks records returned by
// 0x002d4eb8 (bounded/rechecked through 0x002920cc); signed byte +0 is the
// -1 terminator and signed byte +2 selects a record path. For matching
// +2 == 6/+0 == arg0 records it converts signed-halfword fields to floats,
// calls 0x00316f8c, and emits a 0x20-byte output record at
// 0x004be698 + counter*0x20. The +2 == 7 path emits a 0x1c-byte record at
// 0x004bf89c + counter*0x1c. More record types, later passes, and the meaning
// of the public argument types are not established by this partial model.
#if 0
void FlowScript_InitRuntimeMemory_ReadableDraft(
    FlowScriptRuntimeMem* arg0, void* arg1) {
    auto* const output_count =
        reinterpret_cast<volatile u32*>(0x004bf898);
    auto* const record_count =
        reinterpret_cast<volatile u32*>(0x004c149c);
    auto* const counter_4c3224 =
        reinterpret_cast<volatile u32*>(0x004c3224);
    auto* const type6_output =
        reinterpret_cast<volatile u8*>(0x004be698);
    auto* const type7_output =
        reinterpret_cast<volatile u8*>(0x004bf89c);

    *output_count = 0;
    *record_count = 0;
    *reinterpret_cast<volatile u32*>(0x004c2480) = 0;
    *counter_4c3224 = 0;
    for (u32 i = 0; i < 16; ++i) {
        *reinterpret_cast<volatile u32*>(0x0049faf0 + i * 4) = 0;
    }

    // The binary then performs multiple passes over compact records. Keep
    // these output buffers and their record conversion paths visible here,
    // but do not invent behavior for the unclassified record types.
    (void)arg0;
    (void)arg1;
    (void)type6_output;
    (void)type7_output;
}
#endif

extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002920cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920cc"); // 0x002920cc
extern "C" u32 __h18_call_002d4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d4eb8"); // 0x002d4eb8
extern "C" u32 __h18_call_00316f8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00316f8c"); // 0x00316f8c
extern "C" u32 __h18_call_002d2954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d2954"); // 0x002d2954
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_00291ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291ec4"); // 0x00291ec4
extern "C" u32 __h18_call_0031d6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031d6a4"); // 0x0031d6a4
extern "C" u32 __h18_call_002fb3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fb3f0"); // 0x002fb3f0
extern "C" u32 __h18_call_0020e5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0020e5d4"); // 0x0020e5d4
extern "C" u32 __h18_call_003236f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003236f8"); // 0x003236f8
extern "C" u32 __h18_call_0030f684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030f684"); // 0x0030f684
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_00323768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00323768"); // 0x00323768
extern "C" u32 __h18_call_00291e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00291e48"); // 0x00291e48
extern "C" u32 __h18_call_0021dac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021dac4"); // 0x0021dac4
// DECOMP_FUNC(0x00277f9c, 12192)
extern "C" u32 __h18_lift_00277f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_InitRuntimeMemory");
extern "C" u32 __h18_lift_00277f9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[352];
    _cfg_zero_sp(sp_buf, 352u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r7 = r0;
    r9 = r1;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xdcu);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r8 = 0x4bf698u;
    r6 = r0;
    r0 = 0x4c149cu;
    r11 = 0x0u;
    _cfg_wr32((r8 + 0x200u), r11);
    _cfg_wr32((sp + 0xc8u), r0);
    _cfg_wr32(r0, r11);
    r0 = (r0) + (0x4u);
    r10 = 0x49f91cu;
    _cfg_wr32((r0 + 0xf80u), r11);
    r0 = 0x4c2424u;
    r5 = r11;
    _cfg_wr32((r0 + 0xe00u), r11);
    _cfg_wr32((r10 + 0x1d4u), r11);
    _cfg_wr32((r10 + 0x1d8u), r11);
    _cfg_wr32((r10 + 0x1dcu), r11);
    _cfg_wr32((r10 + 0x1e0u), r11);
    _cfg_wr32((r10 + 0x1e4u), r11);
    _cfg_wr32((r10 + 0x1e8u), r11);
    _cfg_wr32((r10 + 0x1ecu), r11);
    _cfg_wr32((r10 + 0x1f0u), r11);
    _cfg_wr32((r10 + 0x1f4u), r11);
    _cfg_wr32((r10 + 0x1f8u), r11);
    _cfg_wr32((r10 + 0x1fcu), r11);
    _cfg_wr32((r10 + 0x200u), r11);
    _cfg_wr32((r10 + 0x204u), r11);
    _cfg_wr32((r10 + 0x208u), r11);
    _cfg_wr32((r10 + 0x20cu), r11);
    _cfg_wr32((r10 + 0x210u), r11);
    r0 = __h18_call_002920cc(r0, r1, r2, r3);
    s[19] = 0x40a00000u;
    s[20] = 0x3f360b61u;
    s[17] = 0x0u;
    s[18] = 0x47800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00278978; }
L_00278044:;
    r0 = r5;
    r0 = __h18_call_002d4eb8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00278978; }
    r1 = _cfg_rd8s((r4 + 0x2u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_0027809c; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_0027811c; }
    (void)_cfg_sub_f(r7, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00278080; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00278224; }
L_00278080:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r4 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (!Z) { goto L_00278964; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002782b0; }
    goto L_0027829c;
L_0027809c:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00278964; }
    r12 = _cfg_rd16s((r4 + 0x4u));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xcu));
    s[3] = r12;
    s[2] = r3;
    s[1] = r2;
    s[0] = r1;
    r0 = _cfg_rd16s((r4 + 0x12u));
    r4 = _cfg_rd8s((r4 + 0x1u));
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[21] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[22] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[23] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00316f8c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r8 + 0x200u));
    r3 = r0;
    r0 = 0x4be698u;
    r0 = (r0) + ((r2 << 5u));
    r2 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x10u), s[17]);
    _cfg_wr32((r0 + 0x14u), s[23]);
    r0 = (r0) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[21]);
    _cfg_wr32(_b + 4u, s[22]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd32((r8 + 0x200u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r8 + 0x200u), r0);
    goto L_00278964;
L_0027811c:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00278964; }
    lr = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r4 + 0xcu));
    s[0] = lr;
    r3 = _cfg_rd16s((r4 + 0xau));
    s[1] = r1;
    r1 = _cfg_rd32((sp + 0xc8u));
    s[3] = r0;
    s[2] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = _cfg_rd32(r1);
    r0 = 0x4bf89cu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r3 = ((r3 << 3u)) - (r3);
    r12 = _cfg_rd8s((r4 + 0x1u));
    r0 = (r0) + ((r3 << 2u));
    r2 = _cfg_rd16((r4 + 0x12u));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[17]);
    _cfg_wr32((r0 + 0x10u), s[17]);
    _cfg_wr32((r0 + 0x14u), s[3]);
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r7, 0x64u, N, Z, C, V);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr16((r0 + 0x18u), r2);
    _cfg_wr16((r0 + 0x1au), r12);
    r0 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    if (N != V) { goto L_00278964; }
    r0 = _cfg_rd16s((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (!Z) { goto L_00278964; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0xau));
    s[0] = r0;
    r3 = _cfg_rd16s((r4 + 0xcu));
    s[1] = r1;
    r1 = 0x4c2424u;
    s[4] = r2;
    s[2] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r1 + 0xe00u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r12 = _cfg_rd8s((r4 + 0x1u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[17]);
    _cfg_wr32((r0 + 0x8u), s[3]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x10u), s[17]);
    _cfg_wr32((r0 + 0x14u), s[2]);
    _cfg_wr32((r0 + 0x18u), r12);
    r0 = _cfg_rd32((r1 + 0xe00u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r1 + 0xe00u), r0);
    goto L_00278964;
L_00278224:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00278964; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0xau));
    s[0] = r0;
    r3 = _cfg_rd16s((r4 + 0xcu));
    s[3] = r1;
    r1 = 0x4c2424u;
    s[1] = r2;
    s[2] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r1 + 0xe00u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    r12 = _cfg_rd8s((r4 + 0x1u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[17]);
    _cfg_wr32((r0 + 0x8u), s[3]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x10u), s[17]);
    _cfg_wr32((r0 + 0x14u), s[2]);
    _cfg_wr32((r0 + 0x18u), r12);
    r0 = _cfg_rd32((r1 + 0xe00u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r1 + 0xe00u), r0);
    goto L_00278964;
L_0027829c:;
    r0 = _cfg_rd8s((r4 + 0x3u));
    r0 = __h18_call_002d2954(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00278964; }
L_002782b0:;
    s[0] = s[17];
    _cfg_wr32((sp + 0x3cu), s[0]);
    _cfg_wr32((sp + 0x40u), s[19]);
    _cfg_wr32((sp + 0x44u), s[0]);
    r0 = _cfg_rd16s((r4 + 0xau));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x54u), s[1]);
    _cfg_wr32((sp + 0x58u), s[19]);
    _cfg_wr32((sp + 0x5cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0xau));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x48u), s[1]);
    _cfg_wr32((sp + 0x4cu), s[19]);
    r0 = _cfg_rd16s((r4 + 0xcu));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x50u), s[1]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[19]);
    r0 = _cfg_rd16s((r4 + 0xcu));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x38u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x10u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = s[0];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r0 = 0x1u; }
    if (C) { r0 = 0x0u; }
    _cfg_wr32((sp + 0xb0u), r0);
    r0 = 0x0u;
    s[1] = s[16];
    _cfg_wr32((sp + 0xb4u), r0);
    _cfg_wr32((sp + 0xb8u), r0);
    r0 = 0x47800000u;
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00278378; }
L_00278368:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[18]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00278368; }
L_00278378:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00278394; }
L_00278384:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00278384; }
L_00278394:;
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002783b4; }
L_002783a4:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002783a4; }
L_002783b4:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = ((r0) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = r0;
    r2 = ((r2) & 0xFFFFu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r1;
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    s[6] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[7] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    goto L_00278428;
L_00278428:;
    r12 = (r0) & (0xffu);
    r0 = 0x407fc0u;
    r3 = (r2) & (0xffu);
    lr = (r1) & (0xffu);
    r2 = (r0) + ((r12 << 4u));
    s[8] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = (r0) + ((lr << 4u));
    s[3] = _cfg_rd32(r2);
    s[9] = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + ((r3 << 4u));
    s[0] = _cfg_rd32(r1);
    s[12] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[6]) * _cfg_f32(s[9])));
    s[2] = _cfg_rd32(r0);
    s[10] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[7]) * _cfg_f32(s[12])));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[13] = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0xb0u));
    lr = _cfg_rd32((sp + 0xb4u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r12 = _cfg_rd32((sp + 0xb8u));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[8]) * _cfg_f32(s[13])));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[14] = _cfg_rd32((r1 + 0xcu));
    s[12] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = (sp) + (0x4u);
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[14])));
    r3 = (sp) + (0x3cu);
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[11] = s[9];
    s[10] = s[8];
    s[13] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32(sp, s[13]);
    _cfg_wr32((sp + 0x10u), s[4]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    _cfg_wr32((sp + 0x18u), s[6]);
    _cfg_wr32((sp + 0x14u), s[7]);
    _cfg_wr32((sp + 0x20u), s[12]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    _cfg_wr32((sp + 0xcu), r11);
    _cfg_wr32((sp + 0x1cu), r11);
    _cfg_wr32((sp + 0x2cu), r11);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xeu));
    r1 = 0x0u;
    s[0] = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xb0u), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[16];
    s[2] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r0 = 0x1u; }
    if (C) { r0 = 0x0u; }
    { u32 _a = (sp + 0xb4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002785fc; }
L_002785ec:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002785ec; }
L_002785fc:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00278618; }
L_00278608:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00278608; }
L_00278618:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r12 = (r1) & (0xffu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = ((r2) & 0xFFFFu);
    lr = (r2) & (0xffu);
    r3 = s[3];
    s[3] = r1;
    r1 = 0x407fc0u;
    r3 = ((r3) & 0xFFFFu);
    r0 = (r1) + ((lr << 4u));
    lr = _cfg_rd32((sp + 0xb4u));
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r1) + ((r12 << 4u));
    r12 = _cfg_rd32((sp + 0xb8u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r3;
    r3 = (r3) & (0xffu);
    s[6] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r2 + 0x4u));
    r1 = (r1) + ((r3 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[7] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[1] = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    s[3] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    r0 = _cfg_rd32((sp + 0xb0u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[6]) * _cfg_f32(s[12])));
    { u32 _b = r1;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[7]) * _cfg_f32(s[9])));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[8]) * _cfg_f32(s[13])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[14])));
    r0 = (sp) + (0x4u);
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[13] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32((-_cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[9] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32(sp, s[13]);
    s[10] = s[7];
    s[11] = s[9];
    _cfg_wr32((sp + 0x10u), s[5]);
    _cfg_wr32((sp + 0x24u), s[3]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x18u), s[6]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[12]);
    r3 = (sp) + (0x3cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    _cfg_wr32((sp + 0xcu), r11);
    _cfg_wr32((sp + 0x1cu), r11);
    _cfg_wr32((sp + 0x2cu), r11);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[2] = _cfg_rd32((sp + 0x40u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[4] = _cfg_rd32((sp + 0x54u));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[5] = _cfg_rd32((sp + 0x58u));
    s[15] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[16] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[7] = _cfg_rd32((sp + 0x48u));
    s[14] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[8] = _cfg_rd32((sp + 0x4cu));
    s[12] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[11] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[8] = _cfg_rd32((sp + 0x50u));
    s[9] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[13] = r0;
    s[13] = _cfg_u32(static_cast<float>(static_cast<s32>(s[13])));
    s[10] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[9]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[13]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[16]) * _cfg_f32(s[12])));
    _cfg_wr32((sp + 0x50u), s[8]);
    s[21] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[13] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[21]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    s[15] = _cfg_rd32((sp + 0x30u));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[14]) * _cfg_f32(s[9])));
    s[9] = r0;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[12] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[13]));
    s[9] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[9]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[11]) * _cfg_f32(s[11])));
    _cfg_wr32((sp + 0x30u), s[9]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[10]) * _cfg_f32(s[10])));
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[16] = _cfg_rd32((sp + 0x34u));
    s[15] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    s[14] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[15]));
    s[10] = r0;
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[12] = _cfg_u32(_cfg_f32(s[13]) / _cfg_f32(s[15]));
    s[10] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[10]));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[13] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[15]));
    s[11] = r0;
    s[15] = _cfg_rd32((sp + 0x38u));
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[11] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[11]));
    _cfg_wr32((sp + 0x38u), s[11]);
    r2 = _cfg_rd8s((r4 + 0x3u));
    r1 = _cfg_rd16s((r4 + 0x12u));
    r0 = _cfg_rd8((r4 + 0x2u));
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0x2u));
    r0 = (r10) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x1d4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1d4u), r1);
L_00278964:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_002920cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00278044; }
L_00278978:;
    r5 = 0x0u;
    r0 = __h18_call_0031d6a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00279144; }
L_0027898c:;
    r0 = r5;
    r0 = __h18_call_002fb3f0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00279144; }
    r1 = _cfg_rd8s((r4 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00279038; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00279094; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00279130; }
    r0 = _cfg_rd8s((r4 + 0x1u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00279130; }
    s[16] = s[17];
    lr = 0x0u;
    r1 = lr;
    _cfg_wr32((sp + 0x3cu), s[16]);
    _cfg_wr32((sp + 0x40u), s[19]);
    _cfg_wr32((sp + 0x44u), s[16]);
    r0 = _cfg_rd16s((r4 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x54u), s[0]);
    _cfg_wr32((sp + 0x58u), s[19]);
    _cfg_wr32((sp + 0x5cu), s[16]);
    r0 = _cfg_rd16s((r4 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x48u), s[0]);
    _cfg_wr32((sp + 0x4cu), s[19]);
    r0 = _cfg_rd16s((r4 + 0xcu));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x50u), s[0]);
    _cfg_wr32((sp + 0x30u), s[16]);
    _cfg_wr32((sp + 0x34u), s[19]);
    r0 = _cfg_rd16s((r4 + 0xcu));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x38u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x10u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[21] = s[16];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r0 = 0x1u; }
    if (C) { r0 = 0x0u; }
    _cfg_wr32((sp + 0xb4u), r0);
    r0 = 0x47800000u;
    s[0] = s[21];
    r2 = s[1];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { goto L_00278a90; }
L_00278a80:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00278a80; }
L_00278a90:;
    r2 = s[16];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { goto L_00278aac; }
L_00278a9c:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    r2 = s[16];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00278a9c; }
L_00278aac:;
    r2 = 0x47800000u;
    r3 = s[0];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { r0 = r2; }
    if (N != V) { goto L_00278ad0; }
L_00278ac0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00278ac0; }
L_00278ad0:;
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[16]));
    r3 = ((r2) & 0xFFFFu);
    r8 = (r3) & (0xffu);
    r2 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = ((r2) & 0xFFFFu);
    r0 = s[2];
    s[2] = r3;
    r3 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    r12 = (r0) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = r2;
    s[3] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = r0;
    r0 = 0x407fc0u;
    s[6] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    r2 = (r0) + ((r8 << 4u));
    r3 = (r0) + ((r3 << 4u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[12] = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + ((r12 << 4u));
    s[7] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r2);
    s[13] = _cfg_rd32((r3 + 0x8u));
    s[10] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[6]) * _cfg_f32(s[12])));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[14] = _cfg_rd32((r0 + 0xcu));
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_rd32(r3);
    s[2] = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0xb4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[7]) * _cfg_f32(s[13])));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[9] = _cfg_rd32((r3 + 0xcu));
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[8]) * _cfg_f32(s[14])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[9])));
    r0 = (sp) + (0x4u);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[10] = s[7];
    s[11] = s[9];
    _cfg_wr32(sp, s[12]);
    _cfg_wr32((sp + 0x10u), s[4]);
    _cfg_wr32((sp + 0x24u), s[2]);
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x28u), s[1]);
    _cfg_wr32((sp + 0x18u), s[6]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[13]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    _cfg_wr32((sp + 0xcu), r11);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x1cu), r11);
    _cfg_wr32((sp + 0x2cu), r11);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    r8 = sp;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xeu));
    lr = 0x0u;
    r1 = 0x0u;
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[21];
    s[2] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r0 = 0x1u; }
    if (C) { r0 = 0x0u; }
    _cfg_wr32((sp + 0xb8u), r0);
    r0 = 0x47800000u;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { goto L_00278ce0; }
L_00278cd0:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00278cd0; }
L_00278ce0:;
    r2 = s[0];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { goto L_00278cfc; }
L_00278cec:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00278cec; }
L_00278cfc:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    lr = _cfg_rd32((sp + 0xb8u));
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r2) & 0xFFFFu);
    r8 = (r3) & (0xffu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = ((r2) & 0xFFFFu);
    r0 = s[3];
    s[3] = r3;
    r3 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    r12 = (r0) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = 0x407fc0u;
    r3 = (r2) + ((r3 << 4u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r0;
    r0 = (r2) + ((r8 << 4u));
    s[6] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[10] = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + ((r12 << 4u));
    s[11] = _cfg_rd32((r3 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_rd32(r2);
    s[12] = _cfg_rd32((r2 + 0x8u));
    s[7] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[5] = _cfg_rd32((r0 + 0x4u));
    s[9] = _cfg_rd32((r0 + 0xcu));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[14] = _cfg_rd32((r2 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[6]) * _cfg_f32(s[9])));
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r0);
    s[0] = _cfg_rd32(r3);
    s[13] = _cfg_rd32((r3 + 0xcu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[6]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[7]) * _cfg_f32(s[11])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[13])));
    r0 = (sp) + (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[8]) * _cfg_f32(s[14])));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32(sp, s[12]);
    s[10] = s[7];
    s[11] = s[9];
    _cfg_wr32((sp + 0x10u), s[4]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x18u), s[6]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[13]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    _cfg_wr32((sp + 0xcu), r11);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x1cu), r11);
    _cfg_wr32((sp + 0x2cu), r11);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    r8 = sp;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r8;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[2] = _cfg_rd32((sp + 0x40u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[4] = _cfg_rd32((sp + 0x54u));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[5] = _cfg_rd32((sp + 0x58u));
    s[15] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[16] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[7] = _cfg_rd32((sp + 0x48u));
    s[14] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[8] = _cfg_rd32((sp + 0x4cu));
    s[12] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[11] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[8] = _cfg_rd32((sp + 0x50u));
    s[9] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[13] = r0;
    s[13] = _cfg_u32(static_cast<float>(static_cast<s32>(s[13])));
    s[10] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[9]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[13]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[16]) * _cfg_f32(s[12])));
    _cfg_wr32((sp + 0x50u), s[8]);
    s[21] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[13] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[21]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    s[15] = _cfg_rd32((sp + 0x30u));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[14]) * _cfg_f32(s[9])));
    s[9] = r0;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[12] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[13]));
    s[9] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[9]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[11]) * _cfg_f32(s[11])));
    _cfg_wr32((sp + 0x30u), s[9]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[10]) * _cfg_f32(s[10])));
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[16] = _cfg_rd32((sp + 0x34u));
    s[15] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    s[14] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[15]));
    s[10] = r0;
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[12] = _cfg_u32(_cfg_f32(s[13]) / _cfg_f32(s[15]));
    s[10] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[10]));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[13] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[15]));
    s[11] = r0;
    s[15] = _cfg_rd32((sp + 0x38u));
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[11] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[11]));
    _cfg_wr32((sp + 0x38u), s[11]);
    r0 = _cfg_rd8s((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002790f4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00279114; }
    goto L_00279130;
L_00279038:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r4 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (!Z) { goto L_00279130; }
    r2 = _cfg_rd16s((r4 + 0xeu));
    r3 = _cfg_rd16s((r4 + 0xcu));
    r12 = _cfg_rd16s((r4 + 0xau));
    s[0] = r2;
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd16s((r4 + 0x4u));
    s[1] = r3;
    s[2] = r12;
    s[5] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r1;
    r4 = _cfg_rd8s((r4 + 0x3u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    r1 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x0u;
    goto L_002790ec;
L_00279094:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r4 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (!Z) { goto L_00279130; }
    r2 = _cfg_rd16s((r4 + 0xeu));
    r3 = _cfg_rd16s((r4 + 0xcu));
    r12 = _cfg_rd16s((r4 + 0xau));
    s[0] = r2;
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd16s((r4 + 0x4u));
    s[3] = r3;
    s[2] = r12;
    s[1] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r1;
    r4 = _cfg_rd8s((r4 + 0x3u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x1u;
L_002790ec:;
    r0 = __h18_call_0020e5d4(r0, r1, r2, r3);
    goto L_00279130;
L_002790f4:;
    r1 = _cfg_rd8s((r4 + 0x3u));
    r2 = 0x0u;
    r0 = 0x9u;
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x1f8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0x1f8u), r0);
    goto L_00279130;
L_00279114:;
    r1 = _cfg_rd8s((r4 + 0x3u));
    r2 = 0x0u;
    r0 = 0xau;
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x1fcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0x1fcu), r0);
L_00279130:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_0031d6a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027898c; }
L_00279144:;
    r0 = _cfg_rd8((r6 + 0xde0u));
    r8 = (r6) + (0xd00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002791ac; }
    r0 = _cfg_rd8s((r8 + 0xe1u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_002791ac; }
    r0 = _cfg_rd8s((r8 + 0xe2u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_002791ac; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0xc8u), r0);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[21] = s[19]; }
    if (!Z && (N == V)) { s[19] = s[17]; }
    if (Z || (N != V)) { goto L_0027af1c; }
L_0027918c:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0xd00u);
    r1 = _cfg_rd8s((r0 + 0xe4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027a198; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0027a850; }
    goto L_0027af0c;
L_002791ac:;
    r0 = 0x0u;
    r5 = 0x1u;
    _cfg_wr32((sp + 0xc8u), r0);
    _cfg_wr8((r6 + 0xde0u), r5);
    _cfg_wr8((r6 + 0xde1u), r7);
    _cfg_wr8((r6 + 0xde2u), r9);
    _cfg_wr8((r6 + 0xde3u), r0);
    _cfg_wr32((r6 + 0xde4u), r0);
    _cfg_wr32((r6 + 0xde8u), r0);
    _cfg_wr32((r6 + 0xdecu), r0);
    _cfg_wr32((r6 + 0xdf0u), r0);
    _cfg_wr32((r6 + 0xdf4u), r0);
    _cfg_wr32((r6 + 0xdf8u), r0);
    _cfg_wr32((r6 + 0xdfcu), r0);
    _cfg_wr32((r6 + 0xe00u), r0);
    _cfg_wr32((r6 + 0xe04u), r0);
    _cfg_wr32((r6 + 0xe08u), r0);
    _cfg_wr32((r6 + 0xe0cu), r0);
    r4 = 0x0u;
    _cfg_wr32((r6 + 0xe10u), r0);
    r0 = __h18_call_003236f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_002799d0; }
    r0 = (r6) + (0xc00u);
    r0 = (r0) + (0x1e4u);
    _cfg_wr32((sp + 0xccu), r0);
    r0 = (r6) + (0xc00u);
    r0 = (r0) + (0x1ecu);
    _cfg_wr32((sp + 0xd4u), r0);
L_00279224:;
    r0 = r4;
    r0 = __h18_call_0030f684(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002799bc; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_002799bc; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_002799bc; }
    r0 = _cfg_rd16s((r5 + 0x10u));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00279270; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002799bc; }
L_00279270:;
    r0 = _cfg_rd16s((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027928c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002799bc; }
L_0027928c:;
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002792d8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x63u;
    if (Z) { goto L_002792bc; }
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x17u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002799bc; }
    goto L_002792ec;
L_002792bc:;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x16u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r11 = _cfg_rd16s((r5 + 0x14u)); }
    if (N != V) { goto L_002799bc; }
    goto L_002792ec;
L_002792d8:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x17u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002799bc; }
L_002792ec:;
    _cfg_wr32((sp + 0x3cu), s[17]);
    _cfg_wr32((sp + 0x40u), s[19]);
    _cfg_wr32((sp + 0x44u), s[17]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x47800000u;
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x54u), s[0]);
    _cfg_wr32((sp + 0x58u), s[19]);
    _cfg_wr32((sp + 0x5cu), s[17]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x48u), s[0]);
    _cfg_wr32((sp + 0x4cu), s[19]);
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x50u), s[0]);
    _cfg_wr32((sp + 0x30u), s[17]);
    _cfg_wr32((sp + 0x34u), s[19]);
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x38u), s[0]);
    r0 = _cfg_rd8s((r5 + 0xeu));
    s[0] = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xc0u), r0);
    _cfg_wr32((sp + 0xd8u), r0);
    r0 = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[22] = s[17];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    s[0] = s[22];
    s[1] = s[22];
    r1 = s[2];
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_002793b4; }
L_002793a4:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[18]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002793a4; }
L_002793b4:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_002793d0; }
L_002793c0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002793c0; }
L_002793d0:;
    r1 = 0x47800000u;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { r0 = r1; }
    if (N != V) { goto L_002793f4; }
L_002793e4:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002793e4; }
L_002793f4:;
    s[5] = static_cast<u32>(_cfg_f32(s[2]));
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    s[4] = static_cast<u32>(_cfg_f32(s[1]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r3 = s[5];
    r1 = s[3];
    r2 = s[4];
    goto L_00279418;
L_00279418:;
    r12 = ((r3) & 0xFFFFu);
    s[5] = r12;
    lr = ((r1) & 0xFFFFu);
    s[7] = lr;
    r0 = ((r2) & 0xFFFFu);
    s[9] = r0;
    r3 = (r0) & (0xffu);
    s[13] = _cfg_u32(static_cast<float>(s[5]));
    r0 = 0x407fc0u;
    s[14] = _cfg_u32(static_cast<float>(s[7]));
    r2 = (r12) & (0xffu);
    s[15] = _cfg_u32(static_cast<float>(s[9]));
    r2 = (r0) + ((r2 << 4u));
    r1 = (lr) & (0xffu);
    s[6] = _cfg_rd32(r2);
    s[8] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[13]));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[14]));
    r1 = (r0) + ((r1 << 4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[15]));
    r0 = (r0) + ((r3 << 4u));
    s[3] = _cfg_rd32(r1);
    s[12] = _cfg_rd32((r1 + 0x8u));
    s[5] = _cfg_rd32(r0);
    s[9] = _cfg_rd32((r0 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[10])));
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[16] = _cfg_rd32((r0 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    r0 = _cfg_rd32((sp + 0xc0u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[21] = _cfg_rd32((r1 + 0xcu));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0xd8u));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    r1 = (sp) + (0x4u);
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[7]));
    r3 = (sp) + (0x3cu);
    s[1] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[5]));
    s[9] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    s[6] = _cfg_u32((-_cfg_f32(s[3])));
    s[4] = s[1];
    s[5] = s[9];
    _cfg_wr32(sp, s[11]);
    _cfg_wr32((sp + 0x10u), s[10]);
    _cfg_wr32((sp + 0x24u), s[13]);
    _cfg_wr32((sp + 0x28u), s[12]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x14u), s[2]);
    _cfg_wr32((sp + 0x20u), s[6]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xcu));
    r12 = 0x0u;
    lr = 0x0u;
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = s[22];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[8] = s[0];
    if (!C) { r0 = 0x1u; }
    if (C) { r0 = 0x0u; }
    _cfg_wr32((sp + 0xb0u), r0);
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00279610; }
L_00279600:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279600; }
L_00279610:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027962c; }
L_0027961c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027961c; }
L_0027962c:;
    s[2] = static_cast<u32>(_cfg_f32(s[8]));
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    s[4] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r3 = s[2];
    r1 = s[3];
    r2 = s[4];
    r3 = ((r3) & 0xFFFFu);
    s[4] = r3;
    r12 = ((r1) & 0xFFFFu);
    s[6] = r12;
    r0 = ((r2) & 0xFFFFu);
    s[11] = r0;
    r2 = (r3) & (0xffu);
    s[13] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r0) & (0xffu);
    s[14] = _cfg_u32(static_cast<float>(s[6]));
    r0 = 0x407fc0u;
    s[15] = _cfg_u32(static_cast<float>(s[11]));
    r1 = (r12) & (0xffu);
    r2 = (r0) + ((r2 << 4u));
    r1 = (r0) + ((r1 << 4u));
    s[5] = _cfg_rd32(r2);
    s[7] = _cfg_rd32((r2 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[13]));
    r2 = (r2) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[14]));
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[15]));
    r0 = (r0) + ((r3 << 4u));
    s[2] = _cfg_rd32(r1);
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_rd32(r0);
    s[11] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[9])));
    s[6] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[21] = _cfg_rd32((r0 + 0xcu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[11])));
    r0 = _cfg_rd32((sp + 0xb0u));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[12] = _cfg_rd32((r1 + 0xcu));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    r1 = (sp) + (0x4u);
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    r0 = 0x0u;
    s[8] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    s[9] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    s[10] = s[8];
    s[11] = s[9];
    _cfg_wr32(sp, s[12]);
    _cfg_wr32((sp + 0x10u), s[6]);
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[8]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x24u), s[4]);
    _cfg_wr32((sp + 0x28u), s[3]);
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x14u), s[1]);
    _cfg_wr32((sp + 0x20u), s[5]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[2] = _cfg_rd32((sp + 0x40u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[4] = _cfg_rd32((sp + 0x54u));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[5] = _cfg_rd32((sp + 0x58u));
    s[15] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[12] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[7] = _cfg_rd32((sp + 0x48u));
    s[13] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[8] = _cfg_rd32((sp + 0x4cu));
    s[14] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[10] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[8] = r0;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[8] = _cfg_rd32((sp + 0x50u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[14]));
    _cfg_wr32((sp + 0x50u), s[8]);
    s[11] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[15]) * _cfg_f32(s[11])));
    s[11] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[11]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[13]) * _cfg_f32(s[10])));
    s[10] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[12]) * _cfg_f32(s[14])));
    s[12] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[11]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[9]) * _cfg_f32(s[9])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[10]) * _cfg_f32(s[10])));
    s[15] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    s[12] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[15]));
    s[13] = _cfg_u32(_cfg_f32(s[9]) / _cfg_f32(s[15]));
    s[9] = r0;
    s[14] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[15]));
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[9] = _cfg_rd32((sp + 0x30u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((sp + 0x30u), s[9]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[10] = r0;
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[10] = _cfg_rd32((sp + 0x34u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[11] = r0;
    r0 = (r4) + (0x1000u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0xbu;
    s[15] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[11] = _cfg_rd32((sp + 0x38u));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[15]));
    _cfg_wr32((sp + 0x38u), s[11]);
    r1 = _cfg_rd8s((r5 + 0xfu));
    r5 = r2;
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x200u));
    r1 = 0x1u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0x200u), r0);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r2 = _cfg_rd32((sp + 0xccu));
    _cfg_wr8((r0 + r2), r1);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r1 = _cfg_rd32((sp + 0xd4u));
    _cfg_wr8((r0 + r1), r4);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0xd00u);
    _cfg_wr16((r0 + 0xf4u), r11);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0xe00u);
    _cfg_wr16((r0 + 0x4u), r5);
    r0 = _cfg_rd8((r8 + 0xe3u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0xde3u), r0);
L_002799bc:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_003236f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00279224; }
L_002799d0:;
    r4 = 0x0u;
    r0 = __h18_call_00323768(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027af1c; }
    r0 = (r6) + (0xc00u);
    r11 = (r6) + (0xc00u);
    r0 = (r0) + (0x1ecu);
    r11 = (r11) + (0x1e4u);
    _cfg_wr32((sp + 0xd8u), r0);
L_002799f8:;
    r0 = r4;
    r0 = __h18_call_00291e48(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027a180; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027a180; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_0027a180; }
    r0 = _cfg_rd16s((r5 + 0x10u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00279a44; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027a180; }
L_00279a44:;
    r0 = _cfg_rd16s((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00279a60; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027a180; }
L_00279a60:;
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00279aac; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x63u;
    if (Z) { goto L_00279a90; }
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x17u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a180; }
    goto L_00279ac0;
L_00279a90:;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x16u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r10 = _cfg_rd16s((r5 + 0x14u)); }
    if (N != V) { goto L_0027a180; }
    goto L_00279ac0;
L_00279aac:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x17u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a180; }
L_00279ac0:;
    s[16] = s[17];
    _cfg_wr32((sp + 0x3cu), s[16]);
    _cfg_wr32((sp + 0x40u), s[19]);
    _cfg_wr32((sp + 0x44u), s[16]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x54u), s[0]);
    _cfg_wr32((sp + 0x58u), s[19]);
    _cfg_wr32((sp + 0x5cu), s[16]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x48u), s[0]);
    _cfg_wr32((sp + 0x4cu), s[19]);
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x50u), s[0]);
    _cfg_wr32((sp + 0x30u), s[16]);
    _cfg_wr32((sp + 0x34u), s[19]);
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (0x0u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x38u), s[0]);
    r0 = _cfg_rd8s((r5 + 0xeu));
    s[0] = r0;
    r0 = 0x0u;
    lr = r0;
    _cfg_wr32((sp + 0xc0u), r0);
    r0 = 0x47800000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[23] = s[16];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r3 = 0x1u; }
    if (C) { r3 = 0x0u; }
    s[0] = s[23];
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00279b84; }
L_00279b74:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279b74; }
L_00279b84:;
    r1 = s[16];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00279ba0; }
L_00279b90:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    r1 = s[16];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279b90; }
L_00279ba0:;
    r1 = 0x47800000u;
    r2 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { r0 = r1; }
    if (N != V) { goto L_00279bc4; }
L_00279bb4:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279bb4; }
L_00279bc4:;
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    s[4] = static_cast<u32>(_cfg_f32(s[0]));
    s[3] = static_cast<u32>(_cfg_f32(s[16]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = s[2];
    r1 = s[4];
    r0 = s[3];
    r3 = ((r2) & 0xFFFFu);
    s[4] = r3;
    r12 = ((r0) & 0xFFFFu);
    s[6] = r12;
    r0 = ((r1) & 0xFFFFu);
    r2 = (r3) & (0xffu);
    s[8] = r0;
    r3 = 0x407fc0u;
    s[21] = _cfg_u32(static_cast<float>(s[4]));
    s[22] = _cfg_u32(static_cast<float>(s[6]));
    r1 = (r12) & (0xffu);
    r2 = (r3) + ((r2 << 4u));
    s[9] = _cfg_u32(static_cast<float>(s[8]));
    r12 = (r0) & (0xffu);
    r1 = (r3) + ((r1 << 4u));
    s[5] = _cfg_rd32(r2);
    s[7] = _cfg_rd32((r2 + 0x4u));
    r0 = (r3) + ((r12 << 4u));
    s[8] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[22]));
    r2 = (r2) + (0x8u);
    s[2] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[9]));
    s[3] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_rd32(r0);
    s[6] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[11])));
    { u32 _b = r0;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    r0 = _cfg_rd32((sp + 0xc0u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[14])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[15])));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    _cfg_wr32(sp, s[13]);
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    s[4] = s[0];
    s[9] = s[8];
    _cfg_wr32((sp + 0x10u), s[12]);
    _cfg_wr32((sp + 0x24u), s[11]);
    _cfg_wr32((sp + 0x28u), s[10]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x4u), s[4]);
    _cfg_wr32((sp + 0x18u), s[3]);
    _cfg_wr32((sp + 0x8u), s[9]);
    _cfg_wr32((sp + 0x14u), s[1]);
    _cfg_wr32((sp + 0x20u), s[5]);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xcu));
    r12 = 0x0u;
    r3 = 0x0u;
    s[0] = r0;
    r0 = 0x47800000u;
    _cfg_wr32((sp + 0xccu), r12);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = s[23];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[8] = s[0];
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00279dd4; }
L_00279dc4:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279dc4; }
L_00279dd4:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00279df0; }
L_00279de0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00279de0; }
L_00279df0:;
    s[2] = static_cast<u32>(_cfg_f32(s[8]));
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    s[4] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = s[2];
    r0 = s[3];
    r1 = s[4];
    r3 = ((r2) & 0xFFFFu);
    s[6] = r3;
    r12 = ((r0) & 0xFFFFu);
    s[4] = r12;
    r0 = ((r1) & 0xFFFFu);
    s[11] = r0;
    r2 = (r3) & (0xffu);
    s[9] = _cfg_u32(static_cast<float>(s[6]));
    r3 = 0x407fc0u;
    s[10] = _cfg_u32(static_cast<float>(s[4]));
    r0 = (r0) & (0xffu);
    s[11] = _cfg_u32(static_cast<float>(s[11]));
    r1 = (r12) & (0xffu);
    r2 = (r3) + ((r2 << 4u));
    r0 = (r3) + ((r0 << 4u));
    r1 = (r3) + ((r1 << 4u));
    s[5] = _cfg_rd32(r2);
    s[8] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[9]));
    s[15] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[10]));
    s[4] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[11]));
    s[6] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    s[2] = _cfg_rd32(r1);
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[7] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[15])));
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[12] = _cfg_rd32((r2 + 0xcu));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[13])));
    s[21] = _cfg_rd32((r1 + 0xcu));
    r12 = _cfg_rd32((sp + 0xccu));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[21])));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    r0 = 0x0u;
    s[13] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[12] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    s[4] = s[0];
    s[9] = s[8];
    _cfg_wr32(sp, s[12]);
    _cfg_wr32((sp + 0x10u), s[11]);
    _cfg_wr32((sp + 0x24u), s[13]);
    _cfg_wr32((sp + 0x28u), s[10]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x4u), s[4]);
    _cfg_wr32((sp + 0x18u), s[3]);
    _cfg_wr32((sp + 0x8u), s[9]);
    _cfg_wr32((sp + 0x14u), s[1]);
    _cfg_wr32((sp + 0x20u), s[5]);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[2] = _cfg_rd32((sp + 0x40u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[4] = _cfg_rd32((sp + 0x54u));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[5] = _cfg_rd32((sp + 0x58u));
    s[15] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[12] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[7] = _cfg_rd32((sp + 0x48u));
    s[13] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[8] = _cfg_rd32((sp + 0x4cu));
    s[14] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[16] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[8] = r0;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[8] = _cfg_rd32((sp + 0x50u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[14]));
    _cfg_wr32((sp + 0x50u), s[8]);
    s[10] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[11] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[15]) * _cfg_f32(s[10])));
    s[10] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[16]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[12]) * _cfg_f32(s[14])));
    s[12] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[11]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[9]) * _cfg_f32(s[9])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[10]) * _cfg_f32(s[10])));
    s[15] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    s[12] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[15]));
    s[13] = _cfg_u32(_cfg_f32(s[9]) / _cfg_f32(s[15]));
    s[9] = r0;
    s[14] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[15]));
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[9] = _cfg_rd32((sp + 0x30u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((sp + 0x30u), s[9]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[10] = r0;
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[10] = _cfg_rd32((sp + 0x34u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[11] = r0;
    r0 = (r4) + (0x1200u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r5 = r2;
    r0 = 0xdu;
    s[15] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[11] = _cfg_rd32((sp + 0x38u));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[15]));
    _cfg_wr32((sp + 0x38u), s[11]);
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd32((r0 + 0x208u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x208u), r1);
    r1 = _cfg_rd8s((r8 + 0xe3u));
    r0 = 0x3u;
    _cfg_wr8((r1 + r11), r0);
    r1 = _cfg_rd8s((r8 + 0xe3u));
    r0 = _cfg_rd32((sp + 0xd8u));
    _cfg_wr8((r1 + r0), r4);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0xd00u);
    _cfg_wr16((r0 + 0xf4u), r10);
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0xe00u);
    _cfg_wr16((r0 + 0x4u), r5);
    r0 = _cfg_rd8((r8 + 0xe3u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0xde3u), r0);
L_0027a180:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_00323768(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002799f8; }
    goto L_0027af1c;
L_0027a198:;
    r0 = _cfg_rd8s((r0 + 0xecu));
    r0 = __h18_call_0030f684(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027a1c0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027af0c; }
L_0027a1c0:;
    r0 = _cfg_rd16s((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027a1dc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027af0c; }
L_0027a1dc:;
    s[0] = s[19];
    s[17] = s[20];
    r12 = 0x0u;
    r11 = r12;
    _cfg_wr32((sp + 0x3cu), s[0]);
    _cfg_wr32((sp + 0x40u), s[21]);
    _cfg_wr32((sp + 0x44u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x54u), s[1]);
    _cfg_wr32((sp + 0x58u), s[21]);
    _cfg_wr32((sp + 0x5cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x48u), s[1]);
    _cfg_wr32((sp + 0x4cu), s[21]);
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x50u), s[1]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[21]);
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x38u), s[1]);
    r0 = _cfg_rd8s((r4 + 0xeu));
    s[1] = r0;
    r0 = 0x47800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = s[0];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r10 = 0x1u; }
    if (C) { r10 = 0x0u; }
    s[1] = s[16];
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a2a0; }
L_0027a290:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[18]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a290; }
L_0027a2a0:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a2bc; }
L_0027a2ac:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a2ac; }
L_0027a2bc:;
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a2dc; }
L_0027a2cc:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a2cc; }
L_0027a2dc:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r0) & 0xFFFFu);
    s[4] = r1;
    r1 = (r1) & (0xffu);
    r0 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[5] = r0;
    r3 = (r0) & (0xffu);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r0 = 0x407fc0u;
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r2 = (r0) + ((r2 << 4u));
    r1 = (r0) + ((r1 << 4u));
    s[8] = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + ((r3 << 4u));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[2] = _cfg_rd32(r2);
    s[0] = _cfg_rd32(r1);
    s[12] = _cfg_rd32((r1 + 0x8u));
    s[7] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[7]));
    s[9] = _cfg_rd32(r0);
    s[10] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[12])));
    s[3] = _cfg_rd32((r2 + 0x4u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[11])));
    s[13] = _cfg_rd32((r0 + 0xcu));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[14] = _cfg_rd32((r1 + 0xcu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[13])));
    r0 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[9]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[12] = s[6];
    s[10] = s[8];
    _cfg_wr32((sp + 0x10u), s[4]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x8u), s[10]);
    _cfg_wr32((sp + 0x14u), s[7]);
    _cfg_wr32((sp + 0x20u), s[13]);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r11 = (sp) + (0x60u);
    r10 = sp;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xcu));
    lr = 0x0u;
    r10 = 0x0u;
    s[0] = r0;
    r0 = 0x47800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[16];
    s[2] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r11 = 0x1u; }
    if (C) { r11 = 0x0u; }
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a4dc; }
L_0027a4cc:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a4cc; }
L_0027a4dc:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a4f8; }
L_0027a4e8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a4e8; }
L_0027a4f8:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r0) & 0xFFFFu);
    s[4] = r1;
    r12 = (r1) & (0xffu);
    r1 = 0x407fc0u;
    r0 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[5] = r0;
    r2 = (r1) + ((r2 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r3 = (r0) & (0xffu);
    r0 = (r1) + ((r12 << 4u));
    r1 = (r1) + ((r3 << 4u));
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[10] = _cfg_rd32(r1);
    s[4] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[2] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[7] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[7]));
    s[0] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r2;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    { u32 _b = r1;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[9])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[12])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[7]) * _cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[14])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { s[10] = _cfg_u32((-_cfg_f32(s[10]))); }
    s[8] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32((-_cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[10]));
    goto L_0027a5d8;
L_0027a5d8:;
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[10]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[9] = s[7];
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    r0 = 0x0u;
    r3 = (sp) + (0x3cu);
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[11] = s[6];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    _cfg_wr32(sp, s[4]);
    _cfg_wr32((sp + 0x10u), s[10]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[11] = _cfg_u32((-_cfg_f32(s[11])) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    r11 = (sp) + (0x60u);
    r10 = sp;
    _cfg_wr32((sp + 0x4u), s[11]);
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x8u), s[9]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[12]);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x40u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[2] = _cfg_rd32((sp + 0x44u));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[3] = _cfg_rd32((sp + 0x54u));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[5] = _cfg_rd32((sp + 0x58u));
    s[12] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[5] = _cfg_rd32((sp + 0x5cu));
    s[13] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[6] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[6] = _cfg_rd32((sp + 0x48u));
    s[11] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[8] = _cfg_rd32((sp + 0x4cu));
    s[9] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[10] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[9]));
    s[7] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[16] = _cfg_rd32((sp + 0x50u));
    s[14] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[8] = r0;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[15] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[14]));
    s[8] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[8]));
    s[15] = _cfg_u32(_cfg_f32(s[15]) - (_cfg_f32(s[13]) * _cfg_f32(s[9])));
    _cfg_wr32((sp + 0x50u), s[8]);
    s[17] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[9] = r0;
    s[16] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[17]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[12]) * _cfg_f32(s[17])));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[12] = _cfg_rd32((sp + 0x30u));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[11]) * _cfg_f32(s[14])));
    s[9] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[9]));
    s[13] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x30u), s[9]);
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[10]) * _cfg_f32(s[10])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[15]) * _cfg_f32(s[15])));
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[17] = _cfg_rd32((sp + 0x34u));
    r2 = 0xe04u;
    s[11] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[13])));
    s[13] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[11]));
    s[10] = r0;
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[14] = _cfg_u32(_cfg_f32(s[15]) / _cfg_f32(s[11]));
    s[10] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[10]));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[15] = r0;
    s[12] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[11]));
    s[11] = _cfg_rd32((sp + 0x38u));
    r0 = (r6) + ((r5 << 1u));
    s[15] = _cfg_u32(static_cast<float>(static_cast<s32>(s[15])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[15]));
    _cfg_wr32((sp + 0x38u), s[11]);
    r2 = _cfg_rd16s((r0 + r2));
    r1 = _cfg_rd8s((r4 + 0xfu));
    r0 = 0xbu;
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd32((r0 + 0x200u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x200u), r1);
    goto L_0027af0c;
L_0027a850:;
    r10 = _cfg_rd8s((r0 + 0xecu));
    r0 = r10;
    r0 = __h18_call_00291e48(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027a87c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027af0c; }
L_0027a87c:;
    r0 = _cfg_rd16s((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027a898; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027af0c; }
L_0027a898:;
    s[0] = s[19];
    lr = 0x0u;
    r11 = lr;
    _cfg_wr32((sp + 0x3cu), s[0]);
    _cfg_wr32((sp + 0x40u), s[21]);
    _cfg_wr32((sp + 0x44u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x54u), s[1]);
    _cfg_wr32((sp + 0x58u), s[21]);
    _cfg_wr32((sp + 0x5cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x48u), s[1]);
    _cfg_wr32((sp + 0x4cu), s[21]);
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x50u), s[1]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[21]);
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (0x0u) - (r0);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x38u), s[1]);
    r0 = _cfg_rd8s((r4 + 0xeu));
    s[1] = r0;
    r0 = 0x47800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = s[0];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    s[1] = s[16];
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a958; }
L_0027a948:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[18]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a948; }
L_0027a958:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a974; }
L_0027a964:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a964; }
L_0027a974:;
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027a994; }
L_0027a984:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027a984; }
L_0027a994:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r0) & 0xFFFFu);
    s[4] = r1;
    r1 = (r1) & (0xffu);
    r0 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[5] = r0;
    r3 = (r0) & (0xffu);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r0 = 0x407fc0u;
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r2 = (r0) + ((r2 << 4u));
    r1 = (r0) + ((r1 << 4u));
    s[9] = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + ((r3 << 4u));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[2] = _cfg_rd32(r2);
    s[0] = _cfg_rd32(r1);
    s[11] = _cfg_rd32((r1 + 0x8u));
    s[8] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(r0);
    s[10] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[12] = _cfg_rd32((r2 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[9])));
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[5]) * _cfg_f32(s[12])));
    s[13] = _cfg_rd32((r0 + 0xcu));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[14] = _cfg_rd32((r1 + 0xcu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[8]) * _cfg_f32(s[13])));
    r0 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[8] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[9] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[12] = s[6];
    s[10] = s[9];
    _cfg_wr32((sp + 0x10u), s[3]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x8u), s[10]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[13]);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    r11 = sp;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xcu));
    r11 = 0x0u;
    s[0] = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xc0u), r0);
    r0 = 0x47800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[16];
    s[2] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027aba0; }
L_0027ab90:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_0027ab90; }
L_0027aba0:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027abbc; }
L_0027abac:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_0027abac; }
L_0027abbc:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r0) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r1) & 0xFFFFu);
    s[4] = r1;
    r12 = (r1) & (0xffu);
    r1 = 0x407fc0u;
    r3 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r3) & 0xFFFFu);
    s[5] = r0;
    r2 = (r1) + ((r2 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r3 = (r0) & (0xffu);
    r0 = (r1) + ((r12 << 4u));
    r1 = (r1) + ((r3 << 4u));
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[2] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[7]));
    s[0] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[9])));
    r0 = _cfg_rd32((sp + 0xc0u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[5]) * _cfg_f32(s[10])));
    { u32 _b = r1;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[11])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[13])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[8]) * _cfg_f32(s[14])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[8] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32((-_cfg_f32(s[0])));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[9] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32(sp, s[11]);
    s[4] = s[6];
    s[10] = s[9];
    _cfg_wr32((sp + 0x10u), s[3]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[1]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x4u), s[4]);
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x8u), s[10]);
    _cfg_wr32((sp + 0x14u), s[8]);
    _cfg_wr32((sp + 0x20u), s[12]);
    r3 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    r11 = sp;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x60u);
    r1 = r11;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[2] = _cfg_rd32((sp + 0x40u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x44u), s[2]);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[3] = _cfg_rd32((sp + 0x54u));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x54u), s[3]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[4] = _cfg_rd32((sp + 0x58u));
    s[17] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x58u), s[4]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[14] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x5cu), s[5]);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[6] = _cfg_rd32((sp + 0x48u));
    s[16] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[7] = r0;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x48u), s[6]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[7] = _cfg_rd32((sp + 0x4cu));
    s[11] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[8] = r0;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[15] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[11]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[8]));
    _cfg_wr32((sp + 0x4cu), s[7]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[9] = _cfg_rd32((sp + 0x50u));
    s[8] = r0;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[8] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[8]));
    _cfg_wr32((sp + 0x50u), s[8]);
    r0 = _cfg_rd16s((r4 + 0x2u));
    s[12] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    s[10] = _cfg_rd32((sp + 0x30u));
    s[9] = r0;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[13] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[12]));
    s[9] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[9]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x30u), s[9]);
    r0 = _cfg_rd16s((r4 + 0x4u));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[16]) * _cfg_f32(s[10])));
    s[22] = _cfg_rd32((sp + 0x34u));
    s[16] = r0;
    s[23] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[16] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[23]));
    s[15] = _cfg_u32(_cfg_f32(s[15]) - (_cfg_f32(s[17]) * _cfg_f32(s[12])));
    s[12] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[13]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[14]) * _cfg_f32(s[11])));
    r2 = 0xe04u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r10)));
    _cfg_wr32((sp + 0x34u), s[10]);
    r0 = _cfg_rd16s((r4 + 0x6u));
    s[14] = _cfg_rd32((sp + 0x38u));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[15]) * _cfg_f32(s[15])));
    s[11] = r0;
    r0 = (r6) + ((r5 << 1u));
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[11] = _cfg_u32(_cfg_f32(s[14]) + _cfg_f32(s[11]));
    s[17] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    _cfg_wr32((sp + 0x38u), s[11]);
    r2 = _cfg_rd16s((r0 + r2));
    r0 = 0xdu;
    s[12] = _cfg_u32(_cfg_f32(s[13]) / _cfg_f32(s[17]));
    s[13] = _cfg_u32(_cfg_f32(s[15]) / _cfg_f32(s[17]));
    s[14] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[17]));
    r0 = __h18_call_00291ec4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd32((r0 + 0x208u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x208u), r1);
L_0027af0c:;
    r0 = _cfg_rd8s((r8 + 0xe3u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027918c; }
L_0027af1c:;
    r2 = _cfg_rd32((sp + 0xc8u));
    r1 = r9;
    r0 = r7;
    r0 = __h18_call_0021dac4(r0, r1, r2, r3);
    sp = (sp) + (0xdcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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


// The ledger label/signature is misleading: this entry ignores r0-r2 and
// updates the map-interface talk-target list. The 128 records at work+0x1d0
// have the 0x194-byte stride also documented by ui::TalkWork. The code below
// is a semantic draft for the globally evidenced prefix of the routine; the
// 20-state per-record handler and later UI/render side effects remain open.
[[maybe_unused]] static void FlowScript_ProcessFlagBank_Draft() {
    auto* const work = reinterpret_cast<smt4::ui::TalkWork*>(
        smt4::engine::g_MapIfWork);
    auto* const event_state = smt4::engine::g_MapRuntimeState;
    auto* const scene = smt4::engine::g_MapSceneView;
    auto* const camera = g_ScriptCameraWork;

    // 0x001e5d9c..0x001e5dfc: a busy byte at event-state +0x18 starts the
    // map-interface transition timer at work+0xcce4; otherwise it counts down
    // and clears/sets the transition-active byte at work+0xcce0.
    if (event_state[0x18] != 0) {
        smt4::engine::g_MapIfWork->field_cce0 = 1;
        smt4::engine::g_MapIfWork->field_cce4 = 2;
    } else if (smt4::engine::g_MapIfWork->field_cce4 <= 0) {
        smt4::engine::g_MapIfWork->field_cce4 = 0;
        smt4::engine::g_MapIfWork->field_cce0 = 0;
    } else {
        --smt4::engine::g_MapIfWork->field_cce4;
        smt4::engine::g_MapIfWork->field_cce0 = 1;
    }

    const auto distance3 = [](const f32* a, const f32* b) -> f32 {
        const f32 dx = b[0] - a[0];
        const f32 dy = b[1] - a[1];
        const f32 dz = b[2] - a[2];
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    };

    // The first distance gate uses ScriptCameraWork's blended eye/target
    // vectors (+0x4c/+0x58). If their separation is at least 1.0, the routine
    // refreshes each active target's distance to the live scene position.
    if (distance3(camera->blend_eye, camera->blend_target) >= 1.0f) {
        const f32* const scene_position = &scene->field_01c;
        for (u32 i = 0; i < 0x80; ++i) {
            auto& entry = work->entries[i];
            if (entry.active_000 == 0) {
                continue;
            }
            auto* const bytes = reinterpret_cast<u8*>(&entry);
            auto* const target_position =
                reinterpret_cast<f32*>(bytes + 0x5c);
            *reinterpret_cast<f32*>(bytes + 0x48) =
                distance3(scene_position, target_position);
            bytes[0x4c] = 0;              // clear the per-frame winner marker
        }

        // Group active entries by positive key at +0x1c. The binary marks the
        // whole group visited and retains the member with the greatest +0x48
        // distance; its byte at +0x4c becomes the selected representative.
        u8 visited[0x80] = {};
        for (u32 i = 0; i < 0x80; ++i) {
            auto* const first = reinterpret_cast<u8*>(&work->entries[i]);
            if (first[0] == 0 || visited[i] != 0) {
                continue;
            }
            const s32 key = *reinterpret_cast<s32*>(first + 0x1c);
            if (key <= 0) {
                continue;
            }

            u32 winner = i;
            visited[i] = 1;
            for (u32 j = i + 1; j < 0x80; ++j) {
                auto* const candidate =
                    reinterpret_cast<u8*>(&work->entries[j]);
                if (candidate[0] == 0 ||
                    *reinterpret_cast<s32*>(candidate + 0x1c) != key) {
                    continue;
                }
                visited[j] = 1;
                const f32 candidate_distance =
                    *reinterpret_cast<f32*>(candidate + 0x48);
                auto* const incumbent =
                    reinterpret_cast<u8*>(&work->entries[winner]);
                if (candidate_distance >
                    *reinterpret_cast<f32*>(incumbent + 0x48)) {
                    winner = j;
                }
            }
            reinterpret_cast<u8*>(&work->entries[winner])[0x4c] = 1;
        }
    }

    // 0x001e61a0..0x001e61d4 dispatches each active record's +4 state through
    // a 20-entry table (states 0..0x13); every arm has additional camera,
    // event, UI, and timer effects. The remaining per-record states and
    // output synchronization are intentionally not approximated here.
}

// DECOMP_FUNC(0x001e5d84, 9740)
// Exact ARMv6K body; table data, interleaved pools, and the final constants
// through 0x001e838c are inside this verified 9,740-byte function extent.
extern "C" u32 __h18_lift_001e5d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_ProcessFlagBank");
extern "C" u32 __h18_lift_001e5d84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    r9 = 0x0u;
    r0 = 0x49f91cu;
    r2 = 0x447a78u;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0xb8u);
    r1 = _cfg_rd8((r0 + 0x18u));
    _cfg_wr32((sp + 0x9cu), r9);
    _cfg_wr32((sp + 0xa0u), r9);
    r6 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x98u), r9);
    r1 = (r6) + (0xc000u);
    r0 = (r6) + (0xcc00u);
    r1 = (r1) + (0xce0u);
    r0 = (r0) + (0xe4u);
    if (Z) { goto L_001e5ddc; }
    r3 = 0x1u;
    r12 = 0x2u;
    _cfg_wr8(r1, r3);
    _cfg_wr32(r0, r12);
    goto L_001e5e00;
L_001e5ddc:;
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32(r0, r9); }
    if (Z || (N != V)) { _cfg_wr8(r1, r9); }
    if (Z || (N != V)) { goto L_001e5e00; }
    r3 = (r3) - (0x1u);
    r12 = 0x1u;
    _cfg_wr32(r0, r3);
    _cfg_wr8(r1, r12);
L_001e5e00:;
    r0 = 0x4474f4u;
    r7 = r6;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x58u);
    r0 = (r0) + (0x4cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    r10 = 0x447e88u;
    s[20] = 0x3f800000u;
    s[23] = 0x42480000u;
    s[21] = 0x0u;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { goto L_001e617c; }
    r11 = 0x447a78u;
    r4 = 0x0u;
    r8 = _cfg_rd32(r11);
L_001e5e48:;
    r0 = 0x65u;
    r0 = (r4) * (r0);
    r5 = (r8) + ((r0 << 2u));
    { u32 _a = (r5 + 0x1d0u); u32 _wb = (r5 + 0x1d0u); r0 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e5e7c; }
    r0 = (r5) + (0x5cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x48u), s[0]);
L_001e5e7c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e5e48; }
    r1 = _cfg_rd32(r11);
    r0 = 0x0u;
    lr = (sp) + (0x10u);
L_001e5e94:;
    r2 = 0x65u;
    r2 = (r0) * (r2);
    r2 = (r1) + ((r2 << 2u));
    { u32 _a = (r2 + 0x1d0u); u32 _wb = (r2 + 0x1d0u); r3 = _cfg_rd8(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r2 + 0x4cu), r9); }
    if (!Z) { _cfg_wr8((lr + r0), r9); }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e5e94; }
    r2 = 0x0u;
    r4 = 0x1u;
L_001e5ec4:;
    r0 = 0x65u;
    r0 = (r2) * (r0);
    r5 = (r1) + ((r0 << 2u));
    { u32 _a = (r5 + 0x1d0u); u32 _wb = (r5 + 0x1d0u); r0 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r5 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001e5f54; }
    r0 = _cfg_rd8((lr + r2));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e5f54; }
    r0 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    _cfg_wr8((lr + r2), r4);
    if (N == V) { goto L_001e5f50; }
L_001e5f00:;
    r12 = 0x65u;
    r12 = (r0) * (r12);
    r12 = (r1) + ((r12 << 2u));
    { u32 _a = (r12 + 0x1d0u); u32 _wb = (r12 + 0x1d0u); r8 = _cfg_rd8(_a); r12 = _wb; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001e5f44; }
    r8 = _cfg_rd32((r5 + 0x1cu));
    r11 = _cfg_rd32((r12 + 0x1cu));
    (void)_cfg_sub_f(r8, r11, N, Z, C, V);
    if (!Z) { goto L_001e5f44; }
    _cfg_wr8((lr + r0), r4);
    s[0] = _cfg_rd32((r5 + 0x48u));
    s[1] = _cfg_rd32((r12 + 0x48u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r5 = r12; }
L_001e5f44:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e5f00; }
L_001e5f50:;
    _cfg_wr8((r5 + 0x4cu), r4);
L_001e5f54:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e5ec4; }
    r8 = 0x4474f4u;
    r0 = _cfg_rd32(r8);
    r1 = (r0) + (0x5cu);
    s[1] = _cfg_rd32((r0 + 0x58u));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r2 = (r0) + (0x50u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r0 = (r0) + (0x4cu);
    { u32 _b = r2;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[4]));
    s[18] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[17] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    s[24] = s[0];
    r11 = r8;
    r8 = 0xc2200000u;
    s[22] = 0x461c4000u;
    r5 = 0x0u;
L_001e5fcc:;
    r0 = 0x65u;
    r0 = (r5) * (r0);
    r4 = (r7) + ((r0 << 2u));
    { u32 _a = (r4 + 0x1d0u); u32 _wb = (r4 + 0x1d0u); r0 = _cfg_rd8(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e6170; }
    r0 = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (N == V) { s[0] = s[22]; }
    if (N != V) { s[0] = _cfg_rd32((r4 + 0x3cu)); }
    r0 = _cfg_rd32((r4 + 0x44u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001e6020; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x44u), r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e616c; }
    goto L_001e602c;
L_001e6020:;
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x44u), r0); }
L_001e602c:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e6044; }
    r1 = _cfg_rd8((r4 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e616c; }
L_001e6044:;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001e60a8; }
    r2 = _cfg_rd32(r10);
    r3 = (sp) + (0x2cu);
    r0 = _cfg_rd32((r2 + 0x1cu));
    r1 = _cfg_rd32((r2 + 0x20u));
    r2 = _cfg_rd32((r2 + 0x24u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x5cu);
    r3 = (sp) + (0x38u);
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
    r2 = 0x0u;
    s[0] = _cfg_rd32((sp + 0x30u));
    r0 = (sp) + (0x2cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x30u), s[0]);
    s[0] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e616c; }
L_001e60a8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { _cfg_wr8((r4 + 0x42u), r0); }
    if (N == V) { goto L_001e6170; }
    r0 = (r4) + (0x5cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    s[5] = s[0];
    s[0] = _cfg_rd32((r4 + 0x5cu));
    r1 = (r1) + (0x4cu);
    s[3] = _cfg_rd32((r4 + 0x64u));
    s[4] = _cfg_rd32((r4 + 0x60u));
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[19] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[4]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    s[0] = s[24];
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    s[1] = s[5];
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (C) { goto L_001e615c; }
    r1 = 0x42200000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { _cfg_wr8((r4 + 0x42u), r0); }
    if (N != V) { goto L_001e6160; }
L_001e615c:;
    _cfg_wr8((r4 + 0x42u), r9);
L_001e6160:;
    _cfg_vcmp_f(s[19], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e6170; }
L_001e616c:;
    _cfg_wr8((r4 + 0x42u), r9);
L_001e6170:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e5fcc; }
L_001e617c:;
    r5 = 0x0u;
    r7 = 0x1u;
L_001e6184:;
    r0 = 0x65u;
    r0 = (r5) * (r0);
    r4 = (r6) + ((r0 << 2u));
    { u32 _a = (r4 + 0x1d0u); u32 _wb = (r4 + 0x1d0u); r0 = _cfg_rd8(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8090; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    goto L_001e61d0;
L_001e61d0:;
    if (!C) { switch (r0) { case 0u: goto L_001e6224; case 1u: goto L_001e624c; case 2u: goto L_001e62b0; case 3u: goto L_001e62fc; case 4u: goto L_001e64c4; case 5u: goto L_001e6658; case 6u: goto L_001e6824; case 7u: goto L_001e6a88; case 8u: goto L_001e6e40; case 9u: goto L_001e72b4; case 10u: goto L_001e755c; case 11u: goto L_001e76e4; case 12u: goto L_001e796c; case 13u: goto L_001e7af0; case 14u: goto L_001e7d4c; case 15u: goto L_001e7ea0; case 16u: goto L_001e7f98; case 17u: goto L_001e70a0; case 18u: goto L_001e808c; default: break; } }
    goto L_001e8090;
L_001e6224:;
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr16((r4 + 0xcu), r9);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e6244; }
    r0 = __h18_call_0025b6b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e681c; }
L_001e6244:;
    r0 = 0x2u;
    goto L_001e67b4;
L_001e624c:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = __h18_call_0025b6b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { goto L_001e6268; }
L_001e6260:;
    _cfg_wr16((r4 + 0xcu), r9);
    goto L_001e67b4;
L_001e6268:;
    r0 = 0x49f91cu;
    _cfg_wr16((r4 + 0xcu), r9);
    _cfg_wr32((r4 + 0x30u), s[21]);
    r0 = _cfg_rd8((r0 + 0x229u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8090; }
    r0 = (r4) + (0x50u);
    s[6] = _cfg_rd32((r4 + 0x34u));
    s[7] = 0x43480000u;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5u; }
    if (Z) { goto L_001e8090; }
    goto L_001e67b4;
L_001e62b0:;
    r0 = 0x49f91cu;
    _cfg_wr16((r4 + 0xcu), r9);
    _cfg_wr32((r4 + 0x30u), s[21]);
    r0 = _cfg_rd8((r0 + 0x229u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8090; }
    r0 = (r4) + (0x50u);
    s[6] = _cfg_rd32((r4 + 0x3cu));
    s[7] = 0x43480000u;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e8090; }
L_001e62f4:;
    r0 = 0x6u;
    goto L_001e67b4;
L_001e62fc:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0xa0u), r0);
    _cfg_wr16((r4 + 0xcu), r7);
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e6324; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e6324:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[3] = _cfg_rd32((r4 + 0x64u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[4] = _cfg_rd32((r4 + 0x70u));
    r0 = (r4) + (0x68u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = s[21];
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x41a00000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = 0x42a00000u;
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd16((r4 + 0x28u));
    r8 = 0x49fb1cu;
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x28u), r0);
    r0 = _cfg_rd8((r8 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e681c; }
    r0 = (r4) + (0x50u);
    s[16] = 0x43480000u;
    s[6] = _cfg_rd32((r4 + 0x38u));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[7] = s[16];
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e644c; }
L_001e63fc:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001e648c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001e648c; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_001e648c; }
    r1 = _cfg_rd16s((r4 + 0x28u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x98u), r0);
    (void)_cfg_sub_f(r1, 0x1eu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e8090; }
    r0 = 0xcce0u;
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e64b4; }
    goto L_001e64a4;
L_001e644c:;
    r0 = _cfg_rd8((r8 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e681c; }
    r0 = (r4) + (0x50u);
    s[7] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    s[6] = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5u; }
    if (!Z) { _cfg_wr32((r4 + 0x4u), r0); }
    if (Z) { goto L_001e681c; }
    goto L_001e63fc;
L_001e648c:;
    r1 = _cfg_rd16s((r4 + 0x28u));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x98u), r0);
    (void)_cfg_sub_f(r1, 0x1eu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e67a8; }
    goto L_001e8090;
L_001e64a4:;
    r1 = (r4) + (0x5cu);
    r0 = 0x10001feu;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_001e64b4:;
    r0 = 0x4u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr16((r4 + 0x2au), r9);
    goto L_001e8090;
L_001e64c4:;
    s[0] = s[21];
    r0 = 0x2u;
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = 0x1u;
    _cfg_wr32((sp + 0xa0u), r0);
    _cfg_wr32((r4 + 0x30u), s[0]);
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    r1 = (r4) + (0x5cu);
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x68u);
    s[4] = _cfg_rd32((r4 + 0x70u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    s[3] = 0x41200000u;
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = 0x3f2aaaabu;
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r8 = _cfg_rd16s((r4 + 0x2au));
    s[1] = _cfg_rd32((r4 + 0x7cu));
    s[4] = _cfg_rd32((r4 + 0x78u));
    (void)_cfg_sub_f(r8, 0x10u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x10u; }
    s[0] = r8;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[2] = s[21];
    s[0] = s[3];
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x9u, N, Z, C, V);
    if (N == V) { _cfg_wr32((r4 + 0x84u), r9); }
    if (N == V) { goto L_001e65c0; }
    s[0] = r8;
    s[2] = 0x4031c71cu;
    r0 = (~(0x7fu));
    _cfg_wr32((r4 + 0x84u), r0);
    r1 = 0x1u;
    r0 = r4;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[23];
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[1] = s[0];
    r0 = __h18_call_0030fb3c(r0, r1, r2, r3);
L_001e65c0:;
    (void)_cfg_sub_f(r8, 0x6u, N, Z, C, V);
    if (N != V) { _cfg_wr32((r4 + 0x88u), r9); }
    if (N != V) { goto L_001e6600; }
    s[0] = r8;
    s[1] = 0x40c00000u;
    s[2] = 0x4031c71cu;
    r0 = (~(0x7fu));
    _cfg_wr32((r4 + 0x88u), r0);
    r1 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = r4;
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = s[23];
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[1] = s[0];
    r0 = __h18_call_0030fb3c(r0, r1, r2, r3);
L_001e6600:;
    r1 = _cfg_rd16((r4 + 0x2au));
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x80u), r0);
    r1 = (r1) + (0x2u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr16((r4 + 0x2au), r0);
    if (!Z && (N == V)) { goto L_001e67a8; }
    goto L_001e8090;
L_001e6658:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = __h18_call_0025b6b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x6u; }
    if (!Z) { goto L_001e6260; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = 0x1u;
    r11 = 0x3u;
    _cfg_wr32((sp + 0x9cu), r0);
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    _cfg_wr16((r4 + 0xcu), r11);
    if (N == V) { _cfg_wr16((r4 + 0xcu), r9); }
    r0 = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e66a4; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e66a4:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[18] = _cfg_rd32((r4 + 0x5cu));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x60u));
    s[16] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x68u);
    s[17] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[1] = 0x3e800000u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = s[21];
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = 0x41c80000u;
    r0 = r4;
    s[1] = s[0];
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r8 = 0x49fb1cu;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd8((r8 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e681c; }
    r0 = (r4) + (0x50u);
    s[19] = 0x43480000u;
    s[6] = _cfg_rd32((r4 + 0x38u));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[7] = s[19];
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e67e4; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    r0 = 0xcce0u;
    r0 = _cfg_rd8((r0 + r6));
    if (N != V) { goto L_001e67bc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e67a8; }
    r0 = 0x10001fdu;
    s[1] = 0x3eaaaaabu;
    s[3] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[1]));
    s[1] = s[3];
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_001e67a8:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = __h18_call_00208b00(r0, r1, r2, r3);
    r0 = 0x6u;
L_001e67b4:;
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_001e8090;
L_001e67bc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e67d8; }
    s[2] = s[16];
    s[1] = s[17];
    s[0] = s[18];
    r0 = 0x10001fdu;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_001e67d8:;
    _cfg_wr32((r4 + 0x4u), r11);
    _cfg_wr16((r4 + 0x28u), r9);
    goto L_001e8090;
L_001e67e4:;
    r0 = _cfg_rd8((r8 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e681c; }
    r0 = (r4) + (0x50u);
    s[7] = s[19];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    s[6] = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e8090; }
L_001e681c:;
    _cfg_wr32((r4 + 0x4u), r7);
    goto L_001e8090;
L_001e6824:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = 0x4u;
    _cfg_wr16((r4 + 0xcu), r0);
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N == V) { r0 = 0x10u; }
    if (N == V) { _cfg_wr16((r4 + 0xcu), r0); }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8cu), s[21]); }
    if (Z) { goto L_001e68a4; }
L_001e684c:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N != V) { goto L_001e6940; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x420c0000u;
    r0 = _cfg_rd32((r4 + 0x8u));
    s[4] = 0x43480000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x5cu);
    s[1] = _cfg_rd32((r4 + 0x64u));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    if (Z) { goto L_001e68cc; }
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[3] = 0x42f00000u;
    r0 = (r4) + (0x6cu);
    _cfg_wr32((r4 + 0x78u), s[3]);
    _cfg_wr32((r4 + 0x7cu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_001e69b0;
L_001e68a4:;
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[2] = 0x3e800000u;
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0x8cu), s[1]);
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
    goto L_001e684c;
L_001e68cc:;
    r0 = (r4) + (0x68u);
    s[3] = _cfg_rd32((r4 + 0x70u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = 0x3e800000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[4] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = 0x42f00000u;
    _cfg_wr32((r4 + 0x6cu), s[1]);
    s[1] = _cfg_rd32((r4 + 0x70u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x78u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x78u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x7cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x7cu), s[1]);
    goto L_001e69b0;
L_001e6940:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[4] = _cfg_rd32((r4 + 0x6cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[2] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x68u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x70u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = 0x3e800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32(r0, s[2]);
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
L_001e69b0:;
    r0 = (r4) + (0x78u);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r9); }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e69f4; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e69f4:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    (void)_cfg_add_f(r1, 0x3u, N, Z, C, V);
    r0 = (r0) | (r2);
    if (!Z) { (void)_cfg_add_f(r1, 0x2u, N, Z, C, V); }
    _cfg_wr32((r4 + 0x80u), r0);
    if (Z) { goto L_001e8090; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_001e8090; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x229u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e6244; }
    r0 = (r4) + (0x50u);
    s[6] = _cfg_rd32((r4 + 0x3cu));
    s[7] = 0x43480000u;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0025b640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e6244; }
    goto L_001e8090;
L_001e6a88:;
    r0 = _cfg_rd32((sp + 0xe0u));
    r1 = 0x5u;
    _cfg_wr16((r4 + 0xcu), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e6aac; }
    r1 = 0xau;
    r0 = 0x10u;
    _cfg_wr16((r4 + 0x2cu), r1);
    _cfg_wr32((r4 + 0x44u), r0);
L_001e6aac:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (N != V) { goto L_001e6c3c; }
    r0 = 0x11u;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x420c0000u;
    s[4] = 0x43480000u;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    if (N == V) { s[3] = 0x43960000u; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    if (N == V) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3])); }
    if (N == V) { goto L_001e6b0c; }
    s[3] = r0;
    s[4] = 0x42960000u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
L_001e6b0c:;
    r0 = (r4) + (0x68u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x6cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x70u), s[0]);
    r0 = _cfg_rd32((sp + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e6b84; }
    s[1] = _cfg_rd32((r4 + 0x78u));
    s[2] = 0x43280000u;
    s[0] = _cfg_rd32((r4 + 0x7cu));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x78u), s[1]);
    _cfg_wr32((r4 + 0x7cu), s[0]);
    goto L_001e6bac;
L_001e6b84:;
    s[0] = _cfg_rd32((r4 + 0x78u));
    s[1] = 0x43280000u;
    s[2] = _cfg_rd32((r4 + 0x7cu));
    s[3] = 0x3e800000u;
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x78u), s[0]);
    _cfg_wr32((r4 + 0x7cu), s[2]);
L_001e6bac:;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001e6bd4; }
L_001e6bb8:;
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[2] = 0x3e800000u;
    _cfg_wr32((r4 + 0x180u), s[21]);
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0x8cu), s[1]);
    goto L_001e6d70;
L_001e6bd4:;
    r0 = (r0) - (0x4u);
    s[0] = r0;
    s[1] = 0xc2700000u;
    s[2] = 0x43520000u;
    s[3] = 0xc2280000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x43600000u;
    _cfg_wr32((r4 + 0x8cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    r0 = (r0) - (0x4u);
    s[0] = r0;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x43a80000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[1] = 0x3e2aaaabu;
    r0 = (r0) - (0x4u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x180u), s[0]);
    goto L_001e6d70;
L_001e6c3c:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[2] = _cfg_rd32((r4 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) + (0x3u);
    s[1] = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    s[3] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    if (!C) { switch (r0) { case 0u: goto L_001e6ca8; case 1u: goto L_001e6ca8; case 2u: goto L_001e6ca8; case 3u: goto L_001e6c84; case 4u: goto L_001e6c84; default: break; } }
    goto L_001e6ca8;
L_001e6c84:;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { s[2] = 0x425c0000u; }
    if (N == V) { s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2])); }
    if (N == V) { goto L_001e6ca8; }
    s[2] = r0;
    s[4] = 0x415c0000u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[4])));
L_001e6ca8:;
    s[4] = _cfg_rd32((r4 + 0x68u));
    s[5] = _cfg_rd32((r4 + 0x70u));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r0 = (r4) + (0x68u);
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x6cu), s[1]);
    s[1] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001e6bb8; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e6e28; }
    s[0] = r0;
    s[1] = 0xc0a00000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8cu), s[0]);
L_001e6d24:;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[2] = 0x420c0000u;
    s[1] = 0x42000000u;
    r0 = (r0) - (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r0;
    s[3] = 0xc0c00000u;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[1] = 0x3e2aaaabu;
    r0 = (r0) - (0x4u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x180u), s[0]);
L_001e6d70:;
    r0 = (r4) + (0x78u);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e6da8; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e6da8:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd16((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r1 = (r1) + (0x1u);
    r0 = (r0) | (r2);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x8u; }
    _cfg_wr16((r4 + 0x2cu), r1);
    if (Z || (N != V)) { goto L_001e8090; }
    goto L_001e67b4;
L_001e6e28:;
    s[0] = r0;
    s[1] = 0xc1200000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8cu), s[0]);
    goto L_001e6d24;
L_001e6e40:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = 0x6u;
    _cfg_wr16((r4 + 0xcu), r0);
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N == V) { r0 = 0x11u; }
    if (N == V) { _cfg_wr16((r4 + 0xcu), r0); }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e6e74; }
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e6e74:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N != V) { goto L_001e6f60; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x420c0000u;
    s[4] = 0x43fa0000u;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x68u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r4 + 0x70u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r0);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = 0xc3b40000u;
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x180u), s[20]);
    s[1] = 0x43280000u;
    s[3] = _cfg_rd32((r4 + 0x78u));
    r0 = r4;
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x78u), s[3]);
    s[3] = _cfg_rd32((r4 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x7cu), s[3]);
    s[1] = s[3];
    s[0] = _cfg_rd32((r4 + 0x78u));
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x43520000u;
    s[3] = 0xc2280000u;
    r0 = r4;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = 0x43a80000u;
    s[0] = 0x44a80000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e7048;
L_001e6f60:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[3] = _cfg_rd32((r4 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) + (0x3u);
    s[2] = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    if (!C) { switch (r0) { case 0u: goto L_001e6fb0; case 1u: goto L_001e6fb0; case 2u: goto L_001e6fb0; case 3u: goto L_001e6fa8; case 4u: goto L_001e6fa8; default: break; } }
    goto L_001e6fb0;
L_001e6fa8:;
    s[3] = 0x425c0000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
L_001e6fb0:;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[4] = _cfg_rd32((r4 + 0x6cu));
    s[3] = _cfg_rd32((r4 + 0x70u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r0 = (r4) + (0x68u);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x6cu), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0xc2700000u; }
    if (!Z) { s[0] = 0xc1f00000u; }
    r0 = (r4) + (0x78u);
    _cfg_wr32((r4 + 0x8cu), s[0]);
    s[2] = s[0];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x420c0000u;
    s[3] = 0xc0c00000u;
    r0 = r4;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    s[0] = 0x43400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
L_001e7048:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e706c; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e706c:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = 0x49f91cu;
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r0 = (r0) | (r2);
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd8((r1 + 0x22bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x11u; }
    if (Z) { goto L_001e8090; }
    goto L_001e67b4;
L_001e70a0:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = 0xfu;
    _cfg_wr16((r4 + 0xcu), r0);
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N == V) { r0 = 0x12u; }
    if (N == V) { _cfg_wr16((r4 + 0xcu), r0); }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e70d4; }
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e70d4:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    if (N != V) { goto L_001e71d4; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x420c0000u;
    s[3] = _cfg_rd32((r4 + 0x60u));
    s[4] = 0x43480000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[5] = _cfg_rd32((r4 + 0x6cu));
    s[2] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x68u);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[0] = _cfg_rd32((r4 + 0x68u));
    s[4] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = 0x3e800000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r0);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = 0x42f00000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8cu));
    r0 = r4;
    s[3] = s[0];
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x8cu), s[3]);
    _cfg_wr32((r4 + 0x180u), s[20]);
    s[0] = _cfg_rd32((r4 + 0x78u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x78u), s[0]);
    s[3] = _cfg_rd32((r4 + 0x7cu));
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x7cu), s[3]);
    s[1] = s[3];
    s[2] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_rd32((r4 + 0x78u));
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e7260;
L_001e71d4:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    r0 = (r4) + (0x68u);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x60u));
    s[0] = _cfg_rd32((r4 + 0x64u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x70u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[1] = 0x3e800000u;
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[4] = _cfg_rd32((r4 + 0x68u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    r0 = (r4) + (0x78u);
    s[0] = s[2];
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
L_001e7260:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7284; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e7284:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = 0x49f91cu;
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r0 = (r0) | (r2);
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd8((r1 + 0x22bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e62f4; }
    goto L_001e8090;
L_001e72b4:;
    r0 = 0x7u;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    if (N == V) { s[3] = 0x41c80000u; }
    if (N == V) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3])); }
    if (N == V) { goto L_001e7300; }
    s[3] = r0;
    s[4] = 0x40c80000u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
L_001e7300:;
    r0 = (r4) + (0x68u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x43b40000u;
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x68u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x6cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x43340000u;
    _cfg_wr32((r4 + 0x70u), s[0]);
    r1 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r4 + 0x74u), s[0]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7374; }
    s[2] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x74u), s[0]);
L_001e7374:;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    _cfg_wr32((r4 + 0x10u), r7);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001e7404; }
    s[2] = s[0];
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[16] = 0x3e800000u;
    _cfg_wr32((r4 + 0x180u), s[21]);
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = s[0];
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[0] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = 0x42b40000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    _cfg_wr32((r4 + 0x70u), s[2]);
    goto L_001e74ac;
L_001e7404:;
    r1 = _cfg_rd16s((r4 + 0x2cu));
    r0 = (r0) - (0x4u);
    s[6] = s[0];
    s[0] = r0;
    r1 = (r1) - (0x4u);
    s[2] = r1;
    s[3] = 0xc1200000u;
    s[4] = 0x3e2aaaabu;
    r1 = (sp) + (0x90u);
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x180u), s[1]);
    s[1] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[0] = 0x42b40000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x64u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = 0xc0c00000u;
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((sp + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[2] = 0x420c0000u;
    _cfg_wr32((r4 + 0x70u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x42000000u;
    r0 = (r0) - (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r0;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
L_001e74ac:;
    r0 = (r4) + (0x78u);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r9);
    if (Z || (N != V)) { goto L_001e74e8; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e74e8:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd16((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r1 = (r1) + (0x1u);
    r0 = (r0) | (r2);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xau; }
    _cfg_wr16((r4 + 0x2cu), r1);
    if (Z || (N != V)) { goto L_001e8090; }
    goto L_001e67b4;
L_001e755c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x8u;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e7580; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e7580:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[4] = 0x41c80000u;
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[5] = _cfg_rd32((r4 + 0x6cu));
    s[3] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x68u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r4 + 0x70u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x43340000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = 0xc2700000u;
    r0 = 0x43b40000u;
    _cfg_wr32((r4 + 0x8cu), s[0]);
    r1 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r4 + 0x74u), s[0]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7630; }
    s[2] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x74u), s[0]);
L_001e7630:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x3f360b61u;
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x5cu));
    s[1] = 0x42b40000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x78u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x68u), s[0]);
    s[0] = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((r4 + 0x10u), r7);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x70u), s[2]);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = 0x420c0000u;
    s[3] = 0xc0c00000u;
    r0 = r4;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = 0x42400000u;
    s[0] = 0x43400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r9);
    if (Z || (N != V)) { goto L_001e76cc; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e76cc:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (!C || Z) { goto L_001e7ae0; }
L_001e76dc:;
    r0 = 0xffu;
    goto L_001e7ae0;
L_001e76e4:;
    r0 = 0x9u;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    if (N == V) { s[3] = 0x420c0000u; }
    if (N == V) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3])); }
    if (N == V) { goto L_001e7730; }
    s[3] = r0;
    s[4] = 0x410c0000u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
L_001e7730:;
    s[4] = _cfg_rd32((r4 + 0x68u));
    s[3] = _cfg_rd32((r4 + 0x6cu));
    s[5] = _cfg_rd32((r4 + 0x70u));
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    r0 = (r4) + (0x68u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x68u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x6cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x43340000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    r1 = _cfg_rd32(r10);
    r0 = 0x43b40000u;
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r4 + 0x74u), s[0]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e77ac; }
    s[2] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x74u), s[0]);
L_001e77ac:;
    r0 = _cfg_rd16s((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001e7838; }
    s[2] = s[0];
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[16] = 0x3e800000u;
    _cfg_wr32((r4 + 0x180u), s[21]);
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = s[0];
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[0] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = 0x41f00000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[4] = r0;
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[3] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x70u), s[2]);
    goto L_001e78e0;
L_001e7838:;
    r1 = _cfg_rd16s((r4 + 0x2cu));
    r0 = (r0) - (0x4u);
    s[6] = s[0];
    s[0] = r0;
    r1 = (r1) - (0x4u);
    s[2] = r1;
    s[3] = 0xc112aaabu;
    s[4] = 0x3e2aaaabu;
    r1 = (sp) + (0x90u);
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x180u), s[1]);
    s[1] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[0] = 0x41f00000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x64u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = 0xc0c00000u;
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((sp + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[2] = 0x420c0000u;
    _cfg_wr32((r4 + 0x70u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x42000000u;
    r0 = (r0) - (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r0;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
L_001e78e0:;
    r0 = (r4) + (0x78u);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7918; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e7918:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd16((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r1 = (r1) + (0x1u);
    r0 = (r0) | (r2);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xcu; }
    _cfg_wr16((r4 + 0x2cu), r1);
    if (Z || (N != V)) { goto L_001e8090; }
    goto L_001e67b4;
L_001e796c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0xau;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e7990; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e7990:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[16] = 0x420c0000u;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_rd32((r4 + 0x64u));
    s[4] = _cfg_rd32((r4 + 0x70u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r0 = (r4) + (0x68u);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x43340000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = 0xc25c0000u;
    r0 = 0x43b40000u;
    _cfg_wr32((r4 + 0x8cu), s[0]);
    r1 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r4 + 0x74u), s[0]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7a40; }
    s[2] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x74u), s[0]);
L_001e7a40:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x3f360b61u;
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[0] = 0x41f00000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x64u));
    r0 = (r4) + (0x78u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((sp + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x70u), s[1]);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[3] = 0xc0c00000u;
    s[1] = 0x42400000u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[0] = 0x43400000u;
    r0 = r4;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7ad0; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e7ad0:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { goto L_001e76dc; }
L_001e7ae0:;
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x80u), r0);
    goto L_001e8090;
L_001e7af0:;
    r0 = 0xbu;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[3] = _cfg_rd32((r4 + 0x5cu));
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r4 + 0x60u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x64u));
    s[4] = _cfg_rd32((r4 + 0x6cu));
    r0 = (r4) + (0x68u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r4 + 0x70u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001e7bf4; }
    s[1] = _cfg_rd32((r4 + 0x74u));
    s[2] = 0x43340000u;
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[16] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = s[0];
    _cfg_wr32((r4 + 0x180u), s[21]);
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[0] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[4] = 0x43480000u;
    s[1] = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[0] = _cfg_rd32((r4 + 0x64u));
    s[3] = r0;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[1] = r0;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((sp + 0x90u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x70u), s[0]);
    goto L_001e7ca0;
L_001e7bf4:;
    r1 = _cfg_rd16s((r4 + 0x2cu));
    r2 = (r0) - (0x4u);
    s[0] = r2;
    r0 = (r1) - (0x4u);
    s[1] = r0;
    s[2] = 0xc13aaaabu;
    s[3] = 0x3e2aaaabu;
    s[5] = _cfg_rd32((r4 + 0x74u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = 0x43340000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = (sp) + (0x90u);
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x180u), s[1]);
    s[1] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[0] = 0x43480000u;
    s[3] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x64u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = 0xc0c00000u;
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((sp + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[2] = 0x420c0000u;
    _cfg_wr32((r4 + 0x70u), s[1]);
    r0 = _cfg_rd16s((r4 + 0x2cu));
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x42000000u;
    r0 = (r0) - (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r0;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
L_001e7ca0:;
    r0 = (r4) + (0x78u);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7cd8; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e7cd8:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd16((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r1 = (r1) + (0x1u);
    r0 = (r0) | (r2);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((r4 + 0x80u), r0);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xeu; }
    _cfg_wr16((r4 + 0x2cu), r1);
    if (Z || (N != V)) { goto L_001e8090; }
    goto L_001e67b4;
L_001e7d4c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0xcu;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e7d70; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e7d70:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    r1 = (r4) + (0x64u);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x60u));
    r0 = (r4) + (0x68u);
    s[3] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x6cu);
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r1 = (sp) + (0x90u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0xc28c0000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0x8cu), s[1]);
    s[0] = 0x43340000u;
    s[1] = _cfg_rd32((r4 + 0x74u));
    r0 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x3f360b61u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[0] = 0x43480000u;
    s[2] = _cfg_rd32((sp + 0x8u));
    r0 = (r4) + (0x78u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x64u));
    s[2] = _cfg_rd32((sp + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x70u), s[1]);
    s[2] = _cfg_rd32((r4 + 0x8cu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[1] = 0x420c0000u;
    s[3] = 0xc0c00000u;
    r0 = r4;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = 0x42400000u;
    s[0] = 0x43400000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r0 = (~(0xffu));
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e7e84; }
    r0 = _cfg_rd8((r4 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x40404000u; }
    if (!Z) { _cfg_wr32((r4 + 0x80u), r0); }
L_001e7e84:;
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r0 = (r0) | (r1);
    goto L_001e8084;
L_001e7ea0:;
    r0 = 0xdu;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[3] = _cfg_rd32((r4 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) + (0x3u);
    s[2] = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    if (!C) { switch (r0) { case 0u: goto L_001e7ef8; case 1u: goto L_001e7ef8; case 2u: goto L_001e7ef8; case 3u: goto L_001e7ef0; case 4u: goto L_001e7ef0; default: break; } }
    goto L_001e7ef8;
L_001e7ef0:;
    s[3] = 0x425c0000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
L_001e7ef8:;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[4] = _cfg_rd32((r4 + 0x6cu));
    s[3] = _cfg_rd32((r4 + 0x70u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r0 = (r4) + (0x68u);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = 0x3e800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = s[21];
    _cfg_wr32((r4 + 0x6cu), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = (r4) + (0x78u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x44u));
    r2 = _cfg_rd16((r4 + 0x2cu));
    r1 = (~(0xffu));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r2 = (r2) + (0x2u);
    r1 = (r1) | (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    _cfg_wr32((r4 + 0x80u), r1);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    _cfg_wr16((r4 + 0x2cu), r0);
    if (!Z && (N == V)) { r0 = 0x10u; }
    if (Z || (N != V)) { goto L_001e8090; }
    goto L_001e67b4;
L_001e7f98:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0xeu;
    _cfg_wr16((r4 + 0xcu), r0);
    s[0] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e7fbc; }
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x30u), s[0]);
L_001e7fbc:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = 0x40a00000u;
    s[3] = _cfg_rd32((r4 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) + (0x3u);
    s[0] = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    if (!C) { switch (r0) { case 0u: goto L_001e800c; case 1u: goto L_001e800c; case 2u: goto L_001e800c; case 3u: goto L_001e8004; case 4u: goto L_001e8004; default: break; } }
    goto L_001e800c;
L_001e8004:;
    s[3] = 0x425c0000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
L_001e800c:;
    r0 = (r4) + (0x68u);
    s[3] = _cfg_rd32((r4 + 0x70u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = 0x3e800000u;
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x68u), s[2]);
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = s[21];
    _cfg_wr32((r4 + 0x6cu), s[1]);
    s[1] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = (r4) + (0x78u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0025ab10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = (~(0xffu));
    r0 = (r0 << 4u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r0 = (r0) | (r1);
L_001e8084:;
    _cfg_wr32((r4 + 0x80u), r0);
    goto L_001e8090;
L_001e808c:;
    _cfg_wr16((r4 + 0xcu), r9);
L_001e8090:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e6184; }
    r0 = _cfg_rd32((sp + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e82b0; }
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e80d0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001e80f8; }
    goto L_001e8128;
L_001e80d0:;
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e8104; }
    r0 = _cfg_rd32((r6 + 0x34u));
    r0 = (r0) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x34u), r0);
    if (Z || (N != V)) { _cfg_wr32((r6 + 0x34u), r9); }
    if (Z || (N != V)) { _cfg_wr32((r6 + 0x30u), r9); }
    goto L_001e8128;
L_001e80f8:;
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e8110; }
L_001e8104:;
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x38u), r0);
    goto L_001e8128;
L_001e8110:;
    r0 = _cfg_rd32((r6 + 0x34u));
    r0 = (r0) + (0x10u);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    _cfg_wr32((r6 + 0x34u), r0);
    if (!Z && (N == V)) { r0 = 0xffu; }
    _cfg_wr32((r6 + 0x34u), r0);
L_001e8128:;
    r0 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8154; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    _cfg_wr32((r6 + 0x1cu), r0);
    if (Z || (N != V)) { goto L_001e8154; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x18u), r9);
    r0 = __h18_call_00295e48(r0, r1, r2, r3);
L_001e8154:;
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r10);
    if (Z) { _cfg_wr8((r0 + 0x180u), r9); }
    if (Z) { goto L_001e8178; }
    r1 = _cfg_rd8((r0 + 0x180u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 + 0x181u), r7); }
    _cfg_wr8((r0 + 0x180u), r7);
L_001e8178:;
    r0 = _cfg_rd32((sp + 0xa0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r10);
    if (Z) { _cfg_wr8((r0 + 0x182u), r9); }
    if (Z) { goto L_001e81a8; }
    r1 = _cfg_rd8((r0 + 0x182u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e81a4; }
    r1 = _cfg_rd32((sp + 0x98u));
    _cfg_wr8((r0 + 0x184u), r1);
    _cfg_wr8((r0 + 0x183u), r7);
L_001e81a4:;
    _cfg_wr8((r0 + 0x182u), r7);
L_001e81a8:;
    r2 = 0x404500u;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r2 = 0x447a78u;
    r8 = _cfg_rd32(r2);
    r2 = (sp) + (0xcu);
    r7 = (r8) + (0xcc00u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd8((r7 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e82a4; }
    r0 = _cfg_rd16((r7 + 0xc2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = (r8) + (0xc000u); }
    if (Z) { r8 = (r8) + (0xcc0u); }
    if (Z) { _cfg_wr8(r8, r9); }
    if (Z) { goto L_001e82b0; }
    r0 = _cfg_rd16s((r7 + 0xc4u));
    s[0] = 0x3c23d70au;
    s[17] = 0x3f000000u;
    s[1] = r0;
    s[18] = 0x40000000u;
    r4 = 0x0u;
    r10 = (sp) + (0xcu);
    r9 = (sp) + (0x24u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x24u), s[1]);
    r0 = _cfg_rd16s((r7 + 0xc6u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x28u), s[1]);
    r0 = _cfg_rd16s((r7 + 0xc8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x2cu), s[0]);
L_001e823c:;
    r6 = (r9) + ((r4 << 2u));
    s[0] = _cfg_rd32(r6);
    _cfg_vcmp_f(s[0], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001e8308; }
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r1 = (r10) + ((r4 << 2u));
    s[1] = _cfg_rd32(r6);
    s[3] = _cfg_rd32(r1);
    r0 = (r8) + ((r4 << 2u));
    r5 = (r0) + (0xcc00u);
    s[0] = _cfg_rd32((r5 + 0xccu));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    if (C && !Z) { goto L_001e82bc; }
    _cfg_vcmp_f(s[0], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16])); }
    if (C && !Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16])); }
    _cfg_wr32((r5 + 0xccu), s[0]);
    goto L_001e82d8;
L_001e82a4:;
    _cfg_wr32((r7 + 0xccu), s[21]);
    _cfg_wr32((r7 + 0xd0u), s[21]);
    _cfg_wr32((r7 + 0xd4u), s[21]);
L_001e82b0:;
    sp = (sp) + (0xb8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001e82bc:;
    /* nop/hint */
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_rd32((r5 + 0xccu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    _cfg_wr32((r5 + 0xccu), s[1]);
L_001e82d8:;
    s[0] = _cfg_rd32(r6);
    s[1] = _cfg_rd32((r5 + 0xccu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r5 + 0xccu), s[0]);
    s[1] = _cfg_rd32(r6);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r5 + 0xccu), s[0]);
L_001e8308:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001e823c; }
    r4 = _cfg_rd16s((r7 + 0xc2u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e82b0; }
    r5 = _cfg_rd16s((r7 + 0xc4u));
    r1 = (r4) + (0x5u);
    r0 = r5;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r5) - (r0);
    _cfg_wr16((r7 + 0xc4u), r0);
    r5 = _cfg_rd16s((r7 + 0xc6u));
    r1 = (r4) + (0x5u);
    r0 = r5;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r5) - (r0);
    _cfg_wr16((r7 + 0xc6u), r0);
    r5 = _cfg_rd16s((r7 + 0xc8u));
    r1 = (r4) + (0x5u);
    r0 = r5;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r5) - (r0);
    _cfg_wr16((r7 + 0xc8u), r0);
    r0 = (r4) - (0x1u);
    _cfg_wr16((r7 + 0xc2u), r0);
    sp = (sp) + (0xb8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
