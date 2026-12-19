#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using f32 = float;

constexpr u32 kGlobalCamObjPtrAddr = 0x0044E178u;

constexpr u32 kAddrSetLookAt = 0x002C20A8u;
constexpr u32 kAddrSetParams = 0x001DB28Cu;

using FnSetLookAt = void (*)(u8* obj, const f32* eye, const f32* target, const f32* up);
using FnSetParams = void (*)(u8* obj, u32 mode, f32 x, f32 y, f32 z);

struct CampCameraObj {
    u8 pad_0000[0x0508]; // +0x0000..+0x0507
    f32 eye[3];          // +0x0508..+0x0513
    f32 dir[3];          // +0x0514..+0x051F
    u8 pad_0520[0x000C]; // +0x0520..+0x052B
    f32 dist;            // +0x052C..+0x052F
    f32 extra[3];        // +0x0530..+0x053B
};
static_assert(offsetof(CampCameraObj, eye) == 0x0508u, "eye offset");
static_assert(offsetof(CampCameraObj, dir) == 0x0514u, "dir offset");
static_assert(offsetof(CampCameraObj, dist) == 0x052Cu, "dist offset");
static_assert(offsetof(CampCameraObj, extra) == 0x0530u, "extra offset");

} // namespace

extern "C" void h18_002a0de8_candidate() {
    auto* const obj = *reinterpret_cast<CampCameraObj* const*>(kGlobalCamObjPtrAddr);
    if (obj == nullptr) {
        return;
    }

    f32 target[3];
    target[0] = obj->eye[0] + obj->dir[0] * obj->dist;
    target[1] = obj->eye[1] + obj->dir[1] * obj->dist;
    target[2] = obj->eye[2] + obj->dir[2] * obj->dist;

    f32 up[3];
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;

    reinterpret_cast<FnSetLookAt>(kAddrSetLookAt)(
        reinterpret_cast<u8*>(obj), obj->eye, target, up);
    reinterpret_cast<FnSetParams>(kAddrSetParams)(
        reinterpret_cast<u8*>(obj), 0u, obj->extra[0], obj->extra[1], obj->extra[2]);
}
