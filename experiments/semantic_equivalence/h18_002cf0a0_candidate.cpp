#include "engine/asd_frame.h"

extern "C" {
s32 AsdTMTexTable_IsGroupLoaded(u32 group_id);
s32 AsdRes_IsLoaded(u32 group_id, u32 row_id);
void AsdRes_Request(u32 group_id, u32 row_id);
void ScriptVm_LoadTable(const char* path, u32* out_handle, u32 flags);
}

namespace {

using smt4::engine::SmokeFadeScene;
using smt4::engine::SmokeFadeTexture;

constexpr u32 kSmokeFadePtrAddr = 0x0043DF28u;
constexpr u32 kSmokeFadeTexturesAddr = 0x0043DF40u;
constexpr u32 kSmokeFadeSceneSize = 0x28u;
constexpr u32 kCalcCallbackAddr = 0x001AD5F8u;
constexpr u32 kDrawCallbackAddr = 0x001AD3F0u;

inline SmokeFadeScene*& SmokeFadeSlot() {
    return *reinterpret_cast<SmokeFadeScene**>(
        static_cast<std::uintptr_t>(kSmokeFadePtrAddr));
}

inline SmokeFadeTexture* SmokeFadeTextures() {
    return reinterpret_cast<SmokeFadeTexture*>(
        static_cast<std::uintptr_t>(kSmokeFadeTexturesAddr));
}

}  // namespace

extern "C" void h18_002cf0a0_candidate(u32 arg0, u32 arg1) {
    SmokeFadeScene*& slot = SmokeFadeSlot();
    if (slot == nullptr) {
        slot = static_cast<SmokeFadeScene*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, kSmokeFadeSceneSize, 1u));
    }

    SmokeFadeScene* scene = slot;
    scene->calc = nullptr;
    scene->field_04 = 0u;
    scene->field_08 = 0u;
    scene->field_0c = 0u;
    scene->field_10 = 0u;
    scene->field_14 = 0u;
    scene->field_18 = 0u;
    scene->field_1c = 0.0f;
    scene->field_20 = 0.0f;
    scene->field_24 = 0u;

    scene->calc = AsdUi_Create("SmokeFade Calc", 1u, 0u, 0u,
                               kCalcCallbackAddr, 0u, nullptr);

    const u32 calc_handle =
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(scene->calc));
    AsdUi_CreateLabel("SmokeFade DrawUpLeft", 0x81u, 0u, 0u,
                      kDrawCallbackAddr, 0u, nullptr, calc_handle);
    AsdUi_CreateLabel("SmokeFade DrawUpRight", 0xDFu, 0u, 0u,
                      kDrawCallbackAddr, 0u, nullptr, calc_handle);

    scene->field_18 = 0u;
    scene->field_0c = 0u;
    scene->field_24 = 0u;
    scene->field_20 = 1.0f;
    scene->field_1c = 1.0f;
    scene->field_10 = arg0;
    scene->field_14 = arg1;

    SmokeFadeTexture* textures = SmokeFadeTextures();
    for (u32 i = 0u; i < 2u; ++i) {
        SmokeFadeTexture* entry = &textures[i];
        if (AsdTMTexTable_IsGroupLoaded(entry->group_id) == 0) {
            smt4::engine::AsdTMTexTable_func_002c5b04(entry->group_id, 0u);
            entry->table_loaded = 1u;
        }
        if (AsdRes_IsLoaded(entry->group_id, entry->row_id) == 0) {
            AsdRes_Request(entry->group_id, entry->row_id);
            entry->row_loaded = 1u;
        }
    }

    ScriptVm_LoadTable("event/smoke_fade.tbl", &scene->field_08, 0u);
}
