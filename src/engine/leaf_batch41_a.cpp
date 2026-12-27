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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_0016e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e468"); // 0x0016e468
extern "C" u32 __h18_call_0016e438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e438"); // 0x0016e438
extern "C" u32 __h18_call_0016e328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e328"); // 0x0016e328
extern "C" u32 __h18_call_0016e8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e8b8"); // 0x0016e8b8
extern "C" u32 __h18_call_0016e904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e904"); // 0x0016e904
extern "C" u32 __h18_call_0016e9cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e9cc"); // 0x0016e9cc
extern "C" u32 __h18_call_0016ee48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ee48"); // 0x0016ee48
extern "C" u32 __h18_call_0016ee6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ee6c"); // 0x0016ee6c
extern "C" u32 __h18_call_0016f010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f010"); // 0x0016f010
extern "C" u32 __h18_call_0016f268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f268"); // 0x0016f268
extern "C" u32 __h18_call_0016f5bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f5bc"); // 0x0016f5bc
extern "C" u32 __h18_call_0016f7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f7f4"); // 0x0016f7f4
extern "C" u32 __h18_call_0016e4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e4b8"); // 0x0016e4b8
extern "C" u32 __h18_call_0016fb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fb34"); // 0x0016fb34
extern "C" u32 __h18_call_0016fb50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fb50"); // 0x0016fb50
extern "C" u32 __h18_call_0016fb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fb98"); // 0x0016fb98
extern "C" u32 __h18_call_0016fdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fdfc"); // 0x0016fdfc
extern "C" u32 __h18_call_0016fe20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fe20"); // 0x0016fe20
extern "C" u32 __h18_call_0016fec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016fec0"); // 0x0016fec0
extern "C" u32 __h18_call_0016ffc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ffc4"); // 0x0016ffc4
extern "C" u32 __h18_call_001700cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001700cc"); // 0x001700cc
extern "C" u32 __h18_call_001701b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001701b4"); // 0x001701b4
extern "C" u32 __h18_call_00174a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a68"); // 0x00174a68
extern "C" u32 __h18_call_00174a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a38"); // 0x00174a38
extern "C" u32 __h18_call_00174928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174928"); // 0x00174928
extern "C" u32 __h18_call_00174eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174eb8"); // 0x00174eb8
extern "C" u32 __h18_call_00174f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174f04"); // 0x00174f04
extern "C" u32 __h18_call_00174fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174fcc"); // 0x00174fcc
extern "C" u32 __h18_call_00175448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175448"); // 0x00175448
extern "C" u32 __h18_call_0017546c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017546c"); // 0x0017546c
extern "C" u32 __h18_call_00175610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175610"); // 0x00175610
extern "C" u32 __h18_call_00175868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175868"); // 0x00175868
extern "C" u32 __h18_call_00175bbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175bbc"); // 0x00175bbc
extern "C" u32 __h18_call_00175df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175df4"); // 0x00175df4
extern "C" u32 __h18_call_00174ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174ab8"); // 0x00174ab8
extern "C" u32 __h18_call_00176134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00176134"); // 0x00176134
extern "C" u32 __h18_call_00176150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00176150"); // 0x00176150
extern "C" u32 __h18_call_00176198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00176198"); // 0x00176198
extern "C" u32 __h18_call_001763fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001763fc"); // 0x001763fc
extern "C" u32 __h18_call_00176420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00176420"); // 0x00176420
extern "C" u32 __h18_call_001764c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001764c0"); // 0x001764c0
extern "C" u32 __h18_call_001765c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001765c4"); // 0x001765c4
extern "C" u32 __h18_call_001766cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001766cc"); // 0x001766cc
extern "C" u32 __h18_call_001767b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001767b4"); // 0x001767b4
extern "C" u32 __h18_call_0017b068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b068"); // 0x0017b068
extern "C" u32 __h18_call_0017b038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b038"); // 0x0017b038
extern "C" u32 __h18_call_0017af28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017af28"); // 0x0017af28
extern "C" u32 __h18_call_0017b4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b4b8"); // 0x0017b4b8
extern "C" u32 __h18_call_0017b504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b504"); // 0x0017b504
extern "C" u32 __h18_call_0017b5cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b5cc"); // 0x0017b5cc
extern "C" u32 __h18_call_0017ba48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ba48"); // 0x0017ba48
extern "C" u32 __h18_call_0017ba6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ba6c"); // 0x0017ba6c
extern "C" u32 __h18_call_0017bc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017bc10"); // 0x0017bc10
extern "C" u32 __h18_call_0017be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017be68"); // 0x0017be68
extern "C" u32 __h18_call_0017c1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c1bc"); // 0x0017c1bc
extern "C" u32 __h18_call_0017c3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c3f4"); // 0x0017c3f4
extern "C" u32 __h18_call_0017b0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b0b8"); // 0x0017b0b8
extern "C" u32 __h18_call_0017c734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c734"); // 0x0017c734
extern "C" u32 __h18_call_0017c750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c750"); // 0x0017c750
extern "C" u32 __h18_call_0017c798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c798"); // 0x0017c798
extern "C" u32 __h18_call_0017c9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c9fc"); // 0x0017c9fc
extern "C" u32 __h18_call_0017ca20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ca20"); // 0x0017ca20
extern "C" u32 __h18_call_0017cac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cac0"); // 0x0017cac0
extern "C" u32 __h18_call_0017cbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cbc4"); // 0x0017cbc4
extern "C" u32 __h18_call_0017cccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cccc"); // 0x0017cccc
extern "C" u32 __h18_call_0017cdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cdb4"); // 0x0017cdb4
extern "C" u32 __h18_call_0012fdc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012fdc4"); // 0x0012fdc4
extern "C" u32 __h18_call_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170"); // 0x002bb170
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_00347b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00347b80"); // 0x00347b80
extern "C" u32 __h18_call_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04"); // 0x002a7f04
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_0023b5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023b5f8"); // 0x0023b5f8


extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028c8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028c8d0"); // 0x0028c8d0
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4


extern "C" u32 __h18_call_0013a234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a234"); // 0x0013a234
extern "C" u32 __h18_call_00140910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140910"); // 0x00140910
extern "C" u32 __h18_call_00146f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146f1c"); // 0x00146f1c
extern "C" u32 __h18_call_002a8978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8978"); // 0x002a8978
extern "C" u32 __h18_call_002aedcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aedcc"); // 0x002aedcc
extern "C" u32 __h18_call_002aef6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aef6c"); // 0x002aef6c
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84


extern "C" u32 __h18_call_001db550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db550"); // 0x001db550
extern "C" u32 __h18_call_0024a9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024a9d4"); // 0x0024a9d4
extern "C" u32 __h18_call_002b8b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8b44"); // 0x002b8b44
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002e3820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e3820"); // 0x002e3820
extern "C" u32 __h18_call_0030ed48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030ed48"); // 0x0030ed48
extern "C" u32 __h18_call_00330068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00330068"); // 0x00330068


extern "C" u32 __h18_call_00230790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230790"); // 0x00230790
extern "C" u32 __h18_call_00233804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233804"); // 0x00233804
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8"); // 0x002339e8
extern "C" u32 __h18_call_002342b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002342b8"); // 0x002342b8
extern "C" u32 __h18_call_0023a24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a24c"); // 0x0023a24c
extern "C" u32 __h18_call_002a140c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a140c"); // 0x002a140c
extern "C" u32 __h18_call_002a14a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a14a0"); // 0x002a14a0
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1ac8"); // 0x002a1ac8
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac34"); // 0x002bac34
extern "C" u32 __h18_call_0038b638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038b638"); // 0x0038b638


extern "C" u32 __h18_call_00128b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128b54"); // 0x00128b54
extern "C" u32 __h18_call_00129af4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129af4"); // 0x00129af4
extern "C" u32 __h18_call_00139014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139014"); // 0x00139014
extern "C" u32 __h18_call_0014fce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fce8"); // 0x0014fce8
extern "C" u32 __h18_call_0014feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014feac"); // 0x0014feac
extern "C" u32 __h18_call_0015eb60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015eb60"); // 0x0015eb60
extern "C" u32 __h18_call_0024f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f15c"); // 0x0024f15c
extern "C" u32 __h18_call_00275c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275c2c"); // 0x00275c2c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb410"); // 0x002bb410
extern "C" u32 __h18_call_002bb420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb420"); // 0x002bb420
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb4c0"); // 0x002bb4c0
extern "C" u32 __h18_call_002bb4d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb4d4"); // 0x002bb4d4
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bb7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7c4"); // 0x002bb7c4
extern "C" u32 __h18_call_002bb804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb804"); // 0x002bb804
extern "C" u32 __h18_call_002bb88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb88c"); // 0x002bb88c
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5624"); // 0x002c5624
extern "C" u32 __h18_call_002c57c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c57c4"); // 0x002c57c4
extern "C" u32 __h18_call_003522ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522ec"); // 0x003522ec
extern "C" u32 __h18_call_0035249c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035249c"); // 0x0035249c


extern "C" u32 __h18_call_00207d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00207d84"); // 0x00207d84
extern "C" u32 __h18_call_00220c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220c10"); // 0x00220c10
extern "C" u32 __h18_call_002273bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002273bc"); // 0x002273bc
extern "C" u32 __h18_call_002273f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002273f0"); // 0x002273f0
extern "C" u32 __h18_call_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc"); // 0x002358dc
extern "C" u32 __h18_call_0024c62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c62c"); // 0x0024c62c
extern "C" u32 __h18_call_002546ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002546ec"); // 0x002546ec
extern "C" u32 __h18_call_00257614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257614"); // 0x00257614
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_00269768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269768"); // 0x00269768
extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002857e4"); // 0x002857e4
extern "C" u32 __h18_call_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028cbd0"); // 0x0028cbd0
extern "C" u32 __h18_call_0028d838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d838"); // 0x0028d838
extern "C" u32 __h18_call_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8"); // 0x002954b8
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a4600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a4600"); // 0x002a4600
extern "C" u32 __h18_call_002a462c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a462c"); // 0x002a462c
extern "C" u32 __h18_call_002ae6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdLoadFile_func_002ae6c8"); // 0x002ae6c8
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002cc1f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cc1f4"); // 0x002cc1f4
extern "C" u32 __h18_call_003f6f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f6f90"); // 0x003f6f90


extern "C" u32 __h18_call_0026f9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f9f4"); // 0x0026f9f4
extern "C" u32 __h18_call_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70"); // 0x0026fa70
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c5918"); // 0x002c5918
extern "C" u32 __h18_call_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5948"); // 0x002c5948
extern "C" u32 __h18_call_002e17a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e17a8"); // 0x002e17a8


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_00290374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290374"); // 0x00290374
extern "C" u32 __h18_call_00290410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290410"); // 0x00290410
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84ec"); // 0x002a84ec


extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_002497d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002497d0"); // 0x002497d0
extern "C" u32 __h18_call_0024f07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f07c"); // 0x0024f07c
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_002b5c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b5c2c"); // 0x002b5c2c
extern "C" u32 __h18_call_00357c34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357c34"); // 0x00357c34
extern "C" u32 __h18_call_00359c28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359c28"); // 0x00359c28
extern "C" u32 __h18_call_00359c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00359c9c"); // 0x00359c9c
extern "C" u32 __h18_call_00359ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359ef8"); // 0x00359ef8
extern "C" u32 __h18_call_0035a154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a154"); // 0x0035a154


extern "C" u32 __h18_call_00150ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150ea0"); // 0x00150ea0
extern "C" u32 __h18_call_0021e8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e8d0"); // 0x0021e8d0
extern "C" u32 __h18_call_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a4d8"); // 0x0022a4d8
extern "C" u32 __h18_call_0022a5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5d8"); // 0x0022a5d8
extern "C" u32 __h18_call_00235924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235924"); // 0x00235924
extern "C" u32 __h18_call_00250368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250368"); // 0x00250368
extern "C" u32 __h18_call_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c"); // 0x0025036c
extern "C" u32 __h18_call_0025a318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a318"); // 0x0025a318
extern "C" u32 __h18_call_00275a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a18"); // 0x00275a18
extern "C" u32 __h18_call_00275e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e38"); // 0x00275e38
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002d1c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d1c1c"); // 0x002d1c1c
extern "C" u32 __h18_call_002e706c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e706c"); // 0x002e706c
extern "C" u32 __h18_call_002f2a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2a5c"); // 0x002f2a5c
extern "C" u32 __h18_call_002f2e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2e3c"); // 0x002f2e3c
extern "C" u32 __h18_call_0037f7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f7e0"); // 0x0037f7e0
extern "C" u32 __h18_call_003d8acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d8acc"); // 0x003d8acc


extern "C" u32 __h18_call_00238e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238e40"); // 0x00238e40
extern "C" u32 __h18_call_00358fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358fa4"); // 0x00358fa4



extern "C" u32 __h18_call_0010ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ec3c"); // 0x0010ec3c
extern "C" u32 __h18_call_0011d00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d00c"); // 0x0011d00c
extern "C" u32 __h18_call_0011d0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d0b4"); // 0x0011d0b4
extern "C" u32 __h18_call_0011d0d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d0d4"); // 0x0011d0d4
extern "C" u32 __h18_call_0011d12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d12c"); // 0x0011d12c
extern "C" u32 __h18_call_0011d270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d270"); // 0x0011d270
extern "C" u32 __h18_call_0011d280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d280"); // 0x0011d280
extern "C" u32 __h18_call_0011d2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d2cc"); // 0x0011d2cc
extern "C" u32 __h18_call_0011d31c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d31c"); // 0x0011d31c
extern "C" u32 __h18_call_0011d564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d564"); // 0x0011d564
extern "C" u32 __h18_call_0011d5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d5b4"); // 0x0011d5b4
extern "C" u32 __h18_call_0011d854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d854"); // 0x0011d854
extern "C" u32 __h18_call_0011d8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d8c4"); // 0x0011d8c4
extern "C" u32 __h18_call_001295e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001295e4"); // 0x001295e4
extern "C" u32 __h18_call_0013728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013728c"); // 0x0013728c
extern "C" u32 __h18_call_00141940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141940"); // 0x00141940
extern "C" u32 __h18_call_001457b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001457b8"); // 0x001457b8
extern "C" u32 __h18_call_001458a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001458a8"); // 0x001458a8
extern "C" u32 __h18_call_0014c3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c3ac"); // 0x0014c3ac
extern "C" u32 __h18_call_0014cf00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014cf00"); // 0x0014cf00
extern "C" u32 __h18_call_0014cf30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014cf30"); // 0x0014cf30
extern "C" u32 __h18_call_0014cfa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014cfa4"); // 0x0014cfa4
extern "C" u32 __h18_call_0014d2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d2a8"); // 0x0014d2a8
extern "C" u32 __h18_call_00150e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150e38"); // 0x00150e38
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_0015616c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015616c"); // 0x0015616c
extern "C" u32 __h18_call_0018a004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0018a004"); // 0x0018a004
extern "C" u32 __h18_call_001a1000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a1000"); // 0x001a1000
extern "C" u32 __h18_call_001ab8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ab8ac"); // 0x001ab8ac
extern "C" u32 __h18_call_001dd828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001dd828"); // 0x001dd828
extern "C" u32 __h18_call_001ed164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed164"); // 0x001ed164
extern "C" u32 __h18_call_001edfb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001edfb4"); // 0x001edfb4
extern "C" u32 __h18_call_001ff988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ff988"); // 0x001ff988
extern "C" u32 __h18_call_0022a210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022a210"); // 0x0022a210
extern "C" u32 __h18_call_0022a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022a2b0"); // 0x0022a2b0
extern "C" u32 __h18_call_0022a458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022a458"); // 0x0022a458
extern "C" u32 __h18_call_00233ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233ac0"); // 0x00233ac0
extern "C" u32 __h18_call_00234278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234278"); // 0x00234278
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_002396f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002396f8"); // 0x002396f8
extern "C" u32 __h18_call_0023cccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cccc"); // 0x0023cccc
extern "C" u32 __h18_call_0023cd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cd20"); // 0x0023cd20
extern "C" u32 __h18_call_0023d460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023d460"); // 0x0023d460
extern "C" u32 __h18_call_0023f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f554"); // 0x0023f554
extern "C" u32 __h18_call_00247214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247214"); // 0x00247214
extern "C" u32 __h18_call_0024ac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac10"); // 0x0024ac10
extern "C" u32 __h18_call_0024ac48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac48"); // 0x0024ac48
extern "C" u32 __h18_call_0024ac80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac80"); // 0x0024ac80
extern "C" u32 __h18_call_0024acb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024acb8"); // 0x0024acb8
extern "C" u32 __h18_call_0024acf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024acf0"); // 0x0024acf0
extern "C" u32 __h18_call_0024ada8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ada8"); // 0x0024ada8
extern "C" u32 __h18_call_0024df5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024df5c"); // 0x0024df5c
extern "C" u32 __h18_call_0024df94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024df94"); // 0x0024df94
extern "C" u32 __h18_call_0024dfa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024dfa4"); // 0x0024dfa4
extern "C" u32 __h18_call_00250368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250368"); // 0x00250368
extern "C" u32 __h18_call_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c"); // 0x0025036c
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002573ec"); // 0x002573ec
extern "C" u32 __h18_call_00258e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusCamera_Init"); // 0x00258e38
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_00263720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263720"); // 0x00263720
extern "C" u32 __h18_call_00263778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00263778"); // 0x00263778
extern "C" u32 __h18_call_00263ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263ee4"); // 0x00263ee4
extern "C" u32 __h18_call_00269614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269614"); // 0x00269614
extern "C" u32 __h18_call_00269644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269644"); // 0x00269644
extern "C" u32 __h18_call_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026f0d8"); // 0x0026f0d8
extern "C" u32 __h18_call_0027b8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b8cc"); // 0x0027b8cc
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0027ec30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027ec30"); // 0x0027ec30
extern "C" u32 __h18_call_0027ec98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027ec98"); // 0x0027ec98
extern "C" u32 __h18_call_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0"); // 0x0027eda0
extern "C" u32 __h18_call_00284aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00284aa8"); // 0x00284aa8
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002891c8"); // 0x002891c8
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289fdc"); // 0x00289fdc
extern "C" u32 __h18_call_0028a04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a04c"); // 0x0028a04c
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294a64"); // 0x00294a64
extern "C" u32 __h18_call_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294a98"); // 0x00294a98
extern "C" u32 __h18_call_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294ad8"); // 0x00294ad8
extern "C" u32 __h18_call_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc"); // 0x00295cbc
extern "C" u32 __h18_call_00295f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f90"); // 0x00295f90
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00297c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297c9c"); // 0x00297c9c
extern "C" u32 __h18_call_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029960c"); // 0x0029960c
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a4db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4db4"); // 0x002a4db4
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7dd8"); // 0x002a7dd8
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002a88dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a88dc"); // 0x002a88dc
extern "C" u32 __h18_call_002a8948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8948"); // 0x002a8948
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002aeb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aeb78"); // 0x002aeb78
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7af0"); // 0x002b7af0
extern "C" u32 __h18_call_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b34"); // 0x002b7b34
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002bb420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb420"); // 0x002bb420
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_002bb450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb450"); // 0x002bb450
extern "C" u32 __h18_call_002bb460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb460"); // 0x002bb460
extern "C" u32 __h18_call_002bb470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb470"); // 0x002bb470
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7b0"); // 0x002bb7b0
extern "C" u32 __h18_call_002bb9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb9c8"); // 0x002bb9c8
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd94"); // 0x002bcd94
extern "C" u32 __h18_call_002bcdf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcdf8"); // 0x002bcdf8
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd48c"); // 0x002bd48c
extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdc08"); // 0x002bdc08
extern "C" u32 __h18_call_002bdd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bdd20"); // 0x002bdd20
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf798"); // 0x002bf798
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1ca0"); // 0x002c1ca0
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c1de4"); // 0x002c1de4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c522c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c522c"); // 0x002c522c
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002cbf38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbf38"); // 0x002cbf38
extern "C" u32 __h18_call_002df584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df584"); // 0x002df584
extern "C" u32 __h18_call_002e706c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e706c"); // 0x002e706c
extern "C" u32 __h18_call_002f2a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2a5c"); // 0x002f2a5c
extern "C" u32 __h18_call_002f2e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f2e3c"); // 0x002f2e3c
extern "C" u32 __h18_call_00308c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00308c58"); // 0x00308c58
extern "C" u32 __h18_call_0032c94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032c94c"); // 0x0032c94c
extern "C" u32 __h18_call_00385e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00385e68"); // 0x00385e68
extern "C" u32 __h18_call_003c211c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c211c"); // 0x003c211c
extern "C" u32 __h18_call_003d88cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d88cc"); // 0x003d88cc


// Batch 41 A: Capstone-validated ARM instruction coverage with explicit unconditional returns.
// Raw halfwords preserve every code and bounded trailing-data byte exactly.
// DECOMP_FUNC(0x0017f93c, 280)
// 54 ARM instructions through pop {r4, r5, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0017f93c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("motouchiTest_func_0017f93c");
extern "C" u32 __h18_lift_0017f93c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r12 = 0xde1u;
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r0);
    r3 = 0x424f5854u;
    _cfg_wr32((r4 + 0x4u), r12);
    _cfg_wr32((r4 + 0x8u), r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (!C || Z) { goto L_0017fa0c; }
L_0017f96c:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_0017f9fc; }
    r0 = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r1 + 0x24u));
    r0 = (0x0u) - (r0);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r1 + 0x40u));
    _cfg_wr32((r4 + 0x28u), r0);
    { u32 _a = (r1 + 0x44u); u32 _wb = (r1 + 0x44u); r0 = _cfg_rd32(_a); r1 = _wb; }
    r5 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0017fa0c; }
    r1 = 0x377u;
    r0 = (0x17f9c4u) + (0x5cu);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x80u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd32((r4 + 0x28u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    r2 = _cfg_rd32((r4 + 0x28u));
    sp = (sp) + (0xcu);
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002c5ff4(r0, r1, r2, r3);
L_0017f9fc:;
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (C && !Z) { goto L_0017f96c; }
L_0017fa0c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a5930, 280)
// 68 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002a5930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a5930");
extern "C" u32 __h18_lift_002a5930(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r6 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0x80u), s[0]);
    if (N == V) { r0 = _cfg_rd32((r5 + 0x68u)); }
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002a5a38; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a5a38; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x150u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5a38; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x154u));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r4 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5a38; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r5 + 0x64u));
    r2 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    s[0] = 0x0u;
    _cfg_wr32((r5 + 0x6cu), r6);
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002a5a38; }
    r0 = _cfg_rd32((r5 + 0x68u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a5a00; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x150u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5a00; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x154u));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x48u)); }
L_002a5a00:;
    r1 = (r4) + (0x44u);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[0]; }
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    s[2] = s[16];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
L_002a5a38:;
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

// DECOMP_FUNC(0x00359f04, 280)
// 66 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00359f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00359f04");
extern "C" u32 __h18_lift_00359f04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_logic_f((r2) & (0x3u), N, Z);
    r4 = r0;
    if (!Z) { r0 = 0xc8a10bf2u; }
    sp = (sp) - (0x18u);
    r6 = r1;
    r5 = r2;
    if (!Z) { goto L_00359ff8; }
    r0 = 0xc8e10be9u;
    r1 = (r5) + (0x70u);
    (void)_cfg_sub_f(r1, 0x19000u, N, Z, C, V);
    if (C && !Z) { goto L_00359ff8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359ff8; }
    (void)_cfg_sub_f(r5, 0x18000u, N, Z, C, V);
    if (C && !Z) { goto L_00359ff8; }
    r0 = sp;
    r0 = __h18_call_00263720(r0, r1, r2, r3);
    r7 = (sp) + (0x8u);
    r8 = sp;
    r1 = (r4) + (0x20u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r8;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r1 = (r4) + (0x20u);
    r0 = r7;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x131u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035a000; }
    r0 = sp;
    r0 = __h18_call_002396f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a000; }
    r0 = (r4) + (0x134u);
    r2 = 0x70u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = 0x130u;
    _cfg_wr32((r4 + 0xcu), r5);
    r0 = _cfg_rd8s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_00359fe0; }
L_00359fb8:;
    r3 = (r1) + ((r1 << 1u));
    r2 = (r2) + (0x8u);
    r3 = (r4) + ((r3 << 2u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x74u));
    r1 = (r1) + (0x1u);
    r3 = (r3) + (0x3u);
    r3 = (r3) & ~(0x3u);
    r2 = (r2) + (r3);
    if (!Z) { goto L_00359fb8; }
L_00359fe0:;
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = (r2) + (0x20u);
    r4 = (r4) + (0x4u);
    r0 = (r0) + (r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x0u;
L_00359ff8:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035a000:;
    sp = (sp) + (0x18u);
    r0 = 0xc8810beau;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038fe40, 280)
// 69 ARM instructions through pop {r4, r5, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0038fe40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038fe40");
extern "C" u32 __h18_lift_0038fe40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x14u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_00234278(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r5 = (r4) + (0x1000u);
    r5 = (r5) + (0x1b0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038fec8; }
    r0 = (r4) + (0x1000u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x5f0u);
    if (Z) { goto L_0038fef8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0038fec0; }
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038fec0; }
    r0 = r5;
    r0 = __h18_call_0027eda0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r5 = 0x0u;
    r1 = 0xfu;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038fec0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_0038fec0:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0038fec8:;
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x67u;
    r0 = r5;
    r0 = __h18_call_0027ec98(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x3u;
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    goto L_0038ff48;
L_0038fef8:;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0038fec0; }
    r0 = 0x10u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0038fec0; }
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_0027ec30(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (~(0x0u));
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = 0x2u;
L_0038ff48:;
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012d120, 284)
// 64 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0012d120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d120");
extern "C" u32 __h18_lift_0012d120(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r6 = r0;
    r4 = 0x0u;
    r0 = r5;
    r3 = _cfg_rd32((r1 + 0x8u));
    r2 = 0x4u;
    r1 = 0x1cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x1cu;
    r3 = r1;
L_0012d16c:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr8(r3, r4);
    r3 = (r3 + 0x1u);
    if (!Z) { goto L_0012d16c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012d19c; }
    _cfg_wr32(r1, r4);
    _cfg_wr32((r1 + 0x4u), r4);
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x10u), r4);
    _cfg_wr32((r1 + 0x14u), r4);
    _cfg_wr32((r1 + 0x18u), r4);
