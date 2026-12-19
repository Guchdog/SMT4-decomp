#include "types.h"
#include <cstddef>

namespace {

struct InnerMetrics {
    u8 pad_00[0x24]; // +0x00..+0x24
    u16 width;       // +0x24
    u16 height;      // +0x26
};
static_assert(offsetof(InnerMetrics, width) == 0x24);
static_assert(offsetof(InnerMetrics, height) == 0x26);

struct ObjPart04 {
    u8 pad_00[0x10];       // +0x00..+0x10
    InnerMetrics* metrics; // +0x10
};
static_assert(offsetof(ObjPart04, metrics) == 0x10);

struct OverrideDims {
    u8 pad_00[0x14]; // +0x00..+0x14
    s32 width;       // +0x14
    s32 height;      // +0x18
};
static_assert(offsetof(OverrideDims, width) == 0x14);
static_assert(offsetof(OverrideDims, height) == 0x18);

struct ObjPart08 {
    u8 pad_00[0x0C];     // +0x00..+0x0C
    OverrideDims* dims;  // +0x0C
};
static_assert(offsetof(ObjPart08, dims) == 0x0C);

struct ScaleTargetObj {
    u8 pad_00[0x04];  // +0x00..+0x04
    ObjPart04* p04;   // +0x04
    ObjPart08* p08;   // +0x08
    u8 pad_0c[0x04];  // +0x0C..+0x10
    float pad_x;      // +0x10
    float pad_y;      // +0x14
    u8 pad_18[0x04];  // +0x18..+0x1C
    u8 use_override;  // +0x1C
};
static_assert(offsetof(ScaleTargetObj, p04) == 0x04);
static_assert(offsetof(ScaleTargetObj, p08) == 0x08);
static_assert(offsetof(ScaleTargetObj, pad_x) == 0x10);
static_assert(offsetof(ScaleTargetObj, pad_y) == 0x14);
static_assert(offsetof(ScaleTargetObj, use_override) == 0x1C);

inline float AbsF(float x) {
    return __builtin_fabsf(x);
}

} // namespace

extern "C" void h18_0023abd4_candidate(
    const ScaleTargetObj* obj, float* out_vec3, float scale) {
    const InnerMetrics* const metrics = obj->p04->metrics;
    float w;
    float h;
    if (obj->use_override != 0u) {
        const OverrideDims* const dims = obj->p08->dims;
        w = static_cast<float>(dims->width);
        h = static_cast<float>(dims->height);
    } else {
        w = static_cast<float>(metrics->width) + AbsF(obj->pad_x) * 2.0f;
        h = static_cast<float>(metrics->height) + AbsF(obj->pad_y) * 2.0f;
    }

    const float max_dim = (w > h) ? w : h;
    const float scaled_max = max_dim * scale;
    out_vec3[0] = scaled_max;
    out_vec3[1] = scaled_max;
    out_vec3[2] = (static_cast<float>(metrics->width) * scale) * 0.5f;
}
