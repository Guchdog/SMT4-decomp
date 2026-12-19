#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using f32 = float;

constexpr u32 kBitsPosOne = 0x3F800000u;

constexpr u32 kAddrMatSetIdentity = 0x002BC014u;
constexpr u32 kAddrMatCombine = 0x002BBDACu;
constexpr u32 kAddrMatUpload = 0x002BBD58u;

using FnMatSetIdentity = void (*)(f32* mtx);
using FnMatCombine = void (*)(u8* gpu, f32* dst, const f32* src_a, const f32* src_b);
using FnMatUpload = void (*)(u32 handle, const f32* mtx);

struct GpuMatrixState {
    u8 pad_0000[0x052C]; // +0x0000..+0x052B
    u32 handle_052c;     // +0x052C
    f32 mat_0530[16];    // +0x0530..+0x056F
    f32 mat_0570[16];    // +0x0570..+0x05AF
    u8 dirty_05b0;       // +0x05B0
    u8 pad_05b1[0x0B5B]; // +0x05B1..+0x110B
    f32 mat_110c[16];    // +0x110C..+0x114B
    f32 mat_114c[16];    // +0x114C..+0x118B
    f32 mat_118c[16];    // +0x118C..+0x11CB
};
static_assert(offsetof(GpuMatrixState, handle_052c) == 0x052Cu, "handle_052c offset");
static_assert(offsetof(GpuMatrixState, mat_0530) == 0x0530u, "mat_0530 offset");
static_assert(offsetof(GpuMatrixState, mat_0570) == 0x0570u, "mat_0570 offset");
static_assert(offsetof(GpuMatrixState, dirty_05b0) == 0x05B0u, "dirty_05b0 offset");
static_assert(offsetof(GpuMatrixState, mat_110c) == 0x110Cu, "mat_110c offset");
static_assert(offsetof(GpuMatrixState, mat_114c) == 0x114Cu, "mat_114c offset");
static_assert(offsetof(GpuMatrixState, mat_118c) == 0x118Cu, "mat_118c offset");

inline u32 float_to_bits(f32 v) {
    u32 bits = 0u;
    __builtin_memcpy(&bits, &v, sizeof(bits));
    return bits;
}

inline bool is_identity_matrix(const f32* m) {
    return float_to_bits(m[0]) == kBitsPosOne && m[1] == 0.0f && m[2] == 0.0f && m[3] == 0.0f &&
           m[4] == 0.0f && float_to_bits(m[5]) == kBitsPosOne && m[6] == 0.0f && m[7] == 0.0f &&
           m[8] == 0.0f && m[9] == 0.0f && float_to_bits(m[10]) == kBitsPosOne && m[11] == 0.0f &&
           m[12] == 0.0f && m[13] == 0.0f && m[14] == 0.0f && float_to_bits(m[15]) == kBitsPosOne;
}

} // namespace

extern "C" void h18_002c1b64_candidate(u8* gpu) {
    auto* const state = reinterpret_cast<GpuMatrixState*>(gpu);

    if (state->dirty_05b0 != 0u || !is_identity_matrix(state->mat_0530)) {
        reinterpret_cast<FnMatSetIdentity>(kAddrMatSetIdentity)(state->mat_0530);
        reinterpret_cast<FnMatSetIdentity>(kAddrMatSetIdentity)(state->mat_0570);
        reinterpret_cast<FnMatCombine>(kAddrMatCombine)(
            gpu, state->mat_114c, state->mat_110c, state->mat_0530);
        reinterpret_cast<FnMatUpload>(kAddrMatUpload)(state->handle_052c, state->mat_118c);
        state->dirty_05b0 = 0u;
    }
}
