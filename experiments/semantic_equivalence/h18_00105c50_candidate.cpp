#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdCameraProjection {
    u8 pad_00[0x508];
};
static_assert(sizeof(AsdCameraProjection) == 0x508);

struct AsdCamera {
    u8 pad_00[0x80];
    AsdCameraProjection* projections[2];     // +0x80, +0x84
    AsdCameraProjection projection_data[2];  // +0x88, +0x590
};
static_assert(offsetof(AsdCamera, projections) == 0x80);
static_assert(offsetof(AsdCamera, projection_data) == 0x88);
static_assert(sizeof(AsdCamera) == 0xA98);

struct AsdCameraManager {
    void* proc;         // +0x00
    AsdCamera* camera;  // +0x04
};
static_assert(offsetof(AsdCameraManager, proc) == 0x00);
static_assert(offsetof(AsdCameraManager, camera) == 0x04);

struct AsdCameraDefaults {
    f32 eye[3];     // +0x00 (0x004D4924)
    f32 target[3];  // +0x0C (0x004D4930)
    f32 up[3];      // +0x18 (0x004D493C)
};
static_assert(sizeof(AsdCameraDefaults) == 0x24);

constexpr u32 kCameraManagerAddr = 0x0044EA58u;
constexpr u32 kCameraDefaultsAddr = 0x004D4924u;
constexpr u32 kCamProcInitAddr = 0x0010E508u;
constexpr u32 kCamProcCleanupAddr = 0x0010E9CCu;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void AsdCamera_InitProjection(AsdCameraProjection* proj, u32 flag) {
    reinterpret_cast<void (*)(AsdCameraProjection*, u32)>(0x002C2210u)(proj, flag);
}

inline void AsdCamera_LookAt(
    AsdCameraProjection* proj, const f32* eye, const f32* target, const f32* up) {
    reinterpret_cast<void (*)(AsdCameraProjection*, const f32*, const f32*, const f32*)>(
        0x002C20A8u)(proj, eye, target, up);
}

inline void AsdCamera_SetPerspective(
    AsdCameraProjection* proj, u32 flag, f32 fovy, f32 near_z, f32 far_z, f32 aspect) {
    reinterpret_cast<void (*)(AsdCameraProjection*, u32, f32, f32, f32, f32)>(
        0x002C1FFCu)(proj, flag, fovy, near_z, far_z, aspect);
}

inline void* AsdProcess_CreateSimple(
    const char* name,
    void* arg0,
    u32 a2,
    u32 a3,
    u32 init_fn,
    u32 cleanup_fn,
    AsdCamera* cam) {
    return reinterpret_cast<void* (*)(
        const char*, void*, u32, u32, u32, u32, AsdCamera*)>(0x002C5978u)(
        name, arg0, a2, a3, init_fn, cleanup_fn, cam);
}

} // namespace

extern "C" void* h18_00105c50_candidate(void* arg0) {
    auto* const mgr = reinterpret_cast<AsdCameraManager*>(
        static_cast<std::uintptr_t>(kCameraManagerAddr));
    const auto* const defaults = reinterpret_cast<const AsdCameraDefaults*>(
        static_cast<std::uintptr_t>(kCameraDefaultsAddr));

    auto* const cam = static_cast<AsdCamera*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(AsdCamera), 1u));
    AsdMem_Zero(cam, sizeof(AsdCamera));
    mgr->camera = cam;

    AsdCamera_InitProjection(&cam->projection_data[0], 1u);
    AsdCamera_LookAt(&cam->projection_data[0], defaults->eye, defaults->target, defaults->up);
    AsdCamera_SetPerspective(&cam->projection_data[0], 1u, 30.0f, 20.0f, 25600.0f, 5.0f / 3.0f);

    AsdCamera_InitProjection(&cam->projection_data[1], 1u);
    AsdCamera_LookAt(&cam->projection_data[1], defaults->eye, defaults->target, defaults->up);
    AsdCamera_SetPerspective(&cam->projection_data[1], 1u, 30.0f, 20.0f, 25600.0f, 4.0f / 3.0f);

    cam->projections[0] = &cam->projection_data[0];
    cam->projections[1] = &cam->projection_data[1];

    void* const proc = AsdProcess_CreateSimple(
        "CamManagerProc",
        arg0,
        0u,
        0u,
        kCamProcInitAddr,
        kCamProcCleanupAddr,
        mgr->camera);
    mgr->proc = proc;
    return proc;
}
