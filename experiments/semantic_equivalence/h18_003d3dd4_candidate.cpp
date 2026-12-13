#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kGlobalUiWorkPtrAddr = 0x00435D18u;
constexpr u32 kGlobalBtlCamStatePtrAddr = 0x004342C8u;
constexpr u32 kGlobal00439CA8PtrAddr = 0x00439CA8u;

constexpr u32 kGlobal004342D4Addr = 0x004342D4u;
constexpr u32 kGlobal004342D8Addr = 0x004342D8u;
constexpr u32 kGlobal004342E0Addr = 0x004342E0u;
constexpr u32 kGlobal004342E4Addr = 0x004342E4u;
constexpr u32 kGlobal004342E8Addr = 0x004342E8u;
constexpr u32 kGlobal004342ECAddr = 0x004342ECu;
constexpr u32 kGlobal00434318Addr = 0x00434318u;
constexpr u32 kGlobal0043431CAddr = 0x0043431Cu;
constexpr u32 kGlobal00434320Addr = 0x00434320u;
constexpr u32 kGlobal00434324Addr = 0x00434324u;
constexpr u32 kGlobal00434328Addr = 0x00434328u;
constexpr u32 kGlobal0043432CAddr = 0x0043432Cu;
constexpr u32 kGlobal00434330Addr = 0x00434330u;
constexpr u32 kGlobal00434334Addr = 0x00434334u;
constexpr u32 kGlobal00434338Addr = 0x00434338u;
constexpr u32 kGlobal0043433CAddr = 0x0043433Cu;
constexpr u32 kGlobal00434340Addr = 0x00434340u;
constexpr u32 kGlobal00434344Addr = 0x00434344u;
constexpr u32 kGlobal00434348Addr = 0x00434348u;
constexpr u32 kGlobal0043434CAddr = 0x0043434Cu;

struct BtlActionEntry {
    s16 id;
    s16 param;
};
static_assert(sizeof(BtlActionEntry) == 4);

struct BtlPickEntry {
    u16 id;
    u16 weight;
};
static_assert(sizeof(BtlPickEntry) == 4);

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

inline s32 read_global_s32(u32 addr) {
    return *reinterpret_cast<const s32*>(static_cast<std::uintptr_t>(addr));
}

inline f32 read_global_f32(u32 addr) {
    return *reinterpret_cast<const f32*>(static_cast<std::uintptr_t>(addr));
}

inline u8* read_global_ptr(u32 addr) {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(addr));
}

// External callee wrappers (pinned VAs)
inline void ui_func_002274c8(void* a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1) {
    reinterpret_cast<void (*)(void*, s32, u32, u32, u32, u32)>(0x002274C8u)(
        a0, a1, a2, a3, s0, s1);
}

inline s32 ui_func_002277c4(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002277C4u)(a0);
}

inline s32 ui_func_002277fc(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x002277FCu)(a0);
}

inline s32 func_00227dc4(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00227DC4u)(a0, a1);
}

inline s32 ui_func_002282a0(void* a0, u32 a1) {
    return reinterpret_cast<s32 (*)(void*, u32)>(0x002282A0u)(a0, a1);
}

inline s32 ui_func_00228338(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00228338u)(a0);
}

inline s32 ui_func_002283b4(
    s32 a0, s32 a1, s32 a2, s32 a3, s32 s0, u32 s1, u32 s2, u8* s3) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, s32, u32, u32, u8*)>(0x002283B4u)(
        a0, a1, a2, a3, s0, s1, s2, s3);
}

inline void script_vm_func_00228ac4(void* a0, s32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, s32, u32)>(0x00228AC4u)(a0, a1, a2);
}

inline void func_00229888(void* a0, void* a1, s32 a2, s32 a3, u32 s0, u32 s1) {
    reinterpret_cast<void (*)(void*, void*, s32, s32, u32, u32)>(0x00229888u)(
        a0, a1, a2, a3, s0, s1);
}

inline s32 ui_func_00229aa8(void* a0, void* a1, s32 a2) {
    return reinterpret_cast<s32 (*)(void*, void*, s32)>(0x00229AA8u)(a0, a1, a2);
}

inline void battle_func_00229bd0(s32 a0, s32 a1, u32 a2, s32 a3, u32 s0) {
    reinterpret_cast<void (*)(s32, s32, u32, s32, u32)>(0x00229BD0u)(a0, a1, a2, a3, s0);
}

inline void ui_func_0022aa5c(void* a0, s32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, s32, u32)>(0x0022AA5Cu)(a0, a1, a2);
}

inline void func_0023c22c(void* a0, void* a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(void*, void*, s32, s32)>(0x0023C22Cu)(a0, a1, a2, a3);
}

inline void battle_func_0023c6c0(s32 a0, void* a1, u32 a2, u32 a3, u32 s0) {
    reinterpret_cast<void (*)(s32, void*, u32, u32, u32)>(0x0023C6C0u)(a0, a1, a2, a3, s0);
}

inline void battle_func_0023c71c(u32 a0, void* a1) {
    reinterpret_cast<void (*)(u32, void*)>(0x0023C71Cu)(a0, a1);
}

inline u8* func_0023c7e0(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x0023C7E0u)(a0);
}

inline s32 script_vm_func_0023de58(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x0023DE58u)(a0);
}

inline s32 script_vm_func_0023ec3c(u16 a0) {
    return reinterpret_cast<s32 (*)(u16)>(0x0023EC3Cu)(a0);
}

inline void battle_func_0023f3d8(
    s32 a0, void* a1, u32 a2, u32 a3, u8* s0, s32 s1, s32 s2, u32 s3, s32 s4) {
    reinterpret_cast<void (*)(s32, void*, u32, u32, u8*, s32, s32, u32, s32)>(0x0023F3D8u)(
        a0, a1, a2, a3, s0, s1, s2, s3, s4);
}

inline void battle_func_002461ec(s32 a0, u32 a1, void* a2, u8* a3, u32 s0) {
    reinterpret_cast<void (*)(s32, u32, void*, u8*, u32)>(0x002461ECu)(a0, a1, a2, a3, s0);
}