L_0012d19c:;
    r0 = 0x40000000u;
    _cfg_wr32(r1, r0);
    r0 = 0x410568u;
    r2 = 0x47328cu;
    r3 = (r1) + (0x14u);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x41056cu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = 0x410574u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0xcu), r0);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x410578u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012d21c; }
    _cfg_wr32((r0 + 0x4u), r5);
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x8u), r4);
    s[0] = 0x3f000000u;
    _cfg_wr8((r0 + 0x9u), r2);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    r2 = 0x421194u;
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32(r0, r2);
L_0012d21c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024b874, 284)
// 68 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0024b874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024b874");
extern "C" u32 __h18_lift_0024b874(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r1;
    r6 = r3;
    r3 = _cfg_rd32((r1 + 0xb8u));
    r5 = r0;
    r7 = r2;
    r0 = (r4) + (0x2cu);
    r1 = (r1) + (0x50u);
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r0);
    r2 = _cfg_rd32((r4 + 0xb8u));
    r1 = r7;
    r0 = (r4) + (0x60u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x18u), s[0]);
    r0 = _cfg_rd8((r4 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0024b8d0; }
    r2 = _cfg_rd32((r4 + 0xb8u));
    r1 = r7;
    r0 = (r4) + (0x8cu);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    goto L_0024b97c;
L_0024b8d0:;
    r4 = 0x4ea81cu;
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_00207d84(r0, r1, r2, r3);
    r0 = (r4) + (0x100u);
    r1 = (r4) + (0x110u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x10cu));
    _cfg_wr32((r4 + 0x11cu), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r4) + (0x100u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_00207d84(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x100u));
    s[1] = _cfg_rd32((r4 + 0x110u));
    s[2] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x104u));
    s[1] = _cfg_rd32((r4 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x108u));
    s[1] = _cfg_rd32((r4 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x10cu));
    s[1] = _cfg_rd32((r4 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10cu), s[0]);
    s[1] = _cfg_rd32((r4 + 0x100u));
    s[0] = _cfg_rd32((r4 + 0x104u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[0], s[2], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { _cfg_wr32((r5 + 0x1cu), s[2]); }
    if (Z) { goto L_0024b980; }
    r0 = __h18_call_0024c62c(r0, r1, r2, r3);
    s[1] = 0x3cc90fdbu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_0024b97c:;
    _cfg_wr32((r5 + 0x1cu), s[0]);
L_0024b980:;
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

// DECOMP_FUNC(0x002667b0, 284)
// 64 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_002667b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002667b0");
extern "C" u32 __h18_lift_002667b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x40u);
    r0 = __h18_call_00297c9c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0027b8cc(r0, r1, r2, r3);
    r0 = __h18_call_00284aa8(r0, r1, r2, r3);
    r0 = 0x447060u;
    r4 = _cfg_rd32(r0);
    r0 = 0x261u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002668a4; }
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { goto L_002668a4; }
    r6 = 0x447358u;
    r4 = 0x0u;
    s[16] = 0x0u;
    s[18] = 0x43960000u;
    s[17] = 0x447a0000u;
    r5 = r4;
    r7 = (~(0x0u));
    r8 = 0x27u;
L_00266818:;
    r0 = (r4) + ((r4 << 1u));
    r2 = (sp) + (0x30u);
    r0 = (r6) + ((r0 << 3u));
    s[3] = s[18];
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x2cu), r5);
    s[6] = s[16];
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x38u), r5);
    _cfg_wr32((sp + 0x1cu), r5);
    _cfg_wr32((sp + 0x20u), r5);
    _cfg_wr32((sp + 0x24u), r5);
    _cfg_wr32((sp + 0x28u), r5);
    r1 = _cfg_rd32((r0 + 0x14u));
    s[5] = s[3];
    s[4] = s[17];
    r1 = (r1) & (0xffu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = 0x3cu;
    _cfg_wr32((sp + 0x14u), r5);
    _cfg_wr32((sp + 0x18u), r5);
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r1 = (r1) & (0xffu);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = 0x0u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r1;
    r2 = 0x404460u;
    r0 = __h18_call_00263ee4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (!C) { goto L_00266818; }
L_002668a4:;
    sp = (sp) + (0x40u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a84ec, 284)
// 70 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84ec");
extern "C" u32 __h18_lift_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (0x10u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (0x10u);
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[12] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[14] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[15] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[6]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[14]) * _cfg_f32(s[8])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) - (_cfg_f32(s[15]) * _cfg_f32(s[5])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    s[15] = 0x3f800000u;
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[12]));
    r2 = s[10];
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[15] = _cfg_u32(_cfg_f32(s[15]) / _cfg_f32(s[10]));
    s[16] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[17] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[19] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[8]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[8]));
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[22] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[23] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[24] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[7]) * _cfg_f32(s[5])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) - (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) - (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) - (_cfg_f32(s[6]) * _cfg_f32(s[5])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) - (_cfg_f32(s[6]) * _cfg_f32(s[2])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) - (_cfg_f32(s[6]) * _cfg_f32(s[4])));
    s[23] = _cfg_u32(_cfg_f32(s[23]) - (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[24] = _cfg_u32(_cfg_f32(s[24]) - (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[15]));
    s[1] = _cfg_u32(-(_cfg_f32(s[17]) * _cfg_f32(s[15])));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[15]));
    s[4] = _cfg_u32(-(_cfg_f32(s[19]) * _cfg_f32(s[15])));
    s[5] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[15]));
    s[6] = _cfg_u32(-(_cfg_f32(s[21]) * _cfg_f32(s[15])));
    s[8] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[15]));
    s[12] = _cfg_rd32((r1 - 0x14u));
    s[9] = _cfg_u32(-(_cfg_f32(s[23]) * _cfg_f32(s[15])));
    s[10] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[15]));
    s[3] = _cfg_u32(-(_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[13] = _cfg_rd32((r1 - 0x4u));
    s[7] = _cfg_u32(-(_cfg_f32(s[4]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(-(_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[14] = _cfg_rd32((r1 + 0xcu));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[9]) * _cfg_f32(s[13])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[10]) * _cfg_f32(s[14])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f5cac, 284)
// 70 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_003f5cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f5cac");
extern "C" u32 __h18_lift_003f5cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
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
    r6 = r1;
    r7 = r0;
    r5 = r2;
    r9 = 0x44e930u;
    r1 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003f5d50; }
    r0 = 0x18u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003f5d50; }
    r0 = 0x1d0u;
    r1 = _cfg_rd32(r9);
    r8 = (r5) * (r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_003f5d40; }
    r1 = r8;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (Z || (N != V)) { goto L_003f5da4; }
    r0 = (r5) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    r3 = 0x1ccu;
    r2 = (((r5 << 1u)) >= 32u ? 0u : ((r2) << (((r5 << 1u)) & 31u)));
    if (!Z) { goto L_003f5d60; }
    goto L_003f5d54;
L_003f5d40:;
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
L_003f5d50:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003f5d54:;
    r12 = _cfg_rd32(r4);
    r1 = 0x1u;
    _cfg_wr32((r12 + 0x1ccu), r2);
L_003f5d60:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003f5da4; }
L_003f5d68:;
    r8 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd32(r4);
    r8 = ((r1 << 5u)) - (r8);
    r1 = (r1) + (0x1u);
    r8 = (r3) + ((r8 << 4u));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r12 + r8), r2);
    r8 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd32(r4);
    r8 = ((r1 << 5u)) - (r8);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r8 = (r3) + ((r8 << 4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r12 + r8), r2);
    if (N != V) { goto L_003f5d68; }
L_003f5da4:;
    _cfg_wr32((r4 + 0x4u), r9);
    _cfg_wr32((r4 + 0x8u), r9);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0xcu), r9);
    r0 = 0x1u;
    _cfg_wr32(r7, r4);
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

// DECOMP_FUNC(0x0010fca0, 288)
// 61 ARM instructions through pop {r4, r5, pc}; trailing data: 44 bytes.
extern "C" u32 __h18_lift_0010fca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010fca0");
extern "C" u32 __h18_lift_0010fca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x2cu);
    r4 = 0x0u;
    r0 = 0x420870u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0xcu), r4);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    r2 = _cfg_rd32(r0);
    r1 = (0x10fcd0u) + (0xc8u);
    r5 = sp;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r2 - 0x30u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + r2), r0);
    r2 = 0x1u;
    r0 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0xcu), r4);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0010fd60; }
    r0 = (r5) + (0x4u);
    r1 = (sp) + (0x20u);
    r0 = __h18_call_002bb88c(r0, r1, r2, r3);
    r1 = 0x10fd18u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) ^ (0x4u);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0010fd60; }
    r2 = (sp) + (0x1cu);
    r3 = 0x4u;
    r0 = (r5) + (0x4u);
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x1cu), r4);
    r0 = __h18_call_002bb804(r0, r1, r2, r3);
    r1 = 0x10fd50u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0010fd78; }
L_0010fd60:;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002bb7c4(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0010fd78:;
    r4 = _cfg_rd32((sp + 0x1cu));
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002bb7c4(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273958, 288)
// 59 ARM instructions through pop {r4, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_00273958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273958");
extern "C" u32 __h18_lift_00273958(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027398c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002739b8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002739f8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00273a40; }
    goto L_00273a3c;
L_0027398c:;
    r2 = 0x0u;
    r1 = (r4) + (0xcu);
    r0 = (0x27399cu) + (0xa8u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0x10u);
    r0 = (0x2739acu) + (0xb0u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_002739f0;
L_002739b8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273a3c; }
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273a3c; }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x2u;
L_002739f0:;
    _cfg_wr32(r4, r0);
    goto L_00273a3c;
L_002739f8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00273a3c; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00290410(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00290374(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = 0x4u;
    _cfg_wr32(r4, r0);
L_00273a3c:;
    r0 = 0x0u;
L_00273a40:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fbfcc, 288)
// 71 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002fbfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002fbfcc");
extern "C" u32 __h18_lift_002fbfcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x1e4u);
    r2 = r0;
    r1 = r0;
    _cfg_wr32((r4 + 0x5e4u), r0);
L_002fbfec:;
    r3 = (r4) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    r12 = (r4) + ((r2 << 2u));
    _cfg_wr32((r3 + 0x594u), r0);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x594u), r0);
    if (N != V) { goto L_002fbfec; }
    r0 = _cfg_rd8((r4 + 0x5u));
    r8 = 0x432cf8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_002fc07c; }
L_002fc028:;
    r1 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_002fc06c; }
    r2 = (r1) + ((r1 << 3u));
    r1 = (r0) + ((r0 << 3u));
    r2 = (r8) + ((r2 << 2u));
    r1 = (r8) + ((r1 << 2u));
    r2 = _cfg_rd8s((r2 + 0x4u));
    r3 = _cfg_rd8s((r1 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_002fc06c; }
    r2 = _cfg_rd32((r4 + 0x5e4u));
    r2 = (r4) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x594u), r1);
    r1 = _cfg_rd32(r6);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r6, r1);
L_002fc06c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { goto L_002fc028; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002fc07c:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_002fc0d8; }
    r0 = (r0) + ((r0 << 3u));
    r1 = (r5) + ((r5 << 3u));
    r0 = (r8) + ((r0 << 2u));
    r7 = (r8) + ((r1 << 2u));
    r0 = _cfg_rd8s((r0 + 0x4u));
    r1 = _cfg_rd8s((r7 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002fc0d8; }
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002fc0c0; }
    r0 = __h18_call_00263778(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fc0d8; }
L_002fc0c0:;
    r0 = _cfg_rd32((r4 + 0x5e4u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x594u), r7);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
L_002fc0d8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x14u, N, Z, C, V);
    if (!C) { goto L_002fc07c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f9a4, 292)
// 66 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0014f9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f9a4");
extern "C" u32 __h18_lift_0014f9a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r8 = r1;
    r1 = (sp) + (0x48u);
    r4 = r0;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r9 = r2;
    r1 = _cfg_rd8((r4 + 0xcu));
    r6 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x820abf9u; }
    if (!Z) { goto L_0014faa4; }
    r5 = (r3) + (r0);
    r0 = __h18_call_002bb420(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014f9ec; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r10 = 0x5109d500u; }
L_0014f9ec:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r1 = 0x4u;
    _cfg_wr32((sp + 0x10u), r1);
    r1 = 0x1558e8u;
    r3 = (sp) + (0x1cu);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x14u), r1);
    r1 = 0x152508u;
    r2 = 0x155fd0u;
    r0 = (r4) + (0x10u);
    _cfg_wr32((sp + 0x18u), r1);
    r1 = 0x1524fcu;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = (sp) + (0x20u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = (sp) + (0x10u);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r0, 0x600000u, N, Z, C, V);
    if (Z) { goto L_0014fa54; }
    r1 = (((r5 >> 31u)) >= 32u ? 0u : ((r1) >> (((r5 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0014fa54:;
    r0 = (r5) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { _cfg_wr32((r4 + 0x3cu), r0); }
    if (N != V) { goto L_0014faa0; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x20u), r7);
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = (r4) + (0x24u);
    r1 = 0x4e8510u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    _cfg_wr8(r1, r0);
    r0 = 0x0u;
    r1 = r0;
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x30u), r6);
L_0014faa0:;
    r0 = r5;
L_0014faa4:;
    sp = (sp) + (0x28u);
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

// DECOMP_FUNC(0x0015e1a4, 292)
// 64 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_0015e1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e1a4");
extern "C" u32 __h18_lift_0015e1a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x4u));
    lr = 0x409c6a7fu;
    s[0] = 0x409c6a7fu;
    s[1] = r0;
    s[2] = 0x3e517e1du;
    r2 = (r4) + (0x30u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r5 = s[1];
    (void)_cfg_sub_f(r5, lr, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = r0; }
    r5 = (r4) + (0xf0u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r2 = (r2 << 2u);
    r3 = (r3 << 2u);
    if (!Z && (N == V)) { s[1] = _cfg_u32(static_cast<float>(s[1])); }
    if (Z || (N != V)) { s[1] = s[0]; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    s[1] = r1;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r0 << 7u);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r5 = s[1];
    (void)_cfg_sub_f(r5, lr, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = r1; }
    r5 = _cfg_rd32((r4 + 0x28u));
    lr = (r12 << 2u);
    r12 = (r5) + (0x1fu);
    r12 = (r12) & ~(0x1fu);
    if (!Z && (N == V)) { s[0] = _cfg_u32(static_cast<float>(s[0])); }
    _cfg_wr32((r4 + 0x3cu), r12);
    r12 = (r12) + (r0);
    _cfg_wr32((r4 + 0x4cu), r12);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    r1 = (r1) + ((r1 << 2u));
    r1 = (r1 << 7u);
    r12 = (r12) + (r1);
    _cfg_wr32((r4 + 0x5cu), r12);
    r12 = (r12) + (r2);
    _cfg_wr32((r4 + 0x60u), r12);
    r12 = (r12) + (r3);
    _cfg_wr32((r4 + 0x7cu), r12);
    r12 = (r12) + (lr);
    r0 = (r0) + (r12);
    _cfg_wr32((r4 + 0x40u), r12);
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = (r0) + (r2);
    _cfg_wr32((r4 + 0x68u), r0);
    r0 = (r0) + (r3);
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = r4;
    r0 = __h18_call_0015eb60(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x104u), r0);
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

// DECOMP_FUNC(0x00110c60, 296)
// 68 ARM instructions through pop {r4, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_00110c60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00110c60");
extern "C" u32 __h18_lift_00110c60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00110d30; }
    r2 = s[0];
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00110d30; }
    s[0] = _cfg_rd32((r1 + 0x4u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00110d30; }
    r2 = s[0];
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00110d30; }
    r2 = _cfg_rd8((r0 + 0x5eu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00110ccc; }
    r2 = _cfg_rd32(r1);
    r3 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_00110d30; }
    r2 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd8((r1 + 0xcu)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00110d30; }
L_00110ccc:;
    r2 = _cfg_rd32(r1);
    r12 = 0x3e8u;
    r3 = 0xd6853cc1u;
    s[1] = 0x43000000u;
    r2 = (r2) * (r12);
    { u64 _p = (static_cast<u64>(r3) * static_cast<u64>(r2)); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = 0x3f733333u;
    r2 = (((r2 >> 12u)) >= 32u ? 0u : ((r2) >> (((r2 >> 12u)) & 31u))); _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r0 + 0x44u), r2);
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr32((r0 + 0x44u), r2); }
    r2 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x4u; }
    _cfg_wr8((r0 + 0x5du), r2);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f733333u; }
    goto L_00110d38;
L_00110d30:;
    r0 = 0x0u;
    return r0;
L_00110d38:;
    s[2] = 0x3f800000u;
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r3 = (r0) + (0x50u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0xdu;
    r0 = (r0) + (0xcu);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c240, 296)
// 70 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0011c240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011c240");
extern "C" u32 __h18_lift_0011c240(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r4 = r0;
    r0 = 0x0u;
    r5 = 0x471ac0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd8(r5);
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0a04ff9u; }
    if (!Z) { goto L_0011c350; }
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r1 = 0xfe400000u;
    (void)_cfg_sub_f(r1, (r0 << 22u), N, Z, C, V);
    if (!Z) { r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z); }
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x472ab0u;
    r3 = 0x0u;
    r1 = r6;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x18u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (sp) + (0x14u);
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0xcu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00128b54(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r1 = _cfg_rd32((sp + 0x8u));
    r3 = 0x1u;
    r2 = 0x2b0u;
    r0 = (r4) + (0x2cu);
    r0 = __h18_call_00139014(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = (r0) + (0x158u);
    _cfg_wr32((r4 + 0x4u), r0);
    r2 = (r0) + (0xa8u);
    _cfg_wr32((r4 + 0x20u), r1);
    r3 = (r0) + (0x108u);
    _cfg_wr32((r4 + 0xcu), r2);
    r12 = (r0) + (0x238u);
    _cfg_wr32((r4 + 0x14u), r3);
    _cfg_wr32((r4 + 0x28u), r12);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = 0x1u;
    _cfg_wr8(r5, r0);
    r0 = 0x0u;
L_0011c350:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c2a48, 296)
// 69 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001c2a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c2a48");
extern "C" u32 __h18_lift_001c2a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r1 = 0x433278u;
    r7 = 0x433a58u;
    r1 = _cfg_rd32(r1);
    r4 = _cfg_rd32(r7);
    r1 = (r1) - (r0);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N) { goto L_001c2b58; }
    r0 = __h18_call_001ed164(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c2b58; }
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c2b58; }
    r1 = 0x478000u;
    r0 = (r5) + ((r5 << 3u));
    r0 = (r0) + ((r5 << 5u));
    r0 = (r1) + ((r0 << 3u));
    r6 = _cfg_rd32((r0 + 0xd8u));
    r0 = r5;
    r0 = __h18_call_001ab8ac(r0, r1, r2, r3);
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
    r1 = (r4) + (0xcu);
    r0 = 0x0u;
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
    r1 = _cfg_rd32(r7);
    r7 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r1 + 0x6cu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001c2ae4; }
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x64u), r0);
    _cfg_wr8((r4 + 0x6cu), r1);
    goto L_001c2b28;
L_001c2ae4:;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr8((r4 + 0x6cu), r7);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd8((r4 + 0xcu));
    r1 = 0x433a70u;
    s[0] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r4 + 0x2cu), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r4 + 0x30u), r1);
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr32((r4 + 0x38u), s[0]);
L_001c2b28:;
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r4 + 0x6du), r5);
    r0 = (r4) + (0x4cu);
    r1 = (r1) + (r6);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x3cu);
    r2 = (r4) + (0x64u);
    r1 = (r4) + (0x5cu);
    r0 = (r4) + (0xcu);
    r0 = __h18_call_001edfb4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x68u), r7);
L_001c2b58:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219c24, 296)
// 63 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 44 bytes.
extern "C" u32 __h18_lift_00219c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00219c24");
extern "C" u32 __h18_lift_00219c24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r7 = 0x44ea80u;
    r4 = 0x400001u;
    sp = (sp) - (0xccu);
    r5 = sp;
    r0 = _cfg_rd32((r7 + 0x48u));
    r6 = (0x219c44u) + (0xe4u);
    r1 = (0x219c48u) + (0xf4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219c80; }
    r0 = __h18_call_002f2a5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = r5;
    r0 = __h18_call_002e706c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = (r5) + (0x32u);
    r0 = __h18_call_002f2e3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x64u), r0);
    if (Z) { goto L_00219ca4; }
    goto L_00219ccc;
L_00219c80:;
    r0 = r1;
    r0 = __h18_call_0025036c(r0, r1, r2, r3);
    r2 = 0x64u;
    r1 = 0xb6u;
    _cfg_wr32((r7 + 0x48u), r0);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    /* nop/hint */
    /* nop/hint */
    goto L_00219ccc;
L_00219ca4:;
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = r6;
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { _cfg_wr32((sp + 0x64u), r5); }
    if (Z) { goto L_00219d14; }
    r0 = _cfg_rd32((r7 + 0x48u));
    r0 = __h18_call_00250368(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x48u), r5);
L_00219ccc:;
    r0 = _cfg_rd32((sp + 0x64u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x400000u; }
    if (Z) { goto L_00219d14; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00219d14; }
    r0 = _cfg_rd32((r7 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219d14; }
    r3 = sp;
    r2 = (0x219cfcu) + (0x2cu);
    r1 = (0x219d00u) + (0x40u);
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x1cu));
    r1 = (sp) + (0x68u);
    r0 = r0;
    r4 = 0x400002u;
L_00219d14:;
    sp = (sp) + (0xccu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae18c, 296)
// 73 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae18c");
extern "C" u32 __h18_lift_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r5 + 0x58u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x68u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x78u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xb4u));
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002ae1d4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ae214; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002ae280; }
    goto L_002ae258;
L_002ae1d4:;
    r0 = r5;
    r0 = __h18_call_0014cf30(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = r5;
    r0 = __h18_call_0014cfa4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r0 = r4;
    r0 = __h18_call_001457b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002ae280;
L_002ae214:;
    r0 = r5;
    r0 = __h18_call_0014cf30(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = r5;
    r0 = __h18_call_0014cf00(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x20u), r0);
    goto L_002ae280;
L_002ae258:;
    r0 = r5;
    r0 = __h18_call_002a8948(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x38u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x40u), r0);
    r0 = r4;
    r0 = __h18_call_001458a8(r0, r1, r2, r3);
L_002ae280:;
    r0 = (r4) + (0x2cu);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x28u);
    r2 = (r4) + (0x30u);
    r1 = (r4) + (0x24u);
    r0 = r5;
    r0 = __h18_call_002a88dc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[1] = 0x42652ee0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e8a38, 296)
// 68 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002e8a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e8a38");
extern "C" u32 __h18_lift_002e8a38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = 0x447a78u;
    r7 = 0x41200000u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[18] = s[0];
    s[16] = s[1];
    s[17] = s[2];
    r6 = _cfg_rd32(r0);
L_002e8a5c:;
    r0 = 0x65u;
    r0 = (r4) * (r0);
    r5 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0x1d0u));
    r5 = (r5 + 0x1d0u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e8b34; }
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V); }
    if (Z) { goto L_002e8a94; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V); }
    if (!Z) { goto L_002e8b34; }
L_002e8a94:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_002e8b34; }
    r0 = (r5) + (0x50u);
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_002e8b34; }
    r0 = 0x49f91cu;
    s[1] = 0x42f00000u;
    s[0] = _cfg_rd32((r5 + 0x50u));
    s[2] = _cfg_rd32((r5 + 0x58u));
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e8afc; }
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = 0x10001ffu;
    (void)_cfg_sub_f(r1, 0x26u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x25u, N, Z, C, V); }
    if (Z) { goto L_002e8b14; }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_002e8afc:;
    r1 = 0x7u;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r1);
    _cfg_wr16((r5 + 0x2cu), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002e8b14:;
    s[3] = 0x3eaaaaabu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e8afc;
L_002e8b34:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (N != V) { goto L_002e8a5c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f6ac0, 296)
// 73 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002f6ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f6ac0");
extern "C" u32 __h18_lift_002f6ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = r1;
    r5 = r2;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002f6b04; }
    r1 = (0x2f6ae4u) + (0x24u);
    r0 = (r4) + (0x50u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f6b04; }
    r2 = r5;
    r1 = (r4) + (0x50u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00247214(r0, r1, r2, r3);
L_002f6b04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    if (Z) { r0 = (r0) & (((r0 >= 32u) ? 0u : (r0 >> (r0 & 31u)))); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = 0x43427cu;
    r5 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = 0xcu;
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r4) | (0x10000u);
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    _cfg_wr32((r2 + 0x4u), r0);
    _cfg_wr32(r2, r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r5) | (0x10000u);
    r2 = (r0) + (0x1c00u);
    r2 = (r2) + (0x3d8u);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    _cfg_wr32((r2 + 0x4u), r0);
    r6 = 0x2u;
    r5 = 0x0u;
    r4 = 0x4u;
    _cfg_wr32(r2, r1);
L_002f6b88:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40u), N, Z); }
    if (!Z) { goto L_002f6bd0; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r5) + (0x1u);
    r0 = (r0) + (r4);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr8((r0 + 0x38u), r4);
    if (N == V) { goto L_002f6bdc; }
L_002f6bd0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_002f6b88; }
L_002f6bdc:;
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

// DECOMP_FUNC(0x001571c4, 300)
// 68 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" u32 __h18_lift_001571c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001571c4");
extern "C" u32 __h18_lift_001571c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0xbffu;
    r2 = 0x2aaaaaabu;
    r1 = 0x0u;
    r3 = (r3) - (r0);
    (void)_cfg_sub_f(r3, 0xc00u, N, Z, C, V);
    if (N != V) { goto L_001571f4; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r3))); r3 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r1, 9u);
    r1 = (r3) - (_cfg_asr32(r1, 31u));
    r3 = (r1) + ((r1 << 1u));
    r1 = (0x0u) - (r1);
    r0 = (r0) + ((r3 << 10u));
