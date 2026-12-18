#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kAsdModelManagerAddr = 0x00464AF0u;

struct AsdModelData {
    u32 ref_count;   // +0x00
    u32 pad_04[2];   // +0x04..+0x0C
    void* field_0c;  // +0x0C
};
static_assert(offsetof(AsdModelData, ref_count) == 0x00);
static_assert(offsetof(AsdModelData, field_0c) == 0x0C);

struct AsdResourceFlags {
    u8 pad_00[0x28];  // +0x00..+0x28
    u32 flags;        // +0x28
};
static_assert(offsetof(AsdResourceFlags, flags) == 0x28);

struct AsdResourceSub220 {
    u8 pad_00[0x08];        // +0x00..+0x08
    AsdResourceFlags* obj;  // +0x08
};
static_assert(offsetof(AsdResourceSub220, obj) == 0x08);

struct AsdModelResource {
    u8 pad_00[0x08];             // +0x00..+0x08
    void* field_08;              // +0x08
    u8 pad_0c[0x220 - 0x0C];     // +0x0C..+0x220
    AsdResourceSub220* sub_220;  // +0x220
};
static_assert(offsetof(AsdModelResource, field_08) == 0x08);
static_assert(offsetof(AsdModelResource, sub_220) == 0x220);

struct AsdModel {
    u32 flags;                   // +0x00
    AsdModelData* data;          // +0x04
    u8 pad_08[0x24 - 0x08];      // +0x08..+0x24
    AsdModelResource** res_list; // +0x24
    u32 res_count;               // +0x28
    AsdModelResource* resource;  // +0x2C
};
static_assert(offsetof(AsdModel, flags) == 0x00);
static_assert(offsetof(AsdModel, data) == 0x04);
static_assert(offsetof(AsdModel, res_list) == 0x24);
static_assert(offsetof(AsdModel, res_count) == 0x28);
static_assert(offsetof(AsdModel, resource) == 0x2C);

struct AsdModelManagerView {
    u8 pad_00[0x40];     // +0x00..+0x40
    u32 released_count;  // +0x40
};
static_assert(offsetof(AsdModelManagerView, released_count) == 0x40);

struct AsdGfxResDesc {
    u8 flag_00;                  // +0x00
    u8 flag_01;                  // +0x01
    u8 pad_02[2];                // +0x02..+0x04
    u32 field_04;                // +0x04
    u32 field_08;                // +0x08
    u32 field_0c;                // +0x0C
    u32 default_size;            // +0x10
    AsdModelResource* src_res_a; // +0x14
    AsdModelResource* src_res_b; // +0x18
    AsdResourceSub220* src_sub;  // +0x1C
};
static_assert(offsetof(AsdGfxResDesc, flag_00) == 0x00);
static_assert(offsetof(AsdGfxResDesc, flag_01) == 0x01);
static_assert(offsetof(AsdGfxResDesc, field_04) == 0x04);
static_assert(offsetof(AsdGfxResDesc, field_08) == 0x08);
static_assert(offsetof(AsdGfxResDesc, field_0c) == 0x0C);
static_assert(offsetof(AsdGfxResDesc, default_size) == 0x10);
static_assert(offsetof(AsdGfxResDesc, src_res_a) == 0x14);
static_assert(offsetof(AsdGfxResDesc, src_res_b) == 0x18);
static_assert(offsetof(AsdGfxResDesc, src_sub) == 0x1C);
static_assert(sizeof(AsdGfxResDesc) == 0x20);

inline void* AsdRes_GetDevice() {
    return reinterpret_cast<void* (*)()>(0x002C31D8u)();
}

inline AsdModelResource* AsdGfx_CreateResource(
    const AsdGfxResDesc* desc,
    u32 a1,
    void* a2,
    void* device) {
    return reinterpret_cast<AsdModelResource* (*)(const AsdGfxResDesc*, u32, void*, void*)>(
        0x002B3CB0u)(desc, a1, a2, device);
}

inline void AsdGfx_ReleaseResource(AsdModelResource* resource) {
    reinterpret_cast<void (*)(AsdModelResource*)>(0x002FB5C8u)(resource);
}

inline AsdModelResource** AsdMem_AllocAlign(
    u32 a0,
    u32 a1,
    u32 a2,
    u32 size,
    u32 flag) {
    return reinterpret_cast<AsdModelResource** (*)(u32, u32, u32, u32, u32)>(
        0x002C54F0u)(a0, a1, a2, size, flag);
}

inline void AsdModel_func_002a94e8(AsdModel* model) {
    reinterpret_cast<void (*)(AsdModel*)>(0x002A94E8u)(model);
}

inline void AsdModel_func_0014515c(AsdModel* model, void* field_0c) {
    reinterpret_cast<void (*)(AsdModel*, void*)>(0x0014515Cu)(model, field_0c);
}

}  // namespace

extern "C" void h18_00192594_candidate(AsdModel* model, AsdModel* source, s32 mode) {
    if (mode == 1) {
        source->resource->sub_220->obj->flags |= 1u;
        void* device = AsdRes_GetDevice();

        AsdGfxResDesc desc{};
        desc.flag_00 = 1u;
        desc.flag_01 = 1u;
        desc.field_04 = 4u;
        desc.field_08 = 8u;
        desc.field_0c = 1u;
        desc.default_size = 0u;
        desc.src_res_a = source->resource;
        desc.src_res_b = source->resource;
        desc.src_sub = source->resource->sub_220;

        model->resource = AsdGfx_CreateResource(&desc, 0u, source->resource->field_08, device);
    } else if (mode == 0) {
        void* device = AsdRes_GetDevice();

        AsdGfxResDesc desc{};
        desc.flag_00 = 1u;
        desc.flag_01 = 1u;
        desc.field_04 = 4u;
        desc.field_08 = 8u;
        desc.field_0c = 1u;
        desc.default_size = 0x834u;
        desc.src_res_a = nullptr;
        desc.src_res_b = nullptr;
        desc.src_sub = nullptr;

        model->resource = AsdGfx_CreateResource(&desc, 0u, source->resource->field_08, device);
    }

    if ((source->flags & 2u) != 0u) {
        AsdGfx_ReleaseResource(model->resource);
        model->flags |= 2u;
        auto* const mgr = reinterpret_cast<AsdModelManagerView*>(
            static_cast<std::uintptr_t>(kAsdModelManagerAddr));
        mgr->released_count += 1u;
    }

    AsdModelData* data = source->data;
    model->data = data;
    data->ref_count += 1u;

    model->res_count = 1u;
    AsdModelResource** res_list = AsdMem_AllocAlign(
        0x100u, 0x100u, 0u, model->res_count * 4u, 1u);
    model->res_list = res_list;
    res_list[0] = model->resource;

    if (mode == 0) {
        AsdModel_func_002a94e8(model);
    }

    AsdModel_func_0014515c(model, model->data->field_0c);
}
