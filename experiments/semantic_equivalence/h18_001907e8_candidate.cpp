#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct UIFadeWork {
    u8 pad_00[0x04]; // +0x00..+0x04 (untouched)
    s32 state;       // +0x04 (0=idle, 1=fade out, 2=fade in)
    s32 frame;       // +0x08
    f32 alpha;       // +0x0C
};
static_assert(offsetof(UIFadeWork, state) == 0x04);
static_assert(offsetof(UIFadeWork, frame) == 0x08);
static_assert(offsetof(UIFadeWork, alpha) == 0x0C);
static_assert(sizeof(UIFadeWork) == 0x10);

struct UIFadeGlobal {
    u8 pad_00[0x04];  // +0x00..+0x04
    UIFadeWork* work; // +0x04
};
static_assert(offsetof(UIFadeGlobal, work) == 0x04);

constexpr u32 kUIFadeGlobalAddr = 0x0043DD38u;
constexpr s32 kFadeFrames = 8;
constexpr f32 kAlphaStep = 0.0625f;
constexpr f32 kAlphaMax = 0.5f;

} // namespace

extern "C" s32 h18_001907e8_candidate() {
    UIFadeWork* const work = reinterpret_cast<UIFadeGlobal*>(kUIFadeGlobalAddr)->work;
    switch (work->state) {
    case 1: {
        const s32 frame = work->frame;
        work->frame = frame + 1;
        work->alpha = kAlphaMax - static_cast<f32>(frame) * kAlphaStep;
        if (work->frame >= kFadeFrames) {
            work->alpha = 0.0f;
            work->state = 0;
        }
        break;
    }
    case 2: {
        const s32 frame = work->frame;
        work->frame = frame + 1;
        work->alpha = static_cast<f32>(frame) * kAlphaStep;
        if (work->frame >= kFadeFrames) {
            work->alpha = kAlphaMax;
            work->state = 0;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