L_001571f4:;
    r3 = (0x0u) - (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r3))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 9u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r3 = (0x0u) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00157228; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r2, 9u);
    r2 = (r3) - (_cfg_asr32(r2, 31u));
    r1 = (r1) + (r2);
    r3 = (r2) - ((r2 << 2u));
    r0 = (r0) + ((r3 << 10u));
L_00157228:;
    s[0] = 0x3f800000u;
    r2 = _cfg_asr32(r0, 31u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r0) + ((r2 >> 24u));
    r2 = _cfg_asr32(r2, 8u);
    r3 = (0x0u) - (r2);
    r3 = (r0) + ((r3 << 8u));
    if (Z || (N != V)) { goto L_00157270; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    s[1] = 0x40000000u;
    if (!Z) { s[0] = s[1]; }
    r0 = _cfg_asr32(r1, 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0015726c; }
L_0015725c:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (!Z) { goto L_0015725c; }
L_0015726c:;
    r1 = (r1) - (r1);
L_00157270:;
    r0 = (0x0u) - (r1);
    s[1] = 0x3f000000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001572a0; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1])); }
    r0 = _cfg_asr32(r0, 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001572a0; }
L_00157290:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (!Z) { goto L_00157290; }
L_001572a0:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001572b8; }
    r0 = 0x411a48u;
    r0 = (r0) + ((r2 << 2u));
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
L_001572b8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001572d0; }
    r0 = 0x411a78u;
    r0 = (r0) + ((r3 << 2u));
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
L_001572d0:;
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

// DECOMP_FUNC(0x0022a640, 300)
// 62 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0022a640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("btlHelp_func_0022a640");
extern "C" u32 __h18_lift_0022a640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r7 = r0;
    r8 = r1;
    r9 = r2;
    r1 = 0x8eu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4u);
    r0 = (sp) + (0x40u);
    s[16] = _cfg_rd32((sp + 0x48u));
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = (0x22a670u) + (0xc8u);
    r0 = r0;
    r11 = 0x1u;
    r1 = 0x100u;
    r3 = 0x2b0u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr16(r0, r7);
    r10 = 0x0u;
    _cfg_wr16((r0 + 0x4u), r8);
    _cfg_wr16((r0 + 0x2u), r10);
    _cfg_wr32((r0 + 0x8u), r9);
    _cfg_wr16((r0 + 0x6u), r10);
    r1 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    if (Z) { goto L_0022a6c8; }
    r2 = 0x288u;
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_0022a6c8:;
    r0 = (r4) + (0x200u);
    _cfg_wr8((r4 + 0x298u), r6);
    _cfg_wr32((r4 + 0x29cu), s[16]);
    _cfg_wr16((r0 + 0xa0u), r10);
    _cfg_wr16((r0 + 0xa2u), r11);
    r0 = 0x435d78u;
    _cfg_wr32((r4 + 0x2a4u), r10);
    _cfg_wr32((r4 + 0x2a8u), r10);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32(r0, r4); }
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0x4u), r4); }
    if (Z) { goto L_0022a718; }
    _cfg_wr32((r1 + 0x2a4u), r4);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x2a8u), r2);
    _cfg_wr32((r0 + 0x4u), r4);
L_0022a718:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    sp = (sp) + (0x4u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x00249824, 300)
// 71 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00249824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249824");
extern "C" u32 __h18_lift_00249824(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r0 = _cfg_rd32((r0 + 0x68u));
    r7 = 0x4d8b40u;
    r6 = 0x44ea80u;
    r5 = 0x4ea81cu;
    _cfg_logic_f((r0) & (0x18u), N, Z);
    if (Z) { goto L_002498a0; }
    r2 = (r7) + (0xd0u);
    r1 = (r5) + (0x100u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r5) + (0x110u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = _cfg_rd32((r6 + 0x14u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_002497d0(r0, r1, r2, r3);
    r0 = (r5) + (0x100u);
    r12 = (sp) + (0x10u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r5 + 0x10cu));
    _cfg_wr32((sp + 0x1cu), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = sp;
    r1 = (sp) + (0x10u);
    r0 = r4;
    r0 = r0;
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r5) + (0x100u);
    goto L_002498ac;
L_002498a0:;
    r1 = (r4) + (0x40u);
    r0 = (r5) + (0x100u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
L_002498ac:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_002498f4; }
    r0 = _cfg_rd32((r6 + 0x14u));
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r0 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
L_002498f4:;
    r7 = (r7) + (0xd0u);
    r0 = (r5) + (0x110u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002497d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = (r5) + (0x110u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0x11cu), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_002497d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00249938; }
    s[0] = 0x40a00000u;
    _cfg_wr32((r5 + 0x104u), s[0]);
L_00249938:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026fa94, 300)
// 72 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0026fa94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fa94");
extern "C" u32 __h18_lift_0026fa94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_001a1000(r0, r1, r2, r3);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026fbac; }
    r2 = 0x910bu;
    r3 = 0x404420u;
    r6 = 0x0u;
    r1 = 0x8u;
    _cfg_wr32(r0, r6);
    _cfg_wr8((r2 + r0), r1);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r4 = r6;
    r5 = sp;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
L_0026fad8:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295cbc(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!C) { goto L_0026fad8; }
    r5 = 0x404408u;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x8cu;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x76u), r0);
    r2 = 0x12u;
    r1 = r5;
    r0 = (r4) + (0x4cu);
    _cfg_wr16((r4 + 0x74u), r6);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5du), r6);
    r0 = __h18_call_003c211c(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd16((sp + 0x2u));
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = _cfg_rd16((sp + 0x4u));
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd16((sp + 0x6u));
    _cfg_wr16((r4 + 0x6u), r0);
    r0 = _cfg_rd16((sp + 0x8u));
    _cfg_wr16((r4 + 0x8u), r0);
    r0 = _cfg_rd16((sp + 0xau));
    _cfg_wr16((r4 + 0xau), r0);
    r0 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = 0x0u;
    r0 = __h18_call_0029960c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x1cu));
    r1 = _cfg_rd16((r4 + 0x1eu));
    _cfg_wr16((r4 + 0x2au), r0);
    _cfg_wr16((r4 + 0x2cu), r1);
    r0 = __h18_call_001dd828(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    r1 = (r5) + (0xbu);
    /* nop */
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x370u;
    r0 = __h18_call_00295cbc(r0, r1, r2, r3);
L_0026fbac:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273ab0, 300)
// 73 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00273ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ab0");
extern "C" u32 __h18_lift_00273ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x49f91cu;
    r0 = 0x251u;
    r0 = _cfg_rd8s((r0 + r4));
    if (Z) { goto L_00273aec; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00273bd0; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x251u), r0);
    r0 = __h18_call_00275e38(r0, r1, r2, r3);
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x90u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273aec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273b34; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x251u), r0);
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273b20; }
    r0 = __h18_call_0025a318(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00273b48;
L_00273b20:;
    /* nop/hint */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00273b48;
L_00273b34:;
    /* nop/hint */
    r0 = __h18_call_0021e8d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273b50; }
L_00273b48:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00275a18(r0, r1, r2, r3);
L_00273b50:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { goto L_00273b70; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00273b90; }
L_00273b64:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd0u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273b70:;
    /* nop/hint */
    r0 = __h18_call_002d1c1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273b64; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xdeu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273b90:;
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_00273bb8; }
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273bc4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x3fu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273bb8:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd1u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273bc4:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd9u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00273bd0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002885d4, 300)
// 61 ARM instructions through pop {r4, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_002885d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002885d4");
extern "C" u32 __h18_lift_002885d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = s[0];
    r0 = 0x9a000000u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = (r0) + ((r4 << 1u));
    (void)_cfg_sub_f(r0, 0x19000000u, N, Z, C, V);
    s[18] = 0x0u;
    if (!C || Z) { goto L_00288630; }
    r0 = 0x66000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (C && !Z) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u); s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u); sp += 24u; }
    if (C && !Z) { s[0] = 0x3fc90fdbu; }
    if (C && !Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = 0xff000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (!C) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u); s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u); sp += 24u; }
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[0])); }
    if (!C) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = 0x1u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[18]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00288630:;
    r0 = 0x7e000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (C) { goto L_00288680; }
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = 0x3f000000u;
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = s[16];
    r0 = __h18_call_003f6f90(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x80000000u), N, Z);
    s[0] = r0;
    if (Z) { s[17] = s[18]; }
    if (Z) { goto L_00288674; }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[17] = 0x40490000u;
    s[18] = 0x3a7daa22u;
L_00288674:;
    s[1] = 0xc0000000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    goto L_0028868c;
L_00288680:;
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[17] = 0x3fc90000u;
    s[18] = 0x39fdaa22u;
L_0028868c:;
    s[1] = 0x3d1cfe24u;
    s[5] = 0x3cd88ac7u;
    s[3] = 0x3d38671eu;
    s[4] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[0]));
    s[2] = 0x3d99931bu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    s[1] = 0x3e2aaaafu;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[16]) * _cfg_f32(s[5])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[16]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[17]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x0034e520, 300)
// 72 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0034e520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e520");
extern "C" u32 __h18_lift_0034e520(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r1;
    r4 = 0x0u;
    r8 = 0x44d0f8u;
    r3 = _cfg_rd32((r8 + 0x14u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (C && !Z) { r0 = _cfg_rd32((r8 + 0x8u)); }
    if (!C || Z) { goto L_0034e560; }
L_0034e544:;
    r1 = ((r4 << 3u)) - (r4);
    r1 = _cfg_rd32((r0 + (r1 << 4u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e568; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (C && !Z) { goto L_0034e544; }
L_0034e560:;
    r0 = (~(0x0u));
L_0034e564:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0034e568:;
    r5 = ((r4 << 3u)) - (r4);
    r1 = (r2) + ((r2 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r1 = (((r1 << 3u)) >= 32u ? 0u : ((r1) << (((r1 << 3u)) & 31u)));
    _cfg_wr32((r0 + 0x38u), r2);
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r1) + ((r5 << 4u));
    _cfg_wr32((r1 + 0x4u), r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0034e564; }
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x80u;
    r0 = __h18_call_002bd48c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r1 + (r5 << 4u)), r0);
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = (r0) + ((r5 << 4u));
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e624; }
    r8 = 0x0u;
    s[0] = 0x3f34fdf4u;
    r9 = r8;
    r2 = r8;
    r3 = r8;
    _cfg_wr32((r1 + 0x44u), r8);
    _cfg_wr32((r1 + 0x48u), r8);
    _cfg_wr32((r1 + 0x4cu), r8);
    _cfg_wr32((r1 + 0x50u), r8);
    { u32 _a = (r1 + 0x58u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r1 + 0x60u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _a = (r1 + 0x3cu); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0034e624:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x00380f14, 300)
// 73 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00380f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380f14");
extern "C" u32 __h18_lift_00380f14(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r2;
    r7 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r2 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32(r6); }
    if (Z) { r0 = r2; }
    if (Z) { r0 = __h18_call_002358dc(r0, r1, r2, r3); }
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[2] = 0x0u;
    r0 = s[1];
    s[1] = r0;
    r1 = (r6) + ((r0 << 4u));
    r4 = (r1) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[16], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00380f80; }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32(r5);
    r0 = (r0) | (r1);
    goto L_0038102c;
L_00380f80:;
    s[1] = _cfg_rd32((r6 + 0x4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00380fbc; }
    r0 = (r0) + (0x1u);
    r0 = (r6) + ((r0 << 4u));
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32(r5);
    r0 = (r0) | (r1);
    _cfg_wr32(r5, r0);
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
L_00380fbc:;
    s[1] = 0x3f800000u;
    r0 = r6;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    s[0] = _cfg_rd32(r4);
    r0 = (r6) + ((r0 << 4u));
    r0 = (r0) + (0x10u);
    s[1] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    _cfg_wr32(r7, s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    _cfg_wr32((r7 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    _cfg_wr32((r7 + 0x8u), s[0]);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32(r5);
    r0 = (r0) & (r1);
    r0 = (r0) | (r2);
L_0038102c:;
    _cfg_wr32(r5, r0);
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

// DECOMP_FUNC(0x00226c24, 304)
// 75 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00226c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226c24");
extern "C" u32 __h18_lift_00226c24(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = (r0) + (0x3000u);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r6 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = r1;
    if (Z) { r0 = _cfg_rd32((r5 + 0x54u)); }
    if (Z) { r6 = (r0) + (0x1cu); }
    if (Z) { goto L_00226c64; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x54u)); }
    if (Z) { r6 = (r0) + (0x3cu); }
    if (Z) { goto L_00226c64; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x54u)); }
    if (Z) { r6 = (r0) + (0x5cu); }
L_00226c64:;
    s[16] = 0x3c23d70au;
    r4 = 0x0u;
L_00226c6c:;
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00226cd4; }
    r7 = (r6) + ((r4 << 4u));
    r1 = _cfg_rd16((r7 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00226cd4; }
    r1 = _cfg_rd16s(r7);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (!Z) { goto L_00226cd4; }
    r0 = __h18_call_002273f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x58u)); }
    if (Z) { r0 = __h18_call_002273bc(r0, r1, r2, r3); }
    r0 = _cfg_rd16s((r7 + 0x6u));
    r2 = _cfg_rd16s((r7 + 0x4u));
    r1 = _cfg_rd16s((r7 + 0x2u));
    s[0] = r0;
    s[1] = r2;
    r0 = _cfg_rd32((r5 + 0x58u));
    r2 = 0x0u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_002546ec(r0, r1, r2, r3);
L_00226cd4:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00226d3c; }
    r7 = (r6) + ((r4 << 4u));
    r1 = _cfg_rd16((r7 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00226d3c; }
    r1 = _cfg_rd16s((r7 + 0x8u));
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (!Z) { goto L_00226d3c; }
    r0 = __h18_call_002273f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x5cu)); }
    if (Z) { r0 = __h18_call_002273bc(r0, r1, r2, r3); }
    r1 = _cfg_rd16s((r7 + 0xeu));
    r2 = _cfg_rd16s((r7 + 0xcu));
    r0 = _cfg_rd32((r5 + 0x5cu));
    s[0] = r1;
    s[1] = r2;
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x0u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_002546ec(r0, r1, r2, r3);
L_00226d3c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00226c6c; }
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

// DECOMP_FUNC(0x0024bd60, 304)
// 73 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0024bd60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bd60");
extern "C" u32 __h18_lift_0024bd60(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[7] = s[3];
    s[6] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024bdec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[4] = s[0];
    s[5] = s[0];
    if (Z) { s[0] = s[2]; }
    if (Z) { s[1] = s[6]; }
    if (!Z) { s[2] = s[6]; }
    if (!Z) { s[0] = s[1]; }
L_0024bd8c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[9] = s[5]; }
    s[11] = 0xbf800000u;
    r0 = 0x0u;
    if (!Z && (N == V)) { s[10] = s[0]; }
    if (Z || (N != V)) { goto L_0024be6c; }
L_0024bda4:;
    r3 = (r0) + ((r0 << 1u));
    r3 = (r2) + ((r3 << 2u));
    s[0] = _cfg_rd32((r3 + 0x1cu));
    s[5] = _cfg_rd32((r3 + 0x20u));
    s[8] = _cfg_rd32((r3 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    r3 = (r2) + ((r0 << 2u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[5])));
    s[5] = _cfg_rd32((r3 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[8])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[6], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0024be4c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0024be54; }
    goto L_0024bdfc;
L_0024bdec:;
    s[5] = s[1];
    s[0] = s[2];
    s[4] = s[6];
    goto L_0024bd8c;
L_0024bdfc:;
    s[5] = _cfg_rd32((r2 + 0x98u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[5], s[9], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0024be4c; }
    s[5] = _cfg_rd32((r2 + 0x9cu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[5], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0024be4c; }
    s[5] = _cfg_rd32((r2 + 0xa0u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[5], s[9], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0024be4c; }
    s[5] = _cfg_rd32((r2 + 0xa4u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[5], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0024be54; }
L_0024be4c:;
    s[0] = s[11];
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0024be54:;
    _cfg_vcmp_f(s[0], s[6], N, Z, C, V);
    r0 = (r0) + (0x1u);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[7] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0])); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0024bda4; }
L_0024be6c:;
    r1 = 0x3a83126fu;
    r0 = s[7];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[7] = s[11]; }
    s[0] = s[7];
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

// DECOMP_FUNC(0x002b8794, 304)
extern "C" __attribute__((minsize)) void camp_func_002b8794(
    u32 slot, u32 priority, u32 value, u32 mode) {
    if (slot >= 6) {
        return;
    }

    constexpr u32 kManagerPointerAddress = 0x0043DA2Cu;
    constexpr u32 kSlotRegistryAddress = 0x0043DA50u;
    const u32 manager_address = *reinterpret_cast<volatile const u32*>(kManagerPointerAddress);
    if (manager_address == 0) {
        return;
    }

    auto* const manager = reinterpret_cast<volatile u8*>(manager_address);
    auto* const first_registry = reinterpret_cast<volatile u32*>(kSlotRegistryAddress);
    auto* const second_registry = reinterpret_cast<volatile u32*>(kSlotRegistryAddress + 0x18u);
    if (mode != 0) {
        const s32 current_registration = static_cast<s32>(first_registry[slot]);
        if (current_registration < 0) {
            for (u32 owner = 0; owner < 6; ++owner) {
                if (manager[0x4B8u + owner] != 0) {
                    first_registry[slot] = priority;
                    second_registry[slot] = value;
                    return;
                }
            }
        }
        if (first_registry[slot] == priority && second_registry[slot] == value) {
            first_registry[slot] = 0xFFFFFFFFu;
            second_registry[slot] = 0xFFFFFFFFu;
        }
    }

    const u32 slot_offset = slot * 4u;
    manager[0x494u + slot_offset] = static_cast<u8>(priority);
    *reinterpret_cast<volatile u16*>(manager + 0x496u + slot_offset) =
        static_cast<u16>(value);

    const u32 row_address = manager_address + slot * 0x8Cu;
    auto* const row = reinterpret_cast<volatile u32*>(row_address);
    if (priority == 8) {
        row[0x3Cu / 4u] = 4u;
        row[0x34u / 4u] = 0x12u;
        row[0x38u / 4u] = 0xFFFFFFFFu;
    } else if (priority == 7 || (priority >= 9 && priority <= 17)) {
        row[0x3Cu / 4u] = 1u;
        row[0x34u / 4u] = 0x12u;
        row[0x38u / 4u] = 0xFFFFFFFFu;
    } else {
        row[0x34u / 4u] = 0x12u;
        row[0x38u / 4u] = 3u;
        row[0x3Cu / 4u] = 0xFFFFFFFFu;
    }
}

// DECOMP_FUNC(0x002d72c4, 304)
// 65 ARM instructions through pop {r4, pc}; trailing data: 44 bytes.
extern "C" u32 __h18_lift_002d72c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d72c4");
extern "C" u32 __h18_lift_002d72c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r4 = r0;
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d72e8; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d734c; }
L_002d72e8:;
    r0 = 0x96u;
    s[2] = 0x0u;
    r2 = 0x82u;
    r1 = 0x1eu;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    s[6] = s[2];
    s[5] = s[2];
    s[4] = s[2];
    s[3] = s[2];
    r2 = 0xc8u;
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    s[8] = 0x3fc00000u;
    s[7] = 0x41f00000u;
    s[1] = 0xbf000000u;
    s[0] = 0x42b40000u;
    r3 = 0x82u;
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00294ad8(r0, r1, r2, r3);
L_002d734c:;
    r1 = r4;
    r0 = 0x100u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002d7370; }
    r0 = __h18_call_00294a98(r0, r1, r2, r3);
    r1 = 0x420420u;
    _cfg_wr32(r0, r1);
L_002d7370:;
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_00294a64(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x2cu), r0);
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002d73c0; }
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002d73c0; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x2cu), r0);
    sp = (sp) + (0x20u);
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (0x2d73c0u) + (0x20u);
    return __h18_call_002a0c54(r0, r1, r2, r3);
L_002d73c0:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d7ddc, 304)
// 70 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002d7ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d7ddc");
extern "C" u32 __h18_lift_002d7ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x1u;
    r5 = 0x44ea00u;
    r0 = r1;
    r4 = _cfg_rd32(r5);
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
    if (Z) { goto L_002d7e38; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002d7e38:;
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r4 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0030ed48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d7e6c; }
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x528u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
L_002d7e6c:;
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0024a9d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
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
    if (Z) { goto L_002d7ebc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002d7ebc:;
    r0 = 0x44ea80u;
    r0 = _cfg_rd32((r0 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d7ef0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1eu;
    s[0] = 0x0u;
    r2 = 0x909090ffu;
    r1 = 0x606060ffu;
    s[2] = s[0];
    s[1] = s[0];
    s[3] = 0x418c0000u;
    return __h18_call_001db550(r0, r1, r2, r3);
L_002d7ef0:;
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

// DECOMP_FUNC(0x0022a324, 308)
// 74 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0022a324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022a324");
extern "C" u32 __h18_lift_0022a324(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x100u);
    r5 = r0;
    r4 = r1;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (r4) + (0x100u);
    r1 = 0x40099cu;
    r2 = r3;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r6 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0xc4u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0022a458(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022a384; }
    r1 = _cfg_rd32((r4 + 0xc4u));
    r0 = _cfg_rd32(r6);
    r3 = sp;
    r2 = (r5) + (0xcu);
    r0 = __h18_call_00385e68(r0, r1, r2, r3);
    goto L_0022a394;
L_0022a384:;
    r2 = 0x0u;
    r1 = (r5) + (0xcu);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
L_0022a394:;
    r0 = 0x4u;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022a444; }
    r0 = 0x5u;
    _cfg_wr32(r5, r0);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (r4) + (0x100u);
    r1 = 0x400984u;
    r2 = r3;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xc4u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0022a458(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0022a408; }
    r1 = _cfg_rd32((r4 + 0xc4u));
    r0 = _cfg_rd32(r6);
    r3 = (sp) + (0x80u);
    r2 = (r5) + (0x10u);
    r0 = __h18_call_0022a2b0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0022a418;
L_0022a408:;
    r2 = 0x0u;
    r1 = (r5) + (0x10u);
    r0 = (sp) + (0x80u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
L_0022a418:;
    r0 = 0x6u;
    _cfg_wr32(r5, r0);
    r2 = _cfg_rd32((r5 + 0x10u));
    r0 = r5;
    r1 = r4;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0022a444; }
    r2 = 0x7u;
    _cfg_wr32(r0, r2);
    r0 = __h18_call_0022a210(r0, r1, r2, r3);
L_0022a444:;
    sp = (sp) + (0x100u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00243100, 308)
// 62 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_00243100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243100");
extern "C" u32 __h18_lift_00243100(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r4 = 0x400001u;
    r1 = 0x44eb1cu;
    r5 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    r2 = 0x8u;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r0 = 0x44ea80u;
    r0 = _cfg_rd8((r0 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r7; }
    if (Z) { r0 = __h18_call_0024dfa4(r0, r1, r2, r3); }
    r0 = 0x44eb1cu;
    r2 = 0x8u;
    r1 = r5;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r0 = r0;
    r0 = r7;
    r0 = __h18_call_0024df5c(r0, r1, r2, r3);
    r0 = r0;
    { u32 _b = r5;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    r0 = (0x243168u) + (0xa8u);
    r1 = 0x31du;
    s[16] = 0x43360000u;
    s[17] = 0x42200000u;
    r0 = r0;
    r5 = 0x1u;
    r0 = 0x10u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (r0) + (0x8u);
    r1 = 0xcu;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x18u), r6);
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002431d4; }
    r0 = 0x1u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002431dc; }
L_002431d4:;
    r4 = 0x400000u;
    goto L_002431e8;
L_002431dc:;
    r0 = _cfg_rd32((r7 + 0x10u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r4 = 0x400003u; }
L_002431e8:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027cedc, 308)
// 75 ARM instructions through bx lr; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0027cedc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027cedc");
extern "C" u32 __h18_lift_0027cedc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cd88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = 0x0u;
    s[0] = 0x0u;
    r0 = _cfg_rd32(r2);
    r3 = r1;
    r12 = (~(0x0u));
    _cfg_wr32(r0, r1);
    _cfg_wr16((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x6u), r1);
    _cfg_wr16((r0 + 0x8u), r1);
    _cfg_wr16((r0 + 0xau), r1);
    _cfg_wr32((r0 + 0x10u), r1);
L_0027cf10:;
    r0 = r3;
    r4 = _cfg_rd32(r2);
    r5 = (r3) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 4u));
    r3 = (r3) + (0x1u);
    r0 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r3, 0x20u, N, Z, C, V);
    _cfg_wr8((r0 + 0x58u), r1);
    r0 = (r0 + 0x58u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr16((r0 + 0x22u), r1);
    _cfg_wr16((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr8((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    _cfg_wr8((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr8((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x40u), r12);
    if (N != V) { goto L_0027cf10; }
    r5 = _cfg_rd32(r2);
    r0 = 0x0u;
    r3 = 0x8u;
L_0027cf84:;
    r4 = (r5) + ((r0 << 3u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1cu), r1);
    if (!Z) { goto L_0027cf84; }
L_0027cf9c:;
    r0 = r3;
    r4 = _cfg_rd32(r2);
    r5 = (r3) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 4u));
    r3 = (r3) + (0x1u);
    r0 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    _cfg_wr8((r0 + 0x9d8u), r1);
    r0 = (r0 + 0x9d8u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr16((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr8((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    _cfg_wr8((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr8((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x40u), r12);
    if (N != V) { goto L_0027cf9c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036a684, 308)
// 74 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0036a684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a684");
extern "C" u32 __h18_lift_0036a684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x3cu));
    r12 = 0x10u;
    r12 = (r12) & ~(r3); _cfg_logic_f(r12, N, Z);
    if (Z) { return r0; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    s[0] = _cfg_rd32(r0);
    r4 = (r0) + (0x4u);
    r5 = 0x40b718u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r12 = (r0) + (0x10u);
    s[3] = _cfg_rd32(r5);
    r4 = (r0) + (0x20u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0036a710; }
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    r12 = _b + 4u;
    }
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0036a710; }
    s[2] = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0036a768; }
L_0036a710:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036a770; }
    r1 = _cfg_rd32(r2);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r2 + 0x10u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r2 + 0x20u));
    _cfg_wr32((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r2 + 0x14u));
    _cfg_wr32((r0 + 0x14u), r1);
    r1 = _cfg_rd32((r2 + 0x24u));
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r2 + 0x18u));
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = _cfg_rd32((r2 + 0x28u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = (r3) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_0036a768:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0036a770:;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    r1 = (r3) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207334, 312)
// 73 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00207334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_00207334");
extern "C" u32 __h18_lift_00207334(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    sp = (sp) - (0xcu);
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r1 = 0x1fau;
    r0 = 0x4145a8u;
    r0 = r0;
    r11 = 0x1u;
    r0 = 0x10u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = 0x5cu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x7e8u;
    r1 = r5;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    if (Z) { goto L_00207398; }
    r0 = __h18_call_00269644(r0, r1, r2, r3);
    r8 = r0;
L_00207398:;
    r10 = (r7) * (r5);
    r9 = (r6) * (r5);
    r1 = 0x25u;
    r2 = (r10) + ((r10 << 1u));
    r3 = r9;
    r0 = r8;
    r0 = __h18_call_00269614(r0, r1, r2, r3);
    r1 = 0x201u;
    r0 = 0x4145a8u;
    _cfg_wr32(r4, r8);
    r0 = r0;
    r0 = 0x10u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = (((r5 << 4u)) >= 32u ? 0u : ((r3) << (((r5 << 4u)) & 31u)));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    if (Z || (N != V)) { goto L_0020741c; }
L_002073f4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r1) + (0x1u);
    r0 = (r0) + ((r1 << 4u));
    r1 = ((r2) & 0xFFFFu);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), s[0]);
    if (!Z && (N == V)) { goto L_002073f4; }
L_0020741c:;
    r0 = (r4) + (0x18u);
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = 0xa5u;
    r0 = (r0) | (0x100u);
    _cfg_wr16((r4 + 0x12u), r0);
    _cfg_wr16((r4 + 0x8u), r5);
    _cfg_wr16((r4 + 0xeu), r9);
    _cfg_wr16((r4 + 0x10u), r10);
    _cfg_wr32((r4 + 0x58u), r1);
    _cfg_wr16((r4 + 0xau), r6);
    _cfg_wr16((r4 + 0xcu), r7);
    sp = (sp) + (0x1cu);
    r0 = r4;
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

// DECOMP_FUNC(0x002460b4, 312)
// 65 ARM instructions through pop {r4, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_002460b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002460b4");
extern "C" u32 __h18_lift_002460b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x8e000000u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0];
    s[18] = 0x0u;
    r4 = s[16];
    r0 = (r0) + ((r4 << 1u));
    (void)_cfg_sub_f(r0, 0xd000000u, N, Z, C, V);
    if (!C || Z) { goto L_00246128; }
    r0 = 0x72000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (!C || Z) { goto L_00246100; }
    r0 = s[16];
    r0 = __h18_call_002a4600(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002a462c(r0, r1, r2, r3); }
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00246100:;
    r0 = 0xff000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[16])); }
    if (!C) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u); s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u); sp += 24u; }
    if (!C) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = 0x1u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[18]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00246128:;
    r0 = 0x7e000000u;
    (void)_cfg_sub_f(r0, (r4 << 1u), N, Z, C, V);
    if (C) { s[19] = s[18]; }
    if (C) { s[17] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[16])); }
    if (C) { goto L_0024617c; }
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[16])));
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = 0x3f000000u;
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = s[17];
    r0 = __h18_call_003f6f90(r0, r1, r2, r3);
    s[0] = r0;
    _cfg_logic_f((r4) & (0x80000000u), N, Z);
    s[1] = 0xc0000000u;
    if (!Z) { s[18] = 0xbfc90000u; }
    if (!Z) { s[19] = 0xb9fdaa22u; }
    if (Z) { s[18] = 0x3fc90000u; }
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    if (Z) { s[19] = 0x39fdaa22u; }
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_0024617c:;
    s[0] = 0x3d1cfe24u;
    s[3] = 0x3cd88ac7u;
    s[4] = 0x3d38671eu;
    s[2] = 0x3d99931bu;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    s[0] = 0x3e2aaaafu;
    s[1] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[17]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[18]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x0027549c, 312)
