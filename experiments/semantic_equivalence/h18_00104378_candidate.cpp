#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct FrameTexSceneView {
    void* main_widget;         // +0x000
    void* textures[2];         // +0x004..+0x00B
    u8 field_0c;               // +0x00C
    u8 pad_0d[3];              // +0x00D..+0x00F
    u32 field_10;              // +0x010
    u32 field_14;              // +0x014
    u32 field_18;              // +0x018
    u8 field_1c;               // +0x01C
    u8 pad_1d[0x0B];           // +0x01D..+0x027
    f32 field_28;              // +0x028
    f32 field_2c;              // +0x02C
    f32 field_30;              // +0x030
    u8 header[0x20];           // +0x034..+0x053
    u8 pad_54[0xE38];          // +0x054..+0xE8B
    u8 field_e8c;              // +0xE8C
    u8 pad_e8d[0x4F];          // +0xE8D..+0xEDB
    u8 field_edc;              // +0xEDC
    u8 pad_edd[0x43];          // +0xEDD..+0xF1F
    void* overlay_textures[2]; // +0xF20..+0xF27
    u8 field_f28;              // +0xF28
    u8 pad_f29[2];             // +0xF29..+0xF2A
    u8 field_f2b;              // +0xF2B
    u8 field_f2c;              // +0xF2C
    u8 pad_f2d[0x6B];          // +0xF2D..+0xF97
    u8 field_f98;              // +0xF98
    u8 field_f99;              // +0xF99
    u8 pad_f9a[0x42];          // +0xF9A..+0xFDB
    void* field_fdc;           // +0xFDC
    u8 field_fe0;              // +0xFE0
    u8 pad_fe1[0x0B];          // +0xFE1..+0xFEB
};

static_assert(offsetof(FrameTexSceneView, main_widget) == 0x000);
static_assert(offsetof(FrameTexSceneView, textures) == 0x004);
static_assert(offsetof(FrameTexSceneView, field_0c) == 0x00C);
static_assert(offsetof(FrameTexSceneView, field_10) == 0x010);
static_assert(offsetof(FrameTexSceneView, field_14) == 0x014);
static_assert(offsetof(FrameTexSceneView, field_18) == 0x018);
static_assert(offsetof(FrameTexSceneView, field_1c) == 0x01C);
static_assert(offsetof(FrameTexSceneView, field_28) == 0x028);
static_assert(offsetof(FrameTexSceneView, field_2c) == 0x02C);
static_assert(offsetof(FrameTexSceneView, field_30) == 0x030);
static_assert(offsetof(FrameTexSceneView, header) == 0x034);
static_assert(offsetof(FrameTexSceneView, field_e8c) == 0xE8C);
static_assert(offsetof(FrameTexSceneView, field_edc) == 0xEDC);
static_assert(offsetof(FrameTexSceneView, overlay_textures) == 0xF20);
static_assert(offsetof(FrameTexSceneView, field_f28) == 0xF28);
static_assert(offsetof(FrameTexSceneView, field_f2b) == 0xF2B);
static_assert(offsetof(FrameTexSceneView, field_f2c) == 0xF2C);
static_assert(offsetof(FrameTexSceneView, field_f98) == 0xF98);
static_assert(offsetof(FrameTexSceneView, field_f99) == 0xF99);
static_assert(offsetof(FrameTexSceneView, field_fdc) == 0xFDC);
static_assert(offsetof(FrameTexSceneView, field_fe0) == 0xFE0);
static_assert(sizeof(FrameTexSceneView) == 0xFEC);

constexpr u32 kFrameTexGlobalAddr = 0x0043E278u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline void* AsdGxRenderSystem_CreateTexture(u32 arg) {
    return reinterpret_cast<void* (*)(u32)>(0x002C336Cu)(arg);
}

inline void UiSpriteGroup_Init(void* header) {
    reinterpret_cast<void (*)(void*)>(0x002C3344u)(header);
}

inline void UiSpriteGroup_BindTable(
    void* header, u32 t0, u32 s0, u32 t1, u32 s1, u32 t2, u32 s2,
    u32 a7, u32 a8, u32 t3, u32 s3) {
    reinterpret_cast<void (*)(void*, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32)>(
        0x002C32F8u)(header, t0, s0, t1, s1, t2, s2, a7, a8, t3, s3);
}

