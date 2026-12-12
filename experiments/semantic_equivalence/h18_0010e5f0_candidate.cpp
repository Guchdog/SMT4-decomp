#include "engine/asd_scene.h"
#include "types.h"
#include <cstdint>

namespace {

using smt4::engine::AsdSceneCreateDesc;
using smt4::engine::AsdSceneEffectData;
using smt4::engine::AsdSceneGlobals;
using smt4::engine::AsdSceneNodeData;
using smt4::engine::AsdSceneObject;
using smt4::engine::AsdSceneSlot;

constexpr u32 kAsdSceneGlobalsAddr = 0x00464C00u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void* AsdRes_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C31BCu)();
}

inline void* AsdScene_CreateNodeObject(const AsdSceneCreateDesc* desc, void* ctx) {
    return reinterpret_cast<void* (*)(const AsdSceneCreateDesc*, void*)>(0x0011D8E4u)(desc, ctx);
}

inline u32 AsdRes_BuildKey(void* data) {
    return reinterpret_cast<u32 (*)(void*)>(0x002C2BE8u)(data);
}

inline void* AsdScene_CreateEffectObject(const AsdSceneCreateDesc* desc, void* ctx) {
    return reinterpret_cast<void* (*)(const AsdSceneCreateDesc*, void*)>(0x0011FF20u)(desc, ctx);
}

inline void* AsdScene_CreateLight() {
    return reinterpret_cast<void* (*)()>(0x001186B4u)();
}

inline void* AsdScene_CreateEnv() {
    return reinterpret_cast<void* (*)()>(0x00118C7Cu)();
}

inline AsdSceneObject* AllocSceneObject() {
    auto* const obj = static_cast<AsdSceneObject*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdSceneObject), 1u));
    obj->index = -1;
    obj->object = nullptr;
    obj->data = nullptr;
    return obj;
}

inline AsdSceneCreateDesc MakeCreateDesc() {
    AsdSceneCreateDesc desc{};
    desc.enabled = 1u;
    desc.visible = 1u;
    desc.field_0c = 1u;
    return desc;
}

} // namespace

extern "C" void h18_0010e5f0_candidate() {
    auto* const scene =
        reinterpret_cast<AsdSceneGlobals*>(static_cast<std::uintptr_t>(kAsdSceneGlobalsAddr));

    for (u32 i = 0u; i < 2u; ++i) {
        AsdSceneObject* const node = AllocSceneObject();
        void* const node_ctx = AsdRes_GetContext();
        const AsdSceneCreateDesc node_desc = MakeCreateDesc();
        void* const node_obj = AsdScene_CreateNodeObject(&node_desc, node_ctx);
        node->object = node_obj;

        auto* const node_data =
            *reinterpret_cast<AsdSceneNodeData**>(static_cast<u8*>(node_obj) + 8);
        node->data = node_data;
        node_data->color_r = 0.2f;
        node_data->color_g = 0.2f;
        node_data->color_b = 0.2f;
        node_data->color_a = 1.0f;
        node_data->key = AsdRes_BuildKey(&node_data->color_r);
        scene->slot->nodes[i] = node;

        AsdSceneObject* const effect = AllocSceneObject();
        void* const effect_ctx = AsdRes_GetContext();
        const AsdSceneCreateDesc effect_desc = MakeCreateDesc();
        void* const effect_obj = AsdScene_CreateEffectObject(&effect_desc, effect_ctx);
        effect->object = effect_obj;

        auto* const effect_data =
            *reinterpret_cast<AsdSceneEffectData**>(static_cast<u8*>(effect_obj) + 8);
        effect->data = effect_data;
        effect_data->field_c8 = 0.9f;
        effect_data->field_cc = 0.9f;
        effect_data->field_d0 = 1.0f;
        effect_data->field_d4 = 1.0f;
        effect_data->color_r = 0.1f;
        effect_data->color_g = 0.0f;
        effect_data->color_b = 0.0f;
        effect_data->color_a = 1.0f;
        effect_data->field_d8 = 0.0f;
        effect_data->field_dc = 1.0f;
        effect_data->field_e0 = 0.0f;
        effect_data->field_e4 = 0.5f;
        scene->slot->effects[i] = effect;

        scene->slot->lights[i] = AsdScene_CreateLight();
        scene->slot->environments[i] = AsdScene_CreateEnv();
    }
}