// 74 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0027549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027549c");
extern "C" u32 __h18_lift_0027549c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r4 = 0x0u;
    r6 = r4;
    r9 = 0x1u;
    r7 = 0x447e70u;
    r8 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = 0x0u;
    s[16] = 0x3f800000u;
L_002754c0:;
    r0 = _cfg_rd32(r7);
    r1 = (r4) + ((r4 << 3u));
    r5 = (r0) + ((r1 << 3u));
    { u32 _a = (r5 + 0x14u); u32 _wb = (r5 + 0x14u); r0 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002755b0; }
    r0 = _cfg_rd8((r8 + 0x22u));
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r1);
    r2 = (r0) & (0x2u);
    if (Z) { goto L_00275510; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002755b0; }
    r0 = (r0) | (0x2u);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    goto L_002755b0;
L_00275510:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027552c; }
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r9);
L_0027552c:;
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002755b0; }
    r0 = _cfg_rd8((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275574; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r2 = (r5) + (0x4u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = _cfg_rd32((r5 + 0x28u));
    s[1] = _cfg_rd32((r5 + 0x1cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
L_00275574:;
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002755ac; }
    r0 = _cfg_rd32((r5 + 0x28u));
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_002755ac:;
    _cfg_wr8((r5 + 0x1u), r6);
L_002755b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002754c0; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x002ac72c, 312)
// 77 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002ac72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002ac72c");
extern "C" u32 __h18_lift_002ac72c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r6 = r2;
    r5 = r0;
    r2 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x8u), r2);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = sp;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ac858; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(sp);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r7 = r0;
    r1 = r0;
    r2 = 0x0u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0014d2a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ac858; }
    r0 = r7;
    r0 = __h18_call_002a7dd8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r4) + ((r0 << 2u));
    r1 = (r0) + (0x4u);
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_002ac858; }
    r2 = r4;
    r1 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = 0x4145a4u;
    r0 = (r6) + (r4);
    r2 = 0x1u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r0, r1);
    r1 = r6;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_00150e38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_002ac840; }
L_002ac814:;
    r1 = r4;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    r2 = r0;
    r1 = r4;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_0014c3ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_002ac814; }
L_002ac840:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(sp);
    r2 = r6;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_002ac858:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e6f34, 312)
// 66 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 48 bytes.
extern "C" u32 __h18_lift_002e6f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e6f34");
extern "C" u32 __h18_lift_002e6f34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r7 = 0x44ea80u;
    r4 = 0x400001u;
    sp = (sp) - (0xccu);
    r5 = sp;
    r0 = _cfg_rd32((r7 + 0x48u));
    r6 = (0x2e6f54u) + (0xf0u);
    r1 = (0x2e6f58u) + (0xfcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e6f90; }
    r0 = __h18_call_002f2a5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = r5;
    r0 = __h18_call_002e706c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = (r5) + (0x32u);
    r0 = __h18_call_002f2e3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x48u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x64u), r0);
    if (Z) { goto L_002e6fb4; }
    goto L_002e6fdc;
L_002e6f90:;
    r0 = r1;
    r0 = __h18_call_0025036c(r0, r1, r2, r3);
    r2 = 0x64u;
    r1 = 0xb6u;
    _cfg_wr32((r7 + 0x48u), r0);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    /* nop */
    /* nop */
    goto L_002e6fdc;
L_002e6fb4:;
    r0 = _cfg_rd32((r7 + 0x48u));
    r1 = r6;
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { _cfg_wr32((sp + 0x64u), r5); }
    if (Z) { goto L_002e7030; }
    r0 = _cfg_rd32((r7 + 0x48u));
    r0 = __h18_call_00250368(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x48u), r5);
L_002e6fdc:;
    r0 = _cfg_rd32((sp + 0x64u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x400000u; }
    if (Z) { goto L_002e7030; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002e7030; }
    r0 = _cfg_rd32((r7 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e7030; }
    r0 = 0x4d8bd0u;
    r1 = (sp) + (0x32u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r3 = sp;
    r2 = (0x2e7018u) + (0x2cu);
    r1 = (0x2e701cu) + (0x44u);
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x14u));
    r1 = (sp) + (0x68u);
    r0 = r0;
    r4 = 0x400002u;
L_002e7030:;
    sp = (sp) + (0xccu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130e6c, 316)
// 73 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_00130e6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_00130e6c");
extern "C" u32 __h18_lift_00130e6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0x28u);
    r8 = (sp) + (0x54u);
    { u32 _b = r8;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r8 = (sp) + (0x48u);
    r6 = _cfg_rd32((sp + 0x50u));
    { u32 _b = r8;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r8 = _cfg_rd8((r0 + 0x1f4u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00130ea8; }
    r10 = 0x1u;
    _cfg_wr8((r0 + 0x1f4u), r10);
    r9 = 0x0u;
    _cfg_wr8((r0 + 0x1f6u), r7);
    _cfg_wr8((r0 + 0x1f7u), r9);
L_00130ea8:;
    _cfg_wr32((r0 + 0x1f0u), r4);
    r8 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x20u), r6);
    r6 = 0x472364u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r12);
    }
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00130efc; }
    r0 = (r6) + (0x0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130efc; }
    r0 = 0x4ea4c8u;
    r0 = __h18_call_00140910(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x1409b0u;
    r0 = r0;
    r0 = (r6) + (0x0u);
    /* nop/hint */
    r0 = r0;
L_00130efc:;
    r0 = _cfg_rd32(r6);
    r6 = 0x4ea4c8u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00130f40; }
    r0 = 0x472364u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130f40; }
    r0 = (r6) + (0x0u);
    r0 = __h18_call_00140910(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x1409b0u;
    r0 = r0;
    r0 = 0x472364u;
    /* nop/hint */
    r0 = r0;
L_00130f40:;
    r0 = 0x1408f0u;
    r2 = 0x4ea4c8u;
    _cfg_wr32((sp + 0x8u), r4);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    if (!Z) { goto L_00130f64; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (sp) + (0x18u); }
    if (!Z) { goto L_00130f68; }
L_00130f64:;
    r3 = 0x0u;
L_00130f68:;
    r1 = 0x14c3e0u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0013a234(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_00146f1c(r0, r1, r2, r3);
    r0 = _cfg_asr32(r4, 31u);
    sp = (sp) + (0x28u);
    r0 = (r0) + (0x1u);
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

// DECOMP_FUNC(0x00153e50, 316)
// 72 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00153e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00153e50");
extern "C" u32 __h18_lift_00153e50(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    r4 = r1;
    r8 = 0x80000000u;
    r0 = _cfg_rd32((r1 + 0x220u));
    r7 = 0x4652a0u;
    r1 = 0x1u;
    r6 = 0xf02c0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r9 = 0xbf02c1u;
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r3 = _cfg_rd32(r7); }
    if (Z) { r1 = (r4) + (0x8cu); }
    if (Z) { goto L_00153ea0; }
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00153ec4; }
    goto L_00153f1c;
L_00153ea0:;
    _cfg_wr32((r3 + 0x4u), r6);
    r2 = r9;
    r0 = (r3) + (0x8u);
    _cfg_wr32(r3, r8);
    r0 = __h18_call_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r7, r0);
    goto L_00153f40;
L_00153ec4:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00153f1c; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_00153f1c:;
    r0 = _cfg_rd32(r7);
    r1 = 0x4efd6cu;
    r2 = r9;
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r6);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r7, r0);
L_00153f40:;
    r1 = 0x80000003u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = (r4) + (0x1bcu);
    r2 = r9;
    r1 = r3;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r7, r0);
    _cfg_wr32((r5 + 0x1cu), r4);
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

// DECOMP_FUNC(0x002112c4, 316)
// 78 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002112c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002112c4");
extern "C" u32 __h18_lift_002112c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r0 + 0xd68u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002113f0; }
    r6 = 0x43daa8u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_0026f9f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002113f0; }
    r7 = 0x1u;
    _cfg_wr8((r4 + 0xd65u), r7);
    r2 = _cfg_rd32((r4 + 0xd70u));
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x0u;
    r2 = r7;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = (r4) + (0xd70u);
    _cfg_wr8((r4 + 0xd74u), r7);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd70u));
    r8 = 0x0u;
    r5 = (r4) + (0xd70u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211354; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r8);
L_00211354:;
    r5 = (r4) + (0xc00u);
    r0 = _cfg_rd32((r4 + 0xd6cu));
    r5 = (r5) + (0x16cu);
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211384; }
    r5 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_00211384:;
    r5 = (r4) + (0xc00u);
    _cfg_wr32((r4 + 0xd6cu), r8);
    r0 = _cfg_rd32((r4 + 0xd78u));
    r5 = (r5) + (0x178u);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32(r5, r8);
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c5918(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_002e17a8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xf4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0xd04u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r5 = 0x2u;
    _cfg_wr32((r4 + 0xd2cu), r7);
L_002113f0:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0021f480, 316)
// 74 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0021f480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021f480");
extern "C" u32 __h18_lift_0021f480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[504];
    _cfg_zero_sp(sp_buf, 504u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 504));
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
    sp = (sp) - (0x178u);
    r5 = r0;
    r6 = r1;
    r4 = _cfg_rd32((sp + 0x198u));
    r8 = r2;
    r7 = r3;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035a154(r0, r1, r2, r3);
    r10 = 0x464fa8u;
    r0 = _cfg_rd32((r10 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0021f59c; }
    r0 = _cfg_rd32((r10 + 0x4u));
    r3 = _cfg_rd8((r0 + 0xbu));
    r2 = _cfg_rd8((r0 + 0xau));
    r1 = _cfg_rd8((r0 + 0x9u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0x0u;
    r3 = _cfg_rd8((r0 + 0x8u));
    r1 = _cfg_rd32(r0);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00359c28(r0, r1, r2, r3);
    r3 = r6;
    r2 = r8;
    r1 = 0x2u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00359c9c(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002b5c2c(r0, r1, r2, r3);
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r3 = r5;
    r1 = 0x4u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00359c9c(r0, r1, r2, r3);
    r2 = r4;
    r1 = r7;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00359ef8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r10 + 0x4u));
    r4 = 0xc8810beau;
    r2 = 0x1u;
    r3 = _cfg_rd32((r1 + 0xcu));
    r1 = (r1 + 0xcu);
    r0 = _cfg_rd32((r1 + 0xcu));
    r1 = (sp) + (0x10u);
    r0 = __h18_call_00357c34(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r9 = r0;
    if (!N) { goto L_0021f584; }
    r1 = 0xe0a1086cu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = (r1) | ((r1 >> 31u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0021f584; }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { r1 = 0xc8e10865u; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0021f584; }
    r1 = 0xc8e10866u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x3u); }
L_0021f584:;
    r0 = _cfg_rd32((r10 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0024f07c(r0, r1, r2, r3);
L_0021f59c:;
    sp = (sp) + (0x178u);
    r0 = r9;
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

// DECOMP_FUNC(0x00221d24, 316)
// 76 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00221d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00221d24");
extern "C" u32 __h18_lift_00221d24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x40u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_0018a004(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221d68; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00221dcc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00221e48; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_00221e4c; }
    goto L_00221e48;
L_00221d68:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00221e48; }
    r1 = 0x403690u;
    r0 = sp;
    { u32 _a = (r4 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r6 = 0x1u;
    _cfg_wr8((r4 + 0x1cu), r6);
    r1 = 0x40366cu;
    r0 = sp;
    { u32 _a = (r4 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x38u;
    r0 = sp;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_00221e48;
L_00221dcc:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221de8; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00221e48; }
L_00221de8:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221e34; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x18u));
    s[0] = 0x0u;
    r1 = 0x0u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
L_00221e34:;
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_00221e48:;
    r0 = 0x0u;
L_00221e4c:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023ac88, 316)
// 75 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0023ac88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023ac88");
extern "C" u32 __h18_lift_0023ac88(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x5u;
    _cfg_wr32((r0 + 0x2cu), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023acdc; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r2 = _cfg_rd32(r1);
    r1 = 0x0u;
    _cfg_wr8((r2 + 0x1f6u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x24u));
    r2 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr8((r2 + 0x1f6u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x1u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0023acdc:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = (r0) + ((r1 << 2u));
    r6 = r2;
    r7 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = _cfg_rd32((r4 + 0xcu));
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023ad58; }
    r1 = (r5) + (0x44u);
    s[2] = s[16];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x15555cu; }
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), s[0]);
    _cfg_wr8((r5 + 0x58u), r7);
    r0 = _cfg_rd32((r4 + 0xcu));
    if (!Z) { r1 = 0x151404u; }
    _cfg_wr32((r0 + 0x40u), s[17]);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr8((r0 + 0x58u), r7);
L_0023ad58:;
    r5 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023adac; }
    r1 = (r5) + (0x44u);
    s[2] = s[16];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x15555cu; }
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), s[0]);
    _cfg_wr8((r5 + 0x58u), r7);
    r0 = _cfg_rd32((r4 + 0x18u));
    if (!Z) { r1 = 0x151404u; }
    _cfg_wr32((r0 + 0x40u), s[17]);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr8((r0 + 0x58u), r7);
L_0023adac:;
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

// DECOMP_FUNC(0x002710a4, 316)
// 75 ARM instructions through pop {r4, r5, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002710a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002710a4");
extern "C" u32 __h18_lift_002710a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r0 = 0x447e28u;
    sp = (sp) - (0x104u);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x64u));
    r1 = 0x404594u;
    r0 = sp;
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x64u));
    r1 = 0x40457cu;
    r0 = (sp) + (0x80u);
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r5 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x64u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271168; }
    r1 = _cfg_rd32((r4 + 0x64u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_0028a04c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8cu), r0);
    r1 = _cfg_rd32((r4 + 0x64u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_00289fdc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x90u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271148; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00271180; }
    r0 = r1;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8cu), r5);
L_00271148:;
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027115c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x90u), r5);
L_0027115c:;
    sp = (sp) + (0x104u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00271168:;
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8cu), r0);
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x90u), r0);
L_00271180:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x8cu));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x94u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = (r4) + (0x68u);
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x98u), r0);
    r0 = _cfg_rd32((r4 + 0x8cu));
    r1 = (r4) + (0x68u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x94u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    sp = (sp) + (0x104u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e48c, 316)
// 76 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c");
extern "C" u32 __h18_lift_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dd20u;
    r4 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
L_0029e49c:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = r2;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xdu, N, Z, C, V);
    if (N != V) { goto L_0029e49c; }
    r1 = _cfg_rd32((r5 + 0x750u));
    r0 = 0x1u;
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r5) + (0x400u);
    r1 = (r1) + (0x344u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    if (N != V) { goto L_0029e54c; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x750u));
    r2 = _cfg_rd32((r5 + 0x754u));
    r4 = (r0) + (r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd8(r4); }
    r1 = 0x0u;
    if (!Z && (N == V)) { r0 = (r0) & (0x7fu); }
    if (Z || (N != V)) { goto L_0029e53c; }
L_0029e508:;
    r3 = (r5) + (r1);
    r3 = _cfg_rd8((r3 + 0x758u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_0029e530; }
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x388u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0029e53c;
L_0029e530:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029e508; }
L_0029e53c:;
    r0 = _cfg_rd8(r4);
    r0 = (r0) & (0x80u);
    r0 = (((r0 >> 7u)) >= 32u ? 0u : ((r0) >> (((r0 >> 7u)) & 31u)));
    _cfg_wr8((r5 + 0x74du), r0);
L_0029e54c:;
    r0 = _cfg_rd8((r5 + 0x74eu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0029e5b8; }
    r0 = __h18_call_0028d838(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r5 + 0x7f4u), r0);
    if (Z) { goto L_0029e5ac; }
    r0 = __h18_call_00220c10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r5 + 0x7f5u), r0);
    if (!Z) { goto L_0029e5a4; }
    r0 = 0x0u;
    r0 = __h18_call_002cc1f4(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002cc1f4(r0, r1, r2, r3);
    r3 = r0;
    r0 = (r5) + (0x700u);
    r2 = r4;
    r1 = (0x29e5a0u) + (0x20u);
    r0 = (r0) + (0xf6u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_0029e5a4:;
    r0 = 0x0u;
    r0 = __h18_call_002954b8(r0, r1, r2, r3);
L_0029e5ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x5u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0029e5b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021ecac, 320)
// 79 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0021ecac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021ecac");
extern "C" u32 __h18_lift_0021ecac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r8 = 0x4398d0u;
    r6 = r0;
    r4 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021eda0; }
    r2 = _cfg_rd32((r4 + 0xa4u));
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = (r4) + (0xa4u);
    _cfg_wr8((r4 + 0xa8u), r1);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa4u));
    r7 = 0x0u;
    r5 = (r4) + (0xa4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ed24; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r7);
L_0021ed24:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ed58; }
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ed54; }
    r5 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_0021ed54:;
    _cfg_wr32((r4 + 0xb0u), r7);
L_0021ed58:;
    r0 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ed6c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xacu), r7);
L_0021ed6c:;
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0xc0u), r1);
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xa0u), r7); }
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0024f15c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x80u), r7);
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r7);
L_0021eda0:;
    r0 = _cfg_rd32((r6 + 0x30u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0021edc8; }
    r0 = _cfg_rd32((r6 + 0x30u));
    sp = (sp) + (0x10u);
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0021edc8:;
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

// DECOMP_FUNC(0x0023b03c, 320)
// 75 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0023b03c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EnemyGrRenderer_func_0023b03c");
extern "C" u32 __h18_lift_0023b03c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0xcu;
    r2 = 0x420378u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = 0x3574ecu;
    r2 = 0x70u;
    r0 = (r0) + (0x170u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x3574e0u;
    r3 = 0xcu;
    r2 = 0x14u;
    r0 = (r0) + (0x540u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r6 = 0x0u;
    r5 = (r0) - (0x6a0u);
    _cfg_wr32((r0 - 0x6a0u), r6);
    r0 = (r0) - (0x400u);
    r1 = 0x150u;
    r0 = (r0) - (0x29cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    s[16] = 0x0u;
    r4 = 0x0u;
L_0023b0a0:;
    r0 = (r5) + (r4);
    r1 = ((r4 << 3u)) - (r4);
    _cfg_wr8((r0 + 0x154u), r6);
    r0 = (r5) + ((r1 << 4u));
    r0 = (r0) + (0x160u);
    r0 = __h18_call_0023d460(r0, r1, r2, r3);
    r1 = (r4) + ((r4 << 2u));
    r4 = (r4) + (0x1u);
    r0 = (r5) + ((r1 << 2u));
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    _cfg_wr8((r0 + 0x6a0u), r6);
    r0 = (r0 + 0x6a0u);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    if (!C) { goto L_0023b0a0; }
    _cfg_wr32((r5 + 0x790u), r6);
    r5 = (r5 + 0x790u);
    r0 = 0x3ff804u;
    _cfg_wr32((r5 + 0x4u), r6);
    r4 = (r5) - (0x7a0u);
    r1 = 0xbu;
    _cfg_wr8((r5 + 0x8u), r6);
    r0 = r0;
    r6 = 0x1u;
    r5 = 0x80u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = (r0) + ((r0 << 3u));
    r3 = (((r0 << 4u)) >= 32u ? 0u : ((r3) << (((r0 << 4u)) & 31u)));
    r0 = 0x10000u;
    r0 = __h18_call_002bf798(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x3ff804u;
    r1 = 0xcu;
    r0 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = (r0) + ((r0 << 1u));
    r3 = (((r0 << 2u)) >= 32u ? 0u : ((r3) << (((r0 << 2u)) & 31u)));
    r0 = 0x10000u;
    r0 = __h18_call_002bf798(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    sp = (sp) + (0x8u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027fbc8, 320)
extern "C" float h4_original_deadzone(float*, float) __asm__("func_0019fe4c");
extern "C" s32 script_vm_func_0027fbc8(f32* out_x, f32* out_y, u32 mode) {
    const auto* state = reinterpret_cast<const u8*>(0x004650a0);
    const auto* calibration = *reinterpret_cast<const u8* const*>(state);
    const u8 selector = calibration[0x18];
    const u32 axis = selector == 0 ? 0 : selector == 1 ? 1 : 2;
    const auto* lo = reinterpret_cast<const s16*>(calibration + 0x0c);
    const auto* hi = reinterpret_cast<const s16*>(calibration + 0x12);
    const f32 span = static_cast<f32>(static_cast<s32>(hi[axis]) - static_cast<s32>(lo[axis]));
    if (mode >= 2 || *reinterpret_cast<const u32*>(state + 4) < mode) return 0;
    const u32 flags = *reinterpret_cast<const u32*>(state + 8);
    const auto* sample = reinterpret_cast<const u8*>(flags & 1 ? 0x004e3c48 : 0x004e3c28 + mode * 16);
    f32 x = static_cast<f32>(*reinterpret_cast<const s16*>(sample + 0x0c)) / span;
    f32 y = static_cast<f32>(*reinterpret_cast<const s16*>(sample + 0x0e)) / span;
    const f32 threshold = *reinterpret_cast<const f32*>(state + 0x14);
    if (threshold != 0.0f) {
        h4_original_deadzone(&x, threshold);
        h4_original_deadzone(&y, threshold);
        if (x == 0.0f && y == 0.0f) return 0;
    }
    if (out_x) *out_x = x;
    if (out_y) *out_y = y;
    return 1;
}

// DECOMP_FUNC(0x00287590, 320)
// 78 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00287590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287590");
extern "C" u32 __h18_lift_00287590(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002876ac; }
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00287638; }
    r0 = 0x4c53c4u;
    r5 = (r0) + (0x0u);
    r0 = _cfg_rd32((r0 + 0x1cu));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00287628; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00287628; }
L_002875d4:;
    r4 = 0x3cu;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002876ac; }
    r0 = 0x4c53c4u;
    r2 = 0x44e098u;
    r3 = 0x1eu;
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0028767c; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_00287668; }
    r1 = (r1) & ~(0x20u);
    r1 = (r1) | (0x40u);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r2 + 0x4u), r0);
    goto L_0028767c;
L_00287628:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (!Z) { goto L_002875d4; }
L_00287638:;
    r6 = 0x0u;
    r5 = 0x3cu;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002876ac; }
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0032c94c(r0, r1, r2, r3);
L_00287668:;
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { goto L_0028767c; }
    _cfg_wr32((r0 + 0x8u), r3);
    r0 = (r0 + 0x8u);
    r1 = (r1) | (0x8u);
    _cfg_wr32((r0 + 0x14u), r1);
