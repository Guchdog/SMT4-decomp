#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kGlobalUiWorkPtrAddr = 0x00435D18u;
constexpr u32 kGlobal00435D48PtrAddr = 0x00435D48u;

template <typename T>
inline T read_at(const void* base, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

template <typename T>
inline void write_at(void* base, std::size_t offset, T value) {
    *reinterpret_cast<T*>(static_cast<u8*>(base) + offset) = value;
}

inline u8* ptr_at(void* base, std::size_t offset) {
    return static_cast<u8*>(base) + offset;
}

inline u8* read_global_ptr(u32 addr) {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(addr));
}

// External callee wrappers (pinned VAs)
inline s32 func_00227dc4(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00227DC4u)(a0, a1);
}

inline void ui_func_00227df4(void* a0, void* a1, s32 a2, s32 a3, s32 s0) {
    reinterpret_cast<void (*)(void*, void*, s32, s32, s32)>(0x00227DF4u)(
        a0, a1, a2, a3, s0);
}

inline void ui_func_00227eac(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x00227EACu)(a0);
}

inline s32 ui_func_00227f04(void* a0, s32 a1) {
    return reinterpret_cast<s32 (*)(void*, s32)>(0x00227F04u)(a0, a1);
}

inline s32 engine_func_00227f50(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00227F50u)(a0);
}

inline s32 engine_func_00227fe0(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00227FE0u)(a0);
}

inline u8* engine_func_00228060(void* a0, s32 a1) {
    return reinterpret_cast<u8* (*)(void*, s32)>(0x00228060u)(a0, a1);
}

inline s32 ui_func_00228140(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x00228140u)(a0);
}

inline s32 ui_func_00228244(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00228244u)(a0);
}

inline s32 ui_func_002282a0(void* a0, u32 a1) {
    return reinterpret_cast<s32 (*)(void*, u32)>(0x002282A0u)(a0, a1);
}

inline s32 ui_func_00228338(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00228338u)(a0);
}

inline s32 ui_func_002283b4(
    s32 a0, s32 a1, s32 a2, s32 a3, s32 s0, s32 s1, s32 s2, u8* s3) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, s32, s32, s32, u8*)>(0x002283B4u)(
        a0, a1, a2, a3, s0, s1, s2, s3);
}

inline s32 ui_func_0022899c(s32 a0, s32 a1, s32 a2) {
    return reinterpret_cast<s32 (*)(s32, s32, s32)>(0x0022899Cu)(a0, a1, a2);
}

inline void script_vm_func_00228ac4(void* a0, s32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, s32, u32)>(0x00228AC4u)(a0, a1, a2);
}

inline f32 func_00228b14(s32 a0, s32 a1, f32 s0) {
    return reinterpret_cast<f32 (*)(s32, s32, f32)>(0x00228B14u)(a0, a1, s0);
}

inline s32 ui_func_00228b30(
    s32 a0, s32 a1, s32 a2, s32 a3, f32 s0_f, s32 s0, s32 s1) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, f32, s32, s32)>(0x00228B30u)(
        a0, a1, a2, a3, s0_f, s0, s1);
}

inline void func_00229888(void* a0, void* a1, s32 a2, s32 a3, s32 s0, s32 s1) {
    reinterpret_cast<void (*)(void*, void*, s32, s32, s32, s32)>(0x00229888u)(
        a0, a1, a2, a3, s0, s1);
}

inline s32 ui_func_00229aa8(void* a0, void* a1, s32 a2) {
    return reinterpret_cast<s32 (*)(void*, void*, s32)>(0x00229AA8u)(a0, a1, a2);
}

inline void battle_func_00229bd0(s32 a0, void* a1, s32 a2, s32 a3, s32 s0) {
    reinterpret_cast<void (*)(s32, void*, s32, s32, s32)>(0x00229BD0u)(
        a0, a1, a2, a3, s0);
}

inline void ui_func_0022aa5c(void* a0, s32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, s32, u32)>(0x0022AA5Cu)(a0, a1, a2);
}

inline void func_0023c22c(void* a0, void* a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(void*, void*, s32, s32)>(0x0023C22Cu)(a0, a1, a2, a3);
}

inline void func_0023c2b0(void* a0, s32 a1, s32 a2, s32 a3, s32 s0) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(0x0023C2B0u)(
        a0, a1, a2, a3, s0);
}

inline void script_vm_func_0023c794(void* a0, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(void*, s32, s32)>(0x0023C794u)(a0, a1, a2);
}

inline u8* func_0023c7e0(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x0023C7E0u)(a0);
}

inline s32 script_vm_func_0023de18() {
    return reinterpret_cast<s32 (*)()>(0x0023DE18u)();
}

inline s32 script_vm_func_0023de58(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x0023DE58u)(a0);
}

inline void battle_func_00240660(s32 a0, void* a1, void* a2, s32 a3, s32 s0) {
    reinterpret_cast<void (*)(s32, void*, void*, s32, s32)>(0x00240660u)(
        a0, a1, a2, a3, s0);
}

inline s32 script_vm_func_00245e2c(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x00245E2Cu)(a0);
}

inline void battle_func_002461ec(s32 a0, s32 a1, void* a2, void* a3, s32 s0) {
    reinterpret_cast<void (*)(s32, s32, void*, void*, s32)>(0x002461ECu)(
        a0, a1, a2, a3, s0);
}

inline void camp_func_002475e4(void* a0, void* a1, void* a2) {
    reinterpret_cast<void (*)(void*, void*, void*)>(0x002475E4u)(a0, a1, a2);
}

inline u8* battle_func_00249b0c(void* a0) {
    return reinterpret_cast<u8* (*)(void*)>(0x00249B0Cu)(a0);
}

inline void battle_func_00250800(
    s32 a0, s32 a1, u32 a2, s32 a3, s32 s0, s32 s1, s32 s2) {
    reinterpret_cast<void (*)(s32, s32, u32, s32, s32, s32, s32)>(0x00250800u)(
        a0, a1, a2, a3, s0, s1, s2);
}

inline void script_vm_func_00255318(s32 a0, s32 a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(0x00255318u)(a0, a1, a2, a3);
}

inline s32 script_vm_func_00255398(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00255398u)(a0, a1);
}

inline void battle_func_002553ec(
    s32 a0,
    void* a1,
    void* a2,
    s32 a3,
    s32 w0,
    s32 w1,
    s32 w2,
    s32 w3,
    s32 w4,
    s32 w5,
    s32 w6,
    s32 w7,
    s32 w8,
    s32 w9,
    s32 w10,
    s32 w11,
    s32 w12,
    s32 w13,
    s32 w14,
    s32 w15,
    s32 w16,
    s32 w17,
    s32 w18,
    s32 w19,
    s32 w20) {
    reinterpret_cast<void (*)(
        s32,
        void*,
        void*,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32,
        s32)>(0x002553ECu)(
        a0,
        a1,
        a2,
        a3,
        w0,
        w1,
        w2,
        w3,
        w4,
        w5,
        w6,
        w7,
        w8,
        w9,
        w10,
        w11,
        w12,
        w13,
        w14,
        w15,
        w16,
        w17,
        w18,
        w19,
        w20);
}

