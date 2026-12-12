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
static_assert(offsetof(AsdSceneCreateDesc, field_04) == 0x04);
static_assert(offsetof(AsdSceneCreateDesc, field_08) == 0x08);
static_assert(offsetof(AsdSceneCreateDesc, field_0c) == 0x0C);
static_assert(sizeof(AsdSceneCreateDesc) == 0x10);

struct AsdSceneFogParams {
    u32 kind;           // +0x00
    f32 near_distance;  // +0x04
    f32 far_distance;   // +0x08
    f32 density;        // +0x0C
};
static_assert(offsetof(AsdSceneFogParams, near_distance) == 0x04);
static_assert(offsetof(AsdSceneFogParams, far_distance) == 0x08);
static_assert(offsetof(AsdSceneFogParams, density) == 0x0C);
static_assert(sizeof(AsdSceneFogParams) == 0x10);

struct AsdSceneFog {
    u32 field_00;               // +0x00
    void* object;               // +0x04
    void* data;                 // +0x08
    AsdSceneFogParams* params;  // +0x0C
};
static_assert(offsetof(AsdSceneFog, object) == 0x04);
static_assert(offsetof(AsdSceneFog, data) == 0x08);
static_assert(offsetof(AsdSceneFog, params) == 0x0C);
static_assert(sizeof(AsdSceneFog) == 0x10);

struct AsdSceneFogData {
    u8 pad_00[0xB4];
    f32 field_b4;    // +0xB4
    f32 field_b8;    // +0xB8
    f32 field_bc;    // +0xBC
    f32 field_c0;    // +0xC0
    u8 pad_c4[0x04];
    u32 params_rel;  // +0xC8
};
static_assert(offsetof(AsdSceneFogData, field_b4) == 0xB4);
static_assert(offsetof(AsdSceneFogData, params_rel) == 0xC8);

struct AsdSceneObjectPrefix {
    u8 pad_00[0x08];
    void* data;  // +0x08
};
static_assert(offsetof(AsdSceneObjectPrefix, data) == 0x08);

struct AsdSceneGlobals {
    void* slot;          // +0x00
    AsdSceneFog** fogs;  // +0x04
};
static_assert(offsetof(AsdSceneGlobals, fogs) == 0x04);

constexpr u32 kAsdSceneAddr = 0x00464C00u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void* AsdRes_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C31BCu)();
}

inline void* AsdScene_CreateFogObject(const AsdSceneCreateDesc* desc, void* context) {
    return reinterpret_cast<void* (*)(const AsdSceneCreateDesc*, void*)>(0x001203D8u)(
        desc, context);
}

inline u8* AsdRelPtr(u8* base, u32 offset) {
    if (base == nullptr) {
        return nullptr;
    }
    const u32 rel = *reinterpret_cast<const u32*>(base + offset);
    return rel != 0 ? base + offset + rel : nullptr;
}

}  // namespace

extern "C" void h18_0010bd34_candidate() {
    auto* const scene =
        reinterpret_cast<AsdSceneGlobals*>(static_cast<std::uintptr_t>(kAsdSceneAddr));

    for (u32 i = 0; i < 2u; ++i) {
        auto* const fog = static_cast<AsdSceneFog*>(
            AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdSceneFog), 1u));
        fog->field_00 = 0u;
        fog->object = nullptr;
        fog->data = nullptr;
        fog->params = nullptr;

        auto* const fog_bytes = reinterpret_cast<u8*>(fog);
        fog_bytes[0] = static_cast<u8>(i);
        fog_bytes[1] = 0u;

        AsdSceneCreateDesc desc{};
        desc.enabled = 1u;
        desc.visible = 1u;
        desc.field_04 = 0u;
        desc.field_08 = 0u;
        desc.field_0c = 1u;

        void* const ctx = AsdRes_GetContext();
        void* const obj = AsdScene_CreateFogObject(&desc, ctx);
        fog->object = obj;

        void* const raw_data =
            reinterpret_cast<const AsdSceneObjectPrefix*>(obj)->data;
        fog->data = raw_data;

        auto* const data = static_cast<AsdSceneFogData*>(raw_data);
        data->field_b4 = 0.3f;
        data->field_b8 = 0.3f;
        data->field_bc = 0.5f;
        data->field_c0 = 1.0f;

        auto* const params = reinterpret_cast<AsdSceneFogParams*>(
            AsdRelPtr(reinterpret_cast<u8*>(raw_data),
                      offsetof(AsdSceneFogData, params_rel)));
        fog->params = params;

        params->kind = 3u;
        params->near_distance = 100.0f;
        params->far_distance = 5000.0f;
        params->density = 10.0f;

        scene->fogs[i] = fog;
    }
}
