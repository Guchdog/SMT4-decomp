#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MapDepartRequest {
    u32 mode;      // +0x00
    u32 field_04;  // +0x04
    u32 field_08;  // +0x08
    u8 pad_0c[0x04];
    u32 field_10;  // +0x10
    u32 field_14;  // +0x14
    u32 field_18;  // +0x18
    u32 field_1c;  // +0x1C
};
static_assert(offsetof(MapDepartRequest, mode) == 0x00);
static_assert(offsetof(MapDepartRequest, field_04) == 0x04);
static_assert(offsetof(MapDepartRequest, field_08) == 0x08);
static_assert(offsetof(MapDepartRequest, field_10) == 0x10);
static_assert(offsetof(MapDepartRequest, field_1c) == 0x1C);
static_assert(sizeof(MapDepartRequest) == 0x20);

struct MapDepartWork {
    void* calc_task;  // +0x000
    u8 pad_004[0x04];
    u8 field_008;     // +0x008
    u8 pad_009[0x03];
    u32 field_00c;    // +0x00C
    u32 field_010;    // +0x010
    u32 field_014;    // +0x014
    u8 pad_018[0x30];
    u32 field_048;    // +0x048
    u32 field_04c;    // +0x04C
    u32 field_050;    // +0x050
    u32 field_054;    // +0x054
    u8 pad_058[0x28];
};
static_assert(offsetof(MapDepartWork, calc_task) == 0x000);
static_assert(offsetof(MapDepartWork, field_008) == 0x008);
static_assert(offsetof(MapDepartWork, field_00c) == 0x00C);
static_assert(offsetof(MapDepartWork, field_010) == 0x010);
static_assert(offsetof(MapDepartWork, field_014) == 0x014);
static_assert(offsetof(MapDepartWork, field_048) == 0x048);
static_assert(offsetof(MapDepartWork, field_054) == 0x054);
static_assert(sizeof(MapDepartWork) == 0x80);

constexpr u32 kMapDepartWorkPtrAddr = 0x004475B8u;
constexpr u32 kMapRuntimeStateAddr = 0x0049F91Cu;

constexpr u32 kDepartCalcCb = 0x001E5448u;
constexpr u32 kDepartCalcArg5 = 0x002CA030u;
constexpr u32 kSearch3dCb = 0x002CA650u;
constexpr u32 kSearch3dArg5 = 0x002F4AE8u;
constexpr u32 kSearch2dCb = 0x002CA048u;
constexpr u32 kSearch2dArg5 = 0x002F4AE4u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline u8* UiEngine_GetContext() {
    return reinterpret_cast<u8* (*)()>(0x002C2B1Cu)();
}

inline void engine_func_0025c374(void* work, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x0025C374u)(work, mode);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 prio, u32 a2, u32 a3, u32 a4, u32 cb, u32 a6) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32)>(
        0x002C5978u)(name, prio, a2, a3, a4, cb, a6);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 prio, u32 a2, u32 a3, u32 a4, u32 cb, u32 a6, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32, void*)>(
        0x002C4C00u)(name, prio, a2, a3, a4, cb, a6, parent);
}

} // namespace

extern "C" void h18_0027ee6c_candidate(const MapDepartRequest* request) {
    auto* const work = static_cast<MapDepartWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapDepartWork), 1u));
    *reinterpret_cast<MapDepartWork**>(
        static_cast<std::uintptr_t>(kMapDepartWorkPtrAddr)) = work;

    u8* const engine = UiEngine_GetContext();

    if (request == nullptr) {
        engine_func_0025c374(work, 1u);
    } else {
        switch (request->mode) {
            case 0u:
                engine_func_0025c374(work, 1u);
                work->field_00c = 0u;
                work->field_010 = request->field_04;
                *reinterpret_cast<u32*>(engine + 0x24) = request->field_04;
                break;
            case 1u:
                engine_func_0025c374(work, 0u);
                work->field_00c = 1u;
                work->field_014 = request->field_08;
                break;
            case 2u:
                engine_func_0025c374(work, 0u);
                work->field_00c = 2u;
                work->field_014 = request->field_08;
                break;
            default:
                break;
        }

        if (request->mode <= 2u &&
            *reinterpret_cast<const s32*>(
                static_cast<std::uintptr_t>(kMapRuntimeStateAddr)) >= 0x64) {
            work->field_048 = request->field_10;
            work->field_04c = request->field_14;
            work->field_050 = request->field_18;
            work->field_054 = request->field_1c;
        }
    }

    work->field_008 = 0u;
    work->calc_task = AsdTask_CreateCalc(
        "DEPART C", 2u, 0u, 0u, kDepartCalcCb, kDepartCalcArg5, 0u);

    AsdTask_CreateDraw(
        "SEARCH3D", 0x6Fu, 0u, 0u, kSearch3dCb, kSearch3dArg5, 0u, work->calc_task);
    AsdTask_CreateDraw(
        "SEARCH2D", 0x73u, 0u, 0u, kSearch2dCb, kSearch2dArg5, 0u, work->calc_task);
}
