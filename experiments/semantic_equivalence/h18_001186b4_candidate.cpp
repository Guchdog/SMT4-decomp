#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdSceneCreateDesc {
    u8 enabled;     // +0x00
    u8 visible;     // +0x01
    u8 pad_02[2];   // +0x02
    u32 field_04;   // +0x04
    u32 field_08;   // +0x08
    u32 field_0c;   // +0x0C
};

static_assert(offsetof(AsdSceneCreateDesc, enabled) == 0x00);
static_assert(offsetof(AsdSceneCreateDesc, visible) == 0x01);
static_assert(offsetof(AsdSceneCreateDesc, field_04) == 0x04);
static_assert(offsetof(AsdSceneCreateDesc, field_08) == 0x08);
static_assert(offsetof(AsdSceneCreateDesc, field_0c) == 0x0C);
static_assert(sizeof(AsdSceneCreateDesc) == 0x10);

struct AsdSceneObject {
    s32 index;      // +0x00
    void* object;   // +0x04
    void* data;     // +0x08
};

static_assert(offsetof(AsdSceneObject, index) == 0x00);
static_assert(offsetof(AsdSceneObject, object) == 0x04);
static_assert(offsetof(AsdSceneObject, data) == 0x08);
static_assert(sizeof(AsdSceneObject) == 0x0C);

struct AsdSceneLightData {
    u8 pad_00[0x48];
    f32 field_48;   // +0x48: 0.0f
    f32 field_4c;   // +0x4C: 15.0f
    f32 field_50;   // +0x50: 5.0f
    u8 pad_54[0x64];
    u32 kind;       // +0xB8: 2
    f32 color_r;    // +0xBC: 0.2f
    f32 color_g;    // +0xC0: 0.2f
    f32 color_b;    // +0xC4: 0.2f
    f32 color_a;    // +0xC8: 1.0f
    f32 field_cc;   // +0xCC: 1.0f
    f32 field_d0;   // +0xD0: 1.0f
    f32 field_d4;   // +0xD4: 1.0f
    f32 field_d8;   // +0xD8: 1.0f
    f32 field_dc;   // +0xDC: 0.0f
    f32 field_e0;   // +0xE0: 0.0f
    f32 field_e4;   // +0xE4: -1.0f
    f32 field_e8;   // +0xE8: 0.01f
    f32 field_ec;   // +0xEC: 0.001f
    f32 field_f0;   // +0xF0: 0.0001f
    f32 field_f4;   // +0xF4: 1.0f
    f32 field_f8;   // +0xF8: 1.0f
    f32 field_fc;   // +0xFC: pi/2 (1.5707964f)
};

static_assert(offsetof(AsdSceneLightData, field_48) == 0x48);
static_assert(offsetof(AsdSceneLightData, kind) == 0xB8);
static_assert(offsetof(AsdSceneLightData, field_dc) == 0xDC);
static_assert(offsetof(AsdSceneLightData, field_fc) == 0xFC);

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void* AsdRes_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C31BCu)();
}

inline void* AsdScene_CreateLightObject(const AsdSceneCreateDesc* desc, void* context) {
    return reinterpret_cast<void* (*)(const AsdSceneCreateDesc*, void*)>(0x0012AAF4u)(
        desc, context);
}

} // namespace

extern "C" void* h18_001186b4_candidate() {
    auto* const obj = static_cast<AsdSceneObject*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdSceneObject), 1u));
    obj->index = -1;
    obj->object = nullptr;
    obj->data = nullptr;

    void* const ctx = AsdRes_GetContext();
    AsdSceneCreateDesc desc{};
    desc.enabled = 1u;
    desc.visible = 1u;
    desc.field_04 = 0u;
    desc.field_08 = 0u;
    desc.field_0c = 1u;

    void* const light_obj = AsdScene_CreateLightObject(&desc, ctx);
    obj->object = light_obj;

    auto* const data = *reinterpret_cast<AsdSceneLightData**>(
        static_cast<u8*>(light_obj) + 8);
    obj->data = data;

    data->kind = 2u;
    data->field_48 = 0.0f;
    data->field_4c = 15.0f;
    data->field_50 = 5.0f;

    data->color_r = 0.2f;
    data->color_g = 0.2f;
    data->color_b = 0.2f;
    data->color_a = 1.0f;

    data->field_cc = 1.0f;
    data->field_d0 = 1.0f;
    data->field_d4 = 1.0f;
    data->field_d8 = 1.0f;

    data->field_e8 = 0.01f;
    data->field_ec = 0.001f;
    data->field_f0 = 0.0001f;

    data->field_f4 = 1.0f;
    data->field_f8 = 1.0f;
    data->field_fc = 1.5707964f;

    data->field_dc = 0.0f;
    data->field_e0 = 0.0f;
    data->field_e4 = -1.0f;

    return obj;
}
