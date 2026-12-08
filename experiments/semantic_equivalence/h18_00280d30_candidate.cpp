#include "engine/asd_frame.h"

extern "C" {
smt4::engine::AsdTexture* AsdTexture_func_002bd940(u32 arg);
void* AsdMem_AllocAlign(u32 pool, u32 align, u32 a2, u32 size, u32 flag);
u32 AsdGpu_Address(const void* data);
}

namespace {

using smt4::engine::AsdTexture;
using smt4::engine::FrameTexScene;

constexpr u32 kFrameTexPtrAddr = 0x0043E278u;

inline FrameTexScene* ReadFrameTexScene() {
    return *reinterpret_cast<FrameTexScene* const*>(
        static_cast<std::uintptr_t>(kFrameTexPtrAddr));
}

void InitFrameTexture(AsdTexture* tex, u32 width, u32 height, u32 data_size, u32 pool) {
    tex->field_10 = 0u;
    tex->data_size = data_size;
    tex->width = width;
    tex->height = height;
    tex->format2 = 0x8D62u;
    tex->param = 0x1403u;
    tex->gpu_format = 3u;
    tex->data = AsdMem_AllocAlign(pool, 0x100u, 0u, data_size, 1u);
    tex->gpu_address = AsdGpu_Address(tex->data);
}

}  // namespace

extern "C" void h18_00280d30_candidate(u32 alternate) {
    FrameTexScene* scene = ReadFrameTexScene();
    AsdTexture* texture = AsdTexture_func_002bd940(0u);
    if (scene->field_fdc != nullptr) {
        return;
    }

    if (alternate != 0u) {
        scene->field_fe0 = 0u;
        InitFrameTexture(texture, 0x200u, 0x190u, 0x64000u, 0x30000u);
        scene->field_fdc = texture;
    } else {
        scene->field_fe0 = 1u;
        InitFrameTexture(texture, 0x200u, 0x190u, 0x64000u, 0x20000u);
        scene->field_fdc = texture;

        AsdTexture* second = AsdTexture_func_002bd940(0u);
        InitFrameTexture(second, 0x100u, 0x100u, 0x20000u, 0x20000u);
        scene->field_fe4 = second;

        AsdTexture* third = AsdTexture_func_002bd940(0u);
        InitFrameTexture(third, 0x80u, 0x80u, 0x8000u, 0x20000u);
        scene->field_fe8 = third;
    }

    scene->field_fd8 = 0u;
    scene->field_e96 = 0u;
    scene->field_e95 = 0u;
}