L_0028767c:;
    r1 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r5) + (0x20u);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_002876ac; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_002876b0; }
    r1 = (r1) & ~(0x20u);
    r1 = (r1) | (0x40u);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r2 + 0x4u), r0);
L_002876ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002876b0:;
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { goto L_002876ac; }
    _cfg_wr32((r0 + 0x8u), r3);
    r0 = (r0 + 0x8u);
    r1 = (r1) | (0x8u);
    _cfg_wr32((r0 + 0x14u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015891c, 324)
// 76 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0015891c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015891c");
extern "C" u32 __h18_lift_0015891c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r8 = (r1) + (r2);
    r10 = 0x473530u;
    r6 = 0x4ead78u;
    r9 = 0x0u;
    r0 = _cfg_rd32(r10);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00158974; }
    r0 = (r10) + (0x0u);
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158974; }
    r0 = (r6) - (0x4u);
    r2 = 0x100000u;
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    r1 = 0x15c724u;
    _cfg_wr32(r0, r9);
    r0 = r0;
    r0 = (r10) + (0x0u);
    r0 = r0;
L_00158974:;
    r0 = 0x4ead74u;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r10);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001589c4; }
    r0 = 0x473530u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001589c4; }
    r0 = 0x4ead74u;
    r2 = 0x100000u;
    r1 = 0x15c724u;
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32(r0, r9);
    r0 = r0;
    r0 = 0x473530u;
    /* nop */
    r0 = r0;
L_001589c4:;
    r0 = 0x4ead78u;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00158a48; }
L_001589d0:;
    r1 = (r4) - (0x4u);
    r0 = r4;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) - (0x4u);
    r2 = r8;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    r5 = r4;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00158a3c; }
    r0 = 0x473530u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00158a3c; }
    r0 = 0x4ead74u;
    r2 = 0x100000u;
    r1 = 0x15c724u;
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32(r0, r9);
    r0 = r0;
    r0 = 0x473530u;
    /* nop */
    r0 = r0;
L_00158a3c:;
    r0 = 0x4ead78u;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_001589d0; }
L_00158a48:;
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

// DECOMP_FUNC(0x0027ff10, 324)
// 74 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0027ff10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ff10");
extern "C" u32 __h18_lift_0027ff10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = 0x447538u;
    s[1] = 0x430c0000u;
    r1 = 0xau;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    r0 = (r0) & (0x1u);
    _cfg_wr32(r5, r0);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    s[16] = _cfg_rd32((r0 + 0x24u));
    s[17] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = (~(0x9u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r1 = 0xfu;
    r0 = (~(0xeu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r1 = 0xfu;
    r0 = (~(0xeu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[2] = r0;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0]));
    if (Z) { goto L_0027ffac; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { goto L_0027ffb0; }
L_0027ffac:;
    _cfg_wr32(r5, r0);
L_0027ffb0:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x21cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027fff0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00280010; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00280030; }
    r1 = _cfg_rd32(r5);
    s[1] = s[17];
    s[0] = s[18];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0xfefffe07u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r1) - (r0);
    return __h18_call_002920e4(r0, r1, r2, r3);
L_0027fff0:;
    r1 = _cfg_rd32(r5);
    s[1] = s[17];
    s[0] = s[18];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0xfefffe0bu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r1) - (r0);
    return __h18_call_002920e4(r0, r1, r2, r3);
L_00280010:;
    r1 = _cfg_rd32(r5);
    s[1] = s[17];
    s[0] = s[18];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x10001f7u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (r1);
    return __h18_call_002920e4(r0, r1, r2, r3);
L_00280030:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354818, 324)
// 77 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00354818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354818");
extern "C" u32 __h18_lift_00354818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = _cfg_rd8((r2 + 0x4u));
    sp = (sp) - (0x48u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_0035485c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_0035485c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00354858; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0035485c; }
L_00354858:;
    r0 = 0x0u;
L_0035485c:;
    r3 = _cfg_rd32(r2);
    r1 = (r0) | (0x40000u);
    r0 = _cfg_rd8((r2 + 0x5u));
    r2 = (r3) & ~(0xf00000u);
    r0 = (r0) | ((r2 << 8u));
    r2 = 0x0u;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0x1u;
    r1 = (sp) + (0x18u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_003522ec(r0, r1, r2, r3);
    r4 = 0xd8a083fau;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_003548ac; }
    r1 = 0xc8813894u;
    r0 = r6;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003548ac:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0035491c; }
    r3 = 0x1u;
    r2 = (sp) + (0x10u);
    r1 = r3;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_0035249c(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_003548f0; }
    r1 = (r0 << 22u);
    r1 = (r1 >> 22u);
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_003548f0; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00354900; }
L_003548f0:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { r1 = 0xc8a0802bu; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_00354914; }
L_00354900:;
    r1 = 0xc8813887u;
    r0 = r6;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00354914:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00354930; }
L_0035491c:;
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00354930:;
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003589c8, 324)
// 80 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_003589c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003589c8");
extern "C" u32 __h18_lift_003589c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x12u;
    r2 = 0x1u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r4);
    r3 = (sp) + (0xcu);
    r2 = 0x18cu;
    r1 = (r4) + (0x10u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = 0xfdc00000u;
    (void)_cfg_sub_f(r1, (r0 << 22u), N, Z, C, V);
    if (Z) { goto L_00358ae0; }
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358a50; }
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00358a3c; }
    r0 = _cfg_rd16((r4 + 0x10u));
    r1 = (r0) - (0x6800u);
    r1 = _cfg_sub_f(r1, 0x68u, N, Z, C, V);
    if (Z) { goto L_00358a84; }
L_00358a3c:;
    r0 = r4;
    r0 = __h18_call_00238e40(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    /* nop/hint */
    goto L_00358ae0;
L_00358a50:;
    r0 = r4;
    r0 = __h18_call_00238e40(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32(sp, r0);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x0u;
    r2 = r3;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00358a84:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r6 = (sp) + (0x10u); }
    if (!C || Z) { goto L_00358afc; }
L_00358a98:;
    r0 = (r4) + ((r5 << 4u));
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_00358fa4(r0, r1, r2, r3);
    _cfg_wr32(sp, r6);
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r3 = 0x0u;
    r0 = r4;
    r12 = _cfg_rd32((r2 + 0x8u));
    r2 = 0xbu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00358aec; }
    r0 = r4;
    r0 = __h18_call_00238e40(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_00358afc; }
L_00358ae0:;
    sp = (sp) + (0x18u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00358aec:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00358a98; }
L_00358afc:;
    r0 = _cfg_rd32((sp + 0xcu));
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c65d0, 324)
// 78 ARM instructions through pop {r4, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_003c65d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c65d0");
extern "C" u32 __h18_lift_003c65d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4342c8u;
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r1 = r2;
    if (!C) { switch (r2) { case 0u: goto L_003c6608; case 1u: goto L_003c664c; case 2u: goto L_003c666c; case 3u: goto L_003c6694; case 4u: goto L_003c66a8; case 5u: goto L_003c66c0; case 6u: goto L_003c66d8; case 7u: goto L_003c66f0; default: break; } }
L_003c65e4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c6608:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_003c6630; }
    r1 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_003c65e4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_003d8acc(r0, r1, r2, r3);
L_003c6630:;
    /* nop/hint */
    r0 = __h18_call_003d8acc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x20u);
L_003c6644:;
    _cfg_wr32((r0 + 0x634u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c664c:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x634u));
    if (!Z) { r1 = (r1) | (0x40u); }
    if (Z) { r1 = (r1) & ~(0x40u); }
    goto L_003c6644;
L_003c666c:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x634u));
    if (!Z) { r1 = (r1) | (0x80u); }
    if (Z) { r1 = (r1) & ~(0x80u); }
    if (Z) { _cfg_wr32((r0 + 0x634u), r1); }
    if (Z) { goto L_003c65e4; }
    goto L_003c6644;
L_003c6694:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x4342ccu;
    goto L_003c66b8;
L_003c66a8:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x4342d0u;
L_003c66b8:;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c66c0:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c66d8:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c66f0:;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d044c, 324)
// 76 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_003d044c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d044c");
extern "C" u32 __h18_lift_003d044c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = 0x4342c8u;
    s[0] = 0x40c00000u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = _cfg_rd32((r1 + 0x56cu));
    r0 = _cfg_rd32(r5);
    s[16] = 0x41000000u;
    if (Z) { goto L_003d04bc; }
    (void)_cfg_sub_f(r1, 0xfu, N, Z, C, V);
    if (!Z) { goto L_003d04ac; }
    r1 = _cfg_rd32((r0 + 0x634u));
    r2 = 0x1u;
    r1 = (r1) | (0x100000u);
    _cfg_wr32((r0 + 0x634u), r1);
    r1 = 0x32u;
    r0 = __h18_call_0023cd20(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32(r5);
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x32u;
    r0 = __h18_call_0023cccc(r0, r1, r2, r3);
L_003d04ac:;
    r0 = _cfg_rd32((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x41u, N, Z, C, V);
    if (!C || Z) { goto L_003d0564; }
    goto L_003d0570;
L_003d04bc:;
    r2 = (r0) + (0x400u);
    (void)_cfg_sub_f(r1, 0xfu, N, Z, C, V);
    s[1] = _cfg_rd32((r2 + 0x298u));
    if (Z) { goto L_003d04e0; }
    (void)_cfg_sub_f(r1, 0x23u, N, Z, C, V);
    if (Z) { goto L_003d0510; }
    (void)_cfg_sub_f(r1, 0x29u, N, Z, C, V);
    if (!Z) { goto L_003d0558; }
    goto L_003d054c;
L_003d04e0:;
    r2 = 0x1u;
    r1 = 0x32u;
    r0 = __h18_call_0023cd20(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32(r5);
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x32u;
    r0 = __h18_call_0023cccc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003d0558;
L_003d0510:;
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[0] = 0x3f000000u;
    r2 = 0x1u;
    r1 = 0x6u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r0 = __h18_call_0023cd20(r0, r1, r2, r3);
    r3 = 0x1u;
    r0 = _cfg_rd32(r5);
    r2 = r3;
    r1 = 0x6u;
    s[0] = 0x0u;
    r0 = __h18_call_0023cccc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003d0558;
L_003d054c:;
    r2 = 0x2u;
    r1 = 0x0u;
    r0 = __h18_call_003d88cc(r0, r1, r2, r3);
L_003d0558:;
    r0 = _cfg_rd32((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (C && !Z) { goto L_003d0570; }
L_003d0564:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d0570:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002513bc, 328)
// 79 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002513bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002513bc");
extern "C" u32 __h18_lift_002513bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    sp = (sp) - (0x8u);
    r7 = r2;
    r1 = 0x43dcf0u;
    r9 = _cfg_rd32((sp + 0x28u));
    r8 = r3;
    r4 = _cfg_rd32(r1);
    r1 = (r0) + (0x57u);
    r0 = 0x19u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_002514cc; }
    r0 = (r4) + (0x20cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r10);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r9 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00251450; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_00251450:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x4fu;
    r1 = 0x19u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_002514bc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002514bc:;
    sp = (sp) + (0x8u);
    s[0] = 0x3f800000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002bf710(r0, r1, r2, r3);
L_002514cc:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x4eu;
    r1 = 0x19u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x002adf2c, 328)
// 80 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002adf2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_002adf2c");
extern "C" u32 __h18_lift_002adf2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r5 = r1;
    r6 = r2;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = _cfg_rd32((sp + 0x2cu));
    s[17] = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[17])));
    _cfg_wr32((r0 + 0x64u), r8);
    r1 = _cfg_rd8s((r0 + 0x30u));
    s[16] = 0x0u;
    r2 = 0x3u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    r9 = 0x0u;
    _cfg_wr32((r0 + 0x68u), s[0]);
    _cfg_wr32((r0 + 0x78u), r2);
    _cfg_wr32((r0 + 0x6cu), s[16]);
    _cfg_wr32((r0 + 0x70u), s[16]);
    if (Z) { goto L_002adf90; }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002adf94; }
L_002adf90:;
    _cfg_wr32((r4 + 0x24u), r9);
L_002adf94:;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r8 = (r4) + (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    if (!Z) { goto L_002ae008; }
    r0 = r4;
    _cfg_wr8((r4 + 0x30u), r5);
    r0 = __h18_call_002a8978(r0, r1, r2, r3);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002adffc; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002adffc; }
    r1 = 0x1u;
    r0 = __h18_call_002aef6c(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    r2 = (~(0x0u));
    r0 = r4;
    r0 = __h18_call_002aedcc(r0, r1, r2, r3);
L_002adffc:;
    _cfg_wr32((r4 + 0x58u), s[16]);
    _cfg_wr32((r4 + 0x60u), s[16]);
    _cfg_wr32((r4 + 0x5cu), s[16]);
L_002ae008:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ae04c; }
    (void)_cfg_sub_f(r7, 0x7u, N, Z, C, V);
    if (!Z) { goto L_002ae044; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x24u), r1);
    _cfg_wr8((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x28u), s[16]);
    _cfg_wr32((r4 + 0x74u), r0);
    r0 = r4;
    r0 = __h18_call_002a8978(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x58u), s[16]);
    _cfg_wr32((r4 + 0x5cu), s[16]);
    _cfg_wr32((r4 + 0x60u), s[16]);
L_002ae044:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
L_002ae04c:;
    r0 = _cfg_rd32((r4 + 0x68u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x24u), r5);
    _cfg_wr32((r4 + 0x28u), s[0]);
    _cfg_wr8((r4 + 0x30u), r9);
    _cfg_wr32((r4 + 0x74u), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00381084, 328)
// 80 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00381084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381084");
extern "C" u32 __h18_lift_00381084(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = r2;
    r6 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r2 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32(r7); }
    if (Z) { r0 = r2; }
    if (Z) { r0 = __h18_call_002358dc(r0, r1, r2, r3); }
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[2] = 0x0u;
    r0 = s[1];
    s[1] = r0;
    r1 = (r7) + ((r0 << 4u));
    r5 = (r1) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[16], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00381100; }
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd32(r6);
    r0 = (r0) | (r1);
    goto L_003811b8;
L_00381100:;
    s[1] = _cfg_rd32((r7 + 0x4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00381148; }
    r0 = (r0) + (0x1u);
    r0 = (r7) + ((r0 << 4u));
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x2cu), r1);
    r0 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32(r6);
    r0 = (r0) | (r1);
    _cfg_wr32(r6, r0);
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
L_00381148:;
    s[1] = 0x3f800000u;
    r0 = r7;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    s[2] = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r5 + 0x4u));
    r0 = s[0];
    s[0] = _cfg_rd32((r5 + 0x8u));
    r0 = (r7) + ((r0 << 4u));
    r0 = (r0) + (0x10u);
    s[5] = _cfg_rd32(r0);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[16]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0xcu), s[2]);
    _cfg_wr32((r4 + 0x1cu), s[1]);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32(r6);
    r0 = (r0) & (r1);
    r0 = (r0) | (r2);
L_003811b8:;
    _cfg_wr32(r6, r0);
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

// DECOMP_FUNC(0x002950bc, 332)
// 68 ARM instructions through pop {pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_002950bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002950bc");
extern "C" u32 __h18_lift_002950bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[5] = 0x0u;
    s[6] = 0xbf800000u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp = (sp) - (0x24u);
    if (Z) { goto L_00295134; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[4] = 0x3e800000u;
    s[2] = 0x42093333u;
    s[1] = 0x461c4000u;
    s[0] = 0x3f800000u;
    if (Z) { goto L_00295188; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0029512c; }
    _cfg_wr32(sp, s[5]);
    _cfg_wr32((sp + 0x4u), s[5]);
    _cfg_wr32((sp + 0x8u), s[5]);
    _cfg_wr32((sp + 0xcu), s[5]);
    r0 = (sp) + (0x10u);
    s[3] = 0x41200000u;
    r2 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x1cu), s[5]);
    _cfg_wr32((sp + 0x20u), s[5]);
    r0 = sp;
    r0 = __h18_call_00258e38(r0, r1, r2, r3);
L_0029512c:;
    sp = (sp) + (0x24u);
    sp += 4u;
    return r0;
L_00295134:;
    s[0] = 0x40c9999au;
    _cfg_wr32(sp, s[5]);
    s[3] = 0x40900000u;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[3]);
    _cfg_wr32((sp + 0xcu), s[5]);
    r0 = (sp) + (0x10u);
    s[4] = 0x40333333u;
    s[2] = 0x420c0000u;
    s[1] = 0x46c80000u;
    s[0] = 0x3dcccccdu;
    r2 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x1cu), s[5]);
    _cfg_wr32((sp + 0x20u), s[5]);
    r0 = sp;
    r0 = __h18_call_00258e38(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    sp += 4u;
    return r0;
L_00295188:;
    s[7] = 0x41500000u;
    s[3] = 0x42f00000u;
    _cfg_wr32(sp, s[5]);
    _cfg_wr32((sp + 0x4u), s[7]);
    _cfg_wr32((sp + 0x8u), s[3]);
    _cfg_wr32((sp + 0xcu), s[5]);
    r0 = (sp) + (0x10u);
    r2 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x18u), s[5]);
    _cfg_wr32((sp + 0x1cu), s[5]);
    _cfg_wr32((sp + 0x20u), s[5]);
    r0 = sp;
    r0 = __h18_call_00258e38(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a2f1c, 332)
// 79 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c");
extern "C" u32 __h18_lift_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4ea81cu;
    s[2] = 0x3f800000u;
    s[0] = 0x40000000u;
    r0 = (r1) + (0x100u);
    r2 = (r0) + (0x4u);
    s[5] = _cfg_rd32(r0);
    r1 = (r1) + (0x140u);
    { u32 _b = r2;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    r2 = (r0) + (0x8u);
    s[1] = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    s[5] = s[2];
    s[3] = s[2];
    s[4] = s[2];
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    _cfg_wr32(r1, s[5]);
    s[5] = _cfg_rd32(r0);
    s[8] = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r2;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[7]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x4u), s[5]);
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[6] = _cfg_rd32(r0);
    s[7] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[6]) * _cfg_f32(s[7])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[5]);
    _cfg_wr32((r1 + 0xcu), s[1]);
    s[5] = _cfg_rd32(r0);
    s[8] = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r2;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    r2 = (r0) + (0x4u);
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x10u), s[5]);
    _cfg_wr32((r1 + 0x14u), s[4]);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[6] = _cfg_rd32(r0);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x18u), s[4]);
    _cfg_wr32((r1 + 0x1cu), s[1]);
    s[4] = _cfg_rd32(r0);
    s[5] = _cfg_rd32((r0 + 0xcu));
    { u32 _b = r2;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x20u), s[4]);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[6] = _cfg_rd32(r0);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x24u), s[0]);
    _cfg_wr32((r1 + 0x28u), s[3]);
    _cfg_wr32((r1 + 0x2cu), s[1]);
    _cfg_wr32((r1 + 0x30u), s[1]);
    _cfg_wr32((r1 + 0x34u), s[1]);
    r1 = (r1) + (0x38u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d5dd4, 332)
// 81 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002d5dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d5dd4");
extern "C" u32 __h18_lift_002d5dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x0u;
    r2 = 0x420768u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r3 = sp;
    r12 = r0;
    _cfg_wr32(sp, r0);
    r12 = _cfg_rd32((r12 - 0x30u));
    r0 = _cfg_rd32((r2 + 0x20u));
    _cfg_wr32((sp + r12), r0);
    r0 = _cfg_rd32((r2 + 0x24u));
    r2 = 0x2u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0xe7e3ffffu;
    if (Z) { goto L_002d5e50; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d5e64; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_002d5e78; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r0 = r3; }
    if (Z) { r0 = __h18_call_001ff988(r0, r1, r2, r3); }
    goto L_002d5e80;
L_002d5e50:;
    r0 = r3;
    r0 = __h18_call_0024ada8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002d5e80;
L_002d5e64:;
    r0 = r3;
    r0 = __h18_call_0024acf0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002d5e80;
L_002d5e78:;
    r0 = r3;
    r0 = __h18_call_002cbf38(r0, r1, r2, r3);
L_002d5e80:;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002d5ea0; }
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002d5ea0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = sp;
    if (Z) { goto L_002d5ed0; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d5ee4; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_002d5ef8; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0024acb8(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_002d5f00;
L_002d5ed0:;
    /* nop */
    r0 = __h18_call_0024ac80(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002d5f00;
L_002d5ee4:;
    /* nop */
    r0 = __h18_call_0024ac48(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002d5f00;
L_002d5ef8:;
    /* nop */
    r0 = __h18_call_0024ac10(r0, r1, r2, r3);
L_002d5f00:;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00106190, 336)
// 74 ARM instructions through pop {r4, r5, pc}; trailing data: 40 bytes.
extern "C" u32 __h18_lift_00106190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00106190");
extern "C" u32 __h18_lift_00106190(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = 0x446db0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x2u), r0); }
    if (Z || (N != V)) { goto L_0010629c; }
    (void)_cfg_sub_f(r0, 0x53u, N, Z, C, V);
    s[16] = 0x3f800000u;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0xcu), s[16]);
    if (Z || (N != V)) { goto L_001061e8; }
    r0 = (0x58u) - (r0);
    s[0] = r0;
    s[1] = 0x3e4ccccdu;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    goto L_00106204;
L_001061e8:;
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (N == V) { goto L_00106208; }
    r0 = (r0) - (0x2u);
    s[0] = r0;
    s[1] = 0x3d4ccccdu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_00106204:;
    _cfg_wr32((sp + 0xcu), s[0]);
L_00106208:;
    s[17] = 0x0u;
    s[0] = _cfg_rd32((sp + 0xcu));
    _cfg_vcmp_f(s[17], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00106288; }
    r1 = 0x0u;
    r0 = 0x2cu;
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r5 = 0x44ea00u;
    r1 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[4] = s[17];
    s[6] = s[16];
    s[2] = 0x42800000u;
    r3 = sp;
    r2 = r3;
    s[3] = s[2];
    s[8] = s[4];
    s[7] = s[6];
    s[5] = s[4];
    r1 = r2;
    r0 = r1;
    s[1] = 0x42b00000u;
    s[0] = 0x43000000u;
    r0 = __h18_call_002c1ca0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
L_00106288:;
    /* nop */
    r0 = __h18_call_0010ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r1) - (r0);
    r0 = (r0) - (0x1u);
L_0010629c:;
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x401u;
    r0 = __h18_call_002c522c(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016e0dc, 336)
