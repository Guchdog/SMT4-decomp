#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdGxLayerDesc {
    u32 format;      // +0x00
    u32 width;       // +0x04
    u32 height;      // +0x08
    u32 memory_kind; // +0x0C
    u32 field_10;    // +0x10 (unread)
    u32 field_14;    // +0x14
};
static_assert(offsetof(AsdGxLayerDesc, format) == 0x00);
static_assert(offsetof(AsdGxLayerDesc, width) == 0x04);
static_assert(offsetof(AsdGxLayerDesc, height) == 0x08);
static_assert(offsetof(AsdGxLayerDesc, memory_kind) == 0x0C);
static_assert(offsetof(AsdGxLayerDesc, field_14) == 0x14);
static_assert(sizeof(AsdGxLayerDesc) == 0x18);

struct AsdGxBufferDesc {
    u32 format;      // +0x00
    u32 code;        // +0x04
    void* data;      // +0x08
    u32 gpu_address; // +0x0C
    u32 stride;      // +0x10
    u32 aux;         // +0x14
};
static_assert(offsetof(AsdGxBufferDesc, format) == 0x00);
static_assert(offsetof(AsdGxBufferDesc, code) == 0x04);
static_assert(offsetof(AsdGxBufferDesc, data) == 0x08);
static_assert(offsetof(AsdGxBufferDesc, gpu_address) == 0x0C);
static_assert(offsetof(AsdGxBufferDesc, stride) == 0x10);
static_assert(offsetof(AsdGxBufferDesc, aux) == 0x14);
static_assert(sizeof(AsdGxBufferDesc) == 0x18);

struct AsdGxLayerSet {
    AsdGxBufferDesc layers[2]; // +0x00..+0x30
    u32 field_30;              // +0x30 (last layer width)
    u32 field_34;              // +0x34 (last layer height)
    u32 field_38;              // +0x38 (last layer field_14)
};
static_assert(offsetof(AsdGxLayerSet, layers) == 0x00);
static_assert(offsetof(AsdGxLayerSet, field_30) == 0x30);
static_assert(offsetof(AsdGxLayerSet, field_34) == 0x34);
static_assert(offsetof(AsdGxLayerSet, field_38) == 0x38);
static_assert(sizeof(AsdGxLayerSet) == 0x3C);

struct AsdGxFormatInfo {
    u32 code;
    u32 aux;
    u32 stride;
};

constexpr u32 kFmtRgba4 = 0x8056u;
constexpr u32 kFmtRgb5A1 = 0x8057u;
constexpr u32 kFmtRgba8 = 0x8058u;
constexpr u32 kFmtDepth16 = 0x81A5u;
constexpr u32 kFmtDepth24Stencil8 = 0x88F0u;
constexpr u32 kFmtRgb565 = 0x8D62u;

constexpr u32 kMemKindVram = 0x10000u;
constexpr u32 kMemKindFcram = 0x20000u;
constexpr u32 kMemKindOther = 0x30000u;

inline void* AsdGx_AllocVram(
    u32 kind, u32 align, u32 a2, u32 size, u32 param4, u32 param5) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002BF798u)(
        kind, align, a2, size, param4, param5);
}

inline void* AsdGx_AllocHeap(u32 kind, u32 align, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        kind, align, a2, size, flag);
}

inline u32 AsdGpu_Address(void* ptr) {
    return reinterpret_cast<u32 (*)(void*)>(0x002BC300u)(ptr);
}

inline AsdGxFormatInfo ClassifyFormat(u32 format, u32 width, u32 height) {
    const u32 pixels = width * height;
    switch (format) {
        case kFmtDepth16:
            return {0u, 0u, pixels << 1};
        case kFmtRgba4:
            return {4u, 0u, pixels << 1};
        case kFmtRgb5A1:
            return {2u, 0u, pixels << 1};
        case kFmtRgba8:
            return {0u, 2u, pixels << 2};
        case kFmtDepth24Stencil8:
            return {3u, 0u, pixels << 2};
        case kFmtRgb565:
            return {3u, 0u, pixels << 1};
        default:
            return {0u, 0u, 0u};
    }
}

} // namespace

extern "C" void h18_002bc570_candidate(
    AsdGxLayerSet* target, const AsdGxLayerDesc* layers, u32 allocate) {
    for (u32 i = 0; i < 2u; ++i) {
        const AsdGxLayerDesc* const source = &layers[i];
        AsdGxBufferDesc* const dest = &target->layers[i];

        const AsdGxFormatInfo info =
            ClassifyFormat(source->format, source->width, source->height);
        dest->stride = info.stride;
        dest->code = info.code;
        dest->format = source->format;
        dest->aux = info.aux;

        if (allocate != 0u) {
            void* data = nullptr;
            if (source->memory_kind == kMemKindVram) {
                data = AsdGx_AllocVram(kMemKindVram, 0x100u, 0u, info.stride, 0x40u, 1u);
            } else if (source->memory_kind == kMemKindFcram) {
                data = AsdGx_AllocHeap(kMemKindFcram, 0x100u, 0u, info.stride, 1u);
            } else if (source->memory_kind == kMemKindOther) {
                data = AsdGx_AllocHeap(kMemKindOther, 0x100u, 0u, info.stride, 1u);
            }
            dest->data = data;
            dest->gpu_address = AsdGpu_Address(data);
        }

        target->field_30 = source->width;
        target->field_34 = source->height;
        target->field_38 = source->field_14;
    }
}
