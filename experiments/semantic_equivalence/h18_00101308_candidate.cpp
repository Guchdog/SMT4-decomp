#include "engine/runtime_blocks.h"

#include <cstdint>

extern "C" {
void engine_func_002c5fbc();
void engine_func_001076d8(u32 a, u32 b);
void AsdMemory_func_0010376c(u32 size);
void func_00105e2c(u32 value);
void AsdFile_func_0010250c();
u32  engine_func_0010db6c();
void engine_func_00106db4(u32 value);
void func_00106d88();
void engine_func_00106bcc();
void engine_func_00106ce4();
s32  engine_func_00103e4c();
void func_00103c08();
void AsdNgc_func_00103aa0();
void battle_func_00105460(void* block);
void func_00105ddc(u32 value);
void engine_func_00105b38();
u32  battle_func_002c5fa4(u32 a, u32 b, u32 c);
u32  ui_func_002c5f7c(u32 a, u32 b);
void func_00104298();
void func_00105db4(u32 index, f32 s0, f32 s1, f32 s2, f32 s3);
void* ui_func_002c5f58(void* dst, u32 table, u32 size, u32 count);
void engine_func_001059b4(void* object);
void engine_func_001051f8(void* object);
void engine_func_002c5e3c(const char* name, u32 a, u32 b, u32 c);
void engine_func_00105438();
void func_00105dcc(u32 value);
f32* func_00103760();
f32* func_001035d4();
f32* func_00103754();
f32* func_0010428c();
f32* func_00105c44();
void AsdModel_func_0010495c(u32 a, u32 b);
void script_vm_func_001041d8();
f32* script_vm_func_002c5e20();
void* func_00104db0();
void* script_vm_func_002c5e10();
void* AsdGxCommandList_func_002c5d90();
void ui_func_00102aa0();
void AsdPrim_func_001042c8(void* arg);
void AsdProcess_func_00102e80(u32 arg);
void func_00103f70();
void AsdTMTexTable_func_00105080(const char* path);
void func_00103c70();
void IfTouch_Init();
void ui_func_00102848();
void engine_func_001058ec();
void engine_func_00107144();
void engine_func_00107050();
void engine_func_00107020();
void func_00104dcc(u32 value);
void func_00103ef8(u32 value);
void engine_func_00106b4c();
void AsdTMTexTable_func_002c5b04(u32 a, u32 b);
void engine_func_002c5ab8(u32 a, u32 b);
void GameData_func_00102cf0();
void func_00104de8(u32 value);
void func_00105df4(u32 value);
void engine_func_00106024();
void engine_func_00105e9c();
void engine_func_001065f4();
void soundEffect_func_0010368c();
void func_00105c1c();
void script_vm_func_002c5a6c();
void script_vm_func_00104e68();
void AsdSequence_func_002c59b8(u32 a, u32 b, u32 c);
void engine_func_002c5978(const char* name, u32 priority, u32 a2, u32 a3,
                          void (*callback)(void*), u32 a5, u32 a6);
void AsdCamera_func_00105c50(void* arg);
void AsdModelProcess_func_00103ff8(u32 a, u32 b, u32 c, u32 d);
void FrameTex_func_00104378(u32 arg);
void engine_func_00102dc4(u32 value);
void engine_func_001069bc(u32 object, f32 s0, f32 s1, f32 s2, f32 s3);
void ui_func_002c5948(u32 value);
void camp_func_002c5918(u32 value);
void script_vm_func_002c58cc(u32 value);
u32  engine_func_002c586c(void* out);
void func_00103de4(u64 value);
void func_00103cbc(u32 value);
void engine_func_0010b578();
u32  func_00103744();
u32  func_001076a0();
void func_002c584c(u32 opcode, u32 enable);
void func_00105e3c(u32 a, u32 b);
void crt_func_00102438();
void engine_func_00105914();
void func_00103fb0(u32 value);
u32  ui_func_001074dc(u32 value);
void camp_func_001071b4();
void engine_func_00107208();
void engine_func_00105338();
void engine_func_00102f18(u32 value);
void engine_func_001062e0();
void engine_func_00105f3c();
void engine_func_001066ac();
void func_00103f8c();
void engine_func_00105848(u32 value);
void* engine_func_002c583c(u32 index);
f32  func_00105da4();
void func_0010527c();
void func_00105bac();
u32  func_00103dd4();
void battle_func_00123858();
void func_002c5820(u32 value);
void func_0010753c();
u32  func_00104184();
void func_00103ccc();
u32  func_00104194();
void script_vm_func_00103c20();
u32  func_00105070();
void func_001041a4();
void engine_func_00104df8();
void engine_func_001034c8();
u32  func_00103df4();
void func_00103c54();
void script_vm_func_002c5810();
void engine_func_00104274();
void func_002c57fc(u32 value);
u32  engine_func_00105194();
void func_002c0ee0();
u32  func_0010541c();
void engine_func_002c57c4(u32 value);
void func_00103484();
void func_00106f14();
void func_00103f14();
u32  func_002c57b4();
void func_00106e04();
u32  func_002c57a4();
void nn_sdk_func_002c5644(u32 a, u32 b, void* c);
void engine_func_002c5624(u32 value);
} // extern "C"