inline void battle_func_0027e1a0(
    s32 a0,
    void* a1,
    void* a2,
    s32 a3,
    s32 w0,
    s32 w1,
    s32 w2,
    s32 w3,
    s32 w4,
    s32 w5,
    s32 w6,
    s32 w7,
    s32 w8) {
    reinterpret_cast<void (*)(
        s32, void*, void*, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32)>(0x0027E1A0u)(
        a0, a1, a2, a3, w0, w1, w2, w3, w4, w5, w6, w7, w8);
}

inline s32 battle_func_0027e658(void* a0, void* a1, s32 a2) {
    return reinterpret_cast<s32 (*)(void*, void*, s32)>(0x0027E658u)(a0, a1, a2);
}

inline u8* script_vm_func_0027eb98(void* a0) {
    return reinterpret_cast<u8* (*)(void*)>(0x0027EB98u)(a0);
}

inline u32* ui_func_00282b94(void* a0, s32 a1) {
    return reinterpret_cast<u32* (*)(void*, s32)>(0x00282B94u)(a0, a1);
}

inline s32 ui_func_00282c0c(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00282C0Cu)(a0);
}

inline u8* camp_func_002840b8(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002840B8u)(a0);
}

inline s32 battle_func_002934d4(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002934D4u)(a0);
}

inline u8* battle_func_002ae3f0(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002AE3F0u)(a0);
}

inline s32 ui_func_003bce98(
    s32 a0, s32 a1, s32 a2, s32 a3, f32 s0_f, s32 s0) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, f32, s32)>(0x003BCE98u)(
        a0, a1, a2, a3, s0_f, s0);
}

inline f32 func_003bcfc8(s32 a0, f32 s0) {
    return reinterpret_cast<f32 (*)(s32, f32)>(0x003BCFC8u)(a0, s0);
}

inline s32 ui_func_003bd34c(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x003BD34Cu)(a0);
}

inline f32 ui_func_003bd400(s32 a0, s32 a1) {
    return reinterpret_cast<f32 (*)(s32, s32)>(0x003BD400u)(a0, a1);
}

inline s32 ui_func_003bd508(
    s32 a0, s32 a1, s32 a2, s32 a3, f32 s0_f, s32 s0, s32 s1) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, f32, s32, s32)>(0x003BD508u)(
        a0, a1, a2, a3, s0_f, s0, s1);
}

inline s32 camp_func_003bdcd8(
    s32 a0, s32 a1, s32 a2, s32 a3, f32 s0_f, s32 s0, s32 s1, s32 s2, s32 s3) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, f32, s32, s32, s32, s32)>(
        0x003BDCD8u)(a0, a1, a2, a3, s0_f, s0, s1, s2, s3);
}

inline s32 ui_func_003be55c(
    s32 a0, s32 a1, s32 a2, s32 a3, f32 s0_f, s32 s0, s32 s1, s32 s2) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, f32, s32, s32, s32)>(
        0x003BE55Cu)(a0, a1, a2, a3, s0_f, s0, s1, s2);
}

inline f32 ui_func_003beaf0(s32 a0, s32 a1) {
    return reinterpret_cast<f32 (*)(s32, s32)>(0x003BEAF0u)(a0, a1);
}

inline f32 ui_func_003bed80(s32 a0, s32 a1) {
    return reinterpret_cast<f32 (*)(s32, s32)>(0x003BED80u)(a0, a1);
}

inline s32 script_vm_func_003c85dc() {
    return reinterpret_cast<s32 (*)()>(0x003C85DCu)();
}

inline void ui_func_003d0cf4(void* a0, void* a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(void*, void*, s32, s32)>(0x003D0CF4u)(a0, a1, a2, a3);
}

inline s32 ui_func_003dccfc(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x003DCCFCu)(a0);
}

inline void battle_func_003ddc80(
    s32 a0, void* a1, s32 a2, void* a3, s32 s0, s32 s1) {
    reinterpret_cast<void (*)(s32, void*, s32, void*, s32, s32)>(0x003DDC80u)(
        a0, a1, a2, a3, s0, s1);
}

inline s32 calc_result_code(s32 mode, s32 hit_res, s32 orig_s2, s32 orig_s3, s32 val) {
    if (mode == 0) {
        switch (hit_res) {
        case 0:
        case 3:
            return (val >= 0) ? val : 0;
        case 1:
            return (val >= 3) ? val : 3;
        case 2:
            return (val >= 2) ? val : 2;
        case 4:
            return (val >= 4) ? val : 4;
        default:
            return hit_res;
        }
    }
    if (mode == 1) {
        if (func_00227dc4(orig_s2, orig_s3) != 0) {
            return (val >= 0) ? val : 0;
        }
        return (val >= 7) ? val : 7;
    }
    if (mode == 2) {
        if (func_00227dc4(orig_s2, orig_s3) != 0) {
            return (val >= 0) ? val : 0;
        }
        return (val >= 8) ? val : 8;
    }
    if (mode == 3) {
        if (func_00227dc4(orig_s2, orig_s3) != 0) {
            return (val >= 0) ? val : 0;
        }
        return (val >= 6) ? val : 6;
    }
    return mode;
}

} // namespace