// 70 ARM instructions through pop {pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_0016e0dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e0dc");
extern "C" u32 __h18_lift_0016e0dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8((r5 - 0x8u));
    r6 = _cfg_rd8((r5 - 0x1u));
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (!Z && (N == V)) { r12 = r6; }
    (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V);
    if (Z) { r12 = 0x3u; }
    r6 = (r3 >> 28u);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (N == V) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r6, 0x9u, N, Z, C, V);
    if (N != V) { r12 = r6; }
    if (N != V) { r7 = 0x4u; }
    if (N == V) { r7 = 0x1u; }
    _cfg_wr8(r5, r12);
    r12 = (r12) + (0xau);
    r3 = (((r7) & 0xFFu) >= 32u ? 0u : ((r3) << ((r7) & 31u)));
    r2 = _cfg_sub_f(r2, r7, N, Z, C, V);
    r8 = r10;
    r6 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r10 = r8;
    return r6;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r5);
    _cfg_wr32(sp + 4u, lr);
    r8 = r10;
    r0 = __h18_call_0016e438(r0, r1, r2, r3);
    r4 = (0x16e148u) + (0xacu);
    r4 = _cfg_rd8((r4 + r6));
    r10 = r8;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = __h18_lift_0016e0dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    lr = (0x16e160u) + (0xcu);
    if (!Z) { return __h18_call_0016e328(r0, r1, r2, r3); }
    r6 = (0x16e168u) - (0x150u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0016e8b8(r0, r1, r2, r3); case 1u: return __h18_call_0016e904(r0, r1, r2, r3); case 2u: return __h18_call_0016e9cc(r0, r1, r2, r3); case 3u: return __h18_call_0016ee48(r0, r1, r2, r3); case 4u: return __h18_call_0016ee6c(r0, r1, r2, r3); case 5u: return __h18_call_0016f010(r0, r1, r2, r3); case 6u: return __h18_call_0016f268(r0, r1, r2, r3); case 7u: return __h18_call_0016f5bc(r0, r1, r2, r3); case 8u: return __h18_call_0016f7f4(r0, r1, r2, r3); case 9u: return __h18_call_0016e4b8(r0, r1, r2, r3); case 10u: return __h18_call_0016fb34(r0, r1, r2, r3); case 11u: return __h18_call_0016fb50(r0, r1, r2, r3); case 12u: return __h18_call_0016fb98(r0, r1, r2, r3); case 13u: return __h18_call_0016fdfc(r0, r1, r2, r3); case 14u: return __h18_call_0016fe20(r0, r1, r2, r3); case 15u: return __h18_call_0016fec0(r0, r1, r2, r3); case 16u: return __h18_call_0016ffc4(r0, r1, r2, r3); case 17u: return __h18_call_001700cc(r0, r1, r2, r3); case 18u: return __h18_call_001701b4(r0, r1, r2, r3); case 19u: return __h18_call_0016e4b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x1u);
    r0 = __h18_lift_0016e0dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x2u), N, Z);
    lr = (0x16e188u) + (0xcu);
    if (!Z) { return __h18_call_0016e328(r0, r1, r2, r3); }
    r6 = (0x16e190u) - (0x178u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0016e8b8(r0, r1, r2, r3); case 1u: return __h18_call_0016e904(r0, r1, r2, r3); case 2u: return __h18_call_0016e9cc(r0, r1, r2, r3); case 3u: return __h18_call_0016ee48(r0, r1, r2, r3); case 4u: return __h18_call_0016ee6c(r0, r1, r2, r3); case 5u: return __h18_call_0016f010(r0, r1, r2, r3); case 6u: return __h18_call_0016f268(r0, r1, r2, r3); case 7u: return __h18_call_0016f5bc(r0, r1, r2, r3); case 8u: return __h18_call_0016f7f4(r0, r1, r2, r3); case 9u: return __h18_call_0016e4b8(r0, r1, r2, r3); case 10u: return __h18_call_0016fb34(r0, r1, r2, r3); case 11u: return __h18_call_0016fb50(r0, r1, r2, r3); case 12u: return __h18_call_0016fb98(r0, r1, r2, r3); case 13u: return __h18_call_0016fdfc(r0, r1, r2, r3); case 14u: return __h18_call_0016fe20(r0, r1, r2, r3); case 15u: return __h18_call_0016fec0(r0, r1, r2, r3); case 16u: return __h18_call_0016ffc4(r0, r1, r2, r3); case 17u: return __h18_call_001700cc(r0, r1, r2, r3); case 18u: return __h18_call_001701b4(r0, r1, r2, r3); case 19u: return __h18_call_0016e4b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x1000u);
    r11 = (r11) - (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x8u);
    r0 = __h18_lift_0016e0dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x4u), N, Z);
    lr = (0x16e1b4u) + (0xcu);
    if (!Z) { return __h18_call_0016e328(r0, r1, r2, r3); }
    r6 = (0x16e1bcu) - (0x1a4u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0016e8b8(r0, r1, r2, r3); case 1u: return __h18_call_0016e904(r0, r1, r2, r3); case 2u: return __h18_call_0016e9cc(r0, r1, r2, r3); case 3u: return __h18_call_0016ee48(r0, r1, r2, r3); case 4u: return __h18_call_0016ee6c(r0, r1, r2, r3); case 5u: return __h18_call_0016f010(r0, r1, r2, r3); case 6u: return __h18_call_0016f268(r0, r1, r2, r3); case 7u: return __h18_call_0016f5bc(r0, r1, r2, r3); case 8u: return __h18_call_0016f7f4(r0, r1, r2, r3); case 9u: return __h18_call_0016e4b8(r0, r1, r2, r3); case 10u: return __h18_call_0016fb34(r0, r1, r2, r3); case 11u: return __h18_call_0016fb50(r0, r1, r2, r3); case 12u: return __h18_call_0016fb98(r0, r1, r2, r3); case 13u: return __h18_call_0016fdfc(r0, r1, r2, r3); case 14u: return __h18_call_0016fe20(r0, r1, r2, r3); case 15u: return __h18_call_0016fec0(r0, r1, r2, r3); case 16u: return __h18_call_0016ffc4(r0, r1, r2, r3); case 17u: return __h18_call_001700cc(r0, r1, r2, r3); case 18u: return __h18_call_001701b4(r0, r1, r2, r3); case 19u: return __h18_call_0016e4b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r5 = (r5) + (0x9u);
    r0 = __h18_lift_0016e0dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x8u), N, Z);
    lr = (0x16e1dcu) + (0xcu);
    if (!Z) { return __h18_call_0016e328(r0, r1, r2, r3); }
    r6 = (0x16e1e4u) - (0x1ccu);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0016e8b8(r0, r1, r2, r3); case 1u: return __h18_call_0016e904(r0, r1, r2, r3); case 2u: return __h18_call_0016e9cc(r0, r1, r2, r3); case 3u: return __h18_call_0016ee48(r0, r1, r2, r3); case 4u: return __h18_call_0016ee6c(r0, r1, r2, r3); case 5u: return __h18_call_0016f010(r0, r1, r2, r3); case 6u: return __h18_call_0016f268(r0, r1, r2, r3); case 7u: return __h18_call_0016f5bc(r0, r1, r2, r3); case 8u: return __h18_call_0016f7f4(r0, r1, r2, r3); case 9u: return __h18_call_0016e4b8(r0, r1, r2, r3); case 10u: return __h18_call_0016fb34(r0, r1, r2, r3); case 11u: return __h18_call_0016fb50(r0, r1, r2, r3); case 12u: return __h18_call_0016fb98(r0, r1, r2, r3); case 13u: return __h18_call_0016fdfc(r0, r1, r2, r3); case 14u: return __h18_call_0016fe20(r0, r1, r2, r3); case 15u: return __h18_call_0016fec0(r0, r1, r2, r3); case 16u: return __h18_call_0016ffc4(r0, r1, r2, r3); case 17u: return __h18_call_001700cc(r0, r1, r2, r3); case 18u: return __h18_call_001701b4(r0, r1, r2, r3); case 19u: return __h18_call_0016e4b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) - (0x1000u);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    if (Z) { r0 = (r0) & (0x0u); }
    return r0;
}

// DECOMP_FUNC(0x001746dc, 336)
// 70 ARM instructions through pop {pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_001746dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001746dc");
extern "C" u32 __h18_lift_001746dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8((r5 - 0x8u));
    r6 = _cfg_rd8((r5 - 0x1u));
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (!Z && (N == V)) { r12 = r6; }
    (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V);
    if (Z) { r12 = 0x3u; }
    r6 = (r3 >> 28u);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (N == V) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r6, 0x9u, N, Z, C, V);
    if (N != V) { r12 = r6; }
    if (N != V) { r7 = 0x4u; }
    if (N == V) { r7 = 0x1u; }
    _cfg_wr8(r5, r12);
    r12 = (r12) + (0xau);
    r3 = (((r7) & 0xFFu) >= 32u ? 0u : ((r3) << ((r7) & 31u)));
    r2 = _cfg_sub_f(r2, r7, N, Z, C, V);
    r8 = r10;
    r6 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r10 = r8;
    return r6;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r5);
    _cfg_wr32(sp + 4u, lr);
    r8 = r10;
    r0 = __h18_call_00174a38(r0, r1, r2, r3);
    r4 = (0x174748u) + (0xacu);
    r4 = _cfg_rd8((r4 + r6));
    r10 = r8;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = __h18_lift_001746dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    lr = (0x174760u) + (0xcu);
    if (!Z) { return __h18_call_00174928(r0, r1, r2, r3); }
    r6 = (0x174768u) - (0x150u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_00174eb8(r0, r1, r2, r3); case 1u: return __h18_call_00174f04(r0, r1, r2, r3); case 2u: return __h18_call_00174fcc(r0, r1, r2, r3); case 3u: return __h18_call_00175448(r0, r1, r2, r3); case 4u: return __h18_call_0017546c(r0, r1, r2, r3); case 5u: return __h18_call_00175610(r0, r1, r2, r3); case 6u: return __h18_call_00175868(r0, r1, r2, r3); case 7u: return __h18_call_00175bbc(r0, r1, r2, r3); case 8u: return __h18_call_00175df4(r0, r1, r2, r3); case 9u: return __h18_call_00174ab8(r0, r1, r2, r3); case 10u: return __h18_call_00176134(r0, r1, r2, r3); case 11u: return __h18_call_00176150(r0, r1, r2, r3); case 12u: return __h18_call_00176198(r0, r1, r2, r3); case 13u: return __h18_call_001763fc(r0, r1, r2, r3); case 14u: return __h18_call_00176420(r0, r1, r2, r3); case 15u: return __h18_call_001764c0(r0, r1, r2, r3); case 16u: return __h18_call_001765c4(r0, r1, r2, r3); case 17u: return __h18_call_001766cc(r0, r1, r2, r3); case 18u: return __h18_call_001767b4(r0, r1, r2, r3); case 19u: return __h18_call_00174ab8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x1u);
    r0 = __h18_lift_001746dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x2u), N, Z);
    lr = (0x174788u) + (0xcu);
    if (!Z) { return __h18_call_00174928(r0, r1, r2, r3); }
    r6 = (0x174790u) - (0x178u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_00174eb8(r0, r1, r2, r3); case 1u: return __h18_call_00174f04(r0, r1, r2, r3); case 2u: return __h18_call_00174fcc(r0, r1, r2, r3); case 3u: return __h18_call_00175448(r0, r1, r2, r3); case 4u: return __h18_call_0017546c(r0, r1, r2, r3); case 5u: return __h18_call_00175610(r0, r1, r2, r3); case 6u: return __h18_call_00175868(r0, r1, r2, r3); case 7u: return __h18_call_00175bbc(r0, r1, r2, r3); case 8u: return __h18_call_00175df4(r0, r1, r2, r3); case 9u: return __h18_call_00174ab8(r0, r1, r2, r3); case 10u: return __h18_call_00176134(r0, r1, r2, r3); case 11u: return __h18_call_00176150(r0, r1, r2, r3); case 12u: return __h18_call_00176198(r0, r1, r2, r3); case 13u: return __h18_call_001763fc(r0, r1, r2, r3); case 14u: return __h18_call_00176420(r0, r1, r2, r3); case 15u: return __h18_call_001764c0(r0, r1, r2, r3); case 16u: return __h18_call_001765c4(r0, r1, r2, r3); case 17u: return __h18_call_001766cc(r0, r1, r2, r3); case 18u: return __h18_call_001767b4(r0, r1, r2, r3); case 19u: return __h18_call_00174ab8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x400u);
    r11 = (r11) - (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x8u);
    r0 = __h18_lift_001746dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x4u), N, Z);
    lr = (0x1747b4u) + (0xcu);
    if (!Z) { return __h18_call_00174928(r0, r1, r2, r3); }
    r6 = (0x1747bcu) - (0x1a4u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_00174eb8(r0, r1, r2, r3); case 1u: return __h18_call_00174f04(r0, r1, r2, r3); case 2u: return __h18_call_00174fcc(r0, r1, r2, r3); case 3u: return __h18_call_00175448(r0, r1, r2, r3); case 4u: return __h18_call_0017546c(r0, r1, r2, r3); case 5u: return __h18_call_00175610(r0, r1, r2, r3); case 6u: return __h18_call_00175868(r0, r1, r2, r3); case 7u: return __h18_call_00175bbc(r0, r1, r2, r3); case 8u: return __h18_call_00175df4(r0, r1, r2, r3); case 9u: return __h18_call_00174ab8(r0, r1, r2, r3); case 10u: return __h18_call_00176134(r0, r1, r2, r3); case 11u: return __h18_call_00176150(r0, r1, r2, r3); case 12u: return __h18_call_00176198(r0, r1, r2, r3); case 13u: return __h18_call_001763fc(r0, r1, r2, r3); case 14u: return __h18_call_00176420(r0, r1, r2, r3); case 15u: return __h18_call_001764c0(r0, r1, r2, r3); case 16u: return __h18_call_001765c4(r0, r1, r2, r3); case 17u: return __h18_call_001766cc(r0, r1, r2, r3); case 18u: return __h18_call_001767b4(r0, r1, r2, r3); case 19u: return __h18_call_00174ab8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r5 = (r5) + (0x9u);
    r0 = __h18_lift_001746dc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x8u), N, Z);
    lr = (0x1747dcu) + (0xcu);
    if (!Z) { return __h18_call_00174928(r0, r1, r2, r3); }
    r6 = (0x1747e4u) - (0x1ccu);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_00174eb8(r0, r1, r2, r3); case 1u: return __h18_call_00174f04(r0, r1, r2, r3); case 2u: return __h18_call_00174fcc(r0, r1, r2, r3); case 3u: return __h18_call_00175448(r0, r1, r2, r3); case 4u: return __h18_call_0017546c(r0, r1, r2, r3); case 5u: return __h18_call_00175610(r0, r1, r2, r3); case 6u: return __h18_call_00175868(r0, r1, r2, r3); case 7u: return __h18_call_00175bbc(r0, r1, r2, r3); case 8u: return __h18_call_00175df4(r0, r1, r2, r3); case 9u: return __h18_call_00174ab8(r0, r1, r2, r3); case 10u: return __h18_call_00176134(r0, r1, r2, r3); case 11u: return __h18_call_00176150(r0, r1, r2, r3); case 12u: return __h18_call_00176198(r0, r1, r2, r3); case 13u: return __h18_call_001763fc(r0, r1, r2, r3); case 14u: return __h18_call_00176420(r0, r1, r2, r3); case 15u: return __h18_call_001764c0(r0, r1, r2, r3); case 16u: return __h18_call_001765c4(r0, r1, r2, r3); case 17u: return __h18_call_001766cc(r0, r1, r2, r3); case 18u: return __h18_call_001767b4(r0, r1, r2, r3); case 19u: return __h18_call_00174ab8(r0, r1, r2, r3); default: break; }
    r11 = (r11) - (0x400u);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    if (Z) { r0 = (r0) & (0x0u); }
    return r0;
}

// DECOMP_FUNC(0x0017acdc, 336)
// 70 ARM instructions through pop {pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_0017acdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017acdc");
extern "C" u32 __h18_lift_0017acdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8((r5 - 0x8u));
    r6 = _cfg_rd8((r5 - 0x1u));
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (!Z && (N == V)) { r12 = r6; }
    (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V);
    if (Z) { r12 = 0x3u; }
    r6 = (r3 >> 28u);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (N == V) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r6, 0x9u, N, Z, C, V);
    if (N != V) { r12 = r6; }
    if (N != V) { r7 = 0x4u; }
    if (N == V) { r7 = 0x1u; }
    _cfg_wr8(r5, r12);
    r12 = (r12) + (0xau);
    r3 = (((r7) & 0xFFu) >= 32u ? 0u : ((r3) << ((r7) & 31u)));
    r2 = _cfg_sub_f(r2, r7, N, Z, C, V);
    r8 = r10;
    r6 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r10 = r8;
    return r6;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r5);
    _cfg_wr32(sp + 4u, lr);
    r8 = r10;
    r0 = __h18_call_0017b038(r0, r1, r2, r3);
    r4 = (0x17ad48u) + (0xacu);
    r4 = _cfg_rd8((r4 + r6));
    r10 = r8;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = __h18_lift_0017acdc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    lr = (0x17ad60u) + (0xcu);
    if (!Z) { return __h18_call_0017af28(r0, r1, r2, r3); }
    r6 = (0x17ad68u) - (0x150u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0017b4b8(r0, r1, r2, r3); case 1u: return __h18_call_0017b504(r0, r1, r2, r3); case 2u: return __h18_call_0017b5cc(r0, r1, r2, r3); case 3u: return __h18_call_0017ba48(r0, r1, r2, r3); case 4u: return __h18_call_0017ba6c(r0, r1, r2, r3); case 5u: return __h18_call_0017bc10(r0, r1, r2, r3); case 6u: return __h18_call_0017be68(r0, r1, r2, r3); case 7u: return __h18_call_0017c1bc(r0, r1, r2, r3); case 8u: return __h18_call_0017c3f4(r0, r1, r2, r3); case 9u: return __h18_call_0017b0b8(r0, r1, r2, r3); case 10u: return __h18_call_0017c734(r0, r1, r2, r3); case 11u: return __h18_call_0017c750(r0, r1, r2, r3); case 12u: return __h18_call_0017c798(r0, r1, r2, r3); case 13u: return __h18_call_0017c9fc(r0, r1, r2, r3); case 14u: return __h18_call_0017ca20(r0, r1, r2, r3); case 15u: return __h18_call_0017cac0(r0, r1, r2, r3); case 16u: return __h18_call_0017cbc4(r0, r1, r2, r3); case 17u: return __h18_call_0017cccc(r0, r1, r2, r3); case 18u: return __h18_call_0017cdb4(r0, r1, r2, r3); case 19u: return __h18_call_0017b0b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x1u);
    r0 = __h18_lift_0017acdc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x2u), N, Z);
    lr = (0x17ad88u) + (0xcu);
    if (!Z) { return __h18_call_0017af28(r0, r1, r2, r3); }
    r6 = (0x17ad90u) - (0x178u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0017b4b8(r0, r1, r2, r3); case 1u: return __h18_call_0017b504(r0, r1, r2, r3); case 2u: return __h18_call_0017b5cc(r0, r1, r2, r3); case 3u: return __h18_call_0017ba48(r0, r1, r2, r3); case 4u: return __h18_call_0017ba6c(r0, r1, r2, r3); case 5u: return __h18_call_0017bc10(r0, r1, r2, r3); case 6u: return __h18_call_0017be68(r0, r1, r2, r3); case 7u: return __h18_call_0017c1bc(r0, r1, r2, r3); case 8u: return __h18_call_0017c3f4(r0, r1, r2, r3); case 9u: return __h18_call_0017b0b8(r0, r1, r2, r3); case 10u: return __h18_call_0017c734(r0, r1, r2, r3); case 11u: return __h18_call_0017c750(r0, r1, r2, r3); case 12u: return __h18_call_0017c798(r0, r1, r2, r3); case 13u: return __h18_call_0017c9fc(r0, r1, r2, r3); case 14u: return __h18_call_0017ca20(r0, r1, r2, r3); case 15u: return __h18_call_0017cac0(r0, r1, r2, r3); case 16u: return __h18_call_0017cbc4(r0, r1, r2, r3); case 17u: return __h18_call_0017cccc(r0, r1, r2, r3); case 18u: return __h18_call_0017cdb4(r0, r1, r2, r3); case 19u: return __h18_call_0017b0b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x800u);
    r11 = (r11) - (0x4u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x8u);
    r0 = __h18_lift_0017acdc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x4u), N, Z);
    lr = (0x17adb4u) + (0xcu);
    if (!Z) { return __h18_call_0017af28(r0, r1, r2, r3); }
    r6 = (0x17adbcu) - (0x1a4u);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0017b4b8(r0, r1, r2, r3); case 1u: return __h18_call_0017b504(r0, r1, r2, r3); case 2u: return __h18_call_0017b5cc(r0, r1, r2, r3); case 3u: return __h18_call_0017ba48(r0, r1, r2, r3); case 4u: return __h18_call_0017ba6c(r0, r1, r2, r3); case 5u: return __h18_call_0017bc10(r0, r1, r2, r3); case 6u: return __h18_call_0017be68(r0, r1, r2, r3); case 7u: return __h18_call_0017c1bc(r0, r1, r2, r3); case 8u: return __h18_call_0017c3f4(r0, r1, r2, r3); case 9u: return __h18_call_0017b0b8(r0, r1, r2, r3); case 10u: return __h18_call_0017c734(r0, r1, r2, r3); case 11u: return __h18_call_0017c750(r0, r1, r2, r3); case 12u: return __h18_call_0017c798(r0, r1, r2, r3); case 13u: return __h18_call_0017c9fc(r0, r1, r2, r3); case 14u: return __h18_call_0017ca20(r0, r1, r2, r3); case 15u: return __h18_call_0017cac0(r0, r1, r2, r3); case 16u: return __h18_call_0017cbc4(r0, r1, r2, r3); case 17u: return __h18_call_0017cccc(r0, r1, r2, r3); case 18u: return __h18_call_0017cdb4(r0, r1, r2, r3); case 19u: return __h18_call_0017b0b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r5 = (r5) + (0x9u);
    r0 = __h18_lift_0017acdc(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x8u), N, Z);
    lr = (0x17addcu) + (0xcu);
    if (!Z) { return __h18_call_0017af28(r0, r1, r2, r3); }
    r6 = (0x17ade4u) - (0x1ccu);
    r7 = _cfg_rd32((r6 + (r12 << 2u)));
    switch (r12) { case 0u: return __h18_call_0017b4b8(r0, r1, r2, r3); case 1u: return __h18_call_0017b504(r0, r1, r2, r3); case 2u: return __h18_call_0017b5cc(r0, r1, r2, r3); case 3u: return __h18_call_0017ba48(r0, r1, r2, r3); case 4u: return __h18_call_0017ba6c(r0, r1, r2, r3); case 5u: return __h18_call_0017bc10(r0, r1, r2, r3); case 6u: return __h18_call_0017be68(r0, r1, r2, r3); case 7u: return __h18_call_0017c1bc(r0, r1, r2, r3); case 8u: return __h18_call_0017c3f4(r0, r1, r2, r3); case 9u: return __h18_call_0017b0b8(r0, r1, r2, r3); case 10u: return __h18_call_0017c734(r0, r1, r2, r3); case 11u: return __h18_call_0017c750(r0, r1, r2, r3); case 12u: return __h18_call_0017c798(r0, r1, r2, r3); case 13u: return __h18_call_0017c9fc(r0, r1, r2, r3); case 14u: return __h18_call_0017ca20(r0, r1, r2, r3); case 15u: return __h18_call_0017cac0(r0, r1, r2, r3); case 16u: return __h18_call_0017cbc4(r0, r1, r2, r3); case 17u: return __h18_call_0017cccc(r0, r1, r2, r3); case 18u: return __h18_call_0017cdb4(r0, r1, r2, r3); case 19u: return __h18_call_0017b0b8(r0, r1, r2, r3); default: break; }
    r11 = (r11) - (0x800u);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    if (Z) { r0 = (r0) & (0x0u); }
    return r0;
}

// DECOMP_FUNC(0x00225e50, 336)
// 83 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00225e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225e50");
extern "C" u32 __h18_lift_00225e50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r12 = _cfg_rd32((sp + 0x10u));
    r0 = 0xffffu;
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (!C) { switch (r12) { case 0u: goto L_00225f94; case 1u: goto L_00225e84; case 2u: goto L_00225e98; case 3u: goto L_00225ec0; case 4u: goto L_00225f34; case 5u: goto L_00225ee8; default: break; } }
    goto L_00225f94;
L_00225e84:;
    r0 = _cfg_rd32(r1);
    r2 = (r0) + (0x1u);
    _cfg_wr32(r1, r2);
    r4 = _cfg_rd8(r0);
    goto L_00225f94;
L_00225e98:;
    r3 = _cfg_rd32(r1);
    r2 = (r3) + (0x1u);
    _cfg_wr32(r1, r2);
    r3 = _cfg_rd8(r3);
    r0 = (r0) & ((r3 << 8u));
    r3 = (r2) + (0x1u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd8(r2);
    r4 = (r1) | (r0);
    goto L_00225f94;
L_00225ec0:;
    r4 = 0x0u;
L_00225ec4:;
    r0 = _cfg_rd32(r1);
    r2 = (r0) + (0x1u);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd8(r0);
    r2 = (r0) & (0x7fu);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    r4 = (r2) | ((r4 << 7u));
    if (!Z) { goto L_00225ec4; }
    goto L_00225f94;
L_00225ee8:;
    r0 = _cfg_rd32(r1);
    r12 = (r0) + (0x1u);
    _cfg_wr32(r1, r12);
    r1 = _cfg_rd8(r0);
    r0 = r2;
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N == V) { goto L_00225f14; }
    r0 = __h18_call_0037f7e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00225f28;
L_00225f14:;
    (void)_cfg_sub_f(r1, 0x30u, N, Z, C, V);
    if (N == V) { goto L_00225f94; }
    r1 = (r1) - (0x20u);
    r0 = r3;
    r0 = __h18_call_00235924(r0, r1, r2, r3);
L_00225f28:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16s(r0); }
    goto L_00225f94;
L_00225f34:;
    r3 = _cfg_rd32(r1);
    r2 = (r3) + (0x1u);
    _cfg_wr32(r1, r2);
    r3 = _cfg_rd8(r3);
    r12 = (r0) & ((r3 << 8u));
    r3 = (r2) + (0x1u);
    _cfg_wr32(r1, r3);
    r2 = _cfg_rd8(r2);
    r2 = (r2) | (r12);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r2 = (r3) + (0x1u);
    _cfg_wr32(r1, r2);
    r3 = _cfg_rd8(r3);
    r0 = (r0) & ((r3 << 8u));
    r3 = (r2) + (0x1u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd8(r2);
    r0 = (r0) | (r1);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_00150ea0(r0, r1, r2, r3);
    r1 = (r5) - (r4);
    r1 = (r1) + (0x1u);
    r0 = (r1) * (r0);
    r4 = (r4) + (_cfg_asr32(r0, 16u));
L_00225f94:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00277e4c, 336)
// 77 ARM instructions through pop {r4, r5, r6, r7, r8, sb, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00277e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00277e4c");
extern "C" u32 __h18_lift_00277e4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = 0x0u;
    r6 = r5;
    r8 = 0x1u;
    r7 = 0x447e70u;
    r9 = 0xcu;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x44u);
    s[20] = 0x3f360b61u;
    s[19] = 0x42700000u;
    s[21] = 0x42c80000u;
    s[22] = 0x43480000u;
L_00277e7c:;
    r1 = _cfg_rd32(r7);
    r0 = (r5) + ((r5 << 3u));
    r4 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd8((r4 + 0x14u));
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00277f68; }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_00277eb0; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { goto L_00277f68; }
L_00277eb0:;
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0x10u);
    r1 = (sp) + (0x40u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[3] = _cfg_rd32((sp + 0x3cu));
    s[1] = _cfg_rd32((sp + 0x40u));
    s[0] = s[16];
    r0 = (sp) + (0x24u);
    _cfg_wr32((sp + 0x30u), r6);
    _cfg_wr32((sp + 0x34u), r6);
    _cfg_wr32((sp + 0x2cu), r6);
    _cfg_wr32((sp + 0x38u), r6);
    _cfg_wr32((sp + 0x1cu), r6);
    _cfg_wr32((sp + 0x20u), r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    s[2] = s[18];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[19])));
    _cfg_wr32((sp + 0xcu), r6);
    _cfg_wr32((sp + 0x10u), r6);
    _cfg_wr32((sp + 0x14u), r6);
    _cfg_wr32((sp + 0x18u), r6);
    s[3] = s[22];
    r0 = _cfg_rd32((r4 + 0x44u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[19])));
    r1 = (sp) + (0x4u);
    r0 = (r0) + (0x1000u);
    _cfg_wr32(sp, r9);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    s[5] = s[21];
    s[4] = s[3];
    s[1] = s[17];
    r1 = 0x0u;
    s[6] = _cfg_rd32((r4 + 0x1cu));
    r3 = 0x1eu;
    r2 = (0x277f4cu) + (0x48u);
    r0 = r1;
    r0 = __h18_call_00263ee4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00277f68; }
    r2 = (r4) + (0x2cu);
    r1 = 0x3e8u;
    r0 = __h18_call_00308c58(r0, r1, r2, r3);