namespace {

using smt4::engine::CrtMainState;

constexpr std::uintptr_t kCrtMainStateAddr = 0x00446DB0u;
constexpr std::uintptr_t kRenderRegisterBaseAddr = 0x0044EA00u;
constexpr std::uintptr_t kCrtOverlayFlagAddr = 0x0044D048u;
constexpr std::uintptr_t kCrtModeContextAddr = 0x0044E368u;

inline CrtMainState& crt_main_state() {
    return *reinterpret_cast<CrtMainState*>(kCrtMainStateAddr);
}

inline u8*& render_register_base() {
    return *reinterpret_cast<u8**>(kRenderRegisterBaseAddr);
}

inline u8& crt_overlay_flag() {
    return *reinterpret_cast<u8*>(kCrtOverlayFlagAddr);
}

inline void*& crt_mode_context() {
    return *reinterpret_cast<void**>(kCrtModeContextAddr);
}

// `svc #0x28` (nn::svc::GetSystemTick) at 0x00101B80 and 0x00101F08.
__attribute__((always_inline)) inline u64 SystemTick() {
    register u32 r0 asm("r0");
    register u32 r1 asm("r1");
    asm volatile("svc #0x28" : "=r"(r0), "=r"(r1) :: "memory");
    return (static_cast<u64>(r1) << 32) | r0;
}

// Signed 64x64 -> bits [95:32] for (s64)a * 0x3BAD34AEELL, matching 0x00101F20..0x00101F5C.
inline s64 MulTickToNs(s64 a) {
    const u32 a_lo = static_cast<u32>(static_cast<u64>(a));
    const s32 a_hi = static_cast<s32>(static_cast<u64>(a) >> 32);
    const u32 b_lo = 0xBAD34AEEu;
    const u32 b_hi = 3u;

    const u64 p00 = static_cast<u64>(a_lo) * b_lo;
    const u64 p01 = static_cast<u64>(a_lo) * b_hi;
    const s64 p10 = static_cast<s64>(a_hi) * static_cast<s64>(b_lo);
    const s64 p11 = static_cast<s64>(a_hi) * static_cast<s64>(b_hi);

    const s64 mid = static_cast<s64>(p00 >> 32) + static_cast<s64>(p01) + p10;
    return mid + (p11 << 32);
}

// Signed 64-bit division by 1000 via 0x20C49BA5E353F7CFULL >> 71, matching 0x00101F60..0x00101FDC.
inline s32 NsToMicroseconds(s64 ns) {
    const u32 a_lo = static_cast<u32>(static_cast<u64>(ns));
    const s32 a_hi = static_cast<s32>(static_cast<u64>(ns) >> 32);
    const u32 m_lo = 0xE353F7CFu;
    const u32 m_hi = 0x20C49BA5u;

    const u64 p00 = static_cast<u64>(a_lo) * m_lo;
    const u64 p01 = static_cast<u64>(a_lo) * m_hi;
    const s64 p10 = static_cast<s64>(a_hi) * static_cast<s64>(m_lo);
    const s64 p11 = static_cast<s64>(a_hi) * static_cast<s64>(m_hi);

    const u64 mid_u = (p00 >> 32) + (p01 & 0xFFFFFFFFu) + (static_cast<u64>(p10) & 0xFFFFFFFFu);
    const s64 hi = p11 + static_cast<s64>(p01 >> 32) + (p10 >> 32) + static_cast<s64>(mid_u >> 32);
    const s64 q = hi >> 7;
    return static_cast<s32>(q + (ns < 0 ? 1 : 0));
}

inline s32 TickDeltaToMicroseconds(s64 delta) {
    return NsToMicroseconds(MulTickToNs(delta));
}

inline void CreateDrawTask(const char* name, u32 priority, u32 callback) {
    using Callback = void (*)(void*);
    engine_func_002c5978(name, priority, 0, 0,
                         reinterpret_cast<Callback>(static_cast<std::uintptr_t>(callback)),
                         0, 0);
}

} // namespace