extern "C" s32 Btl_ActionCalc(
    void* action,
    void* btl_ctx,
    s32 mode,
    s32 a3,
    f32 s0_f,
    s32 arg_s0,
    s32 arg_s1,
    s32 arg_s2,
    s32 arg_s3,
    s32 arg_s4,
    s32 arg_s5,
    s32 arg_s6,
    s32* arg_s7) {
    s32 cur_target = arg_s3;
    s32 hit_count = arg_s4;
    s32 cur_delay = arg_s5;
    const s32 orig_s3 = arg_s3;
    const s32 orig_s2 = arg_s2;

    u8* const a3_obj = battle_func_002ae3f0(a3);
    s32 v_ec = 1;
    s32 v_f0 = 0;
    s32 v_c0 = 0;
    s32 v_b0 = 0;
    s32 v_dc = 0;
    s32 v_bc = 0;
    s32 v_88 = 0;
    s32 v_d4 = 0;
    s32 v_e0 = 0;
    s32 v_c8 = read_at<s32>(btl_ctx, 0x594);

    f32 s16_f = ui_func_003bd400(arg_s2, cur_target) * s0_f;
    const f32 s17_zero = 0.0f;

    s32 v_104 = ui_func_003bd508(a3, arg_s0, arg_s1, arg_s2, s16_f, cur_target, 0);
    s32 v_9c = ui_func_003bce98(a3, arg_s1, arg_s2, cur_target, s16_f, 0);
    s32 v_80 = 0;

    const u32 saved_584 = read_at<u32>(btl_ctx, 0x584);
    s32 hit_res = ui_func_00228b30(a3, arg_s0, arg_s1, arg_s2, s16_f, cur_target, 0);
    if (mode == 1) {
        write_at<u32>(btl_ctx, 0x584, saved_584);
    }
    if (hit_res == 1) {
        s16_f = func_00228b14(arg_s2, 1, s16_f);
    } else if (hit_res == 2) {
        s16_f = func_003bcfc8(arg_s2, s16_f);
    }

    if (read_at<u32>(btl_ctx, 0x30) == 4u) {
        u8* const obj_2840b8 = camp_func_002840b8(read_at<s32>(btl_ctx, 0x580));
        if (obj_2840b8 != nullptr) {
            const u8 mult = read_at<u8>(obj_2840b8, 0x2D);
            if (mult != 0u) {
                s16_f *= static_cast<f32>(mult) * 0.01f;
            }
        }
    }

    const f32 s19_f = 3.0f;
    const f32 s18_f = ((read_at<u32>(btl_ctx, 0x00) & 0x100u) != 0u) ? s19_f : 1.0f;

    u8 v_e4 = 0;
    s32 r5_flag = 0;
    s32 v_100 = 0;
    s32 v_f4 = 0;
    s32 v_f8 = 0;

    if (mode == 1) {
        u32* const unit_flags_ptr = ui_func_00282b94(read_at<u8*>(action, 0), cur_target);
        if ((read_at<u32>(unit_flags_ptr, 0) & 0x80000000u) != 0u) {
            v_f8 = 1;
        }
        if (ui_func_0022899c(cur_target, mode, hit_res) != 0) {
            ui_func_0022aa5c(read_at<u8*>(action, 0), cur_target, 1u);
        }
        ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 0u);
        func_00229888(action, btl_ctx, cur_target, cur_delay, 0xF, 0x1E);
        cur_target = arg_s2;
        cur_delay += 0xD;
        v_ec = 0;
        hit_count = 1;
        const s32 ret_2283b4 = ui_func_002283b4(
            a3,
            arg_s0,
            read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0x14C),
            cur_target,
            arg_s2,
            0,
            0,
            &v_e4);
        if (a3_obj != nullptr) {
            const u32 bits = (read_at<u32>(a3_obj, 0x28) << 15) >> 27;
            if ((bits == 6u || bits == 7u) &&
                (ret_2283b4 == 1 || ret_2283b4 == 2 || ret_2283b4 == 3)) {
                v_f4 = 1;
            }
        }
        v_104 = ui_func_003bd508(a3, arg_s0, arg_s1, arg_s2, s16_f, cur_target, 0);
        if (hit_res == 1) {
            s16_f = func_00228b14(arg_s2, 0, s16_f);
        }
        hit_res = 0;
        script_vm_func_00228ac4(action, cur_target, 3u);
    } else if (mode == 2) {
        if (ui_func_0022899c(cur_target, mode, hit_res) != 0) {
            ui_func_0022aa5c(read_at<u8*>(action, 0), cur_target, 1u);
        }
        ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 0u);
        func_00229888(action, btl_ctx, cur_target, cur_delay, 0xF, 0x1E);
        hit_count = 1;
        cur_delay += 0xD;
        v_104 = 0;
        v_ec = 0;
        v_f0 = 1;
    } else if (mode == 3) {
        if (ui_func_0022899c(cur_target, mode, hit_res) != 0) {
            ui_func_0022aa5c(read_at<u8*>(action, 0), cur_target, 1u);
        }
        ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 0u);
        v_ec = 0;
        v_104 = 0;
        v_100 = 0x10000;
        hit_count = 1;
    } else {
        u8* const obj_23c7e0 = func_0023c7e0(a3);
        if (obj_23c7e0 == nullptr ||
            (read_at<u32>(obj_23c7e0, 8) & 4u) == 0u ||
            v_9c != 0) {
            script_vm_func_00228ac4(action, cur_target, 3u);
        }
    }

    // 0x003ccef4
    if (cur_target < 0x6D) {
        u8* const act0 = read_at<u8*>(action, 0);
        u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
        u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
        const s16 unit_idx = read_at<s16>(arr_1e98, 0x60 + cur_target * 0x114);
        if ((read_at<u32>(arr_1fc0, unit_idx * 0x288) & 0x40u) != 0u) {
            hit_count = 0;
            if (mode == 1 && orig_s3 < 0x6D) {
                if (ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr)) < 0) {
                    battle_func_00250800(0, 0, 0x010001CDu, 0, 1, 0, 0);
                } else {
                    u8* const a0_ptr = read_at<u8*>(action, 0);
                    u8* const a_1e98 = read_at<u8*>(a0_ptr, 0x1E98);
                    const s32 s3_idx69 = orig_s3 * 69;
                    const u32 fl = read_at<u32>(a_1e98, 0x50 + s3_idx69 * 4);
                    const s32 sl_arg = ((fl & 0x400u) != 0u) ? 0 : 2;
                    const s32 t_mul = ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr)) * arg_s6;
                    const s32 t_base = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr));
                    battle_func_00240660(
                        t_base + t_mul,
                        btl_ctx,
                        ptr_at(a_1e98, s3_idx69 * 4),
                        0,
                        sl_arg);
                    if (v_f8 != 0) {
                        const s32 t_base2 = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr));
                        battle_func_00229bd0(t_base2 + t_mul, btl_ctx, 0, 0x23, 1);
                    }
                }
            }
        }
    }

    // 0x003cd284
    u8* const btl_slot = ptr_at(btl_ctx, 0x900 + cur_target * 10);
    const s32 slot_d0 = read_at<u16>(btl_slot, 0xD0);
    if (slot_d0 > cur_delay) {
        cur_delay = slot_d0;
    }
    const s32 orig_hit_res = hit_res;

    s32 v_124 = 0;
    s32 v_128 = 0;
    s32 v_12c = 0;
    u32* v_d8 = nullptr;
    s32 r7_hp = 0;
    s32 r8_mp = -1;
    s32 sl_time = 0;

    if (hit_count > 0) {
        const s32 cur_target_idx69 = cur_target * 69;
        const s32 orig_s3_idx69 = orig_s3 * 69;
        const s32 off_5c = 0x5C + cur_target_idx69 * 4;
        const s32 orig_s3_off50 = 0x50 + orig_s3_idx69 * 4;
        const s32 off_50 = 0x50 + cur_target_idx69 * 4;
        const s32 off_60 = 0x60 + cur_target_idx69 * 4;
        const s32 last_hit_idx = hit_count - 1;

        for (s32 hit_idx = 0; hit_idx < hit_count; ++hit_idx) {
            if (hit_idx > 0 && hit_res == 1 && orig_hit_res == 1) {
                hit_res = 0;
                s16_f = func_00228b14(arg_s2, 0, s16_f);
            }

            s32 v_sp10 = 1;
            u8 skill_buf[0x24];
            camp_func_002475e4(skill_buf, read_at<u8*>(action, 0), read_at<u8*>(btl_ctx, 0x20));

            r5_flag = ((static_cast<u32>(v_104) & 2u) != 0u) ? 1 : 0;
            r7_hp = camp_func_003bdcd8(
                1, a3, arg_s0, arg_s1, s16_f, arg_s2, cur_target, hit_count, hit_res);
            s32 v_94 = camp_func_003bdcd8(
                0, a3, arg_s0, arg_s1, s16_f, arg_s2, cur_target, hit_count, hit_res);
            r8_mp = ui_func_003be55c(1, a3, arg_s0, arg_s1, s16_f, arg_s2, cur_target, hit_count);
            s32 v_7c = ui_func_003be55c(0, a3, arg_s0, arg_s1, s16_f, arg_s2, cur_target, hit_count);

            u8* const act0 = read_at<u8*>(action, 0);
            if ((read_at<u32>(act0, 0x44A0) & 0x80000u) != 0u) {
                u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
                const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                if (unit_idx >= 0) {
                    u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
                    if ((read_at<u32>(arr_1fc0, unit_idx * 0x288) & 0x10u) != 0u) {
                        if (r7_hp >= 0) {
                            r7_hp = 1;
                        }
                        if (r8_mp >= 0) {
                            r8_mp = 1;
                        }
                    }
                }
            } else if ((read_at<u32>(act0, 0x44A8) & 0x20u) != 0u) {
                if (r7_hp >= 0) {
                    r7_hp = 99999;
                }
                if (v_94 >= 0) {
                    v_94 = 99999;
                }
                if (r8_mp >= 0) {
                    r8_mp = 99999;
                }
                if (v_7c >= 0) {
                    v_7c = 99999;
                }
            } else {
                const s32 cap_4a50 = read_at<s32>(act0, 0x4A50);
                if (cap_4a50 != 0) {
                    if (r7_hp >= 0) {
                        r7_hp = cap_4a50;
                    }
                    if (v_94 >= 0) {
                        v_94 = cap_4a50;
                    }
                    if (r8_mp >= 0) {
                        r8_mp = cap_4a50;
                    }
                    if (v_7c >= 0) {
                        v_7c = cap_4a50;
                    }
                }
            }

            // 0x003cd4f8
            if (v_f0 != 0) {
                if (r7_hp >= 0) {
                    v_94 = (v_94 >= 0) ? (v_94 + r7_hp) : r7_hp;
                    u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
                    const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                    if (unit_idx >= 0) {
                        u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
                        if ((read_at<u16>(arr_1fc0, 0x1C6 + unit_idx * 0x288) & 8u) != 0u &&
                            v_94 > 1) {
                            v_94 = 1;
                        }
                    }
                }
                if (r8_mp >= 0) {
                    v_7c = (v_7c >= 0) ? (v_7c + r8_mp) : r8_mp;
                    u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
                    const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                    if (unit_idx >= 0) {
                        u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
                        if ((read_at<u16>(arr_1fc0, 0x1C6 + unit_idx * 0x288) & 8u) != 0u &&
                            v_7c > 1) {
                            v_7c = 1;
                        }
                    }
                }
                r7_hp = -1;
                r8_mp = -1;
                if (r5_flag == 1) {
                    r5_flag = 0;
                }
            } else {
                if (r7_hp >= 100000) {
                    r7_hp = 99999;
                }
                if (r8_mp >= 100000) {
                    r8_mp = 99999;
                }
            }

            // 0x003cd5fc
            if (v_100 == 0x10000) {
                r7_hp = -1;
                r8_mp = -1;
                if (r5_flag != 0) {
                    r5_flag = 0;
                }
            } else if (r7_hp > 0) {
                if (script_vm_func_00255398(cur_target, 0x1C) > 0) {
                    r7_hp = 0;
                }
            }

            // 0x003cd624
            if (mode == 1 || mode == 2) {
                if (orig_s3 < 0x6D) {
                    void* const ui_work = read_global_ptr(kGlobalUiWorkPtrAddr);
                    if (ui_func_00228338(ui_work) < 0) {
                        if (mode == 1) {
                            battle_func_00250800(0, 0, 0x010001CDu, 0, 1, 0, 0);
                        } else if (mode == 2) {
                            battle_func_00250800(0, 0, 0x010001CEu, 0, 1, 0, 0);
                        }
                    } else {
                        u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                        const u32 fl = read_at<u32>(a_1e98, orig_s3_off50);
                        const s32 sl_arg = ((fl & 0x400u) != 0u) ? 0 : 2;
                        const s32 t_mul = ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr)) * (arg_s6 + hit_idx);
                        const s32 t_base = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr));
                        battle_func_00240660(
                            t_base + t_mul,
                            btl_ctx,
                            ptr_at(a_1e98, orig_s3_idx69 * 4),
                            (mode == 1) ? 0 : 1,
                            sl_arg);
                        if (mode == 1 && v_f8 != 0) {
                            const s32 t_base2 = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr));
                            battle_func_00229bd0(t_base2 + t_mul, btl_ctx, 0, 0x23, 1);
                        }
                    }
                }
            } else if (mode == 3) {
                if (orig_s3 < 0x6D) {
                    void* const ui_work = read_global_ptr(kGlobalUiWorkPtrAddr);
                    const s32 t_2282a0 = ui_func_002282a0(ui_work, 1u);
                    const s32 t_mul = ui_func_00282c0c(ui_work) * (arg_s6 + hit_idx);
                    script_vm_func_00255318(orig_s3, 1, 1, 0);
                    u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                    sl_time = t_mul + t_2282a0;
                    battle_func_002461ec(sl_time, 0, btl_ctx, ptr_at(a_1e98, orig_s3_idx69 * 4), 4);
                    if (battle_func_002934d4(read_at<u8*>(action, 0)) != 0) {
                        battle_func_00250800(sl_time, 0, 0x010001EAu, 0, 1, 0, 0);
                    }
                }
            }

            // 0x003cd884
            if (v_f4 != 0 && orig_s3 < 0x6D) {
                void* const ui_work = read_global_ptr(kGlobalUiWorkPtrAddr);
                const s32 t_2282a0 = ui_func_002282a0(ui_work, 1u);
                const s32 t_mul = ui_func_00282c0c(ui_work) * (arg_s6 + hit_idx);
                script_vm_func_00255318(cur_target, 1, 1, 0);
                u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                sl_time = t_mul + t_2282a0;
                battle_func_002461ec(sl_time, 0, btl_ctx, ptr_at(a_1e98, cur_target_idx69 * 4), 4);
                if (battle_func_002934d4(read_at<u8*>(action, 0)) != 0) {
                    battle_func_00250800(sl_time, 0, 0x010001EAu, 0, 1, 0, 0);
                }
            }

            // 0x003cd954
            v_124 = 0;
            if ((hit_idx == last_hit_idx && v_104 != 0) || r7_hp >= 0 || r8_mp >= 0) {
                v_80 = v_104;
                v_124 = 1;
            }
            if (r5_flag == 1) {
                v_80 = 0;
                v_124 = 1;
            }

            if (v_124 != 0) {
                if (mode == 0 && read_at<u16>(skill_buf, 4) == 0u) {
                    v_dc = 1;
                }
                void* const ui_work = read_global_ptr(kGlobalUiWorkPtrAddr);
                const s32 t_282c0c = ui_func_00282c0c(ui_work);
                if (read_at<u32>(btl_ctx, 0x598) == 1u) {
                    const s32 t_2 = ui_func_00282c0c(ui_work);
                    u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                    sl_time = t_2 + read_at<s32>(a_1e98, off_5c);
                } else {
                    sl_time = t_282c0c * (arg_s6 + hit_idx);
                }
                if (battle_func_002934d4(read_at<u8*>(action, 0)) != 0) {
                    sl_time = 0;
                }
                ui_func_00228244(read_global_ptr(kGlobalUiWorkPtrAddr));

                if (r5_flag == 1) {
                    u8* const a0_p = read_at<u8*>(action, 0);
                    u8* const arr_1e98 = read_at<u8*>(a0_p, 0x1E98);
                    u8* const arr_1fc0 = read_at<u8*>(a0_p, 0x1FC0);
                    const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                    const s32 off_c8 = 0xC8 + unit_idx * 0x288;
                    if (read_at<s32>(arr_1fc0, off_c8) == 0) {
                        const s32 v_228140 = ui_func_00228140(cur_target);
                        if (v_228140 > 0) {
                            r5_flag = 0;
                            if ((static_cast<u32>(v_80) & 2u) != 0u) {
                                v_80 = 0;
                            }
                            r7_hp = read_at<u16>(btl_slot, 0xD4);
                            write_at<s32>(arr_1fc0, off_c8, v_228140);
                            u8* const a4a0 = ptr_at(read_at<u8*>(action, 0), 0x44A0);
                            v_sp10 = 0;
                            write_at<u32>(a4a0, 4, read_at<u32>(a4a0, 4) | 2u);
                            write_at<u32>(a4a0, 0, read_at<u32>(a4a0, 0));
                        }
                    }
                } else if (r7_hp > 0) {
                    const s32 cur_d4 = read_at<u16>(btl_slot, 0xD4);
                    if (cur_d4 <= r7_hp) {
                        u8* const a0_p = read_at<u8*>(action, 0);
                        u8* const arr_1e98 = read_at<u8*>(a0_p, 0x1E98);
                        u8* const arr_1fc0 = read_at<u8*>(a0_p, 0x1FC0);
                        const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                        const s32 off_c8 = 0xC8 + unit_idx * 0x288;
                        if (read_at<s32>(arr_1fc0, off_c8) == 0) {
                            const s32 v_228140 = ui_func_00228140(cur_target);
                            if (v_228140 > 0) {
                                write_at<s32>(arr_1fc0, off_c8, v_228140);
                                u8* const a4a0 = ptr_at(read_at<u8*>(action, 0), 0x44A0);
                                write_at<u32>(a4a0, 4, read_at<u32>(a4a0, 4) | 2u);
                            }
                        }
                    }
                }

                // 0x003cdb70
                if (r7_hp > 0) {
                    if (v_ec != 0) {
                        const s32 d4_val = read_at<u16>(btl_slot, 0xD4);
                        v_bc += (d4_val < r7_hp) ? d4_val : r7_hp;
                    }
                    const f32 drain_r = ui_func_003beaf0(arg_s2, cur_target);
                    if (drain_r > s17_zero) {
                        v_d4 += static_cast<s32>(static_cast<f32>(r7_hp) * drain_r);
                    }
                    if ((read_at<u32>(read_at<u8*>(action, 0), 0x44A8) & 4u) != 0u) {
                        if (ui_func_00229aa8(action, btl_ctx, cur_target) != 0) {
                            v_c8 = read_at<s32>(btl_ctx, 0x594);
                            r5_flag = 1;
                        }
                    } else {
                        s32 new_d4 = static_cast<s32>(read_at<u16>(btl_slot, 0xD4)) - r7_hp;
                        if (new_d4 < 0) {
                            new_d4 = 0;
                        }
                        write_at<u16>(btl_slot, 0xD4, static_cast<u16>(new_d4));
                        if (ui_func_00229aa8(action, btl_ctx, cur_target) != 0) {
                            v_c8 = read_at<s32>(btl_ctx, 0x594);
                            r5_flag = 1;
                        }
                    }
                }

                // 0x003cdc1c
                if (r8_mp > 0) {
                    if (v_ec != 0) {
                        v_c0 += r8_mp;
                    }
                    const f32 drain_m = ui_func_003bed80(arg_s2, cur_target);
                    if (drain_m > s17_zero) {
                        v_e0 += static_cast<s32>(static_cast<f32>(r8_mp) * drain_m);
                    }
                }

                // 0x003cdc78
                if ((read_at<u32>(read_at<u8*>(action, 0), 0x44A8) & 4u) != 0u &&
                    r5_flag != 0) {
                    r5_flag = 0;
                }
                v_d8 = ui_func_00282b94(read_at<u8*>(action, 0), cur_target);
                v_128 = 0;
                if (v_d8 != nullptr) {
                    const u32 fl = read_at<u32>(v_d8, 0);
                    if ((fl & 0x400000u) != 0u && r5_flag != 0) {
                        r5_flag = 0;
                    }
                    if ((fl & 0x100u) != 0u) {
                        v_128 = 1;
                    }
                }

                u8* const obj_228060 = engine_func_00228060(
                    read_global_ptr(kGlobalUiWorkPtrAddr), v_128);
                if (obj_228060 != nullptr && read_at<u16>(obj_228060, 0x12) == 4u) {
                    v_12c = sl_time;
                } else {
                    v_12c = 0;
                }

                s32 v_sp4 = 1;
                u32* const u_s2 = ui_func_00282b94(read_at<u8*>(action, 0), arg_s2);
                if ((read_at<u32>(u_s2, 0) & 0x20u) != 0u) {
                    v_sp4 = 0;
                }

                if (orig_s3 < 0x6D && (read_at<u32>(v_d8, 0) & 0x40000000u) != 0u) {
                    if (battle_func_002934d4(read_at<u8*>(action, 0)) == 0) {
                        script_vm_func_00255318(cur_target, 1, 1, 0);
                        u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                        const s32 s0_arg = ((read_at<u32>(a_1e98, off_50) & 0x400u) != 0u) ? 0 : 2;
                        const s32 t_228244 = ui_func_00228244(read_global_ptr(kGlobalUiWorkPtrAddr));
                        battle_func_00240660(
                            t_228244 + sl_time + 5,
                            btl_ctx,
                            ptr_at(a_1e98, cur_target_idx69 * 4),
                            10,
                            s0_arg);
                        const s32 t_228244_b = ui_func_00228244(read_global_ptr(kGlobalUiWorkPtrAddr));
                        battle_func_00229bd0(t_228244_b + sl_time + 10, btl_ctx, 0, 0x22, 0);
                    }
                    write_at<u32>(v_d8, 0xC4, 0u);
                    write_at<u32>(v_d8, 0, read_at<u32>(v_d8, 0) & ~0x40000000u);
                }

                // 0x003cde88
                if (mode == 0 &&
                    (read_at<u32>(v_d8, 4) & 1u) == 0u &&
                    (read_at<u32>(btl_ctx, 0) & 0x200u) == 0u) {
                    script_vm_func_00255318(cur_target, 3, 1, 0);
                    write_at<u32>(v_d8, 4, read_at<u32>(v_d8, 4) | 1u);
                }

                // 0x003cdee4
                if (read_at<u32>(read_at<u8*>(action, 0), 0x48B8) != 0u &&
                    *arg_s7 == 0) {
                    *arg_s7 = sl_time;
                }

                void* const ui_w2 = read_global_ptr(kGlobalUiWorkPtrAddr);
                const s32 t_3dccfc = ui_func_003dccfc(ui_w2) + sl_time;
                const s32 t_227fe0 = engine_func_00227fe0(ui_w2);
                const s32 t_2282a0 = ui_func_002282a0(ui_w2, 1u) + sl_time;
                const s32 t_227f50 = engine_func_00227f50(ui_w2) + sl_time;
                const s32 t_228244 = ui_func_00228244(ui_w2) + sl_time;
                const s32 t_227f04 = ui_func_00227f04(ui_w2, v_128) + v_12c;

                u8* const act_p = read_at<u8*>(action, 0);
                u8* const arr_1e98 = read_at<u8*>(act_p, 0x1E98);
                u8* const arr_1fc0 = read_at<u8*>(act_p, 0x1FC0);
                const s16 unit_idx = read_at<s16>(arr_1e98, off_60);
                const s32 val_1b6 = read_at<s16>(arr_1fc0, 0x1B6 + unit_idx * 0x288);
                const s32 slot_d4 = read_at<u16>(btl_slot, 0xD4);

                battle_func_002553ec(
                    0,
                    btl_ctx,
                    ptr_at(arr_1e98, cur_target_idx69 * 4),
                    hit_res,
                    r7_hp,
                    r8_mp,
                    -1,
                    slot_d4,
                    val_1b6,
                    v_80,
                    0,
                    r5_flag,
                    v_c8,
                    1,
                    (mode == 1) ? 2 : 0,
                    t_227f04,
                    t_228244,
                    t_227f50,
                    t_2282a0,
                    t_227fe0,
                    t_3dccfc,
                    v_sp4,
                    1,
                    0,
                    v_sp10);

                script_vm_func_00255318(cur_target, 2, r7_hp, 0);

                if (r8_mp == 0) {
                    u8* const vm_tbl = script_vm_func_0027eb98(action);
                    for (s32 idx = 0; idx < 0x85; ++idx) {
                        if (read_at<s32>(vm_tbl, 0x5A8 + idx * 8) == cur_target &&
                            read_at<s32>(vm_tbl, 0x5AC + idx * 8) == 3) {
                            write_at<s32>(vm_tbl, 0x5A8 + idx * 8, -1);
                            write_at<s32>(vm_tbl, 0x5AC + idx * 8, 0);
                        }
                    }
                    u8* const vm_tbl2 = script_vm_func_0027eb98(action);
                    for (s32 idx = 0; idx < 0x85; ++idx) {
                        if (read_at<s32>(vm_tbl2, 0x5A8 + idx * 8) < 0 &&
                            read_at<s32>(vm_tbl2, 0x5AC + idx * 8) == 0) {
                            write_at<s32>(vm_tbl2, 0x5A8 + idx * 8, cur_target);
                            write_at<s32>(vm_tbl2, 0x5AC + idx * 8, 2);
                            break;
                        }
                    }
                }

                // 0x003ce168
                if ((static_cast<u32>(v_104) & 2u) != 0u) {
                    if (ui_func_00229aa8(action, btl_ctx, cur_target) == 0) {
                        if (r5_flag != 0 &&
                            read_at<u16>(skill_buf, 2) != 6u &&
                            read_at<u16>(skill_buf, 2) != 7u) {
                            const s32 t_f04 = ui_func_00227f04(
                                read_global_ptr(kGlobalUiWorkPtrAddr), v_128);
                            battle_func_00229bd0(t_f04 + v_12c, btl_ctx, 0, 0x20, 1);
                        }
                    }
                }

                // 0x003ce1ec
                const s32 t_244 = ui_func_00228244(read_global_ptr(kGlobalUiWorkPtrAddr));
                const s32 cur_1c = read_at<s32>(btl_ctx, 0x1C);
                if (t_244 + sl_time > cur_1c) {
                    write_at<s32>(btl_ctx, 0x1C, t_244 + sl_time);
                }

                // 0x003ce210
                if (v_d8 != nullptr && (read_at<u32>(v_d8, 0) & 2u) != 0u && r7_hp > 0) {
                    const s32 v_3c85dc = script_vm_func_003c85dc();
                    if (v_3c85dc != 0) {
                        const s32 v_a0 = static_cast<s32>(
                            (static_cast<u64>(static_cast<u32>(r7_hp * v_3c85dc)) * 0x51EB851Fu) >> 37);
                        u8* const obj_249b0c = battle_func_00249b0c(read_at<u8*>(action, 0));
                        if (obj_249b0c != nullptr) {
                            const s16 s_idx = read_at<s16>(obj_249b0c, 8);
                            u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                            u8* const unit_98 = ptr_at(a_1e98, s_idx * 0x114);

                            void* const ui_w = read_global_ptr(kGlobalUiWorkPtrAddr);
                            const s32 c_3dccfc = ui_func_003dccfc(ui_w) + sl_time;
                            const s32 c_227fe0 = engine_func_00227fe0(ui_w);
                            const s32 c_2282a0 = ui_func_002282a0(ui_w, 1u) + sl_time;
                            const s32 c_227f50 = engine_func_00227f50(ui_w) + sl_time;
                            const s32 c_228244 = ui_func_00228244(ui_w) + sl_time;
                            const s32 c_227f04 = ui_func_00227f04(ui_w, 0) + v_12c;

                            const s16 s62 = read_at<s16>(unit_98, 0x62);
                            const s32 lr_d4 = read_at<u16>(btl_ctx, 0x900 + s62 * 10 + 0xD4);
                            const s32 r1_1b6 = read_at<s16>(obj_249b0c, 0x1B6);

                            battle_func_002553ec(
                                0,
                                btl_ctx,
                                unit_98,
                                0,
                                v_a0,
                                -1,
                                -1,
                                lr_d4,
                                r1_1b6,
                                0,
                                0,
                                0,
                                0,
                                1,
                                0,
                                c_227f04,
                                c_228244,
                                c_227f50,
                                c_2282a0,
                                c_227fe0,
                                c_3dccfc,
                                0,
                                1,
                                0,
                                1);
                        }
                    }
                }

                // 0x003ce398
                if (r5_flag == 1) {
                    const s32 t_f04 = ui_func_00227f04(
                        read_global_ptr(kGlobalUiWorkPtrAddr), v_128);
                    u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                    s32 param_9888 = t_f04;
                    if (a_1e98 + cur_target_idx69 * 4 != nullptr) {
                        param_9888 = t_f04 + read_at<s32>(a_1e98, off_5c) + cur_delay + sl_time + 10;
                    }
                    func_00229888(action, btl_ctx, cur_target, param_9888, 0x14, 0x14);
                    if ((read_at<u32>(read_at<u8*>(action, 0), 0x44A8) & 4u) == 0u) {
                        s32 new_d4 = static_cast<s32>(read_at<u16>(btl_slot, 0xD4)) -
                                     static_cast<s32>(read_at<u16>(btl_slot, 0xD4));
                        if (new_d4 < 0) {
                            new_d4 = 0;
                        }
                        write_at<u16>(btl_slot, 0xD4, static_cast<u16>(new_d4));
                    }
                    cur_delay += 0xF;
                } else {
                    u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                    if ((read_at<u32>(a_1e98, off_50) & 0x400u) != 0u) {
                        s32 step_d = static_cast<s32>(s19_f / s18_f);
                        if (step_d < 3) {
                            step_d = 3;
                        }
                        func_00229888(action, btl_ctx, cur_target, cur_delay, step_d, step_d);
                        cur_delay += step_d;
                    }
                }
            }

            // 0x003ce408
            if (v_94 > 0) {
                v_b0 += v_94;
            }
            if (v_7c > 0) {
                v_88 += v_7c;
            }
            if (r5_flag == 1) {
                break;
            }

            const s16 sk4 = read_at<s16>(skill_buf, 4);
            const bool is_sk4_479 = (sk4 == 4 || sk4 == 7 || sk4 == 9);
            if (v_124 != 0 ||
                v_94 > 0 ||
                v_7c > 0 ||
                is_sk4_479 ||
                v_9c != 0 ||
                v_104 != 0 ||
                v_f4 != 0 ||
                mode == 2 ||
                mode == 3) {
                continue;
            }

            // 0x003ce564
            s32 t_7 = ui_func_002282a0(read_global_ptr(kGlobalUiWorkPtrAddr), 0u);
            if (t_7 >= 0) {
                if (battle_func_002934d4(read_at<u8*>(action, 0)) != 0) {
                    t_7 = 0;
                }
                const s32 t_c0c = ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr));
                t_7 += t_c0c * (arg_s6 + hit_idx);
                u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                battle_func_002461ec(t_7, 0, btl_ctx, ptr_at(a_1e98, cur_target_idx69 * 4), 3);
                if (t_7 > read_at<s32>(btl_ctx, 0x1C)) {
                    write_at<s32>(btl_ctx, 0x1C, t_7);
                }
            }
            hit_res = 4;
            ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 0u);
            u8* const vm_tbl = script_vm_func_0027eb98(action);
            for (s32 idx = 0; idx < 0x85; ++idx) {
                if (read_at<s32>(vm_tbl, 0x5A8 + idx * 8) < 0 &&
                    read_at<s32>(vm_tbl, 0x5AC + idx * 8) == 0) {
                    write_at<s32>(vm_tbl, 0x5A8 + idx * 8, cur_target);
                    write_at<s32>(vm_tbl, 0x5AC + idx * 8, 1);
                    break;
                }
            }
            break;
        }
    }

    // 0x003ce668
    if (orig_hit_res == 1) {
        if (hit_res != 4) {
            hit_res = orig_hit_res;
            if (ui_func_0022899c(arg_s2, mode, hit_res) != 0) {
                ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 1u);
            }
        }
    } else if (hit_res == 1 || hit_res == 2) {
        if (ui_func_0022899c(arg_s2, mode, hit_res) != 0) {
            ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 1u);
        }
    }

    // 0x003ce6c4
    if ((read_at<u32>(read_at<u8*>(action, 0), 0x44AC) & 1u) != 0u) {
        if (ui_func_0022899c(arg_s2, mode, hit_res) != 0) {
            ui_func_0022aa5c(read_at<u8*>(action, 0), arg_s2, 1u);
        }
    }

    // 0x003ce70c
    if (hit_res != 5 && a3_obj != nullptr && read_at<u8>(a3_obj, 0x44) != 0u) {
        script_vm_func_0023c794(action, cur_target, 3);
    }

    write_at<s32>(btl_ctx, 0x588, read_at<s32>(btl_ctx, 0x588) + v_bc);
    write_at<s32>(btl_ctx, 0x58C, read_at<s32>(btl_ctx, 0x58C) + v_c0);
    const s32 delay_at_e754 = cur_delay;

    // 0x003ce760
    if (r5_flag == 0) {
        if (v_b0 > 0 || v_88 > 0 || v_9c > 0) {
            if (v_b0 < 0) {
                v_b0 = -1;
            }
            if (v_88 < 0) {
                v_88 = -1;
            }
            void* const ui_w = read_global_ptr(kGlobalUiWorkPtrAddr);
            const s32 t_7 = ui_func_00282c0c(ui_w) * arg_s6;
            const s32 sp4_227fe0 = engine_func_00227fe0(ui_w);
            const s32 sl_2282a0 = ui_func_002282a0(ui_w, 1u) + t_7;
            const s32 r2_227f50 = engine_func_00227f50(ui_w) + t_7;

            u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
            battle_func_0027e1a0(
                0,
                btl_ctx,
                ptr_at(a_1e98, (cur_target * 69) * 4),
                0,
                v_b0,
                v_88,
                -1,
                v_9c,
                r2_227f50,
                sl_2282a0,
                sp4_227fe0,
                0,
                0);
            if (v_b0 > 0) {
                func_0023c22c(action, btl_ctx, cur_target, v_b0);
            }
            func_00229888(action, btl_ctx, cur_target, cur_delay, 0xF, 0x14);
            const s32 t_2282a0_b = ui_func_002282a0(read_global_ptr(kGlobalUiWorkPtrAddr), 1u);
            if (t_2282a0_b + t_7 > read_at<s32>(btl_ctx, 0x1C)) {
                write_at<s32>(btl_ctx, 0x1C, t_2282a0_b + t_7);
            }
            cur_delay += 0xF;
        }

        // 0x003ce8b4
        if (cur_target < 0x6D &&
            a3_obj != nullptr && mode != 2 && mode != 3) {
            if (read_at<u8>(a3_obj, 0x23) == 4u ||
                read_at<u8>(a3_obj, 0x32) != 0u ||
                read_at<u8>(a3_obj, 0x33) != 0u ||
                read_at<u8>(a3_obj, 0x34) != 0u ||
                (read_at<u8>(a3_obj, 0x35) & 2u) != 0u) {
                void* const ui_w = read_global_ptr(kGlobalUiWorkPtrAddr);
                const s32 sl_fe0 = engine_func_00227fe0(ui_w);
                const s32 r7_f50 = engine_func_00227f50(ui_w) + cur_delay;
                const s32 ip_f50 = engine_func_00227f50(ui_w) + cur_delay;
                u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
                battle_func_003ddc80(
                    ip_f50,
                    btl_ctx,
                    a3,
                    ptr_at(a_1e98, (cur_target * 69) * 4),
                    r7_f50,
                    sl_fe0);
                func_00229888(action, btl_ctx, cur_target, cur_delay, 0xA, 0xF);

                u32* const sl_u = ui_func_00282b94(read_at<u8*>(action, 0), cur_target);
                bool run_c228ac4 = true;
                if (read_at<u8>(a3_obj, 0x23) == 4u) {
                    run_c228ac4 = false;
                } else {
                    s32 tag = 1;
                    const s8 b32 = read_at<s8>(a3_obj, 0x32);
                    if (b32 != 0) {
                        tag = 7;
                        const s32 val = (b32 > 0) ? script_vm_func_0023de58(7) : script_vm_func_00245e2c(7);
                        if (val != script_vm_func_00255398(cur_target, 7)) {
                            run_c228ac4 = false;
                        } else {
                            tag = 0;
                        }
                    }
                    if (run_c228ac4) {
                        const s8 b33 = read_at<s8>(a3_obj, 0x33);
                        if (b33 != 0) {
                            tag = 10;
                            const s32 val = (b33 > 0) ? script_vm_func_0023de58(10) : script_vm_func_00245e2c(10);
                            if (val != script_vm_func_00255398(cur_target, 10)) {
                                run_c228ac4 = false;
                            } else {
                                tag = 0;
                            }
                        }
                    }
                    if (run_c228ac4) {
                        const s8 b34 = read_at<s8>(a3_obj, 0x34);
                        if (b34 != 0) {
                            tag = 11;
                            const s32 val = (b34 > 0) ? script_vm_func_0023de58(11) : script_vm_func_00245e2c(11);
                            if (val != script_vm_func_00255398(cur_target, 11)) {
                                run_c228ac4 = false;
                            } else {
                                tag = 0;
                            }
                        } else if (tag != 0) {
                            run_c228ac4 = false;
                        }
                    }
                    if (run_c228ac4) {
                        script_vm_func_0023c794(action, cur_target, 3);
                        script_vm_func_00228ac4(action, cur_target, 2u);
                        if (sl_u != nullptr && (read_at<u32>(sl_u, 0) & 0x20u) != 0u) {
                            script_vm_func_0023c794(action, cur_target, 2);
                        }
                    }
                }

                // 0x003ceb24
                u8* const obj_23c7e0 = func_0023c7e0(a3);
                if (obj_23c7e0 != nullptr &&
                    (read_at<u32>(obj_23c7e0, 8) & 2u) != 0u &&
                    sl_u != nullptr &&
                    (read_at<u32>(sl_u, 0) & 0x20u) != 0u) {
                    script_vm_func_0023c794(action, cur_target, 3);
                }

                const s32 t_f50_b = engine_func_00227f50(read_global_ptr(kGlobalUiWorkPtrAddr));
                if (t_f50_b + cur_delay > read_at<s32>(btl_ctx, 0x1C)) {
                    write_at<s32>(btl_ctx, 0x1C, t_f50_b + cur_delay);
                }
                cur_delay += 0xA;
            }
        }
    }

    // 0x003ceb98
    const s32 s2_idx69_end = arg_s2 * 69;
    const s32 r8_off60 = 0x60 + s2_idx69_end * 4;
    if ((v_d4 > 0 || v_e0 > 0) && v_ec != 0) {
        const s32 r0_28 = delay_at_e754 + 5;
        if (v_d4 <= 0) {
            v_d4 = -1;
        }
        if (v_e0 <= 0) {
            v_e0 = -1;
        }
        s32 r7_d = 10;
        if (battle_func_002934d4(read_at<u8*>(action, 0)) != 0) {
            r7_d = 0;
        }
        u8* const act0 = read_at<u8*>(action, 0);
        u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
        const s16 unit_idx = read_at<s16>(arr_1e98, r8_off60);
        if (unit_idx >= 0) {
            u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
            if ((read_at<u16>(arr_1fc0, 0x1C6 + unit_idx * 0x288) & 8u) != 0u) {
                if (v_d4 > 1) {
                    v_d4 = 1;
                }
                if (v_e0 > 1) {
                    v_e0 = 1;
                }
            }
        }
        void* const ui_w = read_global_ptr(kGlobalUiWorkPtrAddr);
        const s32 sp0_fe0 = engine_func_00227fe0(ui_w) + r7_d;
        const s32 sl_2a0 = ui_func_002282a0(ui_w, 1u) + r7_d;
        const s32 r2_f50 = engine_func_00227f50(ui_w) + r7_d;
        u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
        battle_func_0027e1a0(
            cur_delay + r7_d,
            btl_ctx,
            ptr_at(a_1e98, s2_idx69_end * 4),
            2,
            v_d4,
            v_e0,
            -1,
            0,
            r2_f50,
            sl_2a0,
            sp0_fe0,
            0,
            0);
        if (v_d4 > 0) {
            func_0023c22c(action, btl_ctx, arg_s2, v_d4);
        }
        func_00229888(action, btl_ctx, arg_s2, r0_28, 0xF, 0x14);
        const s32 t_2282a0_c = ui_func_002282a0(read_global_ptr(kGlobalUiWorkPtrAddr), 1u);
        if (t_2282a0_c + r7_d > read_at<s32>(btl_ctx, 0x1C)) {
            write_at<s32>(btl_ctx, 0x1C, t_2282a0_c + r7_d);
        }
    }

    // 0x003ced6c
    if (r5_flag == 0 && v_dc != 0 && read_at<u32>(btl_ctx, 0x30) == 0u) {
        if (ui_func_00229aa8(action, btl_ctx, arg_s2) == 0) {
            u32* const u_sb = ui_func_00282b94(read_at<u8*>(action, 0), cur_target);
            if ((read_at<u16>(u_sb, 0x1C6) & 0x1C0u) == 0u) {
                bool ok = true;
                if ((read_at<u32>(u_sb, 0) & 2u) != 0u) {
                    if (script_vm_func_0023de18() != 0) {
                        ok = false;
                    }
                }
                if (ok) {
                    const s32 v_3bd34c = ui_func_003bd34c(cur_target);
                    if (v_3bd34c != 0) {
                        u8* const act0 = read_at<u8*>(action, 0);
                        u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
                        const s32 sb_idx69 = cur_target * 69;
                        const s16 s_60 = read_at<s16>(arr_1e98, r8_off60);
                        const s16 s_62 = read_at<s16>(arr_1e98, 0x60 + sb_idx69 * 4);
                        func_0023c2b0(act0, 4, s_62, s_60, v_3bd34c);
                    }
                }
            }
        }
        ui_func_003d0cf4(action, btl_ctx, cur_target, arg_s2);
    }

    // 0x003cee40
    if (cur_target < 0x6D) {
        ui_func_00227eac(cur_target);
    }

    if (r5_flag == 1) {
        const s32 r3_f04 = ui_func_00227f04(read_global_ptr(kGlobalUiWorkPtrAddr), 0);
        ui_func_00227df4(action, btl_ctx, cur_target, r3_f04, 0);
        u8* const act0 = read_at<u8*>(action, 0);
        u8* const arr_1e98 = read_at<u8*>(act0, 0x1E98);
        u8* const arr_1fc0 = read_at<u8*>(act0, 0x1FC0);
        const s32 sb_idx69_f = cur_target * 69;
        const s16 unit_idx = read_at<s16>(arr_1e98, 0x60 + sb_idx69_f * 4);
        if ((read_at<u32>(arr_1fc0, unit_idx * 0x288) & 0x10u) != 0u) {
            const u32 b8 = read_at<u32>(act0, 0xB8);
            if (b8 == 1u) {
                if (mode != 1) {
                    write_at<u32>(act0, 0x88, 0xDu);
                    if (read_at<u32>(act0, 0xB8) == 2u && v_80 == 0) {
                        write_at<u32>(act0, 0x88, 0xDu);
                    }
                }
            } else if (b8 == 2u && v_80 == 0) {
                write_at<u32>(act0, 0x88, 0xDu);
            }
        }

        u8* const g_5d48 = read_global_ptr(kGlobal00435D48PtrAddr);
        u8* const a_1e98 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
        if (battle_func_0027e658(g_5d48, ptr_at(a_1e98, sb_idx69_f * 4), 1) != 0) {
            u8* const a_1e98_2 = read_at<u8*>(read_at<u8*>(action, 0), 0x1E98);
            battle_func_0027e658(g_5d48, ptr_at(a_1e98_2, sb_idx69_f * 4), 0);
        } else {
            u8* const a_1fc0_2 = read_at<u8*>(read_at<u8*>(action, 0), 0x1FC0);
            if ((read_at<u32>(a_1fc0_2, unit_idx * 0x288) & 0x10u) != 0u) {
                write_at<u8>(btl_ctx, 0x59C, 1u);
            }
        }
    }

    // 0x003cef34
    const s32 ret = calc_result_code(
        mode, hit_res, orig_s2, orig_s3, read_at<s32>(btl_ctx, 0x10));
    if (mode == 1 || mode == 2 || mode == 3 || (mode == 0 && hit_res < 5)) {
        write_at<s32>(btl_ctx, 0x10, ret);
    }
    return ret;
}