L_00277f68:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00277e7c; }
    sp = (sp) + (0x44u);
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
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcbb0, 336)
// 82 ARM instructions through pop {r4, r5, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002bcbb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcbb0");
extern "C" u32 __h18_lift_002bcbb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bccec; }
    r12 = 0x1u;
    r0 = (r4) + (0x288u);
    r5 = (r4) + (0x400u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r4) + (0x248u);
    r2 = (r4) + (0x1d8u);
    r3 = (r4) + (0x2f8u);
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r5 + 0x104u));
    r0 = (r4) + (0x4a0u);
    r0 = __h18_call_001295e4(r0, r1, r2, r3);
    r1 = (r4) + (0x1d8u);
    r0 = (r4) + (0x338u);
    r0 = __h18_call_002b7b34(r0, r1, r2, r3);
    r1 = (r4) + (0x248u);
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r1 = (r4) + (0x288u);
    r0 = (r4) + (0x3e8u);
    r0 = __h18_call_002b7b34(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = (r4) + (0x2f8u);
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r2 = 0x30u;
    r1 = (r4) + (0x208u);
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002b7af0(r0, r1, r2, r3);
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    _cfg_wr32((r4 + 0x238u), s[16]);
    _cfg_wr32((r4 + 0x23cu), s[16]);
    r0 = (r4) + (0x240u);
    r2 = (r4) + (0x388u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = (r4) + (0x208u);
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
    r0 = (r4) + (0x368u);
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
    r0 = (r4) + (0x228u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (r4) + (0x368u);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r2 = (r4) + (0x3a0u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r2 = 0x30u;
    r1 = (r4) + (0x2b8u);
    r0 = (r4) + (0x288u);
    r0 = __h18_call_002b7af0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2e8u), s[16]);
    _cfg_wr32((r4 + 0x2ecu), s[16]);
    r0 = (r4) + (0x2f0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = (r4) + (0x2b8u);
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
    r0 = (r5) + (0x1cu);
    _cfg_wr32((r5 + 0x18u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    _cfg_wr32(_b + 16u, s[5]);
    _cfg_wr32(_b + 20u, s[6]);
    _cfg_wr32(_b + 24u, s[7]);
    }
    r0 = (r4) + (0x2d8u);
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
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x18u);
    r1 = r0;
    _cfg_wr32((r5 + 0x38u), s[0]);
    r5 = (r5) + (0x3cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    _cfg_wr32(_b + 16u, s[5]);
    _cfg_wr32(_b + 20u, s[6]);
    _cfg_wr32(_b + 24u, s[7]);
    }
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002b7aa8(r0, r1, r2, r3);
L_002bccec:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00119670, 340)
// 81 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00119670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00119670");
extern "C" u32 __h18_lift_00119670(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x20u;
    r6 = r4;
    s[5] = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_vcmp_f(s[4], s[5], N, Z, C, V);
    r8 = _cfg_rd32(r0);
    r0 = (r0 + 0x8u);
    sp = (sp) - (0x14u);
    r7 = _cfg_rd32(r0);
    r0 = (r0 + 0x8u);
    s[16] = _cfg_rd32((r1 + 0x10u));
    r10 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r1);
    r5 = _cfg_rd32((r1 + 0x8u));
    r12 = _cfg_rd32((sp + 0x40u));
    /* vmrs apsr_nzcv, fpscr */
    r1 = s[4];
    if (!C || Z) { goto L_001196c4; }
    r1 = (((r1 << 1u)) >= 32u ? 0u : ((r1) << (((r1 << 1u)) & 31u)));
    r9 = 0xffu;
    (void)_cfg_sub_f(r9, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00119738; }
L_001196c4:;
    r1 = 0x0u;
L_001196c8:;
    s[4] = 0x437f0000u;
    r11 = (r8) - (0x8000u);
    r8 = (r1) | ((r2 << 24u));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    r11 = _cfg_sub_f(r11, 0x56u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V); }
    s[3] = static_cast<u32>(_cfg_f32(s[5]));
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[3];
    r2 = s[2];
    r9 = s[1];
    lr = s[0];
    r1 = (((r1 << 24u)) >= 32u ? 0u : ((r1) << (((r1 << 24u)) & 31u)));
    r1 = (r1) | ((r2 << 16u));
    r1 = (r1) | ((r9 << 8u));
    r9 = (r1) | (lr);
    if (Z) { goto L_0011975c; }
    (void)_cfg_sub_f(r11, 0x2u, N, Z, C, V);
    if (Z) { goto L_00119760; }
    r1 = (r11) - (0xc00u);
    r1 = _cfg_sub_f(r1, 0x10cu, N, Z, C, V);
    if (Z) { goto L_0011975c; }
    goto L_00119760;
L_00119738:;
    s[5] = 0x4b800000u;
    r9 = 0x4b800000u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    r1 = s[4];
    (void)_cfg_sub_f(r9, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[4] = static_cast<u32>(_cfg_f32(s[4])); }
    if (Z || (N != V)) { r1 = (~(0xff000000u)); }
    if (!Z && (N == V)) { r1 = s[4]; }
    goto L_001196c8;
L_0011975c:;
    r4 = 0x10u;
L_00119760:;
    r0 = (r0) - (0x8100u);
    r0 = _cfg_sub_f(r0, 0xa5u, N, Z, C, V);
    if (Z) { r6 = 0x10u; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { r7 = 0x0u; }
    _cfg_logic_f((r3) & (0x6u), N, Z);
    if (Z) { r5 = 0x0u; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdd20(r0, r1, r2, r3); }
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), s[16]);
    r3 = r4;
    r2 = r9;
    r1 = r10;
    r0 = r7;
    _cfg_wr32((sp + 0xcu), r6);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_0013728c(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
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
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012f36c, 340)
// 80 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0012f36c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f36c");
extern "C" u32 __h18_lift_0012f36c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r4 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_0012f39c; }
L_0012f380:;
    r0 = r4;
    r4 = _cfg_rd32(r4);
    r0 = (r0) - (0xdcu);
    r0 = __h18_call_0012fdc4(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_0012f380; }
L_0012f39c:;
    r0 = r5;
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!C) { goto L_0012f4a8; }
    r0 = 0x47353cu;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0012f408; }
    r0 = 0x47353cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f408; }
    r1 = 0x14427cu;
    r0 = 0x4ead80u;
    r3 = 0x80u;
    r2 = 0xcu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x138314u;
    r0 = 0x0u;
    r0 = r0;
    r0 = 0x47353cu;
    r0 = r0;
L_0012f408:;
    r7 = 0x4ead80u;
L_0012f40c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f45c; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0xcu);
    r6 = r1;
    r5 = (r1) - (0xe4u);
    r0 = __h18_call_002bb170(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x98u));
    r1 = _cfg_rd32((r5 + 0x50u));
    r2 = r6;
    r0 = (r0) + (r1);
    { s32 _sv = static_cast<s32>(r0); r0 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r7) + ((r0 << 2u));
    r1 = (r0) + (0x4u);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012f40c;
L_0012f45c:;
    r5 = 0x0u;
L_0012f460:;
    r0 = (r5) + ((r5 << 1u));
    r1 = _cfg_rd32((r7 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f49c; }
    r0 = (r7) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r6 = r1;
    r0 = __h18_call_002bb170(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    r1 = (r4) + (0x10u);
    r2 = r6;
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012f460;
L_0012f49c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x80u, N, Z, C, V);
    if (N != V) { goto L_0012f460; }
L_0012f4a8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282c44, 340)
// 84 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00282c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282c44");
extern "C" u32 __h18_lift_00282c44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r8 = 0x0u;
    if (Z) { goto L_00282d88; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = 0x1455dcu;
    r7 = ((r4) & 0xFFFFu);
    r2 = r0;
    _cfg_wr16((sp + 0x28u), r7);
    r3 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00282d88; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x2bu));
    r0 = _cfg_rd8((r0 + 0x76u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { r4 = 0x0u; }
    if (C && !Z) { goto L_00282d88; }
L_00282cbc:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282cdc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00282d88; }
L_00282cdc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00282cbc; }
    r4 = 0x0u;
    r10 = 0x1u;
L_00282cf0:;
    r0 = (r5) + ((r4 << 1u));
    r6 = _cfg_rd16((r0 + 0x32u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282d14; }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + (r6 >> 3u)));
    r2 = (r6) & (0x7u);
    _cfg_logic_f((r1) & (((r2 >= 32u) ? 0u : (r10 << (r2 & 31u)))), N, Z);
    if (Z) { goto L_00282d88; }
L_00282d14:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00282cf0; }
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_00282d6c; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    _cfg_wr16((sp + 0x28u), r7);
    r3 = 0x40u;
    r1 = r5;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = _cfg_rd16((r0 + 0x26u)); }
L_00282d6c:;
    /* nop */
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    sp = (sp) + (0x48u);
    if (C && !Z) { r0 = 0x1u; }
    if (!C || Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00282d88:;
    sp = (sp) + (0x48u);
    r0 = 0x2u;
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

// DECOMP_FUNC(0x00225270, 344)
// 83 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00225270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00225270");
extern "C" u32 __h18_lift_00225270(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x434210u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002253b4; }
    r6 = 0x44ea00u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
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
    if (Z) { goto L_002252ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002252ec:;
    r0 = _cfg_rd8((r5 + 0x2f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225358; }
    r0 = _cfg_rd32((r5 + 0x2e8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00225358; }
    r0 = _cfg_rd32(r6);
    s[17] = 0x3e99999au;
    s[0] = s[17];
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    /* nop/hint */
    r0 = __h18_call_002b8b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0022533c; }
    r0 = __h18_call_002e3820(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0022534c; }
L_0022533c:;
    s[0] = s[17];
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
L_0022534c:;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = __h18_call_00330068(r0, r1, r2, r3);
L_00225358:;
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
    if (Z) { goto L_0022539c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0022539c:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_002253b4:;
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

// DECOMP_FUNC(0x00240420, 344)
// 83 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00240420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240420");
extern "C" u32 __h18_lift_00240420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[960];
    _cfg_zero_sp(sp_buf, 960u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 960));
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
    sp = (sp) - (0x340u);
    r4 = r1;
    r1 = 0x100u;
    r0 = (sp) + (0x228u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = r4;
    r1 = (0x240444u) + (0x128u);
    r0 = (sp) + (0x228u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r9 = 0x0u;
    r0 = 0x420870u;
    _cfg_wr32((sp + 0x214u), r9);
    _cfg_wr32((sp + 0x218u), r9);
    _cfg_wr32((sp + 0x21cu), r9);
    _cfg_wr32((sp + 0x220u), r9);
    _cfg_wr32((sp + 0x224u), r9);
    r2 = _cfg_rd32(r0);
    r1 = (sp) + (0x210u);
    r6 = (sp) + (0x228u);
    _cfg_wr32((sp + 0x210u), r2);
    r2 = _cfg_rd32((r2 - 0x30u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = 0x1u;
    r7 = (sp) + (0x214u);
    _cfg_wr32((r1 + r2), r0);
    r5 = sp;
    r0 = (sp) + (0x330u);
    _cfg_wr32((sp + 0x330u), r9);
    _cfg_wr32((sp + 0x334u), r9);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9427u)(r0, r1, r2, r3);
    r10 = (r8) + (0x104u);
L_002404a0:;
    r2 = (sp) + (0x330u);
    r1 = r10;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9409u)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_002404e0; }
    r2 = r0;
    r3 = (sp) + (0x330u);
    r1 = r6;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c6389u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x2u); }
    if (!Z) { r6 = (r6) + (r4); }
    if (!Z) { goto L_002404a0; }
L_002404e0:;
    _cfg_wr16(r5, r9);
    _cfg_wr32((r7 + 0xcu), r9);
    _cfg_wr32((r7 + 0x10u), r9);
    _cfg_wr32((r7 + 0x4u), r9);
    r1 = sp;
    r0 = r7;
    r2 = r8;
    _cfg_wr32((r7 + 0x8u), r9);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00240530; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_00240530:;
    r0 = 0x1u;
    r4 = (r0) + (_cfg_asr32(r4, 31u));
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00240560; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_00240560:;
    sp = (sp) + (0x340u);
    r0 = r4;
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

// DECOMP_FUNC(0x0024a80c, 344)
// 83 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c");
extern "C" u32 __h18_lift_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x433278u;
    r5 = r0;
    r7 = 0x478000u;
    r0 = _cfg_rd32(r6);
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 5u));
    r1 = 0x148u;
    r0 = (r7) + ((r0 << 3u));
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r3 = r5;
    r2 = (0x24a844u) + (0x11cu);
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 5u));
    r1 = 0x1fu;
    r0 = (r7) + ((r0 << 3u));
    r4 = (r0) + (0x1u);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00252539u)(r0, r1, r2, r3);
    r1 = 0x2eu;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00252521u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr8(r0, r1); }
    r0 = _cfg_rd32(r6);
    r1 = 0xffu;
    r3 = (r0) + (0x1u);
    r2 = (r0) + ((r0 << 3u));
    r2 = (r2) + ((r0 << 5u));
    r0 = (r0) & (0xffu);
    r2 = (r7) + ((r2 << 3u));
    _cfg_wr8((r2 + 0x136u), r1);
    _cfg_wr8((r2 + 0x135u), r1);
    _cfg_wr8((r2 + 0x134u), r1);
    _cfg_wr8((r2 + 0x12eu), r1);
    _cfg_wr8((r2 + 0x12du), r1);
    _cfg_wr8((r2 + 0x12cu), r1);
    _cfg_wr8((r2 + 0x126u), r1);
    _cfg_wr8((r2 + 0x125u), r1);
    _cfg_wr8((r2 + 0x124u), r1);
    _cfg_wr8((r2 + 0x11eu), r1);
    _cfg_wr8((r2 + 0x11du), r1);
    _cfg_wr8((r2 + 0x11cu), r1);
    _cfg_wr8((r2 + 0x116u), r1);
    _cfg_wr8((r2 + 0x115u), r1);
    _cfg_wr8((r2 + 0x114u), r1);
    _cfg_wr8((r2 + 0x10eu), r1);
    _cfg_wr8((r2 + 0x10du), r1);
    _cfg_wr8((r2 + 0x10cu), r1);
    _cfg_wr8((r2 + 0x106u), r1);
    _cfg_wr8((r2 + 0x105u), r1);
    _cfg_wr8((r2 + 0x104u), r1);
    _cfg_wr8((r2 + 0xfeu), r1);
    _cfg_wr8((r2 + 0xfdu), r1);
    _cfg_wr8((r2 + 0xfcu), r1);
    _cfg_wr8((r2 + 0xf6u), r1);
    _cfg_wr8((r2 + 0xf5u), r1);
    _cfg_wr8((r2 + 0xf4u), r1);
    _cfg_wr8((r2 + 0xeeu), r1);
    _cfg_wr8((r2 + 0xedu), r1);
    _cfg_wr8((r2 + 0xecu), r1);
    _cfg_wr8((r2 + 0xe6u), r1);
    _cfg_wr8((r2 + 0xe5u), r1);
    _cfg_wr8((r2 + 0xe4u), r1);
    _cfg_wr8((r2 + 0xdeu), r1);
    _cfg_wr8((r2 + 0xddu), r1);
    _cfg_wr8((r2 + 0xdcu), r1);
    _cfg_wr8((r2 + 0xd6u), r1);
    _cfg_wr8((r2 + 0xd5u), r1);
    _cfg_wr8((r2 + 0xd4u), r1);
    _cfg_wr8((r2 + 0xceu), r1);
    _cfg_wr8((r2 + 0xcdu), r1);
    _cfg_wr8((r2 + 0xccu), r1);
    _cfg_wr8((r2 + 0xc6u), r1);
    _cfg_wr8((r2 + 0xc5u), r1);
    _cfg_wr8((r2 + 0xc4u), r1);
    _cfg_wr8((r2 + 0xbeu), r1);
    _cfg_wr8((r2 + 0xbdu), r1);
    _cfg_wr8((r2 + 0xbcu), r1);
    _cfg_wr32(r6, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00251504, 344)
// 83 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00251504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00251504");
extern "C" u32 __h18_lift_00251504(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    sp = (sp) - (0xcu);
    r7 = r2;
    r8 = r3;
    r1 = 0x43dcf0u;
    r9 = _cfg_rd32(r1);
    r1 = (r0) + (0x2du);
    r0 = 0x19u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r5 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r10);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r11 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00251580; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_00251580:;
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002515dc; }
    r0 = (r9) + (0x20cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x10u;
    r1 = 0x19u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00251600;
L_002515dc:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xfu;
    r1 = 0x19u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00251600:;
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
    if (Z) { goto L_00251648; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_00251648:;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002954cc, 344)
// 84 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc");
extern "C" u32 __h18_lift_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1;
    r8 = r0;
    sp = (sp) - (0x68u);
    r1 = 0x0u;
    r0 = 0x3fu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    r4 = r0;
    if (N == V) { goto L_00295614; }
    r1 = 0x0u;
    r0 = 0x3fu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    r0 = ((r8) & 0xFFFFu);
    r7 = 0x0u;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00295614; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = _cfg_rd8((r1 + 0x92u)); }
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0029555c; }
L_00295530:;
    r2 = (r0) + ((r0 << 3u));
    r2 = (r2) + ((r0 << 4u));
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00295550; }
    r7 = r0;
    goto L_0029555c;
L_00295550:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00295530; }
L_0029555c:;
    r0 = (r7) + ((r7 << 3u));
    r0 = (r0) + ((r7 << 4u));
    r2 = 0x64u;
    r1 = (r4) + ((r0 << 2u));
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = sp;
    r4 = 0x0u;
    r2 = (~(0x0u));
    if (Z) { r4 = (r0) + (0x4u); }
    if (Z) { goto L_002955ac; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r4 = (r0) + (0x24u); }
    if (Z) { goto L_002955ac; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r4 = (r0) + (0x44u); }
    if (Z) { goto L_002955ac; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { r4 = (r0) + (0x58u); }
L_002955ac:;
    r0 = 0x4398bcu;
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00295614; }
L_002955c4:;
    { u32 _a = r0; u32 _wb = (r0 + 0x4u); r12 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3))); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (!Z) { goto L_002955c4; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00295614; }
    r0 = ((r2) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r4 = _cfg_rd32((r4 + (r0 << 2u)));
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r3 = 0x4u;
    s[1] = s[0];
    r1 = r4;
    r0 = 0x1u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
L_00295614:;
    sp = (sp) + (0x68u);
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

extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
extern "C" u32 __h18_call_002a2ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2ea0"); // 0x002a2ea0
extern "C" u32 __h18_call_002a3d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3d50"); // 0x002a3d50
// DECOMP_FUNC(0x002a3bf8, 344)
extern "C" u32 __h18_lift_002a3bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3bf8");
extern "C" u32 __h18_lift_002a3bf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r2 = (r5) + (0x50u);
    r6 = 0x4ea81cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x14u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x100u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[19] = _cfg_rd32((r6 + 0x10cu));
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r2 = (r5) + (0x10u);
    r0 = (r6) + (0x100u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = (r6) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r6) + (0x144u);
    s[4] = _cfg_rd32((r6 + 0x140u));
    s[14] = _cfg_rd32((r6 + 0x14cu));
    s[13] = _cfg_rd32((r6 + 0x150u));
    s[12] = _cfg_rd32((r6 + 0x154u));
    s[9] = _cfg_rd32((r6 + 0x160u));
    s[5] = _cfg_rd32((r6 + 0x108u));
    s[8] = _cfg_rd32((r6 + 0x164u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r2 = (r6) + (0x168u);
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    { u32 _b = r2;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[14]));
    r2 = (r6) + (0x158u);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[5]) * _cfg_f32(s[9])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[7])));
    _cfg_wr32(r4, s[4]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    r4 = (r4) + (0x4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0xcu), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r4 = _cfg_rd32((r5 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x464110u; }
    if (Z) { goto L_002a3d30; }
L_002a3cd8:;
    r2 = (r4) + (0x50u);
    r1 = (r6) + (0x100u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r6) + (0x110u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    r0 = __h18_call_002a2ea0(r0, r1, r2, r3);
    r0 = (r6) + (0x100u);
    r1 = sp;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0x90u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r7) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a3cd8; }
L_002a3d30:;
    r1 = (r5) + (0x40u);
    r0 = r5;
    r0 = __h18_call_002a3d50(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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


// DECOMP_FUNC(0x0010dd70, 348)
// 77 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 40 bytes.
extern "C" u32 __h18_lift_0010dd70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010dd70");
extern "C" u32 __h18_lift_0010dd70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    r5 = r1;
    r7 = 0x4e1f68u;
    r8 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r9 = r3;
    r6 = 0x0u;
    if (!Z) { goto L_0010de98; }
    r10 = 0x4e1f68u;
    r0 = r10;
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010de98; }
    r1 = r5;
    r0 = r10;
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010de98; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0010de98; }
    r0 = 0x4e1f68u;
    r0 = (r0) + ((r4 << 2u));
    r0 = (r0) + (0x1000u);
    r4 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010de98; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdc08(r0, r1, r2, r3); }
    r3 = 0x0u;
    r2 = r5;
    r1 = r4;
    r0 = (r7) + (0x184u);
    r0 = __h18_call_002bcdf8(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (!Z) { goto L_0010de98; }
    r0 = _cfg_rd32(r4);
    s[16] = 0x0u;
    r6 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[0] = s[16];
    r1 = 0x0u;
    if (!Z) { r0 = __h18_call_002bcd94(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r8, 0x7fu, N, Z, C, V);
    if (C && !Z) { r0 = 0x7fu; }
    _cfg_wr8((r4 + 0xdu), r8);
    if (C && !Z) { _cfg_wr8((r4 + 0xdu), r0); }
    if (C && !Z) { goto L_0010de4c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[16]; }
    if (Z) { goto L_0010de78; }
L_0010de4c:;
    r0 = _cfg_rd8((r4 + 0xdu));
    s[3] = 0x42800000u;
    s[2] = 0x3c810204u;
    s[1] = r0;
    s[0] = 0x3f800000u;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x40000000u; }
L_0010de78:;
    r0 = _cfg_rd32(r4);
    r1 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bcd94(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0xcu));
    _cfg_wr32((r4 + 0x8u), r5);
    r0 = (r0) | (0x2u);
    _cfg_wr8((r4 + 0xcu), r0);
L_0010de98:;
    r0 = r6;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00223644, 348)
// 78 ARM instructions through pop {r4, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_00223644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223644");
extern "C" u32 __h18_lift_00223644(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r4 = r0;
    s[16] = 0x0u;
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    r2 = 0x4474f4u;
    r0 = 0x447e88u;
    s[0] = 0x43fa0000u;
    s[1] = 0x437a0000u;
    if (Z) { goto L_002236e4; }
    r3 = 0x447f40u;
    r1 = (r1) + ((r1 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd8s((r1 + 0x8u));
    r3 = _cfg_rd8s((r1 + 0x9u));
    r1 = _cfg_rd16s((r1 + 0xau));
    s[2] = r12;
    s[3] = r3;
    r3 = (r0) + (0x24u);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[1];
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = r1;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r0 + 0x30u), s[1]);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = _cfg_rd32(r2);
    _cfg_wr32((r0 + 0x18u), s[0]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002236e4:;
    r1 = (r4) + (0xd00u);
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd8s((r1 + 0xccu));
    r1 = _cfg_rd8s((r1 + 0xcdu));
    s[3] = s[16];
    s[4] = r3;
    s[2] = r1;
    r1 = ((r1 << 4u)) - (r1);
    r1 = (r4) + ((r1 << 3u));
    r1 = (r1) + ((r3 << 3u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[1];
    r3 = (r0) + (0x1cu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r3 = (r0) + (0x24u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r0 + 0x30u), s[1]);
    r3 = _cfg_rd8((r1 - 0x3cu));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r3 = _cfg_rd8((r1 + 0xb4u));
    if (Z) { s[16] = 0x43340000u; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r3 = _cfg_rd8((r1 + 0x34u));
    r1 = _cfg_rd8((r1 + 0x44u));
    if (Z) { s[16] = s[3]; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { s[16] = 0x43870000u; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { s[16] = 0x42b40000u; }
    _cfg_wr32((r0 + 0x4cu), s[16]);
    _cfg_wr32((r0 + 0x50u), s[16]);
    r0 = _cfg_rd32(r2);
    _cfg_wr32((r0 + 0x18u), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x0023046c, 348)
// 85 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c");
extern "C" u32 __h18_lift_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r0) + (0x800u);
    r8 = r1;
    r0 = _cfg_rd32((r0 + 0x85cu));
    r7 = (r7) + (0x5cu);
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    r0 = (r5) + (0x800u);
    r0 = (r0) + (0x28u);
    r9 = r0;
    r0 = __h18_call_002339ac(r0, r1, r2, r3);
    r6 = (r5) + (0x10000u);
    r6 = (r6) + (0x5d00u);
    r4 = 0x0u;
    r0 = _cfg_rd16s((r6 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002304c8; }
L_002304b0:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x50u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002304b0; }
L_002304c8:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr16((r6 + 0x50u), r1);
    _cfg_wr16((r6 + 0x4cu), r0);
    _cfg_wr16((r6 + 0x4eu), r0);
    r0 = (r5) + (0x800u);
    r0 = (r0) + (0x5cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32(r0);
    r3 = (r1) + ((r1 << 1u));
    r1 = ((r1 << 5u)) - (r3);
    r2 = _cfg_rd32((r2 + 0x8u));
    r1 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x880u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r3 = 0x9u;
    r2 = 0x29u;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    r1 = (r1) | (0x1000u);
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd32((r5 + 0x85cu));
    r1 = (r5) + (0x380u);
    _cfg_wr32((r0 + 0x64u), r1);
    r0 = _cfg_rd32((r5 + 0x860u));
    r1 = 0x2bu;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x28u; }
    r0 = r9;
    r0 = __h18_call_00233804(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x838u), r0);
    r1 = 0x576u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x4cu), r0);
    r1 = 0x577u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x4eu), r0);
    r0 = _cfg_rd16((r6 + 0x50u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x2u);
    _cfg_wr16((r6 + 0x50u), r0);
    if (!Z) { r0 = r5; }
    if (!Z) { r0 = __h18_call_00230790(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r0 = (r0) & ~(0xe00u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r5 + 0x860u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x800u); }
    if (Z) { goto L_002305b8; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x400u); }
    if (Z) { _cfg_wr32(r5, r0); }
    if (!Z) { r0 = (r0) | (0x200u); }
    if (Z) { goto L_002305bc; }
L_002305b8:;
    _cfg_wr32(r5, r0);
L_002305bc:;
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

// DECOMP_FUNC(0x00234004, 348)
// 84 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00234004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234004");
extern "C" u32 __h18_lift_00234004(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r8 = 0x432fc8u;
    r6 = r2;
    r5 = _cfg_rd32(r8);
    r0 = (r5) + (0x88u);
    r0 = __h18_call_002bac34(r0, r1, r2, r3);
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9413891u;
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002340c8; }
    r1 = (r4) + (0x214u);
    r0 = _cfg_rd32(r8);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0038b638(r0, r1, r2, r3);
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a14a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00234078; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x4u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002340c8; }
    goto L_002340b8;
L_00234078:;
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a140c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002340a0; }
    r0 = (r5) + (0x80u);
    r0 = __h18_call_0023a24c(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_002340d0; }
