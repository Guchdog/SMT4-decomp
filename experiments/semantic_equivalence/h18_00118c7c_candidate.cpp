#include "types.h"
#include <cstddef>

namespace {

struct AsdSceneCreateDesc {
    u8 enabled;
    u8 visible;
    u8 pad_02[0x02];
    u32 field_04;
    u32 field_08;
    u32 field_0c;
};
static_assert(offsetof(AsdSceneCreateDesc, field_04) == 0x04);
static_assert(offsetof(AsdSceneCreateDesc, field_08) == 0x08);
static_assert(offsetof(AsdSceneCreateDesc, field_0c) == 0x0C);
static_assert(sizeof(AsdSceneCreateDesc) == 0x10);

struct AsdSceneObject {
    s32 index;
    void* object;
    void* data;
};
static_assert(offsetof(AsdSceneObject, object) == 0x04);
static_assert(offsetof(AsdSceneObject, data) == 0x08);
static_assert(sizeof(AsdSceneObject) == 0x0C);

struct AsdSceneEnvData {
    u8 pad_00[0xB8];
    u32 kind;       // +0xB8
    f32 color_r;    // +0xBC
    f32 color_g;    // +0xC0
    f32 color_b;    // +0xC4
    f32 color_a;    // +0xC8
    f32 field_cc;   // +0xCC
    f32 field_d0;   // +0xD0
    f32 field_d4;   // +0xD4
    f32 field_d8;   // +0xD8
    f32 field_dc;   // +0xDC
    f32 field_e0;   // +0xE0
    f32 field_e4;   // +0xE4
    f32 field_e8;   // +0xE8
    f32 field_ec;   // +0xEC
    f32 field_f0;   // +0xF0
    f32 field_f4;   // +0xF4
    f32 field_f8;   // +0xF8
    u32 field_fc;   // +0xFC
    u32 field_100;  // +0x100
    u32 field_104;  // +0x104
    u32 field_108;  // +0x108
    f32 field_10c;  // +0x10C
    f32 field_110;  // +0x110
    f32 field_114;  // +0x114
};
static_assert(offsetof(AsdSceneEnvData, kind) == 0xB8);
static_assert(offsetof(AsdSceneEnvData, field_fc) == 0xFC);
static_assert(offsetof(AsdSceneEnvData, field_10c) == 0x10C);
static_assert(sizeof(AsdSceneEnvData) == 0x118);

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 align_flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, align_flag);
}

inline void* AsdRes_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C31BCu)();
}

inline void* AsdScene_CreateEnvObject(const AsdSceneCreateDesc* desc, void* context) {
    return reinterpret_cast<void* (*)(const AsdSceneCreateDesc*, void*)>(0x0012B3B0u)(
        desc, context);
}

inline u32 AsdRes_BuildKey(const void* data) {
    return reinterpret_cast<u32 (*)(const void*)>(0x002C2BE8u)(data);
}

} // namespace

extern "C" void* h18_00118c7c_candidate() {
    auto* const env = static_cast<AsdSceneObject*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x0Cu, 1u));
    env->index = -1;
    env->object = nullptr;
    env->data = nullptr;

    AsdSceneCreateDesc desc{};
    desc.enabled = 1u;
    desc.visible = 1u;
    desc.field_04 = 0u;
    desc.field_08 = 0u;
    desc.field_0c = 1u;

    void* const context = AsdRes_GetContext();
    void* const object = AsdScene_CreateEnvObject(&desc, context);
    env->object = object;

    auto* const data = static_cast<AsdSceneEnvData*>(
        *reinterpret_cast<void**>(static_cast<u8*>(object) + 0x08));
    env->data = data;

    data->kind = 0u;

    data->field_10c = -0.40824828f;
    data->field_110 = -0.81649655f;
    data->field_114 = -0.40824828f;

    data->color_r = 0.2f;
    data->color_g = 0.2f;
    data->color_b = 0.2f;
    data->color_a = 1.0f;
    data->field_fc = AsdRes_BuildKey(&data->color_r);

    data->field_cc = 1.0f;
    data->field_d0 = 1.0f;
    data->field_d4 = 1.0f;
    data->field_d8 = 1.0f;
    data->field_100 = AsdRes_BuildKey(&data->field_cc);

    data->field_dc = 0.8f;
    data->field_e0 = 0.8f;
    data->field_e4 = 0.8f;
    data->field_e8 = 1.0f;
    data->field_104 = AsdRes_BuildKey(&data->field_dc);

    data->field_ec = 0.8f;
    data->field_f0 = 0.8f;
    data->field_f4 = 0.8f;
    data->field_f8 = 1.0f;
    data->field_108 = AsdRes_BuildKey(&data->field_ec);

    return env;
}