inline void battle_func_002465c0(s32 a0, void* a1, u8* a2) {
    reinterpret_cast<void (*)(s32, void*, u8*)>(0x002465C0u)(a0, a1, a2);
}

inline void camp_func_002475e4(void* a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(void*, void*, u32)>(0x002475E4u)(a0, a1, a2);
}

inline s32 script_vm_func_00248728() {
    return reinterpret_cast<s32 (*)()>(0x00248728u)();
}

inline void battle_func_002508c0(u32 a0, void* a1, u8* a2, u32 a3) {
    reinterpret_cast<void (*)(u32, void*, u8*, u32)>(0x002508C0u)(a0, a1, a2, a3);
}

inline void func_00250960(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x00250960u)(a0);
}

inline void ui_func_00250fc4(s32 a0, u32 a1) {
    reinterpret_cast<void (*)(s32, u32)>(0x00250FC4u)(a0, a1);
}

inline s32 script_vm_func_00255398(s32 a0, u32 a1) {
    return reinterpret_cast<s32 (*)(s32, u32)>(0x00255398u)(a0, a1);
}

inline void script_vm_func_002553c0(s32 a0, u32 a1, s32 a2) {
    reinterpret_cast<void (*)(s32, u32, s32)>(0x002553C0u)(a0, a1, a2);
}

inline void battle_func_002553ec(
    u32 a0,
    void* a1,
    u8* a2,
    u32 a3,
    s32 s0,
    s32 s1,
    s32 s2,
    s32 s3,
    s32 s4,
    u32 s5,
    u32 s6,
    u32 s7,
    u32 s8,
    u32 s9,
    u32 s10,
    u32 s11,
    u32 s12,
    s32 s13,
    s32 s14,
    u32 s15,
    u32 s16,
    u32 s17,
    u32 s18,
    u32 s19,
    u32 s20) {
    reinterpret_cast<void (*)(
        u32, void*, u8*, u32, s32, s32, s32, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32,
        s32, s32, u32, u32, u32, u32, u32, u32)>(0x002553ECu)(
        a0, a1, a2, a3, s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15,
        s16, s17, s18, s19, s20);
}

inline void battle_func_00256ad8(u32 a0, void* a1) {
    reinterpret_cast<void (*)(u32, void*)>(0x00256AD8u)(a0, a1);
}

inline void battle_func_00256b04(u32 a0, void* a1) {
    reinterpret_cast<void (*)(u32, void*)>(0x00256B04u)(a0, a1);
}

inline void battle_func_0026c120(s32 a0, void* a1, s32 a2, u8* a3, u32 s0) {
    reinterpret_cast<void (*)(s32, void*, s32, u8*, u32)>(0x0026C120u)(a0, a1, a2, a3, s0);
}

inline void battle_func_00282a90(
    s32 a0, void* a1, s32 a2, s32 a3, u32 s0, s32 s1, u32 s2, u8* s3) {
    reinterpret_cast<void (*)(s32, void*, s32, s32, u32, s32, u32, u8*)>(0x00282A90u)(
        a0, a1, a2, a3, s0, s1, s2, s3);
}

inline u8* ui_func_00282b94(void* a0, s32 a1) {
    return reinterpret_cast<u8* (*)(void*, s32)>(0x00282B94u)(a0, a1);
}

inline s32 ui_func_00282c0c(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x00282C0Cu)(a0);
}

inline s32 camp_func_002840b8(u32 a0) {
    return reinterpret_cast<s32 (*)(u32)>(0x002840B8u)(a0);
}

inline void script_vm_func_0029565c(s32 a0) {
    reinterpret_cast<void (*)(s32)>(0x0029565Cu)(a0);
}

inline s32 battle_func_0029abc0(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x0029ABC0u)(a0);
}

inline s32 battle_func_0029ac70(s32 a0, u32 a1) {
    return reinterpret_cast<s32 (*)(s32, u32)>(0x0029AC70u)(a0, a1);
}

inline void camp_func_0029cee4(u32 a0) {
    reinterpret_cast<void (*)(u32)>(0x0029CEE4u)(a0);
}

inline u8* battle_func_002ae3f0(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002AE3F0u)(a0);
}

inline u8* camp_func_002b4854(s32 a0) {
    return reinterpret_cast<u8* (*)(s32)>(0x002B4854u)(a0);
}

inline void func_0033b570(void* a0) {
    reinterpret_cast<void (*)(void*)>(0x0033B570u)(a0);
}

inline void engine_func_0039496c(u16 a0) {
    reinterpret_cast<void (*)(u16)>(0x0039496Cu)(a0);
}

inline void engine_func_00394c9c(u16 a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(u16, void*, u32)>(0x00394C9Cu)(a0, a1, a2);
}

inline s32 battle_func_003bce40(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x003BCE40u)(a0);
}

inline void Btl_ActionCalc(
    void* camera,
    void* btl_ctx,
    s32 action_id,
    s32 a3,
    f32 s0_f,
    s32 s0,
    s32 s1,
    s32 s2,
    s32 s3,
    s32 s4,
    s32 s5,
    s32 s6,
    s32* s7) {
    reinterpret_cast<void (*)(
        void*, void*, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32*)>(0x003CCCD8u)(
        camera, btl_ctx, action_id, a3, s0_f, s0, s1, s2, s3, s4, s5, s6, s7);
}

inline void ui_func_003cf724(void* a0, void* a1, BtlActionEntry* a2) {
    reinterpret_cast<void (*)(void*, void*, BtlActionEntry*)>(0x003CF724u)(a0, a1, a2);
}

inline void battle_func_003d1600(
    void* a0, void* a1, s32 a2, s32 a3, s32 s0, s32 s1, s32 s2) {
    reinterpret_cast<void (*)(void*, void*, s32, s32, s32, s32, s32)>(0x003D1600u)(
        a0, a1, a2, a3, s0, s1, s2);
}

inline s32 engine_func_003d9acc(void* a0, u8* a1) {
    return reinterpret_cast<s32 (*)(void*, u8*)>(0x003D9ACCu)(a0, a1);
}

