#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

constexpr u32 kCampMgrAddr = 0x0043DA28u;
constexpr u32 kWidgetCount = 2u;

constexpr u32 kAddrWidgetCmd = 0x00296154u;
using FnWidgetCmd = void (*)(void* widget, u32 cmd, u32 arg);

struct CampWidget {
    u8 pad_00[0x0C]; // +0x00..+0x0B
    u32 field_0c;    // +0x0C (work + 0x388)
    u32 field_10;    // +0x10 (work + 0x38C)
    u32 field_14;    // +0x14 (work + 0x390)
    u8 pad_18[0x22]; // +0x18..+0x39
    u16 mode_3a;     // +0x3A
    u8 hidden_3c;    // +0x3C
    u8 pad_3d[0x4F]; // +0x3D..+0x8B
};
static_assert(sizeof(CampWidget) == 0x8Cu, "CampWidget size");
static_assert(offsetof(CampWidget, field_0c) == 0x0Cu, "field_0c offset");
static_assert(offsetof(CampWidget, field_10) == 0x10u, "field_10 offset");
static_assert(offsetof(CampWidget, field_14) == 0x14u, "field_14 offset");
static_assert(offsetof(CampWidget, mode_3a) == 0x3Au, "mode_3a offset");
static_assert(offsetof(CampWidget, hidden_3c) == 0x3Cu, "hidden_3c offset");

struct CampWork {
    u8 pad_000[0x37C];                 // +0x000..+0x37B
    CampWidget widgets[kWidgetCount];  // +0x37C..+0x493
    u8 pad_494[0x034];                 // +0x494..+0x4C7
    u8 flag_4c8;                       // +0x4C8
};
static_assert(offsetof(CampWork, widgets) == 0x37Cu, "widgets offset");
static_assert(offsetof(CampWork, flag_4c8) == 0x4C8u, "flag_4c8 offset");

struct CampMgr {
    u32 pad_00;     // +0x00
    CampWork* work; // +0x04
};
static_assert(offsetof(CampMgr, work) == 0x04u, "work offset");

} // namespace

extern "C" void h18_002d65fc_candidate(u32 enable) {
    auto* const mgr = reinterpret_cast<const CampMgr*>(kCampMgrAddr);
    CampWork* const work = mgr->work;
    work->flag_4c8 = static_cast<u8>(enable);

    if (enable != 0u) {
        for (u32 i = 0u; i < kWidgetCount; ++i) {
            work->widgets[i].hidden_3c = 0u;
        }
        return;
    }

    for (u32 i = 0u; i < kWidgetCount; ++i) {
        CampWidget* const w = &work->widgets[i];
        w->mode_3a = 2u;
        reinterpret_cast<FnWidgetCmd>(kAddrWidgetCmd)(w, 0x12u, 0u);
        w->hidden_3c = 1u;
        w->field_0c = 0u;
        w->field_10 = 0u;
        w->field_14 = 0u;
    }
}
