#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using f32 = float;

using SetModeFn = void (*)(u32 mode);

constexpr u32 kUniteEffectPtrAddr = 0x0043DD90u;
constexpr u32 kGpuStatePtrAddr = 0x0044EA00u;

constexpr u32 kModeStackOffset = 0x124Cu;

constexpr u32 kThreshFlag1Kind2 = 0x320u;
constexpr u32 kThreshFlag1Kind34 = 0x375u;
constexpr u32 kThreshFlag0Kind2 = 0x28Eu;
constexpr u32 kThreshFlag0Kind34 = 0x311u;

constexpr s32 kState6FadeLimit = 0x14;

constexpr u32 kBitsPosOne = 0x3F800000u;
constexpr u32 kBitsNegOne = 0xBF800000u;
constexpr u32 kBitsRadToUnit = 0x4222F983u;       // 128.0f / pi
constexpr u32 kBitsInv180 = 0x3BB60B61u;          // 1.0f / 180.0f
constexpr u32 kBitsPi = 0x40490FDBu;              // pi
constexpr u32 kBitsFadeStep = 0x3D4CCCCDu;        // 0.05f

struct RenderModeStack {
    u32 index;          // +0x00
    u32 pad_04;         // +0x04
    u32 entries[4];     // +0x08..+0x17
    u8 dirty;           // +0x18
    u8 pad_19[3];       // +0x19..+0x1B
    SetModeFn set_mode; // +0x1C
};
static_assert(offsetof(RenderModeStack, index) == 0x00u, "index offset");
static_assert(offsetof(RenderModeStack, entries) == 0x08u, "entries offset");
static_assert(offsetof(RenderModeStack, dirty) == 0x18u, "dirty offset");
static_assert(offsetof(RenderModeStack, set_mode) == 0x1Cu, "set_mode offset");

struct UniteEffect {
    u8 pad_00[0x04]; // +0x00..+0x03
    u32 state;       // +0x04
    s32 timer;       // +0x08
    u8 pad_0c[0x12]; // +0x0C..+0x1D
    u16 kind;        // +0x1E
    u8 flag20;       // +0x20
    u8 pad_21[0x5B]; // +0x21..+0x7B
    u32 draw_arg2;   // +0x7C
    u32 draw_arg0;   // +0x80
};
static_assert(offsetof(UniteEffect, state) == 0x04u, "state offset");
static_assert(offsetof(UniteEffect, timer) == 0x08u, "timer offset");
static_assert(offsetof(UniteEffect, kind) == 0x1Eu, "kind offset");
static_assert(offsetof(UniteEffect, flag20) == 0x20u, "flag20 offset");
static_assert(offsetof(UniteEffect, draw_arg2) == 0x7Cu, "draw_arg2 offset");
static_assert(offsetof(UniteEffect, draw_arg0) == 0x80u, "draw_arg0 offset");

struct CameraState {
    u8 pad_00[0x04]; // +0x00..+0x03
    f32 eye_x;       // +0x04
    u8 pad_08[0x04]; // +0x08..+0x0B
    f32 eye_z;       // +0x0C
    f32 target_x;    // +0x10
    u8 pad_14[0x04]; // +0x14..+0x17
    f32 target_z;    // +0x18
    u8 pad_1c[0x0C]; // +0x1C..+0x27
    f32 fov_deg;     // +0x28
};
static_assert(offsetof(CameraState, eye_x) == 0x04u, "eye_x offset");
static_assert(offsetof(CameraState, eye_z) == 0x0Cu, "eye_z offset");
static_assert(offsetof(CameraState, target_x) == 0x10u, "target_x offset");
static_assert(offsetof(CameraState, target_z) == 0x18u, "target_z offset");
static_assert(offsetof(CameraState, fov_deg) == 0x28u, "fov_deg offset");

inline u32 float_to_bits(f32 v) {
    u32 bits = 0u;
    __builtin_memcpy(&bits, &v, sizeof(bits));
    return bits;
}

inline f32 bits_to_float(u32 bits) {
    f32 v = 0.0f;
    __builtin_memcpy(&v, &bits, sizeof(v));
    return v;
}

inline f32 hardware_sqrtf(f32 x) {
    // Emits VFPv2 vsqrt.f32 directly because default ARMv6K flags keep math-errno
    // enabled, which lowers __builtin_sqrtf to an external sqrtf() libcall.
    f32 result;
    __asm__("vsqrt.f32 %0, %1" : "=t"(result) : "t"(x));
    return result;
}

inline void push_render_mode(u8* gpu, u32 mode) {
    auto* stk = reinterpret_cast<RenderModeStack*>(gpu + kModeStackOffset);
    const u32 idx = stk->index;
    const u32 prev = stk->entries[idx];
    const u32 next = idx + 1u;
    stk->index = next;
    stk->entries[next] = mode;
    if (stk->dirty != 0u || prev != mode) {
        stk->set_mode(mode);
        stk->dirty = 0u;
    }
}

inline void pop_render_mode(u8* gpu) {
    auto* stk = reinterpret_cast<RenderModeStack*>(gpu + kModeStackOffset);
    const u32 idx = stk->index;
    const u32 prev = stk->entries[idx];
    const u32 next = idx - 1u;
    const u32 restored = stk->entries[next];
    stk->index = next;
    if (stk->dirty != 0u || prev != restored) {
        stk->set_mode(restored);
        stk->dirty = 0u;
    }
}