L_002340a0:;
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002340c8; }
L_002340b8:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r7);
L_002340c8:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002340d0:;
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    r0 = (r0 >> 27u);
    if (!Z) { r0 = (r0) - (0x20u); }
    (void)_cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00234134; }
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    r0 = (r0 >> 27u);
    if (!Z) { r0 = (r0) - (0x20u); }
    (void)_cfg_add_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_00234134; }
    r0 = (r4) + (0x214u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc8813890u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00234134; }
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32((r4 + 0x208u));
    _cfg_wr32((r4 + 0x8u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002340c8; }
    goto L_002340b8;
L_00234134:;
    r0 = (r4) + (0x210u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_002342b8(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002568f4, 348)
// 84 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002568f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002568f4");
extern "C" u32 __h18_lift_002568f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x4475d0u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r1 = 0x0u;
    r2 = _cfg_rd32(r12);
L_00256904:;
    r3 = (r2) + ((r1 << 2u));
    r3 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256928; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00256904; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00256928:;
    r3 = (r1) + ((r1 << 1u));
    r4 = (r2) + ((r1 << 2u));
    r3 = (r2) + ((r3 << 2u));
    r5 = (r4) + (0x400u);
    _cfg_wr32((r3 + 0x104u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((r3 + 0x108u), s[1]);
    _cfg_wr32((r3 + 0x10cu), s[2]);
    r6 = (~(0xffu));
    s[1] = 0x3f800000u;
    _cfg_wr32((r3 + 0x108u), s[0]);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r5 + 0x4u), s[4]);
    _cfg_wr32((r4 + 0x504u), r6);
    r3 = _cfg_rd32((r12 + 0x4u));
    s[0] = 0x0u;
    r0 = (r3) & (0x3u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0025698c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002569b8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002569e4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00256a34; }
    goto L_00256a0c;
L_0025698c:;
    r0 = (r2) + ((r1 << 5u));
    r0 = (r0) + (0x400u);
    r4 = (r0) + (0x20cu);
    _cfg_wr32((r0 + 0x204u), s[0]);
    _cfg_wr32((r0 + 0x208u), s[0]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r0) + (0x218u);
    _cfg_wr32((r0 + 0x214u), s[1]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x220u), s[1]);
    goto L_00256a34;
L_002569b8:;
    r0 = (r2) + ((r1 << 5u));
    r0 = (r0) + (0x400u);
    r4 = (r0) + (0x208u);
    _cfg_wr32((r0 + 0x204u), s[1]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x210u), s[1]);
    _cfg_wr32((r0 + 0x214u), s[0]);
    _cfg_wr32((r0 + 0x218u), s[0]);
    r0 = (r0) + (0x21cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_00256a34;
L_002569e4:;
    r0 = (r2) + ((r1 << 5u));
    r0 = (r0) + (0x400u);
    r4 = (r0) + (0x204u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r0) + (0x210u);
    _cfg_wr32((r0 + 0x20cu), s[0]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x218u), s[1]);
    _cfg_wr32((r0 + 0x21cu), s[1]);
    goto L_00256a30;
L_00256a0c:;
    r0 = (r2) + ((r1 << 5u));
    r0 = (r0) + (0x400u);
    r4 = (r0) + (0x214u);
    _cfg_wr32((r0 + 0x204u), s[1]);
    _cfg_wr32((r0 + 0x208u), s[1]);
    _cfg_wr32((r0 + 0x20cu), s[1]);
    _cfg_wr32((r0 + 0x210u), s[0]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x21cu), s[0]);
L_00256a30:;
    _cfg_wr32((r0 + 0x220u), s[0]);
L_00256a34:;
    r0 = (r3) + (0x1u);
    _cfg_wr32((r12 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5e10, 348)
// 82 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5e10");
extern "C" u32 __h18_lift_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r6 = r3;
    r5 = r2;
    r1 = 0x0u;
    r3 = sp;
L_002b5e2c:;
    r2 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3au, N, Z, C, V); }
    if (Z) { goto L_002b5e90; }
    _cfg_wr8((r3 + r1), r2);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002b5e2c; }
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
    r2 = 0x407fbcu;
    r12 = 0x0u;
    lr = r12;
    r0 = r12;
L_002b5e60:;
    r1 = _cfg_rd8s((r2 + r0));
    (void)_cfg_sub_f(r1, 0x3au, N, Z, C, V);
    if (Z) { goto L_002b5edc; }
    r7 = (((lr << 8u)) >= 32u ? 0u : ((r7) << (((lr << 8u)) & 31u)));
    lr = (((r12 >> 24u)) >= 32u ? 0u : ((lr) >> (((r12 >> 24u)) & 31u)));
    r0 = (r0) + (0x1u);
    lr = (lr) | (r7);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r12 = (r1) | ((r12 << 8u));
    lr = (lr) | (_cfg_asr32(r1, 31u));
    if (N != V) { goto L_002b5e60; }
    goto L_002b5ed4;
L_002b5e90:;
    r12 = 0x0u;
    r0 = 0x3au;
    _cfg_wr8((r3 + r1), r0);
    lr = r12;
    r2 = r3;
    r0 = r12;
L_002b5ea8:;
    r1 = _cfg_rd8s((r2 + r0));
    (void)_cfg_sub_f(r1, 0x3au, N, Z, C, V);
    if (Z) { goto L_002b5edc; }
    r7 = (((lr << 8u)) >= 32u ? 0u : ((r7) << (((lr << 8u)) & 31u)));
    lr = (((r12 >> 24u)) >= 32u ? 0u : ((lr) >> (((r12 >> 24u)) & 31u)));
    r0 = (r0) + (0x1u);
    lr = (lr) | (r7);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r12 = (r1) | ((r12 << 8u));
    lr = (lr) | (_cfg_asr32(r1, 31u));
    if (N != V) { goto L_002b5ea8; }
L_002b5ed4:;
    r12 = 0x0u;
    lr = r12;
L_002b5edc:;
    r0 = (r12) | (lr); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0xe0e046bcu; }
    if (!Z) { r3 = 0x4d43e0u; }
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_002b5f18; }
L_002b5ef0:;
    r2 = (r3) + ((r1 << 4u));
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b5f20; }
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) ^ (r12);
    r2 = (r2) ^ (lr);
    r0 = (r0) | (r2); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_002b5f40; }
    r0 = 0xc82044b4u;
L_002b5f18:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002b5f20:;
    r1 = (r3) + ((r1 << 4u));
    r0 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r12);
    _cfg_wr32(_b + 4u, lr);
    }
    _cfg_wr32((r2 + 0x8u), r4);
    _cfg_wr8((r2 + 0xcu), r5);
    _cfg_wr8((r2 + 0xdu), r6);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002b5f40:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002b5ef0; }
    sp = (sp) + (0xcu);
    r0 = 0xd8604659u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d27f8, 348)
// 73 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_002d27f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d27f8");
extern "C" u32 __h18_lift_002d27f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = 0x4474f0u;
    r4 = r0;
    r0 = 0x0u;
    r1 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr8((r1 + 0x2b8u), r0);
    r0 = __h18_call_002df584(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    s[0] = 0x0u;
    if (Z) { (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_002d2850; }
    r0 = _cfg_rd32((r6 + 0x4u));
    s[1] = 0x42c80000u;
    s[2] = 0x43480000u;
    s[3] = 0x43be0000u;
    _cfg_wr32((r0 + 0xd4u), s[1]);
    _cfg_wr32((r0 + 0x114u), s[2]);
    s[4] = 0x42280000u;
    _cfg_wr32((r0 + 0x154u), s[0]);
    _cfg_wr32((r0 + 0x194u), s[3]);
    _cfg_wr32((r0 + 0x1d4u), s[4]);
L_002d2850:;
    r2 = 0x49f91cu;
    s[2] = 0x437a0000u;
    s[1] = 0x432a0000u;
    s[3] = 0x442f0000u;
    r0 = _cfg_rd32(r2);
    s[4] = 0x42480000u;
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (Z) { goto L_002d28a8; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { goto L_002d28fc; }
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_002d290c; }
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!Z) { goto L_002d28f8; }
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d28f8; }
    s[2] = 0x43af0000u;
    s[3] = 0x44098000u;
    s[4] = 0x425c0000u;
    goto L_002d28b4;
L_002d28a8:;
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002d28f8; }
L_002d28b4:;
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr8((r0 + 0x2b8u), r1);
    _cfg_wr32((r0 + 0xd0u), s[2]);
    _cfg_wr32((r0 + 0x110u), s[1]);
    _cfg_wr32((r0 + 0x150u), s[0]);
    _cfg_wr32((r0 + 0x190u), s[3]);
    _cfg_wr32((r0 + 0x1d0u), s[4]);
    _cfg_wr32((r0 + 0xd4u), s[2]);
    _cfg_wr32((r0 + 0x114u), s[1]);
    _cfg_wr32((r0 + 0x154u), s[0]);
    _cfg_wr32((r0 + 0x194u), s[3]);
    _cfg_wr32((r0 + 0x1d4u), s[4]);
    _cfg_wr32((r0 + 0xd8u), s[2]);
    _cfg_wr32((r0 + 0x118u), s[1]);
    _cfg_wr32((r0 + 0x158u), s[0]);
    _cfg_wr32((r0 + 0x198u), s[3]);
    _cfg_wr32((r0 + 0x1d8u), s[4]);
L_002d28f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002d28fc:;
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d28f8; }
    goto L_002d28b4;
L_002d290c:;
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d28b4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013a92c, 352)
// 76 ARM instructions through pop {r4, r5, pc}; trailing data: 48 bytes.
extern "C" u32 __h18_lift_0013a92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a92c");
extern "C" u32 __h18_lift_0013a92c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r1;
    sp = (sp) - (0x34u);
    r1 = r0;
    r4 = r2;
    r0 = sp;
    r0 = __h18_call_002a84ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0xcu));
    s[4] = 0x3f800000u;
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    r0 = (r4) + (0x18u);
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r5 + 0x8u), s[0]);
    s[2] = _cfg_rd32(sp);
    _cfg_wr32(r4, s[2]);
    s[1] = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x4u), s[1]);
    s[0] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[3] = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0xcu), s[3]);
    s[3] = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x10u), s[3]);
    s[3] = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((r4 + 0x14u), s[3]);
    s[3] = _cfg_rd32((sp + 0x8u));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x18u), s[3]);
    s[3] = _cfg_rd32((sp + 0x18u));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x1cu), s[3]);
    s[3] = _cfg_rd32((sp + 0x28u));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x20u), s[3]);
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32(r4, s[2]);
    _cfg_wr32((r4 + 0x4u), s[1]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0xcu), s[3]);
    _cfg_wr32((r4 + 0x10u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[3] = _cfg_rd32((r4 + 0x18u));
    r4 = (r4) + (0x1cu);
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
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
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219d4c, 352)
// 83 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00219d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00219d4c");
extern "C" u32 __h18_lift_00219d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x24u));
    r4 = (r0) + (0xc0u);
    r3 = _cfg_rd32((r0 + 0xb8u));
    r2 = _cfg_add_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r5 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00219d90; }
    r1 = (r4) + (0xcu);
    s[0] = 0x0u;
    s[1] = 0x43c80000u;
    s[2] = 0x43700000u;
    _cfg_wr32((r4 + 0x8u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r4 + 0x4u), r1);
L_00219d90:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { _cfg_wr8((r4 + 0x3u), r0); }
    if (N != V) { goto L_00219e94; }
    r1 = (r0) + (0x24u);
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_00257614(r0, r1, r2, r3);
    r5 = 0x4ea81cu;
    r0 = (r5) + (0x100u);
    r1 = (r5) + (0x110u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = r6;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_00257614(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_rd32((r5 + 0x110u));
    r0 = (r5) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_rd32((r5 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[0] = 0x437f0000u;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[1];
    r0 = (((r0 << 24u)) >= 32u ? 0u : ((r0) << (((r0 << 24u)) & 31u)));
    r3 = (r2) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r2 = (r1) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r1 = s[0];
    r1 = (r1) & (0xffu);
    r0 = (r0) | (r1);
    r3 = _cfg_rev32(r0);
    r2 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r3 = (((r3 >> 24u)) >= 32u ? 0u : ((r3) >> (((r3 >> 24u)) & 31u)));
    r1 = _cfg_rev32(r0);
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    _cfg_wr8(r4, r3);
    r0 = (((r12 >> 8u)) >= 32u ? 0u : ((r0) >> (((r12 >> 8u)) & 31u)));
    _cfg_wr8((r4 + 0x1u), r2);
    _cfg_wr8((r4 + 0x2u), r0);
    _cfg_wr8((r4 + 0x3u), r1);
L_00219e94:;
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

// DECOMP_FUNC(0x0028933c, 352)
// 81 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0028933c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Filter4Poly_func_0028933c");
extern "C" u32 __h18_lift_0028933c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    r7 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    s[16] = 0x3f800000u;
    s[17] = 0x0u;
    r8 = 0x0u;
    if (Z) { goto L_00289380; }
    r0 = 0xcu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002893a0; }
    r1 = 0x4204d0u;
    _cfg_wr32((r0 + 0x8u), s[16]);
    goto L_0028939c;
L_00289380:;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002893a0; }
    r1 = 0x420358u;
    _cfg_wr32((r0 + 0x8u), s[17]);
L_0028939c:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
L_002893a0:;
    r6 = r0;
    r1 = r4;
    r0 = 0x64u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002893ec; }
    _cfg_wr32((r0 + 0x4u), r8);
    r1 = 0x420458u;
    s[0] = 0x3c23d70au;
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), r8);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x14u), r6);
    _cfg_wr32((r0 + 0x58u), s[17]);
    _cfg_wr32((r0 + 0x5cu), s[16]);
    r4 = r0;
    _cfg_wr32((r0 + 0x60u), r8);
L_002893ec:;
    r0 = 0x3ff848u;
    r1 = 0x31u;
    _cfg_wr32((r4 + 0x60u), r5);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x50u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r4;
    r0 = __h18_call_00347b80(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x18u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = r7;
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = r4;
    r0 = __h18_call_0023b5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r5 = (r5) + (0x34u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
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

// DECOMP_FUNC(0x00110258, 356)
// 87 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00110258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110258");
extern "C" u32 __h18_lift_00110258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r0;
    r0 = 0x44e360u;
    sp = (sp) - (0xcu);
    r4 = r2;
    r1 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0a0cff9u; }
    if (!Z) { goto L_001102bc; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x2u), r1);
    r0 = __h18_call_0011d854(r0, r1, r2, r3);
    r5 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = (sp) + (0x8u);
    r1 = r6;
    r0 = sp;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0011d5b4(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_001102c4; }
    r0 = __h18_call_0011d280(r0, r1, r2, r3);
    r0 = r6;
L_001102bc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_001102c4:;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0011d2cc(r0, r1, r2, r3);
    r1 = (sp) + (0x4u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) & (0x1u);
    r0 = __h18_call_002bb470(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) & (0x2u);
    r0 = (((r0 >> 1u)) >= 32u ? 0u : ((r0) >> (((r0 >> 1u)) & 31u)));
    r0 = __h18_call_002bb460(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0011d280(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = __h18_call_0011d270(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_0011d0d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0011d0b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001103a8; }
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0011d8c4(r0, r1, r2, r3);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = __h18_call_002bb450(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r3 = sp;
    r2 = (sp) + (0x4u);
    r1 = r5;
    r0 = __h18_call_0011d564(r0, r1, r2, r3);
    r1 = 0x110368u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    r0 = __h18_call_0011d12c(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_0011d31c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { r0 = __h18_call_0011d00c(r0, r1, r2, r3); }
L_001103a8:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6444, 356)
// 84 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002a6444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6444");
extern "C" u32 __h18_lift_002a6444(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x30000u;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r6 = r1;
    sp = (sp) - (0x48u);
    r1 = (r0) + (0xcu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { goto L_002a64b8; }
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
L_002a6490:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a64dc; }
    r1 = (0x2a64a8u) + (0xecu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a64e8;
L_002a64b8:;
    r0 = _cfg_rd8s((r1 + 0x1u));
    r0 = (r4) - ((r0 << 5u));
    r0 = _cfg_rd32((r0 + 0x604u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a6490;
L_002a64dc:;
    r1 = (0x2a64e4u) + (0xb8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
L_002a64e8:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002a650c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) & ~(0x10000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002a6520; }
    goto L_002a6588;
L_002a650c:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x48u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002a6520:;
    (void)_cfg_sub_f(r6, 0x20000u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x20u); }
    if (Z) { goto L_002a6538; }
    (void)_cfg_sub_f(r6, 0x30000u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x40u); }
    if (!Z) { goto L_002a653c; }
L_002a6538:;
    _cfg_wr32((r4 + 0x10u), r0);
L_002a653c:;
    r0 = (r0) | (0x1u);
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x1u;
    if (!Z) { r2 = 0x3u; }
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a656c; }
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { r2 = (r2) & ~(0x2u); }
    if (Z) { r2 = (r2) | (0x2u); }
L_002a656c:;
    r0 = 0x80u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x152f74u;
    r1 = 0x0u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002ae6c8(r0, r1, r2, r3);
L_002a6588:;
    sp = (sp) + (0x48u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a826c, 356)
// 83 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, ip, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002a826c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a826c");
extern "C" u32 __h18_lift_002a826c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 56u;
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
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    r6 = r3;
    r10 = r0;
    r11 = r1;
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a8298; }
    r0 = __h18_call_002bb420(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0cc04u; }
    if (Z) { goto L_002a83b0; }
L_002a8298:;
    /* nop/hint */
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_002a82b8; }
    r1 = 0x44e360u;
    _cfg_wr8((r1 + 0x1u), r0);
    r0 = __h18_call_00129af4(r0, r1, r2, r3);
L_002a82b8:;
    r0 = r10;
    r0 = __h18_call_0014fce8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bb4d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
    r7 = 0xc8a0cff0u;
    r8 = 0xe0a0cc08u;
    r9 = 0xc8a0cc02u;
L_002a82f0:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = r6;
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_0014feac(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r9, N, Z, C, V); }
    if (Z) { goto L_002a8350; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a837c; }
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002c5624(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_002a8390;
L_002a8350:;
    r12 = 0xf4240u;
    r1 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = r4 + (r2 * r12);
    r1 = r2 + (r1 * r3);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a82f0;
L_002a837c:;
    /* nop/hint */
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
L_002a8390:;
    r0 = r4;
    r1 = 0x2a839cu;
    r2 = (r4 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb4c0(r0, r1, r2, r3);
    r0 = r4;
L_002a83b0:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x002f59c8, 356)
// 80 ARM instructions through pop {r4, r5, r6, r7, r8, sb, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_002f59c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("BustupTex_func_002f59c8");
extern "C" u32 __h18_lift_002f59c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r0;
    sp = (sp) - (0xcu);
    r1 = 0x45eu;
    r0 = 0x403850u;
    r0 = r0;
    r8 = 0x1u;
    r1 = 0x100u;
    r3 = 0x90u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x90u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = 0x1fu;
    _cfg_wr32((r4 + 0x10u), r1);
    r9 = 0x0u;
    s[0] = 0x43160000u;
    _cfg_wr32(r4, r9);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x20u), s[0]);
    r1 = 0x1u;
    r0 = 0x1au;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = (r5) - (0x1u);
    r0 = (r6) + ((r1 << 1u));
    r0 = _cfg_rd16s(r0);
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x7cu), r8); }
    if (!Z) { goto L_002f5ac0; }
    r2 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f5abc; }
    r5 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x1u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f5ab0; }
    r1 = (r4) + (0x10u);
    r0 = _cfg_rd32(r5);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x10000u;
    r0 = __h18_call_002aeb78(r0, r1, r2, r3);
    goto L_002f5ab8;
L_002f5ab0:;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
L_002f5ab8:;
    _cfg_wr32((r4 + 0xcu), r0);
L_002f5abc:;
    _cfg_wr8((r4 + 0x7cu), r9);
L_002f5ac0:;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    r2 = (r4) + (0x28u);
    r1 = 0x1ce3a4u;
    r0 = 0x2cfabcu;
    r5 = (sp) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = 0x0u;
    _cfg_wr8((r4 + 0x30u), r9);
    _cfg_wr8((r4 + 0x31u), r8);
    _cfg_wr32(sp, r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r0 = 0x403840u;
    r1 = 0x2u;
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x001597f8, 360)
// 84 ARM instructions through pop {r4, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001597f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001597f8");
extern "C" u32 __h18_lift_001597f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0xdu));
    sp = (sp) - (0x18u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_001598a0; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001598a0; }
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001598a0; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001598a0; }
    s[0] = _cfg_rd32((r1 + 0x4u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001598a0; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001598a0; }
    r2 = _cfg_rd32(r1);
    r12 = 0x3e8u;
    r0 = 0xd6853cc1u;
    r2 = (r2) * (r12);
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r2)); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_rd8((r1 + 0xcu));
    r0 = (((r0 >> 12u)) >= 32u ? 0u : ((r0) >> (((r0 >> 12u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x4u; }
    if (Z) { r2 = 0x2u; }
    r12 = (r2) * (r0);
    r12 = (r12) + ((r12 << 2u));
    (void)_cfg_sub_f(r3, (r12 << 7u), N, Z, C, V);
    if (C) { goto L_001598ac; }
L_001598a0:;
    sp = (sp) + (0x18u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001598ac:;
    _cfg_wr16((sp + 0xcu), r0);
    _cfg_wr16((sp + 0x6u), r2);
    s[1] = 0x43000000u;
    s[0] = _cfg_rd32((r1 + 0x4u));
    r3 = 0x3f733333u;
    s[2] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r2 = 0x4u;
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    _cfg_wr16((sp + 0xeu), r0);
    s[0] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr16(sp, r2);
    r0 = s[0];
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f733333u; }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r1 = s[1];
    _cfg_wr16((sp + 0x10u), r0);
    _cfg_wr16((sp + 0x12u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002a4db4(r0, r1, r2, r3);
    r4 = _cfg_rd8s((r4 + 0xdu));
    /* nop */
    r0 = __h18_call_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r4;
    r0 = __h18_call_0015616c(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e1bb0, 364)
// 85 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001e1bb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e1bb0");
extern "C" u32 __h18_lift_001e1bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x4ea81cu;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    r0 = (r4) + (0x100u);
    s[18] = s[0];
    sp = (sp) - (0x60u);
    { u32 _b = r0;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    s[24] = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r1 = (r4) + (0x100u);
    r6 = 0x472540u;
    r2 = r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x10u);
    r5 = (r6) + (0x10u);
    r3 = (sp) + (0x10u);
    r0 = sp;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = _cfg_rd32(r5);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((sp + 0x18u), r1);
    r1 = 0x0u;
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    s[0] = 0x0u;
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0xcu), s[0]);
    s[17] = s[0];
    s[16] = _cfg_rd32(sp);
    r0 = (r4) + (0x104u);
    { u32 _b = r1;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r4 + 0x100u), s[16]);
    _cfg_wr32((r4 + 0x10cu), s[17]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = __h18_call_0028cbd0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[2] = _cfg_rd32((sp + 0x4cu));
    r0 = (r4) + (0x100u);
    r6 = (r6) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[21]);
    _cfg_wr32(_b + 4u, s[22]);
    _cfg_wr32(_b + 8u, s[23]);
    _cfg_wr32(_b + 12u, s[24]);
    }
    r0 = (r4) + (0x110u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r4) + (0x104u);
    s[0] = _cfg_rd32((r4 + 0x100u));
    s[1] = _cfg_rd32((r4 + 0x110u));
    r1 = 0x44bb8000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x104u));
    s[1] = _cfg_rd32((r4 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x108u));
    s[1] = _cfg_rd32((r4 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x11cu));
    s[0] = _cfg_rd32((r4 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x100u));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x100u), s[16]);
    _cfg_wr32((r4 + 0x10cu), s[17]);
    r0 = (r4) + (0x104u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    sp = (sp) + (0x60u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = 0x44228000u;
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x44bb8000u; }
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

// DECOMP_FUNC(0x00275818, 364)
// 87 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00275818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275818");
extern "C" u32 __h18_lift_00275818(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r4 = 0x0u;
    r8 = r4;
    r10 = 0x1u;
    r7 = 0x447a60u;
    r9 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
L_0027583c:;
    r0 = _cfg_rd32(r7);
    r1 = ((r4 << 4u)) - (r4);
    r5 = (r0) + ((r1 << 2u));
    { u32 _a = (r5 + 0x24u); u32 _wb = (r5 + 0x24u); r1 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r5 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00275960; }
    r1 = _cfg_rd8((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r5 + 0x2cu)); }
    if (!Z) { goto L_00275878; }
    r1 = _cfg_rd32((r5 + 0x34u));
    r0 = (r0) + ((r1 << 3u));
    r6 = _cfg_rd32((r0 + 0x18u));
L_00275878:;
    r0 = _cfg_rd8((r9 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x8u));
    if (Z) { goto L_002758c0; }
    s[0] = s[16];
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_0028c8d0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00275960; }
    r0 = (r0) | (0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    goto L_00275960;
L_002758c0:;
    s[0] = s[17];
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_0028c8d0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_002758f4; }
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r10);
L_002758f4:;
    r0 = _cfg_rd8((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275960; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r2 = (r5) + (0xcu);
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    /* nop/hint */
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0027595c; }
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_00287300(r0, r1, r2, r3);
L_0027595c:;
    _cfg_wr8((r5 + 0x20u), r8);
L_00275960:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0027583c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
