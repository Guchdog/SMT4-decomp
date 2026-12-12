#include "engine/asd_scene.h"
#include <cstdint>

namespace {

using smt4::engine::AsdCameraAnim;
using smt4::engine::AsdCameraAnimOwner;
using smt4::engine::AsdCameraAnimSource;
using smt4::engine::AsdCameraCreateDesc;
using smt4::engine::AsdCameraScene;
using smt4::engine::AsdCameraTrack;
using smt4::engine::AsdCameraTrackDesc;

constexpr u32 kType44E858 = 0x0044E858u;
constexpr u32 kType44E820 = 0x0044E820u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void* AsdRes_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C31BCu)();
}

inline void* AsdRes_GetDevice() {
    return reinterpret_cast<void* (*)()>(0x002C31D8u)();
}

inline void* AsdRes_Create(void* desc, void* context, void* device, void* a3) {
    return reinterpret_cast<void* (*)(void*, void*, void*, void*)>(0x002C3188u)(
        desc, context, device, a3);
}

inline void* AsdAnim_CreateTrack(void* track, void* context) {
    return reinterpret_cast<void* (*)(void*, void*)>(0x002A6108u)(track, context);
}

inline void AsdAnim_SetupTrack(
    void* track, void* desc, void* a2, void* a3, s32 flag) {
    reinterpret_cast<void (*)(void*, void*, void*, void*, s32)>(0x002A5CA4u)(
        track, desc, a2, a3, flag);
}

inline s32 AsdScene_MatchTrack(void* owner, void* track) {
    return reinterpret_cast<s32 (*)(void*, void*)>(0x00245478u)(owner, track);
}

inline u8* AsdRelPtr(u8* base, u32 offset) {
    if (base == nullptr) {
        return nullptr;
    }
    const u32 rel = *reinterpret_cast<const u32*>(base + offset);
    return rel != 0u ? base + offset + rel : nullptr;
}

inline void* AsdVtableType(void* object) {
    void** vtable = *reinterpret_cast<void***>(object);
    using GetTypeFn = void* (*)(void*);
    return reinterpret_cast<GetTypeFn>(vtable[2])(object);
}

inline void* AsdTypeMatch(void* object, u32 type) {
    if (object == nullptr) {
        return nullptr;
    }
    void* current = AsdVtableType(object);
    void* const target = reinterpret_cast<void*>(static_cast<std::uintptr_t>(type));
    while (current != target) {
        current = *reinterpret_cast<void**>(current);
        if (current == nullptr) {
            return nullptr;
        }
    }
    return object;
}

inline void* AsdRes_AllocObject(void* context, u32 size, u32 align) {
    void** vtable = *reinterpret_cast<void***>(context);
    using AllocFn = void* (*)(void*, u32, u32);
    return reinterpret_cast<AllocFn>(vtable[2])(context, size, align);
}

} // namespace

extern "C" AsdCameraAnim* h18_00310124_candidate(AsdCameraScene* scene) {
    AsdCameraAnim* const anim = static_cast<AsdCameraAnim*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdCameraAnim), 1u));

    u8* entry = nullptr;
    if (scene->entry_rel != 0u) {
        entry = reinterpret_cast<u8*>(scene) + 0x48u + scene->entry_rel + 0x1Cu;
    }
    u8* const end = entry != nullptr
        ? entry + scene->entry_count * 0x10u
        : reinterpret_cast<u8*>(
              static_cast<std::uintptr_t>(scene->entry_count) * 0x10u);

    anim->scene = scene;

    while (entry != end) {
        u8* const source = AsdRelPtr(entry, 0x0Cu);

        void* const context = AsdRes_GetContext();
        void* const device = AsdRes_GetDevice();

        AsdCameraCreateDesc desc;
        desc.source = source;
        desc.field_04 = 1u;
        desc.field_08 = 8u;
        desc.field_0c = 4u;
        desc.field_10 = 0u;
        desc.field_14 = 0u;
        desc.field_18 = 0u;
        desc.field_1c = 4u;
        desc.field_20 = 0u;
        desc.field_24 = 1u;

        void* const created = AsdRes_Create(
            &desc,
            context,
            device,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(4u)));

        anim->object_44E858 = AsdTypeMatch(created, kType44E858);
        anim->object_44E820 = AsdTypeMatch(anim->object_44E858, kType44E820);

        auto* const owner = static_cast<AsdCameraAnimOwner*>(anim->object_44E820);
        AsdCameraAnimSource* const anim_source = owner->source;
        const s32 node_count = scene->node_count;

        if (anim_source != nullptr) {
            const f32 duration = anim_source->clip->duration;
            for (s32 index = 0; index < node_count; ++index) {
                u8* node = nullptr;
                if (scene->node_rel != 0u) {
                    u8* const table = reinterpret_cast<u8*>(scene) + 0x80u +
                                      scene->node_rel + static_cast<u32>(index) * 0x10u;
                    node = AsdRelPtr(table, 0x28u);
                }

                AsdCameraTrackDesc track_desc{};
                track_desc.source = node;
                track_desc.time = duration;
                track_desc.field_08 = 0x40u;
                track_desc.field_0c = 1u;

                void* const context_now = AsdRes_GetContext();
                void* const track_memory =
                    AsdRes_AllocObject(context_now, sizeof(AsdCameraTrack), 4u);

                AsdCameraTrack* track = nullptr;
                if (track_memory != nullptr) {
                    track = static_cast<AsdCameraTrack*>(
                        AsdAnim_CreateTrack(track_memory, context_now));
                    u32 raw_time = 0u;
                    __builtin_memcpy(&raw_time, &track_desc.time, sizeof(raw_time));
                    AsdAnim_SetupTrack(
                        track,
                        &track_desc,
                        reinterpret_cast<void*>(static_cast<std::uintptr_t>(raw_time)),
                        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x40u)),
                        static_cast<s32>(static_cast<s8>(track_desc.field_0c)));
                }

                anim->track = track;

                void** const track_vtable = *reinterpret_cast<void***>(track);
                using BindFn = void (*)(void*, void*);
                reinterpret_cast<BindFn>(track_vtable[3])(track, anim_source);

                auto* const live = static_cast<AsdCameraTrack*>(anim->track);
                const f32 value =
                    live->evaluate(live->evaluate_arg, live->param_a, live->param_b, 0.0f);
                const f32 previous = live->current;
                live->previous = previous;
                live->current = value;
                live->field_58 = 1u;

                if (AsdScene_MatchTrack(anim->object_44E820, live) != 0) {
                    u8* const grid = *reinterpret_cast<u8**>(
                        reinterpret_cast<u8*>(anim->object_44E820) + 0x28u);
                    const s32 count =
                        (static_cast<s32>(*reinterpret_cast<u32*>(grid + 0x10u)) -
                         static_cast<s32>(*reinterpret_cast<u32*>(grid + 0x0Cu))) >> 2;
                    const s32 rows = *reinterpret_cast<s32*>(grid + 0x28u);
                    if (count > 0 && rows > 0) {
                        void** const cells = *reinterpret_cast<void***>(grid + 0x1Cu);
                        cells[0] = live;
                    }
                }
            }
        }

        entry += 0x10u;
    }

    return anim;
}
