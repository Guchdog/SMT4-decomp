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


#ifndef H18_CFG_SEL_HELPERS_H
#define H18_CFG_SEL_HELPERS_H
static inline u32 _cfg_uadd8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        if (s >= 0x100u) ge |= (1u << i);
        r |= ((s & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_ssub8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        s32 d = static_cast<s32>(static_cast<s8>((a >> (i * 8u)) & 0xFFu))
              - static_cast<s32>(static_cast<s8>((b >> (i * 8u)) & 0xFFu));
        if (d >= 0) ge |= (1u << i);
        r |= ((static_cast<u32>(d) & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_sel(u32 rn, u32 rm, u32 GE) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 lane = ((GE >> i) & 1u) ? ((rn >> (i * 8u)) & 0xFFu) : ((rm >> (i * 8u)) & 0xFFu);
        r |= (lane << (i * 8u));
    }
    return r;
}
#endif
extern "C" void func_00163534(const u32*);
extern "C" void func_001672ac(const u32*);

extern "C" u32 __h18_call_002830e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002830e0"); // 0x002830e0
extern "C" u32 __h18_call_00282f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282f3c"); // 0x00282f3c
extern "C" u32 __h18_call_003171f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003171f8"); // 0x003171f8
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_001ed720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed720"); // 0x001ed720
extern "C" u32 __h18_call_002cc20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cc20c"); // 0x002cc20c
extern "C" u32 __h18_call_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70"); // 0x0026fa70
extern "C" u32 __h18_call_00234278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234278"); // 0x00234278
extern "C" u32 __h18_call_00233ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233ac0"); // 0x00233ac0
extern "C" u32 __h18_call_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0"); // 0x0027eda0
extern "C" u32 __h18_call_00233f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00233f0c"); // 0x00233f0c
extern "C" u32 __h18_call_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00126edc"); // 0x00126edc
extern "C" u32 __h18_call_0027ec00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027ec00"); // 0x0027ec00
extern "C" u32 __h18_call_002bacec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bacec"); // 0x002bacec
extern "C" u32 __h18_call_002ad46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad46c"); // 0x002ad46c
extern "C" u32 __h18_call_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7cc"); // 0x0026b7cc
extern "C" u32 __h18_call_00233f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00233f4c"); // 0x00233f4c
extern "C" u32 __h18_call_00387d00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00387d00"); // 0x00387d00
extern "C" u32 __h18_call_002b8584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b8584"); // 0x002b8584
extern "C" u32 __h18_call_003889dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003889dc"); // 0x003889dc
extern "C" u32 __h18_call_0027ec84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027ec84"); // 0x0027ec84
extern "C" u32 __h18_call_002a17c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a17c0"); // 0x002a17c0
extern "C" u32 __h18_call_002a150c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a150c"); // 0x002a150c
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_00395a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395a4c"); // 0x00395a4c
extern "C" u32 __h18_call_002bcbb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcbb0"); // 0x002bcbb0
extern "C" u32 __h18_call_00241ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241ac0"); // 0x00241ac0
extern "C" u32 __h18_call_002cf6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf6a4"); // 0x002cf6a4
extern "C" u32 __h18_call_0030ab70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030ab70"); // 0x0030ab70
extern "C" u32 __h18_call_002efee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002efee8"); // 0x002efee8
extern "C" u32 __h18_call_00215bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00215bc0"); // 0x00215bc0
extern "C" u32 __h18_call_00223be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223be8"); // 0x00223be8
extern "C" u32 __h18_call_002cf68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf68c"); // 0x002cf68c
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78"); // 0x0027db78
extern "C" u32 __h18_call_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4"); // 0x00273fa4
extern "C" u32 __h18_call_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4"); // 0x00273ec4
extern "C" u32 __h18_call_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296bd8"); // 0x00296bd8
extern "C" u32 __h18_call_00235744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00235744"); // 0x00235744
extern "C" u32 __h18_call_00289f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289f00"); // 0x00289f00
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4


// Batch 45 C: exact raw code.bin wrappers; full mode-specific Capstone coverage, semantics are not reconstructed.

extern "C" void engine_func_002c4b30(void* buf, u32 size);
extern "C" void engine_func_002bf86c(void* dst, const void* src);
extern "C" u32 engine_func_003d9b0c(u8* self, u32 r6, u32 a1, u32 a2, float f0, float f1, s32 kind,
                                    u32 extra, void* buf);

// DECOMP_FUNC(0x0023c85c, 744)
extern "C" u32 engine_func_0023c85c(u8* self, u32 a1, u32 a2, s32 kind, float f0, float f1,
                                    s32 slot_idx, u32 extra) {
    if (kind >= 10) {
        return 0u;
    }

    alignas(4) u8 buf[0x80];
    engine_func_002c4b30(buf, 0x80u);

    u32 r6 = 0xFFu;
    if (static_cast<u32>(kind) < 10u) {
        static const s8 kMaxSlots[10] = {4, 4, 4, 4, 11, 2, 5, 3, 1, 1};
        static const u16 kByteOffsets[10] = {
            0x1D00u, 0x1F30u, 0x2160u, 0x2390u, 0x25C0u,
            0x2BC4u, 0x2CDCu, 0x3070u, 0x3218u, 0x2F9Cu,
        };
        if (kind < 8 ? (slot_idx >= static_cast<s32>(kMaxSlots[kind])) : (slot_idx != 0)) {
            return 0u;
        }
        u8* const rec = self + kByteOffsets[kind] + ((kind < 8) ? (slot_idx * 0x8C) : 0);
        r6 = rec[0];
        engine_func_002bf86c(buf, rec + 8);
    }

    return engine_func_003d9b0c(self, r6, a1, a2, f0, f1, kind, extra, buf);
}

extern "C" s32 battle_func_0022a5d8(void* sub, u32 cmd);
extern "C" const u32* battle_func_0022a4d8(void* sub, u32 cmd);
extern "C" const u32* battle_func_0022a5f8(void* sub, u32 cmd);

// DECOMP_FUNC(0x003c6224, 940)
extern "C" void battle_func_003c6224(u8* self, u8* r4_obj, u32 cmd) {
    if (cmd >= 31u) {
        return;
    }

    void* const sub = *reinterpret_cast<void* const*>(self + 0x10u);
    if (cmd == 0u) {
        const s32 b = battle_func_0022a5d8(sub, 0u);
        u8* const g = *reinterpret_cast<u8* const*>(0x004342C8u);
        u32* const f = reinterpret_cast<u32*>(g + 0x634u);
        *f = (b != 0) ? (*f | 0x100u) : (*f & ~0x100u);
        return;
    }
    if (cmd == 1u) {
        const u32 val = *battle_func_0022a4d8(sub, 1u);
        u8* const g = *reinterpret_cast<u8* const*>(0x004342C8u);
        *reinterpret_cast<u32*>(g + 0x560u) = val;
        return;
    }
    if (cmd == 2u) {
        const s32 b = battle_func_0022a5d8(sub, 2u);
        u32* const f = reinterpret_cast<u32*>(r4_obj + 0x44A8u);
        *f = (b != 0) ? (*f | 0x40000000u) : (*f & ~0x40000000u);
        return;
    }

    static const u32 kTargetAddrs[28] = {
        0x00493554u, 0x0049355Cu, 0x00434310u, 0x00434314u, 0x00434318u, 0x0043431Cu,
        0x004342D4u, 0x004342D8u, 0x00434320u, 0x00434324u, 0x004342E0u, 0x00434328u,
        0x0043432Cu, 0x00434330u, 0x004342E4u, 0x00434334u, 0x00434338u, 0x004342E8u,
        0x0043433Cu, 0x00434340u, 0x004342ECu, 0x00434344u, 0x00434348u, 0x0043434Cu,
        0x00434350u, 0x00434354u, 0x00439CECu, 0x004342F0u,
    };

    const bool use_a4d8 = (cmd <= 7u || cmd == 11u || cmd == 15u);
    const u32 val = *(use_a4d8 ? battle_func_0022a4d8(sub, cmd) : battle_func_0022a5f8(sub, cmd));
    *reinterpret_cast<u32*>(kTargetAddrs[cmd - 3u]) = val;
}

extern "C" const u8* script_vm_func_002b66ec();
extern "C" const u8* battle_func_002ae3f0(u32 skill_id);
extern "C" u32 battle_func_002ae464(u32 skill_id);
extern "C" const u8* camp_func_002a8a08();
extern "C" const u8* camp_func_002a89e4(s32 index);

namespace {

__attribute__((always_inline)) inline void collect_valid_skills_1b02e8(const u8* unit, u16* out) {
    u32 count = 0u;
    for (s32 slot = 0; slot < 8; ++slot) {
        const u16 skill_id = *reinterpret_cast<const u16*>(unit + 0x34 + slot * 2);
        const u8* const skill = battle_func_002ae3f0(skill_id);
        if (skill != nullptr && skill[0x55] == 0u && battle_func_002ae464(skill_id) == 0u) {
            out[count++] = skill_id;
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x001b02e8, 944)
extern "C" void battle_func_001b02e8(u8* self) {
    for (u32 i = 0u; i < 16u; ++i) {
        *reinterpret_cast<u32*>(self + 0x341Cu + i * 4u) = 0u;
    }

    u32 mc_count = 0u;
    for (s32 slot = 0; slot < 8; ++slot) {
        const u8* const mc = script_vm_func_002b66ec();
        const u16 skill_id = *reinterpret_cast<const u16*>(mc + 0x34 + slot * 2);
        const u8* const skill = battle_func_002ae3f0(skill_id);
        if (skill != nullptr && skill[0x55] == 0u && battle_func_002ae464(skill_id) == 0u) {
            *reinterpret_cast<u16*>(self + 0x341Cu + mc_count * 2u) = skill_id;
            ++mc_count;
        }
    }

    for (s32 party_idx = 0; party_idx < 3; ++party_idx) {
        const u8* const pt = camp_func_002a8a08();
        if (*reinterpret_cast<const s8*>(pt + 0x9108 + party_idx) < 0) {
            continue;
        }
        const u8* const pt2 = camp_func_002a8a08();
        const s8 unit_idx = *reinterpret_cast<const s8*>(pt2 + 0x9108 + party_idx);
        const u8* const demon = camp_func_002a89e4(unit_idx);
        if (demon == nullptr) {
            continue;
        }
        collect_valid_skills_1b02e8(
            demon, reinterpret_cast<u16*>(self + 0x342Cu + static_cast<u32>(party_idx) * 0x10u));
    }
}

extern "C" u32 __h18_lift_001b0454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001b0454");
extern "C" u32 __h18_lift_001b0454(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x610u);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002830e0(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00282f3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_001b0490; }
    sp = (sp) + (0x610u);
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r1;
    return __h18_call_003171f8(r0, r1, r2, r3);
L_001b0490:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b0650; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    r7 = 0x323232ffu;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (!Z) { goto L_001b04ec; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (C && !Z) { r0 = (r6) + (0x100u); }
    if (C && !Z) { r0 = (r0) + (0xf9u); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001b04ec:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { goto L_001b0534; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (C && !Z) { r0 = (r6) + (0x200u); }
    if (C && !Z) { r0 = (r0) + (0x4du); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001b0534:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001b0578; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (C && !Z) { r0 = (r6) + (0xa9u); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001b0578:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { goto L_001b05c0; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (C && !Z) { r0 = (r6) + (0x200u); }
    if (C && !Z) { r0 = (r0) + (0xa1u); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001b05c0:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b0604; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r0 = (r6) + (0x1u); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001b0604:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001b0688; }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    sp = (sp) + (0x610u);
    if (C && !Z) { r0 = (r4) + (0x55u); }
    if (!C || Z) { r0 = r5; }
    r1 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0029f10c(r0, r1, r2, r3);
L_001b0650:;
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (!Z) { goto L_001b0678; }
    r4 = sp;
    r0 = ((r5) & 0xFFFFu);
    r1 = r4;
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r3 = r4;
L_001b0678:;
    r2 = ((r5) & 0xFFFFu);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_001b0688:;
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

extern "C" void script_vm_func_0026ee9c(float* out_dist, s32 a1, s32 a2, const u8* plane,
                                        float px, float py, float pz, float radius);

namespace {

__attribute__((always_inline)) inline u32 float_to_bits_27f6fc(float v) {
    union {
        float f;
        u32 u;
    } cvt;
    cvt.f = v;
    return cvt.u;
}

__attribute__((always_inline)) inline void zero_flags_27f6fc(u8* dst, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        dst[i] = 0u;
    }
}

}  // namespace

// DECOMP_FUNC(0x0027f6fc, 956)
extern "C" u32 script_vm_func_0027f6fc(float* pos, float* prev_pos) {
    u8* const g_sl = reinterpret_cast<u8*>(0x0049F91Cu);
    const u32* const g_tbl = reinterpret_cast<const u32*>(0x00446FE8u);
    u8* const arr0 = reinterpret_cast<u8*>(0x0049E45Cu);
    u8* const arr1 = reinterpret_cast<u8*>(0x0049E65Cu);
    u8* const arr2 = reinterpret_cast<u8*>(0x0049E7DCu);
    u8* const arr3 = reinterpret_cast<u8*>(0x0049E87Cu);
    u8* const arrs[4] = {arr0, arr1, arr2, arr3};

    s32 r8 = -1;
    u32 ret_flag = 0u;
    float px = pos[0];
    float py = pos[1];
    float pz = pos[2];
    const float orig_x = px;
    const float orig_y = py;
    const float orig_z = pz;

    *reinterpret_cast<s32*>(g_sl + 0x3D0u) = -1;
    *reinterpret_cast<s32*>(g_sl + 0x3D4u) = -1;

    for (s32 i = 0; i < 4; ++i) {
        zero_flags_27f6fc(arrs[i], static_cast<s32>(g_tbl[1 + i]));
    }

    const float dx = px - prev_pos[0];
    const float dy = py - prev_pos[1];
    const float dz = pz - prev_pos[2];
    float dist;
#if defined(__arm__)
    __asm__("vsqrt.f32 %0, %1" : "=t"(dist) : "t"(dx * dx + dy * dy + dz * dz));
#else
    dist = _cfg_sqrtf(dx * dx + dy * dy + dz * dz);
#endif
    if (static_cast<s32>(0x3C23D70Au) > static_cast<s32>(float_to_bits_27f6fc(dist))) {
        return 1u;
    }

    py += 15.0f;
    for (s32 pass = 0; pass < 4; ++pass) {
        const float radius = (pass < 2) ? 25.0f : 60.0f;
        const s32 count = static_cast<s32>(g_tbl[1 + pass]);
        const u8* plane = reinterpret_cast<const u8*>(g_tbl[6 + pass]);
        for (s32 idx = 0; idx < count; ++idx, plane += 0xA8) {
            if (plane[8] == 0u) {
                continue;
            }
            const float nx = *reinterpret_cast<const float*>(plane + 0x0C);
            const float ny = *reinterpret_cast<const float*>(plane + 0x10);
            const float nz = *reinterpret_cast<const float*>(plane + 0x14);
            const float d = *reinterpret_cast<const float*>(plane + 0x18);
            const float signed_dist = (px * nx + py * ny + pz * nz) - d;
            const float abs_dist = (signed_dist < 0.0f) ? -signed_dist : signed_dist;
            if (radius <= abs_dist) {
                continue;
            }

            float out_dist = 0.0f;
            script_vm_func_0026ee9c(&out_dist, *reinterpret_cast<const s8*>(plane + 4),
                                    *reinterpret_cast<const s8*>(plane + 5), plane, px, py, pz,
                                    radius);
            if (0.0f > out_dist) {
                continue;
            }

            const float proj_x = px - nx * signed_dist;
            const float proj_y = py - ny * signed_dist;
            const float proj_z = pz - nz * signed_dist;
            if (plane[4] == 1u) {
                *reinterpret_cast<s32*>(g_sl + 0x3D4u) = idx;
                *reinterpret_cast<s32*>(g_sl + 0x3D0u) = pass;
                if (pass == 0 || pass == 1) {
                    arrs[pass][idx] = 1u;
                }
                if (r8 > -1 && out_dist < abs_dist) {
                    out_dist = abs_dist;
                }
                ret_flag = 1u;
                px = proj_x + nx * out_dist;
                py = proj_y + ny * out_dist;
                pz = proj_z + nz * out_dist;
                if (out_dist == radius) {
                    r8 = idx;
                }
            } else {
                if (pass == 2 || pass == 3) {
                    arrs[pass][idx] = 1u;
                }
                if (signed_dist >= 0.0f) {
                    if (abs_dist > out_dist) {
                        out_dist = abs_dist;
                    }
                    px = proj_x + nx * out_dist;
                    py = proj_y + ny * out_dist;
                    pz = proj_z + nz * out_dist;
                }
            }
        }
    }

    pos[0] = px;
    pos[1] = py - 25.0f;
    pos[2] = pz;
    prev_pos[0] = orig_x;
    prev_pos[1] = orig_y;
    prev_pos[2] = orig_z;
    return ret_flag;
}
extern "C" u8* engine_func_002c2b1c();
extern "C" void camp_func_0029c0fc(u32 a0, u32 a1);
extern "C" void ui_func_002be7fc(u8* dst, const char* fmt, u32 a, u32 b);
extern "C" void script_vm_func_00259544(s32 a, u32 b);
extern "C" void script_vm_func_0027de00();
extern "C" void script_vm_func_0027db24(u32 a);
extern "C" float engine_func_00287d54(float x0, float y0, float z0, float x1, float y1, float z1);
extern "C" float script_vm_func_0028277c(float ang);
extern "C" float script_vm_func_00282600(float ang);
extern "C" void engine_func_00253aa0(u8* obj, u32 mode);
extern "C" float script_vm_func_00287e4c(float x0, float y0, float z0, float x1, float y1, float z1);
extern "C" float script_vm_func_0027f150(float a, float b, float c);

namespace {

__attribute__((always_inline)) inline u32 float_to_bits_2d2a94(float v) {
    union {
        float f;
        u32 u;
    } cvt;
    cvt.f = v;
    return cvt.u;
}

__attribute__((always_inline)) inline float bits_to_float_2d2a94(u32 u) {
    union {
        float f;
        u32 u;
    } cvt;
    cvt.u = u;
    return cvt.f;
}

__attribute__((always_inline)) inline void apply_event_2d2a94(u8* r4, u8* sb, u8* r7,
                                                              bool allow_zero_hook) {
    if (r4[0x50] == 0u) {
        return;
    }
    if (*reinterpret_cast<const u32*>(sb + 0x36Cu) != 0u) {
        *reinterpret_cast<u16*>(r7 + 0x22u) =
            static_cast<u16>(*reinterpret_cast<const u32*>(r4 + 0x58u));
    }
    const s32 v68 = *reinterpret_cast<const s32*>(r4 + 0x68u);
    if (v68 > 0) {
        if (*reinterpret_cast<const u32*>(r4 + 0x64u) != 0u) {
            sb[0x145] = 1u;
            *reinterpret_cast<s32*>(sb + 0x148u) = v68;
            ui_func_002be7fc(sb + 0x14Cu, "e%03d_%02d", static_cast<u32>(v68),
                             *reinterpret_cast<const u32*>(r4 + 0x6Cu));
        } else {
            script_vm_func_00259544(v68, *reinterpret_cast<const u32*>(r4 + 0x6Cu));
        }
    } else if (allow_zero_hook) {
        script_vm_func_0027de00();
    }
    script_vm_func_0027db24(*reinterpret_cast<const u32*>(r4 + 0x70u));
    const s32 v5c = *reinterpret_cast<const s32*>(r4 + 0x5Cu);
    if (v5c > 0) {
        *reinterpret_cast<s32*>(sb + 0x1B8u) = v5c;
        *reinterpret_cast<u32*>(sb + 0x1BCu) = *reinterpret_cast<const u32*>(r4 + 0x60u);
    }
    if (r4[0x7C] != 0u) {
        const u32 v54 = *reinterpret_cast<const u32*>(r4 + 0x54u);
        u8* const rec = r7 + 0xF2Au + v54 * 20u;
        if (rec[0] != 0u) {
            sb[0x19B] = 1u;
            *reinterpret_cast<s16*>(sb + 0x19Cu) = *reinterpret_cast<const s8*>(rec);
            *reinterpret_cast<s16*>(sb + 0x19Eu) = *reinterpret_cast<const s8*>(rec + 1);
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x002d2a94, 956)
extern "C" s32 script_vm_func_002d2a94() {
    u8* const r6 = *reinterpret_cast<u8* const*>(0x00447600u);
    u8* const r7 = engine_func_002c2b1c();
    u8* const sb = reinterpret_cast<u8*>(0x0049F91Cu);

    if (*reinterpret_cast<const u32*>(sb + 0x364u) != 0u ||
        *reinterpret_cast<const u32*>(r6 + 4u) == 0u) {
        return -1;
    }

    *reinterpret_cast<u32*>(sb + 0x1B8u) = 0u;
    *reinterpret_cast<u32*>(sb + 0x1BCu) = 0u;
    sb[0x19B] = 0u;

    s16 val_194 = *reinterpret_cast<const s16*>(sb + 0x194u);
    if (val_194 > 0) {
        val_194 = static_cast<s16>(val_194 - 1);
        *reinterpret_cast<s16*>(sb + 0x194u) = val_194;
        if (val_194 != 1) {
            return -1;
        }
        sb[0x198] = 1u;
        const s16 idx = *reinterpret_cast<const s16*>(sb + 0x196u);
        u8* const r4 = r6 + idx * 0x180 + 0x34;
        camp_func_0029c0fc(0x15u, 1u);
        apply_event_2d2a94(r4, sb, r7, true);
        return *reinterpret_cast<const s32*>(r4 + 0x70u);
    }

    const float kDeg2Rad = bits_to_float_2d2a94(0x3C8EFA35u);
    const float k100 = 100.0f;
    u8* const player_obj = *reinterpret_cast<u8* const*>(0x00447E88u);
    const float* const p_pos = reinterpret_cast<const float*>(player_obj + 0x1Cu);

    for (s32 i = 0; i < 0x20; ++i) {
        u8* const r4 = r6 + i * 0x180 + 0x34;
        if (r4[0] == 0u) {
            continue;
        }
        if (r4[0x17C] == 0u) {
            continue;
        }
        const u32 type84 = *reinterpret_cast<const u32*>(r4 + 0x84u);
        if (type84 == 0x13u) {
            continue;
        }
        if (type84 == 3u && *reinterpret_cast<const s32*>(r4 + 0x88u) < 0x14) {
            continue;
        }
        if (*reinterpret_cast<const u32*>(r4 + 0x30u) == 6u) {
            continue;
        }

        const float x = *reinterpret_cast<const float*>(r4 + 0x20u);
        const float y = *reinterpret_cast<const float*>(r4 + 0x24u);
        const float z = *reinterpret_cast<const float*>(r4 + 0x28u);
        const float dist1 = engine_func_00287d54(p_pos[0], p_pos[1], p_pos[2], x, y, z);
        if (static_cast<s32>(0x42700000u) <= static_cast<s32>(float_to_bits_2d2a94(dist1))) {
            const u32 st174 = *reinterpret_cast<const u32*>(r4 + 0x174u);
            if ((st174 == 6u || st174 == 0x10u) && *reinterpret_cast<const u32*>(r4 + 0x30u) == 4u) {
                const float ang = *reinterpret_cast<const float*>(r4 + 0x2Cu) * kDeg2Rad;
                const float x2 = x + script_vm_func_0028277c(ang) * k100;
                const float z2 = z + script_vm_func_00282600(ang) * k100;
                const float dist2 =
                    engine_func_00287d54(p_pos[0], p_pos[1], p_pos[2], x2, y, z2);
                if (static_cast<s32>(float_to_bits_2d2a94(dist2)) >=
                    static_cast<s32>(0x42700000u)) {
                    continue;
                }
            } else {
                continue;
            }
        }

        sb[0x199] = 0u;
        engine_func_00253aa0(r4, 2u);
        const float ang_to = script_vm_func_00287e4c(p_pos[0], p_pos[1], p_pos[2], x, y, z);
        const float yaw = *reinterpret_cast<const float*>(player_obj + 0x4Cu);
        const float diff = script_vm_func_0027f150(yaw, ang_to, yaw);
        if (static_cast<s32>(float_to_bits_2d2a94(diff)) > static_cast<s32>(0x42F00000u)) {
            sb[0x19A] = 1u;
        }
        apply_event_2d2a94(r4, sb, r7, false);
        return *reinterpret_cast<const s32*>(r4 + 0x70u);
    }
    return -1;
}
extern "C" s32 script_vm_func_00299064(u32 arg0);
extern "C" u32 script_vm_func_00290694();
extern "C" void ui_func_002bf460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern "C" void func_002bf558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern "C" s32 script_vm_func_002990bc(u32 arg0);
extern "C" const u8* script_vm_func_002b6700();
extern "C" s32 script_vm_func_0028f5a8(u32 arg0);
extern "C" s32 script_vm_func_002990dc(u32 arg0, s32 idx, s32* out_val);
extern "C" s32 script_vm_func_0029909c(u32 arg0);
extern "C" s32 script_vm_func_0028f460(u32 arg0);
extern "C" s32 script_vm_func_00333ce0(u32 arg0);

// DECOMP_FUNC(0x001af748, 960)
extern "C" u32 ui_func_001af748(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    const u32 default_ret = (arg4 != 0u) ? 0xFFFFFFFFu : 0xFFu;
    const u32 grey_ret = (arg4 != 0u) ? 0x787878FFu : 0x5A5A5AFFu;
    const u32 green_ret = (arg4 != 0u) ? 0x72E027FFu : 0x008400FFu;

    const u8* const global_obj = *reinterpret_cast<const u8* const*>(0x0043DD50u);
    if (global_obj[0x5C4] != 0u) {
        if (script_vm_func_00299064(arg0) != 0) {
            if (script_vm_func_00290694() != 0u) {
                ui_func_002bf460(2u, 0x29u, 0x92u, arg1, arg2, arg3);
                return grey_ret;
            }
            func_002bf558(2u, 0x29u, 0x0Cu, arg1, arg2, arg3);
            return green_ret;
        }
        if (script_vm_func_002990bc(arg0) == 0) {
            return default_ret;
        }
        ui_func_002bf460(2u, 0x29u, 0x93u, arg1, arg2, arg3);
        return grey_ret;
    }

    const u8* const ctx = script_vm_func_002b6700();
    if (ctx == nullptr) {
        return default_ret;
    }

    if (ctx[6] != 0u) {
        if (script_vm_func_0028f5a8(arg0) == 0) {
            if (script_vm_func_00333ce0(arg0) != 0) {
                ui_func_002bf460(2u, 0x29u, 0x91u, arg1, arg2, arg3);
                return grey_ret;
            }
            const u32 msg_id = (script_vm_func_002990bc(arg0) != 0) ? 0x93u : 0x91u;
            ui_func_002bf460(2u, 0x29u, msg_id, arg1, arg2, arg3);
            return grey_ret;
        }
        if (script_vm_func_00290694() == arg0) {
            func_002bf558(2u, 0x29u, 0x0Du, arg1, arg2, arg3);
            return green_ret;
        }
        if (script_vm_func_002990bc(arg0) != 0) {
            ui_func_002bf460(2u, 0x29u, 0x93u, arg1, arg2, arg3);
        }
        return default_ret;
    }

    bool all_clear = true;
    for (s32 i = 0; i < 6; ++i) {
        s32 out_val = 0;
        if (script_vm_func_002990dc(arg0, i, &out_val) != 0) {
            if (script_vm_func_002990bc(arg0) == 0 || script_vm_func_0029909c(arg0) != 0) {
                if (out_val > 0) {
                    all_clear = false;
                    break;
                }
            } else {
                all_clear = false;
                break;
            }
        }
    }

    if (script_vm_func_0028f460(arg0) != 0) {
        if (all_clear) {
            func_002bf558(2u, 0x29u, 0x0Eu, arg1, arg2, arg3);
            return default_ret;
        }
        if (script_vm_func_002990bc(arg0) == 0) {
            return default_ret;
        }
        ui_func_002bf460(2u, 0x29u, 0x93u, arg1, arg2, arg3);
        if (script_vm_func_0029909c(arg0) != 0) {
            return default_ret;
        }
        return grey_ret;
    }

    if (script_vm_func_0029909c(arg0) == 0 && script_vm_func_002990bc(arg0) != 0) {
        ui_func_002bf460(2u, 0x29u, 0x93u, arg1, arg2, arg3);
    } else {
        ui_func_002bf460(2u, 0x29u, 0xC2u, arg1, arg2, arg3);
    }
    return default_ret;
}

extern "C" void func_0035a408(void* iter);
extern "C" s32 func_0035a2e4(void* iter, const u16* path);
extern "C" s32 func_0035a350(void* iter, void* comp_out);
extern "C" s32 func_00239dec(void* self, u32* next_id_out, void* info_out, const void* state);
extern "C" s32 func_00239d2c(void* self, u32* parent_id_out, u32* parent_meta_out, u32 zero0,
                             u32 zero1, u32 cur_dir_id);
extern "C" s32 func_0035a420(void* comp_out, const void* tmp_pair, const u16* path);
extern "C" s32 func_003e0e7c(void* iter, void* comp_out);
extern "C" s32 func_00225678(void* self, u32* dummy_out, void* dst_entry, void* dst_info,
                             u32 entry_id, u32 entry_len, const u16* entry_ptr, const u16* path);
extern "C" s32 func_003e0e28(void* iter);
extern "C" s32 func_003e0df8(void* iter, void* name_slice_out);

// DECOMP_FUNC(0x003fc5e4, 960)
extern "C" s32 func_003fc5e4(void* self, u32* out_dir, u32* out_info, u32* out_name,
                             u32 resolve_leaf, const u16* path) {
    alignas(4) u8 iter[0x10];
    func_0035a408(iter);
    s32 rc = func_0035a2e4(iter, path);
    if (rc < 0) {
        return rc;
    }

    u32 cur_state[3] = {0u, 0u, 0u};
    u32 cur_info[3] = {0u, 0u, 0u};
    u32 next_id = 0u;
    u32 cur_id = 0u;

    rc = func_0035a350(iter, &cur_state[1]);
    if (rc >= 0) {
        rc = func_00239dec(self, &next_id, cur_info, cur_state);
        if (rc >= 0) {
            cur_id = next_id;
            while (*reinterpret_cast<const s8*>(iter + 0xCu) == 0) {
                const u32 saved0 = cur_state[0];
                const u32 saved1 = cur_state[1];
                const u32 saved2 = cur_state[2];
                rc = func_0035a350(iter, &cur_state[1]);
                if (rc < 0) {
                    break;
                }
                const u16* const comp = reinterpret_cast<const u16*>(cur_state[2]);
                if (cur_state[1] == 1u && comp[0] == u'.') {
                    cur_state[0] = saved0;
                    cur_state[1] = saved1;
                    cur_state[2] = saved2;
                    continue;
                }
                if (cur_state[1] == 2u && comp[0] == u'.' && comp[1] == u'.') {
                    if (cur_id == 0u) {
                        rc = static_cast<s32>(0xE0C04702u);
                        break;
                    }
                    const u32 tmp_pair[2] = {cur_state[1], cur_state[2]};
                    u32 p_id = 0u;
                    u32 p_meta = 0u;
                    rc = func_00239d2c(self, &p_id, &p_meta, 0u, 0u, cur_state[0]);
                    if (rc < 0) {
                        break;
                    }
                    cur_state[0] = p_id;
                    rc = func_0035a420(&cur_state[1], tmp_pair, path);
                    if (rc < 0) {
                        break;
                    }
                    rc = func_00239dec(self, &cur_id, cur_info, cur_state);
                    if (rc < 0) {
                        break;
                    }
                    rc = 0;
                    continue;
                }
                cur_state[0] = cur_id;
                rc = func_00239dec(self, &next_id, cur_info, cur_state);
                if (rc < 0) {
                    break;
                }
                cur_id = next_id;
            }
            if (rc >= 0) {
                out_dir[0] = cur_state[0];
                out_dir[1] = cur_state[1];
                out_dir[2] = cur_state[2];
                out_info[0] = cur_info[0];
                out_info[1] = cur_info[1];
                out_info[2] = cur_info[2];
                rc = 0;
            }
        }
    }

    if (rc < 0) {
        return rc;
    }

    if (resolve_leaf == 0u) {
        if (func_003e0e28(iter) != 0) {
            return static_cast<s32>(0xE0C04702u);
        }
        out_name[0] = cur_id;
        rc = func_003e0df8(iter, out_name + 1);
        return (rc < 0) ? rc : 0;
    }

    u32 leaf_comp[2] = {0u, 0u};
    rc = func_003e0e7c(iter, leaf_comp);
    if (rc < 0) {
        return rc;
    }

    const u16* const leaf_str = reinterpret_cast<const u16*>(leaf_comp[1]);
    u32 dummy_out = 0u;
    if (leaf_comp[0] == 1u && leaf_str[0] == u'.') {
        out_name[0] = out_dir[0];
        out_name[1] = out_dir[1];
        out_name[2] = out_dir[2];
        if (out_name[0] == 0u) {
            return 0;
        }
        rc = func_00225678(self, &dummy_out, out_dir, out_info, out_name[0], out_name[1],
                           reinterpret_cast<const u16*>(out_name[2]), path);
        return (rc < 0) ? rc : 0;
    }

    if (leaf_comp[0] == 2u && leaf_str[0] == u'.' && leaf_str[1] == u'.') {
        if (cur_id == 0u) {
            return static_cast<s32>(0xE0C04702u);
        }
        rc = func_00225678(self, &dummy_out, out_name, &cur_id, out_dir[0], out_dir[1],
                           reinterpret_cast<const u16*>(out_dir[2]), path);
        if (rc < 0) {
            return rc;
        }
        if (out_name[0] == 0u) {
            return 0;
        }
        rc = func_00225678(self, &dummy_out, out_dir, out_info, out_name[0], out_name[1],
                           reinterpret_cast<const u16*>(out_name[2]), path);
        return (rc < 0) ? rc : 0;
    }

    out_name[0] = (leaf_comp[0] != 0u) ? cur_id : 0u;
    out_name[1] = leaf_comp[0];
    out_name[2] = leaf_comp[1];
    return 0;
}

extern "C" void engine_func_002c3b48(void* buf, u32 size);
extern "C" const u8* camp_func_002b9364(u16 idx);
extern "C" void engine_func_0033fa54();
extern "C" void func_002c4b1c();
extern "C" void camp_func_003bc17c();
extern "C" void engine_func_003c2818();
extern "C" u32 camp_func_002cf308();

// DECOMP_FUNC(0x001a1000, 984)
extern "C" u32 engine_func_001a1000() {
    u8* const* const g_base = reinterpret_cast<u8* const*>(0x0043E2A8u);
    u8* const s1 = g_base[1];
    u8* const s3 = g_base[3];

    engine_func_002c4b30(s1 + 0x88u, 0x00024D28u);
    *reinterpret_cast<u32*>(s3 + 0x0u) = 0u;
    *reinterpret_cast<u32*>(s3 + 0x4u) = 0u;
    *reinterpret_cast<u32*>(s3 + 0x8u) = 0u;

    for (u32 i = 0u; i < 0x18u; ++i) {
        s1[0x917Cu + i] = 0xFFu;
        s1[0x166u + i * 0x604u] = static_cast<u8>(i);
    }
    s1[0x9194u] = 0xFFu;
    s1[0x9195u] = 0xFFu;
    s1[0x9196u] = 0xFFu;
    *reinterpret_cast<u32*>(s1 + 0x986Cu) = 0u;
    *reinterpret_cast<u32*>(s1 + 0x9870u) = 0u;
    engine_func_002c3b48(s1 + 0x981Eu, 0x4Cu);

    u16* const s3_16 = reinterpret_cast<u16*>(g_base[3]);
    s3_16[4] = 0u;
    s3_16[5] = 0u;

    u8* dst_b = g_base[1] + 0xC22Cu;
    for (s32 i = 0; i < 0x500; ++i, dst_b += 0x34) {
        const u8* const item = camp_func_002b9364(static_cast<u16>(i + 1));
        if (item == nullptr) {
            continue;
        }
        const u16 flags = *reinterpret_cast<const u16*>(item + 6);
        if ((flags & 1u) != 0u) {
            u16* const s3_cur = reinterpret_cast<u16*>(g_base[3]);
            const u16 id = *reinterpret_cast<const u16*>(item);
            if (s3_cur[4] == 0u) {
                s3_cur[4] = id;
            }
            s3_cur[5] = id;
        }
        u16* const dst = reinterpret_cast<u16*>(dst_b);
        const u16* const item16 = reinterpret_cast<const u16*>(item);
        dst[0] = item[3];
        for (s32 k = 0; k < 5; ++k) {
            dst[1 + k] = item16[0x0Du + k];
            dst[6 + k] = item16[0x0Du + k];
        }
        dst[12] = item16[0x0Au];
        dst[13] = item16[0x0Bu];
        for (s32 k = 0; k < 8; ++k) {
            dst[14 + k] = item16[0x1Eu + k];
        }
        dst[22] = 0u;
        dst[23] &= 0xFF00u;
        dst_b[0x16] &= static_cast<u8>(~0x3Eu);
    }

    u8* const r4 = g_base[1] + 0xA8C0u;
    for (u32 off = 0u; off < 4u; ++off) {
        r4[off] = 0u;
    }
    for (u32 off = 4u; off <= 0x14u; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    *reinterpret_cast<u32*>(r4 + 0x18u) = 0u;
    *reinterpret_cast<u16*>(r4 + 0x20u) = 0u;
    *reinterpret_cast<u16*>(r4 + 0x22u) = 0u;
    r4[0x1Cu] = 0u;
    *reinterpret_cast<u16*>(r4 + 0x1Eu) = 0xFFFFu;
    r4[0x1Du] = 0u;
    for (u32 off = 0x744u; off <= 0x78Cu; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    for (u32 off = 0xBD8u; off <= 0xC14u; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    engine_func_002c4b30(r4 + 0xC18u, 0x80u);
    for (u32 off = 0xD18u; off <= 0xD54u; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    for (u32 off = 0xD5Cu; off <= 0xD78u; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    for (u32 off = 0xD9Cu; off <= 0xDACu; off += 4u) {
        *reinterpret_cast<u32*>(r4 + off) = 0u;
    }
    r4[0x3Au] = 1u;
    r4[0x3Bu] = 1u;
    r4[0x792u] = 0u;
    engine_func_002c4b30(r4 + 0xE60u, 0xC0u);
    for (u32 off = 0xDE0u; off <= 0xDE3u; ++off) {
        r4[off] = 0u;
    }
    *reinterpret_cast<u32*>(r4 + 0xE54u) = 0xFFFFFFFFu;
    r4[0xD5Au] = 0xCu;
    *reinterpret_cast<u32*>(r4 + 0xD98u) = 0xE10u;
    *reinterpret_cast<u32*>(r4 + 0xD94u) = 0u;
    r4[0xD5Bu] = 0u;
    *reinterpret_cast<u32*>(r4 + 0xDC0u) = 0u;
    *reinterpret_cast<u32*>(r4 + 0xDC4u) = 0u;
    r4[0xDC8u] = 0u;

    engine_func_0033fa54();
    func_002c4b1c();
    camp_func_003bc17c();
    engine_func_003c2818();
    engine_func_002c3b48(g_base[1] + 0x1EC18u, 0x80u);
    return camp_func_002cf308();
}

extern "C" void engine_func_00234278(u32* state_buf);
extern "C" s32 camp_func_0027ec84(const u32* state_buf);
extern "C" s32 engine_func_002a17c0(const u32* state_buf);
extern "C" void battle_func_00233f0c(u8* self);
extern "C" void engine_func_00234004(u8* self, u32 a1, u32 a2);
extern "C" void camp_func_00233ac0(u8* self, s32 state, u32 flag);
extern "C" s32 ui_func_0026b7cc();
extern "C" void shop_func_002339e8(u8* sub);
extern "C" void shop_func_002339ac(u8* sub);
extern "C" void engine_func_00233f4c(u8* self, u32 a1);
extern "C" void* engine_func_00234160(u8* sub, u32 a1);
extern "C" void func_002342b8(u8* self, const u32* state_buf);
extern "C" void unite_func_002338c4(u8* sub, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern "C" void camp_func_00152434(u8* dst, const u8* src);
extern "C" const u8* camp_func_002bf6d0(u32 a0, u32 a1);
extern "C" void camp_func_002348e0(u8* sub, s32 a1, s32 a2, s32 a3, s32 a4);
extern "C" void camp_func_002348a0(u8* sub, s32 a1, s32 a2, s32 a3, s32 a4);
extern "C" void camp_func_00234840(u8* sub, s32 a1, s32 a2, s32 a3, s32 a4);
extern "C" u32 unite_func_002338ac(u8* sub);
extern "C" void unite_func_00233804(u8* sub, u32 a1, u32 a2, u32 a3);

// DECOMP_FUNC(0x0038edf0, 984)
extern "C" void engine_func_0038edf0(u8* self) {
    u32 state_buf[5];
    engine_func_00234278(state_buf);
    const u8* const g = *reinterpret_cast<const u8* const*>(0x00432FC8u);
    const s32 st = *reinterpret_cast<const s32*>(self + 8);

    auto release_obj = [self]() {
        void* const obj = *reinterpret_cast<void* const*>(self + 0x208u);
        if (obj != nullptr) {
            void* const* const vt = *reinterpret_cast<void* const* const*>(obj);
            reinterpret_cast<void (*)(void*)>(vt[1])(obj);
            *reinterpret_cast<void**>(self + 0x208u) = nullptr;
        }
    };

    auto read_obj_state = [](void* obj, u32* out_buf) {
        u32 tmp[5];
        void* const* const vt = *reinterpret_cast<void* const* const*>(obj);
        reinterpret_cast<void (*)(u32*, void*)>(vt[3])(tmp, obj);
        for (s32 i = 0; i < 5; ++i) {
            out_buf[i] = tmp[i];
        }
    };

    switch (st) {
        case 0: {
            reinterpret_cast<void (*)(u8*, s32, u32)>(camp_func_00233ac0)(self, -1, 0u);
            *reinterpret_cast<s32*>(self + 8) = 1;
            return;
        }
        case 1: {
            if (ui_func_0026b7cc() == 0) {
                return;
            }
            shop_func_002339e8(self + 0x2E8u);
            shop_func_002339ac(self + 0x2B4u);
            engine_func_00233f4c(self, 0u);
            void* const obj = engine_func_00234160(self + 0x20Cu, 0u);
            *reinterpret_cast<s32*>(self + 8) = 2;
            *reinterpret_cast<void**>(self + 0x208u) = obj;
            return;
        }
        case 2: {
            if ((*reinterpret_cast<const u32*>(self) & 0x200u) == 0u) {
                return;
            }
            read_obj_state(*reinterpret_cast<void* const*>(self + 0x208u), state_buf);
            if (camp_func_0027ec84(state_buf) != 0) {
                *reinterpret_cast<s32*>(self + 8) = 3;
                return;
            }
            if (engine_func_002a17c0(state_buf) == 0) {
                return;
            }
            battle_func_00233f0c(self);
            const u8 tag = *reinterpret_cast<const u8*>(state_buf);
            if (tag == 0x66u) {
                u32 arg_buf[5];
                for (s32 i = 0; i < 5; ++i) {
                    arg_buf[i] = state_buf[i];
                }
                func_002342b8(self, arg_buf);
                return;
            }
            if (tag == 0x67u) {
                *reinterpret_cast<s32*>(self + 4) = 3;
                *reinterpret_cast<s32*>(self + 8) = 0;
                release_obj();
                return;
            }
            *reinterpret_cast<s32*>(self + 8) = 0x270F;
            u32* const dst = reinterpret_cast<u32*>(self + 0x210u);
            for (s32 i = 0; i < 5; ++i) {
                dst[i] = state_buf[i];
            }
            return;
        }
        case 3: {
            void* const obj = *reinterpret_cast<void* const*>(self + 0x208u);
            if (obj != nullptr) {
                void* const* const vt = *reinterpret_cast<void* const* const*>(obj);
                reinterpret_cast<void (*)(void*)>(vt[1])(obj);
            }
            void* const obj2 = engine_func_00234160(self + 0x20Cu, 1u);
            *reinterpret_cast<s32*>(self + 8) = 4;
            *reinterpret_cast<void**>(self + 0x208u) = obj2;
            engine_func_00233f4c(self, 1u);
            return;
        }
        case 4: {
            read_obj_state(*reinterpret_cast<void* const*>(self + 0x208u), state_buf);
            if (camp_func_0027ec84(state_buf) == 0) {
                if (engine_func_002a17c0(state_buf) == 0) {
                    return;
                }
                battle_func_00233f0c(self);
                *reinterpret_cast<s32*>(self + 8) = 0x270F;
                u32* const dst = reinterpret_cast<u32*>(self + 0x210u);
                for (s32 i = 0; i < 5; ++i) {
                    dst[i] = state_buf[i];
                }
                return;
            }
            battle_func_00233f0c(self);
            const u32 g_val = *reinterpret_cast<const u32*>(g + 0x67Cu);
            if (g_val == 0u) {
                *reinterpret_cast<s32*>(self + 4) = 0xB;
                *reinterpret_cast<s32*>(self + 8) = 0;
                release_obj();
                return;
            }
            unite_func_002338c4(self + 0x240u, 3u, g_val, 0u, 1u, 1u);
            self[0x24Du] = 1u;
            u8* const r5 = self + 0x2E8u;
            camp_func_00152434(r5, self + 0x240u);
            {
                const u8* const d = camp_func_002bf6d0(0x3Au, 0x4Fu);
                const s16* const arr = *reinterpret_cast<const s16* const*>(d + 0xCu);
                camp_func_002348e0(r5, *reinterpret_cast<const s16*>(d + 8),
                                   *reinterpret_cast<const s16*>(d + 0xAu), arr[0], arr[1]);
            }
            {
                const u8* const d = camp_func_002bf6d0(0x3Au, 0x50u);
                const s16* const arr = *reinterpret_cast<const s16* const*>(d + 0xCu);
                camp_func_002348a0(r5, *reinterpret_cast<const s16*>(d + 8),
                                   *reinterpret_cast<const s16*>(d + 0xAu), arr[0], arr[1]);
            }
            {
                const u8* const d = camp_func_002bf6d0(0x3Au, 0x4Eu);
                const s16* const arr = *reinterpret_cast<const s16* const*>(d + 0xCu);
                camp_func_00234840(r5, *reinterpret_cast<const s16*>(d + 8),
                                   *reinterpret_cast<const s16*>(d + 0xAu), arr[0], arr[1]);
            }
            self[0x34Cu] = 1u;
            *reinterpret_cast<u16*>(self + 0x2ECu) |= 0x1000u;
            const u32 val = unite_func_002338ac(self + 0x240u);
            unite_func_00233804(self + 0x2B4u, 0x3Au, 0x88u, val);
            self[0x2C4u] = 1u;
            self[0x2E6u] = 0u;
            reinterpret_cast<void (*)(u8*, s32, u32)>(camp_func_00233ac0)(self, 2, 1u);
            *reinterpret_cast<s32*>(self + 4) = 6;
            *reinterpret_cast<s32*>(self + 8) = 0;
            release_obj();
            return;
        }
        case 0x270F: {
            engine_func_00234004(self, 5u, 3u);
            return;
        }
        default:
            return;
    }
}

extern "C" const u8* engine_func_0022b3cc(u8* list_base, s32 idx);
extern "C" u32 script_vm_func_00291018(u8* d88, const char* name);
extern "C" void script_vm_func_002971e4(u8* d90, u32 h);
extern "C" s32 script_vm_func_0019dfbc(u8* d90);
extern "C" s32 script_vm_func_002c0ba8(u32 id);
extern "C" void engine_func_0022ba6c(u8* list_base, u32 val);
extern "C" void script_vm_func_002bd9ec(u8* dst, const u16* vals);
extern "C" void shop_func_00297128();
extern "C" void engine_func_0022b430(u8* self, s32 s3c, u32 mode);
extern "C" void engine_func_0022b158(void* obj, u32 a1, u32 a2);

namespace {

__attribute__((always_inline)) inline bool check_entry_ready_3b9e20(u8* self, const u8* entry) {
    if (entry[0x2Cu] == 0x30u) {
        return true;
    }
    u8* const d90 = *reinterpret_cast<u8* const*>(self + 0xD90u);
    u8* const d88 = *reinterpret_cast<u8* const*>(self + 0xD88u);
    volatile u32* const flag_ptr = reinterpret_cast<volatile u32*>(0x0044CFB8u);
    *flag_ptr = 0u;
    char buf[0x28];
    reinterpret_cast<void (*)(char*, const char*, const char*)>(ui_func_002be7fc)(
        buf, "%s", reinterpret_cast<const char*>(entry + 0x2Cu));
    const u32 h = script_vm_func_00291018(d88, buf);
    script_vm_func_002971e4(d90, h);
    while (script_vm_func_0019dfbc(d90) != 2) {
    }
    if (*flag_ptr != 0u) {
        return true;
    }
    const u16 s3c = *reinterpret_cast<const u16*>(entry + 0x3Cu);
    if (s3c != 0u && script_vm_func_002c0ba8(s3c) == 0) {
        return true;
    }
    const u16 s3e = *reinterpret_cast<const u16*>(entry + 0x3Eu);
    if (s3e != 0u && script_vm_func_002c0ba8(s3e) == 0) {
        return true;
    }
    return false;
}

}  // namespace

// DECOMP_FUNC(0x003b9e20, 984)
extern "C" void script_vm_func_003b9e20(u8* self) {
    const s32 count = *reinterpret_cast<const s32*>(self + 0x5C8u);
    u32 r8 = 1u;

    for (s32 i = 0; i < count; ++i) {
        const u8* const entry = engine_func_0022b3cc(self + 0x9Cu, i);
        const u16 kind = *reinterpret_cast<const u16*>(entry + 0x54u);
        if (kind == 3u) {
            if (!check_entry_ready_3b9e20(self, entry)) {
                break;
            }
        } else if (kind == 4u) {
            if (!check_entry_ready_3b9e20(self, entry)) {
                r8 = 0u;
                break;
            }
        }
    }

    for (s32 i = 0; i < count; ++i) {
        const u8* const entry = engine_func_0022b3cc(self + 0x9Cu, i);
        const u16 kind = *reinterpret_cast<const u16*>(entry + 0x54u);
        if (kind == 2u) {
            if (!check_entry_ready_3b9e20(self, entry)) {
                break;
            }
        }
    }

    const u32 mode = *reinterpret_cast<const u32*>(self + 0xD64u);
    switch (mode) {
        case 0u: {
            if (r8 == 0u || script_vm_func_002c0ba8(0x15u) == 0) {
                return;
            }
            engine_func_0022ba6c(self + 0x9Cu, 0xFFu);
            u16 tmp[3] = {4u, 0u, 0u};
            script_vm_func_002bd9ec(self + 0x42u, tmp);
            const u32 f = *reinterpret_cast<const u32*>(self + 0x20u) | 0x10u;
            if ((f & 0x40u) == 0u) {
                *reinterpret_cast<u32*>(self + 0x20u) = f;
                return;
            }
            *reinterpret_cast<u32*>(self + 0x20u) = f & ~0x40u;
            shop_func_00297128();
            return;
        }
        case 5u:
            if (r8 == 0u) {
                return;
            }
            // fallthrough
        case 1u:
        case 2u:
            engine_func_0022ba6c(self + 0x9Cu, 0xFFu);
            *reinterpret_cast<u32*>(self + 0x20u) |= 0x40000000u;
            self[0x6CEu] = 1u;
            return;
        case 6u:
        case 7u: {
            const u32 f = *reinterpret_cast<const u32*>(self + 0x20u);
            const s16 s3c = *reinterpret_cast<const s16*>(self + 0x3Cu);
            engine_func_0022b430(self, s3c, ((f & 0x10000000u) != 0u) ? 4u : 3u);
            *reinterpret_cast<u32*>(self + 0x2Cu) = 0u;
            *reinterpret_cast<u32*>(self + 0x28u) = 4u;
            engine_func_0022b158(*reinterpret_cast<void* const*>(self + 0xE5Cu), 0u, 0xFFFFFFFFu);
            return;
        }
        default:
            return;
    }
}

extern "C" void ui_func_002bf9f0(u8* slot);
extern "C" void camp_func_002b9220(u8* slot, u32 a1);
extern "C" void func_00220888();
extern "C" void func_002ae2b4(u8* dst);
extern "C" void script_vm_func_002b8b78(u32 val);
extern "C" void camp_func_002b8794(u32 idx, u32 a1, u16 a2, u32 a3);

namespace {

__attribute__((always_inline)) inline s32 scan_slots_1c0b38(u8* r4) {
    s32 r8 = 0;
    for (s32 i = 0; i < 6; ++i) {
        if (r4[0x494u + i * 4] != 0u) {
            if (*reinterpret_cast<const s32*>(r4 + 0xCu) > i) {
                ui_func_002bf9f0(r4 + 0x34u + i * 0x8Cu);
            }
            r8 = i;
        }
    }
    return r8;
}

}  // namespace

// DECOMP_FUNC(0x001c0b38, 988)
extern "C" u32 ui_func_001c0b38() {
    u8* const sb = reinterpret_cast<u8*>(0x0043DA28u);
    u8* const r4 = *reinterpret_cast<u8* const*>(sb + 4);
    const s32 state = *reinterpret_cast<const s32*>(r4 + 0x10u);

    if (state == 1) {
        for (s32 i = 0; i < 2; ++i) {
            u8* const slot = r4 + 0x37Cu + i * 0x8Cu;
            if (r4[0x4C8u] == 1u) {
                if (r4[0x4C6u] != 0u) {
                    camp_func_002b9220(slot, 0u);
                }
            } else {
                ui_func_002bf9f0(slot);
            }
        }
        const s32 r8 = scan_slots_1c0b38(r4);
        if (*reinterpret_cast<const s32*>(r4 + 0xCu) > r8 &&
            *reinterpret_cast<const s8*>(r4 + 0x34u + r8 * 0x8Cu + 0x8Au) != 0) {
            u8* const cur = *reinterpret_cast<u8* const*>(sb + 4);
            *reinterpret_cast<s32*>(cur + 0x10u) = 2;
            *reinterpret_cast<s32*>(cur + 0xCu) = 0;
        }
    } else if (state == 2) {
        func_00220888();
    } else if (state == 3) {
        for (s32 i = 0; i < 2; ++i) {
            ui_func_002bf9f0(r4 + 0x37Cu + i * 0x8Cu);
        }
        const s32 r8 = scan_slots_1c0b38(r4);
        if (*reinterpret_cast<const s32*>(r4 + 0xCu) > r8 &&
            *reinterpret_cast<const s8*>(r4 + 0x34u + r8 * 0x8Cu + 0x8Au) != 0) {
            *reinterpret_cast<u32*>(r4 + 0x4B8u) = 0u;
            *reinterpret_cast<u16*>(r4 + 0x4BCu) = 0u;
            func_002ae2b4(r4 + 0x4BEu);
            u8* const cur = *reinterpret_cast<u8* const*>(sb + 4);
            *reinterpret_cast<s32*>(cur + 0x10u) = 0;
            *reinterpret_cast<s32*>(cur + 0xCu) = 0;
        }
    }

    const s32 v10 = *reinterpret_cast<const s32*>(sb + 0x10u);
    if (v10 >= 0) {
        script_vm_func_002b8b78(static_cast<u32>(v10) & 0xFFu);
    }
    if (*reinterpret_cast<const s32*>(sb + 0x10u) < 0) {
        const s32* const arr6 = reinterpret_cast<const s32*>(0x0043DA50u);
        const u32* const arr7 = reinterpret_cast<const u32*>(0x0043DA68u);
        for (s32 i = 0; i < 6; ++i) {
            if (arr6[i] >= 0) {
                camp_func_002b8794(static_cast<u32>(i) & 0xFFu, static_cast<u32>(arr6[i]) & 0xFFu,
                                   static_cast<u16>(arr7[i]), 1u);
            }
        }
    }
    *reinterpret_cast<s32*>(r4 + 0xCu) += 1;
    return 0u;
}

extern "C" u32 __h18_lift_001c0d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c0d9c");
extern "C" u32 __h18_lift_001c0d9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dad0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_001ed720(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c0dec; }
    r1 = _cfg_rd8((r4 + 0x124u));
    r0 = (r4) + (0x100u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0dec; }
    r0 = _cfg_rd8s((r0 + 0x27u));
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r3 = 0x0u;
    r2 = (r4) + (0x14u);
    r0 = __h18_call_002cc20c(r0, r1, r2, r3);
L_001c0dec:;
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_lift_001c0dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c0dfc");
extern "C" u32 __h18_lift_001c0dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dad0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x10cu));
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0ea4; }
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001c0e38; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c0e90; }
    goto L_001c0ea4;
L_001c0e38:;
    r0 = _cfg_rd32((r4 + 0x110u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c0ea4; }
    r1 = _cfg_rd32((r4 + 0x10cu));
    _cfg_wr32((r4 + 0x10cu), r0);
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x108u), r1);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    _cfg_wr32((r4 + 0x110u), r2);
    if (!Z) { goto L_001c0ea4; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    goto L_001c0ea4;
L_001c0e90:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x125u), r0);
L_001c0ea4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_lift_001c0eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c0eb0");
extern "C" u32 __h18_lift_001c0eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43db10u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    s[0] = 0x3f800000u;
    sp = (sp) - (0xcu);
    r2 = _cfg_rd32(r0);
    r0 = (r2) + (0x100u);
    _cfg_wr32((r2 + 0xa0u), s[0]);
    r1 = _cfg_rd8((r2 + 0x165u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001c0f04; }
    r0 = _cfg_rd8s((r0 + 0x5du));
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _a = (r2 + 0xcu); u32 _wb = (r2 + 0xcu); r1 = _cfg_rd32(_a); r2 = _wb; }
    r3 = 0x0u;
    r0 = _cfg_rd32((r2 + 0x12cu));
    r2 = (r2) + (0x94u);
    r0 = __h18_call_002cc20c(r0, r1, r2, r3);
    r0 = 0x0u;
L_001c0f04:;
    sp = (sp) + (0xcu);
    sp += 4u;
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

extern "C" s32 func_00231b54();
extern "C" void camp_func_002315c8(u32 a0, u32 a1, u32* out_a, u32* out_b, u32* out_c, u32* out_d);
extern "C" s32 func_002315b4(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" u32 func_0039ae80(u8* self, s32 dir);
extern "C" const float* func_00231f58(u8* vec_ptr);
extern "C" void func_00231b38(u8* vec_ptr, const float* vals);

namespace {

__attribute__((always_inline)) inline void scale_vec_39b864(u8* vec_ptr, float factor) {
    const float* const v = func_00231f58(vec_ptr);
    const float scaled[2] = {v[0] * factor, v[1] * factor};
    func_00231b38(vec_ptr, scaled);
}

}  // namespace

// DECOMP_FUNC(0x0039b864, 996)
extern "C" u32 engine_func_0039b864(u8* self) {
    u8* const r9 = engine_func_002c2b1c();
    const u8* const g_sb = reinterpret_cast<const u8*>(0x0049F91Cu);

    if ((*reinterpret_cast<const u32*>(self + 0x10u) & 0x02000000u) != 0u) {
        if (func_00231b54() == 0 || g_sb[0x18u] != 0u) {
            *reinterpret_cast<u32*>(self + 0x10u) &= ~0x02000000u;
        }
    }

    u8* const vec_ptr = self + 0x162u;
    u8* const r6_ptr = self + 0x5A8Cu;
    u8* const r7_ptr = self + 0x5A8Du;
    u8* const r8_ptr = self + 0x12000u;

    for (s32 i = 0; i < 5; ++i) {
        u32 out_a = 0u, out_b = 0u, out_c = 0u, out_d = 0u;
        camp_func_002315c8(0x1Cu, 0xFB5u + static_cast<u32>(i), &out_a, &out_b, &out_c, &out_d);
        if (func_002315b4(out_a, out_b, out_c, out_d) == 0 || g_sb[0x18u] != 0u) {
            continue;
        }

        switch (i) {
            case 0: {
                const s32 count = *reinterpret_cast<const s32*>(r8_ptr + 0x264u);
                for (s32 j = 0; j < count; ++j) {
                    const u8* const slot = self + 0x12100u + j * 4;
                    if (*reinterpret_cast<const u16*>(slot + 0xE4u) != 0u &&
                        *reinterpret_cast<const s16*>(slot + 0xE6u) ==
                            *reinterpret_cast<const s8*>(self + 0x60u)) {
                        if (j - 1 < 0 || *reinterpret_cast<const u16*>(slot + 0xE2u) == 0u) {
                            return 1u;
                        }
                        *reinterpret_cast<u32*>(self + 0x10u) |= 0x02000000u;
                        const u32 res = func_0039ae80(self, 1);
                        if (res != 0u) {
                            self[0x60u] = static_cast<u8>(res);
                        }
                        self[0x56u + i] = 5u;
                        *r6_ptr = 1u;
                        *r7_ptr = 1u;
                        return 1u;
                    }
                }
                return 1u;
            }
            case 1: {
                if (r9[0xD5Au] != 6u) {
                    continue;
                }
                *reinterpret_cast<u32*>(self + 0x10u) =
                    (*reinterpret_cast<const u32*>(self + 0x10u) & ~0x30000u) | 0x02000000u;
                *r6_ptr = 1u;
                *r7_ptr = 1u;
                scale_vec_39b864(vec_ptr, 2.0f);
                r9[0xD5Au] = 0xCu;
                self[0x57u] = 5u;
                self[0x59u] = 0u;
                return 1u;
            }
            case 3: {
                if (r9[0xD5Au] == 6u) {
                    continue;
                }
                *reinterpret_cast<u32*>(self + 0x10u) =
                    (*reinterpret_cast<const u32*>(self + 0x10u) & ~0x30000u) | 0x02000000u;
                *r6_ptr = 1u;
                *r7_ptr = 1u;
                scale_vec_39b864(vec_ptr, 0.5f);
                r9[0xD5Au] = 6u;
                self[0x59u] = 5u;
                self[0x57u] = 0u;
                return 1u;
            }
            case 2: {
                *reinterpret_cast<u32*>(self + 0x10u) |= 0x02000000u;
                if (func_002315b4(out_a, out_b, out_c, out_d) != 0) {
                    func_00231f58(vec_ptr);
                    const float zero[2] = {0.0f, 0.0f};
                    func_00231b38(vec_ptr, zero);
                    self[0x60u] = static_cast<u8>(*reinterpret_cast<const u32*>(r8_ptr + 0x1CCu));
                    self[0x58u] = 5u;
                    *r6_ptr = 1u;
                    *r7_ptr = 1u;
                }
                return 1u;
            }
            case 4: {
                const s32 count = *reinterpret_cast<const s32*>(r8_ptr + 0x264u);
                for (s32 j = 0; j < count; ++j) {
                    const u8* const slot = self + 0x12100u + j * 4;
                    if (*reinterpret_cast<const u16*>(slot + 0xE4u) != 0u &&
                        *reinterpret_cast<const s16*>(slot + 0xE6u) ==
                            *reinterpret_cast<const s8*>(self + 0x60u)) {
                        if (j + 1 >= count || *reinterpret_cast<const u16*>(slot + 0xEAu) == 0u) {
                            return 1u;
                        }
                        *reinterpret_cast<u32*>(self + 0x10u) |= 0x02000000u;
                        const u32 res = func_0039ae80(self, -1);
                        if (res != 0u) {
                            self[0x60u] = static_cast<u8>(res);
                        }
                        self[0x56u + i] = 5u;
                        *r6_ptr = 1u;
                        *r7_ptr = 1u;
                        return 1u;
                    }
                }
                return 1u;
            }
            default:
                return 1u;
        }
    }

    return 0u;
}

extern "C" void camp_func_002b7f08(void* base, u32 count, u32 elem_size, u32 cmp_fn);
extern "C" s32 script_vm_func_003d12cc(u8* r8, u8* r6, const u8** ptrs, u32 count, u32 flag);
extern "C" void func_0022ad74(const u32* r6_20, u16* out_arr);
extern "C" s32 battle_func_0029ac70(u16 id, u32 a1);
extern "C" s32 battle_func_0029abc0(u16 id);
extern "C" s32 ui_func_00227968(u8* r8, u8* r6, const void* sb, const u8** ptrs, u32 count, u32 a5,
                                u32 a4);
extern "C" s32 ui_func_0029ec6c(u16 id);
extern "C" void script_vm_func_00229b2c(u8* r8);

namespace {

__attribute__((always_inline)) inline bool try_pass_3d0910(u8* r8, u8* r6, const u8** ptrs,
                                                           u32 count, const u16* arr9, u32 a4,
                                                           u32 a5) {
    for (s32 i = 0; i < 9; ++i) {
        const u16 id = arr9[i];
        if (id == 0u) {
            continue;
        }
        const void* const sb = battle_func_002ae3f0(id);
        if (sb == nullptr) {
            continue;
        }
        const u32 flags = **reinterpret_cast<const u32* const*>(r6 + 0x20u);
        const s32 cost =
            ((flags & 2u) != 0u) ? battle_func_0029ac70(id, 1u) : battle_func_0029abc0(id);
        const s16 limit =
            *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(r6 + 0x28u) + 0xECu);
        if (cost > static_cast<s32>(limit)) {
            continue;
        }
        if (ui_func_00227968(r8, r6, sb, ptrs, count, a5, a4) != 0) {
            return true;
        }
    }
    return false;
}

}  // namespace

// DECOMP_FUNC(0x003d0910, 996)
extern "C" void camp_func_003d0910(u8* r8, u8* r6) {
    const u8* ptrs[0x6D];
    u32 count = 0u;
    const u8* const arr_base =
        *reinterpret_cast<const u8* const*>(*reinterpret_cast<const u8* const*>(r8) + 0x1FC0u);
    for (u32 i = 0u; i < 0x6Du; ++i) {
        const u8* const elem = arr_base + i * 0x288u;
        if ((*reinterpret_cast<const u32*>(elem) & 0x400u) != 0u) {
            ptrs[count++] = elem;
        }
    }

    camp_func_002b7f08(ptrs, count, 4u, 0x001B1900u);
    if (script_vm_func_003d12cc(r8, r6, ptrs, count, 1u) != 0) {
        return;
    }

    u16 arr9[10] = {};
    func_0022ad74(*reinterpret_cast<const u32* const*>(r6 + 0x20u), arr9);
    const u32 cmp_fn = ((**reinterpret_cast<const u32* const*>(r6 + 0x20u) & 2u) != 0u)
                           ? 0x002196A4u
                           : 0x001E1708u;
    camp_func_002b7f08(arr9, 9u, 2u, cmp_fn);

    if (try_pass_3d0910(r8, r6, ptrs, count, arr9, 0u, 1u)) {
        return;
    }
    if (script_vm_func_003d12cc(r8, r6, ptrs, count, 0u) != 0) {
        return;
    }
    if (try_pass_3d0910(r8, r6, ptrs, count, arr9, 1u, 0u)) {
        return;
    }
    if (try_pass_3d0910(r8, r6, ptrs, count, arr9, 2u, 0u)) {
        return;
    }

    for (u32 i = 0u; i < count; ++i) {
        const u8* const elem = ptrs[i];
        if ((*reinterpret_cast<const u32*>(elem) & 0x400u) != 0u &&
            ui_func_0029ec6c(*reinterpret_cast<const u16*>(elem + 0xCEu)) != 0) {
            u8* const r28 = *reinterpret_cast<u8* const*>(r6 + 0x28u);
            *reinterpret_cast<u16*>(r28 + 0x14Cu) = 6u;
            *reinterpret_cast<u16*>(r28 + 0x14Eu) = 0u;
            return;
        }
    }

    u8* const r28 = *reinterpret_cast<u8* const*>(r6 + 0x28u);
    *reinterpret_cast<u16*>(r28 + 0x14Cu) = 1u;
    const u32 flags = **reinterpret_cast<const u32* const*>(r6 + 0x20u);
    *reinterpret_cast<u16*>(r28 + 0x14Eu) = ((flags & 6u) != 0u) ? 1u : 0u;
    script_vm_func_00229b2c(r8);
}

extern "C" void battle_func_001123b8(u32 a0, u32 a1);
extern "C" void battle_func_002c2a5c(void* dst, u32 mode, u32 a2, u32 a3);
extern "C" void battle_func_002c2a2c(u32 a0);
extern "C" void battle_func_002c28f4(u32 count, void* dst);
extern "C" void battle_func_002c27ec(u32 handle);
extern "C" void battle_func_002c2700(u32 fp, u32 w, u32 h, u32 flag);
extern "C" void battle_func_002c26a8(u32 kind, u32* out_val);
extern "C" void battle_func_002c2684(u32 a0, u32 a1);
extern "C" void engine_func_0010e9ec(u32 a0, u32 a1, u32 a2);
extern "C" void battle_func_0010d180(void* dst);
extern "C" void battle_func_0010e5e0(u32 a0);
extern "C" void battle_func_002bf140(void* dst, u32 a1);
extern "C" void battle_func_0011311c(u32 a0, u32 a1);
extern "C" void battle_func_00113104(u64 a0, u32 a2);
extern "C" void battle_func_0010a4dc();

namespace {

__attribute__((always_inline)) inline void init_render_target_105460(u8* buf, u32 tex_id,
                                                                     u32 count, u32 w, u32 h,
                                                                     u32 fp) {
    *reinterpret_cast<u32*>(buf + 0u) = tex_id;
    *reinterpret_cast<u32*>(buf + 4u) = count;
    *reinterpret_cast<u32*>(buf + 0x18u) = w;
    *reinterpret_cast<u32*>(buf + 0x1Cu) = h;
    battle_func_002c2a2c(tex_id);
    battle_func_002c28f4(*reinterpret_cast<const u32*>(buf + 4u), buf + 8u);
    const u32 n = *reinterpret_cast<const u32*>(buf + 4u);
    for (u32 i = 0u; i < n; ++i) {
        u8* const slot = buf + i * 4u;
        battle_func_002c27ec(*reinterpret_cast<const u32*>(slot + 8u));
        battle_func_002c2700(fp, w, h, 0x10000u);
        u32 out_val = 0u;
        battle_func_002c26a8(0x600u, &out_val);
        *reinterpret_cast<u32*>(slot + 0x20u) = out_val;
    }
    battle_func_002c2684(0u, 0u);
}

}  // namespace

// DECOMP_FUNC(0x00105460, 1000)
extern "C" void battle_func_00105460(const u32* cfg) {
    u8* const g = reinterpret_cast<u8*>(0x004E39E0u);
    const u32* src = cfg;
    if (src == nullptr) {
        *reinterpret_cast<u32*>(g + 0x1F0u) = 0u;
        *reinterpret_cast<u32*>(g + 0x1ECu) = 0x500u;
        *reinterpret_cast<u32*>(g + 0x1D8u) = 0x800u;
        *reinterpret_cast<u32*>(g + 0x1D4u) = 0x100000u;
        *reinterpret_cast<u32*>(g + 0x1F4u) = 0u;
        src = reinterpret_cast<const u32*>(g + 0x1D4u);
    } else {
        u32* const dst = reinterpret_cast<u32*>(g + 0x1D4u);
        for (s32 i = 0; i < 10; ++i) {
            dst[i] = src[i];
        }
        *reinterpret_cast<u32*>(g + 0x1FCu) = src[10];
    }

    battle_func_001123b8(0x0010A940u, 0x002C4358u);
    battle_func_002c2a5c(g + 0x13Cu, 2u, src[0], src[1]);

    const u32 fp = *reinterpret_cast<const u32*>(g + 0x1FCu);
    const u32 count = (src[8] == 1u) ? 2u : 3u;
    init_render_target_105460(g, 0x400u, count, 0xF0u, 0x190u, fp);
    init_render_target_105460(reinterpret_cast<u8*>(0x004E3A38u), 0x401u, count, 0xF0u, 0x140u, fp);
    init_render_target_105460(reinterpret_cast<u8*>(0x004E3A0Cu), 0x410u, count, 0xF0u, 0x190u, fp);

    engine_func_0010e9ec(0u, src[6], src[7]);
    battle_func_002c2a5c(g + 0x154u, 2u, src[4], src[5]);
    battle_func_0010d180(g + 0x154u);

    u32 tmp = 0u;
    battle_func_002c2a5c(&tmp, 1u, src[2], src[3]);
    battle_func_0010e5e0(tmp);
    battle_func_002bf140(g + 0x13Cu, 0u);

    *reinterpret_cast<u32*>(g + 0x174u) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x178u) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x17Cu) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x180u) = 0u;
    *reinterpret_cast<u32*>(g + 0x184u) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x188u) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x18Cu) = 0x3E800000u;
    *reinterpret_cast<u32*>(g + 0x190u) = 0u;
    *reinterpret_cast<u32*>(g + 0x1A4u) = 0x3F800000u;
    *reinterpret_cast<u32*>(g + 0x1A8u) = 0x3F800000u;
    *reinterpret_cast<u32*>(g + 0x1B0u) = 0u;
    *reinterpret_cast<u32*>(g + 0x1B4u) = 0u;
    if (*reinterpret_cast<const u32*>(g + 0x1C8u) != 0u) {
        *reinterpret_cast<u32*>(g + 0x1CCu) = 0u;
    }
    *reinterpret_cast<u32*>(g + 0x1C4u) = 0x4682937Du;
    *reinterpret_cast<u32*>(g + 0x1C0u) = 0u;

    battle_func_0011311c(0x400u, 0x0010A688u);
    const u64 t64 =
        (static_cast<u64>(0x2A05F200u) * 0x44A2FA85u >> 32) + 0x44A2FA85u;
    battle_func_00113104(t64, 0x0010E7CCu);
    battle_func_0010a4dc();

    g[0x201u] = (*reinterpret_cast<const u32*>(g + 0x138u) != 0x500u) ? 1u : 0u;
    g[0x200u] = (*reinterpret_cast<const u32*>(g + 0xC0u) != 0x500u) ? 1u : 0u;
}

extern "C" void ui_func_002a4e50(void* dst, u32 elem_sz, u32 ptr, u32 byte_sz, u32 a4, u32 a5);
extern "C" void ui_func_002c3b00(void* dst);
extern "C" s32 nn_sdk_func_00145e7c(void* dst);
extern "C" void nn_sdk_func_002bbd10(s32 err, u32 caller_pc);

// DECOMP_FUNC(0x00145e9c, 1000)
extern "C" s32 ui_func_00145e9c(u8* self, void* stream, u32 vtx_count, u32 idx_count,
                                u32 base_off, u32 max_end, u32 read_flag) {
    typedef s32 (*StreamReadFn)(void* s, u32* bytes_read, u64 off, void* dst, u32 size);
    const StreamReadFn stream_read = (*reinterpret_cast<const StreamReadFn* const*>(stream))[0];

    u32 hdr[10];
    u32 bytes_read = 0u;
    s32 rc = stream_read(stream, &bytes_read, 0ULL, hdr, 0x28u);
    if (rc < 0) {
        return rc;
    }
    if (bytes_read != 0x28u) {
        return static_cast<s32>(0xC8A04554u);
    }

    const u32 vtx_bytes = vtx_count << 5;
    const u32 idx_bytes = idx_count * 24u;
    u32 total_size = 0u;
    if (read_flag == 0u) {
        total_size = vtx_bytes + idx_bytes;
    } else {
        u32 hdr2[10];
        u32 bytes_read2 = 0u;
        const s32 rc2 = stream_read(stream, &bytes_read2, 0ULL, hdr2, 0x28u);
        total_size = 0xFFFFFFFFu;
        if (rc2 >= 0 && bytes_read2 == 0x28u) {
            const s32 sum = static_cast<s32>(hdr2[2] + hdr2[4] + hdr2[6] + hdr2[8]);
            if (sum >= 0) {
                total_size = vtx_bytes + idx_bytes + static_cast<u32>(sum);
            }
        }
    }
    if (total_size > max_end) {
        return static_cast<s32>(0xD8604659u);
    }

    u32 cur_ptr = base_off;
    if (read_flag != 0u) {
        u32 offs[4] = {};
        s32 off = static_cast<s32>(bytes_read);
        for (s32 k = 0; k < 4; ++k) {
            const u32 sz = hdr[2 + k * 2];
            u32 nread = 0u;
            rc = stream_read(stream, &nread, static_cast<u64>(static_cast<s64>(off)),
                             reinterpret_cast<void*>(cur_ptr), sz);
            if (rc < 0) {
                return rc;
            }
            off += static_cast<s32>(nread);
            offs[k] = cur_ptr;
            cur_ptr += sz;
        }
        for (s32 k = 0; k < 4; ++k) {
            u32* const desc = reinterpret_cast<u32*>(self + 0x70u + k * 0x10u);
            desc[0] = offs[k];
            desc[1] = hdr[2 + k * 2];
            desc[2] = 0u;
            desc[3] = reinterpret_cast<u32>(self);
        }
    } else {
        for (s32 k = 0; k < 4; ++k) {
            u32* const desc = reinterpret_cast<u32*>(self + 0x70u + k * 0x10u);
            desc[0] = 0u;
            desc[1] = hdr[2 + k * 2];
            desc[2] = reinterpret_cast<u32>(self);
            desc[3] = hdr[1 + k * 2];
        }
    }

    *reinterpret_cast<u32*>(self + 0x20u) = 0u;
    *reinterpret_cast<u32*>(self + 0x24u) = 0u;
    *reinterpret_cast<u32*>(self + 0x28u) = hdr[2] >> 2;
    *reinterpret_cast<u32*>(self + 0x2Cu) = reinterpret_cast<u32>(self + 0x70u);
    *reinterpret_cast<u32*>(self + 0x30u) = 0u;
    *reinterpret_cast<u32*>(self + 0x34u) = 0u;
    *reinterpret_cast<u32*>(self + 0x38u) = hdr[4];
    *reinterpret_cast<u32*>(self + 0x3Cu) = reinterpret_cast<u32>(self + 0x80u);
    *reinterpret_cast<u32*>(self + 0x48u) = 0u;
    *reinterpret_cast<u32*>(self + 0x4Cu) = 0u;
    *reinterpret_cast<u32*>(self + 0x50u) = hdr[6] >> 2;
    *reinterpret_cast<u32*>(self + 0x54u) = reinterpret_cast<u32>(self + 0x90u);
    *reinterpret_cast<u32*>(self + 0x58u) = 0u;
    *reinterpret_cast<u32*>(self + 0x5Cu) = 0u;
    *reinterpret_cast<u32*>(self + 0x60u) = hdr[8];
    *reinterpret_cast<u32*>(self + 0x64u) = reinterpret_cast<u32>(self + 0xA0u);

    ui_func_002a4e50(self + 0xB8u, 0x20u, cur_ptr, vtx_bytes, 4u, 0u);
    ui_func_002c3b00(self + 0xE8u);
    ui_func_002a4e50(self + 0xF4u, 0x18u, cur_ptr + vtx_bytes, idx_bytes, 4u, 0u);
    ui_func_002c3b00(self + 0x124u);
    *reinterpret_cast<u32*>(self + 0xB0u) = hdr[9];

    const s32 e7c = nn_sdk_func_00145e7c(self + 4u);
    if (e7c < 0) {
        nn_sdk_func_002bbd10(e7c, 0u);
    }

    const s32 v4 = *reinterpret_cast<const s32*>(self + 4u);
    s32 slot = 0;
    if (v4 == 0) {
        slot = 2;
    } else if (v4 < 0) {
        slot = (v4 >= -8) ? 1 : 0;
    } else {
        slot = (v4 <= 8) ? 3 : 4;
    }
    *reinterpret_cast<void**>(self + 0xCu + slot * 4) = stream;
    *reinterpret_cast<void**>(self + 8u) = stream;
    return 0;
}

extern "C" const u8* battle_func_002b087c(u16 id);
extern "C" u8* engine_func_00294334(s32 id, u32 a1);
extern "C" void battle_func_00240744();
extern "C" void* ui_func_0027dc58(u8* self, u32 id);
extern "C" s32 ui_func_00295300(void* obj);
extern "C" void ui_func_0029423c(void* obj, u32 a1);
extern "C" s32 ui_func_00295284(void* obj);
extern "C" void engine_func_0023fce0(void* obj);
extern "C" void func_003c1b8c(u32 a0);
extern "C" void func_002406ac(u8* self, u8* r5_p, u32 a2, u32 a3);
extern "C" u32 script_vm_func_0027eb98(u32 a0);
extern "C" void battle_func_00245330(s32 x, u32 e_id, u8* r5_p, u32 a3, s32 y, u32 a5);
extern "C" void battle_func_00240660(s32 x, u32 e_id, u8* r5_p, u32 mode, u32 a4);

// DECOMP_FUNC(0x00337594, 1004)
extern "C" u32 battle_func_00337594(u8* self, u16 id) {
    s32* const fp = reinterpret_cast<s32*>(self + 0x4454u);
    if (*fp != -1) {
        return 1u;
    }

    const u8* const r8 = battle_func_002b087c(id);
    u8* const sl = self + 0x4450u;
    void** const r7 = reinterpret_cast<void**>(self + 0x4458u);
    u32* const r5 = reinterpret_cast<u32*>(self + 0x1FE8u);
    u32* const r4 = reinterpret_cast<u32*>(self + 0x1FE4u);
    const u8 state = *sl;

    if (state == 0u) {
        for (u32 i = 0u; i < 0x2Au; ++i) {
            *reinterpret_cast<u32*>(self + 0x1FE4u + i * 8u) = 0u;
            *reinterpret_cast<u32*>(self + 0x1FE8u + i * 8u) = 0xFFFFFFFFu;
        }
        *r7 = nullptr;
        const s32 target_id = *reinterpret_cast<const s16*>(r8 + 0x88u);
        bool found = false;
        for (u32 i = 0u; i < 0x2Au; ++i) {
            const u8* const entry = *reinterpret_cast<const u8* const*>(self + 0x2134u + i * 4u);
            if (entry != nullptr && *reinterpret_cast<const s32*>(entry + 4u) == target_id) {
                *r5 = static_cast<u32>(target_id);
                *r4 |= 3u;
                found = true;
                break;
            }
        }
        if (!found) {
            u8* const created = engine_func_00294334(target_id, 1u);
            for (u32 i = 0u; i < 0x2Au; ++i) {
                u8** const slot = reinterpret_cast<u8**>(self + 0x2134u + i * 4u);
                if (*slot == nullptr) {
                    *slot = created;
                    break;
                }
            }
            *r5 = static_cast<u32>(static_cast<s32>(*reinterpret_cast<const s16*>(r8 + 0x88u)));
        }
        u8* const g = *reinterpret_cast<u8* const*>(0x004342C8u);
        *reinterpret_cast<u32*>(g + 0x634u) |= 0x4000u;
        const u8* const d18 = *reinterpret_cast<const u8* const*>(0x00435D18u);
        if ((*reinterpret_cast<const u32*>(d18 + 0x3028u) & 0x400u) != 0u) {
            battle_func_00240744();
        }
        *sl = 1u;
        return 0u;
    }

    if (state != 1u) {
        return 0u;
    }

    void* const obj = ui_func_0027dc58(self, *r5);
    if ((*r4 & 1u) == 0u) {
        if (ui_func_00295300(obj) == 0) {
            return 0u;
        }
        *r4 |= 1u;
        ui_func_0029423c(obj, 7u);
    }
    if ((*r4 & 2u) == 0u) {
        if (ui_func_00295284(obj) == 0) {
            return 0u;
        }
        engine_func_0023fce0(obj);
        *r4 |= 2u;
        *r7 = obj;
    }

    u8* const arr1 = *reinterpret_cast<u8* const*>(self + 0x1FC0u);
    s32 idx1 = 0x35;
    while (idx1 >= 0 && (*reinterpret_cast<const u32*>(arr1 + idx1 * 0x288) & 1u) != 0u) {
        --idx1;
    }
    *reinterpret_cast<u32*>(arr1 + idx1 * 0x288) = 0x00200001u;
    *reinterpret_cast<u32*>(arr1 + idx1 * 0x288 + 4) = 0u;

    const u8* const arr2 = *reinterpret_cast<const u8* const*>(self + 0x1E98u);
    s32 idx2 = 0x35;
    while (idx2 > 3 && (*reinterpret_cast<const u32*>(arr2 + 0x50 + idx2 * 0x114) & 1u) != 0u) {
        --idx2;
    }

    u8* const r5_p = *reinterpret_cast<u8* const*>(*reinterpret_cast<const u8* const*>(0x00435D90u) +
                                                  0x1E98u) +
                     idx2 * 0x114;
    *reinterpret_cast<u32*>(r5_p + 0x50u) = 0x00020483u;
    *reinterpret_cast<u16*>(r5_p + 0x60u) = static_cast<u16>(idx1);
    *reinterpret_cast<u32*>(r5_p + 0xCu) = 0u;
    *reinterpret_cast<u32*>(r5_p + 0x10u) = 0u;
    *reinterpret_cast<u32*>(r5_p + 0x14u) = 0x41700000u;
    *reinterpret_cast<u16*>(r5_p + 0x5Au) = 0u;
    const u32 c_val = *reinterpret_cast<const u32*>(0x00439CF8u);
    *reinterpret_cast<u32*>(r5_p + 0x64u) = c_val;
    *reinterpret_cast<u32*>(r5_p + 0x68u) = c_val;
    *reinterpret_cast<u32*>(r5_p + 0x6Cu) = c_val;
    func_003c1b8c(1u);
    *reinterpret_cast<u32*>(r5_p + 0x40u) = 0u;
    *reinterpret_cast<u16*>(r5_p + 0x58u) |= 0x800u;

    *reinterpret_cast<s32*>(arr1 + idx1 * 0x288 + 0xD8) =
        static_cast<s32>(*reinterpret_cast<const s16*>(r8 + 0x88u));
    *reinterpret_cast<u16*>(arr1 + idx1 * 0x288 + 8) = *reinterpret_cast<const u16*>(r5_p + 0x62u);
    *fp = idx2;
    *sl = 0u;

    const u8* const g9a20 = reinterpret_cast<const u8*>(0x00439A20u);
    const s16 v4 = static_cast<s16>(*reinterpret_cast<const u32*>(g9a20 + 4u));
    const s16 v18 = static_cast<s16>(*reinterpret_cast<const u32*>(g9a20 + 0x18u));
    const s16 v8 = static_cast<s16>(*reinterpret_cast<const u32*>(g9a20 + 8u));
    func_002406ac(self, r5_p, 0u, 0u);
    const u32 e1 = script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu));
    battle_func_00245330(v18 + v4, e1, r5_p, 0xFFu, v8, 0u);
    const u32 mode = ((*reinterpret_cast<const u32*>(r5_p + 0x50u) & 0x10u) != 0u) ? 7u : 6u;
    const u32 e2 = script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu));
    battle_func_00240660(v18, e2, r5_p, mode, 0xDu);
    return 1u;
}

extern "C" u32 func_0011d11c();
extern "C" void func_002bb480(u32 a0);
extern "C" void func_002bb624();
extern "C" void func_002bb4c0();
extern "C" void func_002c0efc();
extern "C" s32 camp_func_0013b508(u32* out20, u32* out24, u32 arg1, u32 arg2, u32* v4, u32* v3,
                                  u64 timeout);
extern "C" void func_0011d8c4();
extern "C" u32 func_002c1494();
extern "C" void func_002bb4d4(u32 a0);
extern "C" s32 func_0012a62c();
extern "C" void engine_func_002c14f4(s32 err, u32 caller_pc);
extern "C" void func_002b5ae8(u32 a0);
extern "C" void func_0012a6d8(u32 a0);
extern "C" void func_00128408();
extern "C" void func_0012a28c();
extern "C" void func_002bb774(u32 mask);
extern "C" void func_002bb7a0(u32 a0);
extern "C" void func_0011d1e0(u32 a0);
extern "C" void func_0012a5f8(u32 a0, u32 a1);

// DECOMP_FUNC(0x002c0f28, 1016)
extern "C" s32 func_002c0f28(u32* out_a, u32 arg1, u32 arg2, u32* out_b, u32* out_c,
                             u64 timeout) {
    u32 saved_a = 0u;
    const u32 fp = func_0011d11c();
    func_002bb480(0u);
    if (fp == 0x63u) {
        if (out_a != nullptr) {
            *out_a = 0u;
        }
        if (out_b != nullptr) {
            *out_b = 0u;
        }
        if (out_c != nullptr) {
            *out_c = *reinterpret_cast<const u32*>(0x0044E368u);
        }
        return 0;
    }

    func_002bb624();
    func_002bb4c0();
    if (fp == 0x62u) {
        func_002bb480(0u);
    } else {
        func_002c0efc();
    }

    u32 r4 = 0u;
    s32 rc = 0;
    for (;;) {
        u32 v3 = 0u;
        u32 v4 = 0u;
        u32 out20 = 0u;
        u32 out24 = 0u;
        rc = camp_func_0013b508(&out20, &out24, arg1, arg2, &v4, &v3, timeout);
        u8 cont_flag = 1u;
        if ((static_cast<u32>(rc) << 22) != 0xFBC00000u) {
            if (rc >= 0) {
                const u8* const g_cb = reinterpret_cast<const u8*>(0x0044E3B0u);
                const u32 cb_addr = *reinterpret_cast<const u32*>(g_cb + 0x48u);
                if (cb_addr != 0u) {
                    typedef u8 (*CbFn)(u32, u32, u32, u32, u32, u32, u32);
                    cont_flag = reinterpret_cast<CbFn>(cb_addr)(
                        *reinterpret_cast<const u32*>(g_cb + 0x88u), out20, out24, arg1, arg2, v4,
                        v3);
                }
            }
            saved_a = out20;
            r4 = out24;
            if (out_b != nullptr) {
                *out_b = v4;
            }
            if (out_c != nullptr) {
                *out_c = v3;
            }
        }
        if (static_cast<s8>(cont_flag) == 0) {
            continue;
        }
        if (out_a != nullptr) {
            *out_a = saved_a;
        }
        if (rc < 0) {
            break;
        }
        if (r4 == 1u || r4 == 0xBu || r4 == 0xAu || r4 == 0xCu || r4 == 0xDu || r4 == 0xFu ||
            r4 == 0xEu || r4 == 0x11u || r4 == 0x40u || r4 == 0x41u) {
            func_0011d8c4();
            break;
        }
    }

    if ((static_cast<u32>(rc) << 22) == 0xFBC00000u) {
        return -1;
    }

    if (func_002c1494() == 0u && fp != 3u && r4 != 0xCu && r4 != 1u) {
        func_002bb4d4(1u);
        const s32 ret = func_0012a62c();
        if (ret < 0) {
            engine_func_002c14f4(ret, 0u);
        }
    }

    bool skip_b5ae8 = false;
    switch (r4) {
        case 0xEu:
            r4 = 6u;
            break;
        case 0xBu:
            r4 = 3u;
            break;
        case 1u:
            break;
        case 0xAu:
            r4 = 2u;
            break;
        case 0xCu:
            r4 = 4u;
            func_00128408();
            func_0012a28c();
            skip_b5ae8 = true;
            break;
        case 0xDu:
            r4 = 5u;
            func_00128408();
            skip_b5ae8 = true;
            break;
        case 0xFu:
            r4 = 7u;
            func_002bb7a0(1u);
            func_0011d1e0(1u);
            break;
        case 0x11u:
            r4 = 9u;
            skip_b5ae8 = true;
            break;
        case 0x40u:
        case 0x41u:
            break;
        default:
            r4 = 1u;
            break;
    }

    if (!skip_b5ae8) {
        func_002b5ae8(1u);
        if (fp == 0xEu || fp == 5u) {
            func_0012a6d8(1u);
        }
    }

    if (r4 == 1u || r4 == 2u || r4 == 3u || r4 == 4u || r4 == 5u || r4 == 6u || r4 == 9u ||
        r4 == 0x40u || r4 == 0x41u) {
        const u32 v = func_002c1494();
        const u32 mask = (v <= 3u) ? (0x10u << v) : 0u;
        func_002bb774(mask);
        func_002c0efc();
    } else if (r4 == 7u) {
        func_0012a5f8(1u, 1u);
    }

    if (fp == 0xEu || fp == 4u || fp == 5u || fp == 0x12u) {
        if (r4 != 4u && r4 != 5u) {
            func_002bb4d4(1u);
        }
        if (func_002c1494() == 0u && r4 != 7u) {
            func_002bb7a0(0u);
            func_002bb774(1u);
            func_002c0efc();
        }
    }

    return static_cast<s32>(r4);
}

extern "C" u32 engine_func_002c1784(u32 a0);
extern "C" u32 engine_func_002c17ac(u32 a0);
extern "C" void ui_func_002c1d3c(u8* self, u32 val);
extern "C" u32 ui_func_002c5f7c(u32 a0, u32 a1);
extern "C" u32 engine_func_00286834(u32 a0, float f0);
extern "C" u32 camp_func_0023d5ac(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" u32 battle_func_002c5fa4(u32 a0, u32 a1, u32 a2);
extern "C" u32 func_003105dc(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" u32 func_0031b9a0(u32 a0, u32 a1, u32 a2);
extern "C" void ui_func_002b7978(u32 a0, u32 a1, u32 a2, u32 a3, float s0, float s1, float s2,
                                 float s3, float s4);

namespace {

__attribute__((always_inline)) inline void push_state_34359c(u8* stk, u32 val) {
    u32 idx = *reinterpret_cast<const u32*>(stk);
    const u32 prev = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
    ++idx;
    *reinterpret_cast<u32*>(stk) = idx;
    *reinterpret_cast<u32*>(stk + 8u + idx * 4u) = val;
    if (stk[0x18u] != 0u || prev != val) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<const u32*>(stk + 0x1Cu))(val);
        stk[0x18u] = 0u;
    }
}

__attribute__((always_inline)) inline void pop_state_34359c(u8* stk) {
    u32 idx = *reinterpret_cast<const u32*>(stk);
    const u32 prev = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
    --idx;
    *reinterpret_cast<u32*>(stk) = idx;
    const u32 cur = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
    if (stk[0x18u] != 0u || prev != cur) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<const u32*>(stk + 0x1Cu))(cur);
        stk[0x18u] = 0u;
    }
}

}  // namespace

// DECOMP_FUNC(0x0034359c, 1044)
extern "C" void ui_func_0034359c(u8* self, u32 a1, u32 a2, u32 flags, float f0) {
    const u32 saved_1e4 = *reinterpret_cast<const u32*>(self + 0x11E4u);
    const float w = static_cast<float>(engine_func_002c1784(*reinterpret_cast<const u32*>(self + 0x528u)));
    const float h = static_cast<float>(engine_func_002c17ac(*reinterpret_cast<const u32*>(self + 0x528u)));

    const u32 f_bit0 = ((flags & 1u) != 0u) ? 1u : 0u;
    const u32 f_bit1 = ((flags & 2u) != 0u) ? 1u : 0u;
    const u32 f_bit2 = ((flags & 4u) != 0u) ? 2u : 0u;

    ui_func_002c1d3c(self, 0u);
    push_state_34359c(self + 0x124Cu, ui_func_002c5f7c(1u, f_bit1));
    push_state_34359c(self + 0x126Cu, engine_func_00286834(1u, 0.0f));
    push_state_34359c(self + 0x128Cu, camp_func_0023d5ac(f_bit0, f_bit0, f_bit0, f_bit0));
    push_state_34359c(self + 0x12ACu, battle_func_002c5fa4(1u, 0u, 0u));
    push_state_34359c(self + 0x120Cu, func_003105dc(1u, a2, 0xFFu, 0xFFu));
    push_state_34359c(self + 0x122Cu, func_0031b9a0(f_bit2, f_bit2, f_bit2));

    ui_func_002b7978(a1, a1, a1, a1, 0.0f, 0.0f, w, h, f0);

    pop_state_34359c(self + 0x122Cu);
    pop_state_34359c(self + 0x120Cu);
    pop_state_34359c(self + 0x12ACu);
    pop_state_34359c(self + 0x128Cu);
    pop_state_34359c(self + 0x126Cu);
    pop_state_34359c(self + 0x124Cu);

    ui_func_002c1d3c(self, saved_1e4);
}

extern "C" s32 script_vm_func_0022a458(u32 mgr, u32 sub_id);
extern "C" void script_vm_func_00387c8c(u32 mgr, u32 sub_id, void** out_handle, const char* path);
extern "C" void script_vm_func_0022a2b0(u32 mgr, u32 sub_id, void** out_handle, const char* path);
extern "C" void script_vm_func_00297704(const char* path, void** out_handle, u32 a2);
extern "C" void* Tbb_GetSubTable(void* tbb, u32 idx);
extern "C" u32 Tbb_GetPayloadData(void* sub);
extern "C" u32 Tbb_GetRowCount(void* sub);
extern "C" u32 script_vm_func_0022a324(u8* self, u8* r5);
extern "C" u32 script_vm_func_0022a210(u8* self, u8* r5);
extern "C" u32 battle_func_003c7988(u8* self, u8* r5);
extern "C" void engine_func_003db004(void* mgr);
extern "C" s32 script_vm_func_003dc368(void* mgr);
extern "C" void battle_func_003dc094(void* mgr);
extern "C" s32 script_vm_func_003dce60(void* mgr);

namespace {

__attribute__((always_inline)) inline void load_event_file_3c7a94(const char* fmt, u8* r5,
                                                                  void** out_handle,
                                                                  bool use_tbb) {
    char buf[0x80];
    engine_func_002c4b30(buf, 0x80u);
    const char* const name = reinterpret_cast<const char*>(r5 + 0x100u);
    reinterpret_cast<void (*)(char*, const char*, const char*, const char*)>(ui_func_002be7fc)(
        buf, fmt, name, name);
    const u32 mgr = *reinterpret_cast<const u32*>(0x00433158u);
    const u32 sub_id = *reinterpret_cast<const u32*>(r5 + 0xC4u);
    if (script_vm_func_0022a458(mgr, sub_id) != 0) {
        if (use_tbb) {
            script_vm_func_00387c8c(mgr, sub_id, out_handle, buf);
        } else {
            script_vm_func_0022a2b0(mgr, sub_id, out_handle, buf);
        }
    } else {
        script_vm_func_00297704(buf, out_handle, 0u);
    }
}

__attribute__((always_inline)) inline u32 finish_tbb_3c7a94(u8* self, u8* r5) {
    void* const h = *reinterpret_cast<void* const*>(self + 8u);
    if (h == nullptr) {
        return 0u;
    }
    void* const tbl = Tbb_GetSubTable(h, 0u);
    *reinterpret_cast<u32*>(self + 0x18u) = Tbb_GetPayloadData(tbl);
    *reinterpret_cast<u32*>(self + 0x1Cu) = Tbb_GetRowCount(tbl);
    *reinterpret_cast<u32*>(self) = 3u;
    return script_vm_func_0022a324(self, r5);
}

__attribute__((always_inline)) inline u32 finish_bf_3c7a94(u8* self, u8* r5) {
    if (*reinterpret_cast<const u32*>(self + 0x10u) == 0u) {
        return 0u;
    }
    *reinterpret_cast<u32*>(self) = 7u;
    return script_vm_func_0022a210(self, r5);
}

__attribute__((always_inline)) inline u32 trigger_vm_3c7a94(u8* self, u8* r5) {
    const s32 id = *reinterpret_cast<const s32*>(self + 0x20u);
    if (id < 0) {
        return 0u;
    }
    script_vm_func_002971e4(*reinterpret_cast<u8* const*>(self + 0x14u), static_cast<u32>(id));
    *reinterpret_cast<u32*>(self) = 0xAu;
    *reinterpret_cast<u32*>(self + 0x28u) = 0u;
    if ((*reinterpret_cast<const u32*>(r5 + 0x44A0u) & 0x100000u) != 0u) {
        script_vm_func_002b8b78(0xDDu);
    }
    return battle_func_003c7988(self, r5);
}

}  // namespace

// DECOMP_FUNC(0x003c7a94, 1048)
extern "C" u32 script_vm_func_003c7a94(u8* self, u8* r5) {
    const u32 state = *reinterpret_cast<const u32*>(self);
    switch (state) {
        case 1u: {
            load_event_file_3c7a94("battle/event/%s/ProTable_%s.tbb", r5,
                                   reinterpret_cast<void**>(self + 8u), true);
            *reinterpret_cast<u32*>(self) = 2u;
            return finish_tbb_3c7a94(self, r5);
        }
        case 2u:
            return finish_tbb_3c7a94(self, r5);
        case 3u:
            return script_vm_func_0022a324(self, r5);
        case 4u: {
            if (*reinterpret_cast<const u32*>(self + 0xCu) == 0u) {
                return 0u;
            }
            *reinterpret_cast<u32*>(self) = 5u;
            // fallthrough
        }
        case 5u: {
            load_event_file_3c7a94("battle/event/%s/%s.bf", r5,
                                   reinterpret_cast<void**>(self + 0x10u), false);
            *reinterpret_cast<u32*>(self) = 6u;
            return finish_bf_3c7a94(self, r5);
        }
        case 6u:
            return finish_bf_3c7a94(self, r5);
        case 7u:
            return script_vm_func_0022a210(self, r5);
        case 8u: {
            void* const mgr = *reinterpret_cast<void* const*>(0x00435D18u);
            switch (self[0x2Cu]) {
                case 0u:
                    engine_func_003db004(mgr);
                    self[0x2Cu] = 1u;
                    // fallthrough
                case 1u:
                    if (script_vm_func_003dc368(*reinterpret_cast<void* const*>(0x00435D18u)) ==
                        0) {
                        return 0u;
                    }
                    battle_func_003dc094(*reinterpret_cast<void* const*>(0x00435D18u));
                    self[0x2Cu] = 2u;
                    // fallthrough
                case 2u:
                    if (script_vm_func_003dce60(*reinterpret_cast<void* const*>(0x00435D18u)) ==
                        0) {
                        return 0u;
                    }
                    self[0x2Cu] = 3u;
                    break;
                default:
                    break;
            }
            *reinterpret_cast<u32*>(self) = 9u;
            return trigger_vm_3c7a94(self, r5);
        }
        case 9u:
            return trigger_vm_3c7a94(self, r5);
        case 10u:
            return battle_func_003c7988(self, r5);
        default:
            return 0u;
    }
}

extern "C" void* func_0015f7bc(const u32* ctx);
extern "C" void* func_00162ba4(const u32* ctx);
extern "C" void* func_0015fba4(const u32* ctx);

// DECOMP_FUNC(0x001634fc, 1056)
extern "C" void* func_001634fc(const u32* ctx) {
    if (ctx[0] == ctx[1]) {
        func_0015f7bc(ctx);
    } else {
        func_00162ba4(ctx);
    }
    return func_0015fba4(ctx);
}

// Trailing SIMD deblocking helper at 0x00163534 within the 0x001634fc span.
// DECOMP_FUNC(0x00163534, 992)
extern "C" u32 __h18_lift_00163534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00163534");
extern "C" u32 __h18_lift_00163534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 GE = 0u; (void)GE;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) - (0x8u);
    r3 = (r3) - (0x8u);
    { u32 _a = (sp - 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    sp = (sp - 0x8u);
    r12 = 0x1010101u;
    lr = 0x20202020u;
    r0 = (r0) + (0x800u);
    _cfg_wr32((sp - 0x4u), r2);
    sp = (sp - 0x4u);
    r8 = (r8) | ((r8 << 8u));
    r9 = (r9) | ((r9 << 8u));
    r8 = (r8) | ((r8 << 16u));
    r9 = (r9) | ((r9 << 16u));
L_00163578:;
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    r2 = _cfg_rd32((r0 - 0x100u));
    r3 = _cfg_rd32(r0);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x100u), r10);
    _cfg_wr32(r0, r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x1fcu));
    r4 = _cfg_rd32((r0 + 0x104u));
    r2 = _cfg_rd32((r0 - 0xfcu));
    r3 = _cfg_rd32((r0 + 0x4u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0xfcu), r10);
    _cfg_wr32((r0 + 0x4u), r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x1f8u));
    r4 = _cfg_rd32((r0 + 0x108u));
    r2 = _cfg_rd32((r0 - 0xf8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0xf8u), r10);
    _cfg_wr32((r0 + 0x8u), r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x1f4u));
    r4 = _cfg_rd32((r0 + 0x10cu));
    r2 = _cfg_rd32((r0 - 0xf4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0xf4u), r10);
    _cfg_wr32((r0 + 0xcu), r11);
    r1 = _cfg_rd32(sp);
    r0 = (r0) + (0x10u);
    r1 = _cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_00163578; }
    if (N != V) { goto L_001638ec; }
    r1 = _cfg_rd32((r0 - 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    r2 = _cfg_rd32((r0 - 0x100u));
    r3 = _cfg_rd32(r0);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x100u), r10);
    _cfg_wr32(r0, r11);
    r1 = _cfg_rd32((r0 - 0x1fcu));
    r4 = _cfg_rd32((r0 + 0x104u));
    r2 = _cfg_rd32((r0 - 0xfcu));
    r3 = _cfg_rd32((r0 + 0x4u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0xfcu), r10);
    _cfg_wr32((r0 + 0x4u), r11);
    r0 = (r0) + (0x8u);
L_001638ec:;
    { u32 _a = (sp + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x800u);
    r0 = (r0) - (0x8u);
    r3 = _cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r2); }
    if (!Z) { _cfg_wr32(sp, r2); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r3); }
    if (!Z) { goto L_00163578; }
    sp = (sp) + (0xcu);
    r0 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" void* func_0016691c(const u32* ctx);
extern "C" void* func_0016391c(const u32* ctx);

// DECOMP_FUNC(0x00167274, 1056)
extern "C" void* func_00167274(const u32* ctx) {
    if (ctx[0] == ctx[1]) {
        reinterpret_cast<void* (*)(const u32*)>(func_00163534)(ctx);
    } else {
        func_0016691c(ctx);
    }
    return func_0016391c(ctx);
}

// Trailing SIMD deblocking helper at 0x001672ac within the 0x00167274 span.
// DECOMP_FUNC(0x001672ac, 992)
extern "C" u32 __h18_lift_001672ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001672ac");
extern "C" u32 __h18_lift_001672ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 GE = 0u; (void)GE;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) - (0x8u);
    r3 = (r3) - (0x8u);
    { u32 _a = (sp - 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    sp = (sp - 0x8u);
    r12 = 0x1010101u;
    lr = 0x20202020u;
    r0 = (r0) + (0x1000u);
    _cfg_wr32((sp - 0x4u), r2);
    sp = (sp - 0x4u);
    r8 = (r8) | ((r8 << 8u));
    r9 = (r9) | ((r9 << 8u));
    r8 = (r8) | ((r8 << 16u));
    r9 = (r9) | ((r9 << 16u));
L_001672f0:;
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    r2 = _cfg_rd32((r0 - 0x200u));
    r3 = _cfg_rd32(r0);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x200u), r10);
    _cfg_wr32(r0, r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x3fcu));
    r4 = _cfg_rd32((r0 + 0x204u));
    r2 = _cfg_rd32((r0 - 0x1fcu));
    r3 = _cfg_rd32((r0 + 0x4u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x1fcu), r10);
    _cfg_wr32((r0 + 0x4u), r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x3f8u));
    r4 = _cfg_rd32((r0 + 0x208u));
    r2 = _cfg_rd32((r0 - 0x1f8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x1f8u), r10);
    _cfg_wr32((r0 + 0x8u), r11);
    /* nop/hint */
    r1 = _cfg_rd32((r0 - 0x3f4u));
    r4 = _cfg_rd32((r0 + 0x20cu));
    r2 = _cfg_rd32((r0 - 0x1f4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x1f4u), r10);
    _cfg_wr32((r0 + 0xcu), r11);
    r1 = _cfg_rd32(sp);
    r0 = (r0) + (0x10u);
    r1 = _cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_001672f0; }
    if (N != V) { goto L_00167664; }
    r1 = _cfg_rd32((r0 - 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    r2 = _cfg_rd32((r0 - 0x200u));
    r3 = _cfg_rd32(r0);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x200u), r10);
    _cfg_wr32(r0, r11);
    r1 = _cfg_rd32((r0 - 0x3fcu));
    r4 = _cfg_rd32((r0 + 0x204u));
    r2 = _cfg_rd32((r0 - 0x1fcu));
    r3 = _cfg_rd32((r0 + 0x4u));
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r8, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r0 - 0x1fcu), r10);
    _cfg_wr32((r0 + 0x4u), r11);
    r0 = (r0) + (0x8u);
L_00167664:;
    { u32 _a = (sp + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x1000u);
    r0 = (r0) - (0x8u);
    r3 = _cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r2); }
    if (!Z) { _cfg_wr32(sp, r2); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r3); }
    if (!Z) { goto L_001672f0; }
    sp = (sp) + (0xcu);
    r0 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" void engine_func_002c3aa8(void* lock);
extern "C" void engine_func_002c3a24(void* lock);
extern "C" void func_00239b84(void* ptr);
extern "C" void* func_00239b54(u32 size, u32 align);
extern "C" void engine_func_002c5ff4(void* dst, const void* src, u32 size);

namespace {

inline void release_slot_239734(void* lock2, void* const* slot, volatile u8* flag) {
    engine_func_002c3aa8(lock2);
    if (*flag != 0u) {
        func_00239b84(*slot);
        *flag = 0u;
    }
    engine_func_002c3a24(lock2);
}

}  // namespace

// DECOMP_FUNC(0x00239734, 1056)
extern "C" u32 engine_func_00239734(u8* self, u8* out_hdr, const u8** out_entries, u32 /*unused*/,
                                    u32 mode) {
    void* const lock1 = reinterpret_cast<void*>(0x004E62A8u);
    void* const lock2 = reinterpret_cast<void*>(0x004E62B4u);
    volatile u8* const flags = reinterpret_cast<volatile u8*>(0x004656D0u);

    engine_func_002c3aa8(lock1);
    const u32 ctx_id = *reinterpret_cast<const u32*>(self + 4u);
    if (ctx_id == 0u) {
        engine_func_002c3a24(lock1);
        return 0xC8810BEAu;
    }

    u32 bytes_read = 0u;
    u32 file_size = 0u;
    const u32 slot_arg = (mode == 0u) ? 3u : 4u;
    void* const* const vtable = *reinterpret_cast<void* const* const*>(self);
    using GetSizeFn = void (*)(u8*, u32, u32, u32, u32*);
    reinterpret_cast<GetSizeFn>(vtable[2])(self, ctx_id, slot_arg, 2u, &file_size);
    if (file_size == 0u) {
        engine_func_002c3a24(lock1);
        return 0xC8810BEFu;
    }

    void** const slot = reinterpret_cast<void**>(self + ((mode == 0u) ? 0x3A8u : 0x558u));
    volatile u8* const flag = flags + ((mode == 0u) ? 3u : 4u);

    if ((mode == 0u || mode == 1u) && *flag != 0u) {
        *reinterpret_cast<u32*>(out_hdr + 0x14u) = 0u;
        release_slot_239734(lock2, slot, flag);
    }

    engine_func_002c3aa8(lock2);
    if (*flag != 0u) {
        func_00239b84(*slot);
        *flag = 0u;
    }
    void* const buf_alloc = func_00239b54(file_size, 4u);
    *slot = buf_alloc;
    if (buf_alloc == nullptr) {
        *flag = 0u;
        engine_func_002c3a24(lock2);
        *reinterpret_cast<u32*>(out_hdr + 0x14u) = 0u;
        engine_func_002c3a24(lock1);
        return 0xC8610BF3u;
    }
    *flag = 1u;
    engine_func_002c3a24(lock2);

    using ReadFn = s32 (*)(u8*, void*, u32, u32*, u32, u32, u32);
    const s32 read_res = reinterpret_cast<ReadFn>(vtable[13])(
        self, buf_alloc, file_size, &bytes_read, *reinterpret_cast<const u32*>(self + 4u),
        slot_arg, 0x12u);
    const u8* const buf = static_cast<const u8*>(*slot);

    if (read_res < 0 || bytes_read == 0u) {
        *reinterpret_cast<u32*>(out_hdr + 0x14u) = 0u;
        release_slot_239734(lock2, slot, flag);
        engine_func_002c3a24(lock1);
        return 0xC8810BEFu;
    }

    if (bytes_read < 0x20u) {
        engine_func_002c3a24(lock1);
        return 0xC8E1086Au;
    }

    engine_func_002c5ff4(out_hdr, buf, 0x20u);
    if (*reinterpret_cast<const u32*>(out_hdr + 4u) != bytes_read) {
        engine_func_002c3a24(lock1);
        return 0xC8E1086Au;
    }

    const u32 count = *reinterpret_cast<const u32*>(out_hdr + 0x14u);
    if (0x20u + count * 0x70u > bytes_read) {
        engine_func_002c3a24(lock1);
        return 0xC8E1086Au;
    }

    u8 entry_tmp[0x70];
    for (u32 i = 0u; i < count; ++i) {
        const u8* const entry = buf + 0x20u + i * 0x70u;
        engine_func_002c5ff4(entry_tmp, entry, 0x70u);
        if (*reinterpret_cast<const u16*>(entry_tmp) != 0x6060u ||
            *reinterpret_cast<const u32*>(entry_tmp + 0x10u) !=
                *reinterpret_cast<const u32*>(self + 4u)) {
            engine_func_002c3a24(lock1);
            return 0xC8E1086Au;
        }
        out_entries[i] = entry;
    }

    engine_func_002c3a24(lock1);
    return 0u;
}

extern "C" void func_002b0908(u32 kind, u32 a4, u32 color, s32 x, u32 y_bits, u32 w, s32 h,
                            u32 z_bits);

namespace {

inline void set_tex_002beae4(u32 tex_id) {
    const u32 val = battle_func_002c5fa4(6u, tex_id, 0u);
    u8* const p = *reinterpret_cast<u8* const*>(0x0044EA00u) + 0x12ACu;
    const u32 idx = *reinterpret_cast<const u32*>(p);
    u32* const slot = reinterpret_cast<u32*>(p + 8u + idx * 4u);
    const u32 old = *slot;
    *slot = val;
    if (p[0x18u] != 0u || old != val) {
        using SetFn = void (*)(u32);
        (*reinterpret_cast<const SetFn*>(p + 0x1Cu))(val);
        p[0x18u] = 0u;
    }
}

inline u32 calc_bar_width_002beae4(s32 val, s32 max_val, s32 full_w, bool min1_always) {
    const s32 raw = val;
    if (val > max_val) {
        val = max_val;
    }
    if (val < 0) {
        val = 0;
    }
    const f32 ratio = static_cast<f32>(full_w) / static_cast<f32>(max_val);
    u32 w = static_cast<u32>(ratio * static_cast<f32>(val));
    if (w == 0u && (min1_always || raw > 0)) {
        w = 1u;
    }
    return w;
}

inline u32 pick_bar_color_002beae4(s32 max_val, s32 target_val, u32 normal_color, u32 low_color) {
    s32 q12_max = static_cast<s32>(static_cast<s16>(max_val)) << 12;
    s32 thresh = (q12_max / 100) * 20;
    if (thresh < 0x1000) {
        thresh = 0x1000;
    }
    const s32 q12_target = static_cast<s32>(static_cast<s16>(target_val)) << 12;
    return (static_cast<u32>(thresh) >= static_cast<u32>(q12_target)) ? low_color : normal_color;
}

inline void draw_delta_002beae4(u32 a4, u32 delta_color, s32 x, u32 y_bits, u32 w_delta, s32 h,
                                u32 z_bits, u32 skip_main) {
    if (w_delta == 0u) {
        return;
    }
    if (skip_main != 0u) {
        set_tex_002beae4(1u);
    }
    func_002b0908(2u, a4, delta_color, x, y_bits, w_delta, h, z_bits);
    set_tex_002beae4(7u);
}

}  // namespace

// DECOMP_FUNC(0x002beae4, 1072)
extern "C" void battle_func_002beae4(s32 cur, s32 max_val, s32 delta, s32 step, u32 a4, u32 color,
                                     u32 heal_color, u32 dmg_color, u32 low_color, s32 x,
                                     u32 y_bits, u32 z_bits, u32 skip_main) {
    const u8* const info = camp_func_002bf6d0(a4, color);
    const s16* const dims = *reinterpret_cast<const s16* const*>(info + 0x0Cu);
    const s32 full_w = dims[0];
    const s32 h = dims[1];

    u32 w_cur = calc_bar_width_002beae4(cur, max_val, full_w, false);
    if (delta == 0) {
        const u32 draw_color = pick_bar_color_002beae4(max_val, cur, color, low_color);
        func_002b0908(2u, a4, draw_color, x, y_bits, w_cur, h, z_bits);
        return;
    }

    s32 next_val = cur + delta;
    if (next_val > max_val) {
        next_val = max_val;
    }
    if (next_val < 0) {
        next_val = 0;
    }
    u32 w_next = calc_bar_width_002beae4(next_val, max_val, full_w, true);
    const u32 draw_color = pick_bar_color_002beae4(max_val, next_val, color, low_color);

    if (delta > 0) {
        const u32 diff = w_next - w_cur;
        u32 w_delta = (diff == 0u) ? 1u : diff;
        if (static_cast<u32>(step - 11) <= 9u) {
            const u32 anim = static_cast<u32>(static_cast<f32>(diff) * 0.1f *
                                              static_cast<f32>(step - 10));
            w_delta -= anim;
            w_cur += anim;
        } else if (step > 20) {
            w_cur = w_next;
            w_delta = 0u;
        }
        if (skip_main == 0u) {
            func_002b0908(2u, a4, draw_color, x, y_bits, w_cur, h, z_bits);
        }
        draw_delta_002beae4(a4, heal_color, x + static_cast<s32>(w_cur), y_bits, w_delta, h, z_bits,
                            skip_main);
    } else {
        u32 w_delta = w_cur - w_next;
        if (w_cur < w_next) {
            w_next = w_cur;
            w_delta = 0u;
        }
        if (static_cast<u32>(step - 11) <= 9u) {
            const u32 anim = static_cast<u32>(static_cast<f32>(w_cur - w_next) * 0.1f *
                                              static_cast<f32>(step - 10));
            w_delta -= anim;
        } else if (step > 20) {
            w_delta = 0u;
        }
        if (skip_main == 0u) {
            func_002b0908(2u, a4, draw_color, x, y_bits, w_next, h, z_bits);
        }
        draw_delta_002beae4(a4, dmg_color, x + static_cast<s32>(w_next), y_bits, w_delta, h, z_bits,
                            skip_main);
    }
}

extern "C" void ui_func_002bf710(f32 scale);

// DECOMP_FUNC(0x00109aa0, 1080)
extern "C" u32 ui_func_00109aa0(u32 mode, u32 idx, u32 suppress_draw, f32 x, f32 y,
                                f32 /*unused*/, f32 init_scale) {
    ui_func_002bf710(init_scale);

    u32 id = 0u;
    s32 sub_id = -1;
    bool valid_mode = true;

    if (mode == 0u) {
        static constexpr u16 kMode0Ids[22] = {
            0x0BB8u, 0x0BB8u, 0x0BB8u, 0x0BB8u, 0x0BB9u, 0x0BBAu, 0x0BBBu, 0x0BBBu,
            0x0BBCu, 0x0BC1u, 0x0BC2u, 0x0BC3u, 0x0BC4u, 0x0BC5u, 0x0BBDu, 0x0BBEu,
            0x0BC0u, 0x0BBFu, 0x0BBBu, 0x0BBBu, 0x0BBBu, 0x0BBBu,
        };
        static constexpr s8 kMode0Sub[22] = {
            0, 1, 2, 3, 4, 5, 7, 6, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0x1B, 0x1C, 0x1D, 0x1E,
        };
        if (idx < 22u) {
            id = kMode0Ids[idx];
            sub_id = kMode0Sub[idx];
        }
    } else if (mode == 1u) {
        static constexpr u16 kMode1Ids[14] = {
            0x03E8u, 0x03E9u, 0x03EAu, 0x03EBu, 0x03ECu, 0x03EDu, 0x03EEu,
            0x03EFu, 0x03F0u, 0x03F1u, 0x03F2u, 0x03F3u, 0x03F4u, 0x03F6u,
        };
        if (idx < 14u) {
            id = kMode1Ids[idx];
        }
    } else if (mode == 2u) {
        static constexpr u16 kMode2Ids[10] = {
            0x03F7u, 0x03F8u, 0x03F9u, 0x03FAu, 0x03FBu,
            0x03FCu, 0x03FDu, 0x03FEu, 0x03FFu, 0x0400u,
        };
        if (idx < 10u) {
            id = kMode2Ids[idx];
        }
    } else {
        valid_mode = false;
    }

    u32 ret = 0u;
    if (valid_mode) {
        const u8* const info = camp_func_002bf6d0(0x13u, id);
        if (info != nullptr && suppress_draw == 0u) {
            const u32 xi = static_cast<u32>(static_cast<s32>(x));
            const u32 yi = static_cast<u32>(static_cast<s32>(y + 2.0f));
            if (sub_id >= 0) {
                func_002bf558(2u, 0x13u, static_cast<u32>(sub_id), xi, yi, 0x0Bu);
            } else {
                ui_func_002bf460(2u, 0x13u, id, xi, yi, 0x0Bu);
            }
            ret = *reinterpret_cast<const u16*>(info + 4u) & 0x7FFFu;
        }
    }

    ui_func_002bf710(1.0f);
    return ret;
}

extern "C" s32 engine_func_0028796c(u32 a0);
extern "C" s32 engine_func_00287958(s32 a0, u32 a1);
extern "C" void engine_func_00287790(u32 a0);
extern "C" s32 ui_func_002876d0(u32 bg_id);
extern "C" void engine_func_00287590(u32 bg_id);
extern "C" void CommonBg_func_00289b4c();
extern "C" void camp_func_0028dc54();
extern "C" void ButtonHelp_Init();
extern "C" void script_vm_func_00289ae8();
extern "C" u8* AsdMemory_func_002c23f8(u32 size);
extern "C" u8* engine_func_0028757c(u8* ptr);
extern "C" void script_vm_func_00381d9c();
extern "C" void engine_func_00384304(u8* vm, u32 a1, u32 a2, u32 a3);
extern "C" void AsdSequence_func_002c59b8(u32 kind, const void* data, u32 size);
extern "C" void engine_func_00384ac8(u8* vm);
extern "C" void script_vm_func_002a72fc(u8* vm);
extern "C" void engine_func_002b2520(u8* vm);
extern "C" s32 engine_func_00385488(u8* vm);
extern "C" s32 engine_func_0028756c();
extern "C" s32 engine_func_0028753c();
extern "C" void script_vm_func_00291be8();
extern "C" void script_vm_func_00291a5c();
extern "C" void engine_func_002874e4();
extern "C" void ui_func_002a0678(u32 a0, u32 a1);
extern "C" void script_vm_func_0032c8d0();

namespace {

inline u32 map_scene_type_001a9970(s32 scene_id) {
    switch (scene_id) {
        case 1:
            return 0u;
        case 9:
            return 2u;
        case 10:
        case 11:
        case 12:
        case 13:
            return 3u;
        default:
            return 1u;
    }
}

inline void destroy_vm_001a9970(u8* state_obj) {
    state_obj[0x19u] = 4u;
    state_obj[0x18u] = 1u;
    u8* const vm = *reinterpret_cast<u8* const*>(state_obj + 0x1Cu);
    if (vm != nullptr) {
        script_vm_func_002a72fc(vm);
        engine_func_002b2520(*reinterpret_cast<u8* const*>(state_obj + 0x1Cu));
        *reinterpret_cast<u8**>(state_obj + 0x1Cu) = nullptr;
    }
}

inline bool check_rec_001a9970(const u8* rec, u32 scene_type, s32 scene_id) {
    if (*reinterpret_cast<const u16*>(rec + 0x16u) != scene_type) {
        return false;
    }
    const s32 cond_id = *reinterpret_cast<const s16*>(rec + 0x18u);
    if (cond_id != -1 && cond_id != scene_id) {
        return false;
    }
    const u16 f1 = *reinterpret_cast<const u16*>(rec + 0x12u);
    if (f1 == 0xFFFFu) {
        if (script_vm_func_002990bc(0x65u) == 0 || script_vm_func_002990bc(0x66u) == 0 ||
            script_vm_func_002990bc(0x67u) == 0) {
            return false;
        }
    } else if (f1 != 0u && script_vm_func_002c0ba8(f1) == 0) {
        return false;
    }
    const u16 f2 = *reinterpret_cast<const u16*>(rec + 0x14u);
    if (f2 != 0u && script_vm_func_002c0ba8(f2) != 0) {
        return false;
    }
    return true;
}

}  // namespace

// DECOMP_FUNC(0x001a9970, 1096)
extern "C" s32 engine_func_001a9970() {
    u8* const g_state = reinterpret_cast<u8*>(0x0044DB88u);
    u8* const state_obj = *reinterpret_cast<u8* const*>(g_state + 4u);

    switch (state_obj[0x19u]) {
        case 0u: {
            const s32 scene_id = *reinterpret_cast<const s32*>(g_state + 8u);
            const u32 scene_type = map_scene_type_001a9970(scene_id);
            const u32 quick_mode = *reinterpret_cast<const u32*>(g_state + 0x10u);

            if (quick_mode == 0u) {
                if (scene_type == 1u && script_vm_func_002c0ba8(0x235u) != 0) {
                    if (script_vm_func_002c0ba8(0x1C0u) == 0 ||
                        script_vm_func_002c0ba8(0x424u) == 0 ||
                        engine_func_00287958(engine_func_0028796c(1u), 4u) != 0) {
                        engine_func_00287790(0u);
                    }
                }

                const u8* const table = reinterpret_cast<const u8*>(0x0044DBB0u);
                for (u32 i = 0u; i < 3u; ++i) {
                    const u8* const rec = table + i * 26u;
                    if (check_rec_001a9970(rec, scene_type, scene_id)) {
                        u32 seq_buf[8];
                        seq_buf[0] = *reinterpret_cast<const u16*>(rec + 0x10u);
                        seq_buf[1] = 0xFFFFFFFFu;
                        engine_func_002bf86c(&seq_buf[2], rec);
                        AsdSequence_func_002c59b8(4u, seq_buf, 0x20u);
                        return 0;
                    }
                }

                const u32 bg_id = (scene_id == 1) ? 0x0100005Du : 0x0100005Au;
                if (ui_func_002876d0(bg_id) != 1) {
                    engine_func_00287590(bg_id);
                }
                CommonBg_func_00289b4c();
                camp_func_0028dc54();
                ButtonHelp_Init();
                script_vm_func_00289ae8();
            }

            u8* vm = AsdMemory_func_002c23f8(0xFC4u);
            if (vm != nullptr) {
                *reinterpret_cast<u32*>(vm) = 0u;
                vm = engine_func_0028757c(vm + 0x658u) - 0x658u;
            }
            *reinterpret_cast<u8**>(state_obj + 0x1Cu) = vm;
            script_vm_func_00381d9c();
            engine_func_00384304(*reinterpret_cast<u8* const*>(state_obj + 0x1Cu),
                                 *reinterpret_cast<const u32*>(g_state + 8u),
                                 *reinterpret_cast<const u32*>(g_state + 0x0Cu),
                                 *reinterpret_cast<const u32*>(g_state + 0x10u));
            state_obj[0x19u] = 1u;
            return 0;
        }
        case 1u: {
            engine_func_00384ac8(*reinterpret_cast<u8* const*>(state_obj + 0x1Cu));
            const u32 flags = **reinterpret_cast<const u32* const*>(state_obj + 0x1Cu);
            if ((flags & 1u) != 0u) {
                state_obj[0x19u] = 3u;
            }
            return 0;
        }
        case 2u: {
            destroy_vm_001a9970(state_obj);
            return 0;
        }
        case 3u: {
            u8* const vm = *reinterpret_cast<u8* const*>(state_obj + 0x1Cu);
            const bool skip_seq = (vm != nullptr && engine_func_00385488(vm) != 0);
            if (!skip_seq && engine_func_0028756c() != 0 &&
                *reinterpret_cast<const u32*>(g_state + 0x10u) == 0u) {
                if (engine_func_0028753c() != 0) {
                    const u8* const sys = reinterpret_cast<const u8*>(0x0049F91Cu);
                    const u32 val = *reinterpret_cast<const u32*>(sys + 0x2FCu) - 0xC8u;
                    AsdSequence_func_002c59b8(0x0Eu, &val, 4u);
                } else {
                    AsdSequence_func_002c59b8(6u, nullptr, 0u);
                }
            }
            destroy_vm_001a9970(state_obj);
            if (*reinterpret_cast<const u32*>(g_state + 0x10u) == 0u) {
                script_vm_func_00291be8();
                script_vm_func_00291a5c();
                engine_func_002874e4();
            }
            return 0;
        }
        case 4u: {
            if (g_state[1] != 0u) {
                ui_func_002a0678(0u, 1u);
                ui_func_002a0678(1u, 1u);
                script_vm_func_0032c8d0();
            }
            return -1;
        }
        default:
            return 0;
    }
}

extern "C" void script_vm_func_00291000(u32 a0);
extern "C" void script_vm_func_00289f00(u32 a0);
extern "C" void ui_func_002a8a8c();
extern "C" void camp_func_002ae874();
extern "C" s32 shop_func_002337a0(const u8* sub);
extern "C" s32 engine_func_0023378c(const u8* shop, s32 idx);
extern "C" s32 engine_func_00394338(const u8* rec);
extern "C" void PlaceWin_SetVisible(u32 visible);
extern "C" void camp_func_0029f10c(const u8* ptr, u32 rgba);

namespace {

inline void play_se_and_anim_00233ac0(u32 se_id) {
    script_vm_func_002b8b78(se_id);
    for (u32 i = 0u; i < 6u; ++i) {
        ui_func_002a8a8c();
    }
    camp_func_002ae874();
}

}  // namespace

// DECOMP_FUNC(0x00233ac0, 1100)
extern "C" void camp_func_00233ac0(u8* self, s32 state, u32 flag) {
    script_vm_func_00291000(0u);
    static constexpr u32 kRgba = 0x323232FFu;

    switch (state) {
        case -1: {
            u32 bits = *reinterpret_cast<const u32*>(self);
            if ((bits & 0x100000u) != 0u) {
                *reinterpret_cast<u32*>(self) = bits & ~0x100000u;
                script_vm_func_00289f00(0u);
                for (u32 i = 0u; i < 6u; ++i) {
                    ui_func_002a8a8c();
                }
            }
            break;
        }
        case 0: {
            *reinterpret_cast<u32*>(self) |= 0x100000u;
            play_se_and_anim_00233ac0(0xC9u);
            break;
        }
        case 1: {
            *reinterpret_cast<u32*>(self) |= 0x100000u;
            if (flag != 0u) {
                play_se_and_anim_00233ac0(0xCAu);
            }
            camp_func_002b8794(0u, 0x11u, 0u, 1u);
            camp_func_002b8794(1u, 0u, 0u, 1u);
            camp_func_002b8794(2u, 0x0Bu, 0x4Bu, 1u);
            camp_func_002b8794(3u, 0u, 0u, 1u);
            camp_func_002b8794(4u, 0x10u, 0x4Fu, 1u);
            camp_func_002b8794(5u, 0u, 0u, 1u);
            break;
        }
        case 2: {
            *reinterpret_cast<u32*>(self) |= 0x100000u;
            const u8* const shop = *reinterpret_cast<const u8* const*>(0x00432FC8u);
            shop_func_002337a0(self + 0x240u);
            if (flag != 0u) {
                play_se_and_anim_00233ac0(0xCBu);
            }
            camp_func_002b8794(0u, 0x0Au, 0x4Au, 1u);
            camp_func_002b8794(1u, 0u, 0u, 1u);
            camp_func_002b8794(2u, 0x0Bu, 0x4Bu, 1u);
            camp_func_002b8794(3u, 0u, 0u, 1u);

            const s32 idx = shop_func_002337a0(self + 0x240u);
            if (engine_func_0023378c(shop, idx) == 0) {
                camp_func_002b8794(4u, 0x11u, 0u, 0u);
            } else {
                const u8* const table = *reinterpret_cast<const u8* const*>(shop + 0x678u);
                const s32 idx2 = shop_func_002337a0(self + 0x240u);
                const u8* const rec = table + idx2 * 2504;
                if (rec[0x9B3u] != 0u) {
                    camp_func_002b8794(4u, 0x0Fu, 0x4Fu, 0u);
                } else {
                    const s32 idx3 = shop_func_002337a0(self + 0x240u);
                    const s32 kind = engine_func_00394338(table + idx3 * 2504);
                    if (kind == 0) {
                        camp_func_002b8794(4u, 0x0Cu, 0x4Cu, 0u);
                    } else if (kind == 1) {
                        camp_func_002b8794(4u, 0x0Du, 0x4Du, 0u);
                    } else if (kind == 2) {
                        camp_func_002b8794(4u, 0x0Eu, 0x4Eu, 0u);
                    } else if (kind == 3) {
                        camp_func_002b8794(4u, 0x11u, 0u, 0u);
                    }
                }
            }
            camp_func_002b8794(5u, 0u, 0u, 0u);
            PlaceWin_SetVisible(1u);
            camp_func_0029f10c(self + 0x1130u, kRgba);
            break;
        }
        case 3: {
            *reinterpret_cast<u32*>(self) |= 0x100000u;
            if (flag != 0u) {
                play_se_and_anim_00233ac0(0xCAu);
            }
            camp_func_002b8794(0u, 0x11u, 0u, 1u);
            camp_func_002b8794(1u, 0u, 0u, 1u);
            camp_func_002b8794(2u, 0x11u, 0u, 1u);
            camp_func_002b8794(3u, 0u, 0u, 1u);
            camp_func_002b8794(4u, 0x10u, 0x4Fu, 1u);
            camp_func_002b8794(5u, 0u, 0u, 1u);
            PlaceWin_SetVisible(0u);
            camp_func_0029f10c(nullptr, kRgba);
            break;
        }
        case 4: {
            *reinterpret_cast<u32*>(self) |= 0x100000u;
            if (flag != 0u) {
                script_vm_func_002b8b78(0xCEu);
            }
            break;
        }
        default:
            break;
    }
}

extern "C" u32 engine_func_0038b75c(void* ctx, u8* buffer, const char16_t* name, u32 size,
                                    u32 flag_a, u32 flag_b, u32 out_ptr);
extern "C" void ui_func_002acb3c(void* dst, const void* src, u32 size);

namespace {

inline void release_obj_38f1d0(u8* self) {
    void* const obj = *reinterpret_cast<void* const*>(self + 0x208u);
    if (obj != nullptr) {
        using ReleaseFn = void (*)(void*);
        (*reinterpret_cast<ReleaseFn* const*>(obj))[1](obj);
        *reinterpret_cast<void**>(self + 0x208u) = nullptr;
    }
}

}  // namespace

// DECOMP_FUNC(0x0038f1d0, 1112)
extern "C" void engine_func_0038f1d0(u8* self) {
    u32* const state = reinterpret_cast<u32*>(self + 8u);
    switch (*state) {
        case 0u:
            *state = 1u;
            return;
        case 1u: {
            u8* shop = *reinterpret_cast<u8* const*>(0x00432FC8u);
            u32* const buf = reinterpret_cast<u32*>(shop + 0x694u);
            for (u32 i = 0u; i < 16u; ++i) {
                buf[i] = 0u;
            }
            if (engine_func_0038b75c(shop, shop + 0x694u,
                                     u"16\u30B1\u30BF\u306E\u756A\u53F7\u5165\u529B\u30C6\u30B9\u30C8", 0x10u,
                                     0u, 1u, reinterpret_cast<u32>(shop + 0x6D4u)) != 0u) {
                shop = *reinterpret_cast<u8* const*>(0x00432FC8u);
                ui_func_002acb3c(shop + 0x6D4u, shop + 0x694u, 0x40u);
                *reinterpret_cast<u32*>(self + 4u) = 0xEu;
                *state = 0u;
                release_obj_38f1d0(self);
                engine_func_00233f4c(self, 0u);
                camp_func_00233ac0(self, -1, 0u);
            } else {
                *state = 2u;
                *reinterpret_cast<u32*>(self + 0xCu) = 3u;
            }
            return;
        }
        case 2u: {
            s32* const timer = reinterpret_cast<s32*>(self + 0xCu);
            *timer -= 1;
            if (*timer <= 0) {
                *reinterpret_cast<u32*>(self + 4u) = 6u;
                *state = 0u;
                release_obj_38f1d0(self);
            }
            return;
        }
        default:
            return;
    }
}

// Trailing function at 0x0038f360 within the 0x0038f1d0 span.
extern "C" u32 __h18_lift_0038f360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038f360");
extern "C" u32 __h18_lift_0038f360(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_00234278(r0, r1, r2, r3);
    r5 = 0x432fc8u;
    r6 = 0x433158u;
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r1 + 0x754u));
    r2 = (r0) & (0x10u);
    r0 = (r0) & ~(0x70u);
    r2 = (r2 >> 4u); _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r1 + 0x754u), r0);
    if (Z) { goto L_0038f43c; }
    r2 = 0x0u;
    r1 = (~(0x0u));
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x1b0u);
    r0 = __h18_call_0027eda0(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00233f0c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x12u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f3e8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r7);
L_0038f3e8:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x80u);
    r0 = __h18_call_00126edc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_0027ec00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002bacec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002ad46c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f434; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
L_0038f434:;
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f43c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0038f544; }
    if (N == V) { goto L_0038f494; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f520; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038f434; }
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f434; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00233f4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_00387d00(r0, r1, r2, r3);
    r0 = 0x2u;
L_0038f488:;
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f494:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0038f5d4; }
    r1 = (r1) - (0x2700u);
    r1 = _cfg_sub_f(r1, 0xfu, N, Z, C, V);
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (!Z) { goto L_0038f434; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_0038f434; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0027ec00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002bacec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002ad46c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f4f0; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
L_0038f4f0:;
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f434; }
L_0038f508:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r7);
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f520:;
    r0 = 0x0u;
    r0 = __h18_call_002b8584(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (~(0x0u));
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_0038f488;
L_0038f544:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_0038f434; }
    r1 = _cfg_rd32(r6);
    r0 = (sp) + (0x14u);
    r0 = __h18_call_003889dc(r0, r1, r2, r3);
    r7 = (sp) + (0x14u);
    { u32 _b = r7;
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
    r0 = sp;
    r0 = __h18_call_0027ec84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (!Z) { goto L_0038f434; }
    r0 = sp;
    r0 = __h18_call_002a17c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f434; }
    r0 = 0x270fu;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002ad46c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f5c4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
L_0038f5c4:;
    r0 = r4;
    r0 = __h18_call_00233f0c(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f5d4:;
    /* nop/hint */
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038f434; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0027ec00(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = (sp) + (0x14u);
    r0 = __h18_call_002a150c(r0, r1, r2, r3);
    r1 = (r4) + (0x4u);
    r0 = 0x5u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x208u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0038f508; }
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

extern "C" const u8* ui_func_0027dca0(u8* self, s32 id);

namespace {

inline const u8* find_obj_by_meta_0033aa2c(u8* self, const u8* item) {
    const u8* const meta = ui_func_0027dca0(self, *reinterpret_cast<const s16*>(item + 0x62u));
    const u32 target_id = *reinterpret_cast<const u32*>(meta + 0x0Cu);
    for (s32 i = 0; i < 42; ++i) {
        const u8* const obj =
            *reinterpret_cast<const u8* const*>(self + 0x2134u + static_cast<u32>(i) * 4u);
        if (obj != nullptr && *reinterpret_cast<const u32*>(obj + 4u) == target_id) {
            return obj;
        }
    }
    return nullptr;
}

}  // namespace

// DECOMP_FUNC(0x0033aa2c, 1120)
extern "C" s32 ui_func_0033aa2c(u8* self, u8* cursor, u32 flags) {
    f32 new_x = 0.0f;

    if (*reinterpret_cast<const u32*>(self + 0x1FBCu) != 0u) {
        for (s32 r1 = 0; r1 < 50; ++r1) {
            const u8* const base = *reinterpret_cast<const u8* const*>(self + 0x1FBCu);
            for (s32 r0 = 0; r0 < 50; r0 += 2) {
                const u8* hit = nullptr;
                if (*reinterpret_cast<const s16*>(base + r0 * 24 + 2) == r1) {
                    hit = base + r0 * 24;
                } else if (*reinterpret_cast<const s16*>(base + r0 * 24 + 0x1A) == r1) {
                    hit = base + r0 * 24 + 0x18;
                } else {
                    continue;
                }
                if (hit != nullptr) {
                    if (*reinterpret_cast<const f32*>(hit + 0x0Cu) ==
                        *reinterpret_cast<const f32*>(cursor)) {
                        *reinterpret_cast<f32*>(cursor + 0x0Cu) =
                            *reinterpret_cast<const f32*>(hit + 0x0Cu);
                        *reinterpret_cast<f32*>(cursor + 0x10u) =
                            *reinterpret_cast<const f32*>(hit + 0x10u);
                        *reinterpret_cast<f32*>(cursor + 0x14u) =
                            *reinterpret_cast<const f32*>(hit + 0x14u);
                        return 1;
                    }
                    break;
                }
            }
        }
    }

    const u8* const meta = ui_func_0027dca0(self, *reinterpret_cast<const s16*>(cursor + 0x62u));
    const u8* const obj = reinterpret_cast<const u8*>(
        ui_func_0027dc58(self, *reinterpret_cast<const u32*>(meta + 0x0Cu)));
    if (obj == nullptr) {
        return 0;
    }

    const u8* const tex = *reinterpret_cast<const u8* const*>(obj + 0x10u);
    const f32 cur_scale = *reinterpret_cast<const f32*>(cursor + 0x40u);
    const f32 cur_w = static_cast<f32>(static_cast<u32>(*reinterpret_cast<const u16*>(tex + 0x24u)));
    const f32 cur_x0 = static_cast<f32>(static_cast<s32>(*reinterpret_cast<const s16*>(tex + 0x20u)));
    const f32 min_gap = cur_w * cur_scale + cur_scale * 2.5f;
    const f32 cur_right = (cur_w - cur_x0) * cur_scale;
    const f32 cur_left = cur_scale * cur_x0;

    const u8* items[50];
    engine_func_002c4b30(items, 0xC8u);

    u32 count = 0u;
    const u8* const base_items = *reinterpret_cast<const u8* const*>(self + 0x1E98u) + 0x450u;
    const s16 cur_id = *reinterpret_cast<const s16*>(cursor + 0x62u);
    for (s32 i = 0; i < 50; ++i) {
        const u8* const item = base_items + i * 0x114;
        const u32 st = *reinterpret_cast<const u32*>(item + 0x50u);
        if ((st & 1u) != 0u && (st & 2u) != 0u && (st & 0x80u) != 0u && (st & 0x10u) == 0u &&
            *reinterpret_cast<const s16*>(item + 0x62u) != cur_id) {
            items[count++] = item;
        }
    }
    camp_func_002b7f08(items, count, 4u, 0x0019D82Cu);

    if ((flags & 0x10000u) != 0u) {
        const u32 limit = count + 1u;
        for (u32 idx = 0u; idx < limit; ++idx) {
            if (idx == count) {
                const u8* const prev = items[idx - 1u];
                const u8* const obj2 = find_obj_by_meta_0033aa2c(self, prev);
                const u8* const tex2 = *reinterpret_cast<const u8* const*>(obj2 + 0x10u);
                const f32 sc2 = *reinterpret_cast<const f32*>(prev + 0x40u);
                const f32 w2 = static_cast<f32>(
                    static_cast<u32>(*reinterpret_cast<const u16*>(tex2 + 0x24u)));
                const f32 x2 = static_cast<f32>(
                    static_cast<s32>(*reinterpret_cast<const s16*>(tex2 + 0x20u)));
                const f32 prev_right = (w2 - x2) * sc2 + sc2 * 2.5f;
                if (__builtin_fabsf(*reinterpret_cast<const f32*>(prev + 0x0Cu)) - 20.0f >=
                    min_gap) {
                    new_x = *reinterpret_cast<const f32*>(prev + 0x0Cu) + (prev_right + cur_left);
                    break;
                }
            } else {
                const u8* const item = items[idx];
                const u8* const obj2 = find_obj_by_meta_0033aa2c(self, item);
                const u8* const tex2 = *reinterpret_cast<const u8* const*>(obj2 + 0x10u);
                const f32 sc2 = *reinterpret_cast<const f32*>(item + 0x40u);
                const f32 x2 = static_cast<f32>(
                    static_cast<s32>(*reinterpret_cast<const s16*>(tex2 + 0x20u)));
                const f32 item_left = sc2 * x2 + sc2 * 2.5f;
                const f32 ref_abs =
                    (idx > 0u) ? __builtin_fabsf(*reinterpret_cast<const f32*>(items[idx - 1u] +
                                                                               0x0Cu))
                               : 20.0f;
                if (ref_abs - __builtin_fabsf(*reinterpret_cast<const f32*>(item + 0x0Cu)) >=
                    min_gap) {
                    new_x = (*reinterpret_cast<const f32*>(item + 0x0Cu) - item_left) - cur_right;
                    break;
                }
            }
        }
    } else {
        const u8* const wrap = reinterpret_cast<const u8*>(
            script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu)));
        const u8* const item = *reinterpret_cast<const u8* const*>(wrap + 0x24u);
        if (item == nullptr) {
            return 0;
        }
        const u8* const meta2 = ui_func_0027dca0(self, *reinterpret_cast<const s16*>(item + 0x62u));
        const u8* const obj2 = reinterpret_cast<const u8*>(
            ui_func_0027dc58(self, *reinterpret_cast<const u32*>(meta2 + 0x0Cu)));
        if (obj2 == nullptr) {
            return 0;
        }
        const u8* const tex2 = *reinterpret_cast<const u8* const*>(obj2 + 0x10u);
        const f32 sc2 = *reinterpret_cast<const f32*>(item + 0x40u);
        const f32 x2 =
            static_cast<f32>(static_cast<s32>(*reinterpret_cast<const s16*>(tex2 + 0x20u)));
        const f32 w2 =
            static_cast<f32>(static_cast<u32>(*reinterpret_cast<const u16*>(tex2 + 0x24u)));
        const f32 s1 = sc2 * x2 + sc2 * 2.5f;
        const f32 s2 = (w2 - x2) * sc2 + sc2 * 2.5f;
        if ((flags & 0x20000u) != 0u) {
            new_x = (*reinterpret_cast<const f32*>(item + 0x0Cu) - s1) - cur_right;
        } else if ((flags & 0x40000u) != 0u) {
            new_x = *reinterpret_cast<const f32*>(item + 0x0Cu) + (s2 + cur_left);
        }
    }

    *reinterpret_cast<f32*>(cursor + 0x0Cu) = new_x;
    *reinterpret_cast<f32*>(cursor + 0x10u) = 0.0f;
    *reinterpret_cast<f32*>(cursor + 0x14u) = 0.0f;
    return 1;
}

extern "C" u32 func_0022c198(u8* self, u32 min_cap);
extern "C" void func_0022c968(u8* self, u32 new_end, u32 old_end, u32 arg3);

namespace {

struct Node22C294 {
    void* ptr;
    u32 ctrl;
    Node22C294* prev;
    Node22C294* next;
};

inline void copy_node_22c294(Node22C294* dst, const Node22C294* src) {
    dst->ptr = src->ptr;
    dst->ctrl = src->ctrl;
    Node22C294* const next = src->next;
    dst->next = next;
    next->prev = dst;
    dst->prev = const_cast<Node22C294*>(src);
    const_cast<Node22C294*>(src)->next = dst;
}

inline void destroy_range_22c294(Node22C294* begin, Node22C294* end) {
    for (Node22C294* cur = begin; cur < end; ++cur) {
        Node22C294* const prev = cur->prev;
        if (prev == nullptr || prev == cur) {
            if (cur->ctrl != 0u) {
                void* const obj = cur->ptr;
                using DelFn = void (*)(void*);
                (*reinterpret_cast<DelFn* const*>(obj))[1](obj);
            }
        } else {
            Node22C294* const next = cur->next;
            prev->next = next;
            next->prev = prev;
            cur->prev = nullptr;
            cur->next = nullptr;
        }
        cur->ctrl = 0u;
    }
}

inline Node22C294* alloc_nodes_22c294(void* alloc, u32 count) {
    void* const* const vt = *reinterpret_cast<void* const* const*>(alloc);
    using AllocFn = Node22C294* (*)(void*, u32);
    using OomFn = void (*)(void*, u32, u32);
    Node22C294* const p = reinterpret_cast<AllocFn>(vt[0])(alloc, count * 16u);
    if (p == nullptr) {
        reinterpret_cast<OomFn>(vt[2])(alloc, 0x0040FE40u, count * 16u);
    }
    return p;
}

}  // namespace

// DECOMP_FUNC(0x0022c294, 1124)
extern "C" s32 func_0022c294(u8* self, u32 new_size, const u8* fill_val) {
    const u32 old_size = *reinterpret_cast<const u32*>(self + 0x0Cu);
    Node22C294* const old_data = *reinterpret_cast<Node22C294* const*>(self + 0x04u);

    if (new_size <= old_size) {
        if (new_size == old_size) {
            return 1;
        }
        func_0022c968(self, new_size, old_size, 0u);
        Node22C294* const data = *reinterpret_cast<Node22C294* const*>(self + 0x04u);
        const u32 cur_size = *reinterpret_cast<const u32*>(self + 0x0Cu);
        destroy_range_22c294(data + new_size, data + cur_size);
        *reinterpret_cast<u32*>(self + 0x0Cu) = new_size;
        return 1;
    }

    u32 add_count = new_size - old_size;
    const u32 old_cap = *reinterpret_cast<const u32*>(self + 0x08u);
    u32 idx = old_size;

    if (new_size <= old_cap) {
        const u32 new_end = old_size + add_count;
        func_0022c968(self, new_end, old_size, 0u);
        const u32 cur_size = *reinterpret_cast<const u32*>(self + 0x0Cu);
        const u32 destroy_end = (new_end < cur_size) ? new_end : cur_size;
        Node22C294* const data = *reinterpret_cast<Node22C294* const*>(self + 0x04u);
        destroy_range_22c294(data + old_size, data + destroy_end);
        *reinterpret_cast<u32*>(self + 0x0Cu) = new_size;
    } else {
        const u32 cap1 = func_0022c198(self, new_size);
        void* const alloc = *reinterpret_cast<void* const*>(self);
        u32 new_cap = 0u;
        Node22C294* new_data = nullptr;

        if (cap1 != 0u) {
            new_data = alloc_nodes_22c294(alloc, cap1);
            if (new_data != nullptr) {
                new_cap = cap1;
            }
        }
        if (new_data == nullptr) {
            if (new_size == cap1 || new_size == 0u) {
                void* const* const vt = *reinterpret_cast<void* const* const*>(alloc);
                using Free0Fn = void (*)(void*);
                reinterpret_cast<Free0Fn>(vt[1])(alloc);
                return 0;
            }
            new_data = alloc_nodes_22c294(alloc, new_size);
            if (new_data == nullptr) {
                void* const* const vt = *reinterpret_cast<void* const* const*>(alloc);
                using Free0Fn = void (*)(void*);
                reinterpret_cast<Free0Fn>(vt[1])(alloc);
                return 0;
            }
            new_cap = new_size;
        }

        for (u32 i = 0u; i < old_size; ++i) {
            copy_node_22c294(new_data + i, old_data + i);
        }
        *reinterpret_cast<Node22C294**>(self + 0x04u) = new_data;
        *reinterpret_cast<u32*>(self + 0x08u) = new_cap;
        const u32 cur_size = *reinterpret_cast<const u32*>(self + 0x0Cu);
        destroy_range_22c294(old_data, old_data + cur_size);
        void* const* const vt = *reinterpret_cast<void* const* const*>(alloc);
        using Free1Fn = void (*)(void*, Node22C294*);
        reinterpret_cast<Free1Fn>(vt[1])(alloc, old_data);
        *reinterpret_cast<u32*>(self + 0x0Cu) = new_size;
    }

    Node22C294* const final_data = *reinterpret_cast<Node22C294* const*>(self + 0x04u);
    const Node22C294* const fill = reinterpret_cast<const Node22C294*>(fill_val);
    while (add_count != 0u) {
        copy_node_22c294(final_data + idx, fill);
        ++idx;
        --add_count;
    }
    return 1;
}

extern "C" s32 engine_func_0031b928();
extern "C" const u8* engine_func_002f4754(s32 idx);
extern "C" void engine_func_002dffd8(f32 a0, f32 a1, f32 a2);
extern "C" void engine_func_001e32f0();
extern "C" s32 engine_func_002fb468();
extern "C" const u8* engine_func_0026715c(s32 idx);
extern "C" s32 engine_func_0025c110(void* obj, u32 a1, u32 a2);
extern "C" s32 engine_func_00316eac(s32 a0, s32 a1);
extern "C" void* engine_func_0028549c(void* obj, u32 a1);
extern "C" void* engine_func_0029a2d0(const char* path, u32 flags);
extern "C" s32 engine_func_002ae16c(void* obj);
extern "C" void engine_func_002a06c8(void* obj, u32 a1);
extern "C" void engine_func_0025c0f0(void* obj, u32 zero, f32 s0, f32 s1, f32 s2);
extern "C" void* engine_func_0021e070();

namespace {

inline void step_state0_1e3408(u8* mgr, s32 target_a, s32 target_b) {
    const s32 count = engine_func_0031b928();
    for (s32 i = 0; i < count; ++i) {
        const u8* const rec = engine_func_002f4754(i);
        const s32 id0 = *reinterpret_cast<const s32*>(rec);
        if (id0 != 0x000F423F && id0 == target_a &&
            *reinterpret_cast<const s32*>(rec + 4u) == target_b) {
            ++i;
            for (s32 j = i; j < 0x270F; ++j, ++i) {
                const u8* const sub = engine_func_002f4754(i);
                const s32 sub_id = *reinterpret_cast<const s32*>(sub);
                if (sub_id == 0x000F423E) {
                    break;
                }
                const s32 s1 = *reinterpret_cast<const s32*>(sub + 4u);
                const s32 s2 = *reinterpret_cast<const s32*>(sub + 8u);
                engine_func_002dffd8(static_cast<f32>(sub_id), static_cast<f32>(s1),
                                     static_cast<f32>(s2));
            }
            engine_func_001e32f0();
        }
    }
    *reinterpret_cast<u32*>(mgr + 4u) = 0u;
    *reinterpret_cast<u32*>(mgr + 8u) = 0u;
    *reinterpret_cast<s32*>(mgr) += 1;
}

inline s32 step_state1_1e3408(u8* mgr, s32 target_a, s32 target_b, u32 skip_dups) {
    const s32 count = engine_func_002fb468();
    s32 idx = *reinterpret_cast<s32*>(mgr + 4u);
    void* const g_sys = *reinterpret_cast<void* const*>(0x00433158u);

    for (; idx < count; ++idx) {
        const u8* const info = engine_func_0026715c(idx);
        const s32 has_tail = engine_func_0025c110(g_sys, 0x24u, 0u);
        const s16 id0 = *reinterpret_cast<const s16*>(info);
        if (has_tail != 0) {
            if (id0 == -1) {
                const s32 tail = count - engine_func_0025c110(g_sys, 0x24u, 0u);
                if (idx >= tail) {
                    *reinterpret_cast<s32*>(mgr) = 0;
                    *reinterpret_cast<s32*>(mgr + 4u) = -1;
                    return 1;
                }
                continue;
            }
        } else if (id0 == -1) {
            *reinterpret_cast<s32*>(mgr) = 0;
            *reinterpret_cast<s32*>(mgr + 4u) = -1;
            return 1;
        }

        if (id0 != target_a || *reinterpret_cast<const s16*>(info + 2u) != target_b ||
            info[0x33u] != 0x13u) {
            continue;
        }
        if (engine_func_00316eac(*reinterpret_cast<const s16*>(info + 4u),
                                 *reinterpret_cast<const s16*>(info + 6u)) == 0) {
            continue;
        }
        if (skip_dups != 0u) {
            bool dup = false;
            for (s32 k = 0; k < 64; ++k) {
                const u8* const slot = mgr + 0x0Cu + k * 56;
                if (slot[0] != 0u && *reinterpret_cast<const s16*>(slot + 8u) == idx) {
                    dup = true;
                    break;
                }
            }
            if (dup) {
                continue;
            }
        }
        *reinterpret_cast<s32*>(mgr + 4u) = idx;
        break;
    }

    const s32 slot_idx = *reinterpret_cast<const s32*>(mgr + 8u);
    u8* const entry = mgr + 0x0Cu + slot_idx * 56;
    const u8* const info = engine_func_0026715c(*reinterpret_cast<const s32*>(mgr + 4u));
    *reinterpret_cast<u16*>(entry + 0x28u) = *reinterpret_cast<const u16*>(info + 4u);
    *reinterpret_cast<u16*>(entry + 0x2Au) = *reinterpret_cast<const u16*>(info + 6u);
    entry[3] = 0u;
    *reinterpret_cast<s16*>(entry + 8u) =
        static_cast<s16>(*reinterpret_cast<const s32*>(mgr + 4u));
    *reinterpret_cast<s16*>(entry + 6u) = static_cast<s16>(static_cast<s8>(info[0x33u]));

    char path_buf[0x44];
    reinterpret_cast<void (*)(char*, const char*, s32)>(ui_func_002be7fc)(
        path_buf, "character/npc/npc_%02d.bam", static_cast<s8>(info[0x33u]));

    void* obj = nullptr;
    if (target_a > 0x64 && slot_idx > 0) {
        obj = engine_func_0028549c(*reinterpret_cast<void* const*>(mgr + 0x3Cu), 0u);
    } else {
        obj = engine_func_0029a2d0(path_buf, 0x1C0u);
    }
    *reinterpret_cast<void**>(entry + 0x30u) = obj;
    *reinterpret_cast<s32*>(mgr) += 1;
    return 0;
}

inline void step_state2_1e3408(u8* mgr, s32 target_a) {
    const s32 slot_idx = *reinterpret_cast<const s32*>(mgr + 8u);
    u8* const entry = mgr + 0x0Cu + slot_idx * 56;
    void* const obj = *reinterpret_cast<void* const*>(entry + 0x30u);

    if (!(target_a > 0x64 && slot_idx > 0)) {
        if (engine_func_002ae16c(obj) == 0) {
            return;
        }
    }

    engine_func_002a06c8(obj, 1u);
    const u8* const info = engine_func_0026715c(*reinterpret_cast<const s32*>(mgr + 4u));
    engine_func_002fb468();
    if (info[0x33u] == 0x13u) {
        void* const sub_obj = *reinterpret_cast<void* const*>(static_cast<u8*>(obj) + 8u);
        engine_func_0025c0f0(sub_obj, 0u, 50.0f, 50.0f, 50.0f);
    }

    entry[0] = 1u;
    const s16 type_val = *reinterpret_cast<const s16*>(info + 0x28u);
    *reinterpret_cast<s16*>(entry + 4u) = type_val;
    *reinterpret_cast<s16*>(entry + 8u) =
        static_cast<s16>(*reinterpret_cast<const s32*>(mgr + 4u));
    *reinterpret_cast<s16*>(entry + 0x0Au) = static_cast<s16>(static_cast<s8>(info[0x32u]));
    *reinterpret_cast<f32*>(entry + 0x0Cu) = 4.0f;
    *reinterpret_cast<f32*>(entry + 0x10u) =
        static_cast<f32>(*reinterpret_cast<const s16*>(info + 0x2Au));
    *reinterpret_cast<f32*>(entry + 0x14u) =
        static_cast<f32>(*reinterpret_cast<const s16*>(info + 0x2Cu));
    *reinterpret_cast<f32*>(entry + 0x18u) =
        static_cast<f32>(*reinterpret_cast<const s16*>(info + 0x2Eu));
    *reinterpret_cast<f32*>(entry + 0x1Cu) =
        static_cast<f32>(*reinterpret_cast<const s16*>(info + 0x30u));
    *reinterpret_cast<u32*>(entry + 0x20u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x34u) = 0u;
    if (type_val == 1) {
        *reinterpret_cast<void**>(entry + 0x2Cu) = engine_func_0021e070();
    }

    *reinterpret_cast<s32*>(mgr + 8u) += 1;
    *reinterpret_cast<s32*>(mgr + 4u) += 1;
    *reinterpret_cast<s32*>(mgr) = 1;
}

}  // namespace

// DECOMP_FUNC(0x001e3408, 1132)
extern "C" s32 engine_func_001e3408(s32 target_a, s32 target_b, u32 mode) {
    u8* const mgr = *reinterpret_cast<u8* const*>(0x00447E58u);
    switch (*reinterpret_cast<const s32*>(mgr)) {
        case 0:
            if (mode != 0u) {
                *reinterpret_cast<u32*>(mgr + 4u) = 0u;
                *reinterpret_cast<s32*>(mgr) = 1;
            } else {
                step_state0_1e3408(mgr, target_a, target_b);
            }
            return 0;
        case 1:
            return step_state1_1e3408(mgr, target_a, target_b, mode);
        case 2:
            step_state2_1e3408(mgr, target_a);
            return 0;
        default:
            return 0;
    }
}

extern "C" const f32* engine_func_002acbd8();
extern "C" s32 func_002a84ec(u8* dst, const u8* src);
extern "C" const f32* battle_func_002a7f04();

namespace {

inline void invert_mat4_2af0bc(const f32* m, f32* out) {
    const f32 a0 = m[0] * m[5] - m[1] * m[4];
    const f32 a1 = m[0] * m[6] - m[2] * m[4];
    const f32 a2 = m[0] * m[7] - m[3] * m[4];
    const f32 a3 = m[1] * m[6] - m[2] * m[5];
    const f32 a4 = m[1] * m[7] - m[3] * m[5];
    const f32 a5 = m[2] * m[7] - m[3] * m[6];

    const f32 b0 = m[8] * m[13] - m[9] * m[12];
    const f32 b1 = m[8] * m[14] - m[10] * m[12];
    const f32 b2 = m[8] * m[15] - m[11] * m[12];
    const f32 b3 = m[9] * m[14] - m[10] * m[13];
    const f32 b4 = m[9] * m[15] - m[11] * m[13];
    const f32 b5 = m[10] * m[15] - m[11] * m[14];

    const f32 det = a0 * b5 - a1 * b4 + a2 * b3 + a3 * b2 - a4 * b1 + a5 * b0;
    if (det == 0.0f) {
        const f32* const id = battle_func_002a7f04();
        for (u32 i = 0u; i < 16u; ++i) {
            out[i] = id[i];
        }
        return;
    }

    const f32 inv_det = 1.0f / det;
    out[0] = (m[5] * b5 - m[6] * b4 + m[7] * b3) * inv_det;
    out[1] = (-m[1] * b5 + m[2] * b4 - m[3] * b3) * inv_det;
    out[2] = (m[13] * a5 - m[14] * a4 + m[15] * a3) * inv_det;
    out[3] = (-m[9] * a5 + m[10] * a4 - m[11] * a3) * inv_det;
    out[4] = (-m[4] * b5 + m[6] * b2 - m[7] * b1) * inv_det;
    out[5] = (m[0] * b5 - m[2] * b2 + m[3] * b1) * inv_det;
    out[6] = (-m[12] * a5 + m[14] * a2 - m[15] * a1) * inv_det;
    out[7] = (m[8] * a5 - m[10] * a2 + m[11] * a1) * inv_det;
    out[8] = (m[4] * b4 - m[5] * b2 + m[7] * b0) * inv_det;
    out[9] = (-m[0] * b4 + m[1] * b2 - m[3] * b0) * inv_det;
    out[10] = (m[12] * a4 - m[13] * a2 + m[15] * a0) * inv_det;
    out[11] = (-m[8] * a4 + m[9] * a2 - m[11] * a0) * inv_det;
    out[12] = (-m[4] * b3 + m[5] * b1 - m[6] * b0) * inv_det;
    out[13] = (m[0] * b3 - m[1] * b1 + m[2] * b0) * inv_det;
    out[14] = (-m[12] * a3 + m[13] * a1 - m[14] * a0) * inv_det;
    out[15] = (m[8] * a3 - m[9] * a1 + m[10] * a0) * inv_det;
}

}  // namespace

// DECOMP_FUNC(0x002af0bc, 1132)
extern "C" void battle_func_002af0bc(u8* self) {
    u32 tmp[3];
    tmp[0] = *reinterpret_cast<const u32*>(self + 0x98u);
    tmp[1] = *reinterpret_cast<const u32*>(self + 0xA8u);
    tmp[2] = *reinterpret_cast<const u32*>(self + 0xB8u);

    void* const target = *reinterpret_cast<void* const*>(self + 0x0Cu);
    const void* arg2 = nullptr;
    if (target != nullptr) {
        using GetMatFn = const void* (*)(void*);
        arg2 = (*reinterpret_cast<GetMatFn* const*>(target))[5](target);
    } else {
        arg2 = engine_func_002acbd8();
    }

    void* const h1 = *reinterpret_cast<void* const*>(self + 0x258u);
    using BuildViewFn = void (*)(void*, u8*, const void*, const u32*);
    (*reinterpret_cast<BuildViewFn* const*>(h1))[3](h1, self + 0x148u, arg2, tmp);

    if (func_002a84ec(self + 0x178u, self + 0x148u) == 0) {
        const u32* const id = reinterpret_cast<const u32*>(engine_func_002acbd8());
        u32* const dst = reinterpret_cast<u32*>(self + 0x178u);
        for (u32 i = 0u; i < 12u; ++i) {
            dst[i] = id[i];
        }
    }

    void* const h2 = *reinterpret_cast<void* const*>(self + 0x260u);
    using BuildProjFn = void (*)(void*, u8*, u8*);
    (*reinterpret_cast<BuildProjFn* const*>(h2))[3](h2, self + 0x1A8u, self + 0x228u);

    invert_mat4_2af0bc(reinterpret_cast<const f32*>(self + 0x1A8u),
                       reinterpret_cast<f32*>(self + 0x1E8u));
}

extern "C" s32 script_vm_func_00258074(u32 elem);
extern "C" s32 script_vm_func_00258040(u32 elem);
extern "C" s32 script_vm_func_00269e34(u32 a1, u32 elem);
extern "C" s32 script_vm_func_00258020(u32 a1, u32 elem);
extern "C" void engine_func_002b67e0(char* dst, const char* src);
extern "C" u32 engine_func_002c3290(const char* str);

namespace {

inline void append_ailment_group_1f4480(char* out, const u8* list, u32 count, const char* suffix) {
    if (count == 0u) {
        return;
    }
    static const u32 kNameAddrs[5] = {
        0x00402648u, 0x00402658u, 0x00402664u, 0x00402670u, 0x0040267Cu,
    };
    char tmp[0x60];
    for (u32 i = 0u; i < count; ++i) {
        if (i != 0u) {
            engine_func_002b67e0(out, "\x81\x5E");
        }
        const u32 idx = static_cast<u32>(list[i]) - 11u;
        if (idx < 5u) {
            reinterpret_cast<void (*)(char*, const char*)>(ui_func_002be7fc)(
                tmp, reinterpret_cast<const char*>(kNameAddrs[idx]));
        }
        engine_func_002b67e0(out, tmp);
    }
    engine_func_002b67e0(out, suffix);
}

}  // namespace

// DECOMP_FUNC(0x001f4480, 1140)
extern "C" void engine_func_001f4480(u32 a0, u32 a1, u16 a2, char* out) {
    const u8* const elems = reinterpret_cast<const u8*>(0x00402548u);
    u8 null_list[8];
    u8 weak_list[8];
    u8 res_list[8];
    u32 null_cnt = 0u;
    u32 weak_cnt = 0u;
    u32 res_cnt = 0u;

    if (a0 != 0u) {
        for (u32 i = 0u; i < 5u; ++i) {
            const u8 e = elems[i];
            const s32 kind = script_vm_func_00258074(e);
            if (kind == 1) {
                null_list[null_cnt++] = e;
            } else if (kind == 2) {
                weak_list[weak_cnt++] = e;
            } else if (script_vm_func_00258040(e) < 0x64) {
                res_list[res_cnt++] = e;
            }
        }
    } else if (a1 != 0u) {
        for (u32 i = 0u; i < 5u; ++i) {
            const u8 e = elems[i];
            const s32 kind = script_vm_func_00269e34(a1, e);
            if (kind == 1) {
                null_list[null_cnt++] = e;
            } else if (kind == 2) {
                weak_list[weak_cnt++] = e;
            } else if (script_vm_func_00258020(a1, e) < 0x64) {
                res_list[res_cnt++] = e;
            }
        }
    } else {
        const u8* const rec = battle_func_002b087c(a2);
        for (u32 i = 0u; i < 5u; ++i) {
            const u8 e = elems[i];
            const u16 raw = *reinterpret_cast<const u16*>(rec + 0x24u + static_cast<u32>(e) * 2u);
            const u32 kind = raw >> 10u;
            if (kind == 1u) {
                null_list[null_cnt++] = e;
            } else if (kind == 2u) {
                weak_list[weak_cnt++] = e;
            } else if ((raw & 0x3FFu) < 0x64u) {
                res_list[res_cnt++] = e;
            }
        }
    }

    out[0] = '\0';
    append_ailment_group_1f4480(
        out, null_list, null_cnt,
        "\x81\x40\x82\x6D\x82\x95\x82\x8C\x82\x8C\x82\x89\x82\x86\x82\x99\x81\x40");
    append_ailment_group_1f4480(
        out, res_list, res_cnt,
        "\x81\x40\x82\x71\x82\x85\x82\x93\x82\x89\x82\x93\x82\x94\x82\x81\x82\x8E\x82\x83\x82\x85"
        "\x81\x40");
    append_ailment_group_1f4480(
        out, weak_list, weak_cnt,
        "\x81\x40\x82\x76\x82\x85\x82\x81\x82\x8B\x82\x8E\x82\x85\x82\x93\x82\x93\x81\x40");

    if ((null_cnt | res_cnt | weak_cnt) == 0u) {
        engine_func_002b67e0(
            out,
            "\x82\x6D\x82\x8F\x81\x40\x82\x60\x82\x89\x82\x8C\x82\x8D\x82\x85\x82\x8E\x82\x94\x81"
            "\x40\x82\x71\x82\x85\x82\x93\x82\x89\x82\x93\x82\x94\x82\x81\x82\x8E\x82\x83\x82\x85");
    }
    if (engine_func_002c3290(out) >= 0x5Du) {
        out[0x5Du] = '\0';
        out[0x5Eu] = '\0';
        out[0x5Fu] = '\0';
    }
}

extern "C" u32 battle_func_002564cc(void* sub);
extern "C" u8* battle_func_00256418(void* mgr, u32 idx, u32 a2);
extern "C" void* ui_func_00293c98();
extern "C" void battle_func_0022a53c(void* sub, u32 field, s32 val, s32 min_val, s32 max_val,
                                    u32 a5);
extern "C" void battle_func_0022a594(void* sub, u32 field, u32 val);
extern "C" s32 script_vm_func_002458d4(u16 id);
extern "C" void func_00245888(u16 id, u32 val);

namespace {

inline void sync_linked_stat_3c4cec(u8* unit, u32 off, s16 val) {
    for (u32 k = 0u; k < 3u; ++k) {
        u8* const sub = *reinterpret_cast<u8* const*>(unit + 0x278u + k * 4u);
        if (sub != nullptr) {
            *reinterpret_cast<s16*>(sub + off) = val;
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x003c4cec, 1140)
extern "C" void battle_func_003c4cec(u8* self, void* mgr) {
    void* const sub = *reinterpret_cast<void* const*>(self + 0x10u);
    const u32 cmd = battle_func_002564cc(sub);
    u8* unit = battle_func_00256418(mgr, *reinterpret_cast<const u32*>(self + 0x1Cu), 1u);
    s16* stats = (unit != nullptr) ? reinterpret_cast<s16*>(unit + 0x1B4u) : nullptr;

    switch (cmd) {
        case 0u: {
            const u32 sel = *battle_func_0022a5f8(sub, 0u);
            *reinterpret_cast<u32*>(self + 0x1Cu) = sel;
            unit = battle_func_00256418(ui_func_00293c98(), sel, 1u);
            if (unit == nullptr) {
                return;
            }
            stats = reinterpret_cast<s16*>(unit + 0x1B4u);
            static constexpr s32 kMin[9] = {1, 1, 0, 1, 1, 1, 1, 1, 1};
            static constexpr s32 kMax[9] = {9999, 9999, 9999, 9999, 999, 999, 999, 999, 999};
            for (u32 i = 0u; i < 9u; ++i) {
                battle_func_0022a53c(*reinterpret_cast<void* const*>(self + 0x10u), i + 1u, stats[i],
                                     kMin[i], kMax[i], 0u);
            }
            const u32 flags = *reinterpret_cast<const u32*>(unit);
            battle_func_0022a594(*reinterpret_cast<void* const*>(self + 0x10u), 10u,
                                 (flags & 0x1000u) >> 12u);
            battle_func_0022a594(*reinterpret_cast<void* const*>(self + 0x10u), 11u,
                                 (flags & 0x4000000u) >> 26u);
            const s32 v12 = ((flags & 0x10u) != 0u)
                                ? script_vm_func_002458d4(*reinterpret_cast<const u16*>(unit + 0xCEu))
                                : 0;
            battle_func_0022a53c(*reinterpret_cast<void* const*>(self + 0x10u), 12u, v12, 0, 9999,
                                 0u);
            return;
        }
        case 1u:
            if (stats != nullptr) {
                const s16 v = static_cast<s16>(*battle_func_0022a5f8(sub, 1u));
                stats[0] = v;
                sync_linked_stat_3c4cec(unit, 0x2Au, v);
            }
            return;
        case 3u:
            if (stats != nullptr) {
                const s16 v = static_cast<s16>(*battle_func_0022a5f8(sub, 3u));
                stats[2] = v;
                sync_linked_stat_3c4cec(unit, 0x2Cu, v);
            }
            return;
        case 2u:
        case 4u:
        case 5u:
        case 6u:
        case 7u:
        case 8u:
        case 9u:
            if (stats != nullptr) {
                stats[cmd - 1u] = static_cast<s16>(*battle_func_0022a5f8(sub, cmd));
            }
            return;
        case 10u:
            if (unit != nullptr) {
                if (battle_func_0022a5d8(sub, 10u) != 0) {
                    *reinterpret_cast<u32*>(unit) |= 0x1000u;
                } else {
                    *reinterpret_cast<u32*>(unit) &= ~0x1000u;
                }
            }
            return;
        case 11u:
            if (unit != nullptr) {
                if (battle_func_0022a5d8(sub, 11u) != 0) {
                    *reinterpret_cast<u32*>(unit) |= 0x4000000u;
                } else {
                    *reinterpret_cast<u32*>(unit) &= ~0x4000000u;
                }
            }
            return;
        case 12u:
            if (unit != nullptr && (*reinterpret_cast<const u32*>(unit) & 0x10u) != 0u) {
                func_00245888(*reinterpret_cast<const u16*>(unit + 0xCEu),
                              *battle_func_0022a5f8(sub, 12u));
            }
            return;
        default:
            return;
    }
}

extern "C" void engine_func_00234b30(u64* out, u8* a1, u8* a2);
extern "C" s32 engine_func_002a1578(const u64* status);
extern "C" void script_vm_func_003531ac(u8* req, u8* buf, u32 size);
extern "C" u32 script_vm_func_002345fc(u8* a0);
extern "C" u32 script_vm_func_002345f0(u8* a0);
extern "C" void script_vm_func_002344c4(u8* out64, u32 idx, u32 a2, u32 a3);
extern "C" void script_vm_func_0023a330(u8* dst, const char* fmt, const char* str);
extern "C" void aocApplication_func_0038b384(u8* shop);
extern "C" void engine_func_0035307c(u64* out, u32 a1, u32 a2, u32 a3, u8* req);
extern "C" u32 script_vm_func_002344b4(u32 a0);
extern "C" u32 script_vm_func_003df598(u32 a0);
extern "C" void engine_func_003533ec(u64* out, u8* a1, u32* pair);
extern "C" void script_vm_func_00234b08(u8* a0);
extern "C" u32 script_vm_func_0025461c(const u32* pair);
extern "C" u32 script_vm_func_002545c4(const u32* pair);
extern "C" u32 script_vm_func_0025456c(const u32* pair);
extern "C" u32 script_vm_func_002a8730(u32 a0, u32 a1, u32 a2);
extern "C" s32 script_vm_func_0038c43c(u8* self);
extern "C" void engine_func_00234368(u64* out, u8* shop);

namespace {

inline bool check_status_38cdf4(u8* self, u64 status) {
    *reinterpret_cast<u64*>(self + 0x0Cu) = status;
    return engine_func_002a1578(reinterpret_cast<const u64*>(self + 0x0Cu)) < 0;
}

inline void fill_sale_block_38cdf4(u8* shop, u32 idx, u32 dst_off) {
    const u32 a = script_vm_func_002345fc(shop + 0x28u);
    const u32 b = script_vm_func_002345f0(shop + 0x28u);
    u32 tmp[16];
    script_vm_func_002344c4(reinterpret_cast<u8*>(tmp), idx, b, a);
    u32* const dst = reinterpret_cast<u32*>(shop + dst_off);
    for (u32 i = 0u; i < 16u; ++i) {
        dst[i] = tmp[i];
    }
}

}  // namespace

// DECOMP_FUNC(0x0038cdf4, 1144)
extern "C" void script_vm_func_0038cdf4(u8* self) {
    u8* const shop = *reinterpret_cast<u8* const*>(0x00432FC8u);
    u64 status = 0u;

    engine_func_00234b30(&status, shop + 0x28u, shop + 0x18u);
    if (check_status_38cdf4(self, status)) {
        return;
    }

    u8 buf_400[0x400];
    u8 req[0x38];
    script_vm_func_003531ac(req, buf_400, 0x400u);
    req[0x28u] = 1u;

    fill_sale_block_38cdf4(shop, 0u, 0x368u);
    fill_sale_block_38cdf4(shop, 2u, 0x3A8u);
    fill_sale_block_38cdf4(shop, 3u, 0x3E8u);
    fill_sale_block_38cdf4(shop, 5u, 0x428u);

    static const char* const kFields[5] = {
        "SET_SALE_INDEX", "SET_SALE_NEW", "SET_SALE_PRICE", "SET_SALE_ECARD", "SET_SALE_CHANGE",
    };
    for (u32 i = 0u; i < 5u; ++i) {
        script_vm_func_0023a330(shop + 0x468u + i * 0x40u, "%s", kFields[i]);
    }

    *reinterpret_cast<u8**>(req) = shop + 0x368u;
    *reinterpret_cast<u32*>(req + 4u) = 9u;
    const u32 extra = *reinterpret_cast<const u32*>(shop + 0x364u);
    if (extra != 0u) {
        *reinterpret_cast<u8**>(req + 8u) = shop + 0xE3u;
        *reinterpret_cast<u32*>(req + 0x0Cu) = extra;
    }

    aocApplication_func_0038b384(shop);

    char sort_buf[0xC0];
    reinterpret_cast<void (*)(char*, const char*)>(ui_func_002be7fc)(sort_buf, "ascending");
    reinterpret_cast<void (*)(char*, const char*)>(ui_func_002be7fc)(sort_buf + 0x40u,
                                                                     "SET_SALE_INDEX");
    reinterpret_cast<void (*)(char*, const char*)>(ui_func_002be7fc)(sort_buf + 0x80u, "integer");
    *reinterpret_cast<char**>(req + 0x18u) = sort_buf;

    for (;;) {
        engine_func_0035307c(&status, *reinterpret_cast<const u32*>(shop + 0x5A8u),
                             *reinterpret_cast<const u32*>(shop + 0x684u), 0x40u, req);
        if (check_status_38cdf4(self, status)) {
            script_vm_func_00234b08(shop + 0x28u);
            return;
        }
        if (script_vm_func_002344b4(*reinterpret_cast<const u32*>(shop + 0x5A8u)) >
                *reinterpret_cast<const u32*>(shop + 0x684u) ||
            script_vm_func_002344b4(*reinterpret_cast<const u32*>(shop + 0x5A8u)) == 0u) {
            break;
        }
        const u32 cur = script_vm_func_002344b4(*reinterpret_cast<const u32*>(shop + 0x5A8u));
        *reinterpret_cast<u32*>(shop + 0x684u) = ((cur + 0x3Fu) >> 6u) - 1u;
        *reinterpret_cast<u32*>(shop + 0x684u) <<= 6u;
    }

    *reinterpret_cast<u32*>(shop + 0x67Cu) =
        script_vm_func_003df598(*reinterpret_cast<const u32*>(shop + 0x5A8u));
    *reinterpret_cast<u32*>(shop + 0x680u) =
        script_vm_func_002344b4(*reinterpret_cast<const u32*>(shop + 0x5A8u));
    *reinterpret_cast<u32*>(shop + 0x680u) =
        script_vm_func_002344b4(*reinterpret_cast<const u32*>(shop + 0x5A8u));

    u32 pair[2] = {0u, 0u};
    engine_func_003533ec(&status, shop + 0x84u, pair);
    if (check_status_38cdf4(self, status)) {
        script_vm_func_00234b08(shop + 0x28u);
        return;
    }

    const u32 p0 = script_vm_func_0025461c(pair);
    const u32 p1 = script_vm_func_002545c4(pair);
    const u32 p2 = script_vm_func_0025456c(pair);
    *reinterpret_cast<u32*>(self + 0x18u) = script_vm_func_002a8730(p2, p1, p0);

    const s32 res = script_vm_func_0038c43c(self);
    script_vm_func_00234b08(shop + 0x28u);
    if (res >= 0) {
        engine_func_00234368(&status, shop);
        check_status_38cdf4(self, status);
    }
}

// DECOMP_FUNC(0x003c42d4, 1144)
extern "C" void battle_func_003c42d4(u8* ctx, u8* target) {
    struct BitCase3c42d4 {
        u32 offset;
        u32 mask;
    };
    static const BitCase3c42d4 kBitCases[29] = {
        {0x44A8u, 0x00000004u}, {0x44A8u, 0x00000008u}, {0x44A8u, 0x00000010u},
        {0x44A8u, 0x00000020u}, {0u, 0u},                  {0x44A8u, 0x00000040u},
        {0x44A8u, 0x00000080u}, {0x44A8u, 0x00000100u}, {0x44A8u, 0x00000200u},
        {0x44A8u, 0x00000400u}, {0x44A8u, 0x00000800u}, {0u, 0u},
        {0u, 0u},               {0x44A8u, 0x00020000u}, {0x44A8u, 0x00400000u},
        {0x44A8u, 0x00800000u}, {0x44A8u, 0x01000000u}, {0x44A8u, 0x02000000u},
        {0x44A8u, 0x04000000u}, {0x44A8u, 0x08000000u}, {0x44A8u, 0x10000000u},
        {0x44A8u, 0x20000000u}, {0x44ACu, 0x00000001u}, {0x44ACu, 0x00000002u},
        {0u, 0u},               {0x44ACu, 0x00000004u}, {0u, 0u},
        {0u, 0u},               {0x44ACu, 0x00000040u},
    };

    void* const sub = *reinterpret_cast<void* const*>(ctx + 0x10u);
    const u32 cmd = battle_func_002564cc(sub);
    if (cmd >= 29u) {
        return;
    }

    switch (cmd) {
        case 4u:
            *reinterpret_cast<u32*>(target + 0x4A50u) = *battle_func_0022a5f8(sub, cmd);
            return;
        case 11u:
            *reinterpret_cast<u32*>(target + 0x49C8u) = *battle_func_0022a5f8(sub, cmd);
            return;
        case 12u: {
            const u32 val = *battle_func_0022a5f8(sub, cmd);
            *const_cast<u32*>(reinterpret_cast<const u32*>(camp_func_002a8a08())) = val;
            return;
        }
        case 24u:
            *reinterpret_cast<u32*>(target + 0x2F2Cu) = *battle_func_0022a5f8(sub, cmd);
            return;
        case 26u:
            *reinterpret_cast<u32*>(target + 0x2F34u) = *battle_func_0022a5f8(sub, cmd);
            return;
        case 27u:
            *reinterpret_cast<u32*>(0x00439AD4u) = *battle_func_0022a5f8(sub, cmd);
            return;
        default: {
            const BitCase3c42d4 bc = kBitCases[cmd];
            u32* const flags = reinterpret_cast<u32*>(target + bc.offset);
            if (battle_func_0022a5d8(sub, cmd) != 0) {
                *flags |= bc.mask;
            } else {
                *flags &= ~bc.mask;
            }
            return;
        }
    }
}

extern "C" void script_vm_func_00354d28(u8* obj, u32 a1, u8* buf, u32 size);
extern "C" void engine_func_00354c30(u64* out, u8* obj, u8* a2);
extern "C" void script_vm_func_00354d4c(u8* obj);
extern "C" void script_vm_func_00353124(u8* req, u8* buf, u32 size);
extern "C" void engine_func_0035495c(u8* out_hdr, u8* obj);
extern "C" void aocApplication_func_0038b510(u8* shop);
extern "C" void engine_func_003528d4(u64* out, u32 a1, u32 a2, u32 a3, u8* req);
extern "C" u32 script_vm_func_003df578(u32 a0);
extern "C" u32 script_vm_func_003df588(u32 a0);
extern "C" s32 script_vm_func_0038d7b0(u8* self);

// DECOMP_FUNC(0x0038de60, 1156)
extern "C" void script_vm_func_0038de60(u8* self) {
    u8* const shop = *reinterpret_cast<u8* const*>(0x00432FC8u);
    u64 status = 0u;

    engine_func_00234b30(&status, shop + 0x28u, shop + 0x18u);
    if (check_status_38cdf4(self, status)) {
        return;
    }

    u8 buf_400_a[0x400];
    u8 obj[0x10];
    script_vm_func_00354d28(obj, *reinterpret_cast<const u32*>(shop + 0x80u), buf_400_a, 0x400u);
    engine_func_00354c30(&status, obj, shop + 0x694u);
    if (check_status_38cdf4(self, status)) {
        script_vm_func_00234b08(shop + 0x28u);
        script_vm_func_00354d4c(obj);
        return;
    }

    u8 buf_400_b[0x400];
    u8 req[0x38];
    script_vm_func_00353124(req, buf_400_b, 0x400u);

    u32 hdr[16];
    u32 hdr_copy[16];
    engine_func_0035495c(reinterpret_cast<u8*>(hdr), obj);
    for (u32 i = 0u; i < 16u; ++i) {
        hdr_copy[i] = hdr[i];
    }
    *reinterpret_cast<u32**>(req + 0x1Cu) = hdr_copy;

    fill_sale_block_38cdf4(shop, 0u, 0x368u);
    fill_sale_block_38cdf4(shop, 2u, 0x3A8u);
    fill_sale_block_38cdf4(shop, 3u, 0x3E8u);
    fill_sale_block_38cdf4(shop, 5u, 0x428u);

    static const char* const kFields[5] = {
        "SET_SALE_INDEX", "SET_SALE_NEW", "SET_SALE_PRICE", "SET_SALE_ECARD", "SET_SALE_CHANGE",
    };
    for (u32 i = 0u; i < 5u; ++i) {
        script_vm_func_0023a330(shop + 0x468u + i * 0x40u, "%s", kFields[i]);
    }

    *reinterpret_cast<u8**>(req) = shop + 0x368u;
    *reinterpret_cast<u32*>(req + 4u) = 9u;
    const u32 extra = *reinterpret_cast<const u32*>(shop + 0x364u);
    if (extra != 0u) {
        *reinterpret_cast<u8**>(req + 8u) = shop + 0xE3u;
        *reinterpret_cast<u32*>(req + 0x0Cu) = extra;
    }

    aocApplication_func_0038b510(shop);

    engine_func_003528d4(&status, *reinterpret_cast<const u32*>(shop + 0x5B0u),
                         *reinterpret_cast<const u32*>(shop + 0x684u), 0x40u, req);
    if (check_status_38cdf4(self, status)) {
        script_vm_func_00234b08(shop + 0x28u);
        script_vm_func_00354d4c(obj);
        return;
    }

    *reinterpret_cast<u32*>(shop + 0x68Cu) =
        script_vm_func_003df578(*reinterpret_cast<const u32*>(shop + 0x5B0u));
    *reinterpret_cast<u32*>(shop + 0x690u) =
        script_vm_func_003df588(*reinterpret_cast<const u32*>(shop + 0x5B0u));

    u32 pair[2] = {0u, 0u};
    engine_func_003533ec(&status, shop + 0x84u, pair);
    if (check_status_38cdf4(self, status)) {
        script_vm_func_00234b08(shop + 0x28u);
        script_vm_func_00354d4c(obj);
        return;
    }

    const u32 p0 = script_vm_func_0025461c(pair);
    const u32 p1 = script_vm_func_002545c4(pair);
    const u32 p2 = script_vm_func_0025456c(pair);
    *reinterpret_cast<u32*>(self + 0x18u) = script_vm_func_002a8730(p2, p1, p0);

    const s32 res = script_vm_func_0038d7b0(self);
    script_vm_func_00234b08(shop + 0x28u);
    if (res >= 0) {
        engine_func_00234368(&status, shop);
        check_status_38cdf4(self, status);
    }
    script_vm_func_00354d4c(obj);
}

namespace {

inline void poll_task_38e80c(u8* self, u32* st) {
    void* const obj = *reinterpret_cast<void* const*>(self + 0x208u);
    void* const* const vtbl = *reinterpret_cast<void* const* const*>(obj);
    using GetResultFn = void (*)(u32*, void*);
    reinterpret_cast<GetResultFn>(vtbl[3])(st, obj);
}

inline void destroy_task_38e80c(u8* self, bool clear_ptr) {
    void* const obj = *reinterpret_cast<void* const*>(self + 0x208u);
    if (obj != nullptr) {
        void* const* const vtbl = *reinterpret_cast<void* const* const*>(obj);
        using DtorFn = void (*)(void*);
        reinterpret_cast<DtorFn>(vtbl[1])(obj);
        if (clear_ptr) {
            *reinterpret_cast<void**>(self + 0x208u) = nullptr;
        }
    }
}

inline void handle_task_error_38e80c(u8* self, const u32* st, bool check_fg) {
    battle_func_00233f0c(self);
    if (check_fg) {
        const u8 code = *reinterpret_cast<const u8*>(st);
        if (code == 0x66u) {
            u32 arg[5];
            for (u32 i = 0u; i < 5u; ++i) {
                arg[i] = st[i];
            }
            func_002342b8(self, arg);
            return;
        }
        if (code == 0x67u) {
            *reinterpret_cast<u32*>(self + 8u) = 7u;
            *reinterpret_cast<u32*>(self + 0x0Cu) = 3u;
            return;
        }
    }
    *reinterpret_cast<u32*>(self + 8u) = 0x270Fu;
    u32* const dst = reinterpret_cast<u32*>(self + 0x210u);
    for (u32 i = 0u; i < 5u; ++i) {
        dst[i] = st[i];
    }
}

}  // namespace

// DECOMP_FUNC(0x0038e80c, 1172)
extern "C" void engine_func_0038e80c(u8* self) {
    u32 st[5];
    engine_func_00234278(st);
    u8* const shop = *reinterpret_cast<u8* const*>(0x00432FC8u);
    const s32 state = *reinterpret_cast<const s32*>(self + 8u);

    switch (state) {
        case 0:
            if (ui_func_0026b7cc() != 0 && (*reinterpret_cast<const u32*>(self) & 0x200u) != 0u) {
                *reinterpret_cast<void**>(self + 0x208u) = engine_func_00234160(self + 0x20Cu, 0u);
                *reinterpret_cast<u32*>(self + 8u) = 1u;
            }
            return;
        case 1:
            if ((*reinterpret_cast<const u32*>(self) & 0x200u) == 0u) {
                return;
            }
            poll_task_38e80c(self, st);
            if (camp_func_0027ec84(st) != 0) {
                *reinterpret_cast<u32*>(self + 8u) = 2u;
                return;
            }
            if (engine_func_002a17c0(st) != 0) {
                handle_task_error_38e80c(self, st, true);
            }
            return;
        case 2:
            destroy_task_38e80c(self, false);
            *reinterpret_cast<void**>(self + 0x208u) = engine_func_00234160(self + 0x20Cu, 6u);
            *reinterpret_cast<u32*>(self + 8u) = 3u;
            engine_func_00233f4c(self, 1u);
            return;
        case 3:
            poll_task_38e80c(self, st);
            if (camp_func_0027ec84(st) != 0) {
                destroy_task_38e80c(self, false);
                engine_func_00233f4c(self, 0u);
                *reinterpret_cast<void**>(self + 0x208u) = engine_func_00234160(self + 0x20Cu, 0u);
                *reinterpret_cast<u32*>(self + 8u) = 4u;
            } else if (engine_func_002a17c0(st) != 0) {
                handle_task_error_38e80c(self, st, false);
            }
            return;
        case 4:
            if ((*reinterpret_cast<const u32*>(self) & 0x200u) == 0u) {
                return;
            }
            poll_task_38e80c(self, st);
            if (camp_func_0027ec84(st) != 0) {
                *reinterpret_cast<u32*>(self + 8u) = 5u;
                engine_func_00233f4c(self, 1u);
            } else if (engine_func_002a17c0(st) != 0) {
                handle_task_error_38e80c(self, st, true);
            }
            return;
        case 5: {
            destroy_task_38e80c(self, false);
            u8* const task = static_cast<u8*>(engine_func_00234160(self + 0x20Cu, 7u));
            *reinterpret_cast<u8**>(self + 0x208u) = task;
            const u8* const sub = *reinterpret_cast<const u8* const*>(shop + 0x688u);
            *reinterpret_cast<u32*>(task + 0x14u) = *reinterpret_cast<const u16*>(sub + 0x9AAu);
            *reinterpret_cast<u32*>(self + 8u) = 6u;
            return;
        }
        case 6:
            poll_task_38e80c(self, st);
            if (camp_func_0027ec84(st) != 0) {
                *reinterpret_cast<u32*>(self + 4u) = 0xAu;
                *reinterpret_cast<u32*>(self + 8u) = 0u;
                destroy_task_38e80c(self, true);
                u32* const cleared = reinterpret_cast<u32*>(shop + 0x694u);
                for (u32 i = 0u; i < 16u; ++i) {
                    cleared[i] = 0u;
                }
                engine_func_002c4b30(shop + 0x6D4u, 0x80u);
            } else if (engine_func_002a17c0(st) != 0) {
                handle_task_error_38e80c(self, st, true);
            }
            return;
        case 7: {
            const s32 cnt = *reinterpret_cast<const s32*>(self + 0x0Cu) - 1;
            *reinterpret_cast<s32*>(self + 0x0Cu) = cnt;
            if (cnt > 0) {
                return;
            }
            *reinterpret_cast<u32*>(self + 4u) = 6u;
            *reinterpret_cast<u32*>(self + 8u) = 0u;
            destroy_task_38e80c(self, true);
            camp_func_00233ac0(self, 2, 1u);
            return;
        }
        case 0x270F:
            engine_func_00234004(self, 0x0Eu, 6u);
            if (*reinterpret_cast<const u32*>(self + 4u) == 6u) {
                camp_func_00233ac0(self, 2, 1u);
            }
            return;
        default:
            return;
    }
}

extern "C" void ui_func_002acd38(void* dst, const void* src, u32 size);
extern "C" u8* engine_func_002b5498(u8* obj, void* alloc, const u8* desc, u32 a2);
extern "C" s32 engine_func_002af604(const void* a, const void* b);

namespace {

inline void* vtbl_alloc_12c97c(void* alloc, u32 size, u32 align) {
    void* const* const vtbl = *reinterpret_cast<void* const* const*>(alloc);
    using AllocFn = void* (*)(void*, u32, u32);
    return reinterpret_cast<AllocFn>(vtbl[2])(alloc, size, align);
}

inline void vtbl_free_12c97c(void* alloc, void* ptr) {
    void* const* const vtbl = *reinterpret_cast<void* const* const*>(alloc);
    using FreeFn = void (*)(void*, void*);
    reinterpret_cast<FreeFn>(vtbl[3])(alloc, ptr);
}

inline u32 ext_size_12c97c(u32 tag) {
    switch (tag) {
        case 0x80000000u:
            return 0x1Cu;
        case 0x40000000u:
        case 0x04000000u:
            return 0x28u;
        case 0x20000000u:
            return 0x24u;
        case 0x10000000u:
            return 0x08u;
        case 0x08000000u:
            return 0x18u;
        default:
            return 0u;
    }
}

inline void attach_child_12c97c(u8* parent, u8* obj) {
    if (parent == nullptr) {
        return;
    }
    const void* const p_link = *reinterpret_cast<const void* const*>(parent + 0x0Cu);
    if (p_link != nullptr && (p_link == obj || engine_func_002af604(p_link, obj) != 0)) {
        return;
    }
    if (*reinterpret_cast<const void* const*>(obj + 0x0Cu) != nullptr) {
        return;
    }

    u8** begin = *reinterpret_cast<u8***>(parent + 0x18u);
    u8** end = *reinterpret_cast<u8***>(parent + 0x1Cu);
    const u32 cap_flags = *reinterpret_cast<const u32*>(parent + 0x20u);
    const s32 count = end - begin;
    const s32 cap = static_cast<s32>(cap_flags & 0x3FFFFFFFu);

    bool ok = true;
    if (cap <= count) {
        const s32 new_cap = (cap != 0) ? (cap << 1) : 1;
        if (cap < new_cap) {
            void* const vec_alloc = *reinterpret_cast<void* const*>(parent + 0x14u);
            if (vec_alloc == nullptr || (cap_flags & 0xC0000000u) != 0x40000000u) {
                ok = false;
            } else {
                u8** const new_buf = static_cast<u8**>(
                    vtbl_alloc_12c97c(vec_alloc, static_cast<u32>(new_cap) * 4u, 0x20u));
                u8** dst = new_buf;
                for (u8** src = begin; src != end; ++src, ++dst) {
                    if (dst != nullptr) {
                        *dst = *src;
                    }
                }
                const s32 cur_count = *reinterpret_cast<u8***>(parent + 0x1Cu) -
                                      *reinterpret_cast<u8***>(parent + 0x18u);
                if (*reinterpret_cast<void**>(parent + 0x18u) != nullptr) {
                    vtbl_free_12c97c(vec_alloc, *reinterpret_cast<void**>(parent + 0x18u));
                }
                *reinterpret_cast<u8***>(parent + 0x1Cu) = new_buf + cur_count;
                *reinterpret_cast<u8***>(parent + 0x18u) = new_buf;
                *reinterpret_cast<u32*>(parent + 0x20u) =
                    (cap_flags & 0xC0000000u) | static_cast<u32>(new_cap);
            }
        }
    }

    if (ok) {
        u8** const cur_end = *reinterpret_cast<u8***>(parent + 0x1Cu);
        if (cur_end != nullptr) {
            *cur_end = obj;
        }
        *reinterpret_cast<u8***>(parent + 0x1Cu) = cur_end + 1;
        *reinterpret_cast<u32*>(obj + 0x0Cu) = *reinterpret_cast<const u32*>(parent + 0x10u);
    }
}

}  // namespace

// DECOMP_FUNC(0x0012c97c, 1184)
extern "C" void* ui_func_0012c97c(u8* parent, const u8* desc, u32 a2, void* alloc) {
    const u8* valid_desc = nullptr;
    if (desc != nullptr && (*reinterpret_cast<const u32*>(desc) & 0x40000006u) == 0x40000006u) {
        valid_desc = desc;
    }

    void* block_c0 = nullptr;
    if (valid_desc[0xC0u] != 0u) {
        block_c0 = vtbl_alloc_12c97c(alloc, 0x20u, 4u);
        if (block_c0 == nullptr) {
            return nullptr;
        }
        ui_func_002acd38(block_c0, valid_desc + 0xC0u, 0x20u);
    }

    void* ext_block = nullptr;
    const u32 ext_off = *reinterpret_cast<const u32*>(valid_desc + 0xBCu);
    const u8* const ext = (ext_off != 0u) ? (valid_desc + 0xBCu + ext_off) : nullptr;
    if (ext != nullptr && ext[4] != 0u) {
        const u32 sz = ext_size_12c97c(*reinterpret_cast<const u32*>(ext));
        if (sz != 0u) {
            ext_block = vtbl_alloc_12c97c(alloc, sz, 4u);
        }
        if (ext_block == nullptr) {
            if (block_c0 != nullptr) {
                vtbl_free_12c97c(alloc, block_c0);
            }
            return nullptr;
        }
        ui_func_002acd38(ext_block, ext, sz);
    }

    u8* obj = static_cast<u8*>(vtbl_alloc_12c97c(alloc, 0x188u, 4u));
    if (obj == nullptr) {
        if (block_c0 != nullptr) {
            vtbl_free_12c97c(alloc, block_c0);
        }
        if (ext_block != nullptr) {
            vtbl_free_12c97c(alloc, ext_block);
        }
        return nullptr;
    }

    obj = engine_func_002b5498(obj, alloc, valid_desc, a2);
    *reinterpret_cast<u32*>(obj + 0x000u) = 0x00420F90u;
    *reinterpret_cast<u8*>(obj + 0x148u) = 1u;
    *reinterpret_cast<u32*>(obj + 0x14Cu) = 0x00000000u;
    *reinterpret_cast<u32*>(obj + 0x150u) = 0u;
    *reinterpret_cast<u32*>(obj + 0x154u) = 0u;
    *reinterpret_cast<u32*>(obj + 0x158u) = 0u;
    *reinterpret_cast<u32*>(obj + 0x15Cu) = 0x00421CA0u;
    *reinterpret_cast<u32*>(obj + 0x160u) = 0x00421CD4u;
    *reinterpret_cast<u32*>(obj + 0x164u) = 0x00000000u;
    *reinterpret_cast<u32*>(obj + 0x168u) = 0x00000000u;
    *reinterpret_cast<u32*>(obj + 0x16Cu) = 0x3F800000u;
    *reinterpret_cast<u32*>(obj + 0x170u) = 0x00000000u;
    *reinterpret_cast<u32*>(obj + 0x174u) = 0x4B7FFFFFu;
    *reinterpret_cast<u32*>(obj + 0x178u) = 0x00151404u;
    *reinterpret_cast<u32*>(obj + 0x17Cu) = 0u;
    *reinterpret_cast<void**>(obj + 0x180u) = block_c0;
    *reinterpret_cast<void**>(obj + 0x184u) = ext_block;

    void* const* const obj_vtbl = *reinterpret_cast<void* const* const*>(obj);
    using InitFn = s32 (*)(u8*, void*);
    if (reinterpret_cast<InitFn>(obj_vtbl[9])(obj, alloc) < 0) {
        using DtorFn = void (*)(u8*);
        reinterpret_cast<DtorFn>(obj_vtbl[0])(obj);
        vtbl_free_12c97c(*reinterpret_cast<void* const*>(obj + 4u), obj);
        return nullptr;
    }

    attach_child_12c97c(parent, obj);
    return obj;
}

extern "C" s32 ui_func_002b0788(s16 bit);
extern "C" void func_002be4dc(s32 color);
extern "C" void ui_func_002b6a98(s32 a0, s32 x, s32 y, u32 a3, u32 a4);
extern "C" void engine_func_002be16c(u32 a0, s32 x, s32 y, u32 a3, u32 a4, u32 a5,
                                     const char* fmt, s32 val);
extern "C" void ui_func_003b6fc4(u8* a0, s32 idx, s32 x, s32 y);

namespace {

inline void set_color_3b67c4(s32 color) {
    s32* const slot = reinterpret_cast<s32*>(0x0044DC38u + 4u);
    if (*slot != color) {
        func_002be4dc(color);
        *slot = color;
    }
}

}  // namespace

// DECOMP_FUNC(0x003b67c4, 1208)
extern "C" void ui_func_003b67c4(u8* a0, u32 mode, s32 idx, u32 a3, s32 x_off, s32 y_off,
                                 u32 w_bits, u32 flag, s32 val7, s32 val10) {
    const u8* const demon = camp_func_002a89e4(idx);
    const u8* const layout = camp_func_002bf6d0(0x28u, a3 + 0x68u);
    const s32 bx = *reinterpret_cast<const s16*>(layout + 8u) + x_off;
    const s32 by = *reinterpret_cast<const s16*>(layout + 10u) + y_off;

    switch (mode) {
        case 0u:
            ui_func_002bf460(2u, 0x28u, 0x56u, bx, by, 0x65u);
            return;
        case 1u:
            if (val7 > 0 || static_cast<s32>(demon[0x48u]) > val10) {
                ui_func_002bf460(2u, 0x28u, 0x58u, bx, by, 0x6Au);
                ui_func_002bf460(2u, 0x28u, 0x5Au, bx, by, 0x6Fu);
            } else {
                ui_func_002bf460(2u, 0x28u, 0x57u, bx, by, 0x6Au);
                ui_func_002bf460(2u, 0x28u, 0x59u, bx, by, 0x6Fu);
            }
            return;
        case 2u: {
            const s32 target = *reinterpret_cast<const s32*>(a0 + 0xD5E0u + idx * 4);
            const u16 mask = (idx < 0)
                                 ? *reinterpret_cast<const u16*>(script_vm_func_002b66ec() + 0x72u)
                                 : *reinterpret_cast<const u16*>(camp_func_002a89e4(idx) + 0x44u);
            s32 color = -1;
            s32 cnt = 0;
            for (s32 bit = 1; bit < 0x0B; ++bit) {
                if ((mask & (1u << bit)) != 0u) {
                    if (cnt == target) {
                        color = ui_func_002b0788(static_cast<s16>(bit));
                        break;
                    }
                    ++cnt;
                }
            }
            set_color_3b67c4(color);
            const u8* const g0 = *reinterpret_cast<const u8* const*>(0x0044DC38u);
            const s32 gx = *reinterpret_cast<const s16*>(g0 + 8u) + bx;
            const s32 gy = *reinterpret_cast<const s16*>(g0 + 10u) + by;
            ui_func_002b6a98(*reinterpret_cast<const s16*>(demon + 0x46u), gx, gy, 0x6Au, 0u);
            return;
        }
        case 3u:
            ui_func_002bf460(2u, 0x28u, 0x5Bu, bx, by, 0x6Fu);
            ui_func_002bf460(2u, 0x28u, 0x5Cu, bx, by, 0x6Fu);
            ui_func_002bf460(2u, 0x28u, 0x5Du, bx, by, 0x74u);
            ui_func_002bf460(2u, 0x28u, 0x5Eu, bx, by, 0x79u);
            return;
        case 4u: {
            const s32 color = (val7 > 0 || static_cast<s32>(demon[0x48u]) > val10) ? 0xFF : -1;
            set_color_3b67c4(color);
            const u8* const g0 = *reinterpret_cast<const u8* const*>(0x0044DC38u);
            const s32 gx = *reinterpret_cast<const s16*>(g0 + 8u) + bx;
            const s32 gy = *reinterpret_cast<const s16*>(g0 + 10u) + by;
            engine_func_002be16c(6u, gx, gy, 1u, 2u, 0x7Eu, "%d",
                                 static_cast<s32>(demon[0x48u]) + val7);
            return;
        }
        case 5u:
            ui_func_003b6fc4(a0, idx, bx, by);
            return;
        case 6u:
            if (flag != 0u) {
                ui_func_002bf460(2u, 0x28u, 0x60u, bx, by, 0x83u);
            } else {
                const u8* const g0 = *reinterpret_cast<const u8* const*>(0x0044DC38u);
                const u8* const g0_c = *reinterpret_cast<const u8* const*>(g0 + 0x0Cu);
                const s32 h = *reinterpret_cast<const s16*>(g0_c + 2u);
                func_002b0908(2u, 0x28u, 0x5Fu, bx, static_cast<u32>(by), w_bits, h, 0x83u);
            }
            return;
        case 7u:
            if (flag == 0u) {
                return;
            }
            if (val7 < 8) {
                ui_func_002bf710(static_cast<f32>(val7) * 0.125f);
            }
            ui_func_002bf460(2u, 0x28u, 0x61u, bx, by, 0x88u);
            ui_func_002bf460(2u, 0x28u, 0x61u, bx, by, 0x89u);
            return;
        default:
            return;
    }
}

extern "C" u32 script_vm_func_00152790(s32 idx);
extern "C" u8* script_vm_func_002a44f8(s32 idx);
extern "C" u8* script_vm_func_002a4518(s32 idx);
extern "C" u32 engine_func_002af528(u8* vec, u32 new_cap);
extern "C" u8* script_vm_func_002a4508(s32 idx);
extern "C" void engine_func_002c2b34(u8* obj, u32 val);
extern "C" void script_vm_func_001db538(s32 idx);
extern "C" u32 func_003948d0(u32 a0, u8* a1, u32 a2, u32 a3);

namespace {

inline void attach_node_2a0790(u8* parent, u8* child) {
    if (child == nullptr) {
        return;
    }
    const void* const p_link = *reinterpret_cast<const void* const*>(parent + 0x0Cu);
    if (p_link != nullptr && (p_link == child || engine_func_002af604(p_link, child) != 0)) {
        return;
    }
    if (*reinterpret_cast<const void* const*>(child + 0x0Cu) != nullptr) {
        return;
    }

    u8* const vec = parent + 0x14u;
    u8** const begin = *reinterpret_cast<u8***>(parent + 0x18u);
    u8** const end = *reinterpret_cast<u8***>(parent + 0x1Cu);
    const u32 cap = *reinterpret_cast<const u32*>(parent + 0x20u) & 0x3FFFFFFFu;
    u32 ok = 1u;
    if (static_cast<s32>(cap) <= (end - begin)) {
        const u32 new_cap = (cap != 0u) ? (cap << 1) : 1u;
        ok = engine_func_002af528(vec, new_cap);
        if (ok == 0u) {
            return;
        }
    }

    u8** const cur_end = *reinterpret_cast<u8***>(parent + 0x1Cu);
    if (cur_end != nullptr) {
        *cur_end = child;
    }
    *reinterpret_cast<u8***>(parent + 0x1Cu) = cur_end + 1;
    if (ok != 0u) {
        *reinterpret_cast<u32*>(child + 0x0Cu) = *reinterpret_cast<const u32*>(parent + 0x10u);
    }
}

}  // namespace

// DECOMP_FUNC(0x002a0790, 1220)
extern "C" u32 script_vm_func_002a0790(s32 idx) {
    const u32 v1 = script_vm_func_00152790(idx);
    u8* const v2 = script_vm_func_002a44f8(idx);
    const u32* const* const p4 = *reinterpret_cast<const u32* const* const*>(v2 + 4u);
    const u32 v3 = *p4[0x4Cu / 4u];
    u8* const v2b = script_vm_func_002a44f8(idx);
    u8* const parent5 = script_vm_func_002a4518(idx);

    const u32 stride = static_cast<u32>(idx) * 0x284u;
    u8* const* const a0 = reinterpret_cast<u8* const*>(0x004D9880u + 0x264u + stride);
    u8* const* const a1 = reinterpret_cast<u8* const*>(0x004D9D88u + 0x264u + stride);
    u8* const* const a2 = reinterpret_cast<u8* const*>(0x004D9880u + 0xA10u + 0x264u + stride);
    u8* const* const a3 = reinterpret_cast<u8* const*>(0x004D9D88u + 0xA10u + 0x264u + stride);

    for (s16 i = 0; i < 8; ++i) {
        attach_node_2a0790(parent5, a0[i]);
        attach_node_2a0790(parent5, a1[i]);
        attach_node_2a0790(parent5, a2[i]);
        attach_node_2a0790(parent5, a3[i]);
    }

    u8* const parent6 = script_vm_func_002a4508(idx);
    u8* const* const q = reinterpret_cast<u8* const*>(0x004DACA0u + 4u + static_cast<u32>(idx) * 0x14u);
    for (s16 i = 0; i < 4; ++i) {
        attach_node_2a0790(parent6, q[i]);
    }

    engine_func_002c2b34(v2b, *reinterpret_cast<const u32*>(0x00464B84u + static_cast<u32>(idx) * 4u));
    script_vm_func_001db538(idx);
    return func_003948d0(v1, v2, 0x004DACE0u + static_cast<u32>(idx) * 0x40u, v3);
}

extern "C" u32 func_00147994(u32 addr);

namespace {

inline void emit_gpu_cmd_132fc4(u32 val, u32 reg) {
    u32* const ptr = *reinterpret_cast<u32**>(0x004652A0u);
    u32* const end = *reinterpret_cast<u32* const*>(0x004652A4u);
    if (ptr < end) {
        ptr[0] = val;
        ptr[1] = reg;
        *reinterpret_cast<u32**>(0x004652A0u) = ptr + 2;
    }
}

inline u32 validate_rt_132fc4(const u8* color_buf, const u8* depth_buf) {
    if (color_buf == nullptr && depth_buf == nullptr) {
        return 0x8CD7u;
    }
    u32 cw = 0u;
    u32 ch = 0u;
    if (color_buf != nullptr) {
        const u32 p = *reinterpret_cast<const u32*>(color_buf);
        if (p == 0u) {
            return 0x8CD6u;
        }
        cw = *reinterpret_cast<const u32*>(color_buf + 0x0Cu);
        ch = *reinterpret_cast<const u32*>(color_buf + 0x10u);
        if (cw == 0u || ch == 0u) {
            return 0x8CD6u;
        }
    }
    if (depth_buf != nullptr) {
        const u32 dp = *reinterpret_cast<const u32*>(depth_buf);
        if (dp == 0u) {
            return 0x8CD6u;
        }
        const u32 dw = *reinterpret_cast<const u32*>(depth_buf + 0x0Cu);
        const u32 dh = *reinterpret_cast<const u32*>(depth_buf + 0x10u);
        if (dw == 0u || dh == 0u) {
            return 0x8CD6u;
        }
        if (cw != 0u && (dw != cw || dh != ch)) {
            return 0x8CD9u;
        }
    }
    return (color_buf != depth_buf) ? 0x8CD5u : 0x8CD6u;
}

}  // namespace

// DECOMP_FUNC(0x00132fc4, 1224)
extern "C" void func_00132fc4() {
    const u8* const ctx = *reinterpret_cast<const u8* const*>(0x004652A8u);
    const u8* const rt = *reinterpret_cast<const u8* const*>(ctx + 8u);
    u8* const gpu = *reinterpret_cast<u8* const*>(0x004655C0u);
    const u8* const color_buf = *reinterpret_cast<const u8* const*>(rt + 0x0Cu);
    const u8* const depth_buf = *reinterpret_cast<const u8* const*>(rt + 0x1Cu);

    u8* const st4 = gpu + 0x684u;
    const u32 status = validate_rt_132fc4(color_buf, depth_buf);
    if (status != 0x8CD5u) {
        *reinterpret_cast<u32*>(st4) = 0u;
        st4[0x0Cu] = 0u;
        st4[0x0Du] = 0u;
        st4[0x0Eu] = 0u;
        return;
    }

    *reinterpret_cast<u32*>(st4) = status;
    if ((*reinterpret_cast<const u32*>(gpu + 8u) & 0x100u) != 0u) {
        return;
    }

    u8* const st6 = gpu + 0x804u;
    const bool buf_changed =
        (color_buf != nullptr &&
         *reinterpret_cast<const u32*>(st6 + 0x0Cu) != *reinterpret_cast<const u32*>(color_buf)) ||
        (depth_buf != nullptr &&
         *reinterpret_cast<const u32*>(st6 + 8u) != *reinterpret_cast<const u32*>(depth_buf));
    if (buf_changed || (*reinterpret_cast<const u32*>(gpu + 4u) & 0x100u) != 0u) {
        emit_gpu_cmd_132fc4(1u, 0x000F0111u);
        emit_gpu_cmd_132fc4(1u, 0x000F0110u);
    }

    u32 w = 0u;
    u32 h = 0u;
    if (color_buf == nullptr) {
        st4[0x0Cu] = 0u;
    } else {
        st4[0x0Cu] = 1u;
        *reinterpret_cast<u32*>(st6 + 0x0Cu) = *reinterpret_cast<const u32*>(color_buf);
        *reinterpret_cast<u32*>(st6 + 0x14u) = *reinterpret_cast<const u32*>(color_buf + 0x20u);
        switch (*reinterpret_cast<const u32*>(color_buf + 0x1Cu)) {
            case 0u:
                *reinterpret_cast<u32*>(st4 + 4u) = 0u;
                *reinterpret_cast<u32*>(st6) = 2u;
                break;
            case 2u:
                *reinterpret_cast<u32*>(st4 + 4u) = 2u;
                *reinterpret_cast<u32*>(st6) = 0u;
                break;
            case 3u:
                *reinterpret_cast<u32*>(st4 + 4u) = 3u;
                *reinterpret_cast<u32*>(st6) = 0u;
                break;
            case 4u:
                *reinterpret_cast<u32*>(st4 + 4u) = 4u;
                *reinterpret_cast<u32*>(st6) = 0u;
                break;
            default:
                break;
        }
        emit_gpu_cmd_132fc4(
            *reinterpret_cast<const u32*>(st6) | (*reinterpret_cast<const u32*>(st4 + 4u) << 16u),
            0x000F0117u);
        if (*reinterpret_cast<u32* const*>(0x004652A0u) <
            *reinterpret_cast<u32* const*>(0x004652A4u)) {
            emit_gpu_cmd_132fc4(func_00147994(*reinterpret_cast<const u32*>(st6 + 0x0Cu)) >> 3u,
                                0x000F011Du);
        }
        w = *reinterpret_cast<const u32*>(color_buf + 0x0Cu);
        h = *reinterpret_cast<const u32*>(color_buf + 0x10u);
    }

    if (depth_buf == nullptr) {
        st4[0x0Du] = 0u;
        st4[0x0Eu] = 0u;
    } else {
        const u32 old_68c = *reinterpret_cast<const u32*>(gpu + 0x68Cu);
        st4[0x0Du] = 1u;
        *reinterpret_cast<u32*>(st6 + 8u) = *reinterpret_cast<const u32*>(depth_buf);
        switch (*reinterpret_cast<const u32*>(depth_buf + 0x38u)) {
            case 0x10u:
                *reinterpret_cast<u32*>(st6 + 4u) = 0u;
                *reinterpret_cast<u32*>(gpu + 0x68Cu) = 0u;
                break;
            case 0x18u:
                *reinterpret_cast<u32*>(st6 + 4u) = 2u;
                *reinterpret_cast<u32*>(gpu + 0x68Cu) = 2u;
                break;
            case 0x20u:
                *reinterpret_cast<u32*>(st6 + 4u) = 3u;
                *reinterpret_cast<u32*>(gpu + 0x68Cu) = 3u;
                break;
            default:
                break;
        }
        if (gpu[0x54u] != 0u) {
            const u32 new_68c = *reinterpret_cast<const u32*>(gpu + 0x68Cu);
            if ((new_68c == 0u) != (old_68c == 0u)) {
                *reinterpret_cast<u32*>(gpu) |= 4u;
            }
        }
        st4[0x0Eu] = (*reinterpret_cast<const u32*>(gpu + 0x68Cu) == 3u) ? 1u : 0u;
        *reinterpret_cast<u32*>(st6 + 0x10u) = *reinterpret_cast<const u32*>(depth_buf + 0x20u);
        emit_gpu_cmd_132fc4(*reinterpret_cast<const u32*>(st6 + 4u), 0x000F0116u);
        if (*reinterpret_cast<u32* const*>(0x004652A0u) <
            *reinterpret_cast<u32* const*>(0x004652A4u)) {
            emit_gpu_cmd_132fc4(func_00147994(*reinterpret_cast<const u32*>(st6 + 8u)) >> 3u,
                                0x000F011Cu);
        }
        w = *reinterpret_cast<const u32*>(depth_buf + 0x0Cu);
        h = *reinterpret_cast<const u32*>(depth_buf + 0x10u);
    }

    if (*reinterpret_cast<const u32*>(st4 + 0x14u) != w ||
        *reinterpret_cast<const u32*>(st4 + 0x18u) != h ||
        (*reinterpret_cast<const u32*>(gpu + 4u) & 0x100u) != 0u) {
        const u32 packed = (w & 0xFFFu) | (((h - 1u) & 0xFFFu) << 12u) | 0x01000000u;
        emit_gpu_cmd_132fc4(packed, 0x000F011Eu);
        emit_gpu_cmd_132fc4(packed, 0x000F006Eu);
        *reinterpret_cast<u32*>(st4 + 0x14u) = w;
        *reinterpret_cast<u32*>(st4 + 0x18u) = h;
        if (gpu[0x648u] != 0u) {
            *reinterpret_cast<u32*>(gpu) |= 0x200u;
        }
    }

    if (gpu[0x30u] == 0u) {
        gpu[0x30u] = 1u;
        reinterpret_cast<void (*)(u32, u32)>(0x001425E8u)(0u, 0u);
    }
}

extern "C" const u8* camp_func_002bf6c8(u8* ui_obj, u32 id);
extern "C" void ui_func_00230f18(u8* ui_obj, u32 id, s32 x, s32 y, u32 a4);
extern "C" void camp_func_00231d60(u8* ui_obj, u32 id, s32 x, s32 y, u32 a4, u32 a5);
extern "C" void func_002313ec(s32 x, s32 y, s32 w, s32 h);
extern "C" s32 ui_func_002bef7c();
extern "C" s32 shop_func_002bef70(u8* ptr);
extern "C" void func_0039fde4(u8* ui_obj, s16 item_id, s32 x, s32 y, u32 a4);
extern "C" const char* script_vm_func_002bd020(u16 item_id, u32 a1);
extern "C" s32 ui_func_002335c0(const char* str, u32 a1);
extern "C" const char* script_vm_func_002bd25c(u16 item_id);
extern "C" void func_002be744(u8* ui_obj, u32 mode, u32 color, const char* str, f32 x, f32 y,
                             f32 alpha, f32 z, f32 scale);
extern "C" void func_00230c80(u8* ui_obj, u32 a1, s32 x, s32 y, u32 a4, u32 a5, u32 color, u32 a7,
                             const char* str);

// DECOMP_FUNC(0x003aa264, 1224)
extern "C" void ui_func_003aa264(u8* self, u32 a1, u32 flag, u32 item_id) {
    s32 a5 = *reinterpret_cast<const s32*>(self + 0x594u);
    if (flag != 0u) {
        ++a5;
    }
    const f32 alpha = static_cast<f32>(0x100 - a5) * (1.0f / 256.0f);
    const u8* const base_l = camp_func_002bf6c8(
        self + 0xC8u, a1 + ((flag == 0u) ? 0x102Fu : 0x1042u));
    const s32 bx = *reinterpret_cast<const s16*>(base_l + 8u);
    const s32 by = *reinterpret_cast<const s16*>(base_l + 10u);

    if (flag != 0u) {
        ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x234u));
        ui_func_00230f18(self + 0xC8u, 0x103Au, bx, by, static_cast<u32>(a5));
        ui_func_00230f18(self + 0xC8u, 0x103Bu, bx, by, static_cast<u32>(a5));
        ui_func_00230f18(self + 0xC8u, 0x103Cu, bx, by, static_cast<u32>(a5));
        ui_func_002bf710(1.0f);
        camp_func_00231d60(self + 0xC8u, 0x103Du, bx, by, static_cast<u32>(a5), 1u);
        camp_func_00231d60(self + 0xC8u, 0x103Eu, bx, by, static_cast<u32>(a5), 1u);

        const u8* const l41 = camp_func_002bf6c8(self + 0xC8u, 0x1041u);
        const s16* const sz41 = *reinterpret_cast<const s16* const*>(l41 + 0x0Cu);
        func_002313ec(*reinterpret_cast<const s16*>(l41 + 8u) + bx,
                      *reinterpret_cast<const s16*>(l41 + 10u) + by, sz41[0], sz41[1]);

        const u8* const l40 = camp_func_002bf6c8(self + 0xC8u, 0x1040u);
        const u32 w40 = *reinterpret_cast<const u16*>(l40 + 4u) & 0x7FFFu;
        const s32 tx = ui_func_002bef7c() + bx - static_cast<s32>(w40);
        const s32 ty = shop_func_002bef70(self + 0x2A0u) + by;
        camp_func_00231d60(self + 0xC8u, 0x1040u, tx, ty, static_cast<u32>(a5), 1u);

        u8* const sl = *reinterpret_cast<u8* const*>(0x0044EA00u) + 0x130Cu;
        const u32 idx = *reinterpret_cast<const u32*>(sl);
        void* const cb = *reinterpret_cast<void* const*>(sl + 8u + idx * 4u);
        *reinterpret_cast<void**>(sl + 8u + idx * 4u) = nullptr;
        if (sl[0x18u] != 0u || cb != nullptr) {
            reinterpret_cast<void (*)()>(*reinterpret_cast<void* const*>(sl + 0x1Cu))();
            sl[0x18u] = 0u;
        }
    }

    if (item_id == 0u) {
        return;
    }

    const u8* const l_hdr =
        camp_func_002bf6c8(self + 0xC8u, (flag != 0u) ? 0x1068u : 0x1058u);
    func_0039fde4(self + 0xC8u, static_cast<s16>(item_id),
                  *reinterpret_cast<const s16*>(l_hdr + 8u) + bx,
                  *reinterpret_cast<const s16*>(l_hdr + 10u) + by, static_cast<u32>(a5));

    const u32 mode2 = (flag != 0u) ? 3u : 2u;
    const char* const s1 = script_vm_func_002bd020(static_cast<u16>(item_id), 0u);
    const s32 sw = ui_func_002335c0(s1, 2u);
    const u32 color1 = (flag != 0u) ? 0xFFFFFFFFu : 0xFFu;
    const u8* const l_name =
        camp_func_002bf6c8(self + 0xC8u, (flag != 0u) ? 0x106Bu : 0x105Bu);
    const s16* const sz_name = *reinterpret_cast<const s16* const*>(l_name + 0x0Cu);
    const s32 nx = bx + (sz_name[0] / 2) + *reinterpret_cast<const s16*>(l_name + 8u) - (sw / 2);
    const s32 ny = *reinterpret_cast<const s16*>(l_name + 10u) + by;
    func_002be744(self + 0xC8u, mode2, color1, s1, static_cast<f32>(nx), static_cast<f32>(ny),
                  alpha, 0.0f, 1.0f);

    const char* const s2 = script_vm_func_002bd25c(static_cast<u16>(item_id));
    const u8* const l_desc =
        camp_func_002bf6c8(self + 0xC8u, (flag != 0u) ? 0x106Cu : 0x105Cu);
    func_002be744(self + 0xC8u, mode2, color1, s2,
                  static_cast<f32>(*reinterpret_cast<const s16*>(l_desc + 8u) + bx),
                  static_cast<f32>(*reinterpret_cast<const s16*>(l_desc + 10u) + by), alpha, 0.0f,
                  1.0f);

    const u8* const rec1 = battle_func_002b087c(static_cast<u16>(item_id));
    const u32 qty = (rec1 != nullptr) ? rec1[2] : 0u;
    const u8* const l_qty =
        camp_func_002bf6c8(self + 0xC8u, (flag != 0u) ? 0x106Au : 0x105Au);
    char buf[0x20];
    reinterpret_cast<void (*)(char*, const char*, u32)>(ui_func_002be7fc)(buf, "%2d", qty);
    func_00230c80(self + 0xC8u, 0u, *reinterpret_cast<const s16*>(l_qty + 8u) + bx,
                  *reinterpret_cast<const s16*>(l_qty + 10u) + by, 0u, 7u, 0xFFFFFFFFu,
                  static_cast<u32>(a5), buf);

    const u8* const rec2 = battle_func_002b087c(static_cast<u16>(item_id));
    const u32 price = (rec2 != nullptr) ? *reinterpret_cast<const u32*>(rec2 + 0x78u) : 0u;
    const u8* const l_pr =
        camp_func_002bf6c8(self + 0xC8u, (flag != 0u) ? 0x1074u : 0x1064u);
    const u32 color_pr = (flag != 0u) ? 0xFFFFFFFFu : 0x323232FFu;
    reinterpret_cast<void (*)(char*, const char*, u32)>(ui_func_002be7fc)(buf, "%8d", price);
    func_00230c80(self + 0xC8u, 0u, *reinterpret_cast<const s16*>(l_pr + 8u) + bx,
                  *reinterpret_cast<const s16*>(l_pr + 10u) + by, 0u, 7u, color_pr,
                  static_cast<u32>(a5), buf);
}

extern "C" void engine_func_002bad80(u64* out, u32 err);
extern "C" s32 func_0023a15c(const u32* items, u32 count);
extern "C" void engine_func_00361350(u8* g, u32 a1);
extern "C" void func_003613c8(u8* g_1000);
extern "C" s32 func_0023a11c(u32* out_tmp, u8* g, u32 a2);
extern "C" s32 func_002c57b4();
extern "C" s32 func_002c57a4();
extern "C" void func_0023a068(u64* out, u8* g);
extern "C" u32 script_vm_func_002b5f84();
extern "C" void engine_func_002bac28(u32* out_val);
extern "C" s32 ui_func_00353a50(u32 ctx, u32* val_ptr, u32 h0, u32 h1, const char* str,
                                u8* g_40c);
extern "C" s32 func_003522e8(u8* desc, u32 one, u64* out_entry, u32 one2);
extern "C" void func_00353acc(u32 ctx, u32 id20, u32 word, u32 val);
extern "C" s32 func_00353b58(u32* val_ptr);
extern "C" s32 func_00353800(u32 a1, u32 val);

namespace {

inline u32 encode_hi_353d10(const u32* pair) {
    const u8 tag = *reinterpret_cast<const u8*>(pair + 1);
    u32 hi = 0u;
    if (tag == 0u) {
        hi = 0x8Cu;
    } else if (tag == 1u) {
        hi = 0x0Du;
    } else if (tag == 3u) {
        hi = 0x10u;
    }
    return hi | 0x40000u;
}

inline u32 encode_lo_353d10(const u32* pair) {
    const u8 b5 = reinterpret_cast<const u8*>(pair)[5];
    return static_cast<u32>(b5) | ((pair[0] & ~0x00F00000u) << 8u);
}

inline u32 encode_kind_353d10(u32 hi) {
    if ((hi >> 14u) == 0x10u) {
        const u16 lo16 = static_cast<u16>(hi);
        if (lo16 == 0x8Cu) {
            return 0u;
        }
        if (lo16 == 0x0Du) {
            return 1u;
        }
    }
    return 0xFFu;
}

}  // namespace

// DECOMP_FUNC(0x00353d10, 1240)
extern "C" void engine_func_00353d10(u64* out_status, u32 a1, u32* out_val, const u32* hdr_pair,
                                     const char* num_str, const u32* items, u32 count) {
    if (count > 0x40u) {
        engine_func_002bad80(out_status, 0xE0613881u);
        return;
    }
    for (u32 i = 0u; i < count; ++i) {
        const u32 hi = encode_hi_353d10(items + i * 2u);
        if ((hi >> 14u) != 0x10u ||
            (static_cast<u16>(hi) != 0x8Cu && static_cast<u16>(hi) != 0x0Du)) {
            engine_func_002bad80(out_status, 0xE0E13883u);
            return;
        }
    }

    s32 rc = func_0023a15c(items, count);
    if (rc < 0) {
        engine_func_002bad80(out_status, static_cast<u32>(rc));
        return;
    }

    u8* const g = reinterpret_cast<u8*>(0x004C7000u);
    engine_func_00361350(g, 1u);
    *reinterpret_cast<u32*>(g + 8u) = encode_lo_353d10(hdr_pair);
    *reinterpret_cast<u32*>(g + 0x0Cu) = encode_hi_353d10(hdr_pair);
    *reinterpret_cast<u64*>(g + 0x10u) =
        reinterpret_cast<u64 (*)(const char*, char**, u32)>(0x00100BF7u)(num_str, nullptr, 10u);
    *reinterpret_cast<u32*>(g + 0x18u) = 1u;
    func_003613c8(g + 0x1000u);

    u32 n_tag0 = 0u;
    for (u32 i = 0u; i < count; ++i) {
        const u32* const item = items + i * 2u;
        const u32 hi = encode_hi_353d10(item);
        const u32 lo = encode_lo_353d10(item);
        if ((hi >> 14u) == 0x10u && static_cast<u16>(hi) == 0x8Cu) {
            *reinterpret_cast<u32*>(g + 0x30u + n_tag0 * 8u) = lo;
            *reinterpret_cast<u32*>(g + 0x30u + n_tag0 * 8u + 4u) = hi;
            ++n_tag0;
        }
    }
    *reinterpret_cast<u32*>(g + 0x230u) = n_tag0;

    u32 tmp_30 = 0u;
    rc = func_0023a11c(&tmp_30, g, 0u);
    if (rc < 0) {
        engine_func_002bad80(out_status, static_cast<u32>(rc));
        return;
    }
    if (func_002c57b4() != 0 || func_002c57a4() != 0) {
        engine_func_002bad80(out_status, 0xC9413891u);
        return;
    }

    u64 st64 = 0u;
    func_0023a068(&st64, g);
    if (engine_func_002a1578(&st64) < 0) {
        *out_status = st64;
        return;
    }

    const u32 h_ctx = script_vm_func_002b5f84();
    u32 val8 = 0u;
    engine_func_002bac28(&val8);
    rc = ui_func_00353a50(h_ctx, &val8, hdr_pair[0], hdr_pair[1], num_str, g + 0x43Cu);
    if (rc < 0) {
        engine_func_002bad80(out_status, static_cast<u32>(rc));
        return;
    }

    const u32 n_entries = *reinterpret_cast<const u32*>(g + 0x438u);
    for (u32 j = 0u; j < n_entries; ++j) {
        u8 desc[0x18];
        const u64 entry = *reinterpret_cast<const u64*>(g + 0x238u + j * 8u);
        u64 out_entry = entry;
        rc = func_003522e8(desc, 1u, &out_entry, 1u);
        if (rc < 0) {
            engine_func_002bad80(out_status, static_cast<u32>(rc));
            return;
        }
        const u32 lo_out = static_cast<u32>(out_entry);
        const u32 hi_out = static_cast<u32>(out_entry >> 32u);
        const u32 id20 = ((lo_out >> 8u) | (hi_out << 24u)) & 0x000FFFFFu;
        const u32 word = encode_kind_353d10(hi_out) | ((lo_out << 8u) & 0xFF00u) |
                         (static_cast<u32>(*reinterpret_cast<const u16*>(desc + 0x10u)) << 16u);
        func_00353acc(h_ctx, id20, word, val8);
    }

    for (u32 k = 0u; k < count; ++k) {
        const u32* const item = items + k * 2u;
        const u32 hi = encode_hi_353d10(item);
        const u32 lo = encode_lo_353d10(item);
        if ((hi >> 14u) == 0x10u && static_cast<u16>(hi) == 0x8Cu) {
            continue;
        }
        const u32 id20 = ((lo >> 8u) | (hi << 24u)) & 0x000FFFFFu;
        const u32 word = encode_kind_353d10(hi) | ((lo << 8u) & 0xFF00u);
        func_00353acc(h_ctx, id20, word, val8);
    }

    rc = func_00353b58(&val8);
    if (rc < 0) {
        engine_func_002bad80(out_status, static_cast<u32>(rc));
        return;
    }
    rc = func_00353800(a1, val8);
    if (rc < 0) {
        engine_func_002bad80(out_status, static_cast<u32>(rc));
        return;
    }

    *out_val = val8;
    engine_func_002bad80(out_status, 0u);
}

extern "C" void ui_func_002c3ba8(u8* g);
extern "C" void ui_func_002b217c(const f32* c0, const f32* c1, const f32* c2, const f32* c3,
                                 u32 a4, u32 a5);
extern "C" void ui_func_002c1b64(u8* g);
extern "C" void ui_func_002c1abc(u8* g);

namespace {

inline void push_state_1ecc7c(u8* slot, u32 val) {
    const u32 old_idx = *reinterpret_cast<const u32*>(slot);
    const u32 new_idx = old_idx + 1u;
    const u32 old_val = *reinterpret_cast<const u32*>(slot + 8u + old_idx * 4u);
    *reinterpret_cast<u32*>(slot) = new_idx;
    *reinterpret_cast<u32*>(slot + 8u + new_idx * 4u) = val;
    if (slot[0x18u] != 0u || old_val != val) {
        reinterpret_cast<void (*)()>(*reinterpret_cast<void* const*>(slot + 0x1Cu))();
        slot[0x18u] = 0u;
    }
}

inline void pop_state_1ecc7c(u8* slot) {
    const u32 old_idx = *reinterpret_cast<const u32*>(slot);
    const u32 new_idx = old_idx - 1u;
    const u32 old_val = *reinterpret_cast<const u32*>(slot + 8u + old_idx * 4u);
    *reinterpret_cast<u32*>(slot) = new_idx;
    const u32 cur_val = *reinterpret_cast<const u32*>(slot + 8u + new_idx * 4u);
    if (slot[0x18u] != 0u || old_val != cur_val) {
        reinterpret_cast<void (*)()>(*reinterpret_cast<void* const*>(slot + 0x1Cu))();
        slot[0x18u] = 0u;
    }
}

inline void set_state_1ecc7c(u8* slot, u32 val) {
    const u32 idx = *reinterpret_cast<const u32*>(slot);
    const u32 old_val = *reinterpret_cast<const u32*>(slot + 8u + idx * 4u);
    *reinterpret_cast<u32*>(slot + 8u + idx * 4u) = val;
    if (slot[0x18u] != 0u || old_val != val) {
        reinterpret_cast<void (*)()>(*reinterpret_cast<void* const*>(slot + 0x1Cu))();
        slot[0x18u] = 0u;
    }
}

inline void call_2b217c_ones_1ecc7c() {
    const f32 c0[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    const f32 c1[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    const f32 c2[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    const f32 c3[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    ui_func_002b217c(c0, c1, c2, c3, 0u, 1u);
}

}  // namespace

// DECOMP_FUNC(0x001ecc7c, 1256)
extern "C" u32 ui_func_001ecc7c() {
    const u8* const r5 = *reinterpret_cast<const u8* const*>(0x0043DC20u + 4u);
    if (r5 == nullptr || *reinterpret_cast<const u32*>(r5 + 8u) == 0u) {
        return 0u;
    }

    u8* const g = *reinterpret_cast<u8* const*>(0x0044EA00u);
    ui_func_002c3ba8(g);
    push_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x124Cu, ui_func_002c5f7c(1u, 0u));

    if (*reinterpret_cast<const u32*>(r5 + 0x0Cu) == 1u) {
        func_002bf558(2u, 0x11u, 0u, 0u, 0u, 1u);
    } else {
        call_2b217c_ones_1ecc7c();
        ui_func_002bf460(2u, 0x11u, 0u, 0u, 0u, 1u);
        set_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x12ACu,
                         battle_func_002c5fa4(6u, 1u, 0u));

        const f32 inv255 = static_cast<f32>(0x3B808081u ? 1.0f / 255.0f : 0.0f);
        for (s32 i = 0; i < 5; ++i) {
            const u8* const entry = r5 + i * 20;
            ui_func_002bf710(*reinterpret_cast<const f32*>(entry + 0x88u) * inv255);
            call_2b217c_ones_1ecc7c();
            const s32 y = static_cast<s32>(*reinterpret_cast<const f32*>(entry + 0x7Cu));
            ui_func_002bf460(2u, 0x11u, 3u, 0u, static_cast<u32>(y), 1u);
        }

        ui_func_002bf710(1.0f);
        call_2b217c_ones_1ecc7c();
        set_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x12ACu,
                         battle_func_002c5fa4(6u, 1u, 0u));

        for (s32 i = 0; i < 5; ++i) {
            const u8* const entry = r5 + i * 20;
            const s32 x = static_cast<s32>(*reinterpret_cast<const f32*>(entry + 0x18u));
            const s32 y = static_cast<s32>(*reinterpret_cast<const f32*>(entry + 0x1Cu));
            ui_func_002bf460(2u, 0x11u, 1u, static_cast<u32>(x), static_cast<u32>(y), 2u);
        }

        set_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x12ACu,
                         battle_func_002c5fa4(6u, 7u, 0u));
    }

    pop_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x124Cu);
    ui_func_002c1b64(*reinterpret_cast<u8* const*>(0x0044EA00u));
    ui_func_002c1abc(*reinterpret_cast<u8* const*>(0x0044EA00u));
    return 0u;
}

extern "C" u32 __h18_lift_001ed048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed048");
extern "C" u32 __h18_lift_001ed048(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dc20u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed14c; }
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed148; }
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001ed148; }
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r5 = 0x44ea00u;
    r1 = 0x0u;
    r0 = 0x1u;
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
    if (Z) { goto L_001ed0dc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001ed0dc:;
    r0 = 0xfbu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = 0x10cu;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_001ed140; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001ed140:;
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001ed148:;
    r0 = 0x0u;
L_001ed14c:;
    sp = (sp) + (0x8u);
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

extern "C" u8* func_00262a44();
extern "C" s32 camp_func_0029f260(u8* list);
extern "C" s32 camp_func_0029f248(u8* list);
extern "C" u32 camp_func_002888dc(s32 idx);
extern "C" s32 camp_func_0029f0f4(u8* list);
extern "C" s32 camp_func_001b0698(u8* r5, u32 id, char* out_buf, s32 item_idx);
extern "C" void ui_func_002be77c(u32 mode, u32 color, const char* str, f32 x, f32 y, f32 alpha,
                                 f32 z, f32 scale);
extern "C" s32 ui_func_0029d8fc(s16 val);
extern "C" void func_0029a418(s32 x, s32 y, s32 w, s32 h, u32 flag);

namespace {

inline s32 lerp_pos_1f1ad8(s32 src, s32 dst, s32 t) {
    if (t >= 4) {
        return dst;
    }
    return src + (((((dst - src) << 12) / 4) * t) >> 12);
}

}  // namespace

// DECOMP_FUNC(0x001f1ad8, 1264)
extern "C" void camp_func_001f1ad8(s32 bx, s32 by) {
    u8* const r5 = func_00262a44();
    if (r5 == nullptr) {
        return;
    }

    u8* const list1 = r5 + 0x4E8u;
    const u32 id = camp_func_002888dc(camp_func_0029f260(list1) + camp_func_0029f248(list1));
    const u8* const sl = camp_func_002bf6d0(0x24u, static_cast<u32>(camp_func_0029f248(list1) + 0xB6));
    if (*reinterpret_cast<const s32*>(r5 + 0x3FCu) >= 4) {
        ui_func_002bf460(2u, 0x24u, 0xB5u, bx, by, 0x97u);
    }

    u8* const list2 = r5 + 0x54Cu;
    const s32 base2 = camp_func_0029f260(list2);
    const s32 sl_x = *reinterpret_cast<const s16*>(sl + 8u);
    const s32 sl_y = *reinterpret_cast<const s16*>(sl + 10u);

    for (s32 i = 0; i < 8; ++i) {
        const u8* const li = camp_func_002bf6d0(0x24u, static_cast<u32>(i + 0xB6));
        const s32 t = *reinterpret_cast<const s32*>(r5 + 0x3FCu);
        const s32 ix = bx + lerp_pos_1f1ad8(sl_x, *reinterpret_cast<const s16*>(li + 8u), t);
        const s32 iy = by + lerp_pos_1f1ad8(sl_y, *reinterpret_cast<const s16*>(li + 10u), t);
        ui_func_002bf460(2u, 0x24u, 0xB1u, ix, iy, 0x9Cu);

        const s32 item_idx = base2 + i;
        if (camp_func_0029f0f4(list2) > item_idx) {
            const u8* const l_txt = camp_func_002bf6d0(0x24u, 0xB2u);
            char buf[0x44];
            const s32 nonzero = camp_func_001b0698(r5, id, buf, item_idx);
            const u32 color = (nonzero != 0) ? 0x008400FFu : 0xFFu;
            ui_func_002be77c(2u, color, buf,
                             static_cast<f32>(*reinterpret_cast<const s16*>(l_txt + 8u) + ix),
                             static_cast<f32>(*reinterpret_cast<const s16*>(l_txt + 10u) + iy),
                             0.0f, 0.0f, 1.0f);
        }
    }

    const u8* const r4_l = camp_func_002bf6d0(0x24u, static_cast<u32>(camp_func_0029f248(list1) + 0xC8));
    const s32 fp = camp_func_0029f260(list2) + camp_func_0029f248(list2);
    const u8* const l2 = camp_func_002bf6d0(0x24u, static_cast<u32>(camp_func_0029f248(list2) + 0xC8));
    const s32 t2 = *reinterpret_cast<const s32*>(r5 + 0x3FCu);
    const s32 dx = bx + lerp_pos_1f1ad8(*reinterpret_cast<const s16*>(r4_l + 8u),
                                        *reinterpret_cast<const s16*>(l2 + 8u), t2);
    const s32 dy = by + lerp_pos_1f1ad8(*reinterpret_cast<const s16*>(r4_l + 10u),
                                        *reinterpret_cast<const s16*>(l2 + 10u), t2);

    ui_func_002bf710(*reinterpret_cast<const f32*>(r5 + 0x44u));
    ui_func_002bf460(2u, 0x24u, 0xBEu, dx, dy, 0xABu);
    ui_func_002bf460(2u, 0x24u, 0xBFu, dx, dy, 0xABu);
    ui_func_002bf460(2u, 0x24u, 0xC0u, dx, dy, 0xABu);
    ui_func_002bf710(1.0f);
    ui_func_002bf460(2u, 0x24u, 0xC1u, dx, dy, 0xB5u);

    const s32 idx2 = camp_func_0029f248(list2);
    const s32 kind = ui_func_0029d8fc(*reinterpret_cast<const s16*>(r5 + 0x44Cu + idx2 * 2));
    const u32 spr = (kind == 1 || kind == 2 || kind == 6) ? 0xC3u : 0xC2u;
    ui_func_002bf460(2u, 0x24u, spr, dx, dy, 0xBAu);

    const u8* const l_c2 = camp_func_002bf6d0(0x24u, 0xC2u);
    u8* const st30c = *reinterpret_cast<u8* const*>(0x0044EA00u) + 0x130Cu;
    set_state_1ecc7c(st30c, 3u);
    const s16* const sz_c2 = *reinterpret_cast<const s16* const*>(l_c2 + 0x0Cu);
    func_0029a418(*reinterpret_cast<const s16*>(l_c2 + 8u) + dx,
                  *reinterpret_cast<const s16*>(l_c2 + 10u) + dy, sz_c2[0], sz_c2[1], 1u);

    const s32 ty = shop_func_002bef70(r5 + 0xB0u) + dy;
    const s32 tx = ui_func_002bef7c() + dx;
    ui_func_002bf460(2u, 0x24u, 0xC4u, tx, ty, 0xBFu);
    set_state_1ecc7c(*reinterpret_cast<u8* const*>(0x0044EA00u) + 0x130Cu, 0u);

    const u8* const l_c5 = camp_func_002bf6d0(0x24u, 0xC5u);
    char buf2[0x44];
    const s32 nz2 = camp_func_001b0698(r5, id, buf2, fp);
    const u32 color2 = (nz2 != 0) ? 0x008400FFu : 0xFFFFFFFFu;
    ui_func_002be77c(3u, color2, buf2,
                     static_cast<f32>(*reinterpret_cast<const s16*>(l_c5 + 8u) + dx),
                     static_cast<f32>(*reinterpret_cast<const s16*>(l_c5 + 10u) + dy),
                     0.25f, 0.0f, 1.0f);
}

extern "C" s32 battle_func_002934d4(u8* base);
extern "C" void* AsdMemory_func_002c684c(u32 size);
extern "C" u32 script_vm_func_0023ec3c(u16 max_val);
extern "C" void ui_func_00250fb4(void* ptr);

namespace {

inline void assign_thirds_23e688(u8** sel, u32 n, u32 a3) {
    const u32 q = n / 3u;
    const u32 q2 = q * 2u;
    for (u32 i = q; i < q2; ++i) {
        *reinterpret_cast<u32*>(sel[i] + 0x5Cu) = a3;
    }
    for (u32 i = q2; i < n; ++i) {
        *reinterpret_cast<u32*>(sel[i] + 0x5Cu) = a3 * 2u;
    }
}

inline void assign_shuffled_23e688(u8** sel, u32 n) {
    if (n >= 0x28u) {
        return;
    }
    const f32 step = 40.0f / static_cast<f32>(n);
    f32* const arr = static_cast<f32*>(AsdMemory_func_002c684c(n * 4u));
    f32 cur = 0.0f;
    for (u32 i = 0u; i < n; ++i) {
        arr[i] = cur;
        cur += step;
    }
    if (n >= 4u) {
        for (u32 i = 1u; i < n - 2u; ++i) {
            const u32 r = script_vm_func_0023ec3c(static_cast<u16>(n - i - 1u));
            const f32 tmp = arr[i];
            arr[i] = arr[i + r];
            arr[i + r] = tmp;
        }
    }
    for (u32 i = 0u; i < n; ++i) {
        *reinterpret_cast<s32*>(sel[i] + 0x5Cu) = static_cast<s32>(arr[i]);
    }
    ui_func_00250fb4(arr);
}

inline void assign_mode1_23e688(u8** sel, u32 n, u32 a3) {
    if (n == 2u) {
        const f32 lo = *reinterpret_cast<const f32*>(0x00439ACCu);
        const f32 hi = *reinterpret_cast<const f32*>(0x00439AD0u);
        for (u32 i = 0u; i < n; ++i) {
            const f32 v = *reinterpret_cast<const f32*>(sel[i] + 0x0Cu);
            *reinterpret_cast<u32*>(sel[i] + 0x5Cu) = (v >= lo && v <= hi) ? 0u : a3;
        }
    } else {
        const u32 last = n - 1u;
        for (u32 i = 0u; i < n; ++i) {
            *reinterpret_cast<u32*>(sel[i] + 0x5Cu) = (i == 0u || i == last) ? a3 : 0u;
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x0023e688, 1268)
extern "C" void engine_func_0023e688(u8* mgr, u8* a1, u32 mode, u32 a3, u32 flag) {
    u8* const units = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(mgr) + 0x1E98u);
    for (s32 i = 0; i < 0x6D; ++i) {
        u8* const u = units + static_cast<u32>(i) * 0x114u;
        const u32 f = *reinterpret_cast<const u32*>(u + 0x50u);
        if ((f & 1u) != 0u && (f & 2u) != 0u && (f & 0x80u) != 0u) {
            *reinterpret_cast<u32*>(u + 0x5Cu) = 0u;
        }
    }

    if (battle_func_002934d4(*reinterpret_cast<u8* const*>(mgr)) != 0) {
        return;
    }
    *reinterpret_cast<u32*>(a1 + 0x598u) = mode;
    if (mode == 0xFFFFu || mode == 0u) {
        return;
    }

    const s32 limit = (flag == 0u) ? 0x32 : 0x2A;
    const s32 start = (flag == 0u) ? 4 : 0x43;
    u8* sel[0x32];
    u32 n = 0u;
    bool has_bit10 = false;
    for (s32 i = 0; i < limit; ++i) {
        u8* const u = units + static_cast<u32>(start + i) * 0x114u;
        const u32 f = *reinterpret_cast<const u32*>(u + 0x50u);
        if ((f & 1u) != 0u && (f & 2u) != 0u && (f & 0x80u) != 0u) {
            sel[n++] = u;
            if ((f & 0x10u) != 0u) {
                has_bit10 = true;
            }
        }
    }
    if (n <= 1u) {
        return;
    }

    auto qsort_fn = reinterpret_cast<void (*)(u8**, u32, u32, u32)>(0x002B7F0Bu);
    switch (mode) {
        case 4u:
            if (flag == 0u && !has_bit10) {
                for (u32 i = 0u; i < n; ++i) {
                    *reinterpret_cast<u32*>(sel[i] + 0x5Cu) = i;
                }
            }
            return;
        case 5u:
            qsort_fn(sel, n, 4u, 0x001B1920u);
            assign_shuffled_23e688(sel, n);
            break;
        case 1u:
        case 2u:
            qsort_fn(sel, n, 4u, 0x0019D80Cu);
            if (mode == 1u) {
                assign_mode1_23e688(sel, n, a3);
            } else {
                assign_thirds_23e688(sel, n, a3);
            }
            break;
        case 3u:
            qsort_fn(sel, n, 4u, 0x001A824Cu);
            assign_thirds_23e688(sel, n, a3);
            break;
        default:
            assign_thirds_23e688(sel, n, a3);
            break;
    }

    u8* const units2 = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(mgr) + 0x1E98u);
    for (u32 i = 0u; i < n; ++i) {
        const s16 id = *reinterpret_cast<const s16*>(sel[i] + 0x62u);
        for (s32 j = 0; j < 0x6D; ++j) {
            u8* const u = units2 + static_cast<u32>(j) * 0x114u;
            if (*reinterpret_cast<const s16*>(u + 0x62u) == id) {
                *reinterpret_cast<u32*>(u + 0x5Cu) = *reinterpret_cast<const u32*>(sel[i] + 0x5Cu);
                break;
            }
        }
    }
}

extern "C" void func_0024faa4(u8* r6, f32* out_vec);
extern "C" void func_0024fa94(u8* r6, f32* out_vec);
extern "C" void ui_func_002a2f1c(f32* dst);
extern "C" void ui_func_002b2cec(u8* obj);
extern "C" void engine_func_002a399c(u8* obj, f32 val);
extern "C" void engine_func_002a3d50(u8* obj, const f32* pos);
extern "C" void ui_func_00281e20(u8* obj);
extern "C" void func_001a839c(u8* obj);
extern "C" void engine_func_0024c5b0(u8* obj, f32 val);
extern "C" void engine_func_0024c584(u8* obj, const f32* pos);
extern "C" void engine_func_00250420(u8* obj);

namespace {

inline void xform_pos_2c7420(const f32* src, f32* out) {
    u8* const g = reinterpret_cast<u8*>(0x004EA81Cu);
    f32* const v = reinterpret_cast<f32*>(g + 0x100u);
    const f32* const m = reinterpret_cast<const f32*>(g + 0x140u);

    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = src[3];

    const f32 vx = v[0];
    const f32 vy = v[1];
    const f32 vz = v[2];
    v[0] = (m[12] + vx * m[0]) + (vy * m[4] + vz * m[8]);
    v[1] = (m[13] + vx * m[1]) + (vy * m[5] + vz * m[9]);
    v[2] = (m[14] + vx * m[2]) + (vy * m[6] + vz * m[10]);
    v[3] = (m[15] + vx * m[3]) + (vy * m[7] + vz * m[11]);

    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
}

}  // namespace

// DECOMP_FUNC(0x002c7420, 1304)
extern "C" void ui_func_002c7420(u8* self, f32 scale) {
    const u16 kind = *reinterpret_cast<const u16*>(self + 0x0Cu);
    if (kind != 5u && kind != 6u) {
        return;
    }

    u8* const r6 = *reinterpret_cast<u8* const*>(self + 0x4Cu);
    u8* const* const objs =
        *reinterpret_cast<u8* const* const*>(self + ((kind == 5u) ? 0x34u : 0x3Cu));
    const u8* items = *reinterpret_cast<const u8* const*>(r6 + 0x18u);
    const s32 count = *reinterpret_cast<const s32*>(r6 + 8u);
    const bool has_xform = (*reinterpret_cast<const u32*>(r6 + 0x0Cu) & 1u) != 0u;

    if (has_xform) {
        f32 v10[4];
        f32 v00[4];
        func_0024faa4(r6, v10);
        func_0024fa94(r6, v00);
        u8* const g = reinterpret_cast<u8*>(0x004EA81Cu);
        f32* const gv = reinterpret_cast<f32*>(g + 0x100u);
        f32* const gm3 = reinterpret_cast<f32*>(g + 0x170u);
        for (u32 i = 0u; i < 4u; ++i) {
            gv[i] = v10[i];
        }
        ui_func_002a2f1c(gv);
        for (u32 i = 0u; i < 4u; ++i) {
            gm3[i] = v00[i];
        }
    }

    for (s32 i = 0; i < count; ++i, items += 0x28u) {
        const s32 st = *reinterpret_cast<const s32*>(items + 0x10u);
        if (st == 0) {
            if (kind == 6u) {
                ui_func_002b2cec(objs[i]);
            } else if (!has_xform) {
                func_001a839c(objs[i]);
            }
        }
        if (*reinterpret_cast<const s32*>(items + 0x10u) < 0) {
            continue;
        }
        f32 pos_buf[4];
        const f32* pos = reinterpret_cast<const f32*>(items);
        if (has_xform) {
            xform_pos_2c7420(pos, pos_buf);
            pos = pos_buf;
        }
        const f32 s = *reinterpret_cast<const f32*>(items + 0x18u) * scale;
        if (kind == 6u) {
            engine_func_002a399c(objs[i], s);
            engine_func_002a3d50(objs[i], pos);
            ui_func_00281e20(objs[i]);
        } else {
            engine_func_0024c5b0(objs[i], s);
            engine_func_0024c584(objs[i], pos);
            engine_func_00250420(objs[i]);
        }
    }
}

extern "C" void ui_func_002bcf58(u8* dst, const void* src, u32 size);
extern "C" u32 ui_func_002c6c10(u32 a0, u32 size);
extern "C" u64 script_vm_func_002aa504(s64 num, s64 den);
extern "C" void engine_func_0015c310(u32 a0, const u32* ptrs, u32 idx, u32 delay, u32 mode);
extern "C" u32 engine_func_002bb270();
extern "C" void* func_0015c5c8(u32 h, u32 one, u32 max_val, u32 cb, u8* track);
extern "C" void func_002b4ddc(void* voice);
extern "C" void ui_func_002a2268(u8* mgr, u32 track0);
extern "C" void func_002a2224(void* voice, u32 flag);
extern "C" void func_0015d14c(void* voice, u32 a1);

// DECOMP_FUNC(0x00157a24, 1312)
extern "C" u32 ui_func_00157a24(u8* self, u32 flag, const void* src_7c, const u32* arr_fp,
                                u32 id) {
    if (self[0x50u] == 0u || *reinterpret_cast<const u16*>(self + 0x1C58u) != id) {
        return 0u;
    }
    if (flag == 0u) {
        self[0x0Fu] = 1u;
        void* const* const vtbl = *reinterpret_cast<void* const* const*>(self);
        reinterpret_cast<void (*)(u8*)>(vtbl[5])(self);
        return 0u;
    }

    ui_func_002bcf58(self + 0x7Cu, src_7c, 0x48u);
    const u32 n_ch = *reinterpret_cast<const u32*>(self + 0xD4u);
    for (u32 i = 0u; i < n_ch; ++i) {
        const u8* const src = self + 0xA8u + i * 7u;
        u8* const dst = self + i * 0x20u;
        dst[0x1AE5u] = src[0];
        dst[0x1AE6u] = src[1];
        dst[0x1AE7u] = src[2];
        dst[0x1AE8u] = src[3];
        const u8 cnt = src[4];
        dst[0x1AE4u] = cnt;
        u32 j = 0u;
        if (cnt != 0u && (cnt & 1u) == 1u) {
            *reinterpret_cast<u8**>(dst + 0x1ADCu) =
                self + 0xD8u + static_cast<u32>(src[5]) * 0x340u;
            j = 1u;
        }
        while (j < cnt) {
            *reinterpret_cast<u8**>(dst + 0x1ADCu + j * 4u) =
                self + 0xD8u + static_cast<u32>(src[5u + j]) * 0x340u;
            *reinterpret_cast<u8**>(dst + 0x1AE0u + j * 4u) =
                self + 0xD8u + static_cast<u32>(src[6u + j]) * 0x340u;
            j += 2u;
        }
    }

    const u32 sz = *reinterpret_cast<const u32*>(self + 0x94u);
    if (sz > 0x2000u) {
        return 0u;
    }
    const u32 n_bufs =
        ui_func_002c6c10(*reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(self + 0x64u) + 8u),
                         sz);
    *reinterpret_cast<u32*>(self + 0x68u) = n_bufs;
    if (n_bufs < 4u) {
        return 0u;
    }
    const u32 capped = (n_bufs > 0x20u) ? 0x20u : n_bufs;
    *reinterpret_cast<u32*>(self + 0x68u) = capped;
    *reinterpret_cast<u32*>(self + 0x6Cu) = 0u;
    *reinterpret_cast<u32*>(self + 0x70u) = 0u;
    *reinterpret_cast<u32*>(self + 0x5Cu) = 0u;

    const u32 n_tracks = *reinterpret_cast<const u32*>(self + 0xD0u);
    for (u32 b = 0u; b < capped; ++b) {
        u32 ptrs[8];
        for (u32 t = 0u; t < n_tracks; ++t) {
            const u32 base_ptr = *reinterpret_cast<const u32*>(self + 0xD8u + t * 0x340u);
            ptrs[t] = base_ptr + (*reinterpret_cast<const u32*>(self + 0x94u) *
                                  *reinterpret_cast<const u32*>(self + 0x6Cu));
        }
        u32 delay = 0u;
        if (self[0x74u] == 0u) {
            delay = *reinterpret_cast<const u32*>(self + 0x78u);
        } else if (self[0x74u] == 1u) {
            const s64 prod = static_cast<s64>(*reinterpret_cast<const s32*>(self + 0x78u)) *
                             static_cast<s64>(*reinterpret_cast<const u32*>(self + 0x80u));
            const u64 q = script_vm_func_002aa504(prod, 1000LL);
            if (q > 0xFFFFFFFFULL) {
                delay = 0xFFFFFFFFu;
            } else {
                delay = static_cast<u32>(script_vm_func_002aa504(prod, 1000LL));
            }
        }
        *reinterpret_cast<u32*>(self + 0x78u) = 0u;
        engine_func_0015c310(*reinterpret_cast<const u32*>(self + 0x60u), ptrs,
                             *reinterpret_cast<const u32*>(self + 0x6Cu), delay,
                             (self[0x0Du] != 0u) ? 2u : 1u);
        u32 next_idx = *reinterpret_cast<const u32*>(self + 0x6Cu) + 1u;
        if (next_idx >= *reinterpret_cast<const u32*>(self + 0x68u)) {
            next_idx = 0u;
        }
        *reinterpret_cast<u32*>(self + 0x6Cu) = next_idx;
        *reinterpret_cast<u32*>(self + 0x5Cu) += 1u;
    }

    for (u32 i = 0u; i < n_tracks; ++i) {
        u8* const track = self + 0xD8u + i * 0x340u;
        void* const v = func_0015c5c8(engine_func_002bb270(), 1u, 0x7FFFu, 0x0015C6E8u, track);
        if (v == nullptr) {
            for (u32 j = 0u; j < i; ++j) {
                u8* const tj = self + 0xD8u + j * 0x340u;
                void* const vj = *reinterpret_cast<void* const*>(tj + 0x30u);
                if (vj != nullptr) {
                    func_002b4ddc(vj);
                    *reinterpret_cast<void**>(tj + 0x30u) = nullptr;
                }
            }
            for (u32 j = 0u; j < *reinterpret_cast<const u32*>(self + 0xD0u); ++j) {
                u8* const tj = self + 0xD8u + j * 0x340u;
                const u32 t0 = *reinterpret_cast<const u32*>(tj);
                if (t0 != 0u) {
                    ui_func_002a2268(*reinterpret_cast<u8* const*>(self + 0x64u), t0);
                    *reinterpret_cast<u32*>(tj) = 0u;
                }
            }
            return 0u;
        }
        *reinterpret_cast<void**>(track + 0x30u) = v;
    }

    for (u32 ch = 0u; ch < *reinterpret_cast<const u32*>(self + 0xD4u); ++ch) {
        const u8* const dst = self + ch * 0x20u;
        const s32 cnt = static_cast<s32>(dst[0x1AE4u]);
        for (s32 k = 0; k < cnt; ++k) {
            u8* const track = *reinterpret_cast<u8* const*>(dst + 0x1ADCu + static_cast<u32>(k) * 4u);
            void* const voice = *reinterpret_cast<void* const*>(track + 0x30u);
            const u8 mode = dst[0x1AE8u];
            if (mode == 0u || mode == 2u) {
                func_002a2224(voice, 0u);
            } else if (mode == 1u) {
                func_002a2224(voice, 1u);
            }
        }
    }

    for (u32 t = 0u; t < *reinterpret_cast<const u32*>(self + 0xD0u); ++t) {
        if (arr_fp[t] != 0u) {
            func_0015d14c(*reinterpret_cast<void* const*>(self + 0xD8u + t * 0x340u + 0x30u), 0u);
        }
    }
    return 1u;
}

extern "C" void battle_func_002ba948(u8* p);
extern "C" void battle_func_002ba860(void* a0, u8* p);

namespace {

inline void gpu_free_3f5428(void* ptr) {
    using FreeFn = void (*)(u32, u32, u32, void*);
    FreeFn const fn = *reinterpret_cast<FreeFn const*>(0x0044E334u);
    if (fn != nullptr) {
        fn(0x10000u, 0x100u, 0u, ptr);
    }
}

inline void clear_slots_3f5428(u8* gpu, u8* tbl, u32 h, u32 gpu_off, u32 aux_off, u32 cache_off,
                               u32 flag_off, u32 count, bool set_flag_bits) {
    for (u32 i = 0u; i < count; ++i) {
        if (*reinterpret_cast<const u32*>(gpu + gpu_off + i * 4u) == h) {
            *reinterpret_cast<u32*>(gpu + gpu_off + i * 4u) = 0u;
            u8* const ind = *reinterpret_cast<u8* const*>(tbl + 0x8A8u);
            u8* const aux = (ind != nullptr) ? *reinterpret_cast<u8* const*>(ind)
                                             : *reinterpret_cast<u8* const*>(tbl + 8u);
            *reinterpret_cast<u32*>(aux + aux_off + i * 4u) = 0u;
            *reinterpret_cast<u32*>(tbl + cache_off + i * 4u) = 0u;
            if (set_flag_bits && gpu[flag_off + i] != 0u) {
                *reinterpret_cast<u32*>(gpu) |= (0x400u << i);
            }
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x003f5428, 1368)
extern "C" void func_003f5428(s32 count, const u32* handles) {
    u8* const gpu = *reinterpret_cast<u8* const*>(0x004655C0u);
    for (s32 idx = 0; idx < count; ++idx) {
        const u32 h = handles[idx];
        if (h == 0u) {
            continue;
        }

        u8** const tbl_hdr = reinterpret_cast<u8**>(0x004655E8u);
        u8* const tbl = *tbl_hdr;
        const u32 bucket = h & 0x1FFu;
        u8* prev = nullptr;
        u8* node = *reinterpret_cast<u8* const*>(tbl + 0x10u + bucket * 4u);
        while (node != nullptr && *reinterpret_cast<const u32*>(node + 8u) < h) {
            prev = node;
            node = *reinterpret_cast<u8* const*>(node + 0x0Cu);
        }
        if (node == nullptr || *reinterpret_cast<const u32*>(node + 8u) != h) {
            continue;
        }

        u8* const obj = *reinterpret_cast<u8* const*>(node);
        if (obj != nullptr) {
            const u32 kind = *reinterpret_cast<const u32*>(node + 4u);
            if (kind == 0u) {
                clear_slots_3f5428(gpu, tbl, h, 0x5Cu, 4u, 0x810u, 0x104u, 3u, true);
                battle_func_002ba948(obj + 0x34u);
                battle_func_002ba860(*reinterpret_cast<void* const*>(obj + 0x2Cu), obj + 0x34u);
                gpu_free_3f5428(obj);
                *reinterpret_cast<void**>(node) = nullptr;
            } else if (kind == 1u) {
                clear_slots_3f5428(gpu, tbl, h, 0x68u, 0x10u, 0x81Cu, 0x107u, 3u, true);
                for (s32 j = 0; j < 6; ++j) {
                    u8* const p = obj + 0x34u + static_cast<u32>(j) * 0x44u;
                    battle_func_002ba948(p);
                    battle_func_002ba860(*reinterpret_cast<void* const*>(obj + 0x2Cu), p);
                }
                gpu_free_3f5428(obj);
                *reinterpret_cast<void**>(node) = nullptr;
            } else if (kind == 2u) {
                if (*reinterpret_cast<const u32*>(gpu + 0xF4u) == h) {
                    *reinterpret_cast<u32*>(tbl + 0x0Cu) = h;
                    continue;
                }
                gpu_free_3f5428(obj);
                *reinterpret_cast<void**>(node) = nullptr;
            } else if (kind == 3u) {
                clear_slots_3f5428(gpu, tbl, h, 0x74u, 0x1Cu, 0x828u, 0u, 0x20u, false);
                for (s32 i = 0; i < 0x21; ++i) {
                    if (*reinterpret_cast<const u32*>(gpu + 0x10Cu + static_cast<u32>(i) * 4u) ==
                        h) {
                        *reinterpret_cast<u32*>(gpu + 0x10Cu + static_cast<u32>(i) * 4u) = 0u;
                        *reinterpret_cast<u32*>(gpu + 0x190u + static_cast<u32>(i) * 4u) = 0u;
                        *reinterpret_cast<u32*>(gpu) |= 0x4000u;
                    }
                }
                for (u32 k = 0u; k < 6u; ++k) {
                    void* const sub = *reinterpret_cast<void* const*>(obj + 0x804u + k * 4u);
                    if (sub != nullptr) {
                        gpu_free_3f5428(sub);
                    }
                }
                gpu_free_3f5428(obj);
                *reinterpret_cast<void**>(node) = nullptr;
            }
        }

        u32* const min_h = reinterpret_cast<u32*>(0x004655E8u + 4u);
        if (h < *min_h) {
            *min_h = h;
        }
        if (prev != nullptr) {
            *reinterpret_cast<u8**>(prev + 0x0Cu) = *reinterpret_cast<u8* const*>(node + 0x0Cu);
        } else {
            *reinterpret_cast<u8**>(*tbl_hdr + 0x10u + bucket * 4u) =
                *reinterpret_cast<u8* const*>(node + 0x0Cu);
        }
        gpu_free_3f5428(node);
    }
}

struct Ret3FD56C {
    u32 words[6];
};
extern "C" void battle_func_003fd56c(
    Ret3FD56C* out, u8** begin, u8** end, u8* r0_arg,
    u32 a1, u32 a2, u32 f0_ptr_bits, u32 packed, u32 f1_bits);
extern "C" void battle_func_003fe018(u32* out, u8** begin, u8** end, u8* ctx, u32 a1, u32 a2, u32 f0_ptr, u32 packed_flags, u32 f1_bits);
extern "C" void battle_func_00225ba4(u8* ctx, u8* obj, u32 a1, u32 f0_ptr);
extern "C" void func_00286604(u32* dst, const u8* src);
extern "C" void battle_func_002a5078(void* dst, const void* a, const void* b);
extern "C" void battle_func_002c00b4(u8* dst, const u8* src);
extern "C" void engine_func_002b7b34(u32* dst, const u32* src);
extern "C" s32 func_00225b20(u8* owner, u8* item);
extern "C" void func_00225750(void* ctx_buf, u8* item, u32 f0_ptr);
extern "C" void func_00225824(u32 a2, void* arg_buf, u32 byte_arg, u32 flags);
extern "C" void battle_func_00225a74(u8* node, const u8* mat, u32 f0_ptr);

// DECOMP_FUNC(0x003f821c, 1372)
extern "C" void battle_func_003f821c(
    u8* r0_arg,
    u32 a1,
    u32 a2,
    u8* r3_mgr,
    u32 f0_ptr_bits,
    u32 s1,
    u32 s2,
    u32 s3,
    u32 s4,
    u32 f1_bits) {
    if (s4 == 1u || s3 == 1u) {
        u32 packed = (s1 | (s3 & ~0xFFu));
        packed = (packed & ~0xFF00u) | ((s2 << 8) & 0xFF00u);
        u8** begin = *reinterpret_cast<u8***>(r3_mgr + 0x2Cu);
        u8** end = *reinterpret_cast<u8***>(r3_mgr + 0x30u);
        Ret3FD56C out_full;
        if (s4 == 1u && s3 != 1u) {
            battle_func_003fd56c(
                &out_full, begin, end, r0_arg, a1, a2, f0_ptr_bits, packed, f1_bits);
        } else {
            battle_func_003fe018(
                out_full.words, begin, end, r0_arg, a1, a2, f0_ptr_bits, packed, f1_bits);
        }
        return;
    }

    u8** begin = *reinterpret_cast<u8***>(r3_mgr + 0x2Cu);
    u8** end = *reinterpret_cast<u8***>(r3_mgr + 0x30u);
    u32 packed = (s1 | (s4 & ~0xFFu));
    packed = (packed & ~0xFF00u) | ((s2 << 8) & 0xFF00u);
    u8* f0_ptr = reinterpret_cast<u8*>(static_cast<uintptr_t>(f0_ptr_bits));

    for (u8** it = begin; it != end; ++it) {
        u8* obj = *it;
        if (obj == nullptr) {
            continue;
        }
        using GetTypeFn = u32 (*)(u8*);
        u32** vtbl = *reinterpret_cast<u32***>(obj);
        u32 type_id = reinterpret_cast<GetTypeFn>(vtbl[2])(obj);

        u8* matched = nullptr;
        if (type_id == 0x00472288u) {
            matched = obj;
            *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(obj + 0x220u) + 0x18u) = 0u;
        }

        if (obj[0x1F6u] == 0u || (*reinterpret_cast<u32*>(obj + 0x38u) & 1u) == 0u) {
            continue;
        }

        u8* dst_mat = obj + 0x1BCu;
        u8* src_mat = f0_ptr + 0x148u;

        if (matched != nullptr) {
            if (matched[0x230u] == 0u) {
                battle_func_00225ba4(
                    r0_arg, *reinterpret_cast<u8**>(matched + 0x220u), a1, f0_ptr_bits);
            }
            u8* m220 = *reinterpret_cast<u8**>(matched + 0x220u);
            u8* m220_8 = *reinterpret_cast<u8**>(m220 + 8u);
            bool use_286604 = (*reinterpret_cast<u32*>(m220_8 + 0x28u) & 1u) != 0u;
            if (use_286604) {
                u32 buf[16];
                func_00286604(buf, obj + 0x8Cu);
                battle_func_002a5078(dst_mat, src_mat, buf);
            } else if ((*reinterpret_cast<u32*>(obj + 0xF8u) & 0x200u) != 0u) {
                battle_func_002c00b4(dst_mat, src_mat);
            } else {
                u32 m1[16];
                u32 m2[16];
                u32 m3[16];
                func_002a84ec(reinterpret_cast<u8*>(m1), obj + 0x8Cu);
                engine_func_002b7b34(m2, m1);
                battle_func_002a5078(m3, m1, m2);
                battle_func_002a5078(dst_mat, src_mat, m3);
            }

            s32* list_cur = *reinterpret_cast<s32**>(matched + 0x170u);
            s32* list_end = *reinterpret_cast<s32**>(matched + 0x174u);
            u32 flags = (packed & 0xFFu) | obj[0x1F4u];
            if (list_cur == list_end) {
                u8* data = *reinterpret_cast<u8**>(matched + 8u);
                s32 rel = *reinterpret_cast<s32*>(data + 0xB8u);
                u32 count = *reinterpret_cast<u32*>(data + 0xB4u);
                list_cur = (rel != 0) ? reinterpret_cast<s32*>(data + 0xB8u + rel) : nullptr;
                list_end = list_cur + count;
            }
            if (list_cur != list_end) {
                struct BranchACtx {
                    u8* unit;
                    u32 unit_8;
                    u32 a2;
                    u32 f0_ptr;
                    u32 flags;
                };
                BranchACtx bctx;
                bctx.unit = matched;
                bctx.unit_8 = *reinterpret_cast<u32*>(matched + 8u);
                bctx.a2 = a2;
                bctx.f0_ptr = f0_ptr_bits;
                bctx.flags = flags;

                for (; list_cur != list_end; ++list_cur) {
                    s32 rel = *list_cur;
                    u8* item = (rel != 0) ? (reinterpret_cast<u8*>(list_cur) + rel) : nullptr;
                    if (func_00225b20(bctx.unit, item) != 0) {
                        func_00225750(&bctx, item, bctx.f0_ptr);
                        u32 idx = *reinterpret_cast<u32*>(item + 0x1Cu);
                        u8** arr = *reinterpret_cast<u8***>(bctx.unit + 0x164u);
                        u8* q = *reinterpret_cast<u8**>(arr[idx] + 0x2Cu);
                        u32 byte_arg = *reinterpret_cast<u32*>(q + 0x20u) & 0xFFu;
                        struct Call225824Arg {
                            u32 f0;
                            u32 f1;
                            u8* item;
                            u8* owner;
                        } arg_buf = {0u, 0u, item, bctx.unit};
                        func_00225824(bctx.a2, &arg_buf, byte_arg, bctx.flags & 0xFFu);
                    }
                }
            }
        } else {
            if ((*reinterpret_cast<u32*>(obj + 0xF8u) & 0x200u) != 0u) {
                battle_func_002c00b4(dst_mat, src_mat);
            } else {
                u32 m1[16];
                u32 m2[16];
                u32 m3[16];
                func_002a84ec(reinterpret_cast<u8*>(m1), obj + 0x8Cu);
                engine_func_002b7b34(m2, m1);
                battle_func_002a5078(m3, m1, m2);
                battle_func_002a5078(dst_mat, src_mat, m3);
            }

            u32** obj_vtbl = *reinterpret_cast<u32***>(obj);
            u32 t2 = reinterpret_cast<GetTypeFn>(obj_vtbl[2])(obj);
            u32 flag_byte = (t2 == 0x004721E0u) ? ((packed >> 8) & 0xFFu) : (packed & 0xFFu);
            u32 flags = (flag_byte | obj[0x1F4u]) & 0xFFu;

            s32* list_cur = *reinterpret_cast<s32**>(obj + 0x170u);
            s32* list_end = *reinterpret_cast<s32**>(obj + 0x174u);
            if (list_cur == list_end) {
                u8* data = *reinterpret_cast<u8**>(obj + 8u);
                s32 rel = *reinterpret_cast<s32*>(data + 0xB8u);
                u32 count = *reinterpret_cast<u32*>(data + 0xB4u);
                list_cur = (rel != 0) ? reinterpret_cast<s32*>(data + 0xB8u + rel) : nullptr;
                list_end = list_cur + count;
            }
            u8* data = *reinterpret_cast<u8**>(obj + 8u);
            for (; list_cur != list_end; ++list_cur) {
                s32 rel = *list_cur;
                u8* item = (rel != 0) ? (reinterpret_cast<u8*>(list_cur) + rel) : nullptr;
                if (func_00225b20(obj, item) != 0) {
                    s32 rel1 = *reinterpret_cast<s32*>(data + 0xC8u);
                    u8* base1 = (rel1 != 0) ? (data + 0xC8u + rel1) : nullptr;
                    u32 idx0 = *reinterpret_cast<u32*>(item + 0x18u);
                    u8* slot1 = base1 + idx0 * 4u;
                    s32 rel2 = *reinterpret_cast<s32*>(slot1);
                    u8* obj2 = (rel2 != 0) ? (slot1 + rel2) : nullptr;
                    s32 rel3 = *reinterpret_cast<s32*>(obj2 + 0x1Cu);
                    u8* node = (rel3 != 0) ? (obj2 + 0x1Cu + rel3 + 4u) : reinterpret_cast<u8*>(4u);
                    battle_func_00225a74(node, obj + 0x8Cu, f0_ptr_bits);

                    u32 idx = *reinterpret_cast<u32*>(item + 0x1Cu);
                    u8** arr = *reinterpret_cast<u8***>(obj + 0x164u);
                    u8* q = *reinterpret_cast<u8**>(arr[idx] + 0x2Cu);
                    u32 byte_arg = *reinterpret_cast<u32*>(q + 0x20u) & 0xFFu;
                    struct Call225824Arg {
                        u32 f0;
                        u32 f1;
                        u8* item;
                        u8* owner;
                    } arg_buf = {0u, 0u, item, obj};
                    func_00225824(a2, &arg_buf, byte_arg, flags);
                }
            }
        }
    }
}

struct Ret373094 {
    u8* ptr;
    u32 err;
};

extern "C" u8* crt_func_00101208(void* dst, const void* src, u32 elem_size, u32 count, void* copy_ctor);
extern "C" void battle_func_0036fd98();
extern "C" u8* func_0036f2d8(u8** ptr_slot, u8* alloc);
extern "C" void func_00373b40(Ret373094* out, u8* src_wrap, u8* alloc, u8* sub);

// DECOMP_FUNC(0x00373094, 1376)
extern "C" void ui_func_00373094(Ret373094* out, u8* src_wrap, u8* alloc, u32 flags) {
    using AllocFn = u8* (*)(u8*, u32, u32);
    auto call_alloc = [&](u32 size) -> u8* {
        u32** vtbl = *reinterpret_cast<u32***>(alloc);
        return reinterpret_cast<AllocFn>(vtbl[2])(alloc, size, 4u);
    };

    u8* src = *reinterpret_cast<u8**>(src_wrap + 8u);
    u8* dst = call_alloc(0x2D8u);
    if (dst == nullptr) {
        out->ptr = nullptr;
        out->err = 0x80000000u;
        return;
    }

    src = *reinterpret_cast<u8**>(src_wrap + 8u);
    for (u32 off = 0u; off < 0x24u; off += 4u) {
        *reinterpret_cast<u32*>(dst + off) = *reinterpret_cast<const u32*>(src + off);
    }
    ui_func_002bcf58(dst + 0x24u, src + 0x24u, 0xE0u);
    for (u32 off = 0x104u; off < 0x118u; off += 4u) {
        *reinterpret_cast<u32*>(dst + off) = *reinterpret_cast<const u32*>(src + off);
    }
    ui_func_002bcf58(dst + 0x118u, src + 0x118u, 0x50u);
    *reinterpret_cast<u32*>(dst + 0x168u) = *reinterpret_cast<const u32*>(src + 0x168u);

    u8* elem_dst = crt_func_00101208(
        dst + 0x16Cu, src + 0x16Cu, 0x58u, 3u, reinterpret_cast<void*>(battle_func_0036fd98));
    dst = elem_dst - 0x16Cu;

    for (u32 off = 0x274u; off < 0x2D8u; off += 4u) {
        *reinterpret_cast<u32*>(dst + off) = *reinterpret_cast<const u32*>(src + off);
    }

    static const u32 kZeroOffsets[] = {
        0x0Cu, 0x10u, 0x14u,
        0x274u, 0x278u, 0x27Cu, 0x280u, 0x284u, 0x288u, 0x290u, 0x294u,
        0x2A0u, 0x2A4u, 0x2A8u, 0x2ACu, 0x2B0u, 0x2B4u, 0x2B8u, 0x2BCu,
        0x2C0u, 0x2C4u, 0x2C8u, 0x2CCu, 0x2D0u,
    };
    for (u32 off : kZeroOffsets) {
        *reinterpret_cast<u32*>(dst + off) = 0u;
    }

    if ((flags & 1u) != 0u) {
        s32 count = *reinterpret_cast<s32*>(src + 0x290u);
        *reinterpret_cast<s32*>(dst + 0x290u) = count;
        u8* arr = nullptr;
        if (count != 0) {
            arr = call_alloc(static_cast<u32>(count) << 2u);
            if (arr == nullptr) {
                out->ptr = dst;
                out->err = 0x80000000u;
                return;
            }
            *reinterpret_cast<s32*>(dst + 0x294u) = static_cast<s32>(arr - (dst + 0x294u));
        }
        for (s32 i = 0; i < count; ++i) {
            reinterpret_cast<u32*>(arr)[i] = 0u;
        }
        for (s32 i = 0; i < count; ++i) {
            s32 rel_base = *reinterpret_cast<s32*>(src + 0x294u);
            u8* base = (rel_base != 0) ? (src + 0x294u + rel_base) : nullptr;
            u8* slot = base + i * 4;
            s32 rel_elem = *reinterpret_cast<s32*>(slot);
            u8* elem = (rel_elem != 0) ? (slot + rel_elem) : nullptr;
            u32 tag = *reinterpret_cast<u32*>(elem + 8u) & 0xFFu;
            s32 extra_words = 0;
            if (tag == 0u || tag == 1u) {
                extra_words = 1;
            } else if (tag < 5u) {
                extra_words = static_cast<s32>(tag);
            }
            u8* node = call_alloc(0xCu + (static_cast<u32>(extra_words) << 2u));
            if (node == nullptr) {
                out->ptr = dst;
                out->err = 0x80000000u;
                return;
            }
            for (u32 k = 0u; k < 4u; ++k) {
                reinterpret_cast<u32*>(node)[k] = reinterpret_cast<const u32*>(elem)[k];
            }
            for (s32 k = 0; k < extra_words; ++k) {
                *reinterpret_cast<u32*>(node + 0x0Cu + k * 4) =
                    *reinterpret_cast<const u32*>(elem + 0x0Cu + k * 4);
            }
            s32 rel0 = *reinterpret_cast<s32*>(elem);
            if (rel0 != 0) {
                *reinterpret_cast<s32*>(node) = static_cast<s32>((elem + rel0) - node);
            } else {
                *reinterpret_cast<s32*>(node) = 0;
            }
            u8* arr_slot = arr + i * 4;
            *reinterpret_cast<s32*>(arr_slot) = static_cast<s32>(node - arr_slot);
        }
    }

    if ((flags & 0x20u) != 0u) {
        for (s32 i = 0; i < 3; ++i) {
            u8* src_slot = src + 0x274u + i * 4;
            s32 rel = *reinterpret_cast<s32*>(src_slot);
            u8* ptr = (rel != 0) ? (src_slot + rel) : nullptr;
            if (ptr != nullptr) {
                u8* cloned = func_0036f2d8(&ptr, alloc);
                if (cloned == nullptr) {
                    out->ptr = dst;
                    out->err = 0x80000000u;
                    return;
                }
                u8* dst_slot = dst + 0x274u + i * 4;
                *reinterpret_cast<s32*>(dst_slot) = static_cast<s32>(cloned - dst_slot);
            }
        }
    }

    if ((flags & 0x40u) != 0u) {
        s32 rel = *reinterpret_cast<s32*>(src + 0x280u);
        u8* ptr = (rel != 0) ? (src + 0x280u + rel) : nullptr;
        if (ptr != nullptr) {
            u8* cloned = func_0036f2d8(&ptr, alloc);
            if (cloned == nullptr) {
                out->ptr = dst;
                out->err = 0x80000000u;
                return;
            }
            *reinterpret_cast<s32*>(dst + 0x280u) = static_cast<s32>(cloned - (dst + 0x280u));
        }
    }

    if ((flags & 0x780u) != 0u) {
        s32 rel = *reinterpret_cast<s32*>(src + 0x288u);
        u8* sub = (rel != 0) ? (src + 0x288u + rel) : nullptr;
        if (sub != nullptr) {
            u8* sub_dst = call_alloc(0xF4u);
            if (sub_dst == nullptr) {
                out->ptr = dst;
                out->err = 0x80000000u;
                return;
            }
            ui_func_002bcf58(sub_dst, sub, 0xF4u);
            *reinterpret_cast<s32*>(dst + 0x288u) = static_cast<s32>(sub_dst - (dst + 0x288u));
            *reinterpret_cast<u32*>(sub_dst + 0x28u) = 0u;

            if ((flags & 0x100u) != 0u) {
                s32 rel28 = *reinterpret_cast<s32*>(sub + 0x28u);
                u8* sub2 = (rel28 != 0) ? (sub + 0x28u + rel28) : nullptr;
                if (sub2 != nullptr) {
                    Ret373094 sub_res;
                    func_00373b40(&sub_res, src_wrap, alloc, sub2);
                    *reinterpret_cast<s32*>(sub_dst + 0x28u) =
                        (sub_res.ptr != nullptr) ? static_cast<s32>(sub_res.ptr - (sub_dst + 0x28u)) : 0;
                    if ((sub_res.err & 0x80000000u) != 0u) {
                        out->ptr = dst;
                        out->err = 0x80000000u;
                        return;
                    }
                }
            }
        }
    }

    out->ptr = dst;
    out->err = 0u;
}

extern "C" void script_vm_func_002bef14();
extern "C" f32 ui_func_002ba46c(u8* mgr, f32 x);
extern "C" void func_002a37a4(void* dst, const void* a, const void* b);
extern "C" void func_002a3788(void* dst, const void* a, const void* b);
extern "C" void func_0026e9c4(void* quad);

static inline void push_state_335db4(u8* stk, u32 val) {
    u32 top = *reinterpret_cast<u32*>(stk);
    u32 old_val = *reinterpret_cast<u32*>(stk + 8u + top * 4u);
    u32 next = top + 1u;
    *reinterpret_cast<u32*>(stk) = next;
    *reinterpret_cast<u32*>(stk + 8u + next * 4u) = val;
    if (stk[0x18u] != 0u || old_val != val) {
        using Fn = void (*)(u32);
        reinterpret_cast<Fn>(*reinterpret_cast<u32*>(stk + 0x1Cu))(val);
        stk[0x18u] = 0u;
    }
}

static inline void pop_state_335db4(u8* stk) {
    u32 top = *reinterpret_cast<u32*>(stk);
    u32 old_val = *reinterpret_cast<u32*>(stk + 8u + top * 4u);
    u32 next = top - 1u;
    *reinterpret_cast<u32*>(stk) = next;
    u32 new_val = *reinterpret_cast<u32*>(stk + 8u + next * 4u);
    if (stk[0x18u] != 0u || old_val != new_val) {
        using Fn = void (*)(u32);
        reinterpret_cast<Fn>(*reinterpret_cast<u32*>(stk + 0x1Cu))(new_val);
        stk[0x18u] = 0u;
    }
}

static inline void draw_quad_335db4(
    u8* mgr,
    const f32 pmin[3],
    const f32 pmax[3],
    u32 draw_tex_id,
    u32 quad_param) {
    u32 quad[16] = {};
    quad[0] = quad_param;
    quad[5] = quad_param;
    quad[10] = 0x3F800000u;
    quad[15] = 0x3F800000u;
    func_002a37a4(quad, quad, pmin);
    func_002a3788(quad, pmax, quad);
    func_0026e9c4(quad);

    const u8* layout = camp_func_002bf6d0(0x2Du, draw_tex_id);
    s32 hw = *reinterpret_cast<const s16*>(layout + 8u);
    s32 hh = *reinterpret_cast<const s16*>(layout + 10u);
    s32 base_x = static_cast<s32>(ui_func_002ba46c(mgr, 0.3f));
    s32 x = static_cast<s32>(static_cast<f32>(base_x) + static_cast<f32>(-hw) * 0.5f);
    ui_func_002bf460(2u, 0x2Du, draw_tex_id, static_cast<u32>(x), static_cast<u32>(-hh), 6u);
    ui_func_002c1b64(mgr);
    ui_func_002bf710(1.0f);
}

// DECOMP_FUNC(0x00335db4, 1384)
extern "C" u32 ui_func_00335db4(u8* self) {
    if (*reinterpret_cast<u32*>(self) != 8u || *reinterpret_cast<u32*>(self + 0x1Cu) == 0u) {
        return 0u;
    }

    u8* const* g_mgr = reinterpret_cast<u8* const*>(0x0044EA00u);
    push_state_335db4(*g_mgr + 0x124Cu, ui_func_002c5f7c(1u, 0u));
    ui_func_002bf710(1.0f);
    script_vm_func_002bef14();
    camp_func_002bf6d0(0x2Du, 0xBB8u);
    s32 x0 = static_cast<s32>(ui_func_002ba46c(*g_mgr, 0.35f));
    ui_func_002bf460(2u, 0x2Du, 0xBB8u, static_cast<u32>(x0), 0u, 2u);
    pop_state_335db4(*g_mgr + 0x124Cu);
    ui_func_002bf710(1.0f);

    push_state_335db4(*g_mgr + 0x12ACu, battle_func_002c5fa4(6u, 1u, 0u));
    ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x28u));
    script_vm_func_002bef14();
    const u8* bounds_layout = camp_func_002bf6d0(0x2Du, 0x7D2u);
    s32 bw = *reinterpret_cast<const s16*>(bounds_layout + 8u);
    s32 bh = *reinterpret_cast<const s16*>(bounds_layout + 10u);
    f32 pmin[3] = {static_cast<f32>(-bw), static_cast<f32>(-bh), 0.0f};
    f32 pmax[3] = {static_cast<f32>(bw), static_cast<f32>(bh), 0.0f};
    draw_quad_335db4(*g_mgr, pmin, pmax, 0x7D0u, *reinterpret_cast<const u32*>(self + 0x2Cu));

    ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x30u));
    draw_quad_335db4(*g_mgr, pmin, pmax, 0x7D1u, *reinterpret_cast<const u32*>(self + 0x34u));

    pop_state_335db4(*g_mgr + 0x12ACu);
    ui_func_002bf710(1.0f);

    push_state_335db4(*g_mgr + 0x124Cu, ui_func_002c5f7c(1u, 0u));
    ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x20u));
    script_vm_func_002bef14();
    camp_func_002bf6d0(0x2Du, 0x3E8u);
    s32 x1 = static_cast<s32>(ui_func_002ba46c(*g_mgr, 0.28f));
    ui_func_002bf460(2u, 0x2Du, 0x3E8u, static_cast<u32>(x1), 0u, 6u);
    pop_state_335db4(*g_mgr + 0x124Cu);
    ui_func_002bf710(1.0f);

    return 0u;
}

extern "C" s32 script_vm_func_00297674();
extern "C" void script_vm_func_0027fd08(u32 a0);
extern "C" void script_vm_func_0028550c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern "C" void script_vm_func_002766cc(u32 a0);
extern "C" void script_vm_func_002735c8(s32 a0);
extern "C" s32 script_vm_func_0026fbc0();
extern "C" void script_vm_func_002760bc();
extern "C" void script_vm_func_002706e4();
extern "C" void script_vm_func_002bf9e8(u32 a0);
extern "C" u32 script_vm_func_002857e4();
extern "C" s32 script_vm_func_0027da20(u32 a0, u32 a1, u32 a2);
extern "C" u8* script_vm_func_0027d9b8(s32 idx);
extern "C" void script_vm_func_0027d6e4(u32 a0, u32 a1, u32 a2, f32 f);
extern "C" void script_vm_func_002766f0(u32 a0, u32 a1, u32 a2);
extern "C" void script_vm_func_00276bc0(u32 a0);
extern "C" void script_vm_func_00276c24(u32 a0, u32 a1, u32 a2);
extern "C" void script_vm_func_00276088();
extern "C" void script_vm_func_0027fe84(u32 a0);
extern "C" void script_vm_func_00273ab0(u32 a0);
extern "C" void script_vm_func_00273de8();
extern "C" void script_vm_func_0027d35c();
extern "C" u32 script_vm_func_002c2bd0(u32 idx);
extern "C" void script_vm_func_002c2ba4(u32 a0, u32 a1, u32 a2);
extern "C" void script_vm_func_00271280(u32 a0);

static inline void call_28550c_31d6d4(const u8* s) {
    script_vm_func_0028550c(s[0xF8u], s[0xF9u], s[0xFAu], s[0xFBu], s[0xFCu], s[0xFDu]);
}

static inline void finish_c2bd0_31d6d4() {
    if (script_vm_func_002c2bd0(0u) == 3u) {
        script_vm_func_002c2ba4(0u, 10u, 0xFFu);
    }
    if (script_vm_func_002c2bd0(1u) == 3u) {
        script_vm_func_002c2ba4(1u, 10u, 0xFFu);
    }
}

// DECOMP_FUNC(0x0031d6d4, 1400)
extern "C" void script_vm_func_0031d6d4() {
    u8* s = reinterpret_cast<u8*>(0x0049F91Cu);
    s32* g_fd14 = reinterpret_cast<s32*>(0x0049FD14u);
    u8* r4 = *reinterpret_cast<u8* const*>(0x00447E28u);

    auto fail_reset = [&]() {
        g_fd14[0] = -1;
        *reinterpret_cast<u32*>(s + 0x54u) = 0u;
        script_vm_func_002735c8(-1);
    };

    if (s[0x250u] != 0u) {
        s[0x250u] = 0u;
        if (script_vm_func_00297674() == 0) {
            script_vm_func_0027fd08(0x26u);
            *reinterpret_cast<u32*>(r4 + 0x24u) = 0x52u;
            *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
            call_28550c_31d6d4(s);
            script_vm_func_002766cc(1u);
            return;
        }
        fail_reset();
    } else if (s[0x24Du] != 0u) {
        s[0x24Du] = 0u;
        if (script_vm_func_00297674() == 0) {
            call_28550c_31d6d4(s);
            *reinterpret_cast<u32*>(r4 + 0x24u) = 0x2Cu;
            *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
            return;
        }
        fail_reset();
    } else if (s[0x24Eu] != 0u) {
        s[0x24Eu] = 0u;
        if (script_vm_func_00297674() == 0) {
            call_28550c_31d6d4(s);
            r4[0x14u] = 1u;
            script_vm_func_0027fd08(0x26u);
            *reinterpret_cast<u32*>(r4 + 0x24u) = 0x3Cu;
            return;
        }
        fail_reset();
    } else if (s[0x24Fu] != 0u) {
        s[0x24Fu] = 0u;
        script_vm_func_002735c8(-1);
    }

    if (script_vm_func_0026fbc0() != 0) {
        *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
        *reinterpret_cast<u32*>(r4 + 0x24u) = 0x6Fu;
        r4[0x0Du] = 1u;
        return;
    }

    if (*reinterpret_cast<u32*>(s + 0x54u) != 0u) {
        script_vm_func_002760bc();
        *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
        *reinterpret_cast<u32*>(r4 + 0x24u) = 0x6Fu;
        r4[0x14u] = 1u;
        return;
    }

    if (*reinterpret_cast<u32*>(s + 0x50u) != 0u) {
        *reinterpret_cast<u32*>(s + 0x50u) = 0u;
        call_28550c_31d6d4(s);
        u32 t = *reinterpret_cast<u32*>(s);
        u32 sub = *reinterpret_cast<u32*>(s + 4u);
        bool is_special = ((t - 0x1Fu) <= 4u) || ((t - 0x19u) <= 5u) || (t == 5u && sub == 6u);
        if (is_special) {
            s32 b4 = *reinterpret_cast<s32*>(s + 0xB4u);
            if (b4 < 0x63) {
                script_vm_func_002bf9e8(static_cast<u32>(b4) + 0x010000AFu);
            }
            script_vm_func_002706e4();
        } else {
            script_vm_func_002760bc();
        }
        *reinterpret_cast<u32*>(r4 + 0x38u) = *reinterpret_cast<u32*>(s + 0x74u);
        r4[0x0Eu] = 1u;
        *reinterpret_cast<u32*>(r4 + 0x24u) = 0x6Fu;
        *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
        return;
    }

    u8* g_4f4 = *reinterpret_cast<u8* const*>(0x004474F4u);
    if (g_fd14[0] != -1) {
        s8 prev228 = static_cast<s8>(s[0x228u]);
        s[0x228u] = (*reinterpret_cast<u32*>(s + 0x48u) != 0u) ? 1u : 0u;
        u32 r6_val = *reinterpret_cast<u32*>(r4 + 0x30u);
        if (script_vm_func_002857e4() != 0u) {
            r6_val = script_vm_func_002857e4();
        }
        u32 r3_val = *reinterpret_cast<u32*>(r4 + 0x2Cu);
        if (r3_val != static_cast<u32>(g_fd14[0]) ||
            r6_val != static_cast<u32>(g_fd14[1]) ||
            static_cast<s8>(s[0x228u]) != prev228) {
            *reinterpret_cast<u32*>(r4 + 0x24u) = 0x6Fu;
            return;
        }
        s32 idx = script_vm_func_0027da20(r3_val, r6_val, static_cast<u32>(g_fd14[2]));
        u8* g_e88 = *reinterpret_cast<u8* const*>(0x00447E88u);
        if (idx != -1) {
            u8* rec = script_vm_func_0027d9b8(idx);
            f32 f4 = static_cast<f32>(*reinterpret_cast<const s16*>(rec + 4u));
            f32 f6 = static_cast<f32>(*reinterpret_cast<const s16*>(rec + 6u));
            f32 f8 = static_cast<f32>(*reinterpret_cast<const s16*>(rec + 8u));
            f32 fa = static_cast<f32>(*reinterpret_cast<const s16*>(rec + 10u));
            *reinterpret_cast<f32*>(g_e88 + 0x1Cu) = f4;
            *reinterpret_cast<f32*>(g_e88 + 0x20u) = f6;
            *reinterpret_cast<f32*>(g_e88 + 0x24u) = f8;
            *reinterpret_cast<f32*>(g_e88 + 0x28u) = f4;
            *reinterpret_cast<f32*>(g_e88 + 0x2Cu) = f6;
            *reinterpret_cast<f32*>(g_e88 + 0x30u) = f8;
            *reinterpret_cast<f32*>(g_e88 + 0x4Cu) = fa;
            *reinterpret_cast<f32*>(g_e88 + 0x50u) = fa;
            *reinterpret_cast<f32*>(g_4f4 + 0x18u) = fa;
        }
        u32 s8 = *reinterpret_cast<u32*>(s + 0x08u);
        u32 sc = *reinterpret_cast<u32*>(s + 0x0Cu);
        u32 s10 = *reinterpret_cast<u32*>(s + 0x10u);
        script_vm_func_0027d6e4(sc, s10, s8, *reinterpret_cast<f32*>(g_e88 + 0x4Cu));
        script_vm_func_002766f0(sc, s10, s8);
        script_vm_func_00276bc0(sc);
        script_vm_func_002766cc(0u);
        script_vm_func_00276c24(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu);
        script_vm_func_00276088();
        script_vm_func_0027fe84(0u);
        script_vm_func_00273ab0(0u);
        script_vm_func_0027fd08(1u);
        r4[0x47u] = 1u;
        g_4f4[0xA4u] = 1u;
        s[0x229u] = 1u;
        s[0x22Au] = 1u;
        s[0x18u] = 0u;
        s[0x20u] = 0u;
        *reinterpret_cast<u32*>(r4 + 0x24u) = 0x15u;
        *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
        script_vm_func_00273de8();
        script_vm_func_0027d35c();
        finish_c2bd0_31d6d4();
        return;
    }

    u8* g_fc8 = *reinterpret_cast<u8* const*>(0x00432FC8u);
    if (g_fc8[0xC0u] != 0u) {
        g_fc8[0xC0u] = 0u;
        *reinterpret_cast<u32*>(r4 + 0x24u) = 0x1Fu;
        *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
        return;
    }

    script_vm_func_0027fe84(0u);
    script_vm_func_00273ab0(0u);
    script_vm_func_0027fd08(1u);
    r4[0x47u] = 1u;
    g_4f4[0xA4u] = 1u;
    s[0x229u] = 1u;
    s[0x22Au] = 1u;
    s[0x22Bu] = 0u;
    script_vm_func_00273de8();
    s[0x18u] = 0u;
    s[0x20u] = 0u;
    script_vm_func_00271280(0u);
    *reinterpret_cast<u32*>(r4 + 0x24u) = 0x15u;
    *reinterpret_cast<u32*>(r4 + 0x28u) = 0u;
    finish_c2bd0_31d6d4();
}

extern "C" s32 shop_func_0028ec74(u32 id);
extern "C" void shop_func_00230680(u8* list, u16 id, u32 a2, u32 a3, u32 a4);
extern "C" void camp_func_002305c8(u8* sub, u32 a1);
extern "C" void shop_func_0023046c(u8* self, u32 a1);
extern "C" u32 shop_func_002923d0(u32 id);

static inline void add_range_22fe4c(u8* list, u32 start, u32 end) {
    for (u32 id = start; id <= end; ++id) {
        if (shop_func_0028ec74(id) != 0) {
            shop_func_00230680(list, static_cast<u16>(id), 0u, 0u, 0u);
        }
    }
}

// DECOMP_FUNC(0x0022fe4c, 1404)
extern "C" u32 shop_func_0022fe4c(u8* self, u32 a1) {
    *reinterpret_cast<u16*>(self + 0x9CA4u) = 0u;
    u32 mode = *reinterpret_cast<u32*>(self + 0x864u);
    u8* list = self + 0x8CA4u;

    struct Range {
        u16 start;
        u16 end;
    };
    static const Range kMode0[] = {
        {0x001u, 0x03Cu}, {0x03Du, 0x0B4u}, {0x0B5u, 0x12Cu}, {0x30Du, 0x33Eu},
        {0x12Du, 0x1A4u}, {0x1A5u, 0x21Cu}, {0x21Du, 0x294u}, {0x295u, 0x30Cu},
    };
    static const Range kMode1[] = {
        {0x03Du, 0x0B4u}, {0x0B5u, 0x12Cu}, {0x30Du, 0x33Eu},
    };
    static const Range kMode2[] = {
        {0x12Du, 0x1A4u}, {0x1A5u, 0x21Cu}, {0x21Du, 0x294u}, {0x295u, 0x30Cu},
    };
    static const Range kMode3[] = {
        {0x001u, 0x03Cu},
    };

    if (mode == 0u) {
        for (const auto& r : kMode0) {
            add_range_22fe4c(list, r.start, r.end);
        }
    } else if (mode == 1u) {
        for (const auto& r : kMode1) {
            add_range_22fe4c(list, r.start, r.end);
        }
    } else if (mode == 2u) {
        for (const auto& r : kMode2) {
            add_range_22fe4c(list, r.start, r.end);
        }
    } else if (mode == 3u) {
        for (const auto& r : kMode3) {
            add_range_22fe4c(list, r.start, r.end);
        }
    }

    u16 count = *reinterpret_cast<u16*>(self + 0x9CA4u);
    unite_func_002338c4(self + 0xC20u, 10u, count, 0u, 1u, 1u);
    self[0xC2Du] = 1u;
    camp_func_002305c8(self + 0xC20u, 0u);
    shop_func_0023046c(self, a1);

    u32 idx = *reinterpret_cast<u32*>(self + 0x860u);
    s32 item_idx = shop_func_002337a0(self + 0x880u + idx * 0x74u);
    u16 arg = *reinterpret_cast<u16*>(self + 0xC94u + idx * 0x1002u + static_cast<u32>(item_idx) * 4u);
    return shop_func_002923d0(arg);
}

extern "C" void script_vm_func_00280bf8();
extern "C" void engine_func_002526bc(f32* out, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1);
extern "C" void script_vm_func_0027fe84(u32 a0);
extern "C" void engine_func_0024f248(u32 a0, u32 a1);
extern "C" void engine_func_001fa6bc(f32 x, f32 y, f32 z, f32 ang);
extern "C" s32 script_vm_func_0027f10c();
extern "C" s32 ui_func_002bffbc(u32 a0);
extern "C" s32 script_vm_func_00276550();
extern "C" void engine_func_002dfe6c();
extern "C" void script_vm_func_00273a98();
extern "C" s32 script_vm_func_00273a78();
extern "C" void engine_func_002d3dac();
extern "C" void script_vm_func_00276ba4();
extern "C" void script_vm_func_0027fd08(u32 a0);
extern "C" void script_vm_func_0028075c(f32* pos);
extern "C" void script_vm_func_002805d4(f32 x, f32 z);

// DECOMP_FUNC(0x00280054, 1408)
extern "C" void engine_func_00280054() {
    u8* const* g_cam = reinterpret_cast<u8* const*>(0x00447E88u);
    u8* const* g_4f4 = reinterpret_cast<u8* const*>(0x004474F4u);
    u8* s = reinterpret_cast<u8*>(0x0049F91Cu);

    u8* cam = *g_cam;
    f32 prev_pos[3] = {
        *reinterpret_cast<f32*>(cam + 0x28u),
        *reinterpret_cast<f32*>(cam + 0x2Cu),
        *reinterpret_cast<f32*>(cam + 0x30u),
    };
    script_vm_func_00280bf8();

    cam = *g_cam;
    const f32 kThird = 0.33333334f;
    const f32 kSixth = 0.16666667f;
    f32 cx = *reinterpret_cast<f32*>(cam + 0x1Cu);
    f32 cy = *reinterpret_cast<f32*>(cam + 0x20u);
    f32 cz = *reinterpret_cast<f32*>(cam + 0x24u);
    *reinterpret_cast<f32*>(cam + 0x1Cu) = cx + (*reinterpret_cast<f32*>(cam + 0x28u) - cx) * kThird;
    *reinterpret_cast<f32*>(cam + 0x20u) = cy + (*reinterpret_cast<f32*>(cam + 0x2Cu) - cy) * kSixth;
    *reinterpret_cast<f32*>(cam + 0x24u) = cz + (*reinterpret_cast<f32*>(cam + 0x30u) - cz) * kThird;

    s32 state = *reinterpret_cast<s32*>(cam + 4u);
    switch (state) {
        case 0: {
            *reinterpret_cast<u32*>(cam + 0x54u) = 0u;
            *reinterpret_cast<f32*>(cam + 0x58u) = 3.0f;
            cam[0x6Cu] = 0u;
            f32 dist = engine_func_00287d54(
                *reinterpret_cast<f32*>(cam + 0x1Cu),
                *reinterpret_cast<f32*>(cam + 0x20u),
                *reinterpret_cast<f32*>(cam + 0x24u),
                *reinterpret_cast<f32*>(s + 0x84u),
                *reinterpret_cast<f32*>(s + 0x88u),
                *reinterpret_cast<f32*>(s + 0x8Cu));
            u32 dist_bits = 0u;
            __builtin_memcpy(&dist_bits, &dist, 4u);

            cam = *g_cam;
            *reinterpret_cast<u32*>(cam + 0x118u) = *reinterpret_cast<u32*>(s + 0x84u);
            *reinterpret_cast<u32*>(cam + 0x11Cu) = *reinterpret_cast<u32*>(s + 0x88u);
            *reinterpret_cast<u32*>(cam + 0x120u) = *reinterpret_cast<u32*>(s + 0x8Cu);
            f32 base_ang = (static_cast<s32>(dist_bits) < 0x42700000)
                ? *reinterpret_cast<f32*>(cam + 0x4Cu)
                : *reinterpret_cast<f32*>(cam + 0x50u);
            f32 ang = (base_ang + 180.0f) * 0.017453292f;
            *reinterpret_cast<f32*>(cam + 0x118u) += script_vm_func_0028277c(ang) * 100.0f;
            cam = *g_cam;
            *reinterpret_cast<f32*>(cam + 0x120u) += script_vm_func_00282600(ang) * 100.0f;
            cam = *g_cam;
            engine_func_002526bc(
                reinterpret_cast<f32*>(cam + 0x124u),
                *reinterpret_cast<f32*>(cam + 0x28u),
                *reinterpret_cast<f32*>(cam + 0x2Cu),
                *reinterpret_cast<f32*>(cam + 0x30u),
                *reinterpret_cast<f32*>(cam + 0x118u),
                *reinterpret_cast<f32*>(cam + 0x11Cu));
            cam = *g_cam;
            *reinterpret_cast<f32*>(cam + 0x130u) = 30.0f;
            cam[0x115u] = 1u;
            *reinterpret_cast<f32*>(cam + 0x50u) = script_vm_func_00287e4c(
                *reinterpret_cast<f32*>(cam + 0x28u),
                *reinterpret_cast<f32*>(cam + 0x2Cu),
                *reinterpret_cast<f32*>(cam + 0x30u),
                *reinterpret_cast<f32*>(s + 0x84u),
                *reinterpret_cast<f32*>(s + 0x88u),
                *reinterpret_cast<f32*>(s + 0x8Cu));
            script_vm_func_0027fe84(10u);
            *reinterpret_cast<s32*>(*g_4f4 + 0xACu) = -1;
            script_vm_func_002b8b78(0xDBu);
            engine_func_0024f248(1u, *reinterpret_cast<u32*>(s + 0x80u));
            cam = *g_cam;
            engine_func_001fa6bc(
                *reinterpret_cast<f32*>(s + 0x84u),
                *reinterpret_cast<f32*>(s + 0x88u),
                *reinterpret_cast<f32*>(s + 0x8Cu),
                *reinterpret_cast<f32*>(cam + 0x50u) + 180.0f);
            cam = *g_cam;
            *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = 0;
            break;
        }
        case 1: {
            s32 t = *reinterpret_cast<s32*>(cam + 8u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = t;
            engine_func_0024f248(1u, *reinterpret_cast<u32*>(s + 0x80u));
            cam = *g_cam;
            if (*reinterpret_cast<s32*>(cam + 8u) > 2) {
                *reinterpret_cast<u32*>(cam + 0x54u) = 0x1Du;
                *reinterpret_cast<f32*>(cam + 0x58u) = 2.0f;
                *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
                *reinterpret_cast<s32*>(cam + 8u) = 0;
            }
            break;
        }
        case 2: {
            *reinterpret_cast<s32*>(cam + 8u) = *reinterpret_cast<s32*>(cam + 8u) + 1;
            engine_func_0024f248(1u, *reinterpret_cast<u32*>(s + 0x80u));
            if (script_vm_func_0027f10c() != 0) {
                cam = *g_cam;
                *reinterpret_cast<s32*>(cam + 4u) = 10;
                *reinterpret_cast<s32*>(cam + 8u) = 0;
            } else if (ui_func_002bffbc(5u) != 0 || script_vm_func_00276550() != 0) {
                cam = *g_cam;
                u8* p4f4 = *g_4f4;
                *reinterpret_cast<u32*>(p4f4 + 0x18u) = *reinterpret_cast<u32*>(cam + 0x50u);
                *reinterpret_cast<u32*>(p4f4 + 0xACu) = 0u;
                script_vm_func_0027fe84(0u);
                cam = *g_cam;
                *reinterpret_cast<u32*>(cam + 0x54u) = 0u;
                *reinterpret_cast<f32*>(cam + 0x58u) = 5.0f;
                engine_func_0024f248(0u, *reinterpret_cast<u32*>(s + 0x80u));
                engine_func_002dfe6c();
                cam = *g_cam;
                *reinterpret_cast<s32*>(cam + 4u) = 0x5A;
                *reinterpret_cast<s32*>(cam + 8u) = 0;
            }
            break;
        }
        case 10: {
            s[0x22Au] = 0u;
            *reinterpret_cast<u32*>(cam + 0x54u) = 8u;
            *reinterpret_cast<f32*>(cam + 0x58u) = 5.0f;
            *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = 0;
            break;
        }
        case 11: {
            s32 t = *reinterpret_cast<s32*>(cam + 8u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = t;
            if (t == 0x14) {
                script_vm_func_00273a98();
                cam = *g_cam;
                *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
                *reinterpret_cast<s32*>(cam + 8u) = 0;
            }
            break;
        }
        case 12: {
            if (script_vm_func_00273a78() == 0) {
                engine_func_002dfe6c();
                cam = *g_cam;
                u8* p4f4 = *g_4f4;
                *reinterpret_cast<u32*>(p4f4 + 0x18u) = *reinterpret_cast<u32*>(cam + 0x50u);
                *reinterpret_cast<u32*>(p4f4 + 0xACu) = 0u;
                script_vm_func_0027fe84(0u);
                cam = *g_cam;
                *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
                *reinterpret_cast<s32*>(cam + 8u) = 0;
            }
            break;
        }
        case 13: {
            s32 t = *reinterpret_cast<s32*>(cam + 8u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = t;
            if (t == 0x14) {
                engine_func_002d3dac();
                script_vm_func_00276ba4();
                script_vm_func_0027fd08(8u);
            }
            break;
        }
        case 0x5A: {
            *reinterpret_cast<s32*>(cam + 4u) = state + 1;
            *reinterpret_cast<s32*>(cam + 8u) = 0;
            break;
        }
        case 0x5B: {
            engine_func_002d3dac();
            cam = *g_cam;
            *reinterpret_cast<s32*>(cam + 4u) = *reinterpret_cast<s32*>(cam + 4u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = 0;
            break;
        }
        case 0x5C: {
            s32 t = *reinterpret_cast<s32*>(cam + 8u) + 1;
            *reinterpret_cast<s32*>(cam + 8u) = t;
            if (t > 3) {
                script_vm_func_0027fd08(1u);
            }
            break;
        }
        default:
            break;
    }

    cam = *g_cam;
    if (cam[0x115u] != 0u) {
        f32 d = engine_func_00287d54(
            *reinterpret_cast<f32*>(cam + 0x118u),
            *reinterpret_cast<f32*>(cam + 0x11Cu),
            *reinterpret_cast<f32*>(cam + 0x120u),
            *reinterpret_cast<f32*>(cam + 0x28u),
            *reinterpret_cast<f32*>(cam + 0x2Cu),
            *reinterpret_cast<f32*>(cam + 0x30u));
        cam = *g_cam;
        f32 step = *reinterpret_cast<f32*>(cam + 0x130u);
        if (d <= step) {
            *reinterpret_cast<u32*>(cam + 0x28u) = *reinterpret_cast<u32*>(cam + 0x118u);
            *reinterpret_cast<u32*>(cam + 0x2Cu) = *reinterpret_cast<u32*>(cam + 0x11Cu);
            *reinterpret_cast<u32*>(cam + 0x30u) = *reinterpret_cast<u32*>(cam + 0x120u);
            cam[0x115u] = 0u;
        } else {
            *reinterpret_cast<f32*>(cam + 0x28u) += *reinterpret_cast<f32*>(cam + 0x124u) * step;
            *reinterpret_cast<f32*>(cam + 0x2Cu) += *reinterpret_cast<f32*>(cam + 0x128u) * step;
            *reinterpret_cast<f32*>(cam + 0x30u) += *reinterpret_cast<f32*>(cam + 0x12Cu) * step;
        }
        *reinterpret_cast<f32*>(cam + 0x34u) = prev_pos[0];
        *reinterpret_cast<f32*>(cam + 0x38u) = prev_pos[1];
        *reinterpret_cast<f32*>(cam + 0x3Cu) = prev_pos[2];
        if (script_vm_func_0027f6fc(
                reinterpret_cast<f32*>(cam + 0x28u),
                reinterpret_cast<f32*>(cam + 0x34u)) != 0u) {
            cam = *g_cam;
            cam[0x115u] = 0u;
        }
    }

    cam = *g_cam;
    script_vm_func_0028075c(reinterpret_cast<f32*>(cam + 0x28u));
    cam = *g_cam;
    script_vm_func_002805d4(*reinterpret_cast<f32*>(cam + 0x1Cu), *reinterpret_cast<f32*>(cam + 0x24u));
}

extern "C" void battle_func_002ad6d8(f32* out, const f32* mat, const f32* in);
extern "C" f32 ui_func_002820a4(f32 dx, f32 dz);

static inline void lut_sincos_30fb3c(f32 a, bool neg_sin, f32& out_s, f32& out_c) {
    u32 bits = 0u;
    __builtin_memcpy(&bits, &a, 4u);
    while (static_cast<s32>(bits) >= 0x47800000) {
        a -= 65536.0f;
        __builtin_memcpy(&bits, &a, 4u);
    }
    u32 idx_full = static_cast<u32>(a) & 0xFFFFu;
    f32 frac = a - static_cast<f32>(idx_full);
    const f32* e = reinterpret_cast<const f32*>(0x00407FC0u) + (idx_full & 0xFFu) * 4u;
    f32 s = e[0] + frac * e[2];
    f32 c = e[1] + frac * e[3];
    out_s = neg_sin ? -s : s;
    out_c = c;
}

// DECOMP_FUNC(0x0030fb3c, 1420)
extern "C" void battle_func_0030fb3c(u8* self, u32 mode, f32 hw, f32 hh) {
    u32 kind = *reinterpret_cast<u32*>(self + 0x10u);
    if (kind != 0u && kind != 1u) {
        return;
    }

    const f32 kScale = 0.71111113f;
    f32 ang_y = 0.0f;
    if (kind == 1u) {
        ang_y = *reinterpret_cast<f32*>(self + 0x74u) * kScale;
    } else {
        u8* p4f4 = *reinterpret_cast<u8* const*>(0x004474F4u);
        f32 dx = *reinterpret_cast<f32*>(p4f4 + 0x4Cu) - *reinterpret_cast<f32*>(self + 0x68u);
        f32 dz = *reinterpret_cast<f32*>(p4f4 + 0x54u) - *reinterpret_cast<f32*>(self + 0x70u);
        ang_y = ui_func_002820a4(dx, dz) * 57.32484f * kScale;
    }

    f32 s0, c0, s1, c1, s2, c2;
    lut_sincos_30fb3c(0.0f, false, s0, c0);
    lut_sincos_30fb3c(ang_y < 0.0f ? -ang_y : ang_y, ang_y < 0.0f, s1, c1);
    lut_sincos_30fb3c(0.0f, false, s2, c2);

    f32 mat[3][4] = {
        {c2 * c1, (s0 * c2) * s1 - (c0 * s2), (s0 * s2) + (c0 * c2) * s1, 0.0f},
        {s2 * c1, (c0 * c2) + (s0 * s2) * s1, (c0 * s2) * s1 - (s0 * c2), 0.0f},
        {-s1,     s0 * c1,                    c0 * c1,                    0.0f},
    };

    f32 corners[4][3];
    const f32 in_corners[4][3] = {
        {-hw,  hh, 0.0f},
        {-hw, -hh, 0.0f},
        { hw,  hh, 0.0f},
        { hw, -hh, 0.0f},
    };
    f32 ox = *reinterpret_cast<f32*>(self + 0x68u);
    f32 oy = *reinterpret_cast<f32*>(self + 0x6Cu);
    f32 oz = *reinterpret_cast<f32*>(self + 0x70u);

    for (u32 i = 0u; i < 4u; ++i) {
        battle_func_002ad6d8(corners[i], &mat[0][0], in_corners[i]);
        corners[i][0] += ox;
        corners[i][1] += oy;
        corners[i][2] += oz;
    }

    u32 dst_off = (mode == 1u) ? 0xF0u : 0x120u;
    for (u32 i = 0u; i < 4u; ++i) {
        f32* dst = reinterpret_cast<f32*>(self + dst_off + i * 12u);
        dst[0] = corners[i][0];
        dst[1] = corners[i][1];
        dst[2] = corners[i][2];
    }
}

extern "C" u32 __h18_lift_0031008c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031008c");
extern "C" u32 __h18_lift_0031008c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0xffu;
    r1 = 0x3cu;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0x3cu;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0x432cc8u;
    r1 = 0x4u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x14cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" void func_002a1ef8(u32* dst, const u32* src);
extern "C" void func_002a1d48(u32* dst, const u32* src);
extern "C" void func_002a1b98(u32* dst, const u32* src);
extern "C" void func_002a1a08(u32* dst, const u32* src);

static inline void apply_param_3748d4(u8* self, const u8* pdef, const u8* val_entry) {
    s32 bit_or_reg = *reinterpret_cast<const s32*>(pdef + 8u);
    bool is_slot_2c = (pdef[5u] != 0u);
    u32 kind = *reinterpret_cast<const u32*>(val_entry) & 0xFFu;
    const u32* val_ptr = reinterpret_cast<const u32*>(val_entry + 4u);

    if (kind == 0u) {
        u32* target_bits = reinterpret_cast<u32*>(self + (is_slot_2c ? 0x2Cu : 0x14u));
        if (*val_ptr != 0u) {
            *target_bits |= (1u << bit_or_reg);
        } else {
            *target_bits &= ~(1u << bit_or_reg);
        }
        return;
    }

    if (kind > 4u) {
        return;
    }

    u32** g_cmd = reinterpret_cast<u32**>(0x004652A0u);
    u32* cmd = *g_cmd;
    cmd[0] = static_cast<u32>(bit_or_reg) + 0x80000000u;
    cmd[1] = is_slot_2c ? 0x804F0290u : 0x804F02C0u;
    if (kind == 1u) {
        func_002a1ef8(cmd + 2, val_ptr);
    } else if (kind == 2u) {
        func_002a1d48(cmd + 2, val_ptr);
    } else if (kind == 3u) {
        func_002a1b98(cmd + 2, val_ptr);
    } else {
        func_002a1a08(cmd + 2, val_ptr);
    }
    *g_cmd = cmd + 6;
}

// DECOMP_FUNC(0x003748d4, 1420)
extern "C" void func_003748d4(u8* self, u8* src) {
    u8* data = *reinterpret_cast<u8**>(self + 8u);
    s32 param_count = *reinterpret_cast<s32*>(data + 0x14u);
    s32 rel_params = *reinterpret_cast<s32*>(data + 0x18u);
    s32* params = (rel_params != 0) ? reinterpret_cast<s32*>(data + 0x18u + rel_params) : nullptr;

    u8 applied[64] = {};

    s32 ov_count = *reinterpret_cast<s32*>(src + 0x290u);
    s32 rel_ov = *reinterpret_cast<s32*>(src + 0x294u);
    s32* ov_arr = (rel_ov != 0) ? reinterpret_cast<s32*>(src + 0x294u + rel_ov) : nullptr;
    s32* ov_end = ov_arr + ov_count;

    for (s32* it = ov_arr; it != ov_end; ++it) {
        s32 rel_item = *it;
        u8* ov = (rel_item != 0) ? (reinterpret_cast<u8*>(it) + rel_item) : nullptr;
        s32 idx = *reinterpret_cast<s32*>(ov + 4u);
        if (idx < 0 || idx >= param_count) {
            continue;
        }
        s32 rel_p = params[idx];
        u8* pdef = (rel_p != 0) ? (reinterpret_cast<u8*>(&params[idx]) + rel_p) : nullptr;
        if (pdef[4u] == 0u || *reinterpret_cast<s32*>(pdef + 8u) < 0) {
            continue;
        }
        apply_param_3748d4(self, pdef, ov + 8u);
        applied[idx] = 1u;
    }

    for (s32 i = 0; i < param_count; ++i) {
        if (applied[i] != 0u) {
            continue;
        }
        s32 rel_p = params[i];
        u8* pdef = (rel_p != 0) ? (reinterpret_cast<u8*>(&params[i]) + rel_p) : nullptr;
        if (pdef[4u] == 0u || *reinterpret_cast<s32*>(pdef + 8u) < 0) {
            continue;
        }
        apply_param_3748d4(self, pdef, pdef + 0x0Cu);
    }
}

extern "C" u32 engine_func_002c0bcc(u32 max_val);

// DECOMP_FUNC(0x00395a4c, 1420)
extern "C" void engine_func_00395a4c(u8* self) {
    u8* obj = *reinterpret_cast<u8**>(self + 0x0Cu);
    u32 r = engine_func_002c0bcc(0x63u);

    if ((r % 10u) != 0u) {
        u32 deg = engine_func_002c0bcc(0x168u);
        f32 ay = static_cast<f32>(deg) * 0.71111113f;

        f32 s0, c0, s1, c1, s2, c2;
        lut_sincos_30fb3c(0.0f, false, s0, c0);
        lut_sincos_30fb3c(ay < 0.0f ? -ay : ay, ay < 0.0f, s1, c1);
        lut_sincos_30fb3c(0.0f, false, s2, c2);

        f32 mat[3][4] = {
            {c2 * c1, (s0 * c2) * s1 - (c0 * s2), (s0 * s2) + (c0 * c2) * s1, 0.0f},
            {s2 * c1, (c0 * c2) + (s0 * s2) * s1, (c0 * s2) * s1 - (s0 * c2), 0.0f},
            {-s1,     s0 * c1,                    c0 * c1,                    0.0f},
        };
        f32 in_v[3] = {1.0f, 0.0f, 0.0f};
        f32 out_v[3];
        battle_func_002ad6d8(out_v, &mat[0][0], in_v);

        f32* dst = reinterpret_cast<f32*>(self + 0x10u);
        dst[0] = out_v[0] * 40.0f;
        dst[1] = out_v[1] * 40.0f;
        dst[2] = out_v[2] * 40.0f;
        return;
    }

    u8* cam = *reinterpret_cast<u8* const*>(0x00447E88u);
    f32 dx = *reinterpret_cast<f32*>(cam + 0x1Cu) - *reinterpret_cast<f32*>(obj + 0x28u);
    f32 dy = *reinterpret_cast<f32*>(cam + 0x20u) - *reinterpret_cast<f32*>(obj + 0x2Cu);
    f32 dz = *reinterpret_cast<f32*>(cam + 0x24u) - *reinterpret_cast<f32*>(obj + 0x30u);
    f32 inv_len = 1.0f / __builtin_sqrtf(dx * dx + dy * dy + dz * dz);

    f32* dst = reinterpret_cast<f32*>(self + 0x10u);
    dst[0] = (dx * inv_len) * 40.0f;
    dst[1] = (dy * inv_len) * 40.0f;
    dst[2] = (dz * inv_len) * 40.0f;
}

extern "C" u32 __h18_lift_00395d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00395d60");
extern "C" u32 __h18_lift_00395d60(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x3f360b61u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = 0x0u;
    r7 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[2] = s[1];
    s[16] = 0x447a0000u;
    r0 = _cfg_rd32((r0 + 0xcu));
    sp = (sp) - (0x40u);
    r12 = 0x0u;
    r4 = (r0) + (0x24u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    r0 = 0x47800000u;
    r3 = r7;
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[7] = s[1];
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    s[3] = 0x47800000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00395dd4; }
L_00395dc4:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00395dc4; }
L_00395dd4:;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00395df0; }
L_00395de0:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00395de0; }
L_00395df0:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r8 = 0x407fc0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = ((r0) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = r0;
    r0 = (r0) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    s[4] = r2;
    r0 = (r8) + ((r0 << 4u));
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r2 = (r2) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r1 = (r8) + ((r1 << 4u));
    s[9] = _cfg_rd32(r0);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r2 = (r8) + ((r2 << 4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    s[6] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r1);
    s[8] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    { u32 _b = r0;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0x8u);
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[10])));
    { u32 _b = r2;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[13])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[14])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[15])));
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[1] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32((-_cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[8]);
    s[3] = s[0];
    _cfg_wr32((sp + 0x20u), s[6]);
    _cfg_wr32((sp + 0x34u), s[9]);
    _cfg_wr32((sp + 0x38u), s[5]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = s[10];
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[10]) * _cfg_f32(s[4])));
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x28u), s[1]);
    _cfg_wr32((sp + 0x18u), s[3]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x30u), s[11]);
    _cfg_wr32((sp + 0x1cu), r3);
    _cfg_wr32((sp + 0x2cu), r3);
    s[0] = 0x3f800000u;
    _cfg_wr32((sp + 0x3cu), r3);
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[7]);
    r2 = sp;
    _cfg_wr32((sp + 0x8u), s[7]);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    r0 = 0x447e88u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[2] = _cfg_rd32((sp + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x8u), s[2]);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1cu);
    s[3] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32(sp, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x4u);
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = s[0];
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r5;
    r0 = __h18_call_00395a4c(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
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

static inline u8* resolve_rel_node_3fd56c(u8* data, u8* item, u8** out_obj2) {
    s32 rel1 = *reinterpret_cast<s32*>(data + 0xC8u);
    u8* base1 = (rel1 != 0) ? (data + 0xC8u + rel1) : nullptr;
    u32 idx0 = *reinterpret_cast<u32*>(item + 0x18u);
    u8* slot1 = base1 + idx0 * 4u;
    s32 rel2 = *reinterpret_cast<s32*>(slot1);
    u8* obj2 = (rel2 != 0) ? (slot1 + rel2) : nullptr;
    *out_obj2 = obj2;
    s32 rel3 = *reinterpret_cast<s32*>(obj2 + 0x1Cu);
    return (rel3 != 0) ? (obj2 + 0x1Cu + rel3 + 4u) : reinterpret_cast<u8*>(4u);
}

static inline void call_225824_3fd56c(u32 a2, u8* owner, u8* item, u32 byte_arg, u32 flags) {
    struct Call225824Arg {
        u32 f0;
        u32 f1;
        u8* item;
        u8* owner;
    } arg_buf = {0u, 0u, item, owner};
    func_00225824(a2, &arg_buf, byte_arg, flags);
}

// DECOMP_FUNC(0x003fd56c, 1432)
extern "C" void battle_func_003fd56c(
    Ret3FD56C* out,
    u8** begin,
    u8** end,
    u8* r0_arg,
    u32 a1,
    u32 a2,
    u32 f0_ptr_bits,
    u32 packed,
    u32 f1_bits) {
    u8* f0_ptr = reinterpret_cast<u8*>(static_cast<uintptr_t>(f0_ptr_bits));

    for (u8** it = begin; it != end; ++it) {
        u8* obj = *it;
        u8* matched = nullptr;
        if (obj != nullptr) {
            using GetTypeFn = u32 (*)(u8*);
            u32** vtbl = *reinterpret_cast<u32***>(obj);
            u32 type_id = reinterpret_cast<GetTypeFn>(vtbl[2])(obj);
            if (type_id == 0x00472288u) {
                matched = obj;
                *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(obj + 0x220u) + 0x18u) = 0u;
            }
        }

        if (obj[0x1F6u] == 0u || (*reinterpret_cast<u32*>(obj + 0x38u) & 1u) == 0u) {
            continue;
        }

        u8* dst_mat = obj + 0x1BCu;
        u8* src_mat = f0_ptr + 0x148u;

        if (matched != nullptr) {
            if (matched[0x230u] == 0u) {
                battle_func_00225ba4(
                    r0_arg, *reinterpret_cast<u8**>(matched + 0x220u), a1, f0_ptr_bits);
            }
            u8* m220 = *reinterpret_cast<u8**>(matched + 0x220u);
            u8* m220_8 = *reinterpret_cast<u8**>(m220 + 8u);
            if ((*reinterpret_cast<u32*>(m220_8 + 0x28u) & 1u) != 0u) {
                u32 buf[16];
                func_00286604(buf, obj + 0x8Cu);
                battle_func_002a5078(dst_mat, src_mat, buf);
            } else if ((*reinterpret_cast<u32*>(obj + 0xF8u) & 0x200u) != 0u) {
                battle_func_002c00b4(dst_mat, src_mat);
            } else {
                u32 m1[16], m2[16], m3[16];
                func_002a84ec(reinterpret_cast<u8*>(m1), obj + 0x8Cu);
                engine_func_002b7b34(m2, m1);
                battle_func_002a5078(m3, m1, m2);
                battle_func_002a5078(dst_mat, src_mat, m3);
            }

            s32* list_cur = *reinterpret_cast<s32**>(matched + 0x170u);
            s32* list_end = *reinterpret_cast<s32**>(matched + 0x174u);
            u32 flags = ((packed & 0xFFu) | obj[0x1F4u]) & 0xFFu;
            u8* data = *reinterpret_cast<u8**>(matched + 8u);
            if (list_cur == list_end) {
                s32 rel = *reinterpret_cast<s32*>(data + 0xB8u);
                u32 count = *reinterpret_cast<u32*>(data + 0xB4u);
                list_cur = (rel != 0) ? reinterpret_cast<s32*>(data + 0xB8u + rel) : nullptr;
                list_end = list_cur + count;
            }
            for (; list_cur != list_end; ++list_cur) {
                s32 rel = *list_cur;
                u8* item = (rel != 0) ? (reinterpret_cast<u8*>(list_cur) + rel) : nullptr;
                if (func_00225b20(matched, item) != 0) {
                    u32 idx = *reinterpret_cast<u32*>(item + 0x1Cu);
                    u8** arr = *reinterpret_cast<u8***>(matched + 0x164u);
                    u8* q = *reinterpret_cast<u8**>(arr[idx] + 0x2Cu);
                    u32 byte_arg = *reinterpret_cast<u32*>(q + 0x20u) & 0xFFu;
                    if (byte_arg == 1u) {
                        u8* obj2 = nullptr;
                        u8* node = resolve_rel_node_3fd56c(data, item, &obj2);
                        const u8* mat_arg = matched + 0x8Cu;
                        if (*reinterpret_cast<u32*>(obj2 + 0x2Cu) == 1u) {
                            s32 rel_a = *reinterpret_cast<s32*>(obj2 + 0x30u);
                            u8* p_a = (rel_a != 0) ? (obj2 + 0x30u + rel_a) : nullptr;
                            s32 rel_b = *reinterpret_cast<s32*>(p_a);
                            u8* p_b = (rel_b != 0) ? (p_a + rel_b) : nullptr;
                            s32 rel_c = *reinterpret_cast<s32*>(p_b + 4u);
                            u8* p_c = (rel_c != 0) ? (p_b + 4u + rel_c) : nullptr;
                            u32 mat_idx = *reinterpret_cast<u32*>(p_c);
                            using Fn1C = u8* (*)(u8*);
                            u8* res = reinterpret_cast<Fn1C>((*reinterpret_cast<u32***>(m220))[7])(m220);
                            u8* mat_base = *reinterpret_cast<u8**>(res + 4u);
                            mat_arg = mat_base + mat_idx * 48u;
                        }
                        battle_func_00225a74(node, mat_arg, f0_ptr_bits);
                    }
                    call_225824_3fd56c(a2, matched, item, byte_arg, flags);
                }
            }
        } else {
            if ((*reinterpret_cast<u32*>(obj + 0xF8u) & 0x200u) != 0u) {
                battle_func_002c00b4(dst_mat, src_mat);
            } else {
                u32 m1[16], m2[16], m3[16];
                func_002a84ec(reinterpret_cast<u8*>(m1), obj + 0x8Cu);
                engine_func_002b7b34(m2, m1);
                battle_func_002a5078(m3, m1, m2);
                battle_func_002a5078(dst_mat, src_mat, m3);
            }

            using GetTypeFn = u32 (*)(u8*);
            u32** obj_vtbl = *reinterpret_cast<u32***>(obj);
            u32 t2 = reinterpret_cast<GetTypeFn>(obj_vtbl[2])(obj);
            u32 flag_byte = (t2 == 0x004721E0u) ? ((packed >> 8) & 0xFFu) : (packed & 0xFFu);
            u32 flags = (flag_byte | obj[0x1F4u]) & 0xFFu;

            s32* list_cur = *reinterpret_cast<s32**>(obj + 0x170u);
            s32* list_end = *reinterpret_cast<s32**>(obj + 0x174u);
            u8* data = *reinterpret_cast<u8**>(obj + 8u);
            if (list_cur == list_end) {
                s32 rel = *reinterpret_cast<s32*>(data + 0xB8u);
                u32 count = *reinterpret_cast<u32*>(data + 0xB4u);
                list_cur = (rel != 0) ? reinterpret_cast<s32*>(data + 0xB8u + rel) : nullptr;
                list_end = list_cur + count;
            }
            for (; list_cur != list_end; ++list_cur) {
                s32 rel = *list_cur;
                u8* item = (rel != 0) ? (reinterpret_cast<u8*>(list_cur) + rel) : nullptr;
                if (func_00225b20(obj, item) != 0) {
                    u32 idx = *reinterpret_cast<u32*>(item + 0x1Cu);
                    u8** arr = *reinterpret_cast<u8***>(obj + 0x164u);
                    u8* q = *reinterpret_cast<u8**>(arr[idx] + 0x2Cu);
                    u32 byte_arg = *reinterpret_cast<u32*>(q + 0x20u) & 0xFFu;
                    if (byte_arg == 1u) {
                        u8* obj2 = nullptr;
                        u8* node = resolve_rel_node_3fd56c(data, item, &obj2);
                        battle_func_00225a74(node, obj + 0x8Cu, f0_ptr_bits);
                    }
                    call_225824_3fd56c(a2, obj, item, byte_arg, flags);
                }
            }
        }
    }

    out->words[0] = reinterpret_cast<u32>(r0_arg);
    out->words[1] = a1;
    out->words[2] = a2;
    out->words[3] = f0_ptr_bits;
    out->words[4] = packed;
    out->words[5] = f1_bits;
}

extern "C" u32 func_003b0c30(u8* self);
extern "C" u32 func_003b0b84(u8* self);
extern "C" u32 func_001ed7c0(u8* buf, u64* out_val, u16* out_sz);
extern "C" void func_003b0f14(u8* self);
extern "C" void func_0022c6f8(u8* dst, u32 val, u32 size);
extern "C" u32 func_003b11a8(u8* self, u8* buf, u32* consumed, u32 limit);
extern "C" u32 func_003b0fd8(u8* self, u8* buf, u32* consumed, u32 limit);
extern "C" u32 func_003b2538(u8* self, u8* buf, u32* consumed, u32 limit);

static inline void reset_reader_3b05cc(u8* self) {
    for (u32 i = 0u; i < 4u; ++i) {
        reinterpret_cast<u32*>(self)[i] = 0u;
    }
    *reinterpret_cast<u32*>(self + 0x1478u) = 0x40u;
    *reinterpret_cast<u32*>(self + 0x147Cu) = 0x10000u;
    self[0x1487u] = 0u;
    self[0x1489u] = 0u;
}

// DECOMP_FUNC(0x003b05cc, 1464)
extern "C" u32 func_003b05cc(u8* self) {
    u8* reader = *reinterpret_cast<u8**>(self + 0x1470u);
    u8* buf = nullptr;
    u32 len = 0u;

    using VtblRead = u32 (*)(u8*, u8**, u32*);
    using VtblAck = u32 (*)(u8*, u32);
    using VtblCheck = u32 (*)(u8*);
    using LogFn = void (*)(const char*);

    auto vtbl = [&]() -> u32** { return *reinterpret_cast<u32***>(reader); };
    auto ack = [&](u32 n) -> bool {
        return reinterpret_cast<VtblAck>(vtbl()[6])(reader, n) != 0u;
    };

    if (reinterpret_cast<VtblRead>(vtbl()[5])(reader, &buf, &len) == 0u) {
        if (reinterpret_cast<VtblCheck>(vtbl()[10])(reader) == 0u) {
            return 1u;
        }
        return (func_003b0c30(self) != 0u) ? 3u : 0x44u;
    }

    if (buf == nullptr || len == 0u) {
        if (self[0x1488u] != 0u) {
            *reinterpret_cast<u32*>(self + 0x147Cu) = 0x10000u;
            if (func_003b0b84(self) == 0u) {
                return 0x44u;
            }
            if (!ack(0u)) {
                return 0x80u;
            }
            return (self[0x1487u] != 0u) ? 0u : 2u;
        }
        reset_reader_3b05cc(self);
        return ack(0u) ? 2u : 0x80u;
    }

    if (self[0x1487u] != 0u) {
        u32 pkt_rem = *reinterpret_cast<u32*>(self + 0x1474u);
        if (pkt_rem != 0u) {
            bool ok = (self[0x1485u] != 0u) ? (len <= pkt_rem) : (pkt_rem == len);
            if (!ok) {
                LogFn log_fn = *reinterpret_cast<LogFn*>(self + 0x1480u);
                if (log_fn != nullptr) {
                    const char* msg = (self[0x1485u] != 0u)
                        ? reinterpret_cast<const char*>(0x0040FF30u)
                        : reinterpret_cast<const char*>(0x0040FECCu);
                    log_fn(msg);
                }
                reset_reader_3b05cc(self);
                return 0x49u;
            }
        }
    } else {
        if (len < 0x0Eu) {
            return ack(len) ? 0u : 0x80u;
        }
        u8* cur = buf;
        u8* limit = buf + len - 0x0Du;
        for (;;) {
            u64 hdr_val = 0u;
            u16 hdr_sz = 0u;
            if (func_001ed7c0(cur, &hdr_val, &hdr_sz) != 0u) {
                self[0x1486u] = ((hdr_val >> 63) != 0u) ? 1u : 0u;
                if (hdr_sz < 0x10u) {
                    reset_reader_3b05cc(self);
                    return 0x49u;
                }
                self[0x1487u] = 1u;
                return ack(static_cast<u32>(cur - buf)) ? 0u : 0x80u;
            }
            if (self[0x1488u] != 0u) {
                return ack(len) ? 2u : 0x80u;
            }
            ++cur;
            if (cur == limit) {
                return ack(static_cast<u32>(limit - buf)) ? 2u : 0x80u;
            }
        }
    }

    u32 consumed = 0u;
    u64 hdr_val = 0u;
    u16 hdr_sz = 0u;
    if (len > 0x0Eu && func_001ed7c0(buf, &hdr_val, &hdr_sz) != 0u) {
        if ((hdr_val >> 63) != 0u) {
            self[0x1486u] = 1u;
            hdr_val &= 0x7FFFFFFFFFFFFFFFULL;
        } else {
            self[0x1486u] = 0u;
        }
        if (hdr_sz < 0x10u) {
            reset_reader_3b05cc(self);
            return 0x49u;
        }
        if (hdr_val != 0u) {
            u64 cur_val = *reinterpret_cast<u64*>(self);
            if (cur_val != 0u && *reinterpret_cast<u64*>(self + 8u) == 0u) {
                *reinterpret_cast<u64*>(self + 8u) = hdr_val - cur_val;
            }
            *reinterpret_cast<u64*>(self) = hdr_val;
            if (func_003b0c30(self) == 0u) {
                return 0x44u;
            }
            func_003b0f14(self);
            func_0022c6f8(self + 0x1434u, 0u, *reinterpret_cast<u32*>(self + 0x1440u));
            *reinterpret_cast<u32*>(self + 0x1440u) = 0u;
            *reinterpret_cast<u32*>(self + 0x1478u) = 0x40u;
        }

        u32 prev_pkt = *reinterpret_cast<u32*>(self + 0x1474u);
        if (prev_pkt != hdr_sz) {
            *reinterpret_cast<u32*>(self + 0x1474u) = hdr_sz;
            if (reinterpret_cast<VtblAck>(vtbl()[2])(reader, hdr_sz) == 0u) {
                LogFn log_fn = *reinterpret_cast<LogFn*>(self + 0x1480u);
                if (log_fn != nullptr) {
                    log_fn("error: reader could not change its packet size\n");
                }
                return 0x42u;
            }
            if (prev_pkt < hdr_sz) {
                return 0u;
            }
        }

        consumed = 0x0Eu;
        u32 pkt_sz = *reinterpret_cast<u32*>(self + 0x1474u);
        u32 rem = (len < pkt_sz) ? len : pkt_sz;
        for (;;) {
            u32 r = func_003b11a8(self, buf, &consumed, rem);
            if (r == 0x100u) {
                break;
            }
            if (r != 0u) {
                return r;
            }
        }
        if (consumed > rem) {
            return 0x43u;
        }
    }

    u32 r_body = func_003b0fd8(self, buf, &consumed, len);
    if (self[0x1487u] == 0u) {
        return 0u;
    }
    if (r_body != 0u) {
        return r_body;
    }

    for (;;) {
        u32 r2 = func_003b2538(self, buf, &consumed, len);
        if (r2 == 0x101u) {
            if (consumed > len) {
                return 0x43u;
            }
            return ack(consumed) ? 0u : 0x80u;
        }
        if (r2 != 0u) {
            return r2;
        }
    }
}

extern "C" s32 func_002bcd00();
extern "C" void func_002bcd94(u32 handle, u32 fade_time, f32 gain);
extern "C" void ui_func_002bcbb0();

namespace {

inline f32 snd_vol_to_gain_0010df94(u32 vol) {
    if (vol > 0x7Fu) {
        vol = 0x7Fu;
    } else if (vol == 0u) {
        return 0.0f;
    }
    f32 gain = 1.0f + (static_cast<f32>(vol) - 64.0f) * 0.015748031437397003f;
    return (gain > 2.0f) ? 2.0f : gain;
}

inline bool snd_has_active_0010df94(u8 mode_flag, const u8* obj4) {
    if (mode_flag != 0u) {
        return func_002bcd00() != 0;
    }
    if (obj4 == nullptr) {
        return false;
    }
    return *reinterpret_cast<const u32*>(obj4 + 0x20) != 0u ||
           *reinterpret_cast<const u32*>(obj4 + 0x24) != 0u ||
           *reinterpret_cast<const u32*>(obj4 + 0x28) != 0u ||
           *reinterpret_cast<const u32*>(obj4 + 0x2C) != 0u;
}

} // namespace

// DECOMP_FUNC(0x0010df94, 1468)
// Semantic C++ reconstruction of entry func_0010df94 (0x0010df94..0x0010e508);
// trailing func_0010e508 (0x0010e508..0x0010e550) preserved naked below.
extern "C" void func_0010df94() {
    u8* snd_state = reinterpret_cast<u8*>(0x004E3138u);
    if ((snd_state[0x18] & 1u) == 0u) {
        return;
    }
    u8 mode_flag = snd_state[0x1A];
    const u8* obj4 = *reinterpret_cast<const u8* const*>(0x004E3180u);
    if (mode_flag == 0u && obj4 == nullptr) {
        return;
    }

    u8** slotA = reinterpret_cast<u8**>(0x004E3170u);
    u8** slotB = reinterpret_cast<u8**>(0x004E3178u);
    u8 state = snd_state[0x19];

    if (state == 0u) {
        if (!snd_has_active_0010df94(mode_flag, obj4)) {
            *reinterpret_cast<u32*>(snd_state + 0x14) = 0u;
            return;
        }
        u32 cur = *reinterpret_cast<u32*>(snd_state + 0x14);
        u32 target = *reinterpret_cast<u32*>(snd_state + 0x0C);
        if (cur != target) {
            *reinterpret_cast<u32*>(snd_state + 0x14) = cur + 1u;
            return;
        }
        bool any_updated = false;
        f32 duck_scale = *reinterpret_cast<f32*>(snd_state);
        u32 fade_time = *reinterpret_cast<u32*>(snd_state + 4);
        for (s32 i = 0; i < 2; ++i) {
            u8* pA = slotA[i];
            if (pA != nullptr && (pA[0x38] & 6u) != 0u) {
                u32 v = static_cast<u32>(0.5f + static_cast<f32>(pA[0x39]) * duck_scale) & 0xFFu;
                f32 gain = snd_vol_to_gain_0010df94(v);
                u32 handle = *reinterpret_cast<u32*>(pA + 0x20);
                if (handle != 0u) {
                    func_002bcd94(handle, fade_time, gain);
                }
                snd_state[0x18] |= (i == 0) ? 4u : 8u;
                any_updated = true;
            }
            u8* pB = slotB[i];
            if (pB != nullptr && (pB[0x0C] & 6u) != 0u) {
                u32 v = static_cast<u32>(0.5f + static_cast<f32>(pB[0x0D]) * duck_scale) & 0xFFu;
                f32 gain = snd_vol_to_gain_0010df94(v);
                u32 handle = *reinterpret_cast<u32*>(pB);
                if (handle != 0u) {
                    func_002bcd94(handle, fade_time, gain);
                }
                snd_state[0x18] |= (i == 0) ? 0x10u : 0x20u;
                any_updated = true;
            }
        }
        if (any_updated) {
            *reinterpret_cast<u32*>(snd_state + 0x14) = 0u;
            snd_state[0x19] = 1u;
        }
        return;
    }

    if (state == 1u) {
        if (snd_has_active_0010df94(mode_flag, obj4)) {
            return;
        }
        snd_state[0x19] = 2u;
        *reinterpret_cast<u32*>(snd_state + 0x14) += 1u;
        return;
    }

    if (state == 2u) {
        u32 cur = *reinterpret_cast<u32*>(snd_state + 0x14);
        u32 target = *reinterpret_cast<u32*>(snd_state + 0x10);
        if (cur != target) {
            *reinterpret_cast<u32*>(snd_state + 0x14) = cur + 1u;
            if (snd_has_active_0010df94(mode_flag, obj4)) {
                *reinterpret_cast<u32*>(snd_state + 0x14) = 0u;
                snd_state[0x19] = 0u;
            }
            return;
        }
        u32 fade_time = *reinterpret_cast<u32*>(snd_state + 8);
        if ((snd_state[0x18] & 4u) != 0u) {
            u8* pA0 = slotA[0];
            if (pA0 != nullptr) {
                f32 gain = snd_vol_to_gain_0010df94(pA0[0x39]);
                u32 handle = *reinterpret_cast<u32*>(pA0 + 0x20);
                if (handle != 0u) {
                    func_002bcd94(handle, fade_time, gain);
                }
            }
        }
        if ((snd_state[0x18] & 8u) != 0u) {
            u8* pA1 = slotA[1];
            if (pA1 != nullptr) {
                f32 gain = snd_vol_to_gain_0010df94(pA1[0x39]);
                u32 handle = *reinterpret_cast<u32*>(pA1 + 0x20);
                if (handle != 0u) {
                    func_002bcd94(handle, fade_time, gain);
                }
            }
        }
        snd_state[0x18] |= 0x10u;
        u8* pB0 = slotB[0];
        if (pB0 != nullptr) {
            f32 gain = snd_vol_to_gain_0010df94(pB0[0x0D]);
            u32 handle = *reinterpret_cast<u32*>(pB0);
            if (handle != 0u) {
                func_002bcd94(handle, fade_time, gain);
            }
        }
        snd_state[0x18] |= 0x20u;
        u8* pB1 = slotB[1];
        if (pB1 != nullptr) {
            f32 gain = snd_vol_to_gain_0010df94(pB1[0x0D]);
            u32 handle = *reinterpret_cast<u32*>(pB1);
            if (handle != 0u) {
                func_002bcd94(handle, fade_time, gain);
            }
        }
        *reinterpret_cast<u32*>(snd_state + 0x14) = 0u;
        snd_state[0x19] = 0u;
    }
}

extern "C" u32 __h18_lift_0010e508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e508");
extern "C" u32 __h18_lift_0010e508(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea58u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
L_0010e518:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bcbb0(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0010e518; }
    r0 = _cfg_rd32((r5 + 0x80u));
    r0 = __h18_call_002bcbb0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x84u));
    /* nop/hint */
    r0 = __h18_call_002bcbb0(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u8* ui_func_002c0ac8();
extern "C" void script_vm_func_0029c660(u32 a, u32 b, u32 c);
extern "C" void ui_func_002a0678(u32 a, u32 b);
extern "C" s32 script_vm_func_00289924();
extern "C" void script_vm_func_002b8b78(u32 a);
extern "C" s32 ui_func_0017f624(s32* val, s32 min_v, s32 max_v, s32 step, s32 wrap, s32 flag);
extern "C" void* Tbb_GetGlobalSubTable(u32 id, u32 sub_id);
extern "C" s32 ui_func_002bffbc(u32 btn);
extern "C" s32 camp_func_002a8a1c();
extern "C" s32 ui_func_002b902c(u32 btn);
extern "C" s32 script_vm_func_00297674();
extern "C" u32 script_vm_func_00291140();
extern "C" void script_vm_func_001c35d8(const u8* flags);
extern "C" void script_vm_func_002899c4(u32 a, u32 b, u32 c);
extern "C" void ui_func_0030aa1c(u32 a);
extern "C" s32 ui_func_00282df8();
extern "C" s32 engine_func_00215928();
extern "C" void engine_func_00285f0c();
extern "C" s32 ui_func_00282d98();
extern "C" void script_vm_func_00287990(u32 a);
extern "C" void battle_func_002c45b8(u32* a, u32 b);

namespace {

inline void title_config_draw_help_001b0fe0(u32 idx) {
    void* sub = Tbb_GetGlobalSubTable(0x3Cu, 0u);
    u32 payload = Tbb_GetPayloadData(sub);
    u32 rows = Tbb_GetRowCount(sub);
    const u8* ptr = (idx < rows) ? reinterpret_cast<const u8*>(payload + idx * 82u) : nullptr;
    camp_func_0029f10c(ptr, 0x323232FFu);
}

} // namespace

// DECOMP_FUNC(0x001b0fe0, 1476)
extern "C" s32 engine_func_001b0fe0() {
    u8* self = ui_func_002c0ac8();
    u32 state = *reinterpret_cast<u32*>(self + 0x0C);

    switch (state) {
    case 0:
        *reinterpret_cast<u32*>(self + 0x0C) = 1u;
        script_vm_func_0029c660(0u, 0u, 0xFFu);
        script_vm_func_0029c660(1u, 0u, 0xFFu);
        return 0;

    case 1:
        *reinterpret_cast<u32*>(self + 0x0C) = 2u;
        ui_func_002a0678(0u, 0x14u);
        ui_func_002a0678(1u, 0x14u);
        return 0;

    case 2:
        if (script_vm_func_00289924() != 0) {
            *reinterpret_cast<u32*>(self + 0x0C) = 8u;
            script_vm_func_002b8b78(0xA7u);
            script_vm_func_002971e4(*reinterpret_cast<u8**>(self + 0x8C), 1u);
        }
        return 0;

    case 3:
        if (ui_func_0017f624(reinterpret_cast<s32*>(self + 0x1C), 0, 8, 1, 0, 1) != 0) {
            title_config_draw_help_001b0fe0(*reinterpret_cast<u32*>(self + 0x1C));
            return 0;
        }
        if (ui_func_002bffbc(0u) != 0) {
            u32 sel = *reinterpret_cast<u32*>(self + 0x1C);
            if (sel == 7u) {
                *reinterpret_cast<u32*>(self + 0x0C) = 4u;
                script_vm_func_0029c660(0u, 0xAu, 0xFFu);
                script_vm_func_0029c660(1u, 0xAu, 0xFFu);
            } else if (sel == 8u) {
                *reinterpret_cast<u32*>(self + 0x0C) = 6u;
                script_vm_func_002971e4(*reinterpret_cast<u8**>(self + 0x8C), 0u);
            } else if (sel == 6u && self[0x16] != 0u) {
                *reinterpret_cast<s32*>(self + 0x20) = -1;
                *reinterpret_cast<u32*>(self + 0x0C) = 7u;
                s32 cnt = camp_func_002a8a1c();
                *reinterpret_cast<s32*>(self + 0x84) = cnt;
                const u8* arr = camp_func_002a8a08();
                for (s32 i = 0; i < cnt; ++i) {
                    s32 val = static_cast<s8>(arr[0x90F0 + i]);
                    *reinterpret_cast<s32*>(self + 0x24 + i * 4) = val;
                    if (val == *reinterpret_cast<s32*>(self + 0x18)) {
                        *reinterpret_cast<s32*>(self + 0x20) = i;
                    }
                }
                s32 cidx = *reinterpret_cast<s32*>(self + 0x20);
                if (cidx < 0) {
                    cidx = 0;
                }
                *reinterpret_cast<s32*>(self + 0x20) = cidx;
                *reinterpret_cast<s32*>(self + 0x18) = *reinterpret_cast<s32*>(self + 0x24 + cidx * 4);
            }
            return 0;
        }
        if (ui_func_002b902c(4u) != 0 || ui_func_002b902c(3u) != 0) {
            u32 sel = *reinterpret_cast<u32*>(self + 0x1C);
            if (sel <= 6u) {
                self[0x10 + sel] = (self[0x10 + sel] != 1u) ? 1u : 0u;
            }
        }
        return 0;

    case 6:
        if (script_vm_func_0019dfbc(*reinterpret_cast<u8**>(self + 0x8C)) == 2) {
            s32 r = script_vm_func_00297674();
            if (r == 0) {
                *reinterpret_cast<u32*>(self + 0x0C) = 11u;
                script_vm_func_0029c660(0u, 0xAu, 0xFFu);
                script_vm_func_0029c660(1u, 0xAu, 0xFFu);
            } else if (r == 1) {
                *reinterpret_cast<u32*>(self + 0x0C) = 2u;
            }
        }
        return 0;

    case 7:
        if (ui_func_0017f624(reinterpret_cast<s32*>(self + 0x20), 0, *reinterpret_cast<s32*>(self + 0x84) - 1, 1, 1, 1) != 0) {
            return 0;
        }
        if (ui_func_002bffbc(1u) != 0) {
            *reinterpret_cast<u32*>(self + 0x0C) = 3u;
            return 0;
        }
        if (ui_func_002bffbc(0u) != 0) {
            s32 cidx = *reinterpret_cast<s32*>(self + 0x20);
            *reinterpret_cast<s32*>(self + 0x18) = *reinterpret_cast<s32*>(self + 0x24 + cidx * 4);
            self[0x16] = 1u;
            *reinterpret_cast<u32*>(self + 0x0C) = 3u;
        }
        return 0;

    case 8: {
        if (script_vm_func_0019dfbc(*reinterpret_cast<u8**>(self + 0x8C)) != 2) {
            title_config_draw_help_001b0fe0(script_vm_func_00291140());
            return 0;
        }
        *reinterpret_cast<u32*>(self + 0x10) = 0u;
        *reinterpret_cast<u32*>(self + 0x14) = 0u;
        s32 r = script_vm_func_00297674();
        if (r == 0) {
            self[0x11] = 1u;
            self[0x10] = 1u;
            self[0x12] = 1u;
            self[0x14] = 1u;
            self[0x15] = 1u;
            self[0x16] = 1u;
        } else if (r == 1) {
            self[0x17] = 1u;
            self[0x16] = 1u;
        }
        reinterpret_cast<void (*)(u8*)>(&script_vm_func_001c35d8)(self + 0x10);
        script_vm_func_002899c4(0x556u, 1u, 1u);
        script_vm_func_002899c4(0x555u, 1u, 1u);
        ui_func_0030aa1c(2u);
        *reinterpret_cast<u32*>(self + 0x0C) = 9u;
        return 0;
    }

    case 9:
        if (ui_func_00282df8() != 0) {
            return 0;
        }
        if (engine_func_00215928() != 0) {
            script_vm_func_0029c660(0u, 0x14u, 0xFFu);
            script_vm_func_0029c660(1u, 0x14u, 0xFFu);
            *reinterpret_cast<u32*>(self + 0x0C) = 11u;
            return 0;
        }
        engine_func_00285f0c();
        *reinterpret_cast<u32*>(self + 0x0C) = 10u;
        script_vm_func_002b8b78(0xA7u);
        script_vm_func_002971e4(*reinterpret_cast<u8**>(self + 0x8C), 2u);
        return 0;

    case 10:
        if (script_vm_func_0019dfbc(*reinterpret_cast<u8**>(self + 0x8C)) == 2) {
            s32 r = script_vm_func_00297674();
            if (r == 0) {
                script_vm_func_0029c660(0u, 0x14u, 0xFFu);
                script_vm_func_0029c660(1u, 0x14u, 0xFFu);
                *reinterpret_cast<u32*>(self + 0x0C) = 11u;
            } else if (r == 1) {
                *reinterpret_cast<u32*>(self + 0x0C) = 2u;
            }
        }
        return 0;

    case 11:
        if (ui_func_00282d98() != 0) {
            return 0;
        }
        if (self[0x08] != 0u) {
            script_vm_func_00287990(0u);
            script_vm_func_00287990(1u);
            u32*** g = reinterpret_cast<u32***>(0x0043DE80u);
            battle_func_002c45b8(**g, 0u);
        } else {
            AsdSequence_func_002c59b8(1u, nullptr, 0u);
        }
        return -1;

    default:
        return 0;
    }
}

extern "C" u32 func_003fbe64(void* vec, void* item);

namespace {

struct AllocVtbl003af524 {
    void* (*alloc)(void* self, u32 size);
    void (*free)(void* self, void* ptr);
    void (*on_oom)(void* self, const char* msg, u32 size);
};

struct AllocObj003af524 {
    const AllocVtbl003af524* vtbl;
};

struct ByteVec003af524 {
    AllocObj003af524* alloc;
    u8* data;
    u32 cap;
    u32 size;
};

struct RefNode003af524 {
    AllocObj003af524* alloc;
    void* obj;
    RefNode003af524* prev;
    RefNode003af524* next;
};

struct RefVec003af524 {
    AllocObj003af524* alloc;
    RefNode003af524* data;
    u32 cap;
    u32 size;
};

struct TableHeader003af524 {
    u32 count;
    // Followed by entries of 20 bytes: { key (+0x04 from base + i*20), cap0 (+0x08), cap1 (+0x0C), cap2 (+0x10), cap3 (+0x14) }
};

struct TableEntry003af524 {
    u32 pad_or_prev;
    u32 key;
    u32 cap0;
    u32 cap1;
    u32 cap2;
    u32 cap3;
};

inline bool reserve_byte_vec_003af524(ByteVec003af524* vec, u32 new_cap) {
    if (vec->cap >= new_cap) {
        return true;
    }
    AllocObj003af524* alloc = vec->alloc;
    u8* new_buf = nullptr;
    if (new_cap != 0u) {
        new_buf = static_cast<u8*>(alloc->vtbl->alloc(alloc, new_cap));
        if (new_buf == nullptr) {
            alloc->vtbl->on_oom(alloc, reinterpret_cast<const char*>(0x0040FF98u), new_cap);
            alloc->vtbl->free(alloc, nullptr);
            return false;
        }
    }
    u8* old_buf = vec->data;
    for (u32 i = 0; i < vec->size; ++i) {
        new_buf[i] = old_buf[i];
    }
    vec->data = new_buf;
    vec->cap = new_cap;
    alloc->vtbl->free(alloc, old_buf);
    return true;
}

inline void unlink_ref_node_003af524(RefNode003af524* node) {
    RefNode003af524* p = node->prev;
    if (p == nullptr || p == node) {
        if (node->obj != nullptr) {
            node->alloc->vtbl->free(node->alloc, node->obj);
        }
    } else {
        RefNode003af524* n = node->next;
        n->prev = p;
        p->next = n;
        node->prev = nullptr;
        node->next = nullptr;
    }
    node->obj = nullptr;
}

inline bool reserve_ref_vec_003af524(RefVec003af524* vec, u32 new_cap) {
    if (vec->cap >= new_cap) {
        return true;
    }
    AllocObj003af524* alloc = vec->alloc;
    RefNode003af524* new_buf = nullptr;
    if (new_cap != 0u) {
        u32 byte_sz = new_cap << 4;
        new_buf = static_cast<RefNode003af524*>(alloc->vtbl->alloc(alloc, byte_sz));
        if (new_buf == nullptr) {
            alloc->vtbl->on_oom(alloc, reinterpret_cast<const char*>(0x0040FF98u), byte_sz);
            alloc->vtbl->free(alloc, nullptr);
            return false;
        }
    }
    RefNode003af524* old_buf = vec->data;
    u32 sz = vec->size;
    for (u32 i = 0; i < sz; ++i) {
        RefNode003af524* src = &old_buf[i];
        RefNode003af524* dst = &new_buf[i];
        dst->alloc = src->alloc;
        dst->obj = src->obj;
        RefNode003af524* nxt = src->next;
        dst->next = nxt;
        nxt->prev = dst;
        dst->prev = src;
        src->next = dst;
    }
    vec->data = new_buf;
    vec->cap = new_cap;
    for (u32 i = 0; i < sz; ++i) {
        unlink_ref_node_003af524(&old_buf[i]);
    }
    alloc->vtbl->free(alloc, old_buf);
    return true;
}

} // namespace

// DECOMP_FUNC(0x003af524, 1484)
extern "C" s32 func_003af524(u8* self, u32 key, const u8* tbl) {
    u32 count = *reinterpret_cast<const u32*>(tbl);
    if (count == 0u) {
        return 1;
    }
    u32 found = 0u;
    const TableEntry003af524* entry = nullptr;
    for (u32 i = 0; i < count; ++i) {
        const TableEntry003af524* cand = reinterpret_cast<const TableEntry003af524*>(tbl + i * 20u);
        if (cand->key == key) {
            entry = cand;
            found = 1u;
            break;
        }
    }
    if (found == 0u) {
        return 1;
    }

    if (!reserve_byte_vec_003af524(reinterpret_cast<ByteVec003af524*>(self + 0x04), entry->cap0)) {
        return 0;
    }
    if (!reserve_ref_vec_003af524(reinterpret_cast<RefVec003af524*>(self + 0x20), entry->cap1)) {
        return 0;
    }

    u32 n_items = entry->cap1;
    for (u32 i = 0; i < n_items; ++i) {
        AllocObj003af524* alloc = *reinterpret_cast<AllocObj003af524**>(self);
        u8* obj = static_cast<u8*>(alloc->vtbl->alloc(alloc, 0x18u));
        if (obj != nullptr) {
            *reinterpret_cast<u32*>(obj + 0x08) = 0u;
            *reinterpret_cast<u32*>(obj + 0x0C) = 0u;
            obj[0x14] = 0u;
        }
        RefNode003af524 tmp;
        tmp.alloc = alloc;
        tmp.obj = obj;
        tmp.prev = &tmp;
        tmp.next = &tmp;
        u32 ok = func_003fbe64(self + 0x20, &tmp);
        unlink_ref_node_003af524(&tmp);
        if (ok == 0u) {
            return 0;
        }
    }

    if (!reserve_ref_vec_003af524(reinterpret_cast<RefVec003af524*>(self + 0x30), entry->cap2)) {
        return 0;
    }
    if (!reserve_byte_vec_003af524(reinterpret_cast<ByteVec003af524*>(self + 0x5C), entry->cap3)) {
        return 0;
    }
    return 1;
}

extern "C" s32 battle_func_003ca184(u8* ctx, u8* entry);
extern "C" s32 engine_func_003358e0(void* g);
extern "C" s32 battle_func_002bf41c(u32 v);
extern "C" void script_vm_func_00229ca4(u8* ctx, u8* entry);
extern "C" s32 battle_func_003cfd8c(u8* ctx, u8* entry);
extern "C" void script_vm_func_0024c828(u8* ctx, u32 a);
extern "C" s32 battle_func_003d30cc(u8* ctx, u8* entry);
extern "C" s32 ui_func_003cc16c(u8* ctx, u8* entry);
extern "C" s32 battle_func_003cb098(u8* ctx, u8* entry);
extern "C" s32 engine_func_0027e92c(void* g, u8* entry);
extern "C" void func_003ae9dc(void* g);
extern "C" s32 engine_func_003cadc8(u8* ctx, u8* entry);
extern "C" s32 engine_func_003d1e48(u8* ctx, u8* entry);
extern "C" s32 battle_func_003d1968(u8* ctx, u8* entry);
extern "C" s32 engine_func_0027e5c0(void* g);
extern "C" s32 func_003aed14(void* g);
extern "C" s32 battle_func_003cf454(u8* ctx, u8* entry);
extern "C" s32 battle_func_003cbf10(u8* ctx, u8* entry);
extern "C" s32 script_vm_func_0027e628(void* g);
extern "C" void func_00229c68(u8* ctx);
extern "C" s32 func_003cb470(u8* ctx, u8* entry);
extern "C" s32 func_003cbda4(u8* ctx, u8* entry);
extern "C" s32 engine_func_003dd1f4(void* g);
extern "C" s32 ui_func_003dce20(void* g);
extern "C" void battle_func_003dc6dc(void* g);
extern "C" s32 script_vm_func_00229a34();
extern "C" void script_vm_func_002298e8(u8* ctx, u8* entry);
extern "C" s32 battle_func_003cb610(u8* ctx, u8* entry);
extern "C" s32 battle_func_003d33a8(u8* ctx, u8* entry);

// DECOMP_FUNC(0x003d2afc, 1488)
extern "C" s32 battle_func_003d2afc(u8* ctx, u32 cmd) {
    u8* r2 = *reinterpret_cast<u8**>(ctx);
    u32 idx = *reinterpret_cast<u32*>(r2 + 0x84);
    u8* base = *reinterpret_cast<u8**>(0x0043427Cu);
    u8* entry = base + idx * 0xF1Cu + 4u;

    switch (cmd) {
    case 0:
        return reinterpret_cast<s32 (*)(u8*, u8*)>(&battle_func_003d33a8)(ctx, entry);
    case 1:
        return battle_func_003ca184(ctx, entry);
    case 2: {
        if (engine_func_003358e0(*reinterpret_cast<void**>(0x00434260u)) == 0) {
            return 0;
        }
        if (battle_func_002bf41c(*reinterpret_cast<u32*>(r2 + 0x5C)) != 0) {
            return 0;
        }
        u8* cur = *reinterpret_cast<u8**>(ctx);
        if ((*reinterpret_cast<u32*>(cur + 0x44A0u) & 4u) != 0u &&
            *reinterpret_cast<u16*>(cur + 0x496Cu) == 0u &&
            *reinterpret_cast<u16*>(cur + 0x496Eu) == 0u) {
            u8* p28 = *reinterpret_cast<u8**>(entry + 0x28);
            *reinterpret_cast<u16*>(p28 + 0x14Cu) = 0x10u;
            *reinterpret_cast<u16*>(p28 + 0x14Eu) = 0u;
            engine_func_002c4b30(entry + 0x38, 0x85u);
        }
        script_vm_func_00229ca4(ctx, entry);
        return 1;
    }
    case 3: {
        if (battle_func_002bf41c(*reinterpret_cast<u32*>(r2 + 0x5C)) != 0) {
            return 0;
        }
        u8* p28 = *reinterpret_cast<u8**>(entry + 0x28);
        *reinterpret_cast<u16*>(p28 + 0x14Cu) = 2u;
        u8* cur = *reinterpret_cast<u8**>(ctx);
        *reinterpret_cast<u16*>(p28 + 0x14Eu) = static_cast<u16>(*reinterpret_cast<u32*>(cur + 0x49C8u));
        script_vm_func_0024c828(ctx, 1u);
        script_vm_func_00229ca4(ctx, entry);
        return 1;
    }
    case 4:
        return battle_func_003d30cc(ctx, entry);
    case 5:
        return ui_func_003cc16c(ctx, entry);
    case 7:
        return battle_func_003cb098(ctx, entry);
    case 8:
        entry[5] = 9u;
        return 1;
    case 9: {
        if (engine_func_0027e92c(*reinterpret_cast<void**>(0x00434290u), entry) > 0) {
            return 0;
        }
        func_003ae9dc(*reinterpret_cast<void**>(0x00439CA8u));
        u8* p28 = *reinterpret_cast<u8**>(entry + 0x28);
        *reinterpret_cast<u16*>(p28 + 0x14Cu) = 0x0Au;
        func_00229c68(ctx);
        return 1;
    }
    case 10:
        if ((*reinterpret_cast<u32*>(r2 + 0x7C) & 1u) == 0u) {
            entry[5] = 0x0Bu;
            return 1;
        }
        return 0;
    case 11:
        return engine_func_003cadc8(ctx, entry);
    case 12:
        return engine_func_003d1e48(ctx, entry);
    case 13:
        return battle_func_003d1968(ctx, entry);
    case 14:
    case 18:
    case 19:
    case 22:
        entry[5] = 0x1Bu;
        return 1;
    case 15:
        if (battle_func_002bf41c(*reinterpret_cast<u32*>(r2 + 0x20)) != 0) {
            return 0;
        }
        if (engine_func_0027e5c0(*reinterpret_cast<void**>(0x00439CA8u)) == 0) {
            return 0;
        }
        entry[5] = 0x10u;
        return 1;
    case 16: {
        if (func_003aed14(*reinterpret_cast<void**>(0x00439CA8u)) == 0) {
            return 0;
        }
        u32 v = *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(ctx) + 0x225Cu);
        entry[5] = (v == 3u) ? 0x0Bu : 0x1Bu;
        return 1;
    }
    case 17:
        return battle_func_003cf454(ctx, entry);
    case 20:
        return battle_func_003cbf10(ctx, entry);
    case 24: {
        if (script_vm_func_0027e628(*reinterpret_cast<void**>(0x00435D48u)) != 0) {
            return 0;
        }
        u8* p28 = *reinterpret_cast<u8**>(entry + 0x28);
        s32 flag = 0;
        if (*reinterpret_cast<u16*>(p28 + 0x14Cu) == 3u) {
            const u8* skill = battle_func_002ae3f0(static_cast<u32>(*reinterpret_cast<s16*>(p28 + 0x14Eu)));
            if (skill != nullptr && skill[0x4B] != 0u) {
                flag = 1;
            }
        }
        u8* cur = *reinterpret_cast<u8**>(ctx);
        if ((*reinterpret_cast<u32*>(cur + 0x44A8u) & 0x800u) == 0u && flag != 0) {
            entry[5] = 0x0Cu;
            return 1;
        }
        func_00229c68(ctx);
        return 1;
    }
    case 27:
        return func_003cb470(ctx, entry);
    case 28:
        return battle_func_003cfd8c(ctx, entry);
    case 29:
        return reinterpret_cast<s32 (*)(u8*, u8*)>(&battle_func_003cb610)(ctx, entry);
    case 30:
        return func_003cbda4(ctx, entry);
    case 31: {
        u32 st = *reinterpret_cast<u32*>(entry + 8);
        if (st == 0u) {
            void* g = *reinterpret_cast<void**>(0x00435D18u);
            if (ui_func_003dce20(g) != 0) {
                battle_func_003dc6dc(g);
                *reinterpret_cast<u32*>(entry + 8) = st + 1u;
            }
            return 0;
        }
        if (st == 1u) {
            if (engine_func_003dd1f4(*reinterpret_cast<void**>(0x00435D18u)) == 0) {
                return 0;
            }
            entry[5] = 0x20u;
            return 1;
        }
        return 0;
    }
    case 32:
        if (engine_func_0027e92c(*reinterpret_cast<void**>(0x00434290u), entry) > 0) {
            return 0;
        }
        if ((*reinterpret_cast<u32*>(entry) & 0x1080u) == 0u && script_vm_func_00229a34() != 0) {
            return 0;
        }
        script_vm_func_002298e8(ctx, entry);
        return 1;
    case 33:
        if (script_vm_func_0027e628(*reinterpret_cast<void**>(0x00435D48u)) != 0) {
            return 0;
        }
        entry[5] = 0x23u;
        return 1;
    case 34:
        entry[5] = 0x23u;
        return 1;
    case 35: {
        u8* p28 = *reinterpret_cast<u8**>(entry + 0x28);
        if (*reinterpret_cast<u16*>(p28 + 0x14Cu) == 7u) {
            *reinterpret_cast<u16*>(p28 + 0x14Cu) = 0u;
            *reinterpret_cast<u16*>(p28 + 0x14Eu) = 0u;
            *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(entry + 0x20) + 0xC0) = 0u;
            *reinterpret_cast<u32*>(entry + 0xF18) = 0u;
        }
        return 1;
    }
    default:
        return 0;
    }
}

extern "C" void func_0026959c(void* p);
extern "C" void func_002f9f54(u8* r6, u32 idx, const f32* pos, f32 scale);

namespace {

inline void write_color_vecs_0021a610(u8* r6, u16 idx, u8 c0, u8 c1, u8 c2, u8 c3) {
    constexpr f32 kInv255 = 0.003921568859368563f; // 0x3b808081
    u8* v10_hdr = *reinterpret_cast<u8**>(r6 + 0x10);
    f32* v10 = reinterpret_cast<f32*>(*reinterpret_cast<u8**>(v10_hdr + 4) + static_cast<u32>(idx) * 16u);
    v10[0] = (static_cast<f32>(c0) * kInv255) * kInv255;
    v10[1] = (static_cast<f32>(c1) * kInv255) * kInv255;
    v10[2] = (static_cast<f32>(c2) * kInv255) * kInv255;
    v10[3] = (static_cast<f32>(c3) * kInv255) * kInv255;

    u8* v14_hdr = *reinterpret_cast<u8**>(r6 + 0x14);
    f32* v14 = reinterpret_cast<f32*>(*reinterpret_cast<u8**>(v14_hdr + 4) + static_cast<u32>(idx) * 16u);
    v14[0] = (static_cast<f32>(c0) * kInv255) * kInv255;
    v14[1] = (static_cast<f32>(c1) * kInv255) * kInv255;
    v14[2] = (static_cast<f32>(c2) * kInv255) * kInv255;
    v14[3] = (static_cast<f32>(c3) * kInv255) * kInv255;
}

} // namespace

// DECOMP_FUNC(0x0021a610, 1492)
extern "C" void func_0021a610(u8* self) {
    s32 count = *reinterpret_cast<s32*>(self);
    if (count == 0) {
        return;
    }
    func_0026959c(*reinterpret_cast<void**>(self + 0x30));

    constexpr f32 kInv255 = 0.003921568859368563f; // 0x3b808081
    u32 base_col = *reinterpret_cast<u32*>(self + 4);
    f32 s16 = static_cast<f32>((base_col >> 24) & 0xFFu) * kInv255;
    f32 s17 = static_cast<f32>((base_col >> 16) & 0xFFu) * kInv255;
    f32 s19 = static_cast<f32>((base_col >> 8) & 0xFFu) * kInv255;
    f32 s20 = static_cast<f32>(base_col & 0xFFu) * kInv255;

    f32* g_col0 = reinterpret_cast<f32*>(0x004EA91Cu);
    g_col0[0] = s16;
    g_col0[1] = s17;
    g_col0[2] = s19;
    g_col0[3] = s20;

    u8* p30 = *reinterpret_cast<u8**>(self + 0x30);
    u8* r6 = *reinterpret_cast<u8**>(self + 0x28);
    u8* p5 = *reinterpret_cast<u8**>(p30 + 0x18);

    for (s32 i = 0; i < count; ++i, p5 += 0x28) {
        u16 idx = static_cast<u16>(i);
        u16* idx_arr = *reinterpret_cast<u16**>(r6 + 0x18);
        if (idx_arr[idx] == 0xFFFFu) {
            continue;
        }
        s32 mode = *reinterpret_cast<s32*>(p5 + 0x10);
        if (mode == -2 || mode == -1 || mode == 0) {
            func_002f9f54(r6, idx, reinterpret_cast<const f32*>(0x004EA810u), 0.0f);
            const u8* def_col = reinterpret_cast<const u8*>(0x00472560u);
            write_color_vecs_0021a610(r6, idx, def_col[0], def_col[1], def_col[2], def_col[3]);
            idx_arr[idx] = (mode == -2) ? static_cast<u16>(0xFFFFu) : static_cast<u16>(0u);
            continue;
        }

        f32 pos[3] = {
            *reinterpret_cast<f32*>(p5 + 0x00),
            *reinterpret_cast<f32*>(p5 + 0x04),
            *reinterpret_cast<f32*>(p5 + 0x08),
        };
        func_002f9f54(r6, idx, pos, *reinterpret_cast<f32*>(p5 + 0x18));

        u32 col = *reinterpret_cast<u32*>(p5 + 0x14);
        f32* g_mul = reinterpret_cast<f32*>(0x004EA91Cu);
        f32* g_base = reinterpret_cast<f32*>(0x004EA92Cu);
        g_mul[0] = static_cast<f32>((col >> 24) & 0xFFu) * kInv255;
        g_mul[1] = static_cast<f32>((col >> 16) & 0xFFu) * kInv255;
        g_mul[2] = static_cast<f32>((col >> 8) & 0xFFu) * kInv255;
        g_mul[3] = static_cast<f32>(col & 0xFFu) * kInv255;
        g_base[0] = s16;
        g_base[1] = s17;
        g_base[2] = s19;
        g_base[3] = s20;
        g_mul[0] *= g_base[0];
        g_mul[1] *= g_base[1];
        g_mul[2] *= g_base[2];
        g_mul[3] *= g_base[3];

        u8 c0 = static_cast<u8>(static_cast<u32>(g_mul[0] * 255.0f) & 0xFFu);
        u8 c1 = static_cast<u8>(static_cast<u32>(g_mul[1] * 255.0f) & 0xFFu);
        u8 c2 = static_cast<u8>(static_cast<u32>(g_mul[2] * 255.0f) & 0xFFu);
        u8 c3 = static_cast<u8>(static_cast<u32>(g_mul[3] * 255.0f) & 0xFFu);
        write_color_vecs_0021a610(r6, idx, c3, c2, c1, c0);
    }

    u8* r0 = *reinterpret_cast<u8**>(self + 0x2C);
    if (r0 != nullptr) {
        u32 cap = *reinterpret_cast<u32*>(p30 + 0x10);
        if (*reinterpret_cast<u32*>(self + 0x10) <= cap) {
            *reinterpret_cast<u32*>(r0 + 4) = *reinterpret_cast<u32*>(self + 4);
            ui_func_002c7420(r0, *reinterpret_cast<f32*>(self + 0x24) * 0.10000000149011612f);
        }
    }
}

extern "C" void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);

// DECOMP_FUNC(0x003ec380, 1492)
extern "C" void ui_func_003ec380() {
    u32* obj = reinterpret_cast<u32*>(0x004C6458);
    *obj = 0u;
    ui_func_002c3b00(obj);
    engine_func_00225e4c(obj, 0x003576B8u, 0x00100000u);
}

extern "C" void engine_func_00263720(void* obj);
extern "C" s32 func_00358b0c(u8* self);
extern "C" s32 func_003e0c74(u8* req, u32 mode, u32* out_c0, u32* out_a0);
extern "C" void ui_func_00238dd4(u32* out12, u8* req, void* sp88);
extern "C" void func_003e0da8(u8* req, u8* out70);
extern "C" s32 func_002396f8(void* sp88);
extern "C" void engine_func_002c586c(u32* out8);
extern "C" void engine_func_002ad8f8(u32* out12, const u32* in8);
extern "C" s32 engine_func_003e07a4(u8* self, u32 mode, void* sp88);
extern "C" u8* engine_func_0023963c(u8* self, u32 mode, u32 idx);
extern "C" void engine_func_003e0cf0(u8* req, void* buf);
extern "C" void func_003e0de8(void* sp88, u32* out8);
extern "C" s32 func_00239564(u8* self, u32 mode, void* p1, void* p2);
extern "C" void* ui_func_0023953c(u32* in12, u32* in8);
extern "C" void ui_func_002adb40(void* dst, void* src);
extern "C" void func_002392e0(u8* self);

// DECOMP_FUNC(0x00357c48, 1500)
extern "C" s32 engine_func_00357c48(u8* self, u8* req, u32 mode, u8* out_obj, u32 arg4) {
    void* g_lock = reinterpret_cast<void*>(0x004E62A8u);
    engine_func_002c3aa8(g_lock);

    u32 sb = 0u;
    u8 sp88[0x20];
    engine_func_00263720(sp88);

    u32 sp9c = 0u;
    u32 sp98 = 0u;

    if (self[9] == 0u) {
        s32 rc = func_00358b0c(self);
        if (rc < 0) {
            engine_func_002c3a24(g_lock);
            return rc;
        }
    }

    if (*reinterpret_cast<u32*>(self + 4) == 0u) {
        engine_func_002c3a24(g_lock);
        return static_cast<s32>(0xC8810BEAu);
    }

    u32 spA0 = 0u;
    u32 spC0 = 0u;
    if (*reinterpret_cast<u32*>(req + 0x0C) == 0u ||
        func_003e0c74(req, 2u, &spC0, &spA0) < 0) {
        engine_func_002c3a24(g_lock);
        return static_cast<s32>(0xC8810BEFu);
    }

    if (*reinterpret_cast<u32*>(self + 4) != *reinterpret_cast<u32*>(req + 0x10)) {
        engine_func_002c3a24(g_lock);
        return static_cast<s32>(0xC8E1086Bu);
    }

    u32 sp00[3];
    u8 sp18[0x70];
    ui_func_00238dd4(sp00, req, sp88);
    func_003e0da8(req, sp18);

    if (func_002396f8(sp88) != 0) {
        u32 spB0[2];
        engine_func_002c586c(spB0);
        u32 spA8[2] = {spB0[0], spB0[1]};
        engine_func_002ad8f8(sp00, spA8);
    } else {
        if (engine_func_003e07a4(self, (mode != 0u) ? 1u : 0u, sp88) != -1) {
            sb = 1u;
        }
    }

    if (req[0x6C] > 1u && req[0x6D] > 1u) {
        engine_func_002c3a24(g_lock);
        return static_cast<s32>(0xE0E10BEEu);
    }

    u32 r8 = 0u;
    u32 sl = 0u;
    u32 fp = 0u;
    u32 r1_bc = 0u;
    if (mode != 0u) {
        const u8* stats = (self[0x0B] != 0u) ? (self + 0x8A4) : (self + 0x3B4);
        r8 = *reinterpret_cast<const u32*>(stats + 0);
        sl = *reinterpret_cast<const u32*>(stats + 4);
        fp = *reinterpret_cast<const u32*>(stats + 8);
        r1_bc = (self[0x0B] != 0u) ? *reinterpret_cast<u32*>(self + 0x8B0) : *reinterpret_cast<u32*>(self + 0x3C0);
        u32 lim = *reinterpret_cast<u32*>(self + 0x3C8);
        if (lim != 0u && *reinterpret_cast<u32*>(req + 4) > lim) {
            engine_func_002c3a24(g_lock);
            return static_cast<s32>(0xC8E10869u);
        }
    } else {
        const u8* stats = (self[0x0A] != 0u) ? (self + 0x884) : (self + 0x204);
        r8 = *reinterpret_cast<const u32*>(stats + 0);
        sl = *reinterpret_cast<const u32*>(stats + 4);
        fp = *reinterpret_cast<const u32*>(stats + 8);
        r1_bc = (self[0x0A] != 0u) ? *reinterpret_cast<u32*>(self + 0x890) : *reinterpret_cast<u32*>(self + 0x210);
        u32 lim = *reinterpret_cast<u32*>(self + 0x218);
        if (lim != 0u && *reinterpret_cast<u32*>(req + 4) > lim) {
            engine_func_002c3a24(g_lock);
            return static_cast<s32>(0xC8E10869u);
        }
    }

    u32 req_sz = *reinterpret_cast<u32*>(req + 4);
    if (sb != 0u) {
        s32 idx = engine_func_003e07a4(self, mode, sp88);
        if (idx != -1) {
            u8* existing = engine_func_0023963c(self, mode, static_cast<u32>(idx));
            u32 e4 = (existing != nullptr) ? *reinterpret_cast<u32*>(existing + 4) : 0u;
            if (r8 != 0u && req_sz + (sl - e4) > r8) {
                engine_func_002c3a24(g_lock);
                return static_cast<s32>(0xC8E10865u);
            }
            sp9c = req_sz - e4;
        }
    } else {
        if (r8 != 0u && req_sz + sl > r8) {
            engine_func_002c3a24(g_lock);
            return static_cast<s32>(0xC8E10865u);
        }
        sp9c = req_sz;
    }

    if (fp != 0u) {
        if (sb == 0u) {
            if (r1_bc + 1u > fp) {
                engine_func_002c3a24(g_lock);
                return static_cast<s32>(0xC8E10866u);
            }
            sp98 = 1u;
        }
    } else if (sb == 0u) {
        sp98 = 1u;
    }

    void* buf = func_00239b54(req_sz, 4u);
    if (buf == nullptr) {
        engine_func_002c3a24(g_lock);
        return static_cast<s32>(0xC8610BF3u);
    }

    engine_func_003e0cf0(req, buf);
    engine_func_002c5ff4(buf, sp18, 0x70u);

    u32 sp90[2] = {0u, 0u};
    if (func_002396f8(sp88) == 0) {
        func_003e0de8(sp88, sp90);
    }

    using VtblFn20 = s32 (*)(u8*, u32, u32, u32*, u32, void*, u32, u8*);
    using VtblFn28 = s32 (*)(u8*, u32, void*, u32, u32);
    u8* vtbl = *reinterpret_cast<u8**>(self);
    VtblFn20 fn20 = *reinterpret_cast<VtblFn20*>(vtbl + 0x20);
    s32 fp_res = fn20(self, *reinterpret_cast<u32*>(self + 4), mode, sp90, 8u, buf, req_sz, self + 0x1AC);

    if (arg4 != 0u) {
        s32 r6_res = (mode == 1u)
            ? func_00239564(self, 1u, self + 0x3AC, self + 0x3CC)
            : func_00239564(self, 0u, self + 0x1FC, self + 0x21C);
        if (r6_res < 0) {
            func_00239b84(buf);
            engine_func_002c3a24(g_lock);
            return r6_res;
        }
    } else if (mode == 1u) {
        if (self[0x0B] == 0u) {
            u32* dst = reinterpret_cast<u32*>(self + 0x89C);
            const u32* src = reinterpret_cast<const u32*>(self + 0x3AC);
            for (u32 i = 0; i < 8u; ++i) {
                dst[i] = src[i];
            }
        }
        self[0x0B] = 1u;
        if (fp_res >= 0) {
            *reinterpret_cast<u32*>(self + 0x8A8) += sp9c;
            *reinterpret_cast<u32*>(self + 0x8B0) += sp98;
        }
    } else {
        if (self[0x0A] == 0u) {
            u32* dst = reinterpret_cast<u32*>(self + 0x87C);
            const u32* src = reinterpret_cast<const u32*>(self + 0x1FC);
            for (u32 i = 0; i < 8u; ++i) {
                dst[i] = src[i];
            }
        }
        self[0x0A] = 1u;
        if (fp_res >= 0) {
            *reinterpret_cast<u32*>(self + 0x888) += sp9c;
            *reinterpret_cast<u32*>(self + 0x890) += sp98;
        }
    }

    if (fp_res >= 0) {
        if (func_002396f8(sp88) != 0) {
            void* r0_353c = ui_func_0023953c(sp00, sp90);
            ui_func_002adb40(sp88, r0_353c);
            ui_func_002adb40(out_obj, sp88);
        }
        if (mode == 1u && sb == 0u) {
            VtblFn28 fn28 = *reinterpret_cast<VtblFn28*>(vtbl + 0x28);
            if (fn28(self, *reinterpret_cast<u32*>(self + 4), sp88, 8u, 2u) >= 0) {
                func_002392e0(self);
            }
        }
    }

    func_00239b84(buf);
    engine_func_002c3a24(g_lock);
    return fp_res;
}

extern "C" u8* ui_func_00282b94(void* mgr, s32 idx);
extern "C" void camp_func_002475e4(u8* out, void* mgr, u8* actor);
extern "C" u32 ui_func_002462a0(s32 target_idx, u32 elem, u32 b23, s32 neg1);
extern "C" void func_0022ac9c(u32 elem, u32* out);
extern "C" s32 ui_func_0022abcc(u8* actor, u32 val);
extern "C" u32 func_00246554(u32 val);
extern "C" u32 ui_func_0022aaac(s32 target_idx, u32 elem);
extern "C" f32 ui_func_0022a824(u32 kind, f32 idx_f);
extern "C" const u8* camp_func_0023ebf0();

// DECOMP_FUNC(0x002283b4, 1512)
extern "C" s32 ui_func_002283b4(
    s32 skill_id,
    u32 unused1,
    u32 action_type,
    s32 actor_idx,
    s32 target_idx,
    s32 flag5,
    s32 flag6,
    u8* out_flag
) {
    (void)unused1;
    u8* r8_ctx = static_cast<u8*>(ui_func_00293c98());
    *out_flag = 0u;

    if (action_type == 9u || action_type == 10u || action_type == 12u) {
        return 6;
    }
    if (action_type == 11u) {
        return 0x0B;
    }
    if (action_type == 14u) {
        return 8;
    }
    if (skill_id == 0xFFFF) {
        return 6;
    }

    const u8* skill = battle_func_002ae3f0(static_cast<u32>(skill_id));
    u32 r4 = 0u;
    if (skill_id > 0) {
        if (flag5 != 0) {
            u8 b23 = skill[0x23];
            if (b23 == 7u || b23 == 9u || b23 == 0x0Bu) {
                return 0x0F;
            }
            u32 bits = (*reinterpret_cast<const u32*>(skill + 0x28) >> 5) & 0x0Fu;
            if (bits == 7u || bits == 8u || skill[0x2F] == 4u) {
                return 0x0F;
            }
        }
        u8 b23 = skill[0x23];
        if (b23 == 7u || b23 == 9u) {
            return 6;
        }
        if (b23 == 0x0Bu) {
            return 0x10;
        }
        u16 h36 = *reinterpret_cast<const u16*>(skill + 0x36);
        if ((h36 & 0x1000u) != 0u) {
            return 9;
        }
        if (skill[0x4A] != 0u) {
            return 7;
        }
        if (skill[0x56] != 0u) {
            return 0x0C;
        }
        if ((h36 & 0x4000u) != 0u) {
            return 0x0E;
        }
        if (skill != nullptr && (*reinterpret_cast<const u32*>(skill + 0x38) & 0x7F0000u) != 0u) {
            r4 = 1u;
        }
    }

    if (r4 == 0u && (*reinterpret_cast<const u32*>(r8_ctx + 0x44A8u) & 0x100u) != 0u) {
        return 1;
    }
    if ((*reinterpret_cast<const u32*>(r8_ctx + 0x44A8u) & 0x80u) != 0u) {
        return (r4 == 0u) ? 0 : 0x0D;
    }

    u8* sb_actor = ui_func_00282b94(ui_func_00293c98(), actor_idx);
    u8* r7_target = ui_func_00282b94(ui_func_00293c98(), target_idx);
    u8 sp98[0x28];
    camp_func_002475e4(sp98, ui_func_00293c98(), sb_actor);

    if (skill_id <= 0 && action_type != 1u) {
        return 0;
    }

    int16_t s9e = *reinterpret_cast<const int16_t*>(sp98 + 6);
    int16_t s9c = *reinterpret_cast<const int16_t*>(sp98 + 4);
    u16 s9a = *reinterpret_cast<const u16*>(sp98 + 2);
    f32 s16 = static_cast<f32>(s9e) * 0.009999999776482582f;
    if (s9c == 3 || s9c == 4) {
        return 0;
    }

    u32 r6_flags = ui_func_002462a0(target_idx, s9a, 0u, -1);
    u32 spC0 = 0u;
    func_0022ac9c(s9a, &spC0);
    if (ui_func_0022abcc(sb_actor, spC0 & 0xFFu) != 0) {
        if ((r6_flags & 0xD0000u) != 0u) {
            if (flag6 == 0) {
                *reinterpret_cast<u32*>(r8_ctx + 0x48B8u) = 1u;
            }
            *out_flag = 1u;
        }
        if ((r6_flags & 0x20000u) != 0u) {
            if ((r6_flags & 0x200000u) != 0u && flag6 == 0) {
                *reinterpret_cast<u32*>(r7_target) |= 0x80000000u;
            }
            return 1;
        }
    } else {
        if ((r6_flags & 0x40000u) != 0u) {
            return 2;
        }
        if ((r6_flags & 0x20000u) != 0u) {
            if ((r6_flags & 0x200000u) != 0u && flag6 == 0) {
                *reinterpret_cast<u32*>(r7_target) |= 0x80000000u;
            }
            return 1;
        }
        if ((r6_flags & 0x10000u) != 0u) {
            return 3;
        }
    }

    if (skill != nullptr) {
        if (skill[0x23] == 8u) {
            return 0;
        }
        if (skill[0x23] == 2u) {
            u32 elems[18];
            u32 results[18];
            engine_func_002c4b30(elems, 0x48u);
            engine_func_002c4b30(results, 0x48u);
            s32 cnt = 1;
            u8 b2f = skill[0x2F];
            if (b2f == 1u) {
                elems[0] = s9a;
            } else if (b2f == 0x13u || b2f == 0x14u) {
                elems[0] = func_00246554(5u);
                elems[1] = func_00246554(6u);
                elems[2] = func_00246554(7u);
                elems[3] = func_00246554(8u);
                elems[4] = func_00246554(9u);
                cnt = 5;
            } else if (b2f == 0x16u) {
                elems[0] = func_00246554(5u);
                elems[1] = func_00246554(6u);
                elems[2] = func_00246554(7u);
                elems[3] = func_00246554(8u);
                elems[4] = func_00246554(9u);
                elems[5] = func_00246554(3u);
                cnt = 6;
            } else {
                elems[0] = func_00246554(b2f);
            }
            for (s32 i = 0; i < cnt; ++i) {
                results[i] = ui_func_002462a0(target_idx, elems[i], skill[0x23], -1);
                results[i] |= ui_func_0022aaac(target_idx, elems[i]);
                if ((results[i] & 0x170000u) != 0u) {
                    return 3;
                }
            }
            return 0;
        }
    }

    u16 h_c6 = *reinterpret_cast<const u16*>(r7_target + 0x1C6u);
    if ((h_c6 & 0x200u) != 0u ||
        (h_c6 & 0x80u) != 0u ||
        (h_c6 & 0x100u) != 0u ||
        (*reinterpret_cast<const u32*>(r8_ctx + 0xE0u) & 0x20000000u) != 0u ||
        (*reinterpret_cast<const u32*>(r8_ctx + 0x44A0u) & 0x40000u) != 0u) {
        return (r4 == 0u) ? 0 : 0x0D;
    }

    f32 s17 = ui_func_0022a824(11u, static_cast<f32>(actor_idx));
    f32 s0_9 = ui_func_0022a824(9u, static_cast<f32>(target_idx));
    s32 diff_1e = static_cast<s32>(*reinterpret_cast<const int16_t*>(sb_actor + 0x1C2u)) -
                  static_cast<s32>(*reinterpret_cast<const int16_t*>(r7_target + 0x1C2u));
    s32 diff_20 = static_cast<s32>(*reinterpret_cast<const int16_t*>(sb_actor + 0x1C4u)) -
                  static_cast<s32>(*reinterpret_cast<const int16_t*>(r7_target + 0x1C4u));

    f32 chance = ((static_cast<f32>(diff_1e) * 0.3499999940395355f + 95.0f) +
                  static_cast<f32>(diff_20) * 0.10000000149011612f) *
                 (s17 * s0_9) * s16;
    if (chance < 50.0f) {
        chance = 50.0f;
    } else if (chance > 98.0f) {
        chance = 98.0f;
    }

    if ((*reinterpret_cast<const u32*>(sb_actor) & 0x10u) == 0u) {
        chance *= *reinterpret_cast<const f32*>(camp_func_0023ebf0() + 4);
    }

    u16 h_1c6_sb = *reinterpret_cast<const u16*>(sb_actor + 0x1C6u);
    if ((h_1c6_sb & 0x10u) != 0u) {
        if ((h_c6 & 0x10u) == 0u) {
            chance = 100.0f;
        }
    } else if ((h_c6 & 0x10u) != 0u) {
        chance = 15.0f;
    }

    s32 roll = static_cast<s32>(script_vm_func_0023ec3c(0x63u));
    if (roll > static_cast<s32>(chance)) {
        return 5;
    }
    return (r4 == 0u) ? 0 : 0x0D;
}

// DECOMP_FUNC(0x003ef40c, 1540)
extern "C" void battle_func_003ef40c() {
    u8* base = reinterpret_cast<u8*>(0x00433E70);
    *reinterpret_cast<s32*>(base + 0x000u) = -1;
    *reinterpret_cast<s32*>(base + 0x004u) = -1;

    auto init_slot = [&](u32 off, u32 a0, u32 a1, u32 a2, bool set_z, f32 z0, f32 z1) {
        f32* f = reinterpret_cast<f32*>(base + off);
        f[0] = 0.0f;
        f[1] = 0.0f;
        f[2] = 1.0f;
        f[3] = 1.0f;
        *reinterpret_cast<u32*>(base + off + 0x18u) = battle_func_002c5fa4(a0, a1, a2);
        if (set_z) {
            f[8] = z0;
            f[9] = z1;
        }
    };

    *reinterpret_cast<u32*>(base + 0x008u) = 0u;
    *reinterpret_cast<u32*>(base + 0x00Cu) = 0u;
    init_slot(0x010u, 6u, 1u, 0u, true, 0.0f, 0.0020000000949949026f);

    {
        f32* f = reinterpret_cast<f32*>(base + 0x050u);
        f[4] = 0.414000004529953f;
        f[5] = 0.0f;
        f[6] = 0.0f;
        f[7] = 1.0f;
        f[8] = 0.828000009059906f;
        f[9] = 1.0f;
        *reinterpret_cast<u32*>(base + 0x078u) = battle_func_002c5fa4(6u, 7u, 0u);
        f[12] = 9.999999747378752e-05f;
        f[13] = 0.0005000000237487257f;
    }

    init_slot(0x09Cu, 6u, 1u, 0u, false, 0.0f, 0.0f);
    init_slot(0x0DCu, 6u, 1u, 0u, true, -0.07000000029802322f, 0.03999999910593033f);
    init_slot(0x11Cu, 6u, 1u, 0u, true, 0.0f, 0.0010000000474974513f);
    init_slot(0x144u, 6u, 1u, 0u, true, 0.0f, 0.004000000189989805f);
    init_slot(0x178u, 6u, 7u, 0u, true, 0.0f, 0.0f);
    init_slot(0x1B8u, 6u, 7u, 0u, true, 0.0f, 0.0f);
    init_slot(0x1F8u, 6u, 1u, 0u, true, 0.0f, 0.0f);
    init_slot(0x238u, 5u, 0u, 1u, true, 0.0f, 0.0f);
    init_slot(0x278u, 6u, 7u, 0u, true, 0.0f, 0.0f);
    init_slot(0x2B8u, 6u, 1u, 0u, true, 0.0f, 0.0f);
}

extern "C" s32 camp_func_0029d8e4(u8* list);
extern "C" const u8* camp_func_00254298(u16 id);
extern "C" s32 camp_func_00200410(u16 id);
extern "C" void camp_func_00290c38(
    u8* list, s32 x, s32 y, u32 a3,
    u32 s0, u32 s1, u32 s2, u32 s3,
    u32 s4, u32 s5, u32 s6, u32 s7,
    s32 s8, s32 s9, s32 s10, u32 s11
);

namespace {

inline void set_draw_mode_00203554(u32 mode) {
    u8* g = *reinterpret_cast<u8**>(0x0044EA00u) + 0x130Cu;
    u32 idx = *reinterpret_cast<u32*>(g);
    u32* slot = reinterpret_cast<u32*>(g + 8u + idx * 4u);
    u32 prev = *slot;
    *slot = mode;
    if (g[0x18] != 0u || prev != mode) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<u32*>(g + 0x1Cu))(mode);
        g[0x18] = 0u;
    }
}

} // namespace

// DECOMP_FUNC(0x00203554, 1552)
extern "C" void ui_func_00203554(s32 x, s32 y) {
    u8* r5 = func_00262a44();
    if (r5 == nullptr) {
        return;
    }

    func_002bf558(2u, 0x24u, 6u, static_cast<u32>(x), static_cast<u32>(y), 0x65u);
    ui_func_002bf460(2u, 0x24u, 0x1D2u, static_cast<u32>(x), static_cast<u32>(y), 0x6Au);

    u8* list = r5 + 0x9508u;
    s32 base_idx = camp_func_0029f260(list);
    s32 count = camp_func_0029d8e4(list);

    char buf[0x40];
    for (s32 i = 0; i < count; ++i) {
        if (static_cast<s8>(r5[0x252u]) != 0 && camp_func_0029f248(list) == i) {
            continue;
        }
        const u8* l_i = camp_func_002bf6d0(0x24u, static_cast<u32>(i + 0x2E));
        u16 item_id = *reinterpret_cast<const u16*>(r5 + 0x9468u + (base_idx + i) * 2);
        const u8* item = camp_func_00254298(item_id);
        if (item == nullptr) {
            continue;
        }
        s32 ix = *reinterpret_cast<const int16_t*>(l_i + 8) + x;
        s32 iy = *reinterpret_cast<const int16_t*>(l_i + 10) + y;
        ui_func_002bf460(2u, 0x24u, 0x1D3u, static_cast<u32>(ix), static_cast<u32>(iy), 0x6Au);
        reinterpret_cast<void (*)(char*, const char*, const char*)>(ui_func_002be7fc)(
            buf, "%s", reinterpret_cast<const char*>(item + 8)
        );
        const u8* l_txt = camp_func_002bf6d0(0x24u, 0x1D5u);
        ui_func_002be77c(
            2u, 0xFFu, buf,
            static_cast<f32>(ix + *reinterpret_cast<const int16_t*>(l_txt + 8)),
            static_cast<f32>(iy + *reinterpret_cast<const int16_t*>(l_txt + 10)),
            0.5859375f, 0.0f, 1.0f
        );
        if (camp_func_00200410(item_id) != 0) {
            const u8* l_eq = camp_func_002bf6d0(0x24u, 0x1D4u);
            func_002bf558(
                2u, 0x24u, 7u,
                static_cast<u32>(ix + *reinterpret_cast<const int16_t*>(l_eq + 8)),
                static_cast<u32>(iy + *reinterpret_cast<const int16_t*>(l_eq + 10)),
                0x6Au
            );
        }
    }

    s32 sel_base = camp_func_0029f260(list);
    s32 sel_cur = camp_func_0029f248(list);
    u16 sel_id = *reinterpret_cast<const u16*>(r5 + 0x9468u + (sel_base + sel_cur) * 2);
    const u8* sel_item = camp_func_00254298(sel_id);

    if (static_cast<s8>(r5[0x252u]) != 0 && sel_item != nullptr) {
        s32 sel_idx = camp_func_0029f248(list);
        const u8* r4_l = camp_func_002bf6d0(0x24u, static_cast<u32>(sel_idx + 0x3F));
        s32 rx = *reinterpret_cast<const int16_t*>(r4_l + 8) + x;
        s32 ry = *reinterpret_cast<const int16_t*>(r4_l + 10) + y;

        ui_func_002bf710(*reinterpret_cast<const f32*>(r5 + 0x44u));
        ui_func_002bf460(2u, 0x24u, 0x38u, static_cast<u32>(rx), static_cast<u32>(ry), 0x79u);
        ui_func_002bf460(2u, 0x24u, 0x39u, static_cast<u32>(rx), static_cast<u32>(ry), 0x79u);
        ui_func_002bf460(2u, 0x24u, 0x3Au, static_cast<u32>(rx), static_cast<u32>(ry), 0x79u);
        ui_func_002bf710(1.0f);
        ui_func_002bf460(2u, 0x24u, 0x3Bu, static_cast<u32>(rx), static_cast<u32>(ry), 0x7Eu);

        s32 kind = ui_func_0029d8fc(*reinterpret_cast<const int16_t*>(r5 + 0x438u + sel_idx * 2));
        u32 spr = (kind == 1 || kind == 2 || kind == 6) ? 0x3Du : 0x3Cu;
        ui_func_002bf460(2u, 0x24u, spr, static_cast<u32>(rx), static_cast<u32>(ry), 0x7Eu);

        const u8* sb_l = camp_func_002bf6d0(0x24u, 0x3Cu);
        set_draw_mode_00203554(3u);
        const int16_t* box = *reinterpret_cast<const int16_t* const*>(sb_l + 12);
        func_0029a418(
            rx + *reinterpret_cast<const int16_t*>(sb_l + 8),
            ry + *reinterpret_cast<const int16_t*>(sb_l + 10),
            box[0], box[1], 1u
        );
        s32 ty = shop_func_002bef70(r5 + 0xB0u) + ry;
        s32 tx = ui_func_002bef7c() + rx;
        ui_func_002bf460(2u, 0x24u, 0x3Eu, static_cast<u32>(tx), static_cast<u32>(ty), 0x83u);

        set_draw_mode_00203554(0u);
        ui_func_002bf460(2u, 0x24u, 0x1D6u, static_cast<u32>(rx), static_cast<u32>(ry), 0x83u);
        reinterpret_cast<void (*)(char*, const char*, const char*)>(ui_func_002be7fc)(
            buf, "%s", reinterpret_cast<const char*>(sel_item + 8)
        );
        const u8* l_sel_txt = camp_func_002bf6d0(0x24u, 0x1D8u);
        ui_func_002be77c(
            3u, 0xFFFFFFFFu, buf,
            static_cast<f32>(rx + *reinterpret_cast<const int16_t*>(l_sel_txt + 8)),
            static_cast<f32>(ry + *reinterpret_cast<const int16_t*>(l_sel_txt + 10)),
            0.48828125f, 0.0f, 1.0f
        );
        if (camp_func_00200410(sel_id) != 0) {
            const u8* l_eq = camp_func_002bf6d0(0x24u, 0x1D7u);
            func_002bf558(
                2u, 0x24u, 7u,
                static_cast<u32>(rx + *reinterpret_cast<const int16_t*>(l_eq + 8)),
                static_cast<u32>(ry + *reinterpret_cast<const int16_t*>(l_eq + 10)),
                0x83u
            );
        }
    }

    camp_func_00290c38(
        list, x, y, 0x24u,
        0x23u, 0x24u, 0x25u, 0x1Fu,
        0x21u, 0x20u, 0x22u,
        static_cast<u32>(*reinterpret_cast<const int16_t*>(r5 + 0x476u)),
        *reinterpret_cast<const int16_t*>(r5 + 0x472u),
        *reinterpret_cast<const int16_t*>(r5 + 0x474u),
        0x97, 0u
    );
}

extern "C" s32 ui_func_002fe358(u8* arr, u32 max_n, u32 a2, u8* a3, u32 a4);
extern "C" s32 engine_func_0027e964(u8* ctx, u32 a1);
extern "C" void engine_func_00288424(f32 v);
extern "C" void engine_func_00240650(u8* arr, s32 n);
extern "C" s32 ui_func_0027dd20(u8* ctx, u8* p276);
extern "C" void func_003381cc(u8* ctx, u8* p648_cc);
extern "C" void func_002b7f0a(void* base, s32 nmemb, u32 size, s32 (*cmp)(const void*, const void*));
extern "C" s32 func_002409dc(u8* arg, u8* ctx);

// DECOMP_FUNC(0x0033445c, 1552)
extern "C" s32 ui_func_0033445c(u8* r0_arg, u8* ctx) {
    s32 n = ui_func_002fe358(
        ctx + 0x3F4u, 0x32u,
        *reinterpret_cast<const u32*>(ctx + 0x1E88u),
        ctx + 0x1074u,
        *reinterpret_cast<const u32*>(r0_arg + 8u)
    );
    s32 r_c = engine_func_0027e964(ctx, 1u);
    u8* r5_arr = *reinterpret_cast<u8**>(ctx + 0x1FC0u);
    u16 b_id = *reinterpret_cast<const u16*>(r5_arr + r_c * 648u + 0xCEu);
    u8 b9e = battle_func_002b087c(b_id)[0x9Eu];

    f32 s16 = 0.0f;
    if (b9e == 0u) {
        s16 = 15.0f;
    } else if (b9e == 2u) {
        s16 = -20.0f;
    }
    engine_func_00288424(0.30543264746665955f);

    for (s32 i = 0; i < n; ++i) {
        u8* dst = ctx + 0xA34u + i * 32u;
        u8* src = ctx + 0x3F4u + i * 32u;
        *reinterpret_cast<f32*>(src + 0x18u) += s16;
        u32* d32 = reinterpret_cast<u32*>(dst);
        const u32* s32p = reinterpret_cast<const u32*>(src);
        for (u32 w = 0; w < 8u; ++w) {
            d32[w] = s32p[w];
        }
    }

    engine_func_00240650(ctx + 0x3F4u, n);
    engine_func_00240650(ctx + 0xA34u, n);

    *reinterpret_cast<int16_t*>(ctx + 0x1E84u) = static_cast<int16_t>(n);

    s32 r7_out = -1;
    s32 sp1fc = 0xFF;
    u8* r4_arr = *reinterpret_cast<u8**>(ctx + 0x1E98u);
    s32 r1_idx = 0;

    for (s32 slot_idx = 4; slot_idx < 0x36; ++slot_idx) {
        u8* e = r4_arr + slot_idx * 276u;
        int16_t e60 = *reinterpret_cast<const int16_t*>(e + 0x60u);
        if (e60 >= 0) {
            u32 flags50 = *reinterpret_cast<const u32*>(r5_arr + e60 * 648u);
            if ((flags50 & 0x100u) == 0u) {
                continue;
            }
        } else {
            u32 e50 = *reinterpret_cast<const u32*>(e + 0x50u);
            if ((e50 & 1u) != 0u || (e50 & 0x80u) != 0u) {
                continue;
            }
        }

        *reinterpret_cast<u32*>(e + 0x50u) = 0x491u;
        *reinterpret_cast<int16_t*>(e + 0x60u) = static_cast<int16_t>(r_c);

        u8* src32 = ctx + 0x3F4u + r1_idx * 32u;
        *reinterpret_cast<u32*>(e + 0x0Cu) = *reinterpret_cast<const u32*>(src32 + 0x10u);
        *reinterpret_cast<u32*>(e + 0x10u) = *reinterpret_cast<const u32*>(src32 + 0x14u);
        *reinterpret_cast<u32*>(e + 0x14u) = *reinterpret_cast<const u32*>(src32 + 0x18u);

        *reinterpret_cast<u16*>(e + 0x5Au) = *reinterpret_cast<const u16*>(src32 + 4u);
        *reinterpret_cast<u32*>(e + 0x64u) = *reinterpret_cast<const u32*>(src32 + 8u);
        *reinterpret_cast<u32*>(e + 0x40u) = *reinterpret_cast<const u32*>(src32 + 0x0Cu);
        *reinterpret_cast<u32*>(e + 0xF0u) = 0u;
        *reinterpret_cast<u32*>(e + 0xFCu) = *reinterpret_cast<const u16*>(src32 + 0x1Cu);

        u32 g_col = *reinterpret_cast<const u32*>(0x00439CF8u);
        u32 cur_col = *reinterpret_cast<const u32*>(e + 0x64u);
        u32 cr = ((g_col >> 24) + (cur_col >> 24)) >> 1;
        u32 cg = (((g_col >> 16) & 0xFFu) + ((cur_col >> 16) & 0xFFu)) >> 1;
        u32 cb = (((g_col >> 8) & 0xFFu) + ((cur_col >> 8) & 0xFFu)) >> 1;
        u32 blended = (cr << 24) + (cg << 16) + (cb << 8) + 0xFFu;
        *reinterpret_cast<u32*>(e + 0x64u) = blended;
        *reinterpret_cast<u32*>(e + 0x68u) = blended;
        *reinterpret_cast<u32*>(e + 0x6Cu) = blended;
        *reinterpret_cast<u32*>(e + 0x8Cu) = blended;
        *reinterpret_cast<u32*>(e + 0x90u) = blended;

        s32 e_fc = *reinterpret_cast<const s32*>(e + 0xFCu);
        if (e_fc < sp1fc) {
            sp1fc = e_fc;
        }

        int16_t e60_cur = *reinterpret_cast<const int16_t*>(e + 0x60u);
        u8* p648 = r5_arr + e60_cur * 648u;
        r7_out = *reinterpret_cast<const int16_t*>(p648 + 0x6Eu);
        *reinterpret_cast<f32*>(p648 + 0xD8u + r1_idx * 4u) = *reinterpret_cast<const f32*>(src32);
        int16_t e62 = *reinterpret_cast<const int16_t*>(e + 0x62u);
        for (s32 ip = 0; ip < 0x32; ++ip) {
            int16_t slot_val = *reinterpret_cast<const int16_t*>(p648 + 8u + ip * 2);
            if (slot_val == e62) {
                break;
            }
            if (slot_val < 0) {
                *reinterpret_cast<int16_t*>(p648 + 8u + ip * 2) = e62;
                break;
            }
        }

        r1_idx += 1;
        if (r1_idx > *reinterpret_cast<const int16_t*>(ctx + 0x1E84u) - 1) {
            break;
        }
    }

    if (r7_out != -1) {
        u8* p648 = r5_arr + r7_out * 648u;
        u8* sb_cc = p648 + 0xCCu;
        u8 tmp_entry[0x114];
        for (s32 i = 0; i < 0x32; ++i) {
            int16_t s_id = *reinterpret_cast<const int16_t*>(p648 + 8u + i * 2);
            if (s_id < 0) {
                continue;
            }
            u8* r7_p = r4_arr + s_id * 276u;
            u32 p50 = *reinterpret_cast<const u32*>(r7_p + 0x50u);
            if ((p50 & 1u) == 0u || (p50 & 0x80u) == 0u) {
                continue;
            }
            if (*reinterpret_cast<const s32*>(r7_p + 0xFCu) != sp1fc) {
                continue;
            }
            int16_t head_id = *reinterpret_cast<const int16_t*>(p648 + 8u);
            u8* r8_p = r4_arr + head_id * 276u;
            if (*reinterpret_cast<const s32*>(r8_p + 0xFCu) == sp1fc) {
                f32 d8 = *reinterpret_cast<const f32*>(r8_p + 0x0Cu);
                f32 d7 = *reinterpret_cast<const f32*>(r7_p + 0x0Cu);
                if (d8 * d8 <= d7 * d7) {
                    continue;
                }
            }
            s32 idx8 = ui_func_0027dd20(ctx, r8_p);
            s32 idx7 = ui_func_0027dd20(ctx, r7_p);
            u32* slot8 = reinterpret_cast<u32*>(sb_cc + 0x0Cu + idx8 * 4);
            u32* slot7 = reinterpret_cast<u32*>(sb_cc + 0x0Cu + idx7 * 4);
            u32 tmp_v = *slot8;
            *slot8 = *slot7;
            *slot7 = tmp_v;

            u16 h8 = *reinterpret_cast<const u16*>(r8_p + 0x62u);
            u16 h7 = *reinterpret_cast<const u16*>(r7_p + 0x62u);
            ui_func_002bcf58(tmp_entry, r8_p, 0x114u);
            ui_func_002bcf58(r8_p, r7_p, 0x114u);
            ui_func_002bcf58(r7_p, tmp_entry, 0x114u);
            *reinterpret_cast<u16*>(r8_p + 0x62u) = h8;
            *reinterpret_cast<u16*>(r7_p + 0x62u) = h7;
        }

        u8* ptrs[0x32];
        s32 cnt = 0;
        for (s32 i = 0; i < 0x32; ++i) {
            int16_t s_id = *reinterpret_cast<const int16_t*>(p648 + 8u + i * 2);
            if (s_id >= 0) {
                ptrs[cnt++] = r4_arr + s_id * 276u;
            }
        }
        func_003381cc(ctx, sb_cc);
        func_002b7f0a(ptrs, cnt, 4u, reinterpret_cast<s32 (*)(const void*, const void*)>(0x001920C8u));
        for (s32 i = 0; i < cnt; ++i) {
            *reinterpret_cast<s32*>(ptrs[i] + 0xF4u) = i;
        }
    }

    *reinterpret_cast<u32*>(r0_arg) = 7u;
    return func_002409dc(r0_arg, ctx);
}

// DECOMP_FUNC(0x003ea54c, 1552)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_003ea54c.py).
// Reads the next queued ring-buffer message from self into *out_ptr / *out_len:
// returns the contiguous ring slice when it does not wrap, or resizes the scratch
// vector at self+0x5C and copies both wrapped halves into it; updates max_len at
// self+0x6C and returns 1 (or 0 on scratch allocation failure).
extern "C" s32 engine_func_003ea54c(u8* self, u8** out_ptr, u32* out_len) {
    struct AllocVtable {
        void* (*alloc)(void* self_alloc, u32 size);
        void (*free)(void* self_alloc, void* ptr);
        void (*on_oom)(void* self_alloc, const char* tag, u32 size);
    };
    struct ByteVec {
        AllocVtable** allocator;
        u8* data;
        u32 cap;
        u32 size;
    };

    u8* buf = *reinterpret_cast<u8**>(self + 0x08);
    u32 cap = *reinterpret_cast<u32*>(self + 0x10);
    u32 read_pos = *reinterpret_cast<u32*>(self + 0x14);
    u8* q_arr = *reinterpret_cast<u8**>(self + 0x34);
    u32 q_cap = *reinterpret_cast<u32*>(self + 0x3C);
    u32 q_idx = *reinterpret_cast<u32*>(self + 0x40);

    u32 wrapped_q_idx = (q_idx >= q_cap) ? (q_idx - q_cap) : q_idx;
    u8* desc = q_arr + wrapped_q_idx * 16u;
    u32 msg_len = *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(desc + 4) + 8);

    u32 start_off = (read_pos >= cap) ? (read_pos - cap) : read_pos;
    u32 end_pos = msg_len - 1u + read_pos;
    u32 end_off = (end_pos >= cap) ? (end_pos - cap) : end_pos;

    if (buf + start_off <= buf + end_off) {
        *out_ptr = buf + start_off;
        *out_len = msg_len;
        u32* max_len = reinterpret_cast<u32*>(self + 0x6C);
        if (msg_len > *max_len) {
            *max_len = msg_len;
        }
        return 1;
    }

    ByteVec* vec = reinterpret_cast<ByteVec*>(self + 0x5C);
    u32 old_size = vec->size;
    if (msg_len > old_size) {
        u32 growth = msg_len - old_size;
        if (msg_len <= vec->cap) {
            for (u32 i = 0; i < growth; ++i) {
                vec->data[old_size + i] = 0;
            }
            vec->size = msg_len;
        } else {
            u32 new_cap = func_0022c198(reinterpret_cast<u8*>(vec), msg_len);
            AllocVtable** alloc = vec->allocator;
            u8* new_buf = nullptr;
            u32 cap_used = new_cap;

            if (new_cap != 0) {
                new_buf = static_cast<u8*>((*alloc)->alloc(alloc, new_cap));
                if (!new_buf) {
                    (*alloc)->on_oom(alloc, reinterpret_cast<const char*>(0x0040FF98), new_cap);
                }
            }
            if (!new_buf) {
                if (msg_len == new_cap || msg_len == 0) {
                    (*alloc)->free(alloc, nullptr);
                    return 0;
                }
                cap_used = msg_len;
                new_buf = static_cast<u8*>((*alloc)->alloc(alloc, msg_len));
                if (!new_buf) {
                    (*alloc)->on_oom(alloc, reinterpret_cast<const char*>(0x0040FF98), msg_len);
                    (*alloc)->free(alloc, nullptr);
                    return 0;
                }
            }

            u8* old_data = vec->data;
            for (u32 i = 0; i < old_size; ++i) {
                new_buf[i] = old_data[i];
            }
            vec->data = new_buf;
            vec->cap = cap_used;
            (*alloc)->free(alloc, old_data);
            vec->size = msg_len;
            for (u32 i = 0; i < growth; ++i) {
                new_buf[old_size + i] = 0;
            }
        }
    } else if (msg_len < old_size) {
        vec->size = msg_len;
    }

    cap = *reinterpret_cast<u32*>(self + 0x10);
    read_pos = *reinterpret_cast<u32*>(self + 0x14);
    buf = *reinterpret_cast<u8**>(self + 0x08);
    u32 first_len = cap - read_pos;
    u32 off1 = (read_pos >= cap) ? (read_pos - cap) : read_pos;
    engine_func_002c5ff4(vec->data, buf + off1, first_len);

    q_idx = *reinterpret_cast<u32*>(self + 0x40);
    q_cap = *reinterpret_cast<u32*>(self + 0x3C);
    q_arr = *reinterpret_cast<u8**>(self + 0x34);
    wrapped_q_idx = (q_idx >= q_cap) ? (q_idx - q_cap) : q_idx;
    desc = q_arr + wrapped_q_idx * 16u;
    msg_len = *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(desc + 4) + 8);

    read_pos = *reinterpret_cast<u32*>(self + 0x14);
    cap = *reinterpret_cast<u32*>(self + 0x10);
    buf = *reinterpret_cast<u8**>(self + 0x08);
    u32 pos2 = read_pos + first_len;
    u32 off2 = (pos2 >= cap) ? (pos2 - cap) : pos2;
    engine_func_002c5ff4(vec->data + first_len, buf + off2, msg_len - first_len);

    *out_ptr = vec->data;
    q_idx = *reinterpret_cast<u32*>(self + 0x40);
    q_cap = *reinterpret_cast<u32*>(self + 0x3C);
    q_arr = *reinterpret_cast<u8**>(self + 0x34);
    wrapped_q_idx = (q_idx >= q_cap) ? (q_idx - q_cap) : q_idx;
    desc = q_arr + wrapped_q_idx * 16u;
    msg_len = *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(desc + 4) + 8);
    *out_len = msg_len;

    u32* max_len = reinterpret_cast<u32*>(self + 0x6C);
    if (msg_len > *max_len) {
        *max_len = msg_len;
    }
    return 1;
}

extern "C" void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);

// DECOMP_FUNC(0x003f2bb4, 1572)
extern "C" void ui_func_003f2bb4() {
    u32* obj = reinterpret_cast<u32*>(0x004E6CD0);
    *obj = 0u;
    ui_func_002c3b00(obj);
    engine_func_00225e4c(obj, 0x003576B8u, 0x00100000u);
}

extern "C" s32 ui_func_002c17d4(u32 a0);
extern "C" void battle_func_00246f90(u32 a0, u32 a1, u8* item, u32 flags, u32 a4);
extern "C" void battle_func_00246ea4(u32 a0, u32 a1, u8* item, u32 flags);
extern "C" s32 script_vm_func_00296020(const u8* demon);
extern "C" void battle_func_0026e88c(const u8* demon, u32 bit_idx);
extern "C" void camp_func_00263194(const u8* demon, u16 flags);

static inline __attribute__((always_inline)) void apply_unit_skill_flags(u8* mgr, u8* unit, u32 flags, bool add_mode) {
    u8* table = *reinterpret_cast<u8**>(mgr + 0x1E98u);
    for (s32 j = 0; j < 0x32; ++j) {
        int16_t slot = *reinterpret_cast<const int16_t*>(unit + 8 + j * 2);
        if (slot < 0) {
            continue;
        }
        u8* item = table + static_cast<u32>(slot) * 276u;
        u32 e = script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu));
        if (add_mode) {
            battle_func_00246f90(0u, e, item, flags, 1u);
        } else {
            battle_func_00246ea4(0u, e, item, flags);
        }
    }
}

// DECOMP_FUNC(0x003c35f0, 1588)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_003c35f0.py).
// Dispatches command 0..14 from self+0x10: commands 0..12 update unit selector,
// target group flags (self+0x14..0x16), and flag bitmask (self+0x18); commands
// 13 and 14 apply or remove those flags across matching battle units and party demons.
extern "C" void battle_func_003c35f0(u8* self, u8* mgr) {
    static const u32 kFlagBits[9] = {
        0x10u, 0x02u, 0x20u, 0x40u, 0x80u, 0x100u, 0x200u, 0x400u, 0x08u,
    };

    void* sub = *reinterpret_cast<void**>(self + 0x10u);
    u32 cmd = battle_func_002564cc(sub);

    if (cmd == 0u) {
        *reinterpret_cast<u32*>(self + 0x1Cu) = *battle_func_0022a5f8(sub, 0u);
        return;
    }
    if (cmd <= 3u) {
        self[0x13u + cmd] = static_cast<u8>(battle_func_0022a5d8(sub, cmd));
        return;
    }
    if (cmd <= 12u) {
        u32 bit = kFlagBits[cmd - 4u];
        u32 flags = *reinterpret_cast<u32*>(self + 0x18u);
        if (battle_func_0022a5d8(sub, cmd) != 0) {
            flags |= bit;
        } else {
            flags &= ~bit;
        }
        *reinterpret_cast<u32*>(self + 0x18u) = flags;
        return;
    }
    if (cmd != 13u && cmd != 14u) {
        return;
    }

    if (ui_func_002c17d4(0u) == 0) {
        return;
    }

    bool add_mode = (cmd == 13u);
    u8 f14 = self[0x14u];
    u8 f15 = self[0x15u];
    u32 flags = *reinterpret_cast<u32*>(self + 0x18u);

    if (f14 != 0 || f15 != 0) {
        for (u32 i = 0; i < 0x6Du; ++i) {
            u8* unit = battle_func_00256418(mgr, i, 1u);
            if (!unit) {
                continue;
            }
            u32 unit_flags = *reinterpret_cast<u32*>(unit);
            if (f14 != 0 && (unit_flags & 0x10u) != 0) {
                continue;
            }
            if (f15 != 0 && (unit_flags & 0x10u) == 0) {
                continue;
            }
            apply_unit_skill_flags(mgr, unit, flags, add_mode);
        }
    }

    if (self[0x16u] != 0) {
        s32 count = static_cast<s32>(camp_func_002a8a08()[0x910Bu]);
        for (s32 k = 0; k < count; ++k) {
            s8 idx = static_cast<s8>(camp_func_002a8a08()[0x90F0u + static_cast<u32>(k)]);
            if (idx < 0) {
                continue;
            }
            const u8* demon = camp_func_002a89e4(idx);
            if (!demon || script_vm_func_00296020(demon) != 0) {
                continue;
            }
            if (add_mode) {
                for (u32 bit = 0; bit < 11u; ++bit) {
                    if ((flags & (1u << bit)) != 0) {
                        battle_func_0026e88c(demon, bit);
                    }
                }
            } else {
                camp_func_00263194(demon, static_cast<u16>(flags));
            }
        }
    }

    if (f14 == 0 && f15 == 0) {
        s32 sel = *reinterpret_cast<s32*>(self + 0x1Cu);
        if (sel >= 0) {
            u8* unit = battle_func_00256418(mgr, static_cast<u32>(sel), 1u);
            if (unit) {
                apply_unit_skill_flags(mgr, unit, flags, add_mode);
            }
        }
    }
}

extern "C" void func_002aa938(u32 a0, u32 a1);

// DECOMP_FUNC(0x00143b98, 1604)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_00143b98.py).
// Configures GPU combiner/blend/alpha-test state in global+0x770 from the 6-stage
// descriptor cfg (checking stage compatibility and global[0x107]), translates
// combiner/blend enums into packed state words, updates stage address registers
// via func_00147994, calls func_002aa938(0x81, 0x0A), and emits command 0x000F008E.
extern "C" u32 func_00143b98(const u8* cfg, u32 idx) {
    u8* g = *reinterpret_cast<u8**>(0x004655C0u);
    if (idx != 0u) {
        return 0x0502u;
    }

    u8* state = g + 0x770u;
    const u8* s0 = cfg + 0x34u;
    u32 i = 1u;
    for (; i < 6u; ++i) {
        const u8* si = cfg + 0x34u + i * 0x44u;
        u32 si_0 = *reinterpret_cast<const u32*>(si + 0x00u);
        if (si_0 == 0u) {
            break;
        }
        if (*reinterpret_cast<const u32*>(s0 + 0x34u) != *reinterpret_cast<const u32*>(si + 0x34u) ||
            *reinterpret_cast<const u32*>(s0 + 0x20u) != *reinterpret_cast<const u32*>(si + 0x20u) ||
            *reinterpret_cast<const u32*>(s0 + 0x0Cu) != *reinterpret_cast<const u32*>(si + 0x0Cu) ||
            *reinterpret_cast<const u32*>(s0 + 0x10u) != *reinterpret_cast<const u32*>(si + 0x10u) ||
            *reinterpret_cast<const u32*>(s0 + 0x14u) != *reinterpret_cast<const u32*>(si + 0x14u)) {
            break;
        }
        s32 s0_0 = *reinterpret_cast<const s32*>(s0 + 0x00u);
        s32 si_20 = *reinterpret_cast<const s32*>(si + 0x20u);
        if ((static_cast<s32>(si_0 + static_cast<u32>(si_20) - 1u) >> 25) != (s0_0 >> 25)) {
            break;
        }
        if (static_cast<u32>(s0_0) > si_0) {
            break;
        }
    }

    if (g[0x107u] == 0u || i != 6u) {
        *reinterpret_cast<u32*>(state) &= ~1u;
        return (i != 6u) ? 0x0502u : 0u;
    }

    u32 sc = *reinterpret_cast<u32*>(state + 0x0Cu) & ~0x01100000u;
    *reinterpret_cast<u32*>(state + 0x0Cu) = sc;

    u32 c_r = static_cast<u32>(*reinterpret_cast<const float*>(cfg + 0x18u) * 255.0f);
    u32 c_g = static_cast<u32>(*reinterpret_cast<const float*>(cfg + 0x1Cu) * 255.0f);
    u32 c_b = static_cast<u32>(*reinterpret_cast<const float*>(cfg + 0x20u) * 255.0f);
    u32 c_a = static_cast<u32>(*reinterpret_cast<const float*>(cfg + 0x24u) * 255.0f);
    *reinterpret_cast<u32*>(state + 0x04u) = c_r | (c_g << 8) | (c_b << 16) | (c_a << 24);

    u32 s8 = *reinterpret_cast<u32*>(state + 0x08u);
    s8 = (s8 & ~0x07FF0000u) | ((*reinterpret_cast<const u32*>(s0 + 0x0Cu) & 0x7FFu) << 16);
    s8 = (s8 & ~0x7FFu) | (*reinterpret_cast<const u32*>(s0 + 0x10u) & 0x7FFu);
    *reinterpret_cast<u32*>(state + 0x08u) = s8;

    *reinterpret_cast<u32*>(state + 0x2Cu) &= 0xFF000000u;
    *reinterpret_cast<u32*>(state + 0x38u) =
        (*reinterpret_cast<u32*>(state + 0x38u) & ~0xFu) |
        (*reinterpret_cast<const u32*>(s0 + 0x1Cu) & 0xFu);

    s32 fmt = *reinterpret_cast<const s32*>(s0 + 0x14u);
    if (fmt == 0x6040) {
        sc = (sc & ~0x70007730u) | 0x40100006u;
        *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        *reinterpret_cast<u32*>(state + 0x10u) &= ~0x0F0F1FFFu;
    } else if ((fmt >= 0x1906 && fmt <= 0x190A) || fmt == 0x675A || fmt == 0x675B) {
        sc = (sc & ~0x70000000u) | 0x10000000u;
        *reinterpret_cast<u32*>(state + 0x0Cu) = sc;

        u32 cfg8 = *reinterpret_cast<const u32*>(cfg + 0x08u);
        if (cfg8 == 0x2901u) {
            sc = (sc & ~0x7000u) | 0x2000u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg8 == 0x812Du) {
            sc = (sc & ~0x7000u) | 0x1000u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg8 == 0x812Fu) {
            sc &= ~0x7000u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg8 == 0x8370u) {
            sc = (sc & ~0x7000u) | 0x3000u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        }

        u32 cfgc = *reinterpret_cast<const u32*>(cfg + 0x0Cu);
        if (cfgc == 0x2901u) {
            sc = (sc & ~0x700u) | 0x200u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfgc == 0x812Du) {
            sc = (sc & ~0x700u) | 0x100u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfgc == 0x812Fu) {
            sc &= ~0x700u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfgc == 0x8370u) {
            sc = (sc & ~0x700u) | 0x300u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        }

        u32 cfg0 = *reinterpret_cast<const u32*>(cfg + 0x00u);
        if (cfg0 == 0x2600u) {
            sc &= ~2u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg0 == 0x2601u) {
            sc |= 2u;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        }

        u32 cfg4 = *reinterpret_cast<const u32*>(cfg + 0x04u);
        u32 s10 = *reinterpret_cast<u32*>(state + 0x10u);
        if (cfg4 == 0x2600u) {
            s10 &= ~0x0F0F0000u;
            sc &= ~0x01000004u;
            *reinterpret_cast<u32*>(state + 0x10u) = s10;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg4 == 0x2601u) {
            s10 &= ~0x0F0F0000u;
            sc = (sc & ~0x01000000u) | 4u;
            *reinterpret_cast<u32*>(state + 0x10u) = s10;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        } else if (cfg4 >= 0x2700u && cfg4 <= 0x2703u) {
            u32 unit_idx = (*reinterpret_cast<const u32*>(s0 + 0x34u) - 1u) & 0xFu;
            s32 cfg14 = *reinterpret_cast<const s32*>(cfg + 0x14u);
            u32 alpha_ref = (cfg14 >= 0) ? (static_cast<u32>(cfg14) & 0xFu) : 0u;
            s10 = (s10 & ~0x0F0F0000u) | (unit_idx << 16) | (alpha_ref << 24);
            if (cfg4 & 1u) {
                sc |= 4u;
            } else {
                sc &= ~4u;
            }
            if (cfg4 & 2u) {
                sc |= 0x01000000u;
            } else {
                sc &= ~0x01000000u;
            }
            *reinterpret_cast<u32*>(state + 0x10u) = s10;
            *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
        }

        s10 &= ~0x1FFFu;
        *reinterpret_cast<u32*>(state + 0x10u) = s10;
        u32 fmt_bits = (fmt == 0x675A) ? 2u : 0u;
        sc = (sc & ~0x30u) | (fmt_bits << 4);
        *reinterpret_cast<u32*>(state + 0x0Cu) = sc;
    } else {
        return 0x0502u;
    }

    u32 addr0 = func_00147994(*reinterpret_cast<const u32*>(cfg + 0x34u));
    *reinterpret_cast<u32*>(state + 0x14u) =
        (*reinterpret_cast<u32*>(state + 0x14u) & 0xC0000000u) | (addr0 >> 3);

    for (u32 k = 1u; k < 6u; ++k) {
        u32 addr_k = func_00147994(*reinterpret_cast<const u32*>(cfg + 0x34u + k * 0x44u));
        u32* dst = reinterpret_cast<u32*>(state + 0x14u + k * 4u);
        *dst = (*dst & ~0x003FFFFFu) | ((addr_k >> 3) & 0x003FFFFFu);
    }

    *reinterpret_cast<u32*>(state) |= 1u;
    func_002aa938(0x81u, 0x0Au);

    u32* cmd_cur = *reinterpret_cast<u32**>(0x004652A0u);
    u32* cmd_end = *reinterpret_cast<u32**>(0x004652A4u);
    if (cmd_cur < cmd_end) {
        cmd_cur[0] = *reinterpret_cast<u32*>(state + 0x38u);
        cmd_cur[1] = 0x000F008Eu;
        *reinterpret_cast<u32**>(0x004652A0u) = cmd_cur + 2;
    }
    return 0u;
}

extern "C" s32 camp_func_0029ee4c(const u8* demon, s32 status_bit);
extern "C" s32 func_00262664(const u8* mc);
extern "C" s32 func_00269e54(const u8* demon);
extern "C" s32 script_vm_func_00295fac(s32 status_bit);
extern "C" void script_vm_func_00262648(s32 status_bit);
extern "C" s32 script_vm_func_0031c494(s32 unit_idx, const u8* skill, s32 dry_run);
extern "C" s32 func_0032b3e8(const u8* skill, u16 status_mask);
extern "C" s32 script_vm_func_002e3380(s32 unit_idx, const u8* skill, s32 prev_res, s32 dry_run);

static inline __attribute__((always_inline)) s32 calc_heal_amount(u16 flat, u8 pct, s32 max_val, bool revive_fallback) {
    if (flat != 0u) {
        return static_cast<s32>(flat);
    }
    if (pct == 0u) {
        return 0;
    }
    s32 val = (static_cast<s32>(pct) * static_cast<s32>(static_cast<int16_t>(max_val))) / 100;
    if (val == 0 && revive_fallback) {
        val = 1;
    }
    return val;
}

// DECOMP_FUNC(0x00232cfc, 1624)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_00232cfc.py).
// Applies or dry-runs a camp healing/revive/status-cure skill on protagonist
// (unit_idx < 0) or party demon (unit_idx >= 0), updating HP/MP (or writing
// predicted gains to out_hp/out_mp) and returning 0 on effect or 1 if no-op/blocked.
extern "C" s32 camp_func_00232cfc(s32 unit_idx, const u8* skill, s32 dry_run, s32* out_hp, s32* out_mp) {
    if (*reinterpret_cast<const u16*>(skill + 0x62u) != 0u) {
        return 1;
    }

    u8* mc = nullptr;
    u8* demon = nullptr;
    if (unit_idx < 0) {
        mc = const_cast<u8*>(script_vm_func_002b66ec());
    } else {
        demon = const_cast<u8*>(camp_func_002a89e4(unit_idx));
        if (!demon || camp_func_0029ee4c(demon, 10) != 0 || camp_func_0029ee4c(demon, 2) != 0) {
            return 1;
        }
    }

    s32 mc_max_hp = 0;
    if (mc) {
        mc_max_hp = (ui_func_00293c98() == nullptr)
                        ? static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x1Cu))
                        : func_00262664(mc);
    }

    s32 demon_max_hp = 0;
    if (demon) {
        demon_max_hp = (ui_func_00293c98() == nullptr)
                           ? static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x0Eu))
                           : func_00269e54(demon);
    }

    s32 res = 1;
    u8 kind = skill[0x6Au] & 0x7Fu;
    if (kind == 0x0Eu || kind == 0x01u) {
        if (mc) {
            if (script_vm_func_00295fac(1) != 0) {
                if (dry_run != 0) {
                    if (out_hp) {
                        if (script_vm_func_00295fac(3) != 0) {
                            *out_hp = 1;
                        } else {
                            s32 val = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                                       skill[0x68u], mc_max_hp, true);
                            *out_hp = val;
                        }
                    }
                } else {
                    script_vm_func_00262648(2);
                    u16 new_hp;
                    if (script_vm_func_00295fac(3) != 0) {
                        new_hp = static_cast<u16>(*reinterpret_cast<const u16*>(mc + 0x2Au) + 1u);
                    } else {
                        s32 val = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                                   skill[0x68u], mc_max_hp, true);
                        new_hp = static_cast<u16>(val + static_cast<s32>(*reinterpret_cast<const u16*>(mc + 0x2Au)));
                    }
                    *reinterpret_cast<u16*>(mc + 0x2Au) = new_hp;
                    if (static_cast<int16_t>(new_hp) <= 0) {
                        *reinterpret_cast<u16*>(mc + 0x2Au) = 1u;
                    }
                }
                res = 0;
            }
        } else {
            if (camp_func_0029ee4c(demon, 1) != 0) {
                if (dry_run != 0) {
                    if (out_hp) {
                        if (camp_func_0029ee4c(demon, 3) != 0) {
                            *out_hp = 1;
                        } else {
                            s32 val = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                                       skill[0x68u], demon_max_hp, true);
                            *out_hp = val;
                        }
                    }
                } else {
                    camp_func_00263194(demon, 2u);
                    u16 new_hp;
                    if (camp_func_0029ee4c(demon, 3) != 0) {
                        new_hp = static_cast<u16>(*reinterpret_cast<const u16*>(demon + 0x2Au) + 1u);
                    } else {
                        s32 val = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                                   skill[0x68u], demon_max_hp, true);
                        new_hp = static_cast<u16>(val + static_cast<s32>(*reinterpret_cast<const u16*>(demon + 0x2Au)));
                    }
                    *reinterpret_cast<u16*>(demon + 0x2Au) = new_hp;
                    if (static_cast<int16_t>(new_hp) <= 0) {
                        *reinterpret_cast<u16*>(demon + 0x2Au) = 1u;
                    }
                }
                res = 0;
            }
        }

        if ((skill[0x6Eu] & 2u) != 0u) {
            res = script_vm_func_002e3380(unit_idx, skill, res, dry_run);
        }
        return res;
    }

    if (mc) {
        if (script_vm_func_00295fac(1) != 0) {
            return 1;
        }
    } else {
        if (camp_func_0029ee4c(demon, 1) != 0) {
            return 1;
        }
    }

    if ((skill[0x6Eu] & 2u) != 0u) {
        res = script_vm_func_0031c494(unit_idx, skill, dry_run);
    }

    if (mc) {
        s32 cure = func_0032b3e8(skill, *reinterpret_cast<const u16*>(mc + 0x72u));
        if (cure != 0) {
            if (dry_run == 0) {
                script_vm_func_00262648(cure);
            }
            res = 0;
        }

        s32 hp_gain = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                       skill[0x68u], mc_max_hp, true);
        if (hp_gain != 0) {
            if (script_vm_func_00295fac(3) != 0 && hp_gain > 1) {
                hp_gain = 1;
            }
            s32 cur_hp = static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x2Au));
            if (cur_hp < mc_max_hp) {
                if (dry_run == 0) {
                    *reinterpret_cast<int16_t*>(mc + 0x2Au) = static_cast<int16_t>(cur_hp + hp_gain);
                } else if (out_hp) {
                    s32 diff = mc_max_hp - cur_hp;
                    *out_hp = (hp_gain > diff) ? diff : hp_gain;
                }
                res = 0;
            }
        }

        s32 mc_max_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x1Eu));
        s32 mp_gain = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x66u),
                                       skill[0x69u], mc_max_mp, true);
        if (mp_gain != 0) {
            if (script_vm_func_00295fac(3) != 0 && mp_gain > 1) {
                mp_gain = 1;
            }
            s32 cur_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x2Cu));
            if (cur_mp < mc_max_mp) {
                if (dry_run == 0) {
                    *reinterpret_cast<int16_t*>(mc + 0x2Cu) = static_cast<int16_t>(cur_mp + mp_gain);
                } else if (out_mp) {
                    s32 diff = mc_max_mp - cur_mp;
                    *out_mp = (mp_gain > diff) ? diff : mp_gain;
                }
                res = 0;
            }
        }

        s32 final_hp = static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x2Au));
        if (mc_max_hp < final_hp) {
            final_hp = mc_max_hp;
        }
        *reinterpret_cast<int16_t*>(mc + 0x2Au) = static_cast<int16_t>(final_hp);

        s32 final_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(mc + 0x2Cu));
        if (final_mp > mc_max_mp) {
            final_mp = mc_max_mp;
        }
        *reinterpret_cast<int16_t*>(mc + 0x2Cu) = static_cast<int16_t>(final_mp);
    } else {
        s32 cure = func_0032b3e8(skill, *reinterpret_cast<const u16*>(demon + 0x44u));
        if (cure != 0) {
            if (dry_run == 0) {
                camp_func_00263194(demon, static_cast<u16>(cure));
            }
            res = 0;
        }

        s32 hp_gain = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x64u),
                                       skill[0x68u], demon_max_hp, true);
        if (hp_gain != 0) {
            if (camp_func_0029ee4c(demon, 3) != 0 && hp_gain > 1) {
                hp_gain = 1;
            }
            s32 cur_hp = static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x2Au));
            if (cur_hp < demon_max_hp) {
                if (dry_run == 0) {
                    *reinterpret_cast<int16_t*>(demon + 0x2Au) = static_cast<int16_t>(cur_hp + hp_gain);
                } else if (out_hp) {
                    s32 diff = demon_max_hp - cur_hp;
                    *out_hp = (hp_gain > diff) ? diff : hp_gain;
                }
                res = 0;
            }
        }

        s32 demon_max_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x10u));
        s32 mp_gain = calc_heal_amount(*reinterpret_cast<const u16*>(skill + 0x66u),
                                       skill[0x69u], demon_max_mp, true);
        if (mp_gain != 0) {
            if (camp_func_0029ee4c(demon, 3) != 0 && mp_gain > 1) {
                mp_gain = 1;
            }
            s32 cur_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x2Cu));
            if (cur_mp < demon_max_mp) {
                if (dry_run == 0) {
                    *reinterpret_cast<int16_t*>(demon + 0x2Cu) = static_cast<int16_t>(cur_mp + mp_gain);
                } else if (out_mp) {
                    s32 diff = demon_max_mp - cur_mp;
                    *out_mp = (mp_gain > diff) ? diff : mp_gain;
                }
                res = 0;
            }
        }

        s32 final_hp = static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x2Au));
        if (demon_max_hp < final_hp) {
            final_hp = demon_max_hp;
        }
        *reinterpret_cast<int16_t*>(demon + 0x2Au) = static_cast<int16_t>(final_hp);

        s32 final_mp = static_cast<s32>(*reinterpret_cast<const int16_t*>(demon + 0x2Cu));
        if (final_mp > demon_max_mp) {
            final_mp = demon_max_mp;
        }
        *reinterpret_cast<int16_t*>(demon + 0x2Cu) = static_cast<int16_t>(final_mp);
    }

    if ((skill[0x6Eu] & 2u) != 0u) {
        res = script_vm_func_002e3380(unit_idx, skill, res, dry_run);
    }
    return res;
}

extern "C" void script_vm_func_002bef14();
extern "C" const char* script_vm_func_0025b8a8(u32 id);
extern "C" void script_vm_func_002be548(s16 id, s32 x, s32 y, u32 a3, u32 a4);
extern "C" const char* script_vm_func_002be828(u32 id, u32 a1);

// DECOMP_FUNC(0x002ca048, 1628)
extern "C" s32 ui_func_002ca048() {
    u8* const* g_4475b8_ptr = reinterpret_cast<u8* const*>(0x004475B8);
    s32 state = *reinterpret_cast<const s32*>(*g_4475b8_ptr + 0x18u);
    if (state < 2 || state >= 0xB) {
        return 0;
    }

    u8* const* g_44ea00_ptr = reinterpret_cast<u8* const*>(0x0044EA00);
    ui_func_002c3ba8(*g_44ea00_ptr);
    u32 new_mode = ui_func_002c5f7c(1u, 0u);
    u8* mgr = *g_44ea00_ptr + 0x124Cu;
    {
        u32 cnt = *reinterpret_cast<const u32*>(mgr);
        u32 prev = *reinterpret_cast<const u32*>(mgr + 8u + cnt * 4u);
        *reinterpret_cast<u32*>(mgr) = cnt + 1u;
        *reinterpret_cast<u32*>(mgr + 8u + (cnt + 1u) * 4u) = new_mode;
        if (mgr[0x18u] != 0u || prev != new_mode) {
            reinterpret_cast<void (*)()>(*reinterpret_cast<const u32*>(mgr + 0x1Cu))();
            mgr[0x18u] = 0u;
        }
    }

    if (state == 5 || state == 6) {
        ui_func_002bf710(1.0f);
        script_vm_func_002bef14();
        u8* st = *g_4475b8_ptr;
        if (st[0x20u] != 0u) {
            s32 t = *reinterpret_cast<const s32*>(st + 0x24u);
            f32 s18 = (t >= 10) ? 0.0f : (static_cast<f32>(t * 40) + (-400.0f));
            if (*reinterpret_cast<const s32*>(st + 0x0Cu) == 0) {
                const u8* l0 = camp_func_002bf6d0(0x0Eu, 0x10Bu);
                s32 x0 = static_cast<s32>(s18);
                for (u32 id = 0x107u; id <= 0x10Au; ++id) {
                    ui_func_002bf460(2u, 0x0Eu, id, x0, 0u, 0x0Bu);
                }
                char buf[0x28];
                const char* str = script_vm_func_0025b8a8(
                    *reinterpret_cast<const u32*>(0x0049F91Cu + 0xA8u));
                reinterpret_cast<void (*)(char*, const char*, const char*)>(ui_func_002be7fc)(
                    buf, "%s", str);
                ui_func_002be77c(
                    3u, 0xFFFFFFFFu, buf,
                    static_cast<f32>(*reinterpret_cast<const s16*>(l0 + 8)) + s18,
                    static_cast<f32>(*reinterpret_cast<const s16*>(l0 + 10)),
                    0.0f, 1.0f, 1.0f);
            }

            s32 t2 = *reinterpret_cast<const s32*>(st + 0x24u);
            f32 x_slide = (t2 >= 10) ? 0.0f : (400.0f - static_cast<f32>(t2 * 40));
            u32 x_off = static_cast<u32>(static_cast<s32>(x_slide));
            if (*reinterpret_cast<const s32*>(st + 0x0Cu) == 2) {
                func_002bf558(2u, 0x1Cu, 0x1Eu, x_off, 0u, 0x0Bu);
            } else {
                func_002bf558(2u, 0x1Cu, 0x1Au, x_off, 0u, 0x0Bu);
            }

            const u8* g_49fd38 = reinterpret_cast<const u8*>(0x0049FD38);
            s16 total = *reinterpret_cast<const s16*>(g_49fd38 + 0xA6u);
            for (s32 i = 0; i < total; ++i) {
                const u8* l_a = camp_func_002bf6d0(0x1Cu, 0x1105u + static_cast<u32>(i));
                const u8* l_b = camp_func_002bf6d0(0x1Cu, 0x110Du + static_cast<u32>(i));
                const u8* l_c = camp_func_002bf6d0(0x1Cu, 0x1101u);
                const u8* l_d = camp_func_002bf6d0(0x1Cu, 0x1100u);
                const u8* l_e = camp_func_002bf6d0(0x1Cu, 0x1104u);
                const u8* l_f = camp_func_002bf6d0(0x1Cu, 0x1102u);
                const u8* l_g = camp_func_002bf6d0(0x1Cu, 0x1103u);

                s16 item_id = *reinterpret_cast<const s16*>(g_49fd38 + 0x54u + i * 2);
                s32 ix = static_cast<s32>(
                    static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide +
                    static_cast<f32>(*reinterpret_cast<const s16*>(l_d + 8)));
                s32 iy = *reinterpret_cast<const s16*>(l_a + 10) + *reinterpret_cast<const s16*>(l_d + 10);
                script_vm_func_002be548(item_id, ix, iy, 0x6Fu, 0u);

                if (g_49fd38[0x74u + i] != 0u) {
                    s32 cur_t = *reinterpret_cast<const s32*>(st + 0x24u);
                    if ((cur_t % 30) < 20) {
                        u32 bx = static_cast<u32>(static_cast<s32>(
                            static_cast<f32>(*reinterpret_cast<const s16*>(l_b + 8)) + x_slide));
                        u32 by = static_cast<u32>(*reinterpret_cast<const s16*>(l_b + 10));
                        for (u32 id = 0x10B9u; id <= 0x10BBu; ++id) {
                            ui_func_002bf460(2u, 0x1Cu, id, bx, by, 0x0Bu);
                        }
                    }
                }

                const char* iname = script_vm_func_002be828(static_cast<u32>(item_id), 0u);
                char ibuf[0x28];
                reinterpret_cast<void (*)(char*, const char*, const char*)>(ui_func_002be7fc)(
                    ibuf, "%s", iname);
                ui_func_002be77c(
                    2u, 0x323232FFu, ibuf,
                    static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide +
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_c + 8)),
                    static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 10) + *reinterpret_cast<const s16*>(l_c + 10)),
                    0.0f, 1.0f, 1.0f);

                s32 qty = *reinterpret_cast<const s16*>(g_49fd38 + 0x84u + i * 2);
                u32 tens = static_cast<u32>(qty / 10);
                u32 ones = static_cast<u32>(qty % 10);

                ui_func_002bf460(
                    2u, 0x1Cu, 0x10FEu,
                    static_cast<u32>(static_cast<s32>(
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide)),
                    static_cast<u32>(*reinterpret_cast<const s16*>(l_a + 10)), 0x0Bu);
                ui_func_002bf460(
                    2u, 0x0Du, 0x0Du,
                    static_cast<u32>(static_cast<s32>(
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide +
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_e + 8)))),
                    static_cast<u32>(*reinterpret_cast<const s16*>(l_a + 10) + *reinterpret_cast<const s16*>(l_e + 10)),
                    0x0Bu);
                ui_func_002bf460(
                    2u, 0x0Du, tens,
                    static_cast<u32>(static_cast<s32>(
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide +
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_g + 8)))),
                    static_cast<u32>(*reinterpret_cast<const s16*>(l_a + 10) + *reinterpret_cast<const s16*>(l_g + 10)),
                    0x0Bu);
                ui_func_002bf460(
                    2u, 0x0Du, ones,
                    static_cast<u32>(static_cast<s32>(
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_a + 8)) + x_slide +
                        static_cast<f32>(*reinterpret_cast<const s16*>(l_f + 8)))),
                    static_cast<u32>(*reinterpret_cast<const s16*>(l_a + 10) + *reinterpret_cast<const s16*>(l_f + 10)),
                    0x0Bu);
            }
        }
    }

    mgr = *g_44ea00_ptr + 0x124Cu;
    {
        u32 cnt = *reinterpret_cast<const u32*>(mgr);
        u32 prev = *reinterpret_cast<const u32*>(mgr + 8u + cnt * 4u);
        *reinterpret_cast<u32*>(mgr) = cnt - 1u;
        u32 cur = *reinterpret_cast<const u32*>(mgr + 8u + (cnt - 1u) * 4u);
        if (mgr[0x18u] != 0u || prev != cur) {
            reinterpret_cast<void (*)()>(*reinterpret_cast<const u32*>(mgr + 0x1Cu))();
            mgr[0x18u] = 0u;
        }
    }
    return 0;
}

extern "C" s32 func_0022f34c(u32 id);
extern "C" void func_00230ec0(u8* ui_obj, s16 id, s32 x, s32 y, u32 a4, u32 a5);
extern "C" const char* shop_func_00230e14(u32 id, u32 a1);
extern "C" s32 shop_func_002466dc(u32* packed_id);

// DECOMP_FUNC(0x003a23d4, 1684)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_003a23d4.py).
// Draws a shop/inventory row at slot_idx/row_idx (highlighted when selected != 0):
// renders selection frames, background rect/scroll, item icon and name (with id0
// fallback when func_0022f34c(id1) == 0), price or secondary icon/name, quantity
// ("* %3d"), and equipped/available badge.
extern "C" void ui_func_003a23d4(u8* self, u32 slot_idx, u32 selected, u32 row_idx) {
    const u8* entry = self + 0x9D00u + row_idx * 6u;
    u16 id0 = *reinterpret_cast<const u16*>(entry + 0x1Cu);
    u16 id1 = *reinterpret_cast<const u16*>(entry + 0x1Eu);
    u16 qty = *reinterpret_cast<const u16*>(entry + 0x20u);
    if (id0 == 0u) {
        return;
    }

    s32 z_base = *reinterpret_cast<const s32*>(self + 0x37Cu);
    if (selected != 0u) {
        z_base += 1;
    }
    f32 alpha = static_cast<f32>(256 - z_base) * (1.0f / 256.0f);

    u8* ui_obj = self + 0x380u;
    const u8* base_l = camp_func_002bf6c8(ui_obj, (selected != 0u) ? (slot_idx + 0x4Fu) : (slot_idx + 0x27u));
    s32 bx = *reinterpret_cast<const s16*>(base_l + 8);
    s32 by = *reinterpret_cast<const s16*>(base_l + 10);

    if (selected != 0u) {
        ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x500u));
        ui_func_00230f18(ui_obj, 0x47u, bx, by, static_cast<u32>(z_base));
        ui_func_00230f18(ui_obj, 0x48u, bx, by, static_cast<u32>(z_base));
        ui_func_00230f18(ui_obj, 0x49u, bx, by, static_cast<u32>(z_base));
        ui_func_002bf710(1.0f);
        camp_func_00231d60(ui_obj, 0x4Au, bx, by, static_cast<u32>(z_base), 1u);
        u32 frame_id = (static_cast<s8>(self[0x839u]) != 0) ? 0x4Cu : 0x4Bu;
        camp_func_00231d60(ui_obj, frame_id, bx, by, static_cast<u32>(z_base), 1u);

        const u8* l4e = camp_func_002bf6c8(ui_obj, 0x4Eu);
        const u8* l4e_rect = *reinterpret_cast<const u8* const*>(l4e + 0x0Cu);
        func_002313ec(*reinterpret_cast<const s16*>(l4e + 8) + bx,
                      *reinterpret_cast<const s16*>(l4e + 10) + by,
                      *reinterpret_cast<const s16*>(l4e_rect),
                      *reinterpret_cast<const s16*>(l4e_rect + 2));

        const u8* l4d = camp_func_002bf6c8(ui_obj, 0x4Du);
        u16 w4d = *reinterpret_cast<const u16*>(l4d + 4) & ~0x8000u;
        s32 tx = ui_func_002bef7c() + bx - static_cast<s32>(w4d);
        s32 ty = shop_func_002bef70(self + 0x56Cu) + by;
        camp_func_00231d60(ui_obj, 0x4Du, tx, ty, static_cast<u32>(z_base), 1u);

        u8* g = *reinterpret_cast<u8**>(0x0044EA00u);
        u8* sub = g + 0x130Cu;
        u32 sidx = *reinterpret_cast<const u32*>(sub);
        u32* slot_ptr = reinterpret_cast<u32*>(sub + 8u + sidx * 4u);
        u32 prev = *slot_ptr;
        *slot_ptr = 0u;
        if (sub[0x18u] != 0u || prev != 0u) {
            reinterpret_cast<void (*)()>(*reinterpret_cast<const u32*>(sub + 0x1Cu))();
            sub[0x18u] = 0u;
        }
    }

    s32 has_id1 = func_0022f34c(id1);
    u16 icon_id = (has_id1 == 0) ? id0 : id1;
    const u8* l_icon = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xE6u : 0xD2u);
    s32 ix = *reinterpret_cast<const s16*>(l_icon + 8) + bx;
    s32 iy = *reinterpret_cast<const s16*>(l_icon + 10) + by;
    if (selected != 0u) {
        camp_func_00231d60(ui_obj, 0xE4u, bx, by, static_cast<u32>(z_base), 1u);
    }
    func_00230ec0(ui_obj, static_cast<s16>(icon_id), ix, iy, static_cast<u32>(z_base), 0u);

    u32 mode = (selected != 0u) ? 3u : 2u;
    const char* name_str = shop_func_00230e14(icon_id, 0u);
    u32 name_color = (selected != 0u) ? 0xFFFFFFFFu : 0xFFu;
    const u8* l_name = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xE7u : 0xD3u);
    func_002be744(ui_obj, mode, name_color, name_str,
                  static_cast<f32>(*reinterpret_cast<const s16*>(l_name + 8) + bx),
                  static_cast<f32>(*reinterpret_cast<const s16*>(l_name + 10) + by),
                  alpha, 0.0f, 1.0f);

    if (func_0022f34c(id1) != 0) {
        u32 packed = id1;
        s32 price = shop_func_002466dc(&packed);
        camp_func_00231d60(ui_obj, (selected != 0u) ? 0xE3u : 0xD1u, bx, by, static_cast<u32>(z_base), 1u);

        const u8* l_pr = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xF1u : 0xDDu);
        u32 pr_color = (selected != 0u) ? 0xFFFFFFFFu : 0x5A5A5AFFu;
        char buf[32];
        reinterpret_cast<void (*)(char*, const char*, s32)>(ui_func_002be7fc)(buf, "%8d", price);
        func_00230c80(ui_obj, 0u,
                      *reinterpret_cast<const s16*>(l_pr + 8) + bx,
                      *reinterpret_cast<const s16*>(l_pr + 10) + by,
                      0u, 7u, pr_color, static_cast<u32>(z_base), buf);
    } else {
        const u8* l_ic2 = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xE8u : 0xD4u);
        s32 ix2 = *reinterpret_cast<const s16*>(l_ic2 + 8) + bx;
        s32 iy2 = *reinterpret_cast<const s16*>(l_ic2 + 10) + by;
        if (selected != 0u) {
            camp_func_00231d60(ui_obj, 0xE5u, bx, by, static_cast<u32>(z_base), 1u);
        }
        func_00230ec0(ui_obj, static_cast<s16>(id1), ix2, iy2, static_cast<u32>(z_base), 0u);
        const char* name2 = shop_func_00230e14(id1, 0u);
        u32 n2_color = (selected != 0u) ? 0xFFFFFFFFu : 0xFFu;
        const u8* l_n2 = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xE9u : 0xD5u);
        func_002be744(ui_obj, mode, n2_color, name2,
                      static_cast<f32>(*reinterpret_cast<const s16*>(l_n2 + 8) + bx),
                      static_cast<f32>(*reinterpret_cast<const s16*>(l_n2 + 10) + by),
                      alpha, 0.0f, 1.0f);
    }

    const u8* l_q = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0xF4u : 0xE0u);
    u32 q_color = (selected != 0u) ? 0xFFFFFFFFu : 0x323232FFu;
    char qbuf[32];
    reinterpret_cast<void (*)(char*, const char*, u32)>(ui_func_002be7fc)(qbuf, "%3d", static_cast<u32>(qty));
    func_00230c80(ui_obj, 0u,
                  *reinterpret_cast<const s16*>(l_q + 8) + bx,
                  *reinterpret_cast<const s16*>(l_q + 10) + by,
                  0u, 7u, q_color, static_cast<u32>(z_base), qbuf);

    const u8* l_star = camp_func_002bf6c8(ui_obj, (selected != 0u) ? 0x101u : 0x100u);
    func_00230c80(ui_obj, 0u,
                  *reinterpret_cast<const s16*>(l_star + 8) + bx,
                  *reinterpret_cast<const s16*>(l_star + 10) + by,
                  0u, 7u, q_color, static_cast<u32>(z_base), "*");

    u32 badge_id;
    if (self[0x1Cu] != 0u && func_0022f34c(id1) != 0) {
        badge_id = (selected != 0u) ? 0xE2u : 0xD0u;
    } else {
        badge_id = (selected != 0u) ? 0xE1u : 0xCFu;
    }
    camp_func_00231d60(ui_obj, badge_id, bx, by, static_cast<u32>(z_base), 1u);
}

extern "C" u32 engine_func_002c31bc();
extern "C" u32 func_002bf984(const u8* desc, u32 heap);
extern "C" void engine_func_002c028c(u32 parent, u32 child);

static inline __attribute__((always_inline)) u32 alloc_heap_slot(u32 v0, u32 v1, bool has_cfg, bool active) {
    struct HeapDesc {
        u8 active;
        u8 flag1;
        u16 pad;
        u32 align;
        u32 size;
        u32 flag_c;
    };
    u32 heap = engine_func_002c31bc();
    HeapDesc desc;
    desc.active = active ? 1u : 0u;
    desc.flag1 = 1u;
    desc.pad = 0u;
    desc.align = has_cfg ? v1 : 4u;
    desc.size = has_cfg ? v0 : 8u;
    desc.flag_c = 1u;
    return func_002bf984(reinterpret_cast<const u8*>(&desc), heap);
}

static inline __attribute__((always_inline)) void init_heap_column(const u32* cfg, u32 col) {
    static const u32 kSlotAddrs[6] = {
        0x00464B84u, 0x00464B8Cu, 0x00464B94u, 0x00464B9Cu, 0x00464BA4u, 0x00464BACu,
    };

    bool has0 = (cfg[0] != 0u || cfg[1] != 0u);
    u32 root = alloc_heap_slot(cfg[0], cfg[1], has0, has0);
    *reinterpret_cast<u32*>(kSlotAddrs[0] + col * 4u) = root;

    for (u32 slot = 1u; slot < 6u; ++slot) {
        u32 node;
        if (slot == 2u) {
            node = alloc_heap_slot(0u, 0u, false, false);
        } else {
            u32 idx = (slot < 2u) ? slot : (slot - 1u);
            u32 v0 = cfg[idx * 2u];
            u32 v1 = cfg[idx * 2u + 1u];
            bool has_cfg = (v0 != 0u || v1 != 0u);
            bool active = has_cfg || (col == 1u && slot == 4u);
            node = alloc_heap_slot(v0, v1, has_cfg, active);
        }
        *reinterpret_cast<u32*>(kSlotAddrs[slot] + col * 4u) = node;
        engine_func_002c028c(*reinterpret_cast<u32*>(kSlotAddrs[0] + col * 4u), node);
    }
}

// DECOMP_FUNC(0x00108c00, 1712)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_00108c00.py).
// Initializes two 6-node heap hierarchies at 0x00464B84..0x00464BB0 from
// optional 10-word config arrays a0 and a1 (defaulting to zeroed configs when
// null), creating each node via engine_func_002c31bc / func_002bf984 and
// linking slots 1..5 under each column's root via engine_func_002c028c.
extern "C" void engine_func_00108c00(const u32* a0, const u32* a1) {
    static const u32 kZeroCfg[10] = {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    const u32* c0 = a0 ? a0 : kZeroCfg;
    const u32* c1 = a1 ? a1 : kZeroCfg;
    init_heap_column(c0, 0u);
    init_heap_column(c1, 1u);
}

extern "C" s32 script_vm_func_0027e108();
extern "C" void script_vm_func_00255108(u8* mgr);
extern "C" void script_vm_func_0025508c(u32 ctx);
extern "C" s32 ui_func_00245e78(s32 unit_idx, s32 bit);
extern "C" void script_vm_func_00255318(s32 slot, s32 msg_id, s32 a2, s32 a3);
extern "C" u32 script_vm_func_00245e2c(s32 msg_id);
extern "C" void script_vm_func_002553c0(s32 slot, s32 msg_id, u32 val);
extern "C" s32 script_vm_func_00245de4();
extern "C" s32 script_vm_func_003c881c();
extern "C" void func_003af2e4(u32 ctx, u32 val);
extern "C" s32 engine_func_002c583c(s32 a0);
extern "C" u32 camp_func_00245be8(u32 a0, u32 prev);
extern "C" void engine_func_003ae5ec(u32 ctx);
extern "C" void func_00337e54(u8* mgr, u32 side);
extern "C" void func_0033b334(u8* mgr, u32 side);
extern "C" void battle_func_003dde70(u32 a0, u32 a1);

static inline __attribute__((always_inline)) void set_global_phase(u32 phase) {
    u8* g = *reinterpret_cast<u8**>(0x00435D90u);
    if (g != nullptr) {
        *reinterpret_cast<u32*>(g + 0x68u) = phase;
    }
}

static inline __attribute__((always_inline)) bool check_phase_flag_clear() {
    if (script_vm_func_00245de4() == 0) {
        return false;
    }
    const u32* p = reinterpret_cast<const u32*>(
        script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu)));
    return (p == nullptr || (*p & 0x1080u) == 0u);
}

static inline __attribute__((always_inline)) void inc_sat_u8(u8* p) {
    u8 v = static_cast<u8>(*p + 1u);
    *p = (v >= 0xFFu) ? 0xFFu : v;
}

// DECOMP_FUNC(0x00308d20, 1736)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_00308d20.py).
// Advances the battle turn/phase state machine on mgr: handles pending phase
// overrides, clears active unit status buffs/messages across side-matched units,
// runs optional pre-turn transition checks, and flips side bit 2 while updating
// turn counters at mgr+0x44B4/0x44B5 and global phase at *0x00435D90+0x68.
extern "C" void script_vm_func_00308d20(u8* mgr) {
    if (script_vm_func_0027e108() != 0) {
        set_global_phase(0x0Cu);
        return;
    }

    *reinterpret_cast<u32*>(mgr + 0x2314u) = 0u;
    if (*reinterpret_cast<const s32*>(mgr + 0x16Cu) > 0) {
        set_global_phase(8u);
        return;
    }

    u32* mgr_flags = reinterpret_cast<u32*>(mgr + 0x44A0u);
    if (*reinterpret_cast<const int16_t*>(mgr + 0x496Cu) > 0 ||
        *reinterpret_cast<const int16_t*>(mgr + 0x496Eu) > 0) {
        if ((*reinterpret_cast<const u32*>(mgr + 0x44A8u) & 0x10u) == 0u) {
            if ((*mgr_flags & 0x01000080u) == 0u) {
                script_vm_func_00255108(mgr);
            }
        }
        script_vm_func_0025508c(*reinterpret_cast<const u32*>(0x00439CA8u));
        *mgr_flags &= ~0x01000080u;
        set_global_phase(0x0Cu);
        return;
    }

    u8* units = *reinterpret_cast<u8**>(mgr + 0x1FC0u);
    u8* item_table = *reinterpret_cast<u8**>(mgr + 0x1E98u);
    bool side_flag = (*mgr_flags & 4u) != 0u;

    static const u16 kC6Bits[4] = {0x80u, 0x40u, 0x100u, 8u};
    static const s32 kE78Arg[4] = {7, 6, 8, 3};

    for (s32 i = 0; i < 0x6D; ++i) {
        u8* unit = units + static_cast<u32>(i) * 0x288u;
        u32 uflags = *reinterpret_cast<const u32*>(unit);
        if ((uflags & 1u) == 0u || (uflags & 0x40u) != 0u) {
            continue;
        }
        if (side_flag != ((uflags & 0x10u) != 0u)) {
            continue;
        }
        u16 c6 = *reinterpret_cast<const u16*>(unit + 0x1C6u);
        u32 mask = 0u;
        for (s32 b = 0; b < 4; ++b) {
            if ((c6 & kC6Bits[b]) != 0u && ui_func_00245e78(i, kE78Arg[b]) != 0) {
                mask |= kC6Bits[b];
            }
        }
        if (mask != 0u) {
            int16_t slot = *reinterpret_cast<const int16_t*>(unit + 8);
            if (slot >= 0) {
                battle_func_00246ea4(0u, 0u, item_table + static_cast<u32>(slot) * 276u, mask);
            }
        }
    }

    for (s32 i = 0; i < 0x6D; ++i) {
        u8* unit = units + static_cast<u32>(i) * 0x288u;
        u32 uflags = *reinterpret_cast<const u32*>(unit);
        if ((uflags & 1u) == 0u || (uflags & 0x40u) != 0u) {
            continue;
        }
        if (side_flag != ((uflags & 0x10u) != 0u)) {
            continue;
        }
        int16_t slot = *reinterpret_cast<const int16_t*>(unit + 8);
        u16 c6 = *reinterpret_cast<const u16*>(unit + 0x1C6u);
        for (s32 b = 0; b < 4; ++b) {
            s32 msg_id = 0x16 + b;
            if ((c6 & kC6Bits[b]) != 0u) {
                script_vm_func_00255318(slot, msg_id, 1, 0);
            } else {
                u32 v = script_vm_func_00245e2c(msg_id);
                script_vm_func_002553c0(slot, msg_id, v);
            }
        }
    }

    if (mgr[0x49C4u] != 0u && (*reinterpret_cast<const u32*>(mgr + 0x44A8u) & 0x08000000u) == 0u) {
        s32 k = 0;
        for (; k < 0x6D; ++k) {
            u8* unit = units + static_cast<u32>(k) * 0x288u;
            if ((*reinterpret_cast<const u32*>(unit) & 0x21u) == 0x21u) {
                break;
            }
        }
        if (k == 0x6D) {
            mgr[0x49C4u] = 0u;
        } else if ((*mgr_flags & 0x3004u) == 0u && *reinterpret_cast<const u32*>(mgr + 0x2260u) != 4u) {
            if (script_vm_func_00245de4() != 0 || script_vm_func_003c881c() != 0) {
                const u32* p = reinterpret_cast<const u32*>(
                    script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427Cu)));
                bool has_bit = (p != nullptr && ((*p & 0x1080u) != 0u));
                func_003af2e4(*reinterpret_cast<const u32*>(0x00439CA8u), has_bit ? 0u : 1u);
            }
            if (check_phase_flag_clear() && engine_func_002c583c(1) == 0 && check_phase_flag_clear()) {
                for (s32 j = 0; j < 0x6D; ++j) {
                    u8* unit = units + static_cast<u32>(j) * 0x288u;
                    if ((*reinterpret_cast<const u32*>(unit) & 0x21u) == 0x21u) {
                        *reinterpret_cast<u32*>(mgr + 0x49E0u) =
                            camp_func_00245be8(1u, *reinterpret_cast<const u32*>(mgr + 0x49E0u));
                        break;
                    }
                }
            }
            *mgr_flags |= 0x1000u;
            set_global_phase(0x0Eu);
            return;
        }
    }

    *mgr_flags &= ~0x01002080u;
    engine_func_003ae5ec(*reinterpret_cast<const u32*>(0x00439CA8u));
    if ((*mgr_flags & 4u) != 0u) {
        *mgr_flags &= ~0x1004u;
        inc_sat_u8(mgr + 0x44B4u);
        inc_sat_u8(mgr + 0x44B5u);
        set_global_phase(0x11u);
        func_00337e54(mgr, 0u);
        func_0033b334(mgr, 1u);
    } else {
        battle_func_003dde70(0u, 0u);
        *mgr_flags = (*mgr_flags & ~0x1000u) | 4u;
        inc_sat_u8(mgr + 0x44B5u);
        set_global_phase(0x11u);
        func_00337e54(mgr, 1u);
        func_0033b334(mgr, 0u);
    }
}

extern "C" void* AsdListBox_func_00263408(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
extern "C" void ui_func_00227394(void* box, const void* a1, const void* a2);
extern "C" void ui_func_0022737c(void* box, u32 a1, u32 a2);
extern "C" void battle_func_00262b40(void* box, const char* title);
extern "C" void AsdListBox_func_002272d0(void* box, const char* item);
extern "C" void battle_func_0025c524(void* box, u32 a1);
extern "C" const void* engine_func_00240578(u8* mgr);
extern "C" s32 script_vm_func_0025b978();
extern "C" void script_vm_func_0025b968(s32 val);
extern "C" u8* script_vm_func_002c5e2c(void* buf);
extern "C" void ui_func_003d9854(u8* self, u8* mgr, u8* res);
extern "C" void ui_func_003d8c44(u8* self, u8* mgr);
extern "C" void ui_func_003d8d60(u8* self, u8* mgr, u32 a2);
extern "C" void ui_func_003d8b08(u8* self, u8* mgr);
extern "C" void ui_func_003d8eb4(u8* self, u8* mgr, u32 a2, u16 sel);
extern "C" u8* ui_func_0033a820(u8* mgr, s32 slot);

static inline __attribute__((always_inline)) void close_dbg_box(u8* self) {
    battle_func_002c45b8(*reinterpret_cast<u32**>(self + 0x0Cu), 0u);
    *reinterpret_cast<u32*>(self + 0x0Cu) = 0u;
}

static inline __attribute__((always_inline)) void open_dbg_menu(
    u8* self, u8* mgr, u32 title_addr, const u32* items, u32 count) {
    void* box = AsdListBox_func_00263408(*reinterpret_cast<const u32*>(mgr + 0x58u), 0xEBu, 0x10u, 0x20u, 4u);
    *reinterpret_cast<void**>(self + 0x0Cu) = box;
    ui_func_00227394(box, reinterpret_cast<const void*>(0x00192990u), reinterpret_cast<const void*>(0x00193B28u));
    ui_func_0022737c(box, 0x0Cu, 0x10u);
    battle_func_00262b40(box, reinterpret_cast<const char*>(title_addr));
    for (u32 i = 0u; i < count; ++i) {
        AsdListBox_func_002272d0(box, reinterpret_cast<const char*>(items[i]));
    }
    battle_func_0025c524(box, 1u);
}

// DECOMP_FUNC(0x003d918c, 1736)
// Semantic C++ reconstruction (differential-tested in tools/test_leaf_003d918c.py).
// Drives the 10-state battle debug menu machine on self: opens/navigates
// AsdListBox submenus (states 0..4), triggers state snapshot/restore (state 6),
// edits unit/camera/global debug values (states 7..8), and returns -1 on cancel/exit.
extern "C" s32 ui_func_003d918c(u8* self, u8* mgr) {
    static const u32 kMenu0Items[3] = {0x004006A4u, 0x0040069Cu, 0x00400694u};
    static const u32 kMenu1Items[2] = {0x00400608u, 0x004005FCu};
    static const u32 kMenu2Items[3] = {0x004005ECu, 0x004005E4u, 0x004005D4u};

    u32 state = *reinterpret_cast<const u32*>(self);
    switch (state) {
        case 0u: {
            if (mgr != nullptr) {
                u8* units = *reinterpret_cast<u8**>(mgr + 0x1E98u);
                if (units != nullptr) {
                    for (s32 i = 4; i < 0x36; ++i) {
                        u32* p50 = reinterpret_cast<u32*>(units + static_cast<u32>(i) * 276u + 0x50u);
                        if ((*p50 & 1u) != 0u && (*p50 & 0x80u) != 0u) {
                            *p50 &= ~8u;
                        }
                    }
                    for (s32 i = 0; i < 0x6D; ++i) {
                        u8* e = units + static_cast<u32>(i) * 276u;
                        *reinterpret_cast<u32*>(e + 0x64u) = *reinterpret_cast<const u32*>(e + 0x68u);
                    }
                }
            }
            open_dbg_menu(self, mgr, 0x004006ACu, kMenu0Items, 3u);
            *reinterpret_cast<u32*>(self) = 1u;
            return 0;
        }
        case 1u: {
            if (ui_func_002bffbc(0u) != 0) {
                u32 sel = battle_func_002564cc(*reinterpret_cast<void**>(self + 0x0Cu));
                close_dbg_box(self);
                if (sel == 0u) {
                    open_dbg_menu(self, mgr, 0x00400614u, kMenu1Items, 2u);
                    *reinterpret_cast<u32*>(self) = 2u;
                    return 0;
                }
                if (sel == 1u) {
                    *reinterpret_cast<u32*>(self) = 5u;
                    return 0;
                }
                if (sel == 2u) {
                    *reinterpret_cast<u32*>(self) = 6u;
                    return 0;
                }
                return -1;
            }
            if (ui_func_002bffbc(1u) != 0) {
                close_dbg_box(self);
                return -1;
            }
            return 0;
        }
        case 2u: {
            if (ui_func_002bffbc(0u) != 0) {
                u32 sel = battle_func_002564cc(*reinterpret_cast<void**>(self + 0x0Cu));
                close_dbg_box(self);
                if (sel == 0u) {
                    ui_func_003d8c44(self, mgr);
                    *reinterpret_cast<u32*>(self) = 3u;
                    return 0;
                }
                if (sel == 1u) {
                    open_dbg_menu(self, mgr, 0x004005F4u, kMenu2Items, 3u);
                    *reinterpret_cast<u32*>(self) = 4u;
                    return 0;
                }
                *reinterpret_cast<u32*>(self) = 0u;
                return 0;
            }
            if (ui_func_002bffbc(1u) != 0) {
                close_dbg_box(self);
                *reinterpret_cast<u32*>(self) = 0u;
            }
            return 0;
        }
        case 3u: {
            if (ui_func_002bffbc(0u) != 0) {
                ui_func_003d8d60(self, mgr, *reinterpret_cast<const u32*>(mgr + 0x58u));
                *reinterpret_cast<u32*>(self) = 7u;
                return 0;
            }
            if (ui_func_002bffbc(1u) != 0) {
                *reinterpret_cast<u32*>(self) = 0u;
                return 0;
            }
            ui_func_003d8b08(self, mgr);
            return 0;
        }
        case 4u: {
            if (ui_func_002bffbc(0u) != 0) {
                u32 sel = battle_func_002564cc(*reinterpret_cast<void**>(self + 0x0Cu));
                close_dbg_box(self);
                if (sel <= 2u) {
                    ui_func_003d8eb4(self, mgr, *reinterpret_cast<const u32*>(mgr + 0x58u), static_cast<u16>(sel));
                    *reinterpret_cast<u32*>(self) = 8u;
                    return 0;
                }
                open_dbg_menu(self, mgr, 0x00400614u, kMenu1Items, 2u);
                *reinterpret_cast<u32*>(self) = 2u;
                return 0;
            }
            if (ui_func_002bffbc(1u) != 0) {
                close_dbg_box(self);
                open_dbg_menu(self, mgr, 0x00400614u, kMenu1Items, 2u);
                *reinterpret_cast<u32*>(self) = 2u;
            }
            return 0;
        }
        case 5u:
            *reinterpret_cast<u32*>(self) = 0u;
            return 0;
        case 6u: {
            u8 buf[0x80];
            engine_func_002c4b30(buf, 0x80u);
            engine_func_002bf86c(buf, engine_func_00240578(mgr));
            s32 prev = script_vm_func_0025b978();
            script_vm_func_0025b968(1);
            u8* res = script_vm_func_002c5e2c(buf);
            script_vm_func_0025b968(prev);
            if (res[0x0Au] == 1u) {
                ui_func_003d9854(self, mgr, res);
            }
            *reinterpret_cast<u32*>(self) = 0u;
            return 0;
        }
        case 7u: {
            if (ui_func_002bffbc(1u) != 0) {
                close_dbg_box(self);
                *reinterpret_cast<u32*>(self) = 3u;
                return 0;
            }
            s32 slot = *reinterpret_cast<const int16_t*>(self + 0x10u);
            u8* table = *reinterpret_cast<u8**>(mgr + 0x1E98u);
            u8* entry = table + slot * 276;
            reinterpret_cast<void (*)(u8*)>(ui_func_0027dca0)(mgr);
            u8* dst = ui_func_0033a820(mgr, slot);
            void* box = *reinterpret_cast<void**>(self + 0x0Cu);
            u32 v1 = *battle_func_0022a4d8(box, 1u);
            u32 v2 = *battle_func_0022a4d8(box, 2u);
            u32 v3 = *battle_func_0022a4d8(box, 3u);
            *reinterpret_cast<u32*>(entry + 0x0Cu) = v1;
            *reinterpret_cast<u32*>(entry + 0x10u) = v2;
            *reinterpret_cast<u32*>(entry + 0x14u) = v3;
            *reinterpret_cast<u32*>(dst + 0x0Cu) = v1;
            *reinterpret_cast<u32*>(dst + 0x10u) = v2;
            *reinterpret_cast<u32*>(dst + 0x14u) = v3;
            return 0;
        }
        case 8u: {
            if (ui_func_002bffbc(1u) != 0) {
                close_dbg_box(self);
                open_dbg_menu(self, mgr, 0x004005F4u, kMenu2Items, 3u);
                *reinterpret_cast<u32*>(self) = 4u;
                return 0;
            }
            u16 sub_st = *reinterpret_cast<const u16*>(self + 0x14u);
            void* box = *reinterpret_cast<void**>(self + 0x0Cu);
            u8* g = *reinterpret_cast<u8**>(0x004342C8u);
            if (sub_st == 0u || sub_st == 1u) {
                u32* g_arr = reinterpret_cast<u32*>(g + ((sub_st == 0u) ? 0x0Cu : 0x18u));
                u32* m_arr = reinterpret_cast<u32*>(mgr + ((sub_st == 0u) ? 0x1EA4u : 0x1EB0u));
                g_arr[0] = *battle_func_0022a4d8(box, 0u);
                g_arr[1] = *battle_func_0022a4d8(box, 1u);
                g_arr[2] = *battle_func_0022a4d8(box, 2u);
                m_arr[0] = g_arr[0];
                m_arr[1] = g_arr[1];
                m_arr[2] = g_arr[2];
                u32* g0 = reinterpret_cast<u32*>(g);
                g0[0] = g_arr[0];
                g0[1] = g_arr[1];
                g0[2] = g_arr[2];
            } else if (sub_st == 2u) {
                *reinterpret_cast<u32*>(g + 0x24u) = *battle_func_0022a5f8(box, 0u);
            }
            return 0;
        }
        case 9u:
            return -1;
        default:
            return 0;
    }
}

extern "C" s32 engine_func_002355ac(u8 mode);
extern "C" void engine_func_00381cd0(u8* ctx);
extern "C" void engine_func_00381b68(u8* ctx, u8* sub, s32 sel, u32 arg3);
extern "C" s32 engine_func_00381bc8(u8* ctx);
extern "C" void engine_func_003816a0(u8* ctx, s32 sb, u8* sub, u32 arg3, u32 r8, u32 sl);
extern "C" u8* camp_func_003ea4f8(u8* sub, u8 mode, u32 a2);
extern "C" u8* camp_func_00235758(u8* sub, u8 mode, u32 a2);
extern "C" s32 script_vm_func_002bd1b0(const void* src, void* dst);
extern "C" void AsdText_func_00296de0(u32 text_obj, u32 align, u32 color, u32 a3, u32 a4, const void* str);
extern "C" const char* camp_func_002bd13c();
extern "C" const char* script_vm_func_002bd3ec();

static inline __attribute__((always_inline)) u32 scan_tab_flags(u8 mode) {
    static const u16 kTab[2][4][2] = {
        {{37u, 1u}, {153u, 2u}, {1608u, 3u}, {442u, 4u}},
        {{108u, 1u}, {153u, 2u}, {1608u, 3u}, {442u, 4u}},
    };
    if (mode > 1u) {
        return 0u;
    }
    u32 out = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        if (script_vm_func_002c0ba8(kTab[mode][i][0]) != 0) {
            out = kTab[mode][i][1];
        }
    }
    return out;
}

// DECOMP_FUNC(0x00382a88, 1748)
// Semantic C++ reconstruction of engine_func_00382a88 (0x00382a88..0x00382ee8,
// differential-tested in tools/test_leaf_00382a88.py); trailing unsplit
// 0x00382ee8..0x0038315c is preserved naked below.
extern "C" void engine_func_00382a88(u8* self) {
    u8 mode = self[0x18u];
    if (engine_func_002355ac(mode) != 0) {
        s32 sel = -1;
        engine_func_00287790(reinterpret_cast<u32>(&sel));
        if (*reinterpret_cast<const s32*>(self + 0x1Cu) != sel) {
            *reinterpret_cast<s32*>(self + 0x1Cu) = sel;
            engine_func_00381cd0(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])));
        }
        if (engine_func_00287958(engine_func_0028796c(self[0x18u]), 4u) == 0) {
            u32 arg3 = scan_tab_flags(self[0x18u]);
            engine_func_00381b68(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])),
                                 self + 0x20u,
                                 *reinterpret_cast<const s32*>(self + 0x1Cu),
                                 arg3);
            if (*reinterpret_cast<const s32*>(self + 0x1Cu) == 0) {
                script_vm_func_002899c4(0x424u, 1u, 1u);
            }
        }
    } else {
        s32 sb = engine_func_00381bc8(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])));
        if (sb != 5) {
            u32 r8 = 0u;
            u32 sl = 0x14u;
            u8 m = self[0x18u];
            if (m == 0u) {
                r8 = 0x14u;
                if (script_vm_func_002c0ba8(0x25u) != 0) {
                    r8 = 5u;
                    if (script_vm_func_002c0ba8(0x55u) != 0) {
                        r8 = 0u;
                    }
                }
            } else if (m == 1u) {
                r8 = 0x14u;
                if (script_vm_func_002c0ba8(0x6Cu) != 0) {
                    r8 = 5u;
                    if (script_vm_func_002c0ba8(0x7Cu) != 0) {
                        r8 = 0u;
                    }
                }
            }
            *reinterpret_cast<u16*>(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])) + 0x0Cu) = 0u;
            if (self[0x18u] == 0u && script_vm_func_002c0ba8(0x55u) == 0) {
                *reinterpret_cast<u16*>(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])) + 0x0Cu) = 8u;
            }
            u32 arg3 = scan_tab_flags(self[0x18u]);
            engine_func_003816a0(reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u])),
                                 sb, self + 0x20u, arg3, r8, sl);
        }
    }

    u8* ctx = reinterpret_cast<u8*>(engine_func_0028796c(self[0x18u]));
    u8* arr6 = camp_func_003ea4f8(self + 0x20u, self[0x18u], 0u);
    u8* arr8 = camp_func_00235758(self + 0x20u, self[0x18u], 0u);
    u8* title = arr6 + static_cast<u32>(ctx[0x0Au]) * 32u;
    if (engine_func_002355ac(self[0x18u]) != 0 && *reinterpret_cast<const s32*>(self + 0x1Cu) == 0) {
        title += 0x20u;
    }
    s32 title_len = script_vm_func_002bd1b0(title, nullptr);
    AsdText_func_00296de0(*reinterpret_cast<const u32*>(self + 0x28Cu), 3u, 0xFFFFFFFFu, 0u, 0u,
                          reinterpret_cast<const void*>(static_cast<uintptr_t>(title_len)));

    const s32* row = reinterpret_cast<const s32*>(ctx + static_cast<u32>(ctx[0x0Au]) * 80u + 0x10u);
    static const u32 kTextOffs[3] = {0x290u, 0x294u, 0x298u};
    static const u32 kAligns[3] = {4u, 3u, 2u};
    for (s32 idx = 0; idx < 3; ++idx) {
        char tmp[32];
        u16 wbuf[32];
        tmp[0] = '\0';
        s32 val = row[idx];
        if (val == -2) {
            engine_func_002b67e0(tmp, "\x81\x7C\x81\x7C\x81\x7C");
        } else if (val == -1) {
            engine_func_002b67e0(tmp, script_vm_func_002bd3ec());
        } else {
            const u8* item = arr8 + static_cast<u32>(val) * 32u;
            if (*reinterpret_cast<const u16*>(item + 0x16u) != 0u) {
                engine_func_002b67e0(tmp, camp_func_002bd13c());
            } else {
                engine_func_002b67e0(tmp, reinterpret_cast<const char*>(item));
            }
        }
        script_vm_func_002bd1b0(tmp, wbuf);
        AsdText_func_00296de0(*reinterpret_cast<const u32*>(self + kTextOffs[idx]),
                              kAligns[idx], 0xFFFFFFFFu, 0u, 0u, wbuf);
    }
}

extern "C" u32 __h18_lift_00382ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00382ee8");
extern "C" u32 __h18_lift_00382ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00241ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00383134; }
    r0 = __h18_call_002cf6a4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xd4cu), r0);
    r0 = __h18_call_0030ab70(r0, r1, r2, r3);
    r5 = (r4) + (0xd00u);
    _cfg_wr16((r5 + 0x4eu), r0);
    r0 = __h18_call_002efee8(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x50u), r0);
    r0 = __h18_call_00215bc0(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00223be8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xd4au), r0);
    r0 = __h18_call_002cf68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038301c; }
    r0 = _cfg_rd16((r5 + 0x50u));
    (void)_cfg_sub_f(r0, 0xcau, N, Z, C, V);
    if (Z) { goto L_00382f4c; }
    (void)_cfg_sub_f(r0, 0xc3u, N, Z, C, V);
    if (Z) { goto L_00382f9c; }
    goto L_0038301c;
L_00382f4c:;
    r0 = 0x246u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x274u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x26bu;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x248u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x247u;
    r2 = 0x1u;
    r1 = 0x0u;
    goto L_00383018;
L_00382f9c:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x24cu;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x24eu;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r2) + (0x24cu);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x24fu;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x250u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x252u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r2) + (0x250u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x253u;
    r2 = 0x1u;
    r1 = 0x0u;
L_00383018:;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0038301c:;
    r0 = _cfg_rd8((r5 + 0x4cu));
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038306c; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r7 = r0;
    _cfg_wr16((r0 + 0x22u), r8);
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0038306c; }
    r0 = _cfg_rd16((r5 + 0x4eu));
    _cfg_wr16((r7 + 0x1eu), r0);
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
L_0038306c:;
    /* nop/hint */
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003830a4; }
    r2 = 0x49fa1cu;
    r1 = 0x1u;
    r4 = (r4) + (0x4u);
    r0 = 0xfu;
    _cfg_wr16((r2 + 0x78u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00235744(r0, r1, r2, r3);
L_003830a4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003830e0; }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xd48u), r6);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00289f00(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0xcu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00235744(r0, r1, r2, r3);
L_003830e0:;
    r0 = _cfg_rd8((r5 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00383120; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = 0x64u;
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xd55u), r8);
L_00383120:;
    /* nop/hint */
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0x5u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
L_00383134:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025a434, 1756)
extern "C" void script_vm_func_0025a434(u8* a0, f32 s0, f32 s1, f32 s2, f32 s3) {
    const u32 mode = *reinterpret_cast<const u32*>(a0 + 0x10u);
    if (mode > 2u) {
        return;
    }

    const u8* cam = *reinterpret_cast<const u8* const*>(0x004474F4);
    const f32 kScale = 0.7111111283302307f;
    f32 ang_y = 0.0f;
    if (mode == 0u) {
        f32 dy = *reinterpret_cast<const f32*>(cam + 0x4Cu) - *reinterpret_cast<const f32*>(a0 + 0x68u);
        f32 dx = *reinterpret_cast<const f32*>(cam + 0x54u) - *reinterpret_cast<const f32*>(a0 + 0x70u);
        ang_y = ui_func_002820a4(dy, dx) * 57.3248405456543f * kScale;
    } else if (mode == 1u) {
        ang_y = *reinterpret_cast<const f32*>(a0 + 0x74u) * kScale;
    } else {
        ang_y = (*reinterpret_cast<const f32*>(cam + 0x18u) + 180.0f) * kScale;
    }

    auto lookup_sc = [](f32 ang, f32& out_sin, f32& out_cos) {
        bool neg = ang < 0.0f;
        f32 a = neg ? -ang : ang;
        while (a >= 65536.0f) {
            a -= 65536.0f;
        }
        u32 idx = static_cast<u16>(static_cast<u32>(a));
        f32 frac = a - static_cast<f32>(idx);
        const f32* entry = reinterpret_cast<const f32*>(0x00407FC0) + ((idx & 0xFFu) * 4u);
        f32 s = entry[0] + frac * entry[2];
        f32 c = entry[1] + frac * entry[3];
        out_sin = neg ? -s : s;
        out_cos = c;
    };

    f32 sx, cx, sy, cy, sz, cz;
    lookup_sc(0.0f, sx, cx);
    lookup_sc(ang_y, sy, cy);
    lookup_sc(0.0f, sz, cz);

    f32 mat[3][4];
    mat[0][0] = cy * cz;
    mat[0][1] = sx * cz * sy - cx * sz;
    mat[0][2] = sx * sz + cx * cz * sy;
    mat[0][3] = 0.0f;

    mat[1][0] = sz * cy;
    mat[1][1] = cx * cz + sx * sz * sy;
    mat[1][2] = cx * sz * sy - sx * cz;
    mat[1][3] = 0.0f;

    mat[2][0] = -sy;
    mat[2][1] = sx * cy;
    mat[2][2] = cx * cy;
    mat[2][3] = 0.0f;

    f32 y_top = s3 + s1 * 0.5f;
    f32 y_bot = s3 - s1 * 0.5f;
    f32 x0 = s2;
    f32 x1 = s2 + s0;

    f32 in_corners[4][3] = {
        {x0, y_top, 0.0f},
        {x0, y_bot, 0.0f},
        {x1, y_top, 0.0f},
        {x1, y_bot, 0.0f},
    };

    const f32 ox = *reinterpret_cast<const f32*>(a0 + 0x68u);
    const f32 oy = *reinterpret_cast<const f32*>(a0 + 0x6Cu);
    const f32 oz = *reinterpret_cast<const f32*>(a0 + 0x70u);

    f32* out_base = reinterpret_cast<f32*>(a0 + 0xC0u);
    for (u32 i = 0; i < 4u; ++i) {
        f32 tmp[3];
        battle_func_002ad6d8(tmp, &mat[0][0], in_corners[i]);
        out_base[i * 3u + 0u] = tmp[0] + ox;
        out_base[i * 3u + 1u] = tmp[1] + oy;
        out_base[i * 3u + 2u] = tmp[2] + oz;
    }
}

extern "C" void engine_func_002bb09c(void* dst);
extern "C" s32 engine_func_002ad46c(u8* ctx);
extern "C" s32 nn_sdk_func_0027ed6c();
extern "C" void func_002b4d6c(void* ptr, u32 dtor);
extern "C" void engine_func_00387d64(void* out20, u8* mgr);
extern "C" void engine_func_0038914c(void* out20, u8* mgr);
extern "C" void engine_func_002b4a50(u8* mgr);
extern "C" u32 nn_sdk_func_002bce50(u8* thread_obj, const void* attr, u32 entry, const void* arg, u32 stack_top, u32 prio, s32 a6, u32 a7);
extern "C" void engine_func_002c5468(u32 err, u32 neg);
extern "C" s32 engine_func_00234a3c(u8* thread_obj);
extern "C" s32 engine_func_002a308c(u8* item_sub);
extern "C" void engine_func_0038ba08(u8* item);
extern "C" s32 func_00234a1c(u8* item);
extern "C" void engine_func_0038b978(u8* item);
extern "C" void script_vm_func_0038ba94(u8* item);
extern "C" s32 script_vm_func_0038bc58(u8* item);
extern "C" void Engine_TextureStreamer(u8* mgr);
extern "C" s32 engine_func_0015dc64(u8* g, const void* res20, u64 code);
extern "C" void engine_func_002baca8(u8* g, const void* res20, u32 msg_id, u32 a3);
extern "C" void engine_func_0038b708(u8* g, const void* res20, u32 arg2);

namespace {
inline void copy20_words(void* dst, const void* src) {
    const u32* s = reinterpret_cast<const u32*>(src);
    u32* d = reinterpret_cast<u32*>(dst);
    for (int i = 0; i < 5; ++i) {
        d[i] = s[i];
    }
}

inline u64 read_u64_4b(const void* p) {
    const u32* w = reinterpret_cast<const u32*>(p);
    return static_cast<u64>(w[0]) | (static_cast<u64>(w[1]) << 32);
}

inline void write_u64_4b(void* p, u64 v) {
    u32* w = reinterpret_cast<u32*>(p);
    w[0] = static_cast<u32>(v);
    w[1] = static_cast<u32>(v >> 32);
}

inline void free_streamer_items_003889dc(u8* mgr) {
    void* items = *reinterpret_cast<void**>(mgr + 0x318);
    if (items != nullptr) {
        func_002b4d6c(items, 0x0013188Cu);
        *reinterpret_cast<void**>(mgr + 0x318) = nullptr;
    }
}
} // namespace

// DECOMP_FUNC(0x003889dc, 1768)
extern "C" void engine_func_003889dc(u8* out_res, u8* mgr) {
    out_res[0] = 1u;
    engine_func_002bb09c(out_res + 4);
    *reinterpret_cast<u32*>(out_res + 12) = 0u;
    *reinterpret_cast<u32*>(out_res + 16) = 0u;

    u64 nn_tmp = 0;
    engine_func_002bad80(&nn_tmp, 0u);
    write_u64_4b(out_res + 4, nn_tmp);

    u8* g = *reinterpret_cast<u8* const*>(0x00432FC8u);
    bool do_finalize = false;

    if (engine_func_002ad46c(g + 0x98) != 0) {
        *reinterpret_cast<u32*>(g + 0x754) &= ~0x10000u;
        *reinterpret_cast<u32*>(mgr + 0x344) = 6u;
        out_res[0] = 0xC8u;
        do_finalize = true;
    } else {
        u32 state = *reinterpret_cast<u32*>(mgr + 0x344);
        switch (state) {
        case 0u: {
            if (nn_sdk_func_0027ed6c() == 0) {
                engine_func_002c583c(0);
                out_res[0] = 0u;
                return;
            }
            free_streamer_items_003889dc(mgr);

            u32 buf0[5];
            engine_func_00387d64(buf0, mgr);
            if (engine_func_002a17c0(buf0) != 0) {
                u64 code64 = read_u64_4b(reinterpret_cast<const u8*>(buf0) + 4);
                bool cancel1 = (static_cast<u32>(engine_func_002a1578(&code64)) == 0xC8813894u);
                bool cancel2 = (static_cast<u32>(engine_func_002a1578(&code64)) == 0xC8813887u);
                if (cancel2 || cancel1) {
                    out_res[0] = 0u;
                    return;
                }
                copy20_words(out_res, buf0);
                do_finalize = true;
            } else {
                u32 buf1[5];
                engine_func_0038914c(buf1, mgr);
                copy20_words(buf0, buf1);
                if (engine_func_002a17c0(buf0) == 0) {
                    *reinterpret_cast<u32*>(mgr + 0x344) = 1u;
                    return;
                }
                copy20_words(out_res, buf0);
                do_finalize = true;
            }
            break;
        }
        case 1u: {
            s32 limit = *reinterpret_cast<s32*>(mgr + 0x448);
            s32 cur = *reinterpret_cast<s32*>(mgr + 0x44C);
            if (limit > cur) {
                *reinterpret_cast<s32*>(mgr + 0x44C) = cur + 1;
                return;
            }
            const u32 attr[4] = { 4u, 0x003F7120u, 0x003F722Cu, 0x003F71D0u };
            const u8* arg = mgr;
            const u32* stack_info = *reinterpret_cast<const u32* const*>(g + 0x94);
            u32 stack_top = stack_info[2] + stack_info[3];
            u32 rc = nn_sdk_func_002bce50(
                g + 0x88, attr, 0x0038A258u, &arg, stack_top, 0x11u, -2, 0u);
            if ((rc & 0x07E00000u) != 0x00600000u && static_cast<s32>(rc) < 0) {
                engine_func_002c5468(rc, rc >> 31);
            }
            *reinterpret_cast<u32*>(mgr + 0x344) = 2u;
            return;
        }
        case 2u: {
            if (engine_func_00234a3c(g + 0x88) == 0) {
                return;
            }
            if (engine_func_002a17c0(reinterpret_cast<const u32*>(mgr + 0x31C)) != 0) {
                copy20_words(out_res, mgr + 0x31C);
                do_finalize = true;
                break;
            }
            s32 n = *reinterpret_cast<s32*>(mgr + 0x310);
            for (s32 i = 0; i < n; ++i) {
                u8* item = *reinterpret_cast<u8**>(mgr + 0x318) + i * 80;
                if (engine_func_002a308c(item + 8) != 0) {
                    engine_func_0038ba08(item);
                }
            }
            *reinterpret_cast<u32*>(mgr + 0x344) = 3u;
            return;
        }
        case 3u: {
            s32 n = *reinterpret_cast<s32*>(mgr + 0x310);
            for (s32 i = 0; i < n; ++i) {
                u8* item = *reinterpret_cast<u8**>(mgr + 0x318) + i * 80;
                if (engine_func_002a308c(item + 8) != 0 && func_00234a1c(item) == 0) {
                    return;
                }
            }
            for (s32 i = 0; i < n; ++i) {
                u8* item = *reinterpret_cast<u8**>(mgr + 0x318) + i * 80;
                if (engine_func_002a308c(item + 8) != 0 && func_00234a1c(item) != 0) {
                    engine_func_0038b978(item);
                }
            }
            *reinterpret_cast<u32*>(mgr + 0x354) = 0u;
            *reinterpret_cast<u32*>(mgr + 0x344) = 4u;
            *reinterpret_cast<u32*>(mgr + 0x358) = 0u;
            return;
        }
        case 4u: {
            s32 n = *reinterpret_cast<s32*>(mgr + 0x310);
            if (n != 0) {
                u32 sub = *reinterpret_cast<u32*>(mgr + 0x358);
                if (sub == 0u) {
                    s32 idx = *reinterpret_cast<s32*>(mgr + 0x354);
                    while (idx < n) {
                        u8* item = *reinterpret_cast<u8**>(mgr + 0x318) + idx * 80;
                        if (engine_func_002a308c(item + 8) != 0 && func_00234a1c(item) != 0) {
                            script_vm_func_0038ba94(item);
                            *reinterpret_cast<u32*>(mgr + 0x358) = 1u;
                            break;
                        }
                        idx += 1;
                        *reinterpret_cast<s32*>(mgr + 0x354) = idx;
                    }
                } else if (sub == 1u) {
                    s32 idx = *reinterpret_cast<s32*>(mgr + 0x354);
                    u8* item = *reinterpret_cast<u8**>(mgr + 0x318) + idx * 80;
                    if (script_vm_func_0038bc58(item) != 0) {
                        *reinterpret_cast<s32*>(mgr + 0x354) = idx + 1;
                        *reinterpret_cast<u32*>(mgr + 0x358) = 0u;
                    }
                }
                if (*reinterpret_cast<s32*>(mgr + 0x354) < *reinterpret_cast<s32*>(mgr + 0x310)) {
                    return;
                }
            }
            *reinterpret_cast<u32*>(mgr + 0x344) = 5u;
            return;
        }
        case 5u: {
            Engine_TextureStreamer(mgr);
            out_res[0] = 0u;
            *reinterpret_cast<u32*>(mgr + 0x344) = 6u;
            return;
        }
        default:
            return;
        }
    }

    if (!do_finalize) {
        return;
    }

    *reinterpret_cast<u32*>(mgr + 0x310) = 0u;
    *reinterpret_cast<u32*>(mgr + 0x314) = 0u;
    *reinterpret_cast<u32*>(mgr + 0x350) = 0u;
    free_streamer_items_003889dc(mgr);
    engine_func_002b4a50(mgr);
    *reinterpret_cast<u32*>(g + 0x754) &= ~0x10000u;
    engine_func_002c583c(0);

    u32 flags = *reinterpret_cast<u32*>(g + 0x754);
    if ((flags & 0x10u) != 0u) {
        return;
    }
    *reinterpret_cast<u32*>(g + 0x754) = flags | 0x10u | 0x40u;
    *reinterpret_cast<u32*>(mgr + 0x344) = 6u;

    if (static_cast<u32>(engine_func_002a1578(reinterpret_cast<const u64*>(out_res + 4))) == 0xC9413891u) {
        return;
    }

    if (engine_func_002ad46c(g + 0x98) != 0) {
        *reinterpret_cast<u32*>(g + 0x754) &= ~0x10000u;
        u32 copy20[5];
        copy20_words(copy20, out_res);
        u32 msg = (*reinterpret_cast<u32*>(g + 0x754) & 0x100u) ? 0x66u : 0x65u;
        engine_func_002baca8(g, copy20, msg, 0u);
        return;
    }

    if (out_res[0] == 0xC8u) {
        u32 copy20[5];
        copy20_words(copy20, out_res);
        u32 msg = (*reinterpret_cast<u32*>(g + 0x754) & 0x100u) ? 0x66u : 0x65u;
        engine_func_002baca8(g, copy20, msg, 0u);
        return;
    }

    u32 copy20[5];
    copy20_words(copy20, out_res);
    if (engine_func_0015dc64(g, copy20, read_u64_4b(out_res + 4)) != 0) {
        return;
    }

    if (out_res[0] == 0x69u) {
        engine_func_0038b708(g, copy20, *reinterpret_cast<u32*>(out_res + 12));
        return;
    }
    if (out_res[0] == 0x6Au) {
        engine_func_002baca8(g, copy20, *reinterpret_cast<u32*>(out_res + 16), 0u);
        return;
    }

    (void)engine_func_002a1578(reinterpret_cast<const u64*>(out_res + 4));
    s32 sc1 = engine_func_002a1578(reinterpret_cast<const u64*>(out_res + 4));
    if ((sc1 >> 27) == -4 || (engine_func_002a1578(reinterpret_cast<const u64*>(out_res + 4)) >> 27) == -5) {
        u32 msg = (*reinterpret_cast<u32*>(g + 0x754) & 0x100u) ? 0x32u : 0x96u;
        engine_func_002baca8(g, copy20, msg, 0u);
        return;
    }

    u32 retries = *reinterpret_cast<u32*>(mgr + 0x350) + 1u;
    *reinterpret_cast<u32*>(mgr + 0x350) = retries;
    if (retries < 3u) {
        *reinterpret_cast<u32*>(mgr + 0x344) = 0u;
        out_res[0] = 1u;
        *reinterpret_cast<u32*>(out_res + 12) = 0u;
        u64 retry_u64 = 0;
        engine_func_002bad80(&retry_u64, 0u);
        write_u64_4b(out_res + 4, retry_u64);
    }
}

extern "C" const u8* camp_func_002b4854(u32 a0);
extern "C" u32 ui_func_003bf77c(s32 target_idx);
extern "C" u32 script_vm_func_002ae394(u32 skill_id);
extern "C" s32 func_0028412c(const u8* skill_ptr, u32 sub_id, u32 mode);
extern "C" s32 script_vm_func_00256020(s32 lo, s32 hi);
extern "C" const u8* camp_func_002840b8(u32 id);

// DECOMP_FUNC(0x003bd508, 1800)
extern "C" u32 ui_func_003bd508(u32 skill_id, u32 /*a1*/, u32 a2, s32 caster_idx, s32 target_idx) {
    u8* mgr = static_cast<u8*>(ui_func_00293c98());
    const u8* skill = battle_func_002ae3f0(skill_id);
    const u8* p2 = camp_func_002b4854(a2);
    if (p2 != nullptr) {
        u16 override_id = *reinterpret_cast<const u16*>(p2 + 0x62u);
        if (override_id != 0u) {
            skill = battle_func_002ae3f0(override_id);
        }
    }

    u8* caster = ui_func_00282b94(mgr, caster_idx);
    u8* target = ui_func_00282b94(mgr, target_idx);
    u8 buf24[0x24];
    camp_func_002475e4(buf24, mgr, caster);

    u8 elem = buf24[0x11];
    if (elem == 0u) {
        if (skill != nullptr && ((skill[0x35] & 0x20u) != 0u || (*reinterpret_cast<const u16*>(skill + 0x36u) & 0x2000u) != 0u)) {
            return ui_func_003bf77c(target_idx);
        }
        if (skill == nullptr || skill[0x2Fu] == 0u) {
            return 0u;
        }
    }

    f32 s17 = static_cast<f32>(buf24[0x12]);
    u8* caster2 = ui_func_00282b94(ui_func_00293c98(), caster_idx);
    u8 buf0[0x24];
    camp_func_002475e4(buf0, ui_func_00293c98(), caster2);
    s32 fp_val = *reinterpret_cast<const s16*>(buf0 + 4);

    u32 elems[18];
    u32 results[18];
    engine_func_002c4b30(elems, 0x48u);
    engine_func_002c4b30(results, 0x48u);

    u32 kind[11];
    s32 count = 0;
    if (elem == 1u) {
        elems[0] = *reinterpret_cast<const u16*>(buf24 + 2);
        kind[0] = 1u;
        count = 1;
    } else if (elem == 0x13u || elem == 0x14u) {
        for (s32 i = 0; i < 5; ++i) {
            u32 e = static_cast<u32>(5 + i);
            elems[i] = func_00246554(e);
            kind[i] = e;
        }
        count = 5;
    } else if (elem == 0x16u) {
        for (s32 i = 0; i < 5; ++i) {
            u32 e = static_cast<u32>(5 + i);
            elems[i] = func_00246554(e);
            kind[i] = e;
        }
        elems[5] = func_00246554(3u);
        kind[5] = 3u;
        count = 6;
    } else {
        elems[0] = func_00246554(elem);
        kind[0] = elem;
        count = 1;
    }

    u32 sb_b23 = 0xFFFFFFFFu;
    if (skill != nullptr && skill[0x23] == 1u) {
        sb_b23 = (*reinterpret_cast<const u32*>(skill + 0x28u) << 15) >> 27;
    }

    s32 s16_int = static_cast<s32>(s17);
    if (s16_int != 0xFF) {
        for (s32 i = 0; i < count; ++i) {
            results[i] = ui_func_002462a0(target_idx, elems[i], fp_val, sb_b23);
            results[i] |= ui_func_0022aaac(target_idx, elems[i]);
            if ((results[i] & 0x170000u) != 0u) {
                return 0u;
            }
        }
    }

    u32 mask = 0u;
    if (elem == 0x13u || elem == 0x14u) {
        mask = 0x3E0u;
    } else if (elem == 0x16u) {
        mask = 0x3E8u;
    } else {
        mask = 1u << elem;
    }

    if ((*reinterpret_cast<const u32*>(target) & 0x20u) != 0u) {
        return 0u;
    }

    if (s16_int != 0xFF) {
        u32 mflags = *reinterpret_cast<const u32*>(mgr + 0x44A8u);
        if ((mflags & 0x04000000u) != 0u) {
            return 0u;
        }
        if ((mflags & 0x80u) == 0u) {
            u32 f44a0 = *reinterpret_cast<const u32*>(mgr + 0x44A0u);
            if ((f44a0 & 0x40000u) != 0u) {
                mask &= ~0x400u;
            }
            if (skill == nullptr || skill[0x48] == 0u) {
                const u8* c_meta = ui_func_0027dca0(mgr, caster_idx);
                const u8* t_meta = ui_func_0027dca0(mgr, target_idx);
                s32 d1 = *reinterpret_cast<const s16*>(c_meta + 0xF6u) - *reinterpret_cast<const s16*>(t_meta + 0xF6u);
                s32 d2 = *reinterpret_cast<const s16*>(c_meta + 0xF8u) - *reinterpret_cast<const s16*>(t_meta + 0xF8u);
                f32 s1 = static_cast<f32>(d1) * 0.25f;
                f32 s2 = static_cast<f32>(d2) * 0.5f;

                if (count > 0) {
                    const f32 c_half = 0.5f;
                    const f32 c_zero = 0.0f;
                    const f32 c_two = 2.0f;
                    const f32 c_one = 1.0f;
                    const f32 c_pct = 0.01f;
                    const f32 c_neg1 = -1.0f;

                    f32 s19 = s17 * c_half;
                    f32 s20 = s17 * c_two;
                    f32 s24 = (s17 + s1 + s2) + c_zero;

                    for (s32 i = 0; i < count; ++i) {
                        u32 tmp_out = 0u;
                        f32 s17_loop = static_cast<f32>(static_cast<u16>(results[i])) * c_pct;
                        func_0022ac9c(elems[i], &tmp_out);

                        u32 c_word = *reinterpret_cast<const u32*>(ui_func_00282b94(ui_func_00293c98(), caster_idx));
                        f32 bonus = c_zero;
                        if ((c_word & 2u) != 0u) {
                            const u8* sk = battle_func_002ae3f0(skill_id);
                            if (sk != nullptr) {
                                bonus = static_cast<f32>(func_0028412c(sk, script_vm_func_002ae394(skill_id), 3u));
                            }
                        }

                        f32 s18 = s24 + bonus;
                        s32 r_rnd = script_vm_func_00256020(-5, 5);
                        f32 rand_f = ((*reinterpret_cast<const u32*>(mgr + 0x44A0u) & 0x40000u) != 0u)
                            ? c_zero
                            : static_cast<f32>(r_rnd);
                        s18 = s18 + (rand_f * c_pct) * s18;

                        u16 k_u16 = static_cast<u16>(kind[i]);
                        f32 mult = c_one;
                        u8* target_u = ui_func_00282b94(ui_func_00293c98(), target_idx);
                        if (target_u != nullptr) {
                            u16 arr9[10] = {};
                            func_0022ad74(reinterpret_cast<const u32*>(target_u), arr9);
                            s32 sum = 0;
                            for (int j = 0; j < 9; ++j) {
                                if (arr9[j] != 0u) {
                                    const u8* item = camp_func_002840b8(arr9[j]);
                                    if (item != nullptr && item[0x2E] != 0u
                                        && k_u16 != 1u && k_u16 != 2u && k_u16 != 4u && k_u16 != 0xAu) {
                                        sum += item[0x2E];
                                    }
                                }
                            }
                            mult = c_one - static_cast<f32>(sum) * c_pct;
                        }

                        f32 prod = s18 * mult;
                        if (s19 > prod) {
                            prod = s19;
                        }
                        if (s20 < prod) {
                            prod = s20;
                        }

                        f32 s21 = prod * s17_loop;
                        if ((t_meta[0] & 4u) == 0u) {
                            s21 = (*reinterpret_cast<const f32*>(camp_func_0023ebf0() + 12)) * s21;
                        }

                        s32 adj = 0;
                        u8 f4 = mgr[0xF4];
                        u32 kv = kind[i];
                        if (kv == f4) {
                            if ((f4 == 1u || f4 == 5u) && (t_meta[0] & 4u) != 0u) {
                                adj = static_cast<s8>(mgr[0xF6]);
                            }
                            if ((f4 == 3u || f4 == 5u) && (t_meta[0] & 4u) == 0u) {
                                adj = static_cast<s8>(mgr[0xF6]);
                            }
                        }

                        if (kv == 1u && elems[i] != 6u && elems[i] != 7u) {
                            u32 r99 = script_vm_func_0023ec3c(0x63u);
                            if (static_cast<s32>(t_meta[0x14Au]) <= static_cast<s32>(r99)) {
                                s21 = c_neg1;
                                adj = -1;
                            }
                        }

                        if ((*reinterpret_cast<const u32*>(mgr + 0x44A0u) & 0x40000u) == 0u) {
                            u32 r99 = script_vm_func_0023ec3c(0x63u);
                            if (static_cast<s32>(s21) + adj < static_cast<s32>(r99)) {
                                mask &= ~(1u << kv);
                            }
                        }
                    }
                }
            }
        }
    }

    if (skill != nullptr && ((skill[0x35] & 0x20u) != 0u || (*reinterpret_cast<const u16*>(skill + 0x36u) & 0x2000u) != 0u)) {
        mask |= ui_func_003bf77c(target_idx);
    }
    return mask;
}

extern "C" void ui_func_002a20a8(const void* tag_node, u32 cmd_id);
extern "C" void func_002a198c(u8* ctx, f32* out4, const u8* mat, const f32* in4);
extern "C" void func_0015d6fc(u32 light_idx, const f32* vec4);
extern "C" u32 func_002a2570(u32 cmd_ptr, const u32* pkt);

namespace {
inline const u8* resolve_rel_0015aa90(const u8* slot) {
    s32 off = *reinterpret_cast<const s32*>(slot);
    return (off != 0) ? (slot + off) : nullptr;
}

inline const u8* find_light_tag_0015aa90(const u8* node) {
    while (node != nullptr) {
        u32 tag = *reinterpret_cast<const u32*>(node);
        if (tag == 0x80000000u) {
            return node;
        }
        if (tag != 0x40000000u) {
            return nullptr;
        }
        node = resolve_rel_0015aa90(node + 0xCu);
    }
    return nullptr;
}

inline u32 f32_to_f16_0015aa90(f32 val) {
    union { f32 f; u32 u; } conv = { val };
    u32 bits = conv.u;
    u32 sign = (bits & 0x80000000u) ? 0x8000u : 0u;
    u32 exp = (bits << 1) >> 24;
    u32 mant = (bits << 9) >> 9;
    if ((bits & 0x7FFFFFFFu) == 0u) {
        return (sign | (mant >> 13)) & 0xFFFFu;
    }
    s32 e = static_cast<s32>(exp) - 0x70;
    mant >>= 13;
    if (e < 0) {
        return sign & 0xFFFFu;
    }
    if (e > 0x1F) {
        return 0x7C00u;
    }
    return (sign | mant | ((static_cast<u32>(e) & 0x1Fu) << 10)) & 0xFFFFu;
}

inline u32 pack_dir13_0015aa90(f32 neg_v) {
    f32 scaled = (neg_v + 2.0f) * 2048.0f;
    union { f32 f; u32 u; } conv = { scaled };
    if (scaled < 0.0f) {
        conv.f = 0.0f;
    } else if (static_cast<s32>(conv.u) >= 0x46000000) {
        conv.f = 8191.0f;
    }
    s32 fixed = static_cast<s32>(conv.f - 4096.0f);
    return static_cast<u32>(fixed) & 0x1FFFu;
}
} // namespace

// DECOMP_FUNC(0x0015aa90, 1812)
extern "C" void func_0015aa90(u8* ctx, u32 light_idx, u8* light_node) {
    u8* node = *reinterpret_cast<u8**>(light_node + 8u);
    const u8* mat = *reinterpret_cast<const u8* const*>(ctx + 0xA4u) + 0x148u;
    u32 bit = 1u << light_idx;
    u32 kind = *reinterpret_cast<const u32*>(node + 0xB8u);

    volatile u32* const g_472100 = reinterpret_cast<volatile u32*>(0x00472100u);
    volatile u32* const g_472108 = reinterpret_cast<volatile u32*>(0x00472108u);
    volatile u32* const g_47210c = reinterpret_cast<volatile u32*>(0x0047210Cu);
    volatile u32* const g_4720e0 = reinterpret_cast<volatile u32*>(0x004720E0u);
    volatile u32* const g_4720e4 = reinterpret_cast<volatile u32*>(0x004720E4u);
    volatile u32* const g_4720e8 = reinterpret_cast<volatile u32*>(0x004720E8u);
    volatile u32* const g_4652a0 = reinterpret_cast<volatile u32*>(0x004652A0u);

    if (kind == 0u) {
        f32 v[4];
        v[0] = *reinterpret_cast<const f32*>(light_node + 0x17Cu);
        v[1] = *reinterpret_cast<const f32*>(light_node + 0x180u);
        v[2] = *reinterpret_cast<const f32*>(light_node + 0x184u);
        v[3] = 0.0f;
        func_002a198c(ctx, v, mat, v);

        f32 neg_v[4];
        neg_v[0] = -v[0];
        neg_v[1] = -v[1];
        neg_v[2] = -v[2];
        neg_v[3] = -v[3];
        func_0015d6fc(light_idx, neg_v);

        if (v[3] == 0.0f) {
            *g_472100 |= bit;
        } else {
            *g_472100 &= ~bit;
        }
        *g_472108 |= bit;
        *g_47210c |= bit;
        return;
    }

    u32 r8_reg = 0x8017014Au + (light_idx << 4);
    u32 g08 = *g_472108;

    if (kind == 1u) {
        *g_472108 = g08 | bit;
        u32 g0c = *g_47210c;
        if ((*reinterpret_cast<const u32*>(node + 0x18u) & 4u) != 0u) {
            const u8* rel118 = resolve_rel_0015aa90(node + 0x118u);
            if (rel118 != nullptr) {
                *g_47210c = g0c & ~bit;
                const u8* t118 = find_light_tag_0015aa90(rel118);
                ui_func_002a20a8(t118, (light_idx + 0xFu) & 0xFFu);
                u32* dst = reinterpret_cast<u32*>(*g_4652a0);
                dst[0] = *reinterpret_cast<const u32*>(node + 0x12Cu);
                dst[1] = r8_reg;
                dst[2] = *reinterpret_cast<const u32*>(node + 0x128u);
                dst[3] = 0u;
                *g_4652a0 = reinterpret_cast<u32>(dst + 4);
            } else {
                *g_47210c = g0c | bit;
            }
        } else {
            *g_47210c = g0c | bit;
        }

        f32 v[4];
        v[0] = *reinterpret_cast<const f32*>(light_node + 0x98u);
        v[1] = *reinterpret_cast<const f32*>(light_node + 0xA8u);
        v[2] = *reinterpret_cast<const f32*>(light_node + 0xB8u);
        v[3] = 1.0f;
        func_002a198c(ctx, v, mat, v);
        func_0015d6fc(light_idx, v);
        if (v[3] == 0.0f) {
            *g_472100 |= bit;
        } else {
            *g_472100 &= ~bit;
        }
        return;
    }

    if (kind != 2u) {
        return;
    }

    const u8* rel11c = resolve_rel_0015aa90(node + 0x11Cu);
    if (rel11c != nullptr) {
        *g_472108 = g08 & ~bit;
        const u8* t11c = find_light_tag_0015aa90(resolve_rel_0015aa90(rel11c + 8u));
        ui_func_002a20a8(t11c, (light_idx + 7u) & 0xFFu);

        const u8* rel11c_2 = resolve_rel_0015aa90(node + 0x11Cu);
        const u8* tag_node = find_light_tag_0015aa90(resolve_rel_0015aa90(rel11c_2 + 8u));
        if (tag_node[8] != 0u) {
            *g_4720e0 &= ~0x200u;
        } else {
            *g_4720e0 |= 0x200u;
        }

        const u8* r0_a = resolve_rel_0015aa90(node + 0x11Cu);
        u32 v0 = (*reinterpret_cast<const u32*>(r0_a) & 0xFFu) << 8;
        *g_4720e4 = (*g_4720e4 & ~0x700u) | v0;

        const u8* r0_b = resolve_rel_0015aa90(node + 0x11Cu);
        u32 v4 = (*reinterpret_cast<const u32*>(r0_b + 4u) & 0xFFu) << 8;
        *g_4720e8 = (*g_4720e8 & ~0x700u) | v4;
    }

    if ((*reinterpret_cast<const u32*>(node + 0x18u) & 4u) != 0u) {
        const u8* rel118 = resolve_rel_0015aa90(node + 0x118u);
        if (rel118 != nullptr) {
            *g_47210c &= ~bit;
            const u8* t118 = find_light_tag_0015aa90(rel118);
            ui_func_002a20a8(t118, (light_idx + 0xFu) & 0xFFu);
            u32* dst = reinterpret_cast<u32*>(*g_4652a0);
            dst[0] = *reinterpret_cast<const u32*>(node + 0x12Cu);
            dst[1] = r8_reg;
            dst[2] = *reinterpret_cast<const u32*>(node + 0x128u);
            dst[3] = 0u;
            *g_4652a0 = reinterpret_cast<u32>(dst + 4);
        } else {
            *g_47210c |= bit;
        }
    } else {
        *g_47210c |= bit;
    }

    f32 dir[4];
    dir[0] = *reinterpret_cast<const f32*>(light_node + 0x17Cu);
    dir[1] = *reinterpret_cast<const f32*>(light_node + 0x180u);
    dir[2] = *reinterpret_cast<const f32*>(light_node + 0x184u);
    dir[3] = 0.0f;
    func_002a198c(ctx, dir, mat, dir);

    f32 pos[4];
    pos[0] = *reinterpret_cast<const f32*>(light_node + 0x98u);
    pos[1] = *reinterpret_cast<const f32*>(light_node + 0xA8u);
    pos[2] = *reinterpret_cast<const f32*>(light_node + 0xB8u);
    pos[3] = 1.0f;
    func_002a198c(ctx, pos, mat, pos);

    u32 pkt[6] = {};
    u32 h0 = f32_to_f16_0015aa90(pos[0]);
    u32 h1 = f32_to_f16_0015aa90(pos[1]);
    u32 h2 = f32_to_f16_0015aa90(pos[2]);
    pkt[0] = h0 | (h1 << 16);
    pkt[1] = 0x803F0144u + (light_idx << 4);
    pkt[2] = h2;

    u32 fx = pack_dir13_0015aa90(-dir[0]);
    u32 fy = pack_dir13_0015aa90(-dir[1]);
    u32 fz = pack_dir13_0015aa90(-dir[2]);
    pkt[3] = fx | (fy << 16);
    pkt[4] = fz;

    *g_4652a0 = func_002a2570(*g_4652a0, pkt);
    if (pos[3] == 0.0f) {
        *g_472100 |= bit;
    } else {
        *g_472100 &= ~bit;
    }
}

extern "C" void engine_func_00299558(u8* obj, u32 val);
extern "C" void camp_func_002983dc(u8* self, u32 a1, u32 a2);
extern "C" void camp_func_0028cde4(u8* self, s16* out_kind, s16* out_id);
extern "C" void battle_func_002623ec(s32 slot_base, s32 party_idx, s32 skill_id, s32* out_val);
extern "C" void camp_func_0028d090(u8* self);
extern "C" s32 battle_func_0033ff9c(s32 party_idx, s32 skill_id);
extern "C" s32 ui_func_0025067c(s32 party_idx, s32 id);
extern "C" void camp_func_0028cd9c(s32 party_idx, s32 id, s32* out_a, s32* out_b);
extern "C" s32 engine_func_0029eba8(u8* obj);

namespace {
inline void init_skill_targets_00218384(u8* self, s32 id, s32 check_id, bool use_ui_check) {
    u8* r0_33a8 = self + 0x33A8u;
    s32* arr460 = reinterpret_cast<s32*>(self + 0x3460u);
    const u8* skill = battle_func_002ae3f0(static_cast<u32>(id));
    u32 sk_type = (*reinterpret_cast<const u32*>(skill + 0x28u) << 23) >> 28;
    if (sk_type == 3u) {
        *reinterpret_cast<u32*>(self + 0x3048u) = 0x23u;
        s16 dummy = 0;
        s16 sub_id = 0;
        camp_func_0028cde4(self, &dummy, &sub_id);
        s32 slot_base = *reinterpret_cast<const s32*>(self + 0x305Cu) - 1;
        battle_func_002623ec(slot_base, -1, sub_id, &arr460[0]);
        for (s32 k = 1; k < 4; ++k) {
            const u8* pt = camp_func_002a8a08();
            s32 party_idx = static_cast<s8>(pt[0x9107u + k]);
            battle_func_002623ec(*reinterpret_cast<const s32*>(self + 0x305Cu) - 1, party_idx, sub_id, &arr460[k]);
        }
        const u8* sub_skill = battle_func_002ae3f0(static_cast<u32>(sub_id));
        if ((*reinterpret_cast<const u32*>(sub_skill + 0x38u) & 0x600u) != 0u) {
            u32 slot = *reinterpret_cast<const u32*>(self + 0x305Cu);
            if (slot < 4u) {
                s32 val = *reinterpret_cast<const s32*>(self + 0x3504u);
                if (val < 0) {
                    arr460[slot] = val;
                }
            }
        }
    } else {
        camp_func_0028d090(self);
    }

    if (((*reinterpret_cast<const u32*>(skill + 0x28u) << 23) >> 28) == 4u) {
        *reinterpret_cast<u32*>(self + 0x3048u) = 0x24u;
        engine_func_00299558(r0_33a8, *reinterpret_cast<const u32*>(self + 0x305Cu));
    }

    s32 all_ok = use_ui_check ? ui_func_0025067c(-1, check_id) : battle_func_0033ff9c(-1, check_id);
    if (all_ok != 0) {
        self[0x345Cu] = 0u;
    }
    for (s32 k = 0; k < 3; ++k) {
        const u8* pt = camp_func_002a8a08();
        s32 ok = 0;
        if (static_cast<s8>(pt[0x9108u + k]) < 0) {
            ok = 1;
        } else {
            ok = use_ui_check ? ui_func_0025067c(k, check_id) : battle_func_0033ff9c(k, check_id);
        }
        if (ok != 0) {
            self[0x345Du + k] = 0u;
        }
    }

    if ((*reinterpret_cast<const u32*>(skill + 0x38u) & 0x200u) != 0u) {
        self[0x345Cu + *reinterpret_cast<const u32*>(self + 0x305Cu)] = 0u;
    }

    if (skill[0x23] == 3u
        && ((*reinterpret_cast<const u32*>(skill + 0x28u) << 23) >> 28) == 2u
        && (*reinterpret_cast<const u16*>(skill + 0x36u) << 20) != 0u
        && (*reinterpret_cast<const u32*>(skill + 0x38u) & 0x7Fu) != 1u) {
        if (script_vm_func_00295fac(1) != 0) {
            for (s32 k = 0; k < 3; ++k) {
                if (self[0x345Du + k] != 0u) {
                    engine_func_00299558(r0_33a8, static_cast<u32>(k + 1));
                    break;
                }
            }
        }
    }
}
} // namespace

// DECOMP_FUNC(0x00218384, 1820)
extern "C" void camp_func_00218384(u8* self) {
    u8* r0_33a8 = self + 0x33A8u;
    engine_func_00299558(r0_33a8, 0u);
    *reinterpret_cast<s32*>(self + 0x3064u) = -1;
    camp_func_002983dc(self, 0x22u, 1u);
    script_vm_func_002b8b78(0x38u);

    s16 kind14 = 0;
    s16 id0 = 0;
    camp_func_0028cde4(self, &kind14, &id0);

    *reinterpret_cast<u32*>(self + 0x345Cu) = 0x01010101u;
    for (s32 k = 0; k < 4; ++k) {
        *reinterpret_cast<s32*>(self + 0x3460u + k * 4) = 0;
    }

    if (kind14 == 2 || kind14 == 3) {
        init_skill_targets_00218384(self, id0, id0, false);
    }

    if (static_cast<u16>(kind14) != 8u) {
        return;
    }

    s32* arr460 = reinterpret_cast<s32*>(self + 0x3460u);
    s32* arr470 = reinterpret_cast<s32*>(self + 0x3470u);
    for (s32 k = 0; k < 4; ++k) {
        arr470[k] = 0;
    }

    const u8* item = camp_func_002b4854(static_cast<u32>(id0));
    u16 ovr_id = *reinterpret_cast<const u16*>(item + 0x62u);
    if (ovr_id != 0u) {
        init_skill_targets_00218384(self, static_cast<s32>(ovr_id), id0, true);
        return;
    }

    const u8* it7 = camp_func_002b4854(static_cast<u32>(id0));
    if ((it7[0x6Au] & 0x80u) != 0u) {
        *reinterpret_cast<u32*>(self + 0x3048u) = 0x23u;
        s16 dummy = 0;
        s16 sub_id = 0;
        camp_func_0028cde4(self, &dummy, &sub_id);
        camp_func_0028cd9c(-1, sub_id, &arr460[0], &arr470[0]);
        for (s32 k = 1; k < 4; ++k) {
            const u8* pt = camp_func_002a8a08();
            s32 party_idx = static_cast<s8>(pt[0x9107u + k]);
            camp_func_0028cd9c(party_idx, sub_id, &arr460[k], &arr470[k]);
        }
    } else {
        s16 dummy = 0;
        s16 sub_id = 0;
        camp_func_0028cde4(self, &dummy, &sub_id);
        s32 idx = engine_func_0029eba8(r0_33a8);
        if (idx == 0) {
            camp_func_0028cd9c(-1, sub_id, &arr460[0], &arr470[0]);
        } else {
            const u8* pt = camp_func_002a8a08();
            s32 party_idx = static_cast<s8>(pt[0x9107u + idx]);
            camp_func_0028cd9c(party_idx, sub_id, &arr460[idx], &arr470[idx]);
            const u8* pt2 = camp_func_002a8a08();
            if (static_cast<s8>(pt2[0x9107u + idx]) < 0) {
                camp_func_002b4854(static_cast<u32>(sub_id));
            }
        }
    }

    if (ui_func_0025067c(-1, id0) != 0) {
        self[0x345Cu] = 0u;
    }
    for (s32 k = 0; k < 3; ++k) {
        const u8* pt = camp_func_002a8a08();
        if (static_cast<s8>(pt[0x9108u + k]) < 0 || ui_func_0025067c(k, id0) != 0) {
            self[0x345Du + k] = 0u;
        }
    }

    if ((it7[0x6Au] & 0x7Fu) != 1u && (it7[0x6Au] & 0x80u) == 0u) {
        bool has_eff = (*reinterpret_cast<const u16*>(it7 + 0x64u) != 0u
                        || *reinterpret_cast<const u16*>(it7 + 0x66u) != 0u
                        || it7[0x68] != 0u
                        || it7[0x69] != 0u);
        if (has_eff && script_vm_func_00295fac(1) != 0) {
            for (s32 k = 0; k < 3; ++k) {
                if (self[0x345Du + k] != 0u) {
                    engine_func_00299558(r0_33a8, static_cast<u32>(k + 1));
                    break;
                }
            }
        }
    }
}

extern "C" void ui_func_001ae434(u32 a0, s32 x, s32 y, u32 a3);
extern "C" void camp_func_00194a08();
extern "C" void camp_func_001aec14(s32 x, s32 y, u32 a2);
extern "C" void camp_func_001f3870(s32 x, s32 y, u32 a1);
extern "C" void camp_func_0018b39c(s32 x, s32 y, u32 a2);
extern "C" const char* script_vm_func_002be828(u32 item_id, u32 a1);
extern "C" s32 camp_func_0028ff04(u32 item_id);
extern "C" u32 camp_func_0028fde4(u32 item_id);
extern "C" void script_vm_func_002be548(s16 item_id, s32 x, s32 y, u32 a3, u32 a4);
extern "C" void ui_func_0028fb14(u8* list, s32 x, s32 y, u32 a3);
extern "C" void ui_func_0028f938(s32 x, s32 y, s32 z, s32 w);

namespace {
inline void draw_item_row_00197054(u32 mode, u16 item_id, s32 bx, s32 by,
                                   u32 qty_mode, u32 normal_color, f32 qty_alpha, u32 tag, u32 desc_tag,
                                   u32 id_qty_spr, u32 id_num_spr, u32 id_star_spr, u32 id_desc_spr) {
    const u8* l_qty = camp_func_002bf6d0(0x1Du, id_qty_spr);
    const char* qty_str = script_vm_func_002be828(item_id, 0u);
    if (qty_str != nullptr) {
        u32 color = (mode == 11u && camp_func_0028ff04(item_id) == 0) ? 0x5A5A5AFFu : normal_color;
        s16 qx = *reinterpret_cast<const s16*>(l_qty + 8);
        s16 qy = *reinterpret_cast<const s16*>(l_qty + 10);
        ui_func_002be77c(qty_mode, color, qty_str,
                         static_cast<f32>(bx + qx), static_cast<f32>(by + qy),
                         qty_alpha, 0.0f, 1.0f);
    }

    const u8* l_num = camp_func_002bf6d0(0x1Du, id_num_spr);
    char buf[20];
    reinterpret_cast<void (*)(char*, const char*, u32)>(ui_func_002be7fc)(
        buf, "%d", camp_func_0028fde4(item_id));
    s16 nx = *reinterpret_cast<const s16*>(l_num + 8);
    s16 ny = *reinterpret_cast<const s16*>(l_num + 10);
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*)>(engine_func_002be16c)(
        0u, bx + nx, by + ny, 1u, 3u, tag, buf);

    const u8* l_star = camp_func_002bf6d0(0x1Du, id_star_spr);
    s16 sx = *reinterpret_cast<const s16*>(l_star + 8);
    s16 sy = *reinterpret_cast<const s16*>(l_star + 10);
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*)>(engine_func_002be16c)(
        0u, bx + sx, by + sy, 1u, 1u, tag, "*");

    if (id_star_spr == 0x47Bu) {
        ui_func_002bf460(2u, 0x1Du, 0x475u, static_cast<u32>(bx), static_cast<u32>(by), tag);
    }

    const u8* l_desc = camp_func_002bf6d0(0x1Du, id_desc_spr);
    s16 dx = *reinterpret_cast<const s16*>(l_desc + 8);
    s16 dy = *reinterpret_cast<const s16*>(l_desc + 10);
    script_vm_func_002be548(static_cast<s16>(item_id), bx + dx, by + dy, desc_tag, 0u);
}
} // namespace

// DECOMP_FUNC(0x00197054, 1880)
extern "C" void camp_func_00197054(u32 mode, u32 a1) {
    u8* base = *reinterpret_cast<u8* const*>(0x0043DA90u);
    s32 x = reinterpret_cast<s32 (*)(u8*)>(ui_func_002bef7c)(base + 0x6D4u);
    s32 y = shop_func_002bef70(base + 0x6D4u);
    s32 abs_x = (x < 0) ? -x : x;
    if (abs_x >= 0x140) {
        return;
    }

    switch (mode) {
    case 9u:
        camp_func_001aec14(x, y, a1);
        return;
    case 10u:
        reinterpret_cast<void (*)(s32, s32, u32)>(camp_func_001f3870)(x, y, a1);
        return;
    case 11u:
    case 12u:
    case 13u:
        break;
    case 17u:
    case 18u:
    case 19u:
    case 20u:
    case 21u:
    case 22u:
    case 23u:
        ui_func_001ae434(mode, x, y, a1);
        return;
    case 0x27u:
        camp_func_0018b39c(x, y, a1);
        return;
    case 0x29u:
        camp_func_00194a08();
        return;
    default:
        return;
    }

    u8* list = nullptr;
    const u16* arr = nullptr;
    u32 bg_spr = 0u;
    if (mode == 11u) {
        list = base + 0xB0u;
        arr = reinterpret_cast<const u16*>(base + 0x147Cu);
        bg_spr = 0x469u;
    } else if (mode == 12u) {
        list = base + 0x114u;
        arr = reinterpret_cast<const u16*>(base + 0x14F4u);
        bg_spr = 0x46Au;
    } else {
        list = base + 0x178u;
        arr = reinterpret_cast<const u16*>(base + 0x1CC4u);
        bg_spr = 0x46Bu;
    }

    func_002bf558(2u, 0x1Du, 0u, static_cast<u32>(x), static_cast<u32>(y), 0x65u);
    ui_func_002bf460(2u, 0x1Du, bg_spr, static_cast<u32>(x), static_cast<u32>(y), 0x6Au);

    for (s32 k = 0; k < 11; ++k) {
        s32 idx = camp_func_0029f260(list) + k;
        if (idx >= camp_func_0029f0f4(list)) {
            break;
        }
        u16 item_id = arr[camp_func_0029f260(list) + k];
        const u8* l0 = camp_func_002bf6d0(0x1Du, static_cast<u32>(k + 0x40D));
        s32 bx = x + *reinterpret_cast<const s16*>(l0 + 8);
        s32 by = y + *reinterpret_cast<const s16*>(l0 + 10);
        ui_func_002bf460(2u, 0x1Du, 0x46Cu, static_cast<u32>(bx), static_cast<u32>(by), 0x6Au);
        ui_func_002bf460(2u, 0x1Du, 0x46Du, static_cast<u32>(bx), static_cast<u32>(by), 0x6Au);
        ui_func_002bf460(2u, 0x1Du, 0x46Eu, static_cast<u32>(bx), static_cast<u32>(by), 0x6Au);

        draw_item_row_00197054(mode, item_id, bx, by, 2u, 0xFFu, 0.55f, 0x6Fu, 0x6Fu,
                               0x470u, 0x473u, 0x474u, 0x46Fu);
    }

    ui_func_0028fb14(list, x, y, 1u);
    if (a1 == 0u) {
        return;
    }

    s32 base_idx = camp_func_0029f260(list);
    s32 cur = camp_func_0029f248(list);
    u16 cur_item = arr[base_idx + cur];
    s32 cur_idx = camp_func_0029f248(list);
    const u8* l_cur = camp_func_002bf6d0(0x1Du, static_cast<u32>(cur_idx + 0x42E));
    s16 lcx = *reinterpret_cast<const s16*>(l_cur + 8);
    s16 lcy = *reinterpret_cast<const s16*>(l_cur + 10);
    s32 cur_slot = camp_func_0029f248(list);
    s16 cur_val = *reinterpret_cast<const s16*>(base + cur_slot * 2 + 0xE0Cu);
    s32 bx = x + lcx;
    s32 by = y + lcy;
    ui_func_0028f938(bx, by, cur_val, lcx);

    draw_item_row_00197054(mode, cur_item, bx, by, 3u, 0xFFFFFFFFu, 0.5f, 0x83u, 0x88u,
                           0x477u, 0x47Au, 0x47Bu, 0x476u);
}

extern "C" void func_00227ca8(void* obj, u16 a1, s16 a2, u32 a3);
extern "C" void func_00229df0(void* obj, u16 a1, u32 a2);
extern "C" void func_0019da44(u8* entry);
extern "C" void func_0022922c(u8* mgr);
extern "C" u32 camp_func_002b8ccc();
extern "C" void battle_func_00293074(u32 a0);
extern "C" void script_vm_func_00256bec(u8* mgr, u32 cmd);
extern "C" void ui_func_00227c48(u8* mgr, u8* entry);
extern "C" void engine_func_0027e5fc(void* sc);
extern "C" void battle_func_003ca8f0(u8* mgr, u8* entry);
extern "C" void battle_func_003aeb0c(void* sc);
extern "C" const u8* script_vm_func_0025452c(s32 idx);
extern "C" u16 camp_func_0023ecd8();
extern "C" void battle_func_002465c0(u32 a0, u8* entry, u8* unit);
extern "C" void engine_func_003d3b70(u8* mgr, u8* entry);
extern "C" void func_0024511c(u8* base, u32 a1, u32 a2, u32 a3, u32 a4);
extern "C" void nn_sdk_func_0033a9b4(u8* base);
extern "C" void func_003d66a8(void* g);
extern "C" void battle_func_00256ad8(u32 a0, u32 a1);
extern "C" void Btl_CameraCalc(u8* mgr, u8* entry);
extern "C" void btlTalk_Init(u8* base, u8* entry, u32 a2, s32 found);
extern "C" void ui_func_003cfb78(u8* mgr, u8* entry);
extern "C" void battle_func_0026c120(u32 a0, u8* entry, u32 a2, u32 a3, u32 a4);
extern "C" s32 script_vm_func_003c8a78();
extern "C" void battle_func_003ddf20(u32 a0, u8* entry, s32 r, s32 neg1);
extern "C" void func_00229888(u8* mgr, u8* entry, s16 a2, u32 a3, u32 a4, u32 a5);
extern "C" void battle_func_003ca6dc(u8* mgr, u8* entry);
extern "C" s32 script_vm_func_0027e668(void* sc, u32 cmd_id, s16 arg2, u32 a3);
extern "C" void engine_func_003dbd6c(void* obj);
extern "C" void battle_func_003ca558(u8* mgr, u8* entry);
extern "C" void engine_func_003af3e4(void* sc);
extern "C" void func_003da2e8(u8* g);
extern "C" void engine_func_0022788c(u8* g);
extern "C" void func_0022a498();
extern "C" void script_vm_func_0027e094(u8* g);
extern "C" void script_vm_func_0027e00c(u8* g);
extern "C" void nn_sdk_func_002273ac();

// DECOMP_FUNC(0x003d236c, 1936)
extern "C" void battle_func_003d236c(u8* mgr, u32 cmd) {
    u8* base = *reinterpret_cast<u8* const*>(mgr);
    u32 slot = *reinterpret_cast<const u32*>(base + 0x84u);
    u8* tbl = *reinterpret_cast<u8* const*>(0x00434278u);
    u8* tbl_data = *reinterpret_cast<u8* const*>(0x00434278u + 4u);
    u8* entry = tbl_data + slot * 0x3C7u * 4u + 4u;

    if (cmd >= 0x24u) {
        return;
    }

    switch (cmd) {
    case 1u: {
        u32 f44a0 = *reinterpret_cast<const u32*>(base + 0x44A0u);
        u32 e0 = *reinterpret_cast<const u32*>(entry);
        if ((f44a0 & 0x40u) != 0u) {
            e0 |= 0x80u;
            *reinterpret_cast<u32*>(entry) = e0;
        } else if ((f44a0 & 0x100u) != 0u) {
            e0 |= 0x1000u;
            *reinterpret_cast<u32*>(entry) = e0;
        }
        if ((e0 & 0x800u) != 0u) {
            u8* e28 = *reinterpret_cast<u8**>(entry + 0x28u);
            s16 v14c = *reinterpret_cast<const s16*>(e28 + 0x14Cu);
            u16 v2c = *reinterpret_cast<const u16*>(entry + 0x2Cu);
            func_00227ca8(*reinterpret_cast<void* const*>(0x00439CA8u), v2c, v14c, 1u);
            *reinterpret_cast<u32*>(entry) &= ~0x800u;
            *reinterpret_cast<u16*>(*reinterpret_cast<u8**>(entry + 0x28u) + 0x14Cu) = 0u;
            *reinterpret_cast<u16*>(*reinterpret_cast<u8**>(entry + 0x28u) + 0x14Eu) = 0u;
        } else {
            u16 v2c = *reinterpret_cast<const u16*>(entry + 0x2Cu);
            func_00229df0(*reinterpret_cast<void* const*>(0x00439CA8u), v2c, 1u);
        }
        return;
    }
    case 2u: {
        func_0019da44(entry);
        engine_func_002c4b30(entry + 0x38u, 0x85u);
        func_0022922c(mgr);
        u32 snd = camp_func_002b8ccc();
        if (battle_func_002934d4(*reinterpret_cast<u8* const*>(mgr)) != 0) {
            if (snd != 0x3Du) {
                script_vm_func_002b8b78(0x3Du);
            }
        } else if (snd != 0xB3u && snd != 0xB4u) {
            battle_func_00293074(0u);
        }
        return;
    }
    case 3u:
    case 17u:
        engine_func_002c4b30(entry + 0x38u, 0x85u);
        func_0022922c(mgr);
        return;
    case 5u:
        battle_func_003ca8f0(mgr, entry);
        return;
    case 7u:
        battle_func_003aeb0c(*reinterpret_cast<void* const*>(0x00439CA8u));
        engine_func_002c4b30(entry + 0x38u, 0x85u);
        camp_func_002a8a08();
        return;
    case 8u: {
        const u8* pt = camp_func_002a8a08();
        for (s32 k = 0; k < 4; ++k) {
            u8* slot_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(mgr) + 0x1FC0u);
            u8* unit = slot_arr + k * 648;
            u32 uflags = *reinterpret_cast<const u32*>(unit);
            if ((uflags & 1u) != 0u && (uflags & 8u) != 0u) {
                bool matched = false;
                for (s32 j = 0; j < 3; ++j) {
                    if (static_cast<s8>(pt[0x9108u + j]) >= 0) {
                        const u8* p = script_vm_func_0025452c(j);
                        if (*reinterpret_cast<const u16*>(p + 0x46u) == *reinterpret_cast<const u16*>(unit + 0xCEu)) {
                            *reinterpret_cast<const u8**>(unit + 0x27Cu) = p;
                            *reinterpret_cast<u16*>(unit + 0xD4u) = camp_func_0023ecd8();
                            matched = true;
                            break;
                        }
                    }
                }
                if (!matched) {
                    battle_func_002465c0(0u, entry, unit);
                }
            }
        }
        return;
    }
    case 11u:
        engine_func_003d3b70(mgr, entry);
        return;
    case 12u:
        func_0024511c(base, 0u, 1u, 0xAu, 0xFFu);
        return;
    case 13u:
        nn_sdk_func_0033a9b4(base);
        func_003d66a8(*reinterpret_cast<void* const*>(0x004342C8u));
        *reinterpret_cast<u32*>(entry + 0xCu) = 0u;
        battle_func_00256ad8(0u, 0u);
        script_vm_func_002b8b78(0xEDu);
        return;
    case 14u:
        Btl_CameraCalc(mgr, entry);
        return;
    case 15u: {
        s32 found = -1;
        if ((*reinterpret_cast<const u32*>(base + 0x44A0u) & 0x200u) != 0u) {
            const u8* arr = *reinterpret_cast<const u8* const*>(base + 0x1FC0u);
            for (s32 k = 0; k < 0x6D; ++k) {
                const u8* u = arr + k * 648;
                u32 f = *reinterpret_cast<const u32*>(u);
                if ((f & 1u) != 0u && (f & 0x40u) == 0u && *reinterpret_cast<const s16*>(u + 8u) >= 0 && (f & 0x10u) != 0u) {
                    found = *reinterpret_cast<const s16*>(u + 8u);
                    break;
                }
            }
        } else {
            const u8* arr = *reinterpret_cast<const u8* const*>(base + 0x1E98u);
            for (s32 k = 0; k < 0x6D; ++k) {
                const u8* e = arr + k * 276;
                s16 idx = *reinterpret_cast<const s16*>(e + 0x60u);
                if (idx >= 0 && entry[idx + 0x38u] != 0u) {
                    found = *reinterpret_cast<const s16*>(e + 0x62u);
                    break;
                }
            }
        }
        btlTalk_Init(base, entry, 0u, found);
        return;
    }
    case 16u:
        ui_func_003cfb78(mgr, entry);
        return;
    case 18u: {
        u32 arg0 = ((*reinterpret_cast<const u32*>(entry) & 0x1080u) == 0u) ? 0x32u : 0u;
        battle_func_0026c120(arg0, entry, 0u, 0u, 1u);
        s32 r = script_vm_func_003c8a78();
        if (r != 0) {
            battle_func_003ddf20(0u, entry, r, -1);
        }
        return;
    }
    case 19u: {
        u32 arg0 = ((*reinterpret_cast<const u32*>(entry) & 0x1080u) == 0u) ? 0x32u : 0u;
        s16 st = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0x14Cu);
        if (st == 6) {
            battle_func_0026c120(0u, entry, 1u, *reinterpret_cast<const u32*>(entry + 0x24u), 1u);
        } else if (st == 0xF) {
            battle_func_0026c120(arg0, entry, 0u, *reinterpret_cast<const u32*>(entry + 0x24u), 1u);
        } else {
            return;
        }
        const u8* e24 = *reinterpret_cast<const u8* const*>(entry + 0x24u);
        func_00229888(mgr, entry, *reinterpret_cast<const s16*>(e24 + 0x62u), 0u, 5u, 5u);
        return;
    }
    case 20u:
        battle_func_003ca6dc(mgr, entry);
        return;
    case 24u: {
        void* sc = *reinterpret_cast<void* const*>(0x00435D48u);
        if (script_vm_func_0027e628(sc) != 0) {
            return;
        }
        u16 st = *reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0x14Cu);
        s16 arg2 = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x20u) + 0x6Eu);
        u32 cmd_id = (st == 0xBu) ? 7u : 3u;
        if (script_vm_func_0027e668(sc, cmd_id, arg2, 0u) != 0) {
            engine_func_0027e5fc(sc);
        }
        return;
    }
    case 28u: {
        script_vm_func_00256bec(mgr, 2u);
        ui_func_00227c48(mgr, entry);
        void* sc = *reinterpret_cast<void* const*>(0x00435D48u);
        if (script_vm_func_0027e628(sc) == 0) {
            engine_func_0027e5fc(sc);
        }
        return;
    }
    case 31u:
        engine_func_003dbd6c(*reinterpret_cast<void* const*>(0x00435D18u));
        return;
    case 32u:
        battle_func_003ca558(mgr, entry);
        return;
    case 33u: {
        bool ready = false;
        if ((*reinterpret_cast<const u32*>(entry) & 0x10000u) != 0u) {
            if (*reinterpret_cast<const s16*>(base + 0x1FC4u) > 0) {
                ready = true;
            }
        } else {
            u32 u0 = **reinterpret_cast<const u32* const*>(entry + 0x20u);
            if ((u0 & 1u) != 0u && (u0 & 0x40u) == 0u) {
                ready = true;
            }
        }
        if (ready) {
            void* sc = *reinterpret_cast<void* const*>(0x00435D48u);
            if (script_vm_func_0027e628(sc) == 0) {
                s16 arg2 = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x20u) + 0x6Eu);
                if (script_vm_func_0027e668(sc, 4u, arg2, 0u) != 0) {
                    engine_func_0027e5fc(sc);
                }
            }
        }
        return;
    }
    case 35u: {
        u32 u0 = **reinterpret_cast<const u32* const*>(entry + 0x20u);
        if ((u0 & 0x10u) == 0u) {
            engine_func_003af3e4(*reinterpret_cast<void* const*>(0x00439CA8u));
        }
        u8* g = *reinterpret_cast<u8* const*>(0x00435D18u);
        func_003da2e8(g);
        engine_func_0022788c(g);
        *reinterpret_cast<u32*>(g + 0x3028u) &= ~0x8000u;
        func_0022a498();
        script_vm_func_0027e094(g);
        script_vm_func_0027e00c(g);
        u8* g2 = *reinterpret_cast<u8* const*>(0x004342C8u);
        *reinterpret_cast<u32*>(g2 + 0x634u) &= ~0x4000u;
        nn_sdk_func_002273ac();
        reinterpret_cast<void (*)()>(0x00394DA8u)();
        return;
    }
    default:
        return;
    }
}

extern "C" s32 ui_func_00229aa8(u8* ctx, u8* entry, s32 idx);
extern "C" void func_0023f640(void* base);
extern "C" void battle_func_003de984(u32 a0, u8* entry, u32 a2);
extern "C" void ui_func_0027e854(u8* item);
extern "C" void func_00250960(void* base);
extern "C" void engine_func_003cf20c(u8* ctx, u8* entry, u32 a2);
extern "C" void battle_func_0022a76c(u32 a0, u8* unit_or_u, u32 a2);
extern "C" void script_vm_func_003c0810(u32 a0);
extern "C" void battle_func_00229bd0(u32 a0, u8* entry, u32 a2, u32 a3, u32 a4);
extern "C" s32 battle_func_003d0040(u8* ctx, u8* entry, s32 val);
extern "C" u8* battle_func_00249b0c(void* base);
extern "C" s32 script_vm_func_00255398(s32 a0, s32 a1);
extern "C" s32 script_vm_func_003c85dc();
extern "C" s32 script_vm_func_003c87f0();
extern "C" u32 script_vm_func_003c8ae0();
extern "C" void battle_func_003d0624(u8* ctx, u8* entry, s32 r6, u32 a3, u8* item, u8* r5_ptr);
extern "C" s32 script_vm_func_003c8aa8();

// DECOMP_FUNC(0x003cb610, 1940)
extern "C" s32 battle_func_003cb610(u8* ctx, u8* entry) {
    if (engine_func_0027e92c(*reinterpret_cast<void* const*>(0x00434290u), entry) > 0) {
        return 0;
    }

    if ((*reinterpret_cast<const u32*>(entry) & 0x1080u) == 0u) {
        for (s32 k = 0; k < 0x6D; ++k) {
            u8* item_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u);
            if ((*reinterpret_cast<const u32*>(item_arr + k * 276 + 0x50u) & 1u) != 0u &&
                ui_func_00229aa8(ctx, entry, k) == 0) {
                u8* u = ui_func_00282b94(*reinterpret_cast<void* const*>(ctx), k);
                if (*reinterpret_cast<const u16*>(u + 0x1C8u) != 0u &&
                    *reinterpret_cast<const u16*>(u + 0x1C6u) == 0u) {
                    void* p48b8 = *reinterpret_cast<void* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x48B8u);
                    if (p48b8 != nullptr &&
                        reinterpret_cast<s32 (*)(void*)>(&script_vm_func_00229a34)(p48b8) != 0) {
                        return 0;
                    }
                    break;
                }
            }
        }
    }

    u32 sb = 0u;
    func_0023f640(*reinterpret_cast<void* const*>(ctx));
    battle_func_003de984(0u, entry, 5u);
    for (s32 k = 0; k < 0x6D; ++k) {
        u8* item_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u);
        u8* item = item_arr + k * 276;
        if (item != nullptr) {
            u32 f = *reinterpret_cast<const u32*>(item + 0x50u);
            if ((f & 1u) != 0u && (f & 2u) != 0u) {
                ui_func_0027e854(item);
            }
        }
    }
    *reinterpret_cast<u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x49E4u) = 0u;
    func_00250960(*reinterpret_cast<void* const*>(ctx));

    if ((*reinterpret_cast<const u32*>(entry) & 0x2000u) != 0u) {
        *reinterpret_cast<u32*>(entry) &= ~0x2000u;
        u32 slot = *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x84u);
        u8* tbl_data = *reinterpret_cast<u8* const*>(0x00434278u + 4u);
        tbl_data[slot * 0x3C7u * 4u + 9u] = 0x14u;
        return 1;
    }

    s32 e24_62 = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x24u) + 0x62u);
    s32 start = (e24_62 < 4) ? 4 : 0;
    s32 end = start + ((e24_62 < 4) ? 0x32 : 4);
    s32 sl = 0;
    for (s32 k = start; k < end; ++k) {
        u8* item_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u);
        if ((*reinterpret_cast<const u32*>(item_arr + k * 276 + 0x50u) & 1u) != 0u &&
            ui_func_00229aa8(ctx, entry, k) == 0) {
            sl = 1;
            break;
        }
    }
    if (*reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x88u) != 0u) {
        sl = 0;
    }

    if ((*reinterpret_cast<const u32*>(entry) & 4u) == 0u) {
        if (sl != 0) {
            engine_func_003cf20c(ctx, entry, 0u);
        }
        u8 sp_flags[4] = {0u, 0u, 0u, 0u};
        u32 sp8 = 0u;
        for (s32 k = 0; k < 0x6D; ++k) {
            u8* item_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u);
            u8* item = item_arr + k * 276;
            if ((*reinterpret_cast<const u32*>(item + 0x50u) & 1u) != 0u &&
                ui_func_00229aa8(ctx, entry, k) == 0) {
                u8* u = ui_func_00282b94(*reinterpret_cast<void* const*>(ctx), k);
                u8* ucc = u + 0xCCu;
                if (*reinterpret_cast<const u16*>(ucc + 0xFEu) != 0u) {
                    battle_func_00246ea4(0u, reinterpret_cast<u32>(entry), item, 0x10u);
                    *reinterpret_cast<u16*>(ucc + 0xFEu) = 0u;
                    *reinterpret_cast<u16*>(ucc + 0xFCu) &= ~0x10u;
                } else if (*reinterpret_cast<const u16*>(ucc + 0xFCu) != 0u &&
                           *reinterpret_cast<const u16*>(ucc + 0xFAu) == 0u) {
                    if (sl != 0) {
                        battle_func_00246f90(0u, reinterpret_cast<u32>(entry), item, 0x10u, 0u);
                        battle_func_0022a76c(0x19u, u, 1u);
                        *reinterpret_cast<u16*>(ucc + 0xFCu) = 0u;
                        sb = 1u;
                        if ((*reinterpret_cast<const u32*>(u) & 0xAu) != 0u) {
                            sp8 = 1u;
                            u32 idx6e = static_cast<u32>(*reinterpret_cast<const s16*>(u + 0x6Eu));
                            if (idx6e < 4u) {
                                sp_flags[idx6e] = 1u;
                            }
                        }
                    }
                } else if ((*reinterpret_cast<const u16*>(ucc + 0xFAu) & 0x10u) != 0u) {
                    u32 idx6e = static_cast<u32>(*reinterpret_cast<const s16*>(u + 0x6Eu));
                    if (idx6e < 4u) {
                        sp_flags[idx6e] = 1u;
                    }
                }
            }
        }
        if (sp8 != 0u && sp_flags[0] != 0u && sp_flags[1] != 0u && sp_flags[2] != 0u && sp_flags[3] != 0u) {
            script_vm_func_003c0810(0x19u);
            battle_func_00229bd0(0u, entry, 0u, 0x21u, 0u);
        }
        if (sb == 0u) {
            u8* slot_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC0u);
            s32 cnt = 0;
            for (s32 k = 0; k < 4; ++k) {
                u8* unit = slot_arr + k * 648;
                u32 u0 = *reinterpret_cast<const u32*>(unit);
                if ((u0 & 1u) != 0u && (u0 & 0x40u) == 0u &&
                    (*reinterpret_cast<const u16*>(unit + 0x1C6u) & 0x10u) != 0u) {
                    ++cnt;
                }
            }
            if (cnt == 4) {
                sb = 1u;
            }
        }
    }

    s32 e24_62b = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x24u) + 0x62u);
    if (ui_func_00229aa8(ctx, entry, e24_62b) == 0 &&
        (*reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0xFAu) & 0x20u) != 0u) {
        s32 start2 = (e24_62b < 4) ? 4 : 0;
        s32 end2 = start2 + ((e24_62b < 4) ? 0x32 : 4);
        bool found2 = false;
        for (s32 k = start2; k < end2; ++k) {
            u8* item_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u);
            if ((*reinterpret_cast<const u32*>(item_arr + k * 276 + 0x50u) & 1u) != 0u &&
                ui_func_00229aa8(ctx, entry, k) == 0) {
                found2 = true;
                break;
            }
        }
        if (found2 &&
            *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x88u) == 0u &&
            (**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x20000040u) == 0u &&
            (*reinterpret_cast<const u32*>(entry) & 4u) == 0u) {
            s32 ea = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0xEAu);
            s32 val = ea / 8;
            if (val > 0x64) {
                val = static_cast<s32>(script_vm_func_0023ec3c(0xFu)) + 0x64;
            }
            if (battle_func_003d0040(ctx, entry, val) != 0) {
                *reinterpret_cast<u32*>(entry) |= 0x10000u;
            }
            sb = 1u;
        }
    }

    for (s32 k = 0; k < 0x6D; ++k) {
        u8* slot_arr = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC0u);
        u8* unit = slot_arr + k * 648;
        u32 u0 = *reinterpret_cast<const u32*>(unit);
        if ((u0 & 1u) != 0u && (u0 & 0x40u) == 0u &&
            (*reinterpret_cast<const u16*>(unit + 0x1C6u) & 0x400u) != 0u) {
            battle_func_0022a76c(0x16u, unit, 1u);
            battle_func_002465c0(0u, entry, unit);
            sb = 1u;
        }
    }

    bool set_1e = false;
    u8* r5_ptr = battle_func_00249b0c(*reinterpret_cast<void* const*>(ctx));
    if (r5_ptr != nullptr) {
        s32 idx8 = *reinterpret_cast<const s16*>(r5_ptr + 8);
        u8* item8 = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1E98u) + idx8 * 276;
        s32 r6 = script_vm_func_00255398(0, 2);
        if (script_vm_func_003c85dc() != 0 && r6 > 0) {
            s32 r2 = script_vm_func_003c87f0();
            if (r2 != 0) {
                battle_func_003ddf20(5u, entry, r2, 0xCu);
            }
            set_1e = true;
        } else {
            s32 r6b = script_vm_func_003c881c();
            u32 slb = script_vm_func_003c8ae0();
            s32 e24_62c = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x24u) + 0x62u);
            u32 lim = static_cast<u32>(script_vm_func_00255398(e24_62c, 0x1D));
            if (r6b != 0 && slb <= lim) {
                u32 v = script_vm_func_00245e2c(0x1D);
                script_vm_func_002553c0(e24_62c, 0x1D, v);
                battle_func_003d0624(ctx, entry, r6b, 0x19u, item8, r5_ptr);
                s32 r2 = script_vm_func_003c8aa8();
                if (r2 != 0) {
                    battle_func_003ddf20(5u, entry, r2, -1);
                }
                set_1e = true;
            }
        }
    }

    if (set_1e || sb != 0u) {
        u32 slot = *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x84u);
        u8* tbl_data = *reinterpret_cast<u8* const*>(0x00434278u + 4u);
        tbl_data[slot * 0x3C7u * 4u + 9u] = 0x1Eu;
    } else {
        script_vm_func_002298e8(ctx, entry);
    }
    return 1;
}

extern "C" void ui_func_00144eac();
extern "C" void engine_func_00144ce0(u32 ch);
extern "C" void engine_func_00144ab8();
extern "C" void engine_func_00144f98(u32 a0, u32 a1);
extern "C" void engine_func_0014540c(u8* st);
extern "C" void engine_func_00144e60(u32 a0);
extern "C" s32 engine_func_002ae6b0(u32 ch);

namespace {

inline u16 read_text_code_002b3398(const u8* st, s32 idx) {
    const u8* buf = *reinterpret_cast<const u8* const*>(st);
    return *reinterpret_cast<const u16*>(buf + idx * 32);
}

inline void flush_text_seg_002b3398(const u8* st) {
    if ((*reinterpret_cast<const u32*>(st + 0x34u) & 0x300u) != 0u) {
        ui_func_00144eac();
        s32 start = *reinterpret_cast<const s32*>(st + 0x0Cu);
        s32 len = *reinterpret_cast<const s32*>(st + 0x10u);
        for (s32 i = start; i < start + len; ++i) {
            engine_func_00144ce0(read_text_code_002b3398(st, i));
        }
        if ((*reinterpret_cast<const u32*>(st + 0x34u) & 0x200u) != 0u) {
            engine_func_00144e60(1u);
        }
        engine_func_00144ab8();
    }
}

inline void emit_tag_f813_002b3398(u8* st) {
    s32 p = *reinterpret_cast<const s32*>(st + 0x08u);
    s32 l = *reinterpret_cast<const s32*>(st + 0x10u);
    u16 c1 = read_text_code_002b3398(st, p + 1);
    u16 c2 = read_text_code_002b3398(st, p + 2);
    u16 c3 = read_text_code_002b3398(st, p + 3);
    u16 c4 = read_text_code_002b3398(st, p + 4);
    *reinterpret_cast<s32*>(st + 0x08u) = p + 4;
    *reinterpret_cast<s32*>(st + 0x10u) = l + 4;
    u32 w0 = static_cast<u32>(c1) | (static_cast<u32>(c2) << 16);
    u32 w1 = static_cast<u32>(c3) | (static_cast<u32>(c4) << 16);
    void (*cb)(u32, u32) = *reinterpret_cast<void (*const*)(u32, u32)>(0x00464D48u + 0x14u);
    if (cb != nullptr) {
        cb(w0, w1);
    }
    if ((*reinterpret_cast<const u32*>(st + 0x34u) & 0x100u) != 0u) {
        engine_func_00144f98(w0, w1);
    }
}

} // namespace

// DECOMP_FUNC(0x002b3398, 1948)
extern "C" s32 engine_func_002b3398(u8* st) {
    u16 ch = read_text_code_002b3398(st, *reinterpret_cast<const s32*>(st + 0x08u));
    if (ch == 0xFFFFu) {
        st[0x44] = 2u;
        *reinterpret_cast<u32*>(st + 0x30u) = 0u;
        flush_text_seg_002b3398(st);
        return 1;
    }

    const u16* tag_codes = reinterpret_cast<const u16*>(0x004DEF18u);
    void* const* tag_cbs = reinterpret_cast<void* const*>(0x004DAEE8u);
    const u32* tag_arities = reinterpret_cast<const u32*>(0x004DEF28u);

    if (*reinterpret_cast<const s32*>(st + 0x10u) == 0) {
        bool skip_scan = false;
        if (ch == 0xF812u) {
            do {
                *reinterpret_cast<s32*>(st + 0x08u) += 1;
                *reinterpret_cast<s32*>(st + 0x10u) += 1;
                ch = read_text_code_002b3398(st, *reinterpret_cast<const s32*>(st + 0x08u));
            } while (ch != 0u);
        } else if (ch == 0xF813u) {
            emit_tag_f813_002b3398(st);
            skip_scan = true;
        }
        if (!skip_scan) {
            for (s32 i = 0; i < 8; ++i) {
                if (tag_cbs[i] != nullptr && tag_codes[i] == ch) {
                    engine_func_0014540c(st);
                    break;
                }
            }
        }
    }

    s32 pos = *reinterpret_cast<s32*>(st + 0x08u) + 1;
    s32 len = *reinterpret_cast<s32*>(st + 0x10u) + 1;
    *reinterpret_cast<s32*>(st + 0x08u) = pos;
    *reinterpret_cast<s32*>(st + 0x10u) = len;
    u16 cur = read_text_code_002b3398(st, pos);
    if (cur == 0xFFFFu) {
        st[0x44] = 2u;
        *reinterpret_cast<u32*>(st + 0x30u) = 0u;
        flush_text_seg_002b3398(st);
        return 1;
    }

    if (engine_func_002ae6b0(cur) == 0) {
        return 0;
    }

    s32 ret = 0;
    for (;;) {
        s32 match = -1;
        for (s32 i = 0; i < 8; ++i) {
            if (tag_cbs[i] != nullptr && tag_codes[i] == cur) {
                match = i;
                break;
            }
        }
        if (match >= 0) {
            s32 p = *reinterpret_cast<const s32*>(st + 0x08u);
            s32 l = *reinterpret_cast<const s32*>(st + 0x10u);
            u32 arity = tag_arities[match];
            if (arity == 1u) {
                *reinterpret_cast<s32*>(st + 0x08u) = p + 1;
                *reinterpret_cast<s32*>(st + 0x10u) = l + 1;
                u16 a0 = read_text_code_002b3398(st, p + 1);
                reinterpret_cast<void (*)(u32)>(tag_cbs[match])(a0);
            } else if (arity == 2u) {
                *reinterpret_cast<s32*>(st + 0x08u) = p + 2;
                *reinterpret_cast<s32*>(st + 0x10u) = l + 2;
                u16 a0 = read_text_code_002b3398(st, p + 1);
                u16 a1 = read_text_code_002b3398(st, p + 2);
                reinterpret_cast<void (*)(u32, u32)>(tag_cbs[match])(a0, a1);
            } else if (arity == 3u) {
                *reinterpret_cast<s32*>(st + 0x08u) = p + 3;
                *reinterpret_cast<s32*>(st + 0x10u) = l + 3;
                u16 a0 = read_text_code_002b3398(st, p + 1);
                u16 a1 = read_text_code_002b3398(st, p + 2);
                u16 a2 = read_text_code_002b3398(st, p + 3);
                reinterpret_cast<void (*)(u32, u32, u32)>(tag_cbs[match])(a0, a1, a2);
            } else if (arity == 4u) {
                *reinterpret_cast<s32*>(st + 0x08u) = p + 4;
                *reinterpret_cast<s32*>(st + 0x10u) = l + 4;
                u16 a0 = read_text_code_002b3398(st, p + 1);
                u16 a1 = read_text_code_002b3398(st, p + 2);
                u16 a2 = read_text_code_002b3398(st, p + 3);
                u16 a3 = read_text_code_002b3398(st, p + 4);
                reinterpret_cast<void (*)(u32, u32, u32, u32)>(tag_cbs[match])(a0, a1, a2, a3);
            }
        } else if (cur == 0xF813u) {
            emit_tag_f813_002b3398(st);
        } else if (cur == 0xF802u) {
            st[0x44] = 2u;
            ret = 1;
            *reinterpret_cast<u32*>(st + 0x30u) = 0u;
        } else if (cur == 0xF804u) {
            *reinterpret_cast<s32*>(st + 0x08u) += 1;
            *reinterpret_cast<s32*>(st + 0x10u) += 1;
        } else if (cur == 0xF805u) {
            s32 p = *reinterpret_cast<const s32*>(st + 0x08u) + 1;
            *reinterpret_cast<s32*>(st + 0x08u) = p;
            *reinterpret_cast<s32*>(st + 0x10u) += 1;
            st[0x44] = 4u;
            *reinterpret_cast<u32*>(st + 0x28u) = 0u;
            *reinterpret_cast<u32*>(st + 0x2Cu) = read_text_code_002b3398(st, p);
            return 1;
        } else if (cur == 0xF806u) {
            st[0x44] = 3u;
            return 1;
        } else if (cur == 0xF812u) {
            u16 c;
            do {
                *reinterpret_cast<s32*>(st + 0x08u) += 1;
                *reinterpret_cast<s32*>(st + 0x10u) += 1;
                c = read_text_code_002b3398(st, *reinterpret_cast<const s32*>(st + 0x08u));
            } while (c != 0u);
        } else if (cur == 0xF814u) {
            *reinterpret_cast<s32*>(st + 0x08u) += 2;
            *reinterpret_cast<s32*>(st + 0x10u) += 2;
        } else if (cur == 0xF817u) {
            for (;;) {
                *reinterpret_cast<s32*>(st + 0x08u) += 1;
                *reinterpret_cast<s32*>(st + 0x10u) += 1;
                u16 c = read_text_code_002b3398(st, *reinterpret_cast<const s32*>(st + 0x08u));
                if (engine_func_002ae6b0(c) != 0 && c == 0xF818u) {
                    break;
                }
            }
        } else if (cur == 0xF819u || cur == 0xF81Au) {
            *reinterpret_cast<s32*>(st + 0x08u) += 1;
            *reinterpret_cast<s32*>(st + 0x10u) += 1;
        }

        s32 next_p = *reinterpret_cast<const s32*>(st + 0x08u) + 1;
        *reinterpret_cast<s32*>(st + 0x08u) = next_p;
        *reinterpret_cast<s32*>(st + 0x10u) += 1;
        cur = read_text_code_002b3398(st, next_p);
        if (ret != 0) {
            flush_text_seg_002b3398(st);
            return ret;
        }
        if (engine_func_002ae6b0(cur) == 0) {
            return 0;
        }
    }
}

extern "C" s32 camp_func_0026ace0();
extern "C" u8* camp_func_002890d0(u16 item_id);
extern "C" const char* engine_func_002bcff0(u8* obj);
extern "C" s32 camp_func_00298ae4(u8* obj, s32 a1);
extern "C" s32 camp_func_0028d498(u8* obj);
extern "C" void camp_func_002b6f74(s16 obj_lo, s32 x, s32 y, u32 a3, u32 a4, u32 a5);

// DECOMP_FUNC(0x001f3870, 1956)
extern "C" void camp_func_001f3870(s32 x, s32 y, u32 a1) {
    static const char kNewRegSjis[] =
        "\x82\x6D\x82\x85\x82\x97\x81\x40\x82\x92\x82\x85\x82\x87\x82\x89"
        "\x82\x93\x82\x94\x82\x92\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E"
        "\x81\x40\x82\x90\x82\x8F\x82\x93\x82\x93\x82\x89\x82\x82\x82\x8C"
        "\x82\x85\x81\x49";

    u8* g = *reinterpret_cast<u8* const*>(0x0043DA90u);
    u8* list = g + 0x240u;
    char buf[64];

    func_002bf558(2u, 0x1Du, 0xBu, x, y, 0x65u);
    ui_func_002bf460(2u, 0x1Du, 0x44Eu, x, y, 0x6Au);

    for (s32 k = 0; k < 8; ++k) {
        if (camp_func_0026ace0() <= k) {
            ui_func_002bf460(2u, 0x1Du, 0x5A8u + static_cast<u32>(k), x, y, 0x6Au);
            continue;
        }
        s32 base_idx = camp_func_0029f260(list);
        u16 item_id = *reinterpret_cast<const u16*>(g + (base_idx + k) * 2 + 0x1DB4u);
        const u8* lay = camp_func_002bf6d0(0x1Du, 0x40Du + static_cast<u32>(k));
        s32 lx = *reinterpret_cast<const s16*>(lay + 8);
        s32 ly = *reinterpret_cast<const s16*>(lay + 10);

        ui_func_002bf460(2u, 0x1Du, 0x44Fu, x + lx, y + ly, 0x6Au);
        ui_func_002bf460(2u, 0x1Du, 0x450u, x + lx, y + ly, 0x6Au);
        ui_func_002bf460(2u, 0x1Du, 0x451u, x + lx, y + ly, 0x6Au);
        ui_func_002bf460(2u, 0x1Du, 0x452u, x + lx, y + ly, 0x6Fu);

        u8* obj = (item_id != 0u) ? camp_func_002890d0(item_id) : nullptr;
        if (obj == nullptr) {
            const u8* l0 = camp_func_002bf6d0(0x1Du, 0x454u);
            ui_func_002be7fc(reinterpret_cast<u8*>(buf), kNewRegSjis, 0u, 0u);
            ui_func_002be77c(
                2u,
                0x5A5A5AFFu,
                buf,
                static_cast<f32>(x + lx + *reinterpret_cast<const s16*>(l0 + 8)),
                static_cast<f32>(y + ly + *reinterpret_cast<const s16*>(l0 + 10)),
                0.55f,
                0.0f,
                1.0f);
            const u8* l1 = camp_func_002bf6d0(0x1Du, 0x45Cu);
            ui_func_002be7fc(reinterpret_cast<u8*>(buf), "---", 0u, 0u);
            engine_func_002be16c(
                0u,
                x + lx + *reinterpret_cast<const s16*>(l1 + 8),
                y + ly + *reinterpret_cast<const s16*>(l1 + 10),
                1u,
                8u,
                0x6Fu,
                buf,
                0);
            continue;
        }

        const u8* l0 = camp_func_002bf6d0(0x1Du, 0x454u);
        const char* name = engine_func_002bcff0(obj);
        if (name != nullptr) {
            u32 color = (camp_func_00298ae4(obj, -1) != 0 &&
                         camp_func_0028d498(obj) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))
                            ? 0xFFu
                            : 0x5A5A5AFFu;
            ui_func_002be77c(
                2u,
                color,
                name,
                static_cast<f32>(x + lx + *reinterpret_cast<const s16*>(l0 + 8)),
                static_cast<f32>(y + ly + *reinterpret_cast<const s16*>(l0 + 10)),
                0.55f,
                0.0f,
                1.0f);
        }
        const u8* l1 = camp_func_002bf6d0(0x1Du, 0x45Cu);
        s32 lv = camp_func_0028d498(obj);
        ui_func_002be7fc(reinterpret_cast<u8*>(buf), "%d", static_cast<u32>(lv), 0u);
        engine_func_002be16c(
            0u,
            x + lx + *reinterpret_cast<const s16*>(l1 + 8),
            y + ly + *reinterpret_cast<const s16*>(l1 + 10),
            1u,
            8u,
            0x6Fu,
            buf,
            0);
        const u8* l2 = camp_func_002bf6d0(0x1Du, 0x453u);
        camp_func_002b6f74(
            static_cast<s16>(static_cast<u16>(reinterpret_cast<uintptr_t>(obj))),
            x + lx + *reinterpret_cast<const s16*>(l2 + 8),
            y + ly + *reinterpret_cast<const s16*>(l2 + 10),
            0x6Fu,
            0u,
            0u);
    }

    ui_func_0028fb14(list, x, y, 1u);
    if (a1 == 0u) {
        return;
    }

    s32 base_idx = camp_func_0029f260(list);
    s32 cur = camp_func_0029f248(list);
    u16 cur_item = *reinterpret_cast<const u16*>(g + (base_idx + cur) * 2 + 0x1DB4u);
    const u8* cl = camp_func_002bf6d0(0x1Du, 0x42Eu + static_cast<u32>(cur));
    s32 cx = *reinterpret_cast<const s16*>(cl + 8);
    s32 cy = *reinterpret_cast<const s16*>(cl + 10);
    s32 val_e0c = *reinterpret_cast<const s16*>(g + cur * 2 + 0xE0Cu);
    reinterpret_cast<void (*)(s32, s32, s32)>(&ui_func_0028f938)(x + cx, y + cy, val_e0c);

    u8* obj2 = (cur_item != 0u) ? camp_func_002890d0(cur_item) : nullptr;
    if (obj2 != nullptr) {
        const u8* l460 = camp_func_002bf6d0(0x1Du, 0x460u);
        const char* name2 = engine_func_002bcff0(obj2);
        if (name2 != nullptr) {
            u32 color2 = (camp_func_00298ae4(obj2, -1) != 0 &&
                          camp_func_0028d498(obj2) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))
                             ? 0xFFFFFFFFu
                             : 0x5A5A5AFFu;
            ui_func_002be77c(
                3u,
                color2,
                name2,
                static_cast<f32>(x + cx + *reinterpret_cast<const s16*>(l460 + 8)),
                static_cast<f32>(y + cy + *reinterpret_cast<const s16*>(l460 + 10)),
                0.5f,
                0.0f,
                1.0f);
        }
        ui_func_002bf460(2u, 0x1Du, 0x45Eu, x + cx, y + cy, 0x83u);
        const u8* l468 = camp_func_002bf6d0(0x1Du, 0x468u);
        ui_func_002be7fc(reinterpret_cast<u8*>(buf), "%d", static_cast<u32>(camp_func_0028d498(obj2)), 0u);
        engine_func_002be16c(
            0u,
            x + cx + *reinterpret_cast<const s16*>(l468 + 8),
            y + cy + *reinterpret_cast<const s16*>(l468 + 10),
            1u,
            8u,
            0x83u,
            buf,
            0);
        ui_func_002bf460(2u, 0x1Du, 0x45Du, x + cx, y + cy, 0x83u);
        const u8* l45f = camp_func_002bf6d0(0x1Du, 0x45Fu);
        camp_func_002b6f74(
            static_cast<s16>(static_cast<u16>(reinterpret_cast<uintptr_t>(obj2))),
            x + cx + *reinterpret_cast<const s16*>(l45f + 8),
            y + cy + *reinterpret_cast<const s16*>(l45f + 10),
            0x88u,
            0u,
            0u);
    } else {
        const u8* l460 = camp_func_002bf6d0(0x1Du, 0x460u);
        ui_func_002be7fc(reinterpret_cast<u8*>(buf), kNewRegSjis, 0u, 0u);
        ui_func_002be77c(
            3u,
            0x5A5A5AFFu,
            buf,
            static_cast<f32>(x + cx + *reinterpret_cast<const s16*>(l460 + 8)),
            static_cast<f32>(y + cy + *reinterpret_cast<const s16*>(l460 + 10)),
            0.5f,
            0.0f,
            1.0f);
        ui_func_002bf460(2u, 0x1Du, 0x45Eu, x + cx, y + cy, 0x83u);
        const u8* l468 = camp_func_002bf6d0(0x1Du, 0x468u);
        ui_func_002be7fc(reinterpret_cast<u8*>(buf), "---", 0u, 0u);
        engine_func_002be16c(
            0u,
            x + cx + *reinterpret_cast<const s16*>(l468 + 8),
            y + cy + *reinterpret_cast<const s16*>(l468 + 10),
            1u,
            8u,
            0x83u,
            buf,
            0);
    }
}

extern "C" s32 func_0037bdf4(u8* self, u16* out0, u16* out1, u32 cur_frame, u32 channels);
extern "C" u32 func_0037bfc4(u32 pos, u8 mode);
extern "C" void engine_func_002a4db0(u8* dst, u32 size);
extern "C" void func_0037c36c(u8* bf2_entry, u8* a92_entry, u32 sp4, const u8* src);

// DECOMP_FUNC(0x0037cc10, 1980)
extern "C" s32 ui_func_0037cc10(u8* self, u8* out_info, u8** dst_bufs, u32 val_18, u32 arg4) {
    typedef s32 (*StreamReadFn)(void*, void*, u32);
    typedef void (*StreamSeekFn)(void*, u32, u32);
    typedef u32 (*StreamTellFn)(void*);
    typedef s32 (*NextSegFn)(u32*, u32);

    u32 sp3c = 0u;
    u32 sp30 = 0u;
    u32 sp38 = 0u;

    u8* fmt_info = *reinterpret_cast<u8* const*>(self + 0x18u);
    void* stream = *reinterpret_cast<void* const*>(self + 0x14u);
    void* const* vtbl = *reinterpret_cast<void* const* const*>(stream);
    StreamReadFn stream_read = reinterpret_cast<StreamReadFn>(vtbl[0x24u / 4u]);
    StreamSeekFn stream_seek = reinterpret_cast<StreamSeekFn>(vtbl[0x40u / 4u]);
    StreamTellFn stream_tell = reinterpret_cast<StreamTellFn>(vtbl[0x54u / 4u]);
    u32 channels = *reinterpret_cast<const u32*>(self + 0x20u);

    auto advance_segment = [&](u32* out_cur_frame) -> bool {
        if (fmt_info[8] != 0u) {
            u32 loop_start = *reinterpret_cast<const u32*>(fmt_info + 0x0Cu);
            *reinterpret_cast<u32*>(self + 0x58u) = loop_start;
            *reinterpret_cast<u32*>(self + 0x5Cu) = *reinterpret_cast<const u32*>(fmt_info + 0x10u);
            *reinterpret_cast<u32*>(self + 0x54u) = loop_start;
            return true;
        }
        NextSegFn next_cb = *reinterpret_cast<const NextSegFn*>(self + 0xC24u);
        if (next_cb != nullptr) {
            u32 tmp = *reinterpret_cast<const u32*>(self + 0x50u);
            if (next_cb(&tmp, *reinterpret_cast<const u32*>(self + 0xC28u)) != 0) {
                *reinterpret_cast<u32*>(self + 0x50u) = tmp;
                *reinterpret_cast<u32*>(self + 0x5Cu) = *reinterpret_cast<const u32*>(fmt_info + 0x10u);
                *reinterpret_cast<u32*>(self + 0x58u) = 0u;
                *reinterpret_cast<u32*>(self + 0x54u) = 0u;
                (void)out_cur_frame;
                return true;
            }
        }
        *reinterpret_cast<u32*>(self + 0x54u) = *reinterpret_cast<const u32*>(self + 0x5Cu);
        self[0x4D] = 1u;
        return false;
    };

    if (arg4 != 0u) {
        if (self[0xA90] == 3u) {
            arg4 = (arg4 / 14u) * 14u;
        }
        u32 rem = arg4;
        while (*reinterpret_cast<const u32*>(self + 0x54u) + rem >=
               *reinterpret_cast<const u32*>(self + 0x5Cu)) {
            rem -= *reinterpret_cast<const u32*>(self + 0x5Cu) -
                   *reinterpret_cast<const u32*>(self + 0x54u);
            if (!advance_segment(nullptr)) {
                *reinterpret_cast<u32*>(out_info + 0x20u) = 0u;
                return 1;
            }
            sp38 += 1u;
        }
        *reinterpret_cast<u32*>(self + 0x54u) += rem;
        u32 cur_frame = ui_func_002c6c10(
            *reinterpret_cast<const u32*>(self + 0x54u),
            *reinterpret_cast<const u32*>(fmt_info + 0x14u));
        *reinterpret_cast<u32*>(self + 0x34u) = cur_frame;
        u32 seek_off = cur_frame * (*reinterpret_cast<const u32*>(fmt_info + 0x18u) * channels) +
                       *reinterpret_cast<const u32*>(self + 0x40u);
        stream_seek(stream, seek_off, 0u);
        if (self[0xA90] == 3u) {
            sp30 = 1u;
        }
    }

    u32 sl = 0u;
    u32 sp2c = 0u;
    u32 sp40 = *reinterpret_cast<const u32*>(self + 0x54u);
    u32 r6 = 1u;

    for (;;) {
        u32 cur_frame = *reinterpret_cast<const u32*>(self + 0x34u);
        u32 next_frame = *reinterpret_cast<const u32*>(self + 0x38u);
        u32 r5 = (cur_frame == next_frame)
                     ? *reinterpret_cast<const u32*>(fmt_info + 0x20u)
                     : *reinterpret_cast<const u32*>(fmt_info + 0x14u);
        u32 sb = (cur_frame == next_frame)
                     ? *reinterpret_cast<const u32*>(fmt_info + 0x1Cu)
                     : *reinterpret_cast<const u32*>(fmt_info + 0x18u);

        u64 divmod = reinterpret_cast<u64 (*)(u32, u32)>(&ui_func_002c6c10)(
            *reinterpret_cast<const u32*>(self + 0x54u),
            *reinterpret_cast<const u32*>(fmt_info + 0x14u));
        u32 sp4 = static_cast<u32>(divmod >> 32);
        u32 r8 = (self[0xA90] == 3u) ? (sp4 / 14u) * 14u : sp4;

        if (r6 != 0u) {
            sp3c = sp4 - r8;
            if (sp30 != 0u) {
                u32 tell_pos = stream_tell(stream);
                u16 sp48[8];
                u16 sp58[8];
                if (func_0037bdf4(self, sp48, sp58, cur_frame, channels) == 0) {
                    return 0;
                }
                stream_seek(stream, tell_pos, 0u);
                for (u32 k = 0u; k < channels; ++k) {
                    *reinterpret_cast<u16*>(self + 0xBF4u + k * 6u) = sp48[k];
                    *reinterpret_cast<u16*>(self + 0xBF6u + k * 6u) = sp58[k];
                }
            }
        }

        u32 fp = func_0037bfc4(r8, self[0xA90]);
        u32 sp0 = sb - fp;
        u32 sp20 = r5 - sp4;

        if (channels > 0u) {
            u32 sp44 = sp30 & r6;
            for (u32 r4 = 0u; r4 < channels;) {
                if ((*reinterpret_cast<u8* const*>(self + 0x10u))[0x52] != 0u) {
                    return 0;
                }
                u32 r8_cnt = (r4 + 2u <= channels) ? 2u : (channels - r4);
                u32 read_sz = sb * r8_cnt;
                u8* tmp_buf = reinterpret_cast<u8*>(0x004EB380u);
                if (stream_read(stream, tmp_buf, read_sz) != static_cast<s32>(read_sz)) {
                    return 0;
                }
                for (u32 i = 0u; i < r8_cnt; ++i, ++r4) {
                    const u8* src = tmp_buf + sb * i;
                    engine_func_002c5ff4(dst_bufs[r4] + sl, src + fp, sp0);
                    engine_func_002a4db0(dst_bufs[r4] + sl, sp0);
                    if (sp44 != 0u) {
                        u8* bf2 = self + 0xBF2u + r4 * 6u;
                        *reinterpret_cast<u16*>(bf2) = src[0];
                        func_0037c36c(bf2, self + 0xA92u + r4 * 44u, sp4, src);
                    }
                }
            }
        }

        sp2c += sp20;
        *reinterpret_cast<u32*>(self + 0x54u) += sp20;
        *reinterpret_cast<u32*>(self + 0x34u) += 1u;
        sl += sp0;

        if (*reinterpret_cast<const u32*>(self + 0x54u) ==
            *reinterpret_cast<const u32*>(self + 0x5Cu)) {
            if (advance_segment(nullptr)) {
                sp38 += 1u;
                u32 new_frame = ui_func_002c6c10(
                    *reinterpret_cast<const u32*>(self + 0x54u),
                    *reinterpret_cast<const u32*>(fmt_info + 0x14u));
                *reinterpret_cast<u32*>(self + 0x34u) = new_frame;
                u32 seek_off = new_frame * (*reinterpret_cast<const u32*>(fmt_info + 0x18u) * channels) +
                               *reinterpret_cast<const u32*>(self + 0x40u);
                stream_seek(stream, seek_off, 0u);
            }
            break;
        }
        r6 = 0u;
        if (sp2c != 0u) {
            break;
        }
    }

    u8** out_ptrs = reinterpret_cast<u8**>(out_info + 0x24u);
    if (self[0xA90] != 3u) {
        for (u32 i = 0u; i < channels; ++i) {
            out_ptrs[i] = nullptr;
        }
    } else if (sp40 == 0u) {
        for (u32 i = 0u; i < channels; ++i) {
            out_ptrs[i] = self + 0xAB2u + i * 44u;
        }
    } else if (fmt_info[8] != 0u && *reinterpret_cast<const u32*>(fmt_info + 0x0Cu) == sp40) {
        for (u32 i = 0u; i < channels; ++i) {
            out_ptrs[i] = self + 0xAB8u + i * 44u;
        }
    } else if (arg4 != 0u) {
        for (u32 i = 0u; i < channels; ++i) {
            out_ptrs[i] = self + 0xBF2u + i * 6u;
        }
    } else {
        for (u32 i = 0u; i < channels; ++i) {
            out_ptrs[i] = nullptr;
        }
    }

    *reinterpret_cast<u32*>(out_info + 0x18u) = val_18;
    *reinterpret_cast<u32*>(out_info + 0x20u) = sp2c;
    *reinterpret_cast<u32*>(out_info + 0x1Cu) = sp40;
    *reinterpret_cast<u32*>(out_info + 0x44u) = sp3c;
    *reinterpret_cast<u32*>(out_info + 0x48u) = sp38;
    out_info[0x4C] = self[0x4D];
    return 1;
}

extern "C" f32 func_002333ac();
extern "C" void ui_func_002c5f58(void* dst, const void* src, u32 a2, u32 a3);
extern "C" s32 func_002107b4();
extern "C" u32 func_002cc17c();
extern "C" s32 func_002ebdf0();
extern "C" void func_002cc19c(u32 a0);
extern "C" void func_00233354();
extern "C" s32 ui_func_002a8d68(u8* r7, u8* r4, u32 a0);
extern "C" void func_002a8cfc(void* quad, f32 angle, f32 x, f32 y);
extern "C" s32 func_002cc18c();
extern "C" s32 func_002ebe00();
extern "C" f32 ui_func_002b740c(f32 a);
extern "C" f32 ui_func_002b73a4(f32 a);
extern "C" void func_002b7a10(const void* c0, const void* c1, const void* c2, const void* c3,
                              f32 x, f32 y, f32 w, f32 h, f32 alpha);

// DECOMP_FUNC(0x00393a00, 1984)
extern "C" s32 ui_func_00393a00(u32 a0, u8* r7, u8* r4) {
    u8* r5 = *reinterpret_cast<u8* const*>(r7 + 0x0Cu);
    f32 alpha_cur = func_002333ac();

    f32 sp60[16];
    f32 sp20[16];
    ui_func_002c5f58(sp60, reinterpret_cast<const void*>(0x0014144Cu), 0x10u, 4u);
    ui_func_002c5f58(sp20, reinterpret_cast<const void*>(0x0014144Cu), 0x10u, 4u);
    u32 sp10 = 0u;

    if (func_002107b4() != 0) {
        s32 v = *reinterpret_cast<const s32*>(r4 + 0x0Cu) + static_cast<s32>(r7[0x10]);
        if (v >= 0x100) {
            v = 0xFF;
        }
        *reinterpret_cast<s32*>(r4 + 0x0Cu) = v;
    }

    const u8* g4d4680 = reinterpret_cast<const u8*>(0x004D4680u);
    for (s32 i = 0; i < 4; ++i) {
        sp60[i * 4 + 0] = 0.0f;
        sp60[i * 4 + 1] = 0.0f;
        sp60[i * 4 + 2] = 0.0f;
        sp60[i * 4 + 3] = alpha_cur;

        const u8* row = g4d4680 + i * 16;
        sp20[i * 4 + 0] = *reinterpret_cast<const f32*>(row + 0x2Cu);
        sp20[i * 4 + 1] = *reinterpret_cast<const f32*>(row + 0x30u);
        sp20[i * 4 + 2] = *reinterpret_cast<const f32*>(row + 0x34u);
        sp20[i * 4 + 3] = *reinterpret_cast<const f32*>(row + 0x38u);
    }

    u32 sp_c0 = func_002cc17c();
    u32 r6 = 0u;
    u32 r8 = 0u;
    u32 sb = 0u;
    f32 s17 = 0.0f;

    if (r5 != nullptr) {
        u8 r5c = r5[0x0C];
        u32 r4_0 = *reinterpret_cast<const u32*>(r4);
        if (((r5c & 2u) != 0u && (r4_0 & 8u) == 0u) ||
            ((r5c & 4u) != 0u && (r4_0 & 4u) == 0u)) {
            s17 = alpha_cur;
            f32 s0 = *reinterpret_cast<const f32*>(r5 + 8u);
            alpha_cur = s0;
            u32 s17_bits;
            __builtin_memcpy(&s17_bits, &s17, 4);
            if (s17_bits != 0x3F800000u) {
                if (s17 == 0.0f) {
                    if (alpha_cur != 0.0f) {
                        return 0;
                    }
                } else {
                    alpha_cur *= s17;
                    if (alpha_cur == 0.0f && s0 != 0.0f) {
                        alpha_cur = 0.003921568859368563f;
                    }
                }
            }
        }

        if (func_002ebdf0() != 0) {
            u32 arr[4];
            arr[0] = battle_func_002c5fa4(6u, 7u, 0u);
            arr[1] = battle_func_002c5fa4(6u, 1u, 0u);
            arr[2] = battle_func_002c5fa4(6u, 1u, 2u);
            arr[3] = battle_func_002c5fa4(5u, 0u, 1u);
            func_002cc19c(arr[r5[0x0C] >> 6]);
            sb = 1u;
        }

        if ((r5[0x0C] & 4u) != 0u && (*reinterpret_cast<const u32*>(r4) & 4u) == 0u) {
            for (s32 i = 0; i < 4; ++i) {
                s32 idx = (i == 2) ? 3 : ((i == 3) ? 2 : i);
                const f32* src = reinterpret_cast<const f32*>(r5 + idx * 16 + 0x10u);
                f32 v0 = src[0];
                f32 v1 = src[1];
                f32 v2 = src[2];
                f32 v3 = src[3];
                u32 b0, b1, b2;
                __builtin_memcpy(&b0, &sp20[i * 4 + 0], 4);
                __builtin_memcpy(&b1, &sp20[i * 4 + 1], 4);
                __builtin_memcpy(&b2, &sp20[i * 4 + 2], 4);
                if (b0 != 0x3F800000u) {
                    v0 *= sp20[i * 4 + 0];
                }
                if (b1 != 0x3F800000u) {
                    v1 *= sp20[i * 4 + 1];
                }
                if (b2 != 0x3F800000u) {
                    v2 *= sp20[i * 4 + 2];
                }
                sp60[i * 4 + 0] = v0;
                sp60[i * 4 + 1] = v1;
                sp60[i * 4 + 2] = v2;
                sp60[i * 4 + 3] = v3;
            }
        }

        s16 r5_4 = *reinterpret_cast<const s16*>(r5 + 4u);
        if (r5_4 == 0) {
            if ((r5[0x0C] & 2u) != 0u && (*reinterpret_cast<const u32*>(r4) & 8u) == 0u) {
                r6 = 1u;
                ui_func_002bf710(alpha_cur);
            }
            if ((r5[0x0C] & 4u) != 0u && (*reinterpret_cast<const u32*>(r4) & 4u) == 0u) {
                for (s32 i = 0; i < 4; ++i) {
                    sp60[i * 4 + 3] *= alpha_cur;
                }
                r8 = 1u;
                r6 = 1u;
                ui_func_002b217c(&sp60[0], &sp60[4], &sp60[8], &sp60[12], sp10, 1u);
            }
            s32 res = ui_func_002a8d68(r7, r4, a0);
            if (r6 != 0u) {
                ui_func_002bf710(s17);
            }
            if (r8 != 0u) {
                ui_func_002b217c(&sp20[0], &sp20[4], &sp20[8], &sp20[12], sp_c0, 0u);
            }
            if (sb != 0u) {
                func_00233354();
            }
            return res;
        }
        if (r5_4 == 1) {
            if ((*reinterpret_cast<const u32*>(r4) & 2u) != 0u) {
                *reinterpret_cast<s32*>(r4 + 4u) += *reinterpret_cast<const s16*>(r7 + 8u);
                *reinterpret_cast<s32*>(r4 + 8u) += *reinterpret_cast<const s16*>(r7 + 10u);
            }
            if ((r5[0x0C] & 2u) != 0u && (*reinterpret_cast<const u32*>(r4) & 8u) == 0u) {
                r6 = 1u;
                ui_func_002bf710(alpha_cur);
            }
            if ((r5[0x0C] & 4u) != 0u && (*reinterpret_cast<const u32*>(r4) & 4u) == 0u) {
                for (s32 i = 0; i < 4; ++i) {
                    sp60[i * 4 + 3] *= alpha_cur;
                }
                r8 = 1u;
                r6 = 1u;
                ui_func_002b217c(&sp60[0], &sp60[4], &sp60[8], &sp60[12], sp10, 1u);
            }

            alpha_cur = static_cast<f32>(0x100 - *reinterpret_cast<const s32*>(r4 + 0x0Cu)) * 0.00390625f;
            f32 s18 = 0.0f;
            u32 has_quad = 0u;
            u8 quad_buf[64];
            if ((*reinterpret_cast<const u32*>(r4) & 0x10u) != 0u &&
                *reinterpret_cast<const f32*>(r4 + 0x30u) != 0.0f) {
                s32 qx = *reinterpret_cast<const s32*>(r4 + 4u);
                s32 qy = *reinterpret_cast<const s32*>(r4 + 8u);
                s16 mx = *reinterpret_cast<const s16*>(r4 + 0x34u);
                if (mx == 1) {
                    qx += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x14u) >> 1);
                } else if (mx == 2) {
                    qx += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x14u));
                } else if (mx == 3) {
                    qx = *reinterpret_cast<const s16*>(r4 + 0x38u);
                }
                s16 my = *reinterpret_cast<const s16*>(r4 + 0x36u);
                if (my == 1) {
                    qy += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x18u) >> 1);
                } else if (my == 2) {
                    qy += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x18u));
                } else if (my == 3) {
                    qy = *reinterpret_cast<const s16*>(r4 + 0x3Au);
                }
                s18 = *reinterpret_cast<const f32*>(r4 + 0x30u);
                func_002a8cfc(quad_buf, s18, static_cast<f32>(qx), static_cast<f32>(qy));
                has_quad = 1u;
            }

            u8* mgr = *reinterpret_cast<u8* const*>(0x0044EA00u);
            if (func_002cc18c() != 0) {
                u32 r4_fl = *reinterpret_cast<const u32*>(r4);
                s32 c0 = *reinterpret_cast<const s32*>(r4 + 0x0Cu);
                s32 c1 = c0;
                if ((r4_fl & 0x800000u) != 0u) {
                    c1 = *reinterpret_cast<const s32*>(r4 + 0x10u);
                    if ((r4_fl & 0x400000u) != 0u) {
                        c1 += static_cast<s32>(r7[0x11]);
                    }
                    if (c1 > 0x100) {
                        c1 = 0x100;
                    }
                } else if ((r4_fl & 0x400000u) != 0u) {
                    c1 = static_cast<s32>(r7[0x11]);
                }
                f32 alpha = (c0 != c1) ? (static_cast<f32>(0x100 - c1) * 0.00390625f) : alpha_cur;
                f32 s19 = ui_func_002ba46c(mgr, alpha);
                if (func_002ebe00() != 0) {
                    s19 = static_cast<f32>(static_cast<s32>(s19));
                }
                if (s18 != 0.0f) {
                    f32 ang = s18 * 2.0f * (-3.1415927410125732f) * 0.00390625f * 40.7436637878418f;
                    f32 sn = ui_func_002b740c(ang);
                    *reinterpret_cast<s32*>(r4 + 8u) =
                        static_cast<s32>(static_cast<f32>(*reinterpret_cast<const s32*>(r4 + 8u)) - sn * s19);
                    f32 cs = ui_func_002b73a4(ang);
                    s19 = cs * s19;
                }
                *reinterpret_cast<s32*>(r4 + 4u) =
                    static_cast<s32>(static_cast<f32>(*reinterpret_cast<const s32*>(r4 + 4u)) + s19);
            }

            ui_func_002c1d3c(mgr, 0u);
            func_002b7a10(
                g4d4680 + 0x2Cu,
                g4d4680 + 0x3Cu,
                g4d4680 + 0x4Cu,
                g4d4680 + 0x5Cu,
                static_cast<f32>(*reinterpret_cast<const s32*>(r4 + 4u)),
                static_cast<f32>(*reinterpret_cast<const s32*>(r4 + 8u)),
                static_cast<f32>(*reinterpret_cast<const u32*>(r4 + 0x14u)),
                static_cast<f32>(*reinterpret_cast<const u32*>(r4 + 0x18u)),
                alpha_cur);
            if (has_quad != 0u) {
                func_0026e9c4(quad_buf);
            }
            if (r6 != 0u) {
                ui_func_002bf710(s17);
            }
            if (r8 != 0u) {
                ui_func_002b217c(&sp20[0], &sp20[4], &sp20[8], &sp20[12], sp_c0, 0u);
            }
            if (sb != 0u) {
                func_00233354();
            }
            return 1;
        }
        if (sb != 0u) {
            func_00233354();
        }
        return 0;
    }

    return ui_func_002a8d68(r7, r4, a0);
}

extern "C" void engine_func_003da180(void* g);
extern "C" s32 func_003af31c(void* g);
extern "C" void func_00229bb8(void* g);
extern "C" s32 battle_func_00256b80(void* g, u8* base, u32 a2);
extern "C" void battle_func_00256b04(u32 a0, u8* entry);
extern "C" void battle_func_0023c748(u32 a0, u8* entry, s32 a2, u32 a3, u32 a4);
extern "C" s32 func_003cfab0(u8* ctx, u8* entry, u32 a2);
extern "C" void battle_func_003c06ac(u8* e20, u32 mask, u32 a2);

// DECOMP_FUNC(0x003d33a8, 1992)
extern "C" s32 battle_func_003d33a8(u8* ctx, u8* entry) {
    u8* base = *reinterpret_cast<u8* const*>(ctx);
    *reinterpret_cast<u32*>(base + 0x225Cu) = 0u;
    *reinterpret_cast<u32*>(base + 0x2260u) = 0u;
    *reinterpret_cast<u32*>(base + 0x2264u) = 0u;
    *reinterpret_cast<u16*>(base + 0x2258u) = 0u;
    *reinterpret_cast<u16*>(base + 0x225Au) = 0u;
    *reinterpret_cast<u32*>(base + 0x49E4u) = 0u;
    *reinterpret_cast<u32*>(base + 0x48B8u) = 0u;
    *reinterpret_cast<s32*>(entry + 0x5A4u) = -1;
    base[0x2F04] = 0u;
    *reinterpret_cast<u32*>(base + 0x1FD0u) = 0u;
    *reinterpret_cast<u32*>(base + 0x1FD4u) = 0u;
    *reinterpret_cast<u32*>(base + 0x1FD8u) = 0u;
    *reinterpret_cast<u32*>(base + 0x1FDCu) = 0u;
    *reinterpret_cast<u32*>(base + 0x44A4u) &= ~2u;
    base[0x80] = 0xFFu;
    base[0x81] = 0xFFu;
    func_00250960(base);

    for (s32 k = 0; k < 0x6D; ++k) {
        u8* unit = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC0u) + k * 648;
        *reinterpret_cast<u16*>(unit + 0x76u) = static_cast<u16>(script_vm_func_00245e2c(2u));
        u32 f = *reinterpret_cast<const u32*>(unit) & ~0xE0000000u;
        *reinterpret_cast<u32*>(unit + 0xC8u) = 0u;
        *reinterpret_cast<u32*>(unit) = f;
        *reinterpret_cast<u32*>(unit + 4u) = 0u;
    }

    engine_func_003da180(*reinterpret_cast<void* const*>(0x00435D18u));
    u8* e28 = *reinterpret_cast<u8* const*>(entry + 0x28u);
    *reinterpret_cast<u16*>(e28 + 0x14Cu) = 0u;
    *reinterpret_cast<u16*>(e28 + 0x14Eu) = 0u;
    *reinterpret_cast<u32*>(*reinterpret_cast<u8* const*>(entry + 0x20u) + 0xC0u) = 0u;
    *reinterpret_cast<u32*>(entry + 0xF18u) = 0u;
    for (s32 k = 0; k < 0x6D; ++k) {
        u8* unit = *reinterpret_cast<u8* const*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC0u) + k * 648;
        *reinterpret_cast<u16*>(unit + 0x1C8u) = 0u;
        *reinterpret_cast<u16*>(unit + 0x1CAu) = 0u;
    }

    u32 f44a0 = *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x44A0u);
    if ((f44a0 & 0x40u) != 0u) {
        *reinterpret_cast<u32*>(entry) |= 0x80u;
    } else if ((f44a0 & 0x100u) != 0u) {
        *reinterpret_cast<u32*>(entry) |= 0x1000u;
    }

    if (battle_func_002934d4(*reinterpret_cast<u8* const*>(ctx)) != 0 &&
        func_003af31c(*reinterpret_cast<void* const*>(0x00439CA8u)) == 0) {
        return 0;
    }

    auto set_tbl_byte = [&](u8 val) {
        u32 slot = *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x84u);
        u8* tbl_data = *reinterpret_cast<u8* const*>(0x00434278u + 4u);
        tbl_data[slot * 0x3C7u * 4u + 9u] = val;
    };

    u8* cur_base = *reinterpret_cast<u8* const*>(ctx);
    if ((*reinterpret_cast<const u32*>(cur_base + 0x44A0u) & 0x20000u) != 0u) {
        if (engine_func_0027e5c0(*reinterpret_cast<void* const*>(0x00439CA8u)) == 0) {
            return 0;
        }
        battle_func_0026c120(0u, entry, 0xFu, *reinterpret_cast<const u32*>(entry + 0x24u), 1u);
        u8* b = *reinterpret_cast<u8* const*>(ctx);
        *reinterpret_cast<u32*>(b + 0x44A0u) = (*reinterpret_cast<const u32*>(b + 0x44A0u) | 0x2000u) & ~0x20000u;
        u8* g9ca8 = *reinterpret_cast<u8* const*>(0x00439CA8u);
        *reinterpret_cast<u32*>(g9ca8 + 0x7E38u) = 0u;
        func_00229bb8(g9ca8);
        set_tbl_byte(0x1Du);
        return 1;
    }

    u32 e30 = *reinterpret_cast<const u32*>(entry + 0x30u);
    if (e30 == 1u) {
        u8* p28 = *reinterpret_cast<u8* const*>(entry + 0x28u);
        *reinterpret_cast<u16*>(p28 + 0x14Cu) = 7u;
        *reinterpret_cast<u16*>(p28 + 0x14Eu) = 8u;
        *reinterpret_cast<u32*>(entry + 0x5A0u) = 0u;
        engine_func_002c4b30(entry + 0x38u, 0x85u);
        func_003cfab0(ctx, entry, *reinterpret_cast<const u32*>(entry + 0x34u));
        u8* b = *reinterpret_cast<u8* const*>(ctx);
        u32 e34 = *reinterpret_cast<const u32*>(entry + 0x34u);
        *reinterpret_cast<u16*>(b + 0x225Au) =
            *reinterpret_cast<const u16*>(*reinterpret_cast<u8* const*>(b + 0x1FC0u) + e34 * 648u + 8u);
        set_tbl_byte(0x0Bu);
        return 1;
    }
    if (e30 == 4u) {
        u8* e20 = *reinterpret_cast<u8* const*>(entry + 0x20u);
        if ((*reinterpret_cast<const u32*>(e20) & 1u) != 0u) {
            u8* p28 = *reinterpret_cast<u8* const*>(entry + 0x28u);
            *reinterpret_cast<u16*>(p28 + 0x14Cu) = 1u;
            *reinterpret_cast<u32*>(e20 + 0xC0u) = *reinterpret_cast<const u32*>(entry + 0x580u);
            *reinterpret_cast<u16*>(p28 + 0x14Eu) = ((*reinterpret_cast<const u32*>(e20) & 6u) != 0u) ? 1u : 0u;
            engine_func_002c4b30(entry + 0x38u, 0x85u);
            if (func_003cfab0(ctx, entry, *reinterpret_cast<const u32*>(entry + 0x34u)) != 0) {
                *reinterpret_cast<u32*>(entry) |= 0x204u;
                script_vm_func_00229ca4(ctx, entry);
                return 1;
            }
            set_tbl_byte(0x23u);
            return 1;
        }
        *reinterpret_cast<u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x44A0u) |= 0x1000000u;
        set_tbl_byte(0x23u);
        return 1;
    }
    if (e30 == 5u) {
        set_tbl_byte(0x1Cu);
        return 1;
    }

    u8* g42c8 = *reinterpret_cast<u8* const*>(0x004342C8u);
    if (battle_func_00256b80(g42c8, cur_base, 1u) != 0) {
        s16 s1fc8 = *reinterpret_cast<const s16*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC8u);
        s32 v = (s1fc8 == 0) ? 1 : (s1fc8 == 1) ? 2 : (s1fc8 == 2) ? 3 : (s1fc8 == 3) ? 4 : -1;
        *reinterpret_cast<s32*>(g42c8 + 0x760u) = v;
    }
    s32 g760 = *reinterpret_cast<const s32*>(*reinterpret_cast<u8* const*>(0x004342C8u) + 0x760u);
    s16 b1fc8 = *reinterpret_cast<const s16*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC8u);
    if (g760 != b1fc8 && g760 >= 0 &&
        battle_func_00256b80(*reinterpret_cast<void* const*>(0x004342C8u), *reinterpret_cast<u8* const*>(ctx), 1u) != 0) {
        battle_func_00256b04(0u, entry);
    }

    s16 b1fc8_b = *reinterpret_cast<const s16*>(*reinterpret_cast<u8* const*>(ctx) + 0x1FC8u);
    battle_func_0023c748(1u, entry, b1fc8_b, 1u, 1u);

    if ((**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x20u) != 0u &&
        script_vm_func_00245de4() == 0) {
        script_vm_func_00256bec(ctx, *reinterpret_cast<const u32*>(*reinterpret_cast<u8* const*>(ctx) + 0x84u));
        ui_func_00227c48(ctx, entry);
        script_vm_func_00255318(
            *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x24u) + 0x62u),
            0x1D,
            1,
            0);
        set_tbl_byte(0x1Du);
        return 1;
    }

    u16 fa = *reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0xFAu);
    s32 e24_62 = *reinterpret_cast<const s16*>(*reinterpret_cast<const u8* const*>(entry + 0x24u) + 0x62u);
    u32 r4 = 0u;
    if ((fa & 0x80u) != 0u && ui_func_00245e78(e24_62, 7) != 0) {
        r4 |= 0x80u;
    }
    if ((fa & 0x40u) != 0u && ui_func_00245e78(e24_62, 6) != 0) {
        r4 |= 0x40u;
    }
    if ((fa & 0x100u) != 0u && ui_func_00245e78(e24_62, 8) != 0) {
        r4 |= 0x100u;
    }
    if ((fa & 8u) != 0u && ui_func_00245e78(e24_62, 3) != 0) {
        r4 |= 8u;
    }
    if (r4 != 0u) {
        battle_func_00246ea4(0u, 0u, *reinterpret_cast<u8* const*>(entry + 0x24u), r4);
    }

    static const u16 kFaBits[4] = {0x80u, 0x40u, 0x100u, 8u};
    static const s32 kMsgIds[4] = {0x16, 0x17, 0x18, 0x19};
    for (s32 i = 0; i < 4; ++i) {
        if ((*reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0xFAu) & kFaBits[i]) == 0u) {
            script_vm_func_002553c0(e24_62, kMsgIds[i], script_vm_func_00245e2c(static_cast<u32>(kMsgIds[i])));
        }
    }

    u16 rem = static_cast<u16>(*reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(entry + 0x28u) + 0xFAu) & ~r4);
    if ((rem & 0x1C0u) != 0u || (**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x60000u) != 0u) {
        set_tbl_byte(4u);
        return 1;
    }

    battle_func_003c06ac(*reinterpret_cast<u8* const*>(entry + 0x20u), r4, 1u);
    if ((**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x30u) != 0u) {
        u32 g42c8_val = *reinterpret_cast<const u32*>(*reinterpret_cast<const u8* const*>(0x004342C8u) + 0x49C8u);
        set_tbl_byte((g42c8_val == 0u) ? 2u : 3u);
    } else {
        set_tbl_byte(1u);
    }
    return 1;
}

extern "C" s32 battle_func_002931cc(u32 id);
extern "C" void script_vm_func_00276488();
extern "C" void script_vm_func_0026fa94(u32 a0);
extern "C" void engine_func_00287e9c(u32 a0);
extern "C" u8* ui_func_002c0b94();
extern "C" u8* func_001ed520();
extern "C" void func_0033faa4(u8* dst, const u8* src);
extern "C" void engine_func_0029960c(u32 a0);
extern "C" void script_vm_func_00334110();
extern "C" void camp_func_003951f4(u8* dst, const u8* src, s32 a2);
extern "C" void shop_func_0026e8a0(u32 a0);
extern "C" void camp_func_0029c468(u32 a0, u16 id, u32 a2);
extern "C" void script_vm_func_0029c950(u8* dst);
extern "C" void camp_func_0026e85c(u32 a0, u32 a1);
extern "C" void camp_func_0026e690(u32 id, u32 a1, u32 a2);
extern "C" void ui_func_0026e594(void* g);

// DECOMP_FUNC(0x001c35d8, 1996)
extern "C" void script_vm_func_001c35d8(const u8* flags) {
    u8 f_426[0x36];
    for (u32 i = 0u; i < 0x36u; ++i) {
        if (i == 0x2Cu || i == 0x2Du || i == 0x2Eu) {
            f_426[i] = 0u;
            continue;
        }
        f_426[i] = (script_vm_func_002c0ba8(0x426u + i) != 0) ? 1u : 0u;
    }

    u8 f_467[0x0E];
    for (u32 i = 0u; i < 0x0Eu; ++i) {
        if (i == 8u) {
            f_467[i] = 0u;
            continue;
        }
        f_467[i] = (script_vm_func_002c0ba8(0x467u + i) != 0) ? 1u : 0u;
    }

    u8 f_77[8];
    for (u32 i = 0u; i < 8u; ++i) {
        f_77[i] = (battle_func_002931cc(0x77u + i) != 0) ? 1u : 0u;
    }

    static const u32 kSaveIds[12] = {
        0x556u, 0x557u, 0x555u, 0x674u, 0x675u, 0x676u,
        0x677u, 0x678u, 0x679u, 0x67Au, 0x67Bu, 0x464u,
    };
    s32 saved_flags[12];
    for (u32 i = 0u; i < 12u; ++i) {
        saved_flags[i] = script_vm_func_002c0ba8(kSaveIds[i]);
    }
    s32 flag_551 = script_vm_func_002c0ba8(0x551u);

    script_vm_func_00276488();
    script_vm_func_0026fa94(0u);
    engine_func_00287e9c(0u);

    u8* dst_st = ui_func_002c0b94();
    u8* src_st = func_001ed520();

    *reinterpret_cast<u32*>(dst_st + 0x1F458u) = *reinterpret_cast<const u32*>(src_st + 0x1F458u);
    ui_func_002bcf58(dst_st + 0x1F45Cu, src_st + 0x1F45Cu, 0x400u);
    for (u32 i = 0u; i < 16u; ++i) {
        *reinterpret_cast<u32*>(dst_st + 0x1EC10u + i * 4u) =
            *reinterpret_cast<const u32*>(src_st + 0x1EC10u + i * 4u);
    }
    *reinterpret_cast<u32*>(dst_st + 0x24B9Cu) = *reinterpret_cast<const u32*>(src_st + 0x24B9Cu);
    *reinterpret_cast<u32*>(dst_st + 0x24BA0u) = *reinterpret_cast<const u32*>(src_st + 0x24BA0u);

    for (u32 i = 0u; i < 0x36u; ++i) {
        if (f_426[i] != 0u) {
            script_vm_func_002899c4(0x426u + i, 1u, 1u);
        }
    }
    for (u32 i = 0u; i < 0x0Eu; ++i) {
        if (f_467[i] != 0u) {
            script_vm_func_002899c4(0x467u + i, 1u, 1u);
        }
    }

    func_0033faa4(dst_st + 0xB91Cu, src_st + 0xB91Cu);
    for (u32 i = 0u; i < 12u; ++i) {
        if (saved_flags[i] != 0) {
            script_vm_func_002899c4(kSaveIds[i], 1u, 1u);
        }
    }

    *reinterpret_cast<u32*>(dst_st + 0x24B1Cu) = *reinterpret_cast<const u32*>(src_st + 0x24B1Cu);
    *reinterpret_cast<u32*>(dst_st + 0x24B20u) = *reinterpret_cast<const u32*>(src_st + 0x24B20u);
    *reinterpret_cast<u32*>(dst_st + 0x24B24u) = *reinterpret_cast<const u32*>(src_st + 0x24B24u);
    ui_func_002bcf58(dst_st + 0x2478Cu, src_st + 0x2478Cu, 0x390u);
    ui_func_002bcf58(dst_st + 0x54u, src_st + 0x54u, 0x12u);

    bool did_case0 = false;
    for (u32 sl = 0u; sl < 8u; ++sl) {
        if (flags[sl] == 0u) {
            continue;
        }
        switch (sl) {
        case 0u: {
            dst_st[0x7E] = src_st[0x7E];
            for (u32 i = 0u; i < 7u; ++i) {
                *reinterpret_cast<u16*>(dst_st + 0x16u + i * 2u) =
                    *reinterpret_cast<const u16*>(src_st + 0x16u + i * 2u);
            }
            *reinterpret_cast<u32*>(dst_st + 0x38u) = *reinterpret_cast<const u32*>(src_st + 0x38u);
            ui_func_002bcf58(dst_st + 0x08u, src_st + 0x08u, 0x0Eu);
            for (u32 i = 0u; i < 6u; ++i) {
                *reinterpret_cast<u32*>(dst_st + 0x3Cu + i * 4u) =
                    *reinterpret_cast<const u32*>(src_st + 0x3Cu + i * 4u);
            }
            engine_func_0029960c(0u);
            script_vm_func_00334110();
            did_case0 = true;
            break;
        }
        case 1u:
            camp_func_003951f4(dst_st + 0x97ECu, src_st + 0x97ECu, static_cast<s8>(flags[3]));
            break;
        case 2u:
            ui_func_002bcf58(dst_st + 0xC1A4u, src_st + 0xC1A4u, 0x10400u);
            break;
        case 4u:
            *reinterpret_cast<u32*>(dst_st + 4u) = *reinterpret_cast<const u32*>(src_st + 4u);
            break;
        case 5u:
            shop_func_0026e8a0(*reinterpret_cast<const u32*>(src_st + 0x97E4u));
            break;
        case 6u:
            for (u32 k = 0u; k < 0x18u; ++k) {
                u8* demon_src = src_st + 0x94u + k * 0x604u;
                if (camp_func_0029ee4c(demon_src, 2) == 0) {
                    continue;
                }
                camp_func_0029c468(0u, *reinterpret_cast<const u16*>(demon_src + 0x46u), 0u);
                u8* dst = const_cast<u8*>(camp_func_002a89e4(0));
                ui_func_002bcf58(dst, demon_src, 0x604u);
                dst[0x4A] = 0u;
                dst[0x49] = 0u;
                dst[0x4B] = 0u;
                dst[0x600] = 0u;
                *reinterpret_cast<u16*>(dst + 0x44u) = 0u;
                battle_func_0026e88c(dst, 2u);
                script_vm_func_0029c950(dst);
                camp_func_0026e85c(0x20u, 1u);
                if (flag_551 != 0) {
                    script_vm_func_002899c4(0x551u, 1u, 1u);
                }
            }
            break;
        case 7u:
            ui_func_002bcf58(dst_st + 0xC1A4u, src_st + 0xC1A4u, 0x10400u);
            for (u32 i = 0u; i < 0x500u; ++i) {
                *reinterpret_cast<u16*>(dst_st + 0xC100u + i * 52u + 0xD0u) = 0u;
            }
            break;
        default:
            break;
        }
    }

    for (u32 i = 0u; i < 8u; ++i) {
        if (f_77[i] != 0u) {
            camp_func_0026e690(0x77u + i, 1u, 0u);
        }
    }
    script_vm_func_002899c4(0x565u, 1u, 1u);
    if (did_case0) {
        script_vm_func_002899c4(0x466u, 1u, 1u);
        script_vm_func_002899c4(0x410u, 1u, 1u);
    }
    ui_func_0026e594(*reinterpret_cast<void* const*>(0x00433158u));
}

extern "C" f32 engine_func_0024ba44(void* rng_state);
extern "C" u32 engine_func_0024b990(void* rng_state);
extern "C" void func_0024b9d0(u8* sys, u8* particle);
extern "C" void ui_func_0024b874(u8* particle, u8* cfg, s32 life, const f32* prev_pos);
extern "C" f32 func_00269768(void* curve, s32 frame, s32 count);
extern "C" void func_0024afec(u8* sys, u8* particle);
extern "C" void func_0024b804(u8* sys, u8* particle);
extern "C" s32 ui_func_00269cb8();

// DECOMP_FUNC(0x0030dc74, 2020)
extern "C" void engine_func_0030dc74(u8* sys) {
    u32 count = *reinterpret_cast<const u32*>(sys + 4);
    u8* cfg = *reinterpret_cast<u8* const*>(sys + 0x20);
    u32 sys_flags = *reinterpret_cast<const u32*>(sys + 0xc);
    u8* particles = *reinterpret_cast<u8* const*>(sys + 0x18);
    u8* aux = *reinterpret_cast<u8* const*>(sys + 0x1c);

    s32 max_life = *reinterpret_cast<const s32*>(cfg + 0xb8);
    if (max_life == 0) {
        return;
    }

    s32 spawn_limit = *reinterpret_cast<const s32*>(cfg + 0x20);
    u8 shape_mode = cfg[0x9c];
    f32 gravity_y = *reinterpret_cast<const f32*>(cfg + 0xdc);
    f32 drag = *reinterpret_cast<const f32*>(cfg + 0xd8);

    s32 spawn_budget = static_cast<s32>(count);
    u32 burst_flag = 0;
    s32 sys_time = *reinterpret_cast<const s32*>(sys + 0x10);
    if (spawn_limit != 0 && spawn_limit <= sys_time) {
        spawn_budget = 0;
        burst_flag = 0;
    } else if (sys_time == 0 && cfg[0xbd] != 0) {
        burst_flag = 1;
        f32 rate_rand = *reinterpret_cast<const f32*>(cfg + 0x28);
        if (rate_rand > 0.0f) {
            f32 r = engine_func_0024ba44(0);
            spawn_budget = static_cast<s32>(r * (1.1f - rate_rand) * static_cast<f32>(count));
        }
    } else {
        burst_flag = 0;
        f32 rate_rand = *reinterpret_cast<const f32*>(cfg + 0x28);
        f32 accum = *reinterpret_cast<const f32*>(sys + 0x14);
        f32 rate = static_cast<f32>(*reinterpret_cast<const u32*>(cfg + 0x24));
        if (rate_rand > 0.0f) {
            f32 r = engine_func_0024ba44(0);
            accum += rate * (r * (1.1f - rate_rand));
        } else {
            accum += rate;
        }
        *reinterpret_cast<f32*>(sys + 0x14) = accum;
        f32 abs_accum = accum < 0.0f ? -accum : accum;
        spawn_budget = static_cast<s32>(abs_accum);
        *reinterpret_cast<f32*>(sys + 0x14) = accum - static_cast<f32>(spawn_budget);
    }

    if (count == 0) {
        return;
    }

    u8* p = particles;
    u8* a = aux;
    for (u32 i = 0; i < count; ++i, p += 0x28, a += 0x1c) {
        s32 life = *reinterpret_cast<s32*>(p + 0x10);
        if (life >= max_life) {
            life = (spawn_limit != 0) ? -2 : -1;
            *reinterpret_cast<s32*>(p + 0x10) = life;
            func_0024b9d0(sys, p);
        }

        if (life == -2) {
            continue;
        }

        f32* pf = reinterpret_cast<f32*>(p);
        f32* af = reinterpret_cast<f32*>(a);

        if (life == -1) {
            if (spawn_budget == 0) {
                continue;
            }

            f32 vx = (engine_func_0024ba44(0) - 0.5f) * 2.0f;
            f32 vy = (engine_func_0024ba44(0) - 0.5f) * 2.0f;
            f32 vz = (engine_func_0024ba44(0) - 0.5f) * 2.0f;
            f32 len = __builtin_sqrtf(vx * vx + vy * vy + vz * vz);
            if (len > 0.0f) {
                vx /= len;
                vy /= len;
                vz /= len;
            }
            af[0] = vx;
            af[1] = vy;
            af[2] = vz;

            f32 r_spd = engine_func_0024ba44(0);
            f32 spd_var = *reinterpret_cast<const f32*>(cfg + 0xd4);
            f32 spd_base = *reinterpret_cast<const f32*>(cfg + 0xd0);
            f32 spd_val = ((1.0f - spd_var) + r_spd * spd_var) * spd_base;
            af[3] = spd_val < 0.0f ? -spd_val : spd_val;

            f32 r_dst = engine_func_0024ba44(0);
            f32 dst_var = *reinterpret_cast<const f32*>(cfg + 0xcc);
            f32 dst_base = *reinterpret_cast<const f32*>(cfg + 0xc8);
            f32 dst = ((1.0f - dst_var) + r_dst * dst_var) * dst_base;

            f32 px = vx;
            f32 py = vy;
            f32 pz = vz;
            f32 pw = 0.0f;
            if (spd_base < 0.0f) {
                px = -px;
                py = -py;
                pz = -pz;
            }
            px *= dst;
            py *= dst;
            pz *= dst;
            pw *= 0.0f;

            if ((sys_flags & 1u) == 0) {
                const f32* cf = reinterpret_cast<const f32*>(cfg);
                px += cf[0];
                py += cf[1];
                pz += cf[2];
                pw += cf[3];
            }
            pf[0] = px;
            pf[1] = py;
            pf[2] = pz;
            pf[3] = pw;

            f32 r_s0 = engine_func_0024ba44(0);
            f32 v6c = *reinterpret_cast<const f32*>(cfg + 0x6c);
            af[4] = (1.0f - v6c) + r_s0 * v6c;

            if (shape_mode == 2) {
                af[5] = 0.0f;
                af[6] = 1.0f;
            } else {
                f32 r_s1 = engine_func_0024ba44(0);
                f32 v98 = *reinterpret_cast<const f32*>(cfg + 0x98);
                af[6] = (1.0f - v98) + r_s1 * v98;
                if (shape_mode == 1) {
                    af[5] = engine_func_0024ba44(0) * 6.2831854820251465f;
                    if ((engine_func_0024b990(0) & 1u) != 0) {
                        af[6] = -af[6];
                    }
                } else {
                    af[5] = 0.0f;
                }
            }

            f32 prev_pos[4] = {pf[0], pf[1], pf[2], pf[3]};
            *reinterpret_cast<s32*>(p + 0x10) = 0;

            if (burst_flag != 0) {
                u32 rng_u = engine_func_0024b990(0);
                u64 divmod = reinterpret_cast<u64 (*)(u32, u32)>(&ui_func_002c6c10)(
                    rng_u, static_cast<u32>(max_life));
                f32 ft = static_cast<f32>(static_cast<u32>(divmod >> 32));
                f32 disp = af[3] * ft + 0.5f * (drag * ft * ft);
                if (disp < 0.0f) {
                    disp = 0.0f;
                }
                pf[0] += af[0] * disp;
                pf[1] += af[1] * disp - 0.5f * (gravity_y * ft * ft);
                pf[2] += af[2] * disp;
                *reinterpret_cast<s32*>(p + 0x10) = static_cast<s32>(ft);
            }

            ui_func_0024b874(p, cfg, *reinterpret_cast<s32*>(p + 0x10), prev_pos);
            pf[6] *= af[4];
            pf[7] = pf[7] * af[6] + af[5];
            pf[8] = func_00269768(cfg + 0xe8, life, max_life);
            pf[9] = func_00269768(cfg + 0x114, life, max_life);

            if (burst_flag != 0) {
                func_0024b804(sys, p);
                *reinterpret_cast<s32*>(p + 0x10) += ui_func_00269cb8();
            }

            spawn_budget -= 1;
        } else {
            f32 prev_pos[4] = {pf[0], pf[1], pf[2], pf[3]};
            f32 ft = static_cast<f32>(life);
            f32 speed = af[3] + drag * ft;
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            pf[0] += af[0] * speed;
            pf[1] += af[1] * speed - gravity_y * ft;
            pf[2] += af[2] * speed;

            ui_func_0024b874(p, cfg, life, prev_pos);
            pf[6] *= af[4];
            pf[7] = pf[7] * af[6] + af[5];
            pf[8] = func_00269768(cfg + 0xe8, life, max_life);
            pf[9] = func_00269768(cfg + 0x114, life, max_life);
            func_0024afec(sys, p);
            *reinterpret_cast<s32*>(p + 0x10) = life + ui_func_00269cb8();
        }
    }
}

// DECOMP_FUNC(0x00122148, 2120)
extern "C" u32 battle_func_00122148(u8* a0) {
    u32* g_state = reinterpret_cast<u32*>(0x004652AC);
    g_state[2] = static_cast<u32>(reinterpret_cast<uintptr_t>(a0));
    engine_func_002c4b30(a0, 0x1774u);

    g_state[1] = 1u;
    g_state[3] = 0xFFFFFFFFu;
    g_state[0] = 1u;

    const s32* t1 = reinterpret_cast<const s32*>(0x00409C00);
    s32* dst1 = reinterpret_cast<s32*>(0x004E4168);
    for (u32 i = 0; t1[i * 4] != -1; ++i) {
        s32 idx = t1[i * 4];
        dst1[idx * 3 + 0] = t1[i * 4 + 1];
        dst1[idx * 3 + 1] = t1[i * 4 + 2];
        dst1[idx * 3 + 2] = t1[i * 4 + 3];
    }

    const s32* t2 = reinterpret_cast<const s32*>(0x0040AEA0);
    s32* dst2 = reinterpret_cast<s32*>(0x004E4F54);
    for (u32 i = 0; t2[i * 2] != -1; ++i) {
        dst2[t2[i * 2]] = t2[i * 2 + 1];
    }

    u32* u32_tbl = reinterpret_cast<u32*>(a0 + 0x1300);
    u8* u8_tbl = a0 + 0x16B1;
    auto set_entry = [&](u32 idx, u32 val, u8 flag) {
        u32_tbl[idx] = val;
        u8_tbl[idx] = flag;
    };

    for (u32 idx = 0x17u; idx <= 0x25u; ++idx) {
        u8_tbl[idx] = 0x0Fu;
    }
    set_entry(0x17u, 0x00BF0000u, 0x0Fu);
    for (u32 idx = 0x1Au; idx <= 0x20u; ++idx) {
        u32_tbl[idx] = 0x1F1F1F1Fu;
    }
    set_entry(0x27u, 1u, 0x0Fu);
    set_entry(0x29u, 0x1000u, 0x02u);
    set_entry(0x2Au, 0u, 0x0Fu);
    set_entry(0x2Bu, 0u, 0x0Fu);
    set_entry(0x2Cu, 9u, 0x0Fu);
    set_entry(0x2Du, 0u, 0x0Fu);
    set_entry(0x2Eu, 0u, 0x0Fu);
    set_entry(0x2Fu, 0u, 0x0Fu);
    set_entry(0x30u, 0x01C00301u, 0x0Fu);
    set_entry(0x31u, 0xE0C08000u, 0x0Fu);

    for (u32 k = 0; k < 30u; ++k) {
        u32 val = 0u;
        if (k == 0u) {
            val = 0x0EEE0EEEu;
        } else if (k == 5u || k == 10u || k == 15u || k == 20u || k == 25u) {
            val = 0x0FFF0FFFu;
        }
        set_entry(0x32u + k, val, 0x0Fu);
    }

    set_entry(0x50u, 0u, 0x0Fu);
    set_entry(0x51u, 0u, 0x0Fu);
    set_entry(0x52u, 0x3C00u, 0x0Fu);
    set_entry(0x53u, 0x3C00u, 0x0Fu);
    set_entry(0x54u, 0u, 0x0Fu);
    set_entry(0x55u, 0u, 0x0Fu);
    set_entry(0x56u, 0u, 0x0Fu);
    set_entry(0x57u, 0x100u, 0x0Fu);
    set_entry(0x58u, 0xA00u, 0x07u);
    set_entry(0x59u, 0x00E40100u, 0x0Du);
    set_entry(0x5Au, 0x10u, 0x0Fu);
    set_entry(0x5Bu, 0x3C00u, 0x0Fu);

    for (u32 idx = 0x5Cu; idx <= 0xB3u; ++idx) {
        u32 mod = (idx - 0x61u) % 11u;
        u32 val = 0u;
        if (idx >= 0x61u) {
            if (mod == 0u) {
                val = 0x3C00u;
            } else if (mod == 2u) {
                val = 0x800u;
            } else if (mod == 3u) {
                val = 1u;
            } else if (mod == 5u) {
                val = 0x3F000u;
            }
        }
        set_entry(idx, val, 0x0Fu);
    }

    set_entry(0x5Eu, 0x0CC330CCu, 0x0Fu);
    set_entry(0xB4u, 0x00A0280Au, 0x0Fu);
    set_entry(0xB5u, 0u, 0x0Fu);
    set_entry(0xB6u, 0x88000400u, 0x0Fu);
    set_entry(0xB7u, 0xFFFFFFFFu, 0x0Fu);
    set_entry(0xB8u, 1u, 0x0Fu);
    set_entry(0xB9u, 0x02222222u, 0x0Fu);
    set_entry(0xBAu, 0u, 0x0Fu);
    set_entry(0xBBu, 0u, 0x0Fu);
    set_entry(0xBCu, 0u, 0x0Fu);

    ui_func_002bcf58(a0 + 0x100C, a0 + 0x1300, 0x2F4u);
    engine_func_002c5ff4(a0 + 0x15F4, a0 + 0x16B1, 0xBDu);

    auto fill_bits = [](u32* bits, const u32* list) {
        for (u32 i = 0; list[i] != 0xBDu; ++i) {
            u32 v = list[i];
            bits[v >> 5] |= (1u << (v & 0x1Fu));
        }
    };

    u32* g_bits_base = reinterpret_cast<u32*>(0x004E5144);
    u32* bits0 = g_bits_base + (0x104u / 4u);
    for (u32 i = 0; i < 6u; ++i) {
        bits0[i] = 0u;
    }
    fill_bits(bits0, reinterpret_cast<const u32*>(0x004652BC));

    u32* bits1 = g_bits_base + (0x11Cu / 4u);
    for (u32 i = 0; i < 6u; ++i) {
        bits1[i] = 0u;
    }
    fill_bits(bits1, reinterpret_cast<const u32*>(0x0046531C));
    fill_bits(bits1, reinterpret_cast<const u32*>(0x00465334));

    u32* bits2 = g_bits_base + (0x134u / 4u);
    for (u32 i = 0; i < 6u; ++i) {
        bits2[i] = 0u;
    }
    fill_bits(bits2, reinterpret_cast<const u32*>(0x0046534C));

    return 0u;
}

extern "C" u32 func_0015f764(u32* out_val, u32 a1);
extern "C" void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);

// DECOMP_FUNC(0x003ee398, 2128)
extern "C" void engine_func_003ee398() {
    u8* obj = reinterpret_cast<u8*>(0x0044E7B4);
    *reinterpret_cast<u32*>(obj) = 0u;
    u32 out = 0u;
    u32 rc = func_0015f764(&out, *reinterpret_cast<const u32*>(0x00408FD0));
    if ((rc >> 31) != 0u) {
        engine_func_002c5468(rc, rc >> 31);
    }
    *reinterpret_cast<u32*>(obj) = out;
    obj[4] = 0u;
    obj[5] = 0u;
    engine_func_00225e4c(obj, 0x00357938u, 0x00100000u);
}

extern "C" const u8* engine_func_002b47cc(u32 arg);
extern "C" s32 ui_func_003bedd0(u32 ctx, s32 mode, s32 primary_id, s32 secondary_id,
                                f32 scale_a, f32 scale_b, s32 base_int,
                                s32 range_a, s32 range_b);
extern "C" s32 ui_func_003beb40(u32 ctx, s32 primary_id, s32 secondary_id,
                                s32 range_a, s32 range_b, f32 base_value,
                                f32 scale);
extern "C" u32 script_vm_func_002ae394(u32 arg);
extern "C" f32 ui_func_003bdc10(s32 primary_id, s32 a1);

// DECOMP_FUNC(0x003bdcd8, 2180)
extern "C" s32 camp_func_003bdcd8(s32 out_mode, u32 skill_arg, u32 ctx2_arg,
                                  u32 item_arg, s32 primary_id,
                                  s32 secondary_id, s32 unused_arg, s32 a7,
                                  f32 scale) {
    (void)unused_arg;
    u8* ui = static_cast<u8*>(ui_func_00293c98());
    const u8* skill = battle_func_002ae3f0(skill_arg);
    const u8* item = camp_func_002b4854(item_arg);
    u8* primary_row = ui_func_00282b94(ui, primary_id);
    u8* secondary_row = ui_func_00282b94(ui, secondary_id);

    u8 view[0x24];
    camp_func_002475e4(view, ui, primary_row);

    s32 r4 = -1;
    s32 r5 = -1;
    s32 r7 = 1;

    if (view[0x1Du] == 0u && view[0x1Eu] != 0u) {
        return -1;
    }

    auto apply_affinities = [&](s32 val) -> s32 {
        if ((*reinterpret_cast<const u16*>(primary_row + 0x1C6u) & 0x200u) != 0u) {
            val -= (val * 25) / 100;
        }
        if ((*reinterpret_cast<const u16*>(secondary_row + 0x1C6u) & 0x80u) != 0u) {
            val += (val * 25) / 100;
        }
        return val;
    };

    auto count_status_slots = [&]() -> s32 {
        s32 cnt = 0;
        for (s32 slot = 0; slot < 18; ++slot) {
            if (slot >= 8 && slot <= 16) {
                continue;
            }
            u16 w = *reinterpret_cast<const u16*>(secondary_row + 0x1F2u + slot * 2);
            if ((w & 0xFC00u) != 0u) {
                u32 cat = static_cast<u32>(w) >> 10;
                if (cat != 5u && cat != 2u) {
                    ++cnt;
                }
            }
        }
        return cnt;
    };

    auto clamp_r5 = [&]() {
        if (secondary_row != nullptr) {
            if ((*reinterpret_cast<const u16*>(secondary_row + 0x1C6u) & 8u) != 0u && r5 > 1) {
                r5 = 1;
            } else if (r5 < 0) {
                r5 = 1;
            }
        } else {
            const u8* rec = camp_func_002a89e4(secondary_id - 0x6D);
            if (camp_func_0029ee4c(rec, 3) != 0 && r5 > 1) {
                r5 = 1;
            } else if (r5 < 0) {
                r5 = 1;
            }
        }
    };

    if (skill != nullptr) {
        u32 sk38 = *reinterpret_cast<const u32*>(skill + 0x38u);
        if ((sk38 & 0x8000u) != 0u || (sk38 & 0x7F0000u) != 0u) {
            return -1;
        }
        u16 sk2c = *reinterpret_cast<const u16*>(skill + 0x2Cu);
        f32 f_sk2c = static_cast<f32>(sk2c);
        f32 f_scale = scale;
        u8 kind = skill[0x23u];

        switch (kind) {
        case 0: {
            r4 = *reinterpret_cast<const u16*>(skill + 0x4Cu);
            if (r4 != 0) {
                if (skill[0x4Eu] != 0u) {
                    r4 *= count_status_slots();
                    if (r4 >= 1000) {
                        r4 = 999;
                    }
                }
                r7 = 0;
            } else {
                r4 = ui_func_003bedd0(
                    skill_arg, 0, primary_id, secondary_id, f_sk2c, f_scale, 0,
                    static_cast<s8>(view[0x20u]), static_cast<s8>(view[0x1Fu]));
                r4 = apply_affinities(r4);
            }
            break;
        }
        case 1: {
            if ((sk38 & 0x800000u) != 0u) {
                r4 = static_cast<s32>(*reinterpret_cast<const s16*>(secondary_row + 0x1B4u)) - 1;
                r7 = 0;
            } else if (skill[0x49u] != 0u) {
                s32 hp = *reinterpret_cast<const s16*>(secondary_row + 0x1B4u);
                s32 round_up = (hp - ((hp + (static_cast<u32>(hp) >> 31)) & ~1)) > 0 ? 1 : 0;
                r4 = round_up + (hp / 2);
                r7 = 0;
            } else if (skill[0x47u] != 0u) {
                s32 hp = *reinterpret_cast<const s16*>(secondary_row + 0x1B4u);
                r4 = (hp * static_cast<s32>(skill[0x47u])) / 100;
                r7 = 0;
            } else {
                r4 = *reinterpret_cast<const u16*>(skill + 0x4Cu);
                if (r4 != 0) {
                    if (skill[0x4Eu] != 0u) {
                        r4 *= count_status_slots();
                        if (r4 >= 1000) {
                            r4 = 999;
                        }
                    }
                    r7 = 0;
                } else {
                    r4 = ui_func_003beb40(
                        skill_arg, primary_id, secondary_id,
                        static_cast<s8>(view[0x20u]), static_cast<s8>(view[0x1Fu]),
                        f_sk2c, f_scale);
                    if (view[0x1Du] != 0u) {
                        r4 /= 3;
                        if (r4 > 100) {
                            r4 = 100;
                        }
                    }
                    r4 = apply_affinities(r4);
                }
            }
            break;
        }
        case 3: {
            u16 sk36 = *reinterpret_cast<const u16*>(skill + 0x36u);
            if ((sk36 & 0x0FFFu) == 0x0FA0u) {
                if (secondary_row != nullptr) {
                    r5 = *reinterpret_cast<const s16*>(secondary_row + 0x1B6u);
                } else {
                    const u8* rec = camp_func_002a89e4(secondary_id - 0x6D);
                    r5 = *reinterpret_cast<const s16*>(rec + 0x0Eu);
                }
                r7 = 0;
                clamp_r5();
            } else if (skill[0x43u] != 0u) {
                s32 pct = static_cast<s32>(skill[0x43u]);
                if (secondary_row != nullptr) {
                    r5 = (static_cast<s32>(*reinterpret_cast<const s16*>(secondary_row + 0x1B6u)) * pct) / 100;
                } else {
                    const u8* rec = camp_func_002a89e4(secondary_id - 0x6D);
                    r5 = (static_cast<s32>(*reinterpret_cast<const s16*>(rec + 0x0Eu)) * pct) / 100;
                }
                r7 = 0;
                clamp_r5();
            } else {
                f32 base_f = static_cast<f32>(sk36 & 0x0FFFu);
                u8* ui_cur = static_cast<u8*>(ui_func_00293c98());
                const u32* p_flags = reinterpret_cast<const u32*>(ui_func_00282b94(ui_cur, primary_id));
                s32 bonus = 0;
                if ((*p_flags & 2u) != 0u) {
                    const u8* sk_obj = battle_func_002ae3f0(skill_arg);
                    if (sk_obj != nullptr) {
                        bonus = func_0028412c(sk_obj, script_vm_func_002ae394(skill_arg), 2);
                    }
                }
                f32 mult = ui_func_003bdc10(primary_id, 0x14);
                r5 = static_cast<s32>(base_f * (mult * 1.0f) + 0.0f + static_cast<f32>(bonus));
                clamp_r5();
                r7 = 0;
            }
            break;
        }
        case 8: {
            if (skill[0x44u] != 0u) {
                if (a7 == 5) {
                    s32 v = *reinterpret_cast<const s16*>(secondary_row + 0x1B4u);
                    r4 = (v == 1) ? 0 : (v - 1);
                } else {
                    u16 v = *reinterpret_cast<const u16*>(secondary_row + 0x1B4u);
                    r4 = (v == 1u) ? 0 : 1;
                }
                r7 = 0;
            }
            break;
        }
        default:
            break;
        }
    } else if (item != nullptr) {
        u16 it64 = *reinterpret_cast<const u16*>(item + 0x64u);
        if (it64 != 0u) {
            r5 = static_cast<s32>(it64);
            r7 = 0;
        }
        if (item[0x68u] != 0u) {
            s32 mul_val = 0;
            if (secondary_id < 0x6D) {
                const u8* rec = ui_func_0027dca0(ui, secondary_id);
                mul_val = static_cast<s32>(*reinterpret_cast<const s16*>(rec + 0xEAu)) * static_cast<s32>(item[0x68u]);
            } else {
                const u8* rec = camp_func_002a89e4(secondary_id - 0x6D);
                mul_val = static_cast<s32>(*reinterpret_cast<const s16*>(rec + 0x0Eu)) * static_cast<s32>(item[0x68u]);
            }
            r5 = static_cast<s32>(static_cast<f32>(mul_val) * 0.01f);
            r7 = 0;
        }
        if (secondary_id < 0x6D) {
            if ((*reinterpret_cast<const u16*>(secondary_row + 0x1C6u) & 8u) != 0u && r5 > 1) {
                r5 = 1;
            }
        } else {
            const u8* rec = camp_func_002a89e4(secondary_id - 0x6D);
            if (camp_func_0029ee4c(rec, 3) != 0 && r5 > 1) {
                r5 = 1;
            }
        }
    } else {
        u32 p0 = *reinterpret_cast<const u32*>(primary_row);
        s32 mode;
        if ((p0 & 6u) != 0u) {
            mode = (engine_func_002b47cc(ctx2_arg)[0x52u] == 2u) ? 1 : 2;
        } else {
            mode = (*reinterpret_cast<const u16*>(view + 2) == 1u) ? 2 : 1;
        }
        s32 base_int = *reinterpret_cast<const s16*>(view + 0x0Au);
        r4 = ui_func_003bedd0(
            0u, mode, primary_id, secondary_id, 1.0f, scale, base_int,
            static_cast<s8>(view[0x20u]), static_cast<s8>(view[0x1Fu]));
        r4 = apply_affinities(r4);
    }

    if ((*reinterpret_cast<const u32*>(ui + 0x44A0u) & 0x40000u) == 0u) {
        if (r7 != 0 && r4 > 0) {
            if ((*reinterpret_cast<const u32*>(ui + 0x44ACu) & 0x40u) == 0u &&
                (*reinterpret_cast<const u32*>(ui + 0xE0u) & 0x20000000u) == 0u) {
                r4 += static_cast<s32>(script_vm_func_0023ec3c(0x0Fu));
            }
        }
    }

    if (out_mode == 0) {
        return r5;
    }

    if (view[0x1Du] != 0u) {
        s32 cap = *reinterpret_cast<const s16*>(secondary_row + 0x1B6u);
        if (r4 > cap) {
            r4 = cap;
        }
    }
    return r4;
}
