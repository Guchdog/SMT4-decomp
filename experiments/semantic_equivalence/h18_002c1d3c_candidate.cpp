#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;

constexpr u32 kAddrBindObj = 0x00138734u;
constexpr u32 kAddrSetEnabled = 0x001456D0u;

using FnBindObj = void (*)(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2);
using FnSetEnabled = void (*)(u32 enabled);

struct BoundObj {
    u8 pad_00[0x14]; // +0x00..+0x13
    u32 field_14;    // +0x14
    u32 field_18;    // +0x18
    u8 pad_1c[0x14]; // +0x1C..+0x2F
    u32 field_30;    // +0x30
    u32 field_34;    // +0x34
    u32 field_38;    // +0x38
    u32 field_3c;    // +0x3C
    u32 field_40;    // +0x40
};
static_assert(offsetof(BoundObj, field_14) == 0x14u, "field_14 offset");
static_assert(offsetof(BoundObj, field_18) == 0x18u, "field_18 offset");
static_assert(offsetof(BoundObj, field_30) == 0x30u, "field_30 offset");
static_assert(offsetof(BoundObj, field_34) == 0x34u, "field_34 offset");
static_assert(offsetof(BoundObj, field_38) == 0x38u, "field_38 offset");
static_assert(offsetof(BoundObj, field_3c) == 0x3Cu, "field_3c offset");
static_assert(offsetof(BoundObj, field_40) == 0x40u, "field_40 offset");

struct GpuBindState {
    u8 pad_0000[0x11E4]; // +0x0000..+0x11E3
    const BoundObj* obj; // +0x11E4
    u8 dirty;            // +0x11E8
    u8 enabled_state;    // +0x11E9
};
static_assert(offsetof(GpuBindState, obj) == 0x11E4u, "obj offset");
static_assert(offsetof(GpuBindState, dirty) == 0x11E8u, "dirty offset");
static_assert(offsetof(GpuBindState, enabled_state) == 0x11E9u, "enabled_state offset");

} // namespace

extern "C" void h18_002c1d3c_candidate(u8* gpu, const BoundObj* obj) {
    auto* const state = reinterpret_cast<GpuBindState*>(gpu);

    if (state->dirty != 0u || state->obj != obj) {
        state->obj = obj;
        if (obj != nullptr) {
            reinterpret_cast<FnBindObj>(kAddrBindObj)(
                obj->field_14,
                obj->field_18,
                obj->field_34,
                obj->field_30,
                obj->field_38,
                obj->field_3c,
                obj->field_40);
            state->enabled_state = 3u;
        }
    }

    state->dirty = 0u;
    const u8 desired = (obj != nullptr) ? 1u : 0u;
    if (state->enabled_state != desired) {
        reinterpret_cast<FnSetEnabled>(kAddrSetEnabled)(desired);
        state->enabled_state = desired;
    }
}
