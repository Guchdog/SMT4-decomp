#include <cstdint>

struct UIFadeState {
    std::uint32_t field_00;
    std::int32_t mode;
    std::int32_t frame;
    float alpha;
};

struct UIFadeRoot {
    std::uint32_t field_00;
    UIFadeState* fade;
};

// UIFade's separately referenced calculation callback (0x001907e8).
// DECOMP_FUNC(0x001907e8, 168)
extern "C" std::uint32_t UIFade_CalcTaskCallback() {
    auto* root = *reinterpret_cast<UIFadeRoot* const*>(0x0043DD38u);
    UIFadeState* fade = root->fade;
    const std::int32_t mode = fade->mode;
    if (mode == 0) {
        return 0u;
    }

    constexpr float kStep = 0.0625f; // 0x3d800000
    constexpr float kPeak = 0.5f;    // 0x3f000000
    if (mode == 1) {
        const std::int32_t t = fade->frame;
        const std::int32_t next_t = t + 1;
        fade->frame = next_t;
        fade->alpha = kPeak - static_cast<float>(t) * kStep;
        if (next_t >= 8) {
            fade->alpha = 0.0f;
            fade->mode = 0;
        }
    } else if (mode == 2) {
        const std::int32_t t = fade->frame;
        const std::int32_t next_t = t + 1;
        fade->frame = next_t;
        fade->alpha = static_cast<float>(t) * kStep;
        if (next_t >= 8) {
            fade->alpha = kPeak;
            fade->mode = 0;
        }
    }
    return 0u;
}