inline void* AsdUi_Create(
    const char* name, u32 id, u32 a2, u32 a3, u32 cb0, u32 cb1, void* obj) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(
        0x002C5978u)(name, id, a2, a3, cb0, cb1, obj);
}

inline void AsdUi_CreateLabel(
    const char* name, u32 id, u32 a2, u32 a3, u32 cb, u32 a5, void* obj, void* parent) {
    reinterpret_cast<void (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, id, a2, a3, cb, a5, obj, parent);
}

struct ChildWidgetDesc {
    const char* name;
    u32 id;
    u32 cb;
};

constexpr ChildWidgetDesc kChildWidgets[] = {
    {"HDRCR", 0xCEu, 0x001084F0u},
    {"HDRDL", 0x6Bu, 0x00108064u},
    {"HDRDR", 0xCFu, 0x001080D0u},
    {"ZanCL", 0x6Du, 0x001086F8u},
    {"ZanCR", 0xD1u, 0x00108798u},
    {"ZanDL", 0x6Cu, 0x00108154u},
    {"ZanDR", 0xD0u, 0x001081C0u},
    {"CAMPCL", 0x78u, 0x001092ECu},
    {"CAMPCR", 0xD6u, 0x0010938Cu},
    {"CAMPDL", 0x65u, 0x00108840u},
    {"CAMPDR", 0xCCu, 0x00108AB0u},
    {"ENCEFFCL", 0x77u, 0x0010A33Cu},
    {"ENCEFFCR", 0xD5u, 0x0010A3E8u},
    {"ENCEFFDL", 0x82u, 0x00109FD4u},
    {"ENCEFFDR", 0xE0u, 0x0010A0A8u},
    {"ENCEFFCL", 0x7Eu, 0x0010B1B4u},
    {"ENCEFFCR", 0xDCu, 0x0010B260u},
    {"XFADECL", 0x77u, 0x00109ED8u},
    {"XFADECR", 0xD5u, 0x00109F4Cu},
    {"XFADEDL", 0x79u, 0x00109440u},
    {"XFADEDR", 0xD7u, 0x001094C4u},
};

} // namespace

extern "C" void h18_00104378_candidate(void) {
    auto** const g_frame_tex =
        reinterpret_cast<FrameTexSceneView**>(static_cast<std::uintptr_t>(kFrameTexGlobalAddr));

    FrameTexSceneView* const scene =
        static_cast<FrameTexSceneView*>(AsdMem_Alloc(0x100u, 0x100u, 0u, 0xFECu, 1u));
    *g_frame_tex = scene;
    AsdMem_Zero(scene, 0xFECu);

    scene->textures[0] = AsdGxRenderSystem_CreateTexture(0u);
    scene->textures[1] = AsdGxRenderSystem_CreateTexture(0u);
    scene->overlay_textures[0] = AsdGxRenderSystem_CreateTexture(0u);
    scene->overlay_textures[1] = AsdGxRenderSystem_CreateTexture(0u);

    scene->field_fdc = nullptr;
    scene->field_0c = 0u;
    scene->field_10 = 0u;
    scene->field_14 = 0u;
    scene->field_18 = 0u;
    scene->field_1c = 0u;
    UiSpriteGroup_Init(scene->header);
    UiSpriteGroup_BindTable(
        scene->header, 0x0040420Cu, 0x18u, 0x00404224u, 0x0Cu, 0x00404230u, 0x0Cu,
        0u, 0u, 0x0040423Cu, 0x70u);

    scene->field_28 = 0.25f;
    scene->field_2c = 0.25f;
    scene->field_30 = 20.0f;

    scene->field_e8c = 0u;
    scene->field_edc = 0u;
    scene->field_f28 = 0u;
    scene->field_f2b = 0u;
    scene->field_f2c = 0u;
    scene->field_f98 = 0u;
    scene->field_f99 = 0u;
    scene->field_fe0 = 0u;

    void* const main_widget =
        AsdUi_Create("HDRCL", 0x6Au, 0u, 0u, 0x00108300u, 0x00107890u, scene);
    scene->main_widget = main_widget;

    for (const ChildWidgetDesc& desc : kChildWidgets) {
        AsdUi_CreateLabel(desc.name, desc.id, 0u, 0u, desc.cb, 0u, scene, main_widget);
    }
}