inline s32 engine_func_003db880(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x003DB880u)(a0);
}

inline s32 engine_func_003dce74(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x003DCE74u)(a0);
}

inline s32 ui_func_003dd160(void* a0) {
    return reinterpret_cast<s32 (*)(void*)>(0x003DD160u)(a0);
}

inline void battle_func_003ddc00(u32 a0, void* a1, u8* a2, s32 a3, u32 s0) {
    reinterpret_cast<void (*)(u32, void*, u8*, s32, u32)>(0x003DDC00u)(a0, a1, a2, a3, s0);
}

inline void battle_func_003ddc4c(s32 a0, void* a1, s32 a2) {
    reinterpret_cast<void (*)(s32, void*, s32)>(0x003DDC4Cu)(a0, a1, a2);
}

inline void battle_func_003ddd14(s32 a0, void* a1) {
    reinterpret_cast<void (*)(s32, void*)>(0x003DDD14u)(a0, a1);
}

inline void battle_func_003ddf5c(s32 a0, void* a1, s32 a2, u32 a3) {
    reinterpret_cast<void (*)(s32, void*, s32, u32)>(0x003DDF5Cu)(a0, a1, a2, a3);
}

inline void battle_func_003de0d0(s32 a0, void* a1, u8* a2, s32 a3) {
    reinterpret_cast<void (*)(s32, void*, u8*, s32)>(0x003DE0D0u)(a0, a1, a2, a3);
}

inline void battle_func_003de838(u32 a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(u32, void*, u32)>(0x003DE838u)(a0, a1, a2);
}

inline void battle_func_003deaa0(u32 a0, u32 a1, void* a2, u8* a3, s32 s0, u32 s1, u32 s2) {
    reinterpret_cast<void (*)(u32, u32, void*, u8*, s32, u32, u32)>(0x003DEAA0u)(
        a0, a1, a2, a3, s0, s1, s2);
}

inline void battle_func_003deba4(u32 a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(u32, void*, u32)>(0x003DEBA4u)(a0, a1, a2);
}

inline void battle_func_003debdc(s32 a0, void* a1, u32 a2) {
    reinterpret_cast<void (*)(s32, void*, u32)>(0x003DEBDCu)(a0, a1, a2);
}

__attribute__((always_inline)) inline void call_2553ec_with_slot(
    u32 a0, void* btl_ctx, s32 slot_arg, s16 e8, s16 ea) {
    battle_func_002553ec(
        a0,
        btl_ctx,
        read_at<u8*>(btl_ctx, 0x24),
        0u,
        slot_arg,
        -1,
        -1,
        e8,
        ea,
        0u,
        0u,
        0u,
        0u,
        0u,
        0u,
        0u,
        0u,
        0,
        -1,
        1u,
        0u,
        1u,
        0u,
        0u,
        1u);
}

__attribute__((always_inline)) inline void dispatch_global_0023f3d8(
    u32 id_addr,
    u32 gate_addr,
    u32 float_addr,
    u32 param_addr,
    u32 event_id,
    void* btl_ctx,
    u8* target_ptr,
    s32 v_4c) {
    const s32 id = read_global_s32(id_addr);
    const s32 gate = read_global_s32(gate_addr);
    if (id < 0 || gate < 0) {
        return;
    }
    const s32 scaled = float_addr != 0u
        ? static_cast<s32>(read_global_f32(float_addr) * 100.0f)
        : 0;
    const u32 param = static_cast<u32>(read_global_s32(param_addr));
    battle_func_0023f3d8(id, btl_ctx, static_cast<u32>(gate), event_id, target_ptr, scaled, 0, param, v_4c);
}

__attribute__((always_inline)) inline void dispatch_003ddf5c_for_unit(
    void* btl_ctx, s32 v_30, s32 unit_id, u8* unit_info, u8* v_24, s32 extra_delay) {
    if (unit_info == nullptr) {
        return;
    }
    const u32 flags = read_at<u32>(unit_info, 8);
    const u32 extra = (flags & 0x10u) ? static_cast<u32>(reinterpret_cast<std::uintptr_t>(v_24))
                                      : read_at<u32>(btl_ctx, 0x20);
    battle_func_003ddf5c(v_30 + extra_delay, btl_ctx, unit_id, extra);
}

} // namespace

