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
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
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

// DECOMP_FUNC(0x00277f9c, 12192)
__attribute__((naked)) void FlowScript_InitRuntimeMemory(
    FlowScriptRuntimeMem*, void*) {
    asm volatile(
        ".arm\n"
".word 0xe92d4ff0, 0xe1a07000, 0xe1a09001, 0xed2d8b08\n"
".word 0xe24dd0dc, 0xeb012ad9, 0xe59f8440, 0xe1a06000\n"
".word 0xe59f043c, 0xe3a0b000, 0xe588b200, 0xe58d00c8\n"
".word 0xe580b000, 0xe2800004, 0xe59fa42c, 0xe580bf80\n"
".word 0xe59f0420, 0xe1a0500b, 0xe580be00, 0xe58ab1d4\n"
".word 0xe58ab1d8, 0xe58ab1dc, 0xe58ab1e0, 0xe58ab1e4\n"
".word 0xe58ab1e8, 0xe58ab1ec, 0xe58ab1f0, 0xe58ab1f4\n"
".word 0xe58ab1f8, 0xe58ab1fc, 0xe58ab200, 0xe58ab204\n"
".word 0xe58ab208, 0xe58ab20c, 0xe58ab210, 0xeb006827\n"
".word 0xeddf9af6, 0xed9faaf6, 0xeddf8af6, 0xed9f9af6\n"
".word 0xe3500000, 0xda00024c, 0xe1a00005, 0xeb01739a\n"
".word 0xe1a04000, 0xe1d000d0, 0xe3700001, 0x0a000246\n"
".word 0xe1d410d2, 0xe3510006, 0x0a00000c, 0xe3510007\n"
".word 0x0a00002a, 0xe3570064, 0xba000001, 0xe3510001\n"
".word 0x0a000068, 0xe1500007, 0x01d400d1, 0x01500009\n"
".word 0x1a000234, 0xe3510002, 0x1a000085, 0xea00007f\n"
".word 0xe1500007, 0x1a00022f, 0xe1d4c0f4, 0xe1d430f8\n"
".word 0xe1d420fa, 0xe1d410fc, 0xee01ca90, 0xee013a10\n"
".word 0xee002a90, 0xee001a10, 0xe1d401f2, 0xe1d440d1\n"
".word 0xeeb88ae1, 0xeef8aac1, 0xeeb8bae0, 0xeef8bac0\n"
".word 0xeb027baa, 0xe5982200, 0xe1a03000, 0xe59f032c\n"
".word 0xe0800282, 0xe2802008, 0xec808a02, 0xedc08a04\n"
".word 0xedc0ba05, 0xe2800018, 0xecc2aa02, 0xe8800018\n"
".word 0xe5980200, 0xe2800001, 0xe5880200, 0xea000211\n"
".word 0xe1500007, 0x1a00020f, 0xe1d4e0f4, 0xe1d410f8\n"
".word 0xe1d400fc, 0xee00ea10, 0xe1d430fa, 0xee001a90\n"
".word 0xe59d10c8, 0xee010a90, 0xee013a10, 0xeeb80ac0\n"
".word 0xe5913000, 0xe59f02c8, 0xeef80ae0, 0xeef81ae1\n"
".word 0xeeb81ac1, 0xe0633183, 0xe1d4c0d1, 0xe0800103\n"
".word 0xe1d421b2, 0xed800a00, 0xedc08a01, 0xedc08a04\n"
".word 0xedc01a05, 0xe2803008, 0xe3570064, 0xecc30a02\n"
".word 0xe1c021b8, 0xe1c0c1ba, 0xe5910000, 0xe2800001\n"
".word 0xe5810000, 0xba0001ef, 0xe1d401f2, 0xe3500004\n"
".word 0x13500009, 0x1a0001eb, 0xe1d400f4, 0xe1d410f8\n"
".word 0xe1d420fa, 0xee000a10, 0xe1d430fc, 0xee001a90\n"
".word 0xe59f1230, 0xee022a10, 0xee013a10, 0xeeb80ac0\n"
".word 0xe5910e00, 0xeef81ae0, 0xe1d4c0d1, 0xeef80ac2\n"
".word 0xeeb81ac1, 0xe0600180, 0xe0810100, 0xed800a00\n"
".word 0xedc08a01, 0xedc01a02, 0xedc00a03, 0xedc08a04\n"
".word 0xed801a05, 0xe580c018, 0xe5910e00, 0xe2800001\n"
".word 0xe5810e00, 0xea0001cf, 0xe1500007, 0x1a0001cd\n"
".word 0xe1d400f4, 0xe1d410f8, 0xe1d420fa, 0xee000a10\n"
".word 0xe1d430fc, 0xee011a90, 0xe59f11b8, 0xee002a90\n"
".word 0xee013a10, 0xeeb80ac0, 0xe5910e00, 0xeef81ae1\n"
".word 0xe1d4c0d1, 0xeef80ae0, 0xeeb81ac1, 0xe0600180\n"
".word 0xe0810100, 0xed800a00, 0xedc08a01, 0xedc01a02\n"
".word 0xedc00a03, 0xedc08a04, 0xed801a05, 0xe580c018\n"
".word 0xe5910e00, 0xe2800001, 0xe5810e00, 0xea0001b1\n"
".word 0xe1d400d3, 0xeb0169ab, 0xe3500000, 0xe320f000\n"
".word 0x1a0001ac, 0xeeb00a68, 0xed8d0a0f, 0xedcd9a10\n"
".word 0xed8d0a11, 0xe1d400fa, 0xee000a90, 0xeef80ae0\n"
".word 0xedcd0a15, 0xedcd9a16, 0xed8d0a17, 0xe1d400fa\n"
".word 0xee000a90, 0xeef80ae0, 0xedcd0a12, 0xedcd9a13\n"
".word 0xe1d400fc, 0xe2600000, 0xee000a90, 0xeef80ae0\n"
".word 0xedcd0a14, 0xed8d0a0c, 0xedcd9a0d, 0xe1d400fc\n"
".word 0xe2600000, 0xee000a90, 0xeef80ae0, 0xedcd0a0e\n"
".word 0xe1d401f0, 0xee000a90, 0xeef80ae0, 0xee600a8a\n"
".word 0xeef40ac0, 0xeef1fa10, 0xeeb08a40, 0xeeb01ae0\n"
".word 0x33a00001, 0x23a00000, 0xe58d00b0, 0xe3a00000\n"
".word 0xeef00a48, 0xe58d00b4, 0xe58d00b8, 0xe59f00c4\n"
".word 0xee111a10, 0xe1510000, 0xba000003, 0xee311a49\n"
".word 0xee111a10, 0xe1510000, 0xaafffffb, 0xee101a10\n"
".word 0xe1510000, 0xba000003, 0xee300a49, 0xee101a10\n"
".word 0xe1510000, 0xaafffffb, 0xe59f0088, 0xee101a90\n"
".word 0xe1510000, 0xba000003, 0xee700ac9, 0xee101a90\n"
".word 0xe1510000, 0xaafffffb, 0xeefc1ac1, 0xee110a90\n"
".word 0xeefc1ac0, 0xe6ff0070, 0xee111a90, 0xeefc1ae0\n"
".word 0xe6ff1071, 0xee112a90, 0xee010a90, 0xe6ff2072\n"
".word 0xeef82a61, 0xee011a90, 0xeeb82a61, 0xee012a90\n"
".word 0xee313a62, 0xeef81a61, 0xee703a42, 0xea00000a\n"
".word 0x004bf698, 0x004c149c, 0x004c2424, 0x0049f91c\n"
".word 0x40a00000, 0x3f360b61, 0x00000000, 0x47800000\n"
".word 0x004be698, 0x004bf89c, 0x47800000, 0xe200c0ff\n"
".word 0xe59f0fe0, 0xe20230ff, 0xe201e0ff, 0xe080220c\n"
".word 0xee304ae1, 0xe080120e, 0xedd21a00, 0xedd24a02\n"
".word 0xe0800203, 0xed910a00, 0xed916a02, 0xee431a24\n"
".word 0xed901a00, 0xed905a02, 0xee030a86, 0xed902a01\n"
".word 0xee041a05, 0xedd06a03, 0xe59d00b0, 0xe59de0b4\n"
".word 0xedd22a01, 0xedd25a03, 0xe3500000, 0xe59dc0b8\n"
".word 0x1ef11a61, 0xe35e0000, 0xee432a25, 0x1eb10a40\n"
".word 0xe35c0000, 0x1eb11a41, 0xee042a26, 0xedd10a01\n"
".word 0xed917a03, 0xeeb16a40, 0xe28d0004, 0xee614a81\n"
".word 0xee224a81, 0xee430a87, 0xe28d303c, 0xee213a82\n"
".word 0xee623a82, 0xeef05a64, 0xeeb05a44, 0xee626a20\n"
".word 0xee212a20, 0xee211aa0, 0xee620aa0, 0xee435a80\n"
".word 0xee135a00, 0xee143a00, 0xee443a80, 0xedcd6a00\n"
".word 0xed8d2a04, 0xed8d1a09, 0xedcd0a0a, 0xed8d3a06\n"
".word 0xedcd3a05, 0xed8d6a08, 0xec805a02, 0xe58db00c\n"
".word 0xe58db01c, 0xe58db02c, 0xe8930007, 0xe28d3060\n"
".word 0xe8830007, 0xe28d2060, 0xe1a0100d, 0xe28d003c\n"
".word 0xeb00d465, 0xe28d3054, 0xe8930007, 0xe28d3060\n"
".word 0xe8830007, 0xe28d2060, 0xe1a0100d, 0xe28d0054\n"
".word 0xeb00d45d, 0xe28d3048, 0xe8930007, 0xe28d3060\n"
".word 0xe8830007, 0xe28d2060, 0xe1a0100d, 0xe28d0048\n"
".word 0xeb00d455, 0xe28d3030, 0xe8930007, 0xe28d3060\n"
".word 0xe8830007, 0xe28d2060, 0xe1a0100d, 0xe28d0030\n"
".word 0xeb00d44d, 0xe1d400fe, 0xe3a01000, 0xee000a10\n"
".word 0xe3a00000, 0xe58d00b0, 0xeef80ac0, 0xeeb00a48\n"
".word 0xeeb01a40, 0xee600a8a, 0xeef40ac1, 0xeef1fa10\n"
".word 0xeef00ae0, 0x33a00001, 0x23a00000, 0xe1cd0bf4\n"
".word 0xe51f01c0, 0xee101a90, 0xe1510000, 0xba000003\n"
".word 0xee700ac9, 0xee101a90, 0xe1510000, 0xaafffffb\n"
".word 0xee101a10, 0xe1510000, 0xba000003, 0xee300a49\n"
".word 0xee101a10, 0xe1510000, 0xaafffffb, 0xeefc1ac1\n"
".word 0xee111a90, 0xeefc1ae0, 0xe6ff1071, 0xe201c0ff\n"
".word 0xee112a90, 0xeefc1ac0, 0xe6ff2072, 0xe202e0ff\n"
".word 0xee113a90, 0xee011a90, 0xe59f1dc8, 0xe6ff3073\n"
".word 0xe081020e, 0xe59de0b4, 0xeef82a61, 0xee012a90\n"
".word 0xe081220c, 0xe59dc0b8, 0xeeb82a61, 0xee013a90\n"
".word 0xe20330ff, 0xee313a62, 0xed921a01, 0xe0811203\n"
".word 0xeef81a61, 0xedd12a01, 0xee703ac2, 0xed922a00\n"
".word 0xe2822008, 0xedd00a01, 0xecd25a02, 0xee304a61\n"
".word 0xed900a00, 0xe2800008, 0xedd11a00, 0xe2811008\n"
".word 0xecd04a02, 0xee032a25, 0xe59d00b0, 0xee031a06\n"
".word 0xecd16a02, 0xee030aa4, 0xe3500000, 0xee430a85\n"
".word 0xee441a26, 0xee442a07, 0xe28d0004, 0x1eb12a42\n"
".word 0xe35e0000, 0x1eb10a40, 0xe35c0000, 0x1ef11a61\n"
".word 0xee223a22, 0xee214a22, 0xee626aa0, 0xeeb16a40\n"
".word 0xee613a21, 0xee624a21, 0xee612aa0, 0xee621a20\n"
".word 0xee610a20, 0xedcd6a00, 0xeeb05a63, 0xeef05a64\n"
".word 0xedcd2a04, 0xedcd1a09, 0xedcd0a0a, 0xee135a00\n"
".word 0xee445a00, 0xee133a80, 0xee044a80, 0xed8d3a06\n"
".word 0xed8d4a05, 0xed8d6a08, 0xe28d303c, 0xec805a02\n"
".word 0xe58db00c, 0xe58db01c, 0xe58db02c, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d003c, 0xeb00d3d8, 0xe28d3054, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0054, 0xeb00d3d0, 0xe28d3048, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0048, 0xeb00d3c8, 0xe28d3030, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0030, 0xeb00d3c0, 0xe1d400f4, 0xeddd0a0f\n"
".word 0xee000a10, 0xeeb80ac0, 0xee300a80, 0xed8d0a0f\n"
".word 0xe1d400f6, 0xed9d1a10, 0xee000a90, 0xeef80ae0\n"
".word 0xee710a20, 0xedcd0a10, 0xe1d400f8, 0xeddd1a11\n"
".word 0xee010a10, 0xeeb81ac1, 0xee311a81, 0xed8d1a11\n"
".word 0xe1d400f4, 0xed9d2a15, 0xee010a90, 0xeef81ae1\n"
".word 0xee721a21, 0xedcd1a15, 0xe1d400f6, 0xeddd2a16\n"
".word 0xee717ac0, 0xee020a10, 0xeeb82ac2, 0xee322a82\n"
".word 0xed8d2a16, 0xe1d400f8, 0xed9d3a17, 0xee328a60\n"
".word 0xee020a90, 0xeef82ae2, 0xee732a22, 0xedcd2a17\n"
".word 0xe1d400f4, 0xeddd3a12, 0xee327ac1, 0xee030a10\n"
".word 0xeeb83ac3, 0xee333a83, 0xed8d3a12, 0xe1d400f6\n"
".word 0xed9d4a13, 0xee336a40, 0xee030a90, 0xeef83ae3\n"
".word 0xee675a06, 0xee743a23, 0xedcd3a13, 0xe1d400f8\n"
".word 0xed9d4a14, 0xee734ae0, 0xee060a90, 0xeef86ae6\n"
".word 0xee275aa4, 0xee344a26, 0xee085a46, 0xed8d4a14\n"
".word 0xee74aa41, 0xe1d400f4, 0xee686a2a, 0xee475aea\n"
".word 0xeddd7a0c, 0xee476a64, 0xee040a90, 0xeef84ae4\n"
".word 0xee266aa6, 0xee774aa4, 0xee056aa5, 0xedcd4a0c\n"
".word 0xee056a05, 0xe1d400f6, 0xed9d8a0d, 0xeef17ac6\n"
".word 0xee857a27, 0xee050a10, 0xeeb85ac5, 0xee866aa7\n"
".word 0xee385a05, 0xed8d5a0d, 0xe1d400f8, 0xeec56aa7\n"
".word 0xee050a90, 0xeddd7a0e, 0xeef85ae5, 0xee775aa5\n"
".word 0xedcd5a0e, 0xe1d420d3, 0xe1d411f2, 0xe5d40002\n"
".word 0xeb00655c, 0xe1d400d2, 0xe08a0100, 0xe59011d4\n"
".word 0xe2811001, 0xe58011d4, 0xe2855001, 0xeb0065d7\n"
".word 0xe1500005, 0xe320f000, 0xcafffdb2, 0xe3a05000\n"
".word 0xeb029348, 0xe3500000, 0xe320f000, 0xda0001ed\n"
".word 0xe1a00005, 0xeb020a96, 0xe1a04000, 0xe1d000d0\n"
".word 0xe3700001, 0x0a0001e7, 0xe1d410d2, 0xe3510000\n"
".word 0x0a0001a1, 0xe3510002, 0x0a0001b6, 0xe1500007\n"
".word 0x1a0001db, 0xe1d400d1, 0xe1500009, 0x1a0001d8\n"
".word 0xeeb08a68, 0xe3a0e000, 0xe1a0100e, 0xed8d8a0f\n"
".word 0xedcd9a10, 0xed8d8a11, 0xe1d400fa, 0xee000a10\n"
".word 0xeeb80ac0, 0xed8d0a15, 0xedcd9a16, 0xed8d8a17\n"
".word 0xe1d400fa, 0xee000a10, 0xeeb80ac0, 0xed8d0a12\n"
".word 0xedcd9a13, 0xe1d400fc, 0xe2600000, 0xee000a10\n"
".word 0xeeb80ac0, 0xed8d0a14, 0xed8d8a0c, 0xedcd9a0d\n"
".word 0xe1d400fc, 0xe2600000, 0xee000a10, 0xeeb80ac0\n"
".word 0xed8d0a0e, 0xe1d401f0, 0xee000a10, 0xeeb80ac0\n"
".word 0xee200a0a, 0xeeb40ac8, 0xeef1fa10, 0xeef0aa48\n"
".word 0xeef00ac0, 0x33a00001, 0x23a00000, 0xe58d00b4\n"
".word 0xe51f0650, 0xeeb00a6a, 0xee102a90, 0xe1520000\n"
".word 0xba000003, 0xee700ac9, 0xee102a90, 0xe1520000\n"
".word 0xaafffffb, 0xee182a10, 0xe1520000, 0xba000003\n"
".word 0xee388a49, 0xee182a10, 0xe1520000, 0xaafffffb\n"
".word 0xe51f2690, 0xee103a10, 0xe1530002, 0xa1a00002\n"
".word 0xba000003, 0xee300a49, 0xee102a10, 0xe1520000\n"
".word 0xaafffffb, 0xeebc1ae0, 0xee112a10, 0xeebc1ac8\n"
".word 0xe6ff3072, 0xe20380ff, 0xee112a10, 0xeebc1ac0\n"
".word 0xe6ff2072, 0xee110a10, 0xee013a10, 0xe20230ff\n"
".word 0xe6ff0070, 0xe200c0ff, 0xeeb82a41, 0xee012a10\n"
".word 0xeef81a41, 0xee010a10, 0xe59f08f8, 0xee303ac2\n"
".word 0xe0802208, 0xe0803203, 0xeeb81a41, 0xed926a02\n"
".word 0xe080020c, 0xee783a61, 0xedd21a00, 0xedd36a02\n"
".word 0xed905a02, 0xee431a06, 0xed902a01, 0xed907a03\n"
".word 0xee304a41, 0xed930a00, 0xed901a00, 0xe59d00b4\n"
".word 0xee030aa6, 0xedd22a01, 0xedd25a03, 0xe3500000\n"
".word 0x1ef11a61, 0xe35e0000, 0xee041a05, 0xee432a25\n"
".word 0xedd30a01, 0xedd34a03, 0x1eb10a40, 0xe3510000\n"
".word 0xee042a07, 0xee430aa4, 0xe28d0004, 0x1eb11a41\n"
".word 0xeef16a40, 0xee623a81, 0xee614a81, 0xee213a82\n"
".word 0xee224a82, 0xee226a20, 0xee212a20, 0xee211aa0\n"
".word 0xee620aa0, 0xeeb05a63, 0xeef05a64, 0xed8d6a00\n"
".word 0xed8d2a04, 0xed8d1a09, 0xee135a00, 0xee445a00\n"
".word 0xee133a80, 0xee044a80, 0xedcd0a0a, 0xed8d3a06\n"
".word 0xed8d4a05, 0xedcd6a08, 0xec805a02, 0xe58db00c\n"
".word 0xe28d303c, 0xe58db01c, 0xe58db02c, 0xe8930007\n"
".word 0xe28d3060, 0xe1a0800d, 0xe8830007, 0xe28d2060\n"
".word 0xe1a01008, 0xe28d003c, 0xeb00d2ab, 0xe28d3054\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a01008, 0xe28d0054, 0xeb00d2a3, 0xe28d3048\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a01008, 0xe28d0048, 0xeb00d29b, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a01008, 0xe28d0030, 0xeb00d293, 0xe1d400fe\n"
".word 0xe3a0e000, 0xe3a01000, 0xee000a10, 0xeef80ac0\n"
".word 0xeeb00a6a, 0xeeb01a40, 0xee600a8a, 0xeef40ac1\n"
".word 0xeef1fa10, 0xeef00ae0, 0x33a00001, 0x23a00000\n"
".word 0xe58d00b8, 0xe51f08a4, 0xee102a90, 0xe1520000\n"
".word 0xba000003, 0xee700ac9, 0xee102a90, 0xe1520000\n"
".word 0xaafffffb, 0xee102a10, 0xe1520000, 0xba000003\n"
".word 0xee300a49, 0xee102a10, 0xe1520000, 0xaafffffb\n"
".word 0xeefc1ac1, 0xe35e0000, 0xe59de0b8, 0xee112a90\n"
".word 0xeefc1ae0, 0xe6ff3072, 0xe20380ff, 0xee112a90\n"
".word 0xeefc1ac0, 0xe6ff2072, 0xee110a90, 0xee013a90\n"
".word 0xe20230ff, 0xe6ff0070, 0xe200c0ff, 0xeef82a61\n"
".word 0xee012a90, 0xe59f26cc, 0xe0823203, 0xeeb82a61\n"
".word 0xee010a90, 0xe0820208, 0xee313a62, 0xed905a02\n"
".word 0xe082220c, 0xedd35a02, 0xeef81a61, 0xed921a00\n"
".word 0xed926a02, 0xee703ac2, 0xedd02a01, 0xedd04a03\n"
".word 0xed922a01, 0xed927a03, 0xee432a24, 0xedd30a01\n"
".word 0xee304a61, 0xedd01a00, 0xed930a00, 0xedd36a03\n"
".word 0xee431a05, 0xee030aa5, 0xee430aa6, 0xe28d0004\n"
".word 0xee041a06, 0xee042a07, 0x1ef11a61, 0xe35e0000\n"
".word 0x1eb10a40, 0xe3510000, 0x1eb11a41, 0xee213a82\n"
".word 0xee224a82, 0xee226a20, 0xeef16a40, 0xee623a81\n"
".word 0xee614a81, 0xee212a20, 0xee211aa0, 0xee620aa0\n"
".word 0xed8d6a00, 0xeeb05a63, 0xeef05a64, 0xed8d2a04\n"
".word 0xed8d1a09, 0xedcd0a0a, 0xee135a00, 0xee445a00\n"
".word 0xee133a80, 0xee044a80, 0xed8d3a06, 0xed8d4a05\n"
".word 0xedcd6a08, 0xec805a02, 0xe58db00c, 0xe28d303c\n"
".word 0xe58db01c, 0xe58db02c, 0xe8930007, 0xe28d3060\n"
".word 0xe1a0800d, 0xe8830007, 0xe28d2060, 0xe1a01008\n"
".word 0xe28d003c, 0xeb00d220, 0xe28d3054, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a01008\n"
".word 0xe28d0054, 0xeb00d218, 0xe28d3048, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a01008\n"
".word 0xe28d0048, 0xeb00d210, 0xe28d3030, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a01008\n"
".word 0xe28d0030, 0xeb00d208, 0xe1d400f4, 0xeddd0a0f\n"
".word 0xee000a10, 0xeeb80ac0, 0xee300a80, 0xed8d0a0f\n"
".word 0xe1d400f6, 0xed9d1a10, 0xee000a90, 0xeef80ae0\n"
".word 0xee710a20, 0xedcd0a10, 0xe1d400f8, 0xeddd1a11\n"
".word 0xee010a10, 0xeeb81ac1, 0xee311a81, 0xed8d1a11\n"
".word 0xe1d400f4, 0xed9d2a15, 0xee010a90, 0xeef81ae1\n"
".word 0xee721a21, 0xedcd1a15, 0xe1d400f6, 0xeddd2a16\n"
".word 0xee717ac0, 0xee020a10, 0xeeb82ac2, 0xee322a82\n"
".word 0xed8d2a16, 0xe1d400f8, 0xed9d3a17, 0xee328a60\n"
".word 0xee020a90, 0xeef82ae2, 0xee732a22, 0xedcd2a17\n"
".word 0xe1d400f4, 0xeddd3a12, 0xee327ac1, 0xee030a10\n"
".word 0xeeb83ac3, 0xee333a83, 0xed8d3a12, 0xe1d400f6\n"
".word 0xed9d4a13, 0xee336a40, 0xee030a90, 0xeef83ae3\n"
".word 0xee675a06, 0xee743a23, 0xedcd3a13, 0xe1d400f8\n"
".word 0xed9d4a14, 0xee734ae0, 0xee060a90, 0xeef86ae6\n"
".word 0xee275aa4, 0xee344a26, 0xee085a46, 0xed8d4a14\n"
".word 0xee74aa41, 0xe1d400f4, 0xee686a2a, 0xee475aea\n"
".word 0xeddd7a0c, 0xee476a64, 0xee040a90, 0xeef84ae4\n"
".word 0xee266aa6, 0xee774aa4, 0xee056aa5, 0xedcd4a0c\n"
".word 0xee056a05, 0xe1d400f6, 0xed9d8a0d, 0xeef17ac6\n"
".word 0xee857a27, 0xee050a10, 0xeeb85ac5, 0xee866aa7\n"
".word 0xee385a05, 0xed8d5a0d, 0xe1d400f8, 0xeec56aa7\n"
".word 0xee050a90, 0xeddd7a0e, 0xeef85ae5, 0xee775aa5\n"
".word 0xedcd5a0e, 0xe1d400d2, 0xe3500001, 0x0a000031\n"
".word 0xe3500003, 0x0a000037, 0xea00003d, 0xe1500007\n"
".word 0x01d400d1, 0x01500009, 0x1a000039, 0xe1d420fe\n"
".word 0xe1d430fc, 0xe1d4c0fa, 0xee002a10, 0xe1d400f8\n"
".word 0xe1d410f4, 0xee003a90, 0xee01ca10, 0xee020a90\n"
".word 0xeeb82ac0, 0xee001a10, 0xe1d440d3, 0xeef81ae0\n"
".word 0xeeb81ac1, 0xeef80ae2, 0xe1a01004, 0xeeb80ac0\n"
".word 0xe3a00000, 0xea000015, 0xe1500007, 0x01d400d1\n"
".word 0x01500009, 0x1a000022, 0xe1d420fe, 0xe1d430fc\n"
".word 0xe1d4c0fa, 0xee002a10, 0xe1d400f8, 0xe1d410f4\n"
".word 0xee013a90, 0xee01ca10, 0xee000a90, 0xeeb82ac0\n"
".word 0xee001a10, 0xe1d440d3, 0xeef81ae1, 0xeeb81ac1\n"
".word 0xeef80ae0, 0xe1a01004, 0xeeb80ac0, 0xe3a00001\n"
".word 0xebfe5538, 0xea00000e, 0xe1d410d3, 0xe3a02000\n"
".word 0xe3a00009, 0xeb00636f, 0xe59a01f8, 0xe2800001\n"
".word 0xe58a01f8, 0xea000006, 0xe1d410d3, 0xe3a02000\n"
".word 0xe3a0000a, 0xeb006367, 0xe59a01fc, 0xe2800001\n"
".word 0xe58a01fc, 0xe2855001, 0xeb02915a, 0xe1500005\n"
".word 0xe320f000, 0xcafffe11, 0xe5d60de0, 0xe2868c0d\n"
".word 0xe3500000, 0x0a000015, 0xe1d80ed1, 0xe1500007\n"
".word 0x1a000012, 0xe1d80ed2, 0xe1500009, 0x1a00000f\n"
".word 0xe3a00001, 0xe58d00c8, 0xe1d80ed3, 0xe3a05000\n"
".word 0xe3500000, 0xcef0aa69, 0xcef09a68, 0xda000763\n"
".word 0xe0860005, 0xe2800c0d, 0xe1d01ed4, 0xe3510001\n"
".word 0x0a0003fd, 0xe3510003, 0x0a0005a9, 0xea000757\n"
".word 0xe3a00000, 0xe3a05001, 0xe58d00c8, 0xe5c65de0\n"
".word 0xe5c67de1, 0xe5c69de2, 0xe5c60de3, 0xe5860de4\n"
".word 0xe5860de8, 0xe5860dec, 0xe5860df0, 0xe5860df4\n"
".word 0xe5860df8, 0xe5860dfc, 0xe5860e00, 0xe5860e04\n"
".word 0xe5860e08, 0xe5860e0c, 0xe3a04000, 0xe5860e10\n"
".word 0xeb02a93d, 0xe3500000, 0xe320f000, 0xda0001f0\n"
".word 0xe2860b03, 0xe2800f79, 0xe58d00cc, 0xe2860b03\n"
".word 0xe2800f7b, 0xe58d00d4, 0xe1a00004, 0xeb025915\n"
".word 0xe1a05000, 0xe1d000d0, 0xe3700001, 0x0a0001df\n"
".word 0xe1500007, 0x1a0001dd, 0xe1d500d1, 0xe1500009\n"
".word 0x1a0001da, 0xe1d501f0, 0xe3a0b000, 0xe3500000\n"
".word 0x0a000003, 0xeb011e50, 0xe3500000, 0xe320f000\n"
".word 0x0a0001d2, 0xe1d501f2, 0xe3500000, 0x0a000003\n"
".word 0xeb011e49, 0xe3500000, 0xe320f000, 0x1a0001cb\n"
".word 0xe1d501f4, 0xe3500000, 0x0a00000f, 0xeb011e42\n"
".word 0xe3500000, 0xe3a00063, 0x0a000004, 0xeb011e47\n"
".word 0xe1d511d7, 0xe1510000, 0xba0001c0, 0xea00000b\n"
".word 0xe320f000, 0xeb011e41, 0xe1d511d6, 0xe1510000\n"
".word 0xa1d5b1f4, 0xba0001b9, 0xea000004, 0xe3a00063\n"
".word 0xeb011e3a, 0xe1d511d7, 0xe1510000, 0xba0001b3\n"
".word 0xedcd8a0f, 0xedcd9a10, 0xedcd8a11, 0xe1d500f8\n"
".word 0xe51f2ee0, 0xee000a10, 0xeeb80ac0, 0xed8d0a15\n"
".word 0xedcd9a16, 0xedcd8a17, 0xe1d500f8, 0xee000a10\n"
".word 0xeeb80ac0, 0xed8d0a12, 0xedcd9a13, 0xe1d500fa\n"
".word 0xe2600000, 0xee000a10, 0xeeb80ac0, 0xed8d0a14\n"
".word 0xedcd8a0c, 0xedcd9a0d, 0xe1d500fa, 0xe2600000\n"
".word 0xee000a10, 0xeeb80ac0, 0xed8d0a0e, 0xe1d500de\n"
".word 0xee000a10, 0xe3a00000, 0xe58d00c0, 0xe58d00d8\n"
".word 0xe1a00002, 0xeeb80ac0, 0xee200a0a, 0xeeb40ae8\n"
".word 0xeef1fa10, 0xeeb0ba68, 0xeeb01ac0, 0x33a0c001\n"
".word 0x23a0c000, 0xeeb00a4b, 0xeef00a4b, 0xee111a10\n"
".word 0xe1510002, 0xba000003, 0xee311a49, 0xee111a10\n"
".word 0xe1510000, 0xaafffffb, 0xee101a10, 0xe1510002\n"
".word 0xba000003, 0xee300a49, 0xee101a10, 0xe1510000\n"
".word 0xaafffffb, 0xe51f1fb4, 0xee102a90, 0xe1520001\n"
".word 0xa1a00001, 0xba000003, 0xee700ac9, 0xee101a90\n"
".word 0xe1510000, 0xaafffffb, 0xeefc2ac1, 0xeefc1ac0\n"
".word 0xeebc2ae0, 0xe35c0000, 0xee123a90, 0xee111a90\n"
".word 0xee122a10, 0xea000000, 0x00407fc0, 0xe6ffc073\n"
".word 0xee02ca90, 0xe6ffe071, 0xee03ea90, 0xe6ff0072\n"
".word 0xee040a90, 0xe20030ff, 0xeef86a62, 0xe51f002c\n"
".word 0xeeb87a63, 0xe20c20ff, 0xeef87a64, 0xe0802202\n"
".word 0xe20e10ff, 0xed923a00, 0xed924a01, 0xe2822008\n"
".word 0xee311a66, 0xec925a02, 0xee300a47, 0xe0801201\n"
".word 0xee700ae7, 0xe0800203, 0xedd11a00, 0xed916a02\n"
".word 0xedd02a00, 0xedd04a02, 0xee013a05, 0xedd03a01\n"
".word 0xee401a06, 0xed908a03, 0xee402aa4, 0xe59d00c0\n"
".word 0xee014a25, 0xed912a01, 0xedd1aa03, 0xee403a88\n"
".word 0x1eb13a43, 0xe3500000, 0xe59d00d8, 0x1ef11a61\n"
".word 0xee002a2a, 0xe3500000, 0x1ef12a62, 0xe28d1004\n"
".word 0xe3a00000, 0xee230a23, 0xee241a23, 0xe28d303c\n"
".word 0xee640a22, 0xee634a22, 0xee225a82, 0xee635a82\n"
".word 0xee636a02, 0xee246a02, 0xeeb13a61, 0xeeb02a60\n"
".word 0xeef02a64, 0xedcd5a00, 0xed8d5a04, 0xedcd6a09\n"
".word 0xed8d6a0a, 0xee102a21, 0xee412a21, 0xee100aa1\n"
".word 0xee041aa1, 0xed8d0a06, 0xed8d1a05, 0xed8d3a08\n"
".word 0xec812a02, 0xe58d000c, 0xe58d001c, 0xe58d002c\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d003c, 0xeb00d05f, 0xe28d3054\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0054, 0xeb00d057, 0xe28d3048\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0048, 0xeb00d04f, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0030, 0xeb00d047, 0xe1d500fc\n"
".word 0xe3a0c000, 0xe3a0e000, 0xee000a10, 0xeeb80ac0\n"
".word 0xee600a0a, 0xeeb00a4b, 0xeef40ac0, 0xeef1fa10\n"
".word 0xeef00ae0, 0xeeb04a40, 0x33a00001, 0x23a00000\n"
".word 0xe58d00b0, 0xe59f0fd4, 0xee101a90, 0xe1510000\n"
".word 0xba000003, 0xee700ac9, 0xee101a90, 0xe1510000\n"
".word 0xaafffffb, 0xee101a10, 0xe1510000, 0xba000003\n"
".word 0xee300a49, 0xee101a10, 0xe1510000, 0xaafffffb\n"
".word 0xeebc1ac4, 0xeefc1ae0, 0xeebc2ac0, 0xe35c0000\n"
".word 0xee113a10, 0xee111a90, 0xee122a10, 0xe6ff3073\n"
".word 0xee023a10, 0xe6ffc071, 0xee03ca10, 0xe6ff0072\n"
".word 0xee050a90, 0xe20320ff, 0xeef86a42, 0xe20030ff\n"
".word 0xeeb87a43, 0xe51f0264, 0xeef87a65, 0xe20c10ff\n"
".word 0xe0802202, 0xe0801201, 0xedd22a00, 0xedd23a01\n"
".word 0xee344a66, 0xe2822008, 0xee700ac7, 0xecd24a02\n"
".word 0xee300a67, 0xe0800203, 0xed911a00, 0xed918a02\n"
".word 0xed902a00, 0xedd05a02, 0xee442a24, 0xed903a01\n"
".word 0xee001a88, 0xedd0aa03, 0xee002a25, 0xe59d00b0\n"
".word 0xee443a05, 0xee003a2a, 0xedd11a01, 0xed916a03\n"
".word 0x1ef12a62, 0xe3500000, 0x1eb11a41, 0xe35e0000\n"
".word 0x1eb12a42, 0xee401a86, 0xe28d1004, 0xee220a83\n"
".word 0xee630a83, 0xe3a00000, 0xee234a82, 0xee624a82\n"
".word 0xee236a21, 0xee223a21, 0xee222aa1, 0xee631aa1\n"
".word 0xeef12a41, 0xeeb05a44, 0xeef05a64, 0xed8d6a00\n"
".word 0xed8d3a04, 0xee105a01, 0xee405a81, 0xee140a01\n"
".word 0xee440a81, 0xed8d2a09, 0xedcd1a0a, 0xed8d0a06\n"
".word 0xedcd0a05, 0xedcd2a08, 0xec815a02, 0xe28d303c\n"
".word 0xe58d000c, 0xe58d001c, 0xe58d002c, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d003c, 0xeb00cfd4, 0xe28d3054, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0054, 0xeb00cfcc, 0xe28d3048, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0048, 0xeb00cfc4, 0xe28d3030, 0xe8930007\n"
".word 0xe28d3060, 0xe8830007, 0xe28d2060, 0xe1a0100d\n"
".word 0xe28d0030, 0xeb00cfbc, 0xe1d500f2, 0xeddd0a0f\n"
".word 0xee000a10, 0xeeb80ac0, 0xee300a80, 0xed8d0a0f\n"
".word 0xe1d500f4, 0xed9d1a10, 0xee000a90, 0xeef80ae0\n"
".word 0xee710a20, 0xedcd0a10, 0xe1d500f6, 0xeddd1a11\n"
".word 0xee010a10, 0xeeb81ac1, 0xee311a81, 0xed8d1a11\n"
".word 0xe1d500f2, 0xed9d2a15, 0xee010a90, 0xeef81ae1\n"
".word 0xee721a21, 0xedcd1a15, 0xe1d500f4, 0xeddd2a16\n"
".word 0xee717ac0, 0xee020a10, 0xeeb82ac2, 0xee322a82\n"
".word 0xed8d2a16, 0xe1d500f6, 0xed9d3a17, 0xee326a60\n"
".word 0xee020a90, 0xeef82ae2, 0xee732a22, 0xedcd2a17\n"
".word 0xe1d500f2, 0xeddd3a12, 0xee726ac1, 0xee030a10\n"
".word 0xeeb83ac3, 0xee333a83, 0xed8d3a12, 0xe1d500f4\n"
".word 0xed9d4a13, 0xee337a40, 0xee030a90, 0xeef83ae3\n"
".word 0xee743a23, 0xedcd3a13, 0xe1d500f6, 0xee335ae0\n"
".word 0xee040a10, 0xeef84ac4, 0xed9d4a14, 0xee344a24\n"
".word 0xee664a87, 0xed8d4a14, 0xee745a41, 0xe1d500f2\n"
".word 0xee474ae5, 0xee665a25, 0xee465ac5, 0xee275a85\n"
".word 0xee065a47, 0xee256aa5, 0xee046aa4, 0xee056a05\n"
".word 0xeef17ac6, 0xee856aa7, 0xeec46aa7, 0xee040a90\n"
".word 0xee857a27, 0xeeb85ae4, 0xeddd4a0c, 0xee744a85\n"
".word 0xedcd4a0c, 0xe1d500f4, 0xee050a10, 0xeef85ac5\n"
".word 0xed9d5a0d, 0xee355a25, 0xed8d5a0d, 0xe1d500f6\n"
".word 0xee050a90, 0xe2840a01, 0xe6bf2070, 0xe3a0000b\n"
".word 0xeef87ae5, 0xeddd5a0e, 0xee755aa7, 0xedcd5a0e\n"
".word 0xe1d510df, 0xe1a05002, 0xeb006156, 0xe59a0200\n"
".word 0xe3a01001, 0xe2800001, 0xe58a0200, 0xe1d80ed3\n"
".word 0xe59d20cc, 0xe7c01002, 0xe1d80ed3, 0xe59d10d4\n"
".word 0xe7c04001, 0xe1d80ed3, 0xe0860080, 0xe2800c0d\n"
".word 0xe1c0bfb4, 0xe1d80ed3, 0xe0860080, 0xe2800c0e\n"
".word 0xe1c050b4, 0xe5d800e3, 0xe2800001, 0xe5c60de3\n"
".word 0xe2844001, 0xeb02a74c, 0xe1500004, 0xe320f000\n"
".word 0xcafffe14, 0xe3a04000, 0xeb02a763, 0xe3500000\n"
".word 0xe320f000, 0xda00054d, 0xe2860b03, 0xe286bb03\n"
".word 0xe2800f7b, 0xe28bbf79, 0xe58d00d8, 0xe1a00004\n"
".word 0xeb006111, 0xe1a05000, 0xe1d000d0, 0xe3700001\n"
".word 0x0a0001db, 0xe1500007, 0x1a0001d9, 0xe1d500d1\n"
".word 0xe1500009, 0x1a0001d6, 0xe1d501f0, 0xe3a0a000\n"
".word 0xe3500000, 0x0a000003, 0xeb011c5b, 0xe3500000\n"
".word 0xe320f000, 0x0a0001ce, 0xe1d501f2, 0xe3500000\n"
".word 0x0a000003, 0xeb011c54, 0xe3500000, 0xe320f000\n"
".word 0x1a0001c7, 0xe1d501f4, 0xe3500000, 0x0a00000f\n"
".word 0xeb011c4d, 0xe3500000, 0xe3a00063, 0x0a000004\n"
".word 0xeb011c52, 0xe1d511d7, 0xe1510000, 0xba0001bc\n"
".word 0xea00000b, 0xe320f000, 0xeb011c4c, 0xe1d511d6\n"
".word 0xe1510000, 0xa1d5a1f4, 0xba0001b5, 0xea000004\n"
".word 0xe3a00063, 0xeb011c45, 0xe1d511d7, 0xe1510000\n"
".word 0xba0001af, 0xeeb08a68, 0xed8d8a0f, 0xedcd9a10\n"
".word 0xed8d8a11, 0xe1d500f8, 0xee000a10, 0xeeb80ac0\n"
".word 0xed8d0a15, 0xedcd9a16, 0xed8d8a17, 0xe1d500f8\n"
".word 0xee000a10, 0xeeb80ac0, 0xed8d0a12, 0xedcd9a13\n"
".word 0xe1d500fa, 0xe2600000, 0xee000a10, 0xeeb80ac0\n"
".word 0xed8d0a14, 0xed8d8a0c, 0xedcd9a0d, 0xe1d500fa\n"
".word 0xe2600000, 0xee000a10, 0xeeb80ac0, 0xed8d0a0e\n"
".word 0xe1d500de, 0xee000a10, 0xe3a00000, 0xe1a0e000\n"
".word 0xe58d00c0, 0xe59f0a84, 0xeeb80ac0, 0xee200a0a\n"
".word 0xeeb40ac8, 0xeef1fa10, 0xeef0ba48, 0xeef00ac0\n"
".word 0x33a03001, 0x23a03000, 0xeeb00a6b, 0xee101a90\n"
".word 0xe1510000, 0xba000003, 0xee700ac9, 0xee101a90\n"
".word 0xe1510000, 0xaafffffb, 0xee181a10, 0xe1510000\n"
".word 0xba000003, 0xee388a49, 0xee181a10, 0xe1510000\n"
".word 0xaafffffb, 0xe59f1a24, 0xee102a10, 0xe1520001\n"
".word 0xa1a00001, 0xba000003, 0xee300a49, 0xee101a10\n"
".word 0xe1510000, 0xaafffffb, 0xeebc1ae0, 0xeebc2ac0\n"
".word 0xeefc1ac8, 0xe3530000, 0xee112a10, 0xee121a10\n"
".word 0xee110a90, 0xe6ff3072, 0xee023a10, 0xe6ffc070\n"
".word 0xee03ca10, 0xe6ff0071, 0xe20320ff, 0xee040a10\n"
".word 0xe51f37f0, 0xeef8aa42, 0xeeb8ba43, 0xe20c10ff\n"
".word 0xe0832202, 0xeef84a44, 0xe200c0ff, 0xe0831201\n"
".word 0xedd22a00, 0xedd23a01, 0xe083020c, 0xee304aea\n"
".word 0xee780a4b, 0xe2822008, 0xed911a00, 0xee300a64\n"
".word 0xedd11a01, 0xe2811008, 0xec925a02, 0xed902a00\n"
".word 0xed903a01, 0xe2800008, 0xec916a02, 0xee442a05\n"
".word 0xee443a25, 0xec907a02, 0xee001a86, 0xe59d00c0\n"
".word 0xee401aa6, 0xee002a07, 0xee003a27, 0x1ef12a62\n"
".word 0xe3500000, 0xe3a00000, 0x1eb11a41, 0xe35e0000\n"
".word 0xee235aa1, 0x1eb12a42, 0xee636a21, 0xee625aa1\n"
".word 0xee630a83, 0xee230a82, 0xee224a82, 0xee226a21\n"
".word 0xee621a83, 0xedcd6a00, 0xeef12a41, 0xeeb02a40\n"
".word 0xeef04a44, 0xed8d6a04, 0xedcd5a09, 0xed8d5a0a\n"
".word 0xee112a81, 0xee501a01, 0xee404a81, 0xee440a01\n"
".word 0xed8d2a01, 0xedcd1a06, 0xedcd4a02, 0xedcd0a05\n"
".word 0xedcd2a08, 0xe28d303c, 0xe58d000c, 0xe58d001c\n"
".word 0xe58d002c, 0xe8930007, 0xe28d3060, 0xe8830007\n"
".word 0xe28d2060, 0xe1a0100d, 0xe28d003c, 0xeb00ce6e\n"
".word 0xe28d3054, 0xe8930007, 0xe28d3060, 0xe8830007\n"
".word 0xe28d2060, 0xe1a0100d, 0xe28d0054, 0xeb00ce66\n"
".word 0xe28d3048, 0xe8930007, 0xe28d3060, 0xe8830007\n"
".word 0xe28d2060, 0xe1a0100d, 0xe28d0048, 0xeb00ce5e\n"
".word 0xe28d3030, 0xe8930007, 0xe28d3060, 0xe8830007\n"
".word 0xe28d2060, 0xe1a0100d, 0xe28d0030, 0xeb00ce56\n"
".word 0xe1d500fc, 0xe3a0c000, 0xe3a03000, 0xee000a10\n"
".word 0xe59f0838, 0xe58dc0cc, 0xeeb80ac0, 0xee600a0a\n"
".word 0xeeb00a6b, 0xeef40ac0, 0xeef1fa10, 0xeef00ae0\n"
".word 0xeeb04a40, 0x33a0e001, 0x23a0e000, 0xee101a90\n"
".word 0xe1510000, 0xba000003, 0xee700ac9, 0xee101a90\n"
".word 0xe1510000, 0xaafffffb, 0xee101a10, 0xe1510000\n"
".word 0xba000003, 0xee300a49, 0xee101a10, 0xe1510000\n"
".word 0xaafffffb, 0xeebc1ac4, 0xeefc1ae0, 0xeebc2ac0\n"
".word 0xe3530000, 0xee112a10, 0xee110a90, 0xee121a10\n"
".word 0xe6ff3072, 0xee033a10, 0xe6ffc070, 0xee02ca10\n"
".word 0xe6ff0071, 0xee050a90, 0xe20320ff, 0xeef84a43\n"
".word 0xe51f3a20, 0xeeb85a42, 0xe20000ff, 0xeef85a65\n"
".word 0xe20c10ff, 0xe0832202, 0xe0830200, 0xe0831201\n"
".word 0xedd22a00, 0xee344a64, 0xedd27a02, 0xee700ac5\n"
".word 0xed902a00, 0xee300a65, 0xed903a01, 0xe2800008\n"
".word 0xed911a00, 0xed918a02, 0xedd23a01, 0xee442a27\n"
".word 0xecd06a02, 0xee001a88, 0xed926a03, 0xedd11a01\n"
".word 0xee002a26, 0xedd1aa03, 0xe59dc0cc, 0xee443a06\n"
".word 0xee401aaa, 0x1ef12a62, 0xe35e0000, 0x1eb11a41\n"
".word 0xe35c0000, 0xee003a07, 0x1eb12a42, 0xe3a00000\n"
".word 0xee626aa1, 0xee235aa1, 0xee230a82, 0xee224a82\n"
".word 0xee625a21, 0xee236a21, 0xee621a83, 0xee630a83\n"
".word 0xeef12a41, 0xeeb02a40, 0xeef04a44, 0xed8d6a00\n"
".word 0xedcd5a04, 0xedcd6a09, 0xed8d5a0a, 0xee112a81\n"
".word 0xee501a01, 0xee404a81, 0xee440a01, 0xed8d2a01\n"
".word 0xedcd1a06, 0xedcd4a02, 0xedcd0a05, 0xedcd2a08\n"
".word 0xe28d303c, 0xe58d000c, 0xe58d001c, 0xe58d002c\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d003c, 0xeb00cde3, 0xe28d3054\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0054, 0xeb00cddb, 0xe28d3048\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0048, 0xeb00cdd3, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100d, 0xe28d0030, 0xeb00cdcb, 0xe1d500f2\n"
".word 0xeddd0a0f, 0xee000a10, 0xeeb80ac0, 0xee300a80\n"
".word 0xed8d0a0f, 0xe1d500f4, 0xed9d1a10, 0xee000a90\n"
".word 0xeef80ae0, 0xee710a20, 0xedcd0a10, 0xe1d500f6\n"
".word 0xeddd1a11, 0xee010a10, 0xeeb81ac1, 0xee311a81\n"
".word 0xed8d1a11, 0xe1d500f2, 0xed9d2a15, 0xee010a90\n"
".word 0xeef81ae1, 0xee721a21, 0xedcd1a15, 0xe1d500f4\n"
".word 0xeddd2a16, 0xee717ac0, 0xee020a10, 0xeeb82ac2\n"
".word 0xee322a82, 0xed8d2a16, 0xe1d500f6, 0xed9d3a17\n"
".word 0xee326a60, 0xee020a90, 0xeef82ae2, 0xee732a22\n"
".word 0xedcd2a17, 0xe1d500f2, 0xeddd3a12, 0xee726ac1\n"
".word 0xee030a10, 0xeeb83ac3, 0xee333a83, 0xed8d3a12\n"
".word 0xe1d500f4, 0xed9d4a13, 0xee337a40, 0xee030a90\n"
".word 0xeef83ae3, 0xee743a23, 0xedcd3a13, 0xe1d500f6\n"
".word 0xee338ae0, 0xee040a10, 0xeef84ac4, 0xed9d4a14\n"
".word 0xee344a24, 0xee664a87, 0xed8d4a14, 0xee345a41\n"
".word 0xe1d500f2, 0xee665a05, 0xee474ac5, 0xee275a88\n"
".word 0xee465ac8, 0xee065a47, 0xee256aa5, 0xee046aa4\n"
".word 0xee056a05, 0xeef17ac6, 0xee856aa7, 0xeec46aa7\n"
".word 0xee040a90, 0xee857a27, 0xeeb85ae4, 0xeddd4a0c\n"
".word 0xe6bf1074, 0xee744a85, 0xedcd4a0c, 0xe1d500f4\n"
".word 0xee050a10, 0xeef85ac5, 0xed9d5a0d, 0xee355a25\n"
".word 0xed8d5a0d, 0xe1d500f6, 0xee050a90, 0xe2840c12\n"
".word 0xe6bf2070, 0xe1a05002, 0xe3a0000d, 0xeef87ae5\n"
".word 0xeddd5a0e, 0xee755aa7, 0xedcd5a0e, 0xeb005f65\n"
".word 0xe59f049c, 0xe5901208, 0xe2811001, 0xe5801208\n"
".word 0xe1d81ed3, 0xe3a00003, 0xe7c1000b, 0xe1d81ed3\n"
".word 0xe59d00d8, 0xe7c14000, 0xe1d80ed3, 0xe0860080\n"
".word 0xe2800c0d, 0xe1c0afb4, 0xe1d80ed3, 0xe0860080\n"
".word 0xe2800c0e, 0xe1c050b4, 0xe5d800e3, 0xe2800001\n"
".word 0xe5c60de3, 0xe2844001, 0xeb02a577, 0xe1500004\n"
".word 0xe320f000, 0xcafffe18, 0xea000360, 0xe1d00edc\n"
".word 0xeb025538, 0xe1a04000, 0xe1d001f0, 0xe3500000\n"
".word 0x0a000003, 0xeb011a7c, 0xe3500000, 0xe320f000\n"
".word 0x0a000352, 0xe1d401f2, 0xe3500000, 0x0a000003\n"
".word 0xeb011a75, 0xe3500000, 0xe320f000, 0x1a00034b\n"
".word 0xeeb00a69, 0xeef08a4a, 0xe3a0c000, 0xe1a0b00c\n"
".word 0xed8d0a0f, 0xedcdaa10, 0xed8d0a11, 0xe1d400f8\n"
".word 0xee000a90, 0xeef80ae0, 0xedcd0a15, 0xedcdaa16\n"
".word 0xed8d0a17, 0xe1d400f8, 0xee000a90, 0xeef80ae0\n"
".word 0xedcd0a12, 0xedcdaa13, 0xe1d400fa, 0xe2600000\n"
".word 0xee000a90, 0xeef80ae0, 0xedcd0a14, 0xed8d0a0c\n"
".word 0xedcdaa0d, 0xe1d400fa, 0xe2600000, 0xee000a90\n"
".word 0xeef80ae0, 0xedcd0a0e, 0xe1d400de, 0xee000a90\n"
".word 0xe59f0368, 0xeef80ae0, 0xee600aa8, 0xeef40ac0\n"
".word 0xeef1fa10, 0xeeb08a40, 0xeeb01ae0, 0x33a0a001\n"
".word 0x23a0a000, 0xeef00a48, 0xee111a10, 0xe1510000\n"
".word 0xba000003, 0xee311a49, 0xee111a10, 0xe1510000\n"
".word 0xaafffffb, 0xee101a10, 0xe1510000, 0xba000003\n"
".word 0xee300a49, 0xee101a10, 0xe1510000, 0xaafffffb\n"
".word 0xe59f0308, 0xee101a90, 0xe1510000, 0xba000003\n"
".word 0xee700ac9, 0xee101a90, 0xe1510000, 0xaafffffb\n"
".word 0xeefc1ac1, 0xe35a0000, 0xee110a90, 0xeefc1ac0\n"
".word 0xe6ff2070, 0xee110a90, 0xeefc1ae0, 0xe6ff1070\n"
".word 0xee021a10, 0xe20110ff, 0xee110a90, 0xee012a90\n"
".word 0xeeb82a42, 0xe20220ff, 0xe6ff0070, 0xee020a90\n"
".word 0xe20030ff, 0xeef81a61, 0xe51f0f18, 0xeef83a62\n"
".word 0xee303a42, 0xe0802202, 0xe0801201, 0xed924a02\n"
".word 0xe0800203, 0xee712a61, 0xed921a00, 0xed910a00\n"
".word 0xed916a02, 0xee703ae3, 0xedd04a00, 0xed905a02\n"
".word 0xee030a06, 0xedd21a01, 0xedd25a03, 0xee021a84\n"
".word 0xed902a01, 0xee421aa5, 0xedd06a03, 0xee434a85\n"
".word 0xedd10a01, 0xed917a03, 0xee032aa6, 0xe3a00000\n"
".word 0xee430a07, 0x1eb11a41, 0xe35c0000, 0x1eb10a40\n"
".word 0xe35b0000, 0x1ef14a64, 0xee612a02, 0xee613a82\n"
".word 0xee625a20, 0xee213aa4, 0xee214a24, 0xee242aa0\n"
".word 0xee211a20, 0xee610aa0, 0xeef16a40, 0xeeb06a43\n"
".word 0xeeb05a44, 0xed8d2a04, 0xed8d1a09, 0xedcd0a0a\n"
".word 0xee126a80, 0xee532a00, 0xee035a80, 0xee443a00\n"
".word 0xedcd2a06, 0xed8d5a02, 0xedcd3a05, 0xedcd6a08\n"
".word 0xeccd5a02, 0xe58d000c, 0xe58d001c, 0xe28d303c\n"
".word 0xe58d002c, 0xe8930007, 0xe28db060, 0xe1a0a00d\n"
".word 0xe88b0007, 0xe1a0200b, 0xe1a0100a, 0xe28d003c\n"
".word 0xeb00cca9, 0xe28d3054, 0xe8930007, 0xe88b0007\n"
".word 0xe1a0200b, 0xe1a0100a, 0xe28d0054, 0xeb00cca2\n"
".word 0xe28d3048, 0xe8930007, 0xe88b0007, 0xe1a0200b\n"
".word 0xe1a0100a, 0xe28d0048, 0xeb00cc9b, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe1a0200b\n"
".word 0xe1a0100a, 0xe28d0030, 0xeb00cc93, 0xe1d400fc\n"
".word 0xe3a0e000, 0xe3a0a000, 0xee000a10, 0xe59f012c\n"
".word 0xeef80ac0, 0xeeb00a48, 0xeeb01a40, 0xee600aa8\n"
".word 0xeef40ac0, 0xeef1fa10, 0xeef00ae0, 0x33a0b001\n"
".word 0x23a0b000, 0xee101a90, 0xe1510000, 0xba000003\n"
".word 0xee700ac9, 0xee101a90, 0xe1510000, 0xaafffffb\n"
".word 0xee101a10, 0xe1510000, 0xba000003, 0xee300a49\n"
".word 0xee101a10, 0xe1510000, 0xaafffffb, 0xeefc1ac1\n"
".word 0xe35e0000, 0xee110a90, 0xeefc1ae0, 0xe6ff2070\n"
".word 0xee110a90, 0xeefc1ac0, 0xe6ff1070, 0xee021a10\n"
".word 0xe201c0ff, 0xe59f10ac, 0xee110a90, 0xee012a90\n"
".word 0xeeb82a42, 0xe20220ff, 0xe6ff0070, 0xee020a90\n"
".word 0xe0812202, 0xeef81a61, 0xe20030ff, 0xe081020c\n"
".word 0xe0811203, 0xeef83a62, 0xee303ac2, 0xedd00a01\n"
".word 0xed915a00, 0xed912a01, 0xe2811008, 0xee712a61\n"
".word 0xed921a00, 0xedd21a01, 0xe2822008, 0xee703a63\n"
".word 0xed900a00, 0xe2800008, 0xec924a02, 0xecd05a02\n"
".word 0xee021a84, 0xecd16a02, 0xee421aa4, 0xee030a25\n"
".word 0xee430a06, 0xee035aa6, 0xee032a87, 0x1eb11a41\n"
".word 0xe35b0000, 0x1eb10a40, 0xe35a0000, 0x1eb15a45\n"
".word 0xee214a82, 0xeeb16a40, 0xee613a05, 0xea000002\n"
".word 0x47800000, 0x0049f91c, 0x00407fc0, 0xee213a85\n"
".word 0xee612a02, 0xee222a20, 0xeef04a63, 0xee255a20\n"
".word 0xee211a20, 0xee610aa0, 0xe3a00000, 0xe28d303c\n"
".word 0xee444a00, 0xeef05a43, 0xee034a80, 0xed8d2a00\n"
".word 0xed8d5a04, 0xed8d1a09, 0xedcd0a0a, 0xee525a80\n"
".word 0xee532a00, 0xe28db060, 0xe1a0a00d, 0xedcd5a01\n"
".word 0xedcd2a06, 0xedcd4a02, 0xed8d4a05, 0xed8d6a08\n"
".word 0xe58d000c, 0xe58d001c, 0xe58d002c, 0xe8930007\n"
".word 0xe88b0007, 0xe1a0200b, 0xe1a0100a, 0xe28d003c\n"
".word 0xeb00cc1d, 0xe28d3054, 0xe8930007, 0xe88b0007\n"
".word 0xe1a0200b, 0xe1a0100a, 0xe28d0054, 0xeb00cc16\n"
".word 0xe28d3048, 0xe8930007, 0xe88b0007, 0xe1a0200b\n"
".word 0xe1a0100a, 0xe28d0048, 0xeb00cc0f, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe1a0200b\n"
".word 0xe1a0100a, 0xe28d0030, 0xeb00cc07, 0xe1d400f2\n"
".word 0xeddd0a0f, 0xee000a10, 0xeeb80ac0, 0xee300a80\n"
".word 0xed8d0a0f, 0xe1d400f4, 0xeddd0a10, 0xee010a10\n"
".word 0xeeb81ac1, 0xee700a81, 0xedcd0a10, 0xe1d400f6\n"
".word 0xed9d1a11, 0xee010a90, 0xeef81ae1, 0xee311a21\n"
".word 0xed8d1a11, 0xe1d400f2, 0xeddd1a15, 0xee020a10\n"
".word 0xeeb82ac2, 0xee711a82, 0xedcd1a15, 0xe1d400f4\n"
".word 0xeddd2a16, 0xee316ac0, 0xee020a10, 0xeeb82ac2\n"
".word 0xee322a82, 0xed8d2a16, 0xe1d400f6, 0xeddd2a17\n"
".word 0xee726a60, 0xee030a10, 0xeeb83ac3, 0xee722a83\n"
".word 0xedcd2a17, 0xe1d400f2, 0xed9d3a12, 0xee725ac1\n"
".word 0xee030a90, 0xeef83ae3, 0xee333a23, 0xed8d3a12\n"
".word 0xe1d400f4, 0xed9d4a13, 0xee734a40, 0xee030a90\n"
".word 0xeef83ae3, 0xee255aa4, 0xee743a23, 0xedcd3a13\n"
".word 0xe1d400f6, 0xed9d8a14, 0xee337ae0, 0xee040a10\n"
".word 0xeeb84ac4, 0xee667a07, 0xee384a04, 0xee467ae4\n"
".word 0xed8d4a14, 0xee748a41, 0xe1d400f2, 0xee040a90\n"
".word 0xee268aa8, 0xee065a68, 0xeef84ae4, 0xed9d6a0c\n"
".word 0xee058ac7, 0xee764a24, 0xee686a08, 0xedcd4a0c\n"
".word 0xee456a05, 0xee476aa7, 0xe1d400f4, 0xeddd8a0d\n"
".word 0xe59f2744, 0xeef15ae6, 0xeec56a25, 0xee050a10\n"
".word 0xeeb85ac5, 0xee877aa5, 0xee385a85, 0xed8d5a0d\n"
".word 0xe1d400f6, 0xee070a90, 0xee886a25, 0xeddd5a0e\n"
".word 0xe0860085, 0xeef87ae7, 0xee755aa7, 0xedcd5a0e\n"
".word 0xe19020f2, 0xe1d410df, 0xe3a0000b, 0xeb005da1\n"
".word 0xe51f0274, 0xe5901200, 0xe2811001, 0xe5801200\n"
".word 0xea0001ae, 0xe1d0aedc, 0xe1a0000a, 0xeb005d7a\n"
".word 0xe1a04000, 0xe1d001f0, 0xe3500000, 0x0a000003\n"
".word 0xeb0118cd, 0xe3500000, 0xe320f000, 0x0a0001a3\n"
".word 0xe1d401f2, 0xe3500000, 0x0a000003, 0xeb0118c6\n"
".word 0xe3500000, 0xe320f000, 0x1a00019c, 0xeeb00a69\n"
".word 0xe3a0e000, 0xe1a0b00e, 0xed8d0a0f, 0xedcdaa10\n"
".word 0xed8d0a11, 0xe1d400f8, 0xee000a90, 0xeef80ae0\n"
".word 0xedcd0a15, 0xedcdaa16, 0xed8d0a17, 0xe1d400f8\n"
".word 0xee000a90, 0xeef80ae0, 0xedcd0a12, 0xedcdaa13\n"
".word 0xe1d400fa, 0xe2600000, 0xee000a90, 0xeef80ae0\n"
".word 0xedcd0a14, 0xed8d0a0c, 0xedcdaa0d, 0xe1d400fa\n"
".word 0xe2600000, 0xee000a90, 0xeef80ae0, 0xedcd0a0e\n"
".word 0xe1d400de, 0xee000a90, 0xe51f0350, 0xeef80ae0\n"
".word 0xee600a8a, 0xeef40ac0, 0xeef1fa10, 0xeeb08a40\n"
".word 0xeeb01ae0, 0x33a0c001, 0x23a0c000, 0xeef00a48\n"
".word 0xee111a10, 0xe1510000, 0xba000003, 0xee311a49\n"
".word 0xee111a10, 0xe1510000, 0xaafffffb, 0xee101a10\n"
".word 0xe1510000, 0xba000003, 0xee300a49, 0xee101a10\n"
".word 0xe1510000, 0xaafffffb, 0xe51f03b0, 0xee101a90\n"
".word 0xe1510000, 0xba000003, 0xee700ac9, 0xee101a90\n"
".word 0xe1510000, 0xaafffffb, 0xeefc1ac1, 0xe35c0000\n"
".word 0xee110a90, 0xeefc1ac0, 0xe6ff2070, 0xee110a90\n"
".word 0xeefc1ae0, 0xe6ff1070, 0xee021a10, 0xe20110ff\n"
".word 0xee110a90, 0xee012a90, 0xeeb82a42, 0xe20220ff\n"
".word 0xe6ff0070, 0xee020a90, 0xe20030ff, 0xeef81a61\n"
".word 0xe51f0410, 0xeef83a62, 0xee303a42, 0xe0802202\n"
".word 0xe0801201, 0xedd24a02, 0xe0800203, 0xee712a61\n"
".word 0xed921a00, 0xed910a00, 0xedd15a02, 0xee304ae3\n"
".word 0xedd03a00, 0xed905a02, 0xee030a25, 0xed922a01\n"
".word 0xed926a03, 0xee021aa4, 0xedd01a01, 0xee022a86\n"
".word 0xedd06a03, 0xee443a05, 0xedd10a01, 0xed917a03\n"
".word 0xee441a26, 0xe3a00000, 0xee430a07, 0x1eb11a41\n"
".word 0xe35e0000, 0x1eb10a40, 0xe35b0000, 0x1ef13a63\n"
".word 0xee612a21, 0xee224a21, 0xee615aa0, 0xee223a23\n"
".word 0xee614a23, 0xee631aa0, 0xee211a20, 0xee620a20\n"
".word 0xeef16a40, 0xeeb06a43, 0xeeb05a64, 0xedcd1a04\n"
".word 0xed8d1a09, 0xedcd0a0a, 0xee126a80, 0xee532a00\n"
".word 0xee045a00, 0xee044a80, 0xedcd2a06, 0xed8d5a02\n"
".word 0xed8d4a05, 0xedcd6a08, 0xeccd5a02, 0xe58d000c\n"
".word 0xe58d001c, 0xe28d303c, 0xe58d002c, 0xe8930007\n"
".word 0xe28d3060, 0xe1a0b00d, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d003c, 0xeb00cafb, 0xe28d3054\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0054, 0xeb00caf3, 0xe28d3048\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0048, 0xeb00caeb, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0030, 0xeb00cae3, 0xe1d400fc\n"
".word 0xe3a0b000, 0xee000a10, 0xe3a00000, 0xe58d00c0\n"
".word 0xe51f0598, 0xeef80ac0, 0xeeb00a48, 0xeeb01a40\n"
".word 0xee600a8a, 0xeef40ac0, 0xeef1fa10, 0xeef00ae0\n"
".word 0x33a0e001, 0x23a0e000, 0xee101a90, 0xe1510000\n"
".word 0xba000003, 0xee700ac9, 0xee102a90, 0xe1520000\n"
".word 0xaafffffb, 0xee101a10, 0xe1510000, 0xba000003\n"
".word 0xee300a49, 0xee102a10, 0xe1520000, 0xaafffffb\n"
".word 0xeefc1ac1, 0xe35b0000, 0xee110a90, 0xeefc1ae0\n"
".word 0xe6ff2070, 0xee111a90, 0xeefc1ac0, 0xe6ff1071\n"
".word 0xee021a10, 0xe201c0ff, 0xe51f1618, 0xee113a90\n"
".word 0xee012a90, 0xeeb82a42, 0xe20220ff, 0xe6ff0073\n"
".word 0xee020a90, 0xe0812202, 0xeef81a61, 0xe20030ff\n"
".word 0xe081020c, 0xe0811203, 0xeef83a62, 0xee303ac2\n"
".word 0xed922a01, 0xedd00a01, 0xee712a61, 0xed921a00\n"
".word 0xe2822008, 0xedd11a01, 0xee304a63, 0xed900a00\n"
".word 0xe2800008, 0xecd24a02, 0xedd13a00, 0xe2811008\n"
".word 0xecd05a02, 0xee021aa4, 0xe59d00c0, 0xee022a85\n"
".word 0xecd16a02, 0xee030a25, 0xee430a06, 0xee443a26\n"
".word 0xee441a07, 0x1eb11a41, 0xe35e0000, 0x1eb10a40\n"
".word 0xe3500000, 0xe3a00000, 0x1ef13a63, 0xee612a21\n"
".word 0xee224a21, 0xee615aa0, 0xeeb16a40, 0xee223a23\n"
".word 0xee614a23, 0xee631aa0, 0xee211a20, 0xee620a20\n"
".word 0xedcd5a00, 0xeeb02a43, 0xeeb05a64, 0xedcd1a04\n"
".word 0xed8d1a09, 0xedcd0a0a, 0xee122a80, 0xee532a00\n"
".word 0xee045a00, 0xee044a80, 0xed8d2a01, 0xedcd2a06\n"
".word 0xed8d5a02, 0xed8d4a05, 0xed8d6a08, 0xe28d303c\n"
".word 0xe58d000c, 0xe58d001c, 0xe58d002c, 0xe8930007\n"
".word 0xe28d3060, 0xe1a0b00d, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d003c, 0xeb00ca6f, 0xe28d3054\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0054, 0xeb00ca67, 0xe28d3048\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0048, 0xeb00ca5f, 0xe28d3030\n"
".word 0xe8930007, 0xe28d3060, 0xe8830007, 0xe28d2060\n"
".word 0xe1a0100b, 0xe28d0030, 0xeb00ca57, 0xe1d400f2\n"
".word 0xeddd0a0f, 0xee000a10, 0xeeb80ac0, 0xee300a80\n"
".word 0xed8d0a0f, 0xe1d400f4, 0xed9d1a10, 0xee000a90\n"
".word 0xeef80ae0, 0xee710a20, 0xedcd0a10, 0xe1d400f6\n"
".word 0xeddd1a11, 0xee010a10, 0xeeb81ac1, 0xee311a81\n"
".word 0xed8d1a11, 0xe1d400f2, 0xeddd1a15, 0xee020a10\n"
".word 0xeeb82ac2, 0xee711a82, 0xedcd1a15, 0xe1d400f4\n"
".word 0xed9d2a16, 0xee718ac0, 0xee020a90, 0xeef82ae2\n"
".word 0xee322a22, 0xed8d2a16, 0xe1d400f6, 0xed9d3a17\n"
".word 0xee327a60, 0xee020a90, 0xeef82ae2, 0xee732a22\n"
".word 0xedcd2a17, 0xe1d400f2, 0xed9d3a12, 0xee328ac1\n"
".word 0xee030a90, 0xeef83ae3, 0xee333a23, 0xed8d3a12\n"
".word 0xe1d400f4, 0xeddd3a13, 0xee735a40, 0xee040a10\n"
".word 0xeeb84ac4, 0xee687a25, 0xee733a84, 0xedcd3a13\n"
".word 0xe1d400f6, 0xeddd4a14, 0xee040a10, 0xeeb84ac4\n"
".word 0xee344a84, 0xed8d4a14, 0xe1d400f2, 0xee346a41\n"
".word 0xed9d5a0c, 0xee040a90, 0xeef84ae4, 0xee676a06\n"
".word 0xee754a24, 0xee335ae0, 0xedcd4a0c, 0xe1d400f4\n"
".word 0xee486a45, 0xed9dba0d, 0xee080a10, 0xeef8bac8\n"
".word 0xee288a85, 0xee3b5a2b, 0xee487ac6, 0xee266aa6\n"
".word 0xee078a65, 0xe59f2080, 0xe6bf107a, 0xed8d5a0d\n"
".word 0xe1d400f6, 0xed9d7a0e, 0xee076aa7, 0xee050a90\n"
".word 0xe0860085, 0xeef85ae5, 0xee086a08, 0xee775a25\n"
".word 0xeef18ac6, 0xedcd5a0e, 0xe19020f2, 0xe3a0000d\n"
".word 0xee866aa8, 0xeec76aa8, 0xee887a28, 0xeb005bf1\n"
".word 0xe51f0934, 0xe5901208, 0xe2811001, 0xe5801208\n"
".word 0xe1d80ed3, 0xe2855001, 0xe1500005, 0xcafff89b\n"
".word 0xe59d20c8, 0xe1a01009, 0xe1a00007, 0xebfe8ae5\n"
".word 0xe28dd0dc, 0xecbd8b08, 0xe8bd8ff0, 0x00000e04\n"
    );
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
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

} // namespace smt4::script
