#include "types.h"
#include <cstdint>

namespace {

struct AsdFontManagerView {
    void* entries; // +0x00
    s32 count;     // +0x04
};

static_assert(offsetof(AsdFontManagerView, entries) == 0x00);
static_assert(offsetof(AsdFontManagerView, count) == 0x04);
static_assert(sizeof(AsdFontManagerView) == 0x08);

constexpr u32 kAsdFontManagerAddr = 0x00464A70u;
constexpr u32 kAsdFontEntryStride = 0x2Cu;

} // namespace

extern "C" {
void Crt_SetEncoding(s32 mode, const char* encoding);
void* AsdMem_AllocAlign(u32 align, u32 pool, u32 flags, u32 size, u32 tag);
}

extern "C" void h18_0010a588_candidate(s32 count) {
    Crt_SetEncoding(2, "SJIS");
    auto* mgr = reinterpret_cast<AsdFontManagerView*>(kAsdFontManagerAddr);
    mgr->count = count;
    mgr->entries = AsdMem_AllocAlign(
        0x100u,
        0x100u,
        0u,
        static_cast<u32>(count) * kAsdFontEntryStride,
        1u
    );
}