extern "C" void h18_003d3dd4_candidate(void* camera, void* btl_ctx) {
    u8* const cam_work = read_at<u8*>(camera, 0);
    u8* const btl_28 = read_at<u8*>(btl_ctx, 0x28);
    if (read_at<u16>(btl_28, 0x14C) == 2u) {
        u8* const unit = battle_func_002ae3f0(read_at<s16>(btl_28, 0x14E));
        if (unit != nullptr && read_at<u8>(unit, 0x45) != 0u) {
            const u32 cam_flags = read_at<u32>(cam_work, 0x44A0);
            if (cam_flags & 0x40u) {
                write_at<u32>(btl_ctx, 0x00, read_at<u32>(btl_ctx, 0x00) | 0x80u);
            } else if (cam_flags & 0x100u) {
                write_at<u32>(btl_ctx, 0x00, read_at<u32>(btl_ctx, 0x00) | 0x1000u);
            }
        }
    }

    u8* const ui_work = read_global_ptr(kGlobalUiWorkPtrAddr);
    s32 v_4b4 = 0;
    s32 v_34 = 0;
    s32 loop_idx = 0;
    u8* const r7 = read_at<u8*>(ui_work, 0x1CFC);
    write_at<s32>(btl_ctx, 0x10, 0);
    write_at<s32>(btl_ctx, 0x18, 0);
    write_at<u32>(read_at<u8*>(camera, 0), 0x48B8, 0u);

    const s32 v_4a4 = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0x14C);
    u8 local_54[0x24];
    camp_func_002475e4(local_54, read_at<u8*>(camera, 0), read_at<u32>(btl_ctx, 0x20));

    const s32 v_4a0 = read_at<s16>(local_54, 0x16);
    const s32 v_38 = read_at<s16>(local_54, 0x18);
    const s32 v_4a8 = read_at<s16>(local_54, 0x1A);
    const s32 v_4c = read_at<s16>(local_54, 0x00);
    s32 v_50 = 0;
    s32 v_4ac = 0;
    s32 v_4b0 = 0;

    if (read_at<u32>(btl_ctx, 0x00) & 0x1080u) {
        if (script_vm_func_00248728() != 0) {
            camp_func_0029cee4(1u);
        }
    }

    BtlActionEntry local_78[0x85];
    ui_func_003cf724(camera, btl_ctx, local_78);

    s32 v_30 = 0;
    write_at<s32>(btl_ctx, 0x1C, ui_func_002277fc(read_global_ptr(kGlobalUiWorkPtrAddr)));

    u8* v_24 = nullptr;
    s32 v_4b8 = 0;

    while (v_4b8 < 0x85) {
        BtlActionEntry* const sl = &local_78[v_4b8];
        if (sl->id < 0) {
            break;
        }
        v_30 = v_4b4;
        v_24 = ui_func_00282b94(read_at<u8*>(camera, 0), sl->id);
        u8 v_4bc = 0;

        s32 v_28 = ui_func_002283b4(
            v_4a0,
            v_38,
            read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0x14C),
            read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
            sl->id,
            (read_at<u32>(btl_ctx, 0x00) & 0x8000u) >> 15,
            0u,
            &v_4bc);

        if (read_at<s32>(btl_ctx, 0x30) == 4 && (v_28 == 1 || v_28 == 2)) {
            v_28 = 3;
        } else if (v_28 == 0 && v_4bc != 0u) {
            v_4b0 = 1;
        }

        switch (v_28) {
        case 0:
        case 1:
        case 2:
        case 3:
            Btl_ActionCalc(
                camera,
                btl_ctx,
                v_28,
                v_4a0,
                1.0f,
                v_38,
                v_4a8,
                read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                sl->id,
                sl->param,
                v_4b4,
                loop_idx,
                &v_4ac);
            break;

        case 5: {
            const s32 s16_62 = read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62);
            const s32 slot_id = sl->id;
            const s32 t0 = ui_func_002282a0(read_global_ptr(kGlobalUiWorkPtrAddr), 1u);
            const s32 base_t = v_4b4 + t0;
            const s32 t1 = ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr));
            s32 r3_mul = t1 * loop_idx;
            if (read_at<u32>(btl_ctx, 0x598) == 1u) {
                const s32 t2 = ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr));
                u8* const arr = read_at<u8*>(read_at<u8*>(camera, 0), 0x1E98);
                r3_mul = t2 + read_at<s32>(arr, 0x5C + slot_id * 0x114);
            }
            const s32 end_t = base_t + r3_mul;
            u8* const arr = read_at<u8*>(read_at<u8*>(camera, 0), 0x1E98);
            battle_func_002461ec(end_t, 0u, btl_ctx, arr + slot_id * 0x114, 3u);
            ui_func_0022aa5c(read_at<u8*>(camera, 0), s16_62, 0u);
            func_00229888(camera, btl_ctx, slot_id, base_t, 0xAu, 0x14u);
            script_vm_func_00228ac4(camera, slot_id, 1u);
            if (func_00227dc4(s16_62, slot_id) != 0) {
                s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
                if (cur_10 < 0) {
                    cur_10 = 0;
                }
                write_at<s32>(btl_ctx, 0x10, cur_10);
            } else {
                s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
                if (cur_10 < 5) {
                    cur_10 = 5;
                }
                write_at<s32>(btl_ctx, 0x10, cur_10);
            }
            if (read_at<s32>(btl_ctx, 0x1C) < end_t) {
                write_at<s32>(btl_ctx, 0x1C, end_t);
            }
            break;
        }

        case 6:
            battle_func_003d1600(
                camera,
                btl_ctx,
                v_4a0,
                read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                sl->id,
                v_4b4,
                v_34);
            v_34 = static_cast<s8>(v_34 + 1);
            break;

        case 7: {
            const s32 slot_id = sl->id;
            u8* const unit_ptr = ui_func_00282b94(read_at<u8*>(camera, 0), slot_id);
            const s32 t = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr));
            const u32 uflags = read_at<u32>(unit_ptr, 0);
            if (uflags & 8u) {
                if (uflags & 1u) {
                    battle_func_002465c0(t + v_34, btl_ctx, unit_ptr);
                }
            } else {
                u8* const arr = read_at<u8*>(read_at<u8*>(camera, 0), 0x1E98);
                battle_func_002461ec(t + v_34, 0u, btl_ctx, arr + slot_id * 0x114, 3u);
                script_vm_func_00228ac4(camera, slot_id, 1u);
                s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
                if (cur_10 < 5) {
                    cur_10 = 5;
                }
                write_at<s32>(btl_ctx, 0x10, cur_10);
            }
            v_34 = static_cast<s8>(v_34 + 1);
            break;
        }

        case 9:
            write_at<u32>(read_at<u8*>(camera, 0), 0x88, 4u);
            write_at<u32>(btl_ctx, 0x00, read_at<u32>(btl_ctx, 0x00) | 0x2000u);
            battle_func_00256ad8(1u, btl_ctx);
            battle_func_00256b04(0u, btl_ctx);
            write_at<s32>(read_global_ptr(kGlobalBtlCamStatePtrAddr), 0x760, -1);
            break;

        case 11: {
            const s32 slot_id = sl->id;
            u8* const unit_ptr = ui_func_00282b94(read_at<u8*>(camera, 0), slot_id);
            battle_func_002465c0(v_4b4 + 0x28, btl_ctx, unit_ptr);
            func_00229888(camera, btl_ctx, slot_id, v_4b4, 0x1Eu, 0x1Eu);
            break;
        }

        case 12: {
            u8* const unit = battle_func_002ae3f0(v_4a0);
            if (unit != nullptr) {
                const u8 b = read_at<u8>(unit, 0x56);
                if (b == 2u) {
                    write_at<s32>(btl_ctx, 0x18, 0x11);
                } else if (b == 3u) {
                    write_at<s32>(btl_ctx, 0x18, 0x12);
                } else if (b == 4u) {
                    write_at<s32>(btl_ctx, 0x18, 0x13);
                }
            }
            break;
        }

        case 13: {
            const s32 slot_id = sl->id;
            const s32 end_t = ui_func_002277fc(read_global_ptr(kGlobalUiWorkPtrAddr));
            const s32 val = battle_func_003bce40(v_4a0);
            battle_func_003ddc4c(end_t, btl_ctx, -val);
            func_00229888(camera, btl_ctx, slot_id, end_t, 0xAu, 0x14u);
            script_vm_func_00228ac4(camera, slot_id, val != 0 ? 3u : 2u);
            s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
            if (cur_10 < 0) {
                cur_10 = 0;
            }
            write_at<s32>(btl_ctx, 0x10, cur_10);
            if (read_at<s32>(btl_ctx, 0x1C) < end_t) {
                write_at<s32>(btl_ctx, 0x1C, end_t);
            }
            break;
        }

        case 14: {
            s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
            if (cur_10 < 0) {
                cur_10 = 0;
            }
            write_at<s32>(btl_ctx, 0x10, cur_10);
            if (read_at<s32>(btl_ctx, 0x1C) < v_4b4) {
                write_at<s32>(btl_ctx, 0x1C, v_4b4);
            }
            break;
        }

        case 15: {
            const s32 t = ui_func_002282a0(read_global_ptr(kGlobalUiWorkPtrAddr), 1u) + v_4b4;
            s32 cur_10 = read_at<s32>(btl_ctx, 0x10);
            if (cur_10 < 0) {
                cur_10 = 0;
            }
            write_at<s32>(btl_ctx, 0x10, cur_10);
            if (read_at<s32>(btl_ctx, 0x1C) < t) {
                write_at<s32>(btl_ctx, 0x1C, t);
            }
            battle_func_00229bd0(t, reinterpret_cast<s32>(btl_ctx), 0u, 0x1D, 0u);
            v_50 = 1;
            break;
        }

        case 16: {
            const s32 s16_62 = read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62);
            const s32 t = ui_func_002277c4(read_global_ptr(kGlobalUiWorkPtrAddr)) + v_4b4;
            u8* const unit_ptr = ui_func_00282b94(read_at<u8*>(camera, 0), s16_62);
            u8* const unit = battle_func_002ae3f0(v_4a0);
            s32 flag = 0;
            if (unit != nullptr) {
                const u8 b = read_at<u8>(unit, 0x45);
                if (b == 1u || b == 2u) {
                    flag = b;
                }
            }
            battle_func_003de0d0(t, btl_ctx, unit_ptr, flag);
            break;
        }

        default:
            break;
        }

        if (r7 != nullptr && v_28 != 1 && v_28 != 2) {
            for (s32 k = 0; k < 4; ++k) {
                if (ui_func_002277fc(read_global_ptr(kGlobalUiWorkPtrAddr)) < 0) {
                    continue;
                }
                u8* const slot_rec = r7 + k * 22;
                const u16 kind = read_at<u16>(slot_rec, 0x6A);
                const s32 mul_t =
                    ui_func_00282c0c(read_global_ptr(kGlobalUiWorkPtrAddr)) * loop_idx;
                bool do_call = false;
                if (kind < 6u) {
                    do_call = true;
                } else if (kind == 12u) {
                    if (sl->id >= 0) {
                        u8* const up = ui_func_00282b94(read_at<u8*>(camera, 0), sl->id);
                        if (up != nullptr && (read_at<u32>(up, 0) & 2u) != 0u) {
                            do_call = true;
                        }
                    }
                }
                if (do_call) {
                    battle_func_00282a90(
                        read_at<s16>(slot_rec, 0x68) + mul_t,
                        btl_ctx,
                        read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                        sl->id,
                        1u,
                        k,
                        kind,
                        slot_rec + 0x58);
                }
            }
        }

        if (v_28 == 3) {
            const u16 f56 = read_at<u16>(local_54, 2);
            if (f56 == 6u || f56 == 7u) {
                script_vm_func_002553c0(sl->id, 0x14u, 0);
            }
        }

        {
            u8* const cw = read_at<u8*>(camera, 0);
            const s8 cnt80 = static_cast<s8>(read_at<u8>(cw, 0x80) - 1u);
            write_at<u8>(cw, 0x80, static_cast<u8>(cnt80));
            if (cnt80 > 0 && read_at<s8>(cw, 0x81) > 0 && read_at<s32>(btl_ctx, 0x570) == 0) {
                for (s32 j = 0; j < 0x6D; ++j) {
                    if (read_at<u8>(btl_ctx, 0x38 + j) != 0u) {
                        u8* const arr_1fc0 = read_at<u8*>(read_at<u8*>(camera, 0), 0x1FC0);
                        if ((read_at<u32>(arr_1fc0, j * 0x288) & 0x40u) == 0u) {
                            if (ui_func_00229aa8(camera, btl_ctx, j) == 0) {
                                continue;
                            }
                        }
                        write_at<u8>(btl_ctx, 0x38 + j, 0u);
                    }
                }
                BtlPickEntry local_28c[0x85];
                s32 pick_cnt = 0;
                for (s32 j = 0; j < 0x85; ++j) {
                    if (read_at<u8>(btl_ctx, 0x38 + j) != 0u) {
                        local_28c[pick_cnt].id = static_cast<u16>(j);
                        local_28c[pick_cnt].weight = 0u;
                        ++pick_cnt;
                    }
                }
                if (pick_cnt != 0) {
                    const s32 chosen =
                        script_vm_func_0023ec3c(static_cast<u16>(pick_cnt - 1));
                    local_28c[chosen].weight = static_cast<u16>(local_28c[chosen].weight + 1u);
                    local_78[v_4b8 + 1].id = static_cast<s16>(local_28c[chosen].id);
                    local_78[v_4b8 + 1].param = 1;
                }
            }
        }

        ++loop_idx;
        ++v_4b8;
    }

    u8* const actor_unit = battle_func_002ae3f0(v_4a0);
    if ((read_at<u32>(btl_ctx, 0x00) & 0x200u) == 0u) {
        const s32 s16_62 = read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62);
        if (read_at<u16>(read_at<u8*>(btl_ctx, 0x28), 0x14C) == 1u) {
            script_vm_func_002553c0(s16_62, 0xEu, 0);
            script_vm_func_002553c0(s16_62, 0x10u, 0);
        } else if (actor_unit != nullptr) {
            const u8 b23 = read_at<u8>(actor_unit, 0x23);
            if (b23 == 0u) {
                script_vm_func_002553c0(s16_62, 0xEu, 0);
                script_vm_func_002553c0(s16_62, 0x10u, 0);
            } else if (b23 == 1u) {
                script_vm_func_002553c0(s16_62, 0xFu, 0);
                script_vm_func_002553c0(s16_62, 0x11u, 0);
            }
        }
    }

    if (r7 != nullptr) {
        for (s32 k = 0; k < 4; ++k) {
            if (ui_func_002277fc(read_global_ptr(kGlobalUiWorkPtrAddr)) < 0) {
                continue;
            }
            u8* const slot_rec = r7 + k * 22;
            const u16 kind = read_at<u16>(slot_rec, 0x6A);
            if (static_cast<u32>(kind - 6u) <= 5u) {
                battle_func_00282a90(
                    read_at<s16>(slot_rec, 0x68),
                    btl_ctx,
                    read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                    -1,
                    1u,
                    k,
                    kind,
                    slot_rec + 0x58);
            }
        }
    }

    if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
        if (v_4a4 == 2 || v_4a4 == 3) {
            engine_func_0039496c(static_cast<u16>(v_4a0));
            engine_func_00394c9c(static_cast<u16>(v_4a0), btl_ctx, 0u);
        }
    }
    if (read_at<u32>(btl_ctx, 0x00) & 0x1080u) {
        v_30 = 1;
    }

    {
        const s32 r4_base = read_at<s32>(btl_ctx, 0x1C) + 5;
        const s16 mode = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0x14C);
        if (mode != 10 && (read_at<u32>(btl_ctx, 0x00) & 0x2000u) == 0u) {
            u8* const p24 = read_at<u8*>(btl_ctx, 0x24);
            if (mode == 9) {
                battle_func_0026c120(v_30 + r4_base, btl_ctx, 0xB, p24, 1u);
            } else {
                if (loop_idx > 0) {
                    if (read_at<s32>(btl_ctx, 0x30) == 0) {
                        battle_func_0026c120(
                            v_30 + r4_base, btl_ctx, read_at<s32>(btl_ctx, 0x10), p24, 1u);
                    }
                } else {
                    battle_func_0026c120(v_30 + r4_base, btl_ctx, 0, p24, 1u);
                }
                const s32 v18 = read_at<s32>(btl_ctx, 0x18);
                if (v18 > 0) {
                    battle_func_0026c120(v_30 + r4_base + 0x14, btl_ctx, v18, p24, 1u);
                }
            }
        }
    }

    if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
        if (v_4a4 == 2 || v_4a4 == 3) {
            if (v_50 == 0) {
                u8* const uinfo = func_0023c7e0(v_4a0);
                const s32 t = ui_func_002277c4(read_global_ptr(kGlobalUiWorkPtrAddr));
                if (uinfo != nullptr) {
                    dispatch_003ddf5c_for_unit(
                        btl_ctx, t > 0 ? t : v_30, v_4a0, uinfo, v_24, t > 0 ? 0 : 0x1E);
                }
            }
            if (read_at<u32>(read_at<u8*>(camera, 0), 0x48B8) != 0u) {
                const s32 t = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr)) + v_4ac;
                battle_func_003ddf5c(
                    t > 0 ? t : (v_30 + 0x1E), btl_ctx, v_4a0, read_at<u32>(btl_ctx, 0x20));
            }
        } else if (v_4a4 == 1) {
            if (read_at<u32>(read_at<u8*>(camera, 0), 0x48B8) != 0u) {
                const s32 t = ui_func_00228338(read_global_ptr(kGlobalUiWorkPtrAddr)) + v_4ac;
                battle_func_003ddf5c(
                    t > 0 ? t : (v_30 + 0x1E), btl_ctx, 0, read_at<u32>(btl_ctx, 0x20));
            }
        } else if (v_4a4 == 8 && v_50 == 0) {
            const u16 u_id = read_at<u16>(camp_func_002b4854(v_4a8), 0x62);
            if (u_id != 0u) {
                u8* const uinfo = func_0023c7e0(u_id);
                const s32 t = ui_func_002277c4(read_global_ptr(kGlobalUiWorkPtrAddr));
                if (uinfo != nullptr) {
                    dispatch_003ddf5c_for_unit(
                        btl_ctx, t > 0 ? t : v_30, u_id, uinfo, v_24, t > 0 ? 0 : 0x1E);
                }
            }
        }
    }

    if (r7 != nullptr) {
        for (s32 k = 0; k < 4; ++k) {
            if (engine_func_003db880(read_global_ptr(kGlobalUiWorkPtrAddr)) < 0) {
                continue;
            }
            u8* const slot_rec = r7 + k * 22;
            battle_func_00282a90(
                read_at<s16>(slot_rec, 0x10),
                btl_ctx,
                read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                0,
                0u,
                k,
                read_at<u16>(slot_rec, 0x12),
                slot_rec);
        }
    }

    if (read_at<u8>(btl_ctx, 0x59C) == 1u && r7 != nullptr) {
        for (s32 k = 0; k < 4; ++k) {
            if (engine_func_003dce74(read_global_ptr(kGlobalUiWorkPtrAddr)) < 0) {
                continue;
            }
            u8* const slot_rec = r7 + k * 22;
            if (engine_func_003d9acc(
                    read_global_ptr(kGlobalUiWorkPtrAddr), slot_rec + 0x108) != 0) {
                const s32 h = engine_func_003dce74(read_global_ptr(kGlobalUiWorkPtrAddr));
                battle_func_003ddd14(h, btl_ctx);
            } else if (read_at<u32>(btl_ctx, 0x594) != 0u) {
                battle_func_00282a90(
                    read_at<s16>(slot_rec, 0x118),
                    btl_ctx,
                    read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62),
                    0,
                    3u,
                    k,
                    read_at<u16>(slot_rec, 0x11A),
                    slot_rec + 0x108);
            }
        }
    }

    u8* r6_target = nullptr;
    {
        u8* const arr_1e98 = read_at<u8*>(read_at<u8*>(camera, 0), 0x1E98);
        for (s32 j = 0; j < 0x6D; ++j) {
            u8* const entry = arr_1e98 + j * 0x114;
            const s16 idx = read_at<s16>(entry, 0x60);
            if (idx >= 0 && read_at<u8>(btl_ctx, 0x38 + idx) != 0u && r6_target == nullptr) {
                r6_target = entry;
            }
        }
    }

    u32 sl_timer = 0u;
    if (read_at<u32>(read_global_ptr(kGlobalBtlCamStatePtrAddr), 0x634) & 0x100u) {
        if (read_at<u32>(read_at<u8*>(camera, 0), 0x44A0) & 4u) {
            r6_target = read_at<u8*>(btl_ctx, 0x24);
        }
        dispatch_global_0023f3d8(
            kGlobal0043431CAddr,
            kGlobal004342D4Addr,
            kGlobal00434318Addr,
            kGlobal004342D8Addr,
            0x15u,
            btl_ctx,
            r6_target,
            v_4c);
        dispatch_global_0023f3d8(
            kGlobal00434324Addr,
            kGlobal004342E0Addr,
            kGlobal00434320Addr,
            kGlobal00434328Addr,
            0x16u,
            btl_ctx,
            r6_target,
            v_4c);
        dispatch_global_0023f3d8(
            kGlobal00434330Addr,
            kGlobal004342E4Addr,
            kGlobal0043432CAddr,
            kGlobal00434334Addr,
            0x17u,
            btl_ctx,
            r6_target,
            v_4c);
        dispatch_global_0023f3d8(
            kGlobal00434338Addr,
            kGlobal004342E8Addr,
            0u,
            kGlobal0043433CAddr,
            0x18u,
            btl_ctx,
            r6_target,
            v_4c);
        dispatch_global_0023f3d8(
            kGlobal00434340Addr,
            kGlobal004342ECAddr,
            0u,
            kGlobal00434344Addr,
            0x19u,
            btl_ctx,
            r6_target,
            v_4c);
        const s32 id6 = read_global_s32(kGlobal00434348Addr);
        if (id6 >= 0 && read_global_s32(kGlobal0043434CAddr) >= 0) {
            battle_func_0023c6c0(id6, btl_ctx, 1u, 1u, 1u);
        }
    } else if (read_at<u8*>(read_global_ptr(kGlobalUiWorkPtrAddr), 0x1CFC) != nullptr) {
        for (s32 j = 0; j < 6; ++j) {
            u8* const entry = r7 + j * 8 + 0x160;
            const u8 op = entry[0];
            if (op == 0u) {
                continue;
            }
            if (op == 8u) {
                if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
                    sl_timer = entry[1];
                    battle_func_0023c6c0(sl_timer, btl_ctx, entry[2], 1u, 1u);
                }
            } else if (op == 0x13u) {
                if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
                    sl_timer = entry[1];
                    battle_func_003deba4(sl_timer, btl_ctx, entry[2]);
                    u8* const st = read_global_ptr(kGlobalBtlCamStatePtrAddr);
                    write_at<u32>(st, 0x634, read_at<u32>(st, 0x634) | 0x01000000u);
                }
            } else if (op == 0x14u) {
                if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
                    sl_timer = entry[1];
                    battle_func_0023c6c0(sl_timer, btl_ctx, entry[2], 0u, 1u);
                }
            } else {
                if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) != 0u) {
                    continue;
                }
                if (op == 0xDu || op == 0xFu) {
                    r6_target = read_at<u8*>(btl_ctx, 0x24);
                }
                sl_timer = entry[1];
                battle_func_0023f3d8(
                    sl_timer,
                    btl_ctx,
                    entry[2],
                    op,
                    r6_target,
                    read_at<s16>(entry, 4),
                    read_at<s16>(entry, 6),
                    entry[3],
                    v_4c);
            }
        }
    }

    {
        s32 nz_count = 0;
        s32 last_nz = -1;
        for (s32 j = 0; j < 0x6D; ++j) {
            if (read_at<u8>(btl_ctx, 0x38 + j) != 0u) {
                last_nz = j;
                ++nz_count;
            }
        }
        if (nz_count == 1 && last_nz >= 0) {
            u8* const arr_1fc0 = read_at<u8*>(read_at<u8*>(camera, 0), 0x1FC0);
            if (read_at<u32>(arr_1fc0, last_nz * 0x288) & 0x10u) {
                const s16 sub_idx = read_at<s16>(arr_1fc0, last_nz * 0x288 + 8);
                u8* const arr_1e98 = read_at<u8*>(read_at<u8*>(camera, 0), 0x1E98);
                if (arr_1e98 + sub_idx * 0x114 != nullptr &&
                    (read_at<u32>(btl_ctx, 0x00) & 0x1080u) == 0u) {
                    battle_func_003de838(0u, btl_ctx, 5u);
                }
            }
        }
    }

    if (r7 != nullptr) {
        const s32 h = ui_func_003dd160(read_global_ptr(kGlobalUiWorkPtrAddr));
        if (h >= 0) {
            battle_func_003debdc(h, btl_ctx, 5u);
        }
    }

    if (actor_unit != nullptr && v_4a0 > 0) {
        script_vm_func_0029565c(static_cast<s16>(v_4a0));
    }

    if (read_at<s32>(btl_ctx, 0x570) == 0 &&
        (read_at<u32>(read_at<u8*>(camera, 0), 0x44A8) & 0x400u) == 0u) {
        if (sl_timer == 0u) {
            sl_timer = 0x78u;
        }
        u8* const b28 = read_at<u8*>(btl_ctx, 0x28);
        const s16 mode = read_at<s16>(b28, 0x14C);
        if (mode == 2) {
            if (actor_unit != nullptr) {
                if (read_at<u32>(actor_unit, 0x38) & 0x4000u) {
                    const s32 s16_62 = read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62);
                    for (u32 k = 7; k <= 11; ++k) {
                        script_vm_func_002553c0(
                            s16_62, k, script_vm_func_0023de58(static_cast<s32>(k)));
                    }
                }
                s32 r4_val = 0;
                if (read_at<u32>(actor_unit, 0x38) & 0x400u) {
                    const s16 e8 = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0xE8);
                    const s16 ea = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0xEA);
                    r4_val = e8 - 1;
                    func_00250960(read_at<u8*>(camera, 0));
                    call_2553ec_with_slot(sl_timer, btl_ctx, r4_val, e8, ea);
                }
                if (read_at<u32>(actor_unit, 0x38) & 0x200u) {
                    const s16 e8 = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0xE8);
                    const s16 ea = read_at<s16>(read_at<u8*>(btl_ctx, 0x28), 0xEA);
                    r4_val = ea;
                    func_00250960(read_at<u8*>(camera, 0));
                    call_2553ec_with_slot(sl_timer, btl_ctx, r4_val, e8, ea);
                    battle_func_002508c0(
                        sl_timer + 0x19u, btl_ctx, read_at<u8*>(btl_ctx, 0x24), 0u);
                }
                func_0023c22c(
                    camera, btl_ctx, read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62), -r4_val);

                const u8 flag22 = read_at<u8>(actor_unit, 0x22);
                if (flag22 != 0u) {
                    const u32 f20 = read_at<u32>(read_at<u8*>(btl_ctx, 0x20), 0);
                    s32 flag_val = flag22;
                    if ((f20 & 0x10u) == 0u) {
                        if (f20 & 2u) {
                            flag_val = battle_func_0029ac70(v_4a0, 1u);
                        } else {
                            flag_val = battle_func_0029abc0(v_4a0);
                        }
                        if (script_vm_func_00255398(
                                read_at<s16>(read_at<u8*>(btl_ctx, 0x24), 0x62), 0x1Bu) > 0) {
                            flag_val = 0;
                        }
                    }
                    u8* const p24 = read_at<u8*>(btl_ctx, 0x24);
                    battle_func_003deaa0(1u, 0u, btl_ctx, p24, flag_val, 0u, 1u);
                    battle_func_003ddc00(1u, btl_ctx, p24, -flag_val, 1u);
                }
            }
        } else if (mode == 3) {
            func_0033b570(read_at<u8*>(camera, 0));
        } else if (mode == 8) {
            const s32 id4e = read_at<s16>(b28, 0x14E);
            u8* const c_unit = camp_func_002b4854(id4e);
            if ((read_at<u8>(c_unit, 0x6E) & 1u) == 0u) {
                ui_func_00250fc4(id4e, 1u);
            }
        }
    }

    {
        const u32 bflags = read_at<u32>(btl_ctx, 0x00);
        if ((bflags & 0x1080u) == 0u) {
            u8* const obj_9ca8 = read_global_ptr(kGlobal00439CA8PtrAddr);
            switch (v_4a4) {
            case 1: {
                const u32 c0 = read_at<u32>(read_at<u8*>(btl_ctx, 0x20), 0xC0);
                if (camp_func_002840b8(c0) != 0) {
                    ui_func_002274c8(
                        obj_9ca8,
                        2,
                        static_cast<u16>(c0),
                        read_at<u32>(read_at<u8*>(btl_ctx, 0x20), 0x278),
                        0u,
                        0u);
                } else {
                    u8* const b28 = read_at<u8*>(btl_ctx, 0x28);
                    const s16 s4 = read_at<s16>(b28, 4);
                    const u32 s0 = s4 < 0 ? read_at<u16>(b28, 2) : static_cast<u16>(s4);
                    const u32 s1 = s4 < 0 ? 0u : 1u;
                    ui_func_002274c8(
                        obj_9ca8,
                        v_4a4,
                        0u,
                        read_at<u32>(read_at<u8*>(btl_ctx, 0x20), 0x278),
                        s0,
                        s1);
                }
                break;
            }
            case 2:
            case 3:
                ui_func_002274c8(
                    obj_9ca8,
                    v_4a4,
                    static_cast<u16>(v_4a0),
                    read_at<u32>(read_at<u8*>(btl_ctx, 0x20), 0x278),
                    0u,
                    0u);
                break;
            case 8:
                ui_func_002274c8(obj_9ca8, v_4a4, static_cast<u16>(v_4a8), 0u, 0u, 0u);
                break;
            case 9:
            case 11:
            case 12:
                if (bflags & 0x02000000u) {
                    ui_func_002274c8(obj_9ca8, v_4a4, 0u, 0u, 0u, 0u);
                } else {
                    ui_func_002274c8(obj_9ca8, v_4a4, 1u, 0u, 0u, 0u);
                }
                break;
            case 10:
                for (s32 j = 0; j < 0x6D; ++j) {
                    if (read_at<u8>(btl_ctx, 0x38 + j) != 0u) {
                        ui_func_002274c8(obj_9ca8, v_4a4, 0u, 0u, 0u, 0u);
                        break;
                    }
                }
                break;
            default:
                break;
            }
        }
    }

    if ((static_cast<u32>(v_4b0) & read_at<u32>(read_at<u8*>(camera, 0), 0x48B8)) != 0u) {
        script_vm_func_00228ac4(
            camera, read_at<s16>(read_at<u8*>(btl_ctx, 0x20), 0x6E), 5u);
    }

    if ((read_at<u32>(btl_ctx, 0x00) & 0x1080u) != 0u &&
        (read_at<u32>(read_at<u8*>(camera, 0), 0x44A4) & 2u) != 0u) {
        battle_func_0023c71c(3u, btl_ctx);
    }
}
