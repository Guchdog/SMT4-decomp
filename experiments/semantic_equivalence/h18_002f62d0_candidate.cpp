#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdCameraProjection {
    u8 pad_00[0x508];
};
static_assert(sizeof(AsdCameraProjection) == 0x508);

struct EventOpeningWork {
    void* calc_task;                 // +0x000
    AsdCameraProjection projection;  // +0x004
    f32 eye[3];                      // +0x50C
    f32 target[3];                   // +0x518
    f32 up[3];                       // +0x524
    f32 perspective[4];              // +0x530
    u8 pad_540[0x10];                // +0x540
    f32 field_550;                   // +0x550
    void* model;                     // +0x554
    u32 field_558;                   // +0x558
    void* cam_loop;                  // +0x55C
    void* cam_start;                 // +0x560
    u32 field_564;                   // +0x564
    u32 field_568;                   // +0x568
    u32 pad_56c;                     // +0x56C
    u32 field_570;                   // +0x570
};
static_assert(offsetof(EventOpeningWork, calc_task) == 0x000);
static_assert(offsetof(EventOpeningWork, projection) == 0x004);
static_assert(offsetof(EventOpeningWork, eye) == 0x50C);
static_assert(offsetof(EventOpeningWork, target) == 0x518);
static_assert(offsetof(EventOpeningWork, up) == 0x524);
static_assert(offsetof(EventOpeningWork, perspective) == 0x530);
static_assert(offsetof(EventOpeningWork, field_550) == 0x550);
static_assert(offsetof(EventOpeningWork, model) == 0x554);
static_assert(offsetof(EventOpeningWork, field_558) == 0x558);
static_assert(offsetof(EventOpeningWork, cam_loop) == 0x55C);
static_assert(offsetof(EventOpeningWork, cam_start) == 0x560);
static_assert(offsetof(EventOpeningWork, field_564) == 0x564);
static_assert(offsetof(EventOpeningWork, field_568) == 0x568);
static_assert(offsetof(EventOpeningWork, field_570) == 0x570);
static_assert(sizeof(EventOpeningWork) == 0x574);

constexpr u32 kEventOpeningWorkAddr = 0x0043DF98u;
constexpr u32 kCalcCallbackAddr = 0x00205020u;
constexpr u32 kCalcUserWord = 0x002EFF30u;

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

inline void AsdCamera_SetClipRange(AsdCameraProjection* proj, f32 near_val, f32 far_val) {
    typedef void (*Fn)(AsdCameraProjection*, f32, f32) __attribute__((pcs("aapcs-vfp")));
    reinterpret_cast<Fn>(0x002C1774u)(proj, near_val, far_val);
}

inline void AsdCamera_LookAt(
    AsdCameraProjection* proj, const f32* eye, const f32* target, const f32* up) {
    reinterpret_cast<void (*)(AsdCameraProjection*, const f32*, const f32*, const f32*)>(
        0x002C20A8u)(proj, eye, target, up);
}

inline void AsdCamera_SetPerspective(
    AsdCameraProjection* proj, u32 flag, f32 fovy, f32 near_z, f32 far_z, f32 aspect) {
    typedef void (*Fn)(AsdCameraProjection*, u32, f32, f32, f32, f32)
        __attribute__((pcs("aapcs-vfp")));
    reinterpret_cast<Fn>(0x002C1FFCu)(proj, flag, fovy, near_z, far_z, aspect);
}

inline void AsdCamera_BindProjection(AsdCameraProjection* proj) {
    reinterpret_cast<void (*)(AsdCameraProjection*)>(0x00298FECu)(proj);
}

inline void* AsdProcess_CreateSimple(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 callback_fn,
    u32 user_word,
    EventOpeningWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, EventOpeningWork*)>(0x002C5978u)(
        name, prio, a2, a3, callback_fn, user_word, work);
}

inline u32 AsdScene_LoadMode() {
    return reinterpret_cast<u32 (*)()>(0x002C1F28u)();
}

inline void engine_func_002a0c54(const char* path, u32 flag) {
    reinterpret_cast<void (*)(const char*, u32)>(0x002A0C54u)(path, flag);
}

inline void* camp_func_00263e48(const char* path) {
    return reinterpret_cast<void* (*)(const char*)>(0x00263E48u)(path);
}

inline void* engine_func_0029a2d0(const char* path, u32 size_arg) {
    return reinterpret_cast<void* (*)(const char*, u32)>(0x0029A2D0u)(path, size_arg);
}

}  // namespace

extern "C" void* h18_002f62d0_candidate() {
    auto** const work_slot = reinterpret_cast<EventOpeningWork**>(
        static_cast<std::uintptr_t>(kEventOpeningWorkAddr));
    if (*work_slot == nullptr) {
        auto* const work = static_cast<EventOpeningWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventOpeningWork), 1u));
        *work_slot = work;
        AsdMem_Zero(work, sizeof(EventOpeningWork));

        AsdCamera_InitProjection(&work->projection, 1u);

        work->eye[0] = 0.0f;
        work->eye[1] = 0.0f;
        work->eye[2] = 0.0f;
        work->target[0] = 0.0f;
        work->target[1] = 0.0f;
        work->target[2] = 5.0f;
        work->up[0] = 0.0f;
        work->up[1] = 1.0f;
        work->up[2] = 0.0f;
        work->perspective[0] = 30.0f;
        work->perspective[1] = 1.0f;
        work->perspective[2] = 10000.0f;
        work->perspective[3] = 5.0f / 3.0f;
        work->field_550 = 5.0f;

        AsdCamera_SetClipRange(&work->projection, 5.0f, 1.0f);
        AsdCamera_LookAt(&work->projection, work->eye, work->target, work->up);
        AsdCamera_SetPerspective(
            &work->projection,
            1u,
            work->perspective[0],
            work->perspective[1],
            work->perspective[2],
            work->perspective[3]);
        AsdCamera_BindProjection(&work->projection);

        work->calc_task = AsdProcess_CreateSimple(
            "3dEventOpening Calc",
            2u,
            0u,
            0u,
            kCalcCallbackAddr,
            kCalcUserWord,
            work);

        (void)AsdScene_LoadMode();
        work->field_564 = 1u;
        work->field_568 = 0u;

        engine_func_002a0c54("event/oc/oc_loop.bcenv", 0u);
        work->field_558 = 0u;
        work->cam_loop = camp_func_00263e48("event/oc/oc_loop.bccam");
        work->cam_start = camp_func_00263e48("event/oc/oc_start.bccam");
        work->model = engine_func_0029a2d0("event/oc/oc_loop.bam", 0x38u);
        work->field_570 = 1u;
    }

    return (*work_slot)->calc_task;
}
