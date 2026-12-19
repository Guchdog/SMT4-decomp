#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using f32 = float;

constexpr u32 kAddrApplyColor = 0x002B668Cu;
using FnApplyColor = void (*)(u32 handle, const f32* rgba);

struct GpuColorState {
    u8 pad_0000[0x052C]; // +0x0000..+0x052B
    u32 handle_052c;     // +0x052C
    u8 pad_0530[0x0C9C]; // +0x0530..+0x11CB
    f32 rgba[4];         // +0x11CC..+0x11DB
    u8 dirty;            // +0x11DC
};
static_assert(offsetof(GpuColorState, handle_052c) == 0x052Cu, "handle_052c offset");
static_assert(offsetof(GpuColorState, rgba) == 0x11CCu, "rgba offset");
static_assert(offsetof(GpuColorState, dirty) == 0x11DCu, "dirty offset");

} // namespace

extern "C" void h18_002c1abc_candidate(u8* gpu) {
    auto* const state = reinterpret_cast<GpuColorState*>(gpu);
    const f32 one = 1.0f;

    if (state->dirty != 0u || state->rgba[0] != one || state->rgba[1] != one ||
        state->rgba[2] != one || state->rgba[3] != one) {
        state->rgba[0] = one;
        state->rgba[1] = one;
        state->rgba[2] = one;
        state->rgba[3] = one;
        reinterpret_cast<FnApplyColor>(kAddrApplyColor)(state->handle_052c, state->rgba);
    }

    state->dirty = 0u;
}
