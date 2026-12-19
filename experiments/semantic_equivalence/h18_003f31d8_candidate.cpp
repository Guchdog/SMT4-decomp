#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSingletonAddr = 0x004E8568u;
constexpr u32 kDsoHandleAddr = 0x00100000u;
constexpr u32 kDestructorAddr = 0x00360124u;

constexpr u32 kElementCount = 24u; // 0x18
constexpr u32 kElementBaseOffset = 0x001Cu;
constexpr u32 kElementStride = 0x6Cu;
constexpr u32 kSubObjectBaseOffset = 0x0A3Cu;
constexpr u32 kSubObjectStride = 0x7Cu;
constexpr u32 kElementTableOffset = 0x15DCu;
constexpr u32 kElementSubPtrOffset = 0x68u;

struct SingletonHeader {
    u8 pad_00[0x10]; // +0x00..+0x0F
    u32 field_10;    // +0x10
    u32 field_14;    // +0x14
    s32 field_18;    // +0x18
};
static_assert(offsetof(SingletonHeader, field_10) == 0x10u, "field_10 offset");
static_assert(offsetof(SingletonHeader, field_14) == 0x14u, "field_14 offset");
static_assert(offsetof(SingletonHeader, field_18) == 0x18u, "field_18 offset");

using FnInitElement = u8* (*)(u8* self, u32 index);
using FnInitSubObject = void* (*)(u8* self, u32 index);
using FnAeabiAtexit = void (*)(void* obj, void* dtor, void* dso_handle);

constexpr u32 kAddrInitElement = 0x00360354u;
constexpr u32 kAddrInitSubObject = 0x003603F4u;
constexpr u32 kAddrAeabiAtexit = 0x00225E4Cu;

} // namespace

extern "C" u8* h18_003f31d8_candidate() {
    auto* const base = reinterpret_cast<u8*>(kSingletonAddr);
    auto* const hdr = reinterpret_cast<SingletonHeader*>(base);

    hdr->field_10 = 0u;
    hdr->field_14 = 0u;
    hdr->field_18 = -1;

    u8* elem_cursor = base + kElementBaseOffset;
    u8* sub_cursor = base + kSubObjectBaseOffset;
    auto** const table = reinterpret_cast<u8**>(base + kElementTableOffset);

    for (u32 i = 0u; i < kElementCount; ++i) {
        u8* elem = nullptr;
        if (elem_cursor != nullptr) {
            elem = reinterpret_cast<FnInitElement>(kAddrInitElement)(elem_cursor, i);
        }
        table[i] = elem;

        void* sub = nullptr;
        if (sub_cursor != nullptr) {
            sub = reinterpret_cast<FnInitSubObject>(kAddrInitSubObject)(sub_cursor, i);
        }
        *reinterpret_cast<void**>(table[i] + kElementSubPtrOffset) = sub;

        elem_cursor += kElementStride;
        sub_cursor += kSubObjectStride;
    }

    reinterpret_cast<FnAeabiAtexit>(kAddrAeabiAtexit)(
        base,
        reinterpret_cast<void*>(kDestructorAddr),
        reinterpret_cast<void*>(kDsoHandleAddr));
    return base;
}