extern "C" [[noreturn]] void h18_00101308_candidate(void) {
    CrtMainState& state = crt_main_state();

    // 0x00101310..0x00101358: system bring-up.
    engine_func_002c5fbc();
    engine_func_001076d8(0u, 0x12345678u);
    AsdMemory_func_0010376c(0x100000u);
    func_00105e2c(1u);
    AsdFile_func_0010250c();
    engine_func_00106db4(engine_func_0010db6c());
    func_00106d88();
    engine_func_00106bcc();
    engine_func_00106ce4();
    if (engine_func_00103e4c() == 0) {
        func_00103c08();
    }
    AsdNgc_func_00103aa0();

    // 0x0010138C..0x00101390: stereo_enabled = 1.
    state.stereo_enabled = 1u;

    // 0x0010135C..0x001013B0: eleven-word initialiser passed to battle_func_00105460.
    {
        alignas(8) u32 block[11] = {};
        block[0] = 0x100000u;
        block[1] = 0x800u;
        block[2] = 0x80000u;
        block[3] = 0x80u;
        block[4] = 0x100000u;
        block[5] = 0u;
        block[6] = 0x501u;
        block[7] = 0u;
        block[8] = 0u;
        block[9] = 0x8D62u;
        block[10] = 0x8D62u;
        battle_func_00105460(block);
    }

    func_00105ddc(1u);
    engine_func_00105b38();

    // 0x001013C0..0x001013FC: render-register base initialization.
    {
        u8* base = render_register_base();
        *reinterpret_cast<u32*>(base + 0x136Cu) = 0u;
        *reinterpret_cast<u32*>(base + 0x1384u) = battle_func_002c5fa4(6u, 7u, 0u);
        base = render_register_base();
        *reinterpret_cast<u32*>(base + 0x1378u) = ui_func_002c5f7c(5u, 1u);
    }

    func_00104298();
    func_00105db4(0u, 0.0f, 0.0f, 0.0f, 0.0f);
    func_00105db4(1u, 0.0f, 0.0f, 0.0f, 0.0f);

    // 0x00101438..0x00101470: 0x8C-byte display-list descriptor.
    {
        alignas(8) u8 object[0x8C] = {};
        u8* result = static_cast<u8*>(ui_func_002c5f58(object, 0x0010716Cu, 0x3Cu, 2u));
        *reinterpret_cast<u32*>(result + 0x80u) = 0u;
        *reinterpret_cast<u16*>(result + 0x84u) = 0x8058u;
        *reinterpret_cast<u32*>(result + 0x88u) = 0u;
        *reinterpret_cast<u32*>(object + 0x80u) = 2u;
        *reinterpret_cast<u16*>(object + 0x84u) = 0x8D62u;
        *reinterpret_cast<u32*>(object + 0x88u) = 0x400u;
        engine_func_001059b4(object);
    }

    // 0x00101474..0x001014B0: ten-word mode descriptor.
    {
        alignas(8) u32 desc[10] = {5u, 5u, 0x80u, 0x80u, 4u, 4u, 8u, 8u, 4u, 4u};
        engine_func_001051f8(desc);
    }

    // 0x001014B4..0x001014C4: default shader.
    engine_func_002c5e3c("nwgfx_DefaultShader.bcsdr", 0u, 1u, 0x80u);
    engine_func_00105438();
    func_00105dcc(1u);

    // 0x001014D4..0x00101528: engine scalars.
    *func_00103760() = 3.0f;
    *func_001035d4() = 20000.0f;
    *func_00103754() = 12.0f;
    *func_0010428c() = 0.5f;
    *func_00105c44() = 0.4f;
    AsdModel_func_0010495c(0x100u, 0x30000u);
    script_vm_func_001041d8();
    *script_vm_func_002c5e20() = 1000.0f;

    // 0x0010152C..0x001015C4: project the loaded scene rectangle.
    if (func_00104db0() != nullptr) {
        u8* object = static_cast<u8*>(script_vm_func_002c5e10());
        u32* holder = *reinterpret_cast<u32**>(object + 0x260u);
        void** vtable = *reinterpret_cast<void***>(holder);
        using GetFn = u8* (*)(void*);
        u8* rect = reinterpret_cast<GetFn>(vtable[4])(holder);
        if (rect != nullptr && (*reinterpret_cast<u32*>(rect) & 0x40000000u) != 0u) {
            const f32 a = *reinterpret_cast<f32*>(rect + 0x0Cu);
            const f32 b = *reinterpret_cast<f32*>(rect + 0x14u);
            const f32 c = *reinterpret_cast<f32*>(rect + 0x18u);
            const f32 value = *script_vm_func_002c5e20();
            const f32 half = 0.5f;
            const f32 w = value * a;
            const f32 ya = b - w * half;
            const f32 yb = b + w * half;
            const f32 h = c + value * half;
            const f32 y1 = c - value * half;
            const f32 height = h - y1;
            *reinterpret_cast<f32*>(rect + 0x10u) = height;
            *reinterpret_cast<f32*>(rect + 0x0Cu) = (yb - ya) / height;
            *reinterpret_cast<f32*>(rect + 0x14u) = (yb + ya) * half;
            *reinterpret_cast<f32*>(rect + 0x18u) = (h + y1) * half;
        }
    }

    // 0x001015CC..0x0010172C: render/process bring-up.
    state.gx_08 = AsdGxCommandList_func_002c5d90();
    state.gx_0c = AsdGxCommandList_func_002c5d90();
    ui_func_00102aa0();
    AsdPrim_func_001042c8(reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x100000u)));
    AsdProcess_func_00102e80(0x163u);
    func_00103f70();
    AsdTMTexTable_func_00105080("tex/sdds4TopDir.dat");
    func_00103c70();
    IfTouch_Init();
    ui_func_00102848();
    engine_func_001058ec();
    engine_func_00107144();
    engine_func_00107050();
    engine_func_00107020();
    func_00104dcc(7u);
    func_00103ef8(2u);
    engine_func_00106b4c();
    AsdTMTexTable_func_002c5b04(0x2Cu, 0u);
    engine_func_002c5ab8(0x2Cu, 0u);
    GameData_func_00102cf0();
    func_00104de8(0u);
    func_00105df4(1u);
    engine_func_00106024();
    engine_func_00105e9c();
    engine_func_001065f4();
    soundEffect_func_0010368c();
    func_00105c1c();
    script_vm_func_002c5a6c();
    script_vm_func_00104e68();
    AsdSequence_func_002c59b8(0x18u, 0u, 0u);

    // 0x00101730..0x00101AC8: 23 AsdProcess draw tasks.
    CreateDrawTask("BeforeDraw1L", 0x65u, 0x00103B58u);
    CreateDrawTask("Draw1SetTargetProc", 0x66u, 0x00103D10u);
    CreateDrawTask("Draw1ModelLDone", 0x69u, 0x001035E0u);
    CreateDrawTask("Draw1CashS1", 0x6Eu, 0x001026C4u);
    CreateDrawTask("Draw1EplL", 0x75u, 0x00106130u);
    CreateDrawTask("DrawULCD2DBegin", 0x72u, 0x00103670u);
    CreateDrawTask("Draw1CashE1", 0x74u, 0x00102634u);
    CreateDrawTask("Draw1CashS1", 0x83u, 0x00102724u);
    CreateDrawTask("Draw1CashE2", 0xCBu, 0x00102678u);
    CreateDrawTask("BeforeDraw1R", 0xCCu, 0x00103BA0u);
    CreateDrawTask("Draw1ModelR", 0xCDu, 0x00102810u);
    CreateDrawTask("Draw1Proc1", 0xD2u, 0x00102760u);
    CreateDrawTask("Draw1EplR", 0xD3u, 0x00106160u);
    CreateDrawTask("Draw1Proc2", 0xE1u, 0x001027C0u);
    CreateDrawTask("DrawU2DBegin_NCL", 0x7Au, 0x00103D9Cu);
    CreateDrawTask("DrawU2DBegin_NCR", 0xD8u, 0x00103DB8u);
    CreateDrawTask("DrawU2DBegin_TLL", 0x76u, 0x00103D9Cu);
    CreateDrawTask("DrawU2DBegin_TLR", 0xD4u, 0x00103DB8u);
    CreateDrawTask("Draw2SetTargetProc", 0xE2u, 0x00103D5Cu);
    CreateDrawTask("DrawDLCD2DBegin", 0xE4u, 0x00103654u);
    CreateDrawTask("Draw2Proc", 0x162u, 0x00106190u);
    CreateDrawTask("DrawUFadeProc", 0x85u, 0x00102CDCu);
    CreateDrawTask("DrawDFadeProc", 0x160u, 0x00102CC8u);

    // 0x00101AC8..0x00101B44.
    AsdCamera_func_00105c50(reinterpret_cast<void*>(static_cast<std::uintptr_t>(3u)));
    AsdModelProcess_func_00103ff8(0x67u, 0x68u, 0xE3u, 0u);
    FrameTex_func_00104378(1u);
    engine_func_00102dc4(0u);
    engine_func_001069bc(static_cast<u32>(reinterpret_cast<std::uintptr_t>(render_register_base())),
                         0.25f, 0.2f, 1.0f, 1.0f);
    ui_func_002c5948(7u);
    camp_func_002c5918(7u);
    script_vm_func_002c58cc(1u);

    // 0x00101B48..0x00101B78: one-shot tick calibration.
    {
        state.shutdown = 0u;
        u32 tick_out[4] = {};
        engine_func_002c586c(tick_out);
        const u64 scaled = static_cast<u64>(tick_out[0]) * 1000000ULL;
        func_00103de4(scaled);
        func_00103cbc(static_cast<u32>(scaled));
    }

    const f32 frame_budget = 100.0f;

    while (true) {
        // 0x00101B80..0x00101B88.
        state.tick_20 = SystemTick();
        engine_func_0010b578();
        state.render_ready = func_00103744() != 0u ? 1u : 0u;

        u32 stereo_disable = 0u;
        if (func_001076a0() != 0u) {
            state.stereo_enabled = 1u;
            stereo_disable = 0u;
            func_002c584c(0xCCu, 1u);
            func_002c584c(0xD8u, 1u);
            func_002c584c(0xDBu, 1u);
            func_002c584c(0xDEu, 1u);
            func_002c584c(0xDFu, 1u);
        } else {
            state.stereo_enabled = 0u;
            stereo_disable = 1u;
            func_002c584c(0xCCu, 0u);
            func_002c584c(0xD8u, 0u);
            func_002c584c(0xDBu, 0u);
            func_002c584c(0xDEu, 0u);
            func_002c584c(0xDFu, 0u);
        }

        func_00105e3c(0u, stereo_disable);
        if (state.stereo_enabled != 0u) {
            u32 next = state.stereo_counter_1c + 1u;
            if (static_cast<s32>(next) > 2) {
                next = 2u;
            }
            state.stereo_counter_1c = next;
        } else {
            state.stereo_counter_1c = 0u;
        }

        crt_func_00102438();
        if (state.timer_enabled != 0u) {
            engine_func_00105914();
            if (state.timer_enabled != 0u) {
                if (static_cast<s32>(state.timer_10) >= 0x1E) {
                    state.timer_10 -= 0x1Eu;
                    func_00103fb0(1u);
                    if (ui_func_001074dc(1u) != 0u) {
                        camp_func_001071b4();
                        engine_func_00107208();
                    }
                }
                state.timer_10 += 1u;
                engine_func_00105338();
            }
        }

        engine_func_00102f18(0u);
        if (state.shutdown == 0u) {
            if (crt_overlay_flag() == 0u) {
                engine_func_001062e0();
                engine_func_00105f3c();
                engine_func_001066ac();
            }
            func_00103f8c();
            engine_func_00105848(static_cast<s32>(state.stereo_counter_1c) >= 2 ? 1u : 0u);
            if (engine_func_002c583c(1u) == nullptr && crt_overlay_flag() == 0u) {
                func_00103484();
            }
        }

        // 0x00101F04..0x00102034: frame timing.
        state.tick_28 = SystemTick();
        const s64 delta = static_cast<s64>(state.tick_28 - state.tick_20);
        const s32 elapsed = TickDeltaToMicroseconds(delta);
        const f32 fps = func_00105da4();
        state.frame_load_18 = static_cast<u32>(
            static_cast<s32>(static_cast<f32>(elapsed) * frame_budget / fps));

        if (crt_overlay_flag() == 0u) {
            if (static_cast<s32>(state.frame_load_18) < 100) {
                func_0010527c();
            } else {
                func_00105bac();
            }
        }

        if (state.shutdown != 0u && func_00103dd4() != 0u) {
            battle_func_00123858();
            if (crt_overlay_flag() != 0u) {
                func_002c5820(3u);
            }
            func_0010753c();
            if (func_00104184() != 0u) {
                func_00103ccc();
            }
            if (func_00104194() != 0u) {
                script_vm_func_00103c20();
            }
            if (func_00105070() != 0u) {
                func_001041a4();
            }
            engine_func_00104df8();
            engine_func_001034c8();
            func_00103c08();
        }

        if (func_00103df4() == 2u) {
            if (crt_overlay_flag() != 0u) {
                func_002c5820(2u);
            }
            func_00103c54();
            script_vm_func_002c5810();
            engine_func_00104274();
            if (crt_overlay_flag() != 0u) {
                func_002c57fc(2u);
            }
        }

        if (state.shutdown != 0u) {
            continue;
        }

        // 0x00102140..0x00102184: menu mode latch.
        const u32 mode = engine_func_00105194();
        if (mode == 1u || mode == 2u) {
            if (state.mode_latch == 0u) {
                state.fade_14 = 0x58u;
            }
            state.mode_latch = 1u;
        } else if (mode == 3u) {
            if (state.mode_latch == 0u) {
                // 0x001021FC..0x001022AC: mode 3 shutdown path.
                if (crt_overlay_flag() != 0u) {
                    func_002c5820(0u);
                }
                battle_func_00123858();
                func_00106e04();
                if (func_002c57b4() != 0u || func_002c57a4() != 0u) {
                    if (crt_overlay_flag() != 0u) {
                        func_002c5820(3u);
                        nn_sdk_func_002c5644(0u, 0u, crt_mode_context());
                    }
                    state.shutdown = 1u;
                }
                if (state.shutdown != 0u) {
                    continue;
                }
                if (crt_overlay_flag() != 0u) {
                    func_002c57fc(0u);
                }
                script_vm_func_002c5810();
            } else {
                func_002c0ee0();
            }
        }

        if (state.shutdown != 0u) {
            continue;
        }
        if (func_0010541c() == 0u) {
            continue;
        }

        engine_func_002c57c4(1u);
        if (crt_overlay_flag() != 0u) {
            func_002c5820(1u);
        }
        battle_func_00123858();
        func_00106f14();
        func_00103f14();

        if (func_002c57b4() != 0u || func_002c57a4() != 0u) {
            if (crt_overlay_flag() != 0u) {
                func_002c5820(3u);
                nn_sdk_func_002c5644(0u, 0u, crt_mode_context());
            }
            state.shutdown = 1u;
        }

        if (state.shutdown == 0u && crt_overlay_flag() != 0u) {
            func_002c57fc(1u);
        }

        engine_func_002c5624(1u);
    }
}