inline s32 compute_state3_threshold(const UniteEffect* effect) {
    if (effect->flag20 != 0u) {
        if (effect->kind == 2u) {
            return static_cast<s32>(kThreshFlag1Kind2);
        }
        if (effect->kind == 3u || effect->kind == 4u) {
            return static_cast<s32>(kThreshFlag1Kind34);
        }
        return 0;
    }
    if (effect->kind == 2u) {
        return static_cast<s32>(kThreshFlag0Kind2);
    }
    if (effect->kind == 3u || effect->kind == 4u) {
        return static_cast<s32>(kThreshFlag0Kind34);
    }
    return 0;
}

inline bool should_draw(const UniteEffect* effect, s32 threshold) {
    if (effect->state == 3u) {
        return effect->timer > threshold;
    }
    if (effect->state == 4u || effect->state == 5u) {
        return true;
    }
    if (effect->state == 6u) {
        return effect->timer < kState6FadeLimit;
    }
    return false;
}

using FnGetMode = u32 (*)(u32, u32);
using FnCampPrepare = void (*)();
using FnGetCamera = const CameraState* (*)();
using FnAcosf = f32 (*)(f32);
using FnTanf = f32 (*)(f32);
using FnDrawBillboard = void (*)(u32, u32, u32, const f32*, f32, f32, u32, u32);
using FnGpuFlush = void (*)(void*);

constexpr u32 kAddrGetMode = 0x002C5F7Cu;
constexpr u32 kAddrCampPrepare = 0x002A0DE8u;
constexpr u32 kAddrGetCamera = 0x002C5218u;
constexpr u32 kAddrAcosf = 0x002885D4u;
constexpr u32 kAddrTanf = 0x00288424u;
constexpr u32 kAddrDrawBillboard = 0x0033E394u;
constexpr u32 kAddrGpuFlush0 = 0x002C1B64u;
constexpr u32 kAddrGpuFlush1 = 0x002C1ABCu;

} // namespace

extern "C" u32 h18_0032b0b4_candidate() {
    const auto* effect = *reinterpret_cast<const UniteEffect* const*>(kUniteEffectPtrAddr);
    u8* const gpu = *reinterpret_cast<u8* const*>(kGpuStatePtrAddr);

    const u32 mode = reinterpret_cast<FnGetMode>(kAddrGetMode)(1u, 0u);
    push_render_mode(gpu, mode);

    const s32 threshold = compute_state3_threshold(effect);
    if (should_draw(effect, threshold)) {
        reinterpret_cast<FnCampPrepare>(kAddrCampPrepare)();
        const CameraState* const cam = reinterpret_cast<FnGetCamera>(kAddrGetCamera)();

        const f32 dx = cam->target_x - cam->eye_x;
        const f32 dy = 0.0f;
        const f32 dz = cam->target_z - cam->eye_z;
        const f32 dist = hardware_sqrtf(dx * dx + dy * dy + dz * dz);
        const f32 inv_dist = 1.0f / dist;
        const f32 nx = dx * inv_dist;
        const f32 ny = dy * inv_dist;
        const f32 nz = dz * inv_dist;

        const f32 dot = 0.0f * nx + 0.0f * ny + (-1.0f) * nz;
        const u32 dot_bits = float_to_bits(dot);
        f32 angle;
        if (dot_bits == kBitsPosOne) {
            angle = 0.0f;
        } else if (dot_bits == kBitsNegOne) {
            angle = 128.0f;
        } else {
            angle = reinterpret_cast<FnAcosf>(kAddrAcosf)(dot) * bits_to_float(kBitsRadToUnit);
            if ((-1.0f) * nx - 0.0f * nz < 0.0f) {
                angle = -angle;
            }
        }

        f32 pos[3];
        pos[0] = cam->target_x + nx * 20.0f;
        pos[1] = -7.5f + ny * 20.0f;
        pos[2] = cam->target_z + nz * 20.0f;

        const f32 dist_offset = dist - (-20.0f);
        const f32 fov_arg = cam->fov_deg * 0.5f * bits_to_float(kBitsInv180) * bits_to_float(kBitsPi);
        const f32 tan_val = reinterpret_cast<FnTanf>(kAddrTanf)(fov_arg);
        const f32 scale = dist_offset / (120.0f / tan_val);

        f32 alpha = 1.0f;
        if (effect->state == 6u) {
            alpha -= static_cast<f32>(effect->timer) * bits_to_float(kBitsFadeStep);
        }
        const u32 alpha_byte = static_cast<u32>(alpha * 255.0f);
        const u32 color = alpha_byte - 0x100u;

        reinterpret_cast<FnDrawBillboard>(kAddrDrawBillboard)(
            effect->draw_arg0, 0u, effect->draw_arg2, pos, scale, angle, color, 0u);
    }

    pop_render_mode(*reinterpret_cast<u8* const*>(kGpuStatePtrAddr));

    reinterpret_cast<FnGpuFlush>(kAddrGpuFlush0)(*reinterpret_cast<void* const*>(kGpuStatePtrAddr));
    reinterpret_cast<FnGpuFlush>(kAddrGpuFlush1)(*reinterpret_cast<void* const*>(kGpuStatePtrAddr));
    return 0u;
}
