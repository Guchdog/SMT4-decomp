#include "types.h"

namespace {

struct AsdLoadFileContext {
    void* request;    // +0x00
    void* owner;      // +0x04
    f32 scale;        // +0x08
    u32 flags;        // +0x0C
    u32 size;         // +0x10
    u32* out_status;  // +0x14
};

static_assert(offsetof(AsdLoadFileContext, owner) == 0x04);
static_assert(offsetof(AsdLoadFileContext, scale) == 0x08);
static_assert(offsetof(AsdLoadFileContext, flags) == 0x0C);
static_assert(offsetof(AsdLoadFileContext, size) == 0x10);
static_assert(offsetof(AsdLoadFileContext, out_status) == 0x14);
static_assert(sizeof(AsdLoadFileContext) == 0x18);

constexpr u32 kAsdLoadFileRawPathAddr = 0x00465040u;
constexpr u32 kAsdLoadFileCallback = 0x00155B30u;

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline u32 AsdFile_HasScheme(const char* name) {
    return reinterpret_cast<u32 (*)(const char*)>(0x002B0614u)(name);
}

inline void UiText_Format_2(char* dst, const char* fmt) {
    // 0x002BE7FC is a Thumb entry; bit 0 selects Thumb state via BLX.
    reinterpret_cast<void (*)(char*, const char*)>(0x002BE7FDu)(dst, fmt);
}

inline void UiText_Format_3(char* dst, const char* fmt, const char* arg) {
    // 0x002BE7FC is a Thumb entry; bit 0 selects Thumb state via BLX.
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FDu)(dst, fmt, arg);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, count);
}

inline void* AsdFile_CreateRequestWithCallback(
    const char* path, u32 mode, void* callback, void* callback_arg) {
    return reinterpret_cast<void* (*)(const char*, u32, void*, void*)>(0x00155BBCu)(
        path, mode, callback, callback_arg);
}

inline void AsdFile_SetReadMode(void* request, u32 read_mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x002B0418u)(request, read_mode);
}

inline u32 AsdFile_SetRequestSize(void* request, u32 size) {
    return reinterpret_cast<u32 (*)(void*, u32)>(0x0014E744u)(request, size);
}

}  // namespace

extern "C" __attribute__((pcs("aapcs"))) u32 h18_002ae6c8_candidate(
    const char* name, u32* out_status, u32 flags, void* owner, f32 scale, u32 size) {
    char path[0x100];
    AsdMem_Zero(path, 0x100u);

    const u8 raw_path = *reinterpret_cast<const u8*>(kAsdLoadFileRawPathAddr);
    if (raw_path != 0u || AsdFile_HasScheme(name) != 0u) {
        UiText_Format_2(path, name);
    } else {
        UiText_Format_3(path, "rom:/%s", name);
    }

    auto* context = static_cast<AsdLoadFileContext*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(AsdLoadFileContext), 0u));
    context->out_status = out_status;
    context->owner = owner;
    context->scale = scale;
    context->flags = flags;
    context->size = size;

    if (out_status != nullptr) {
        *out_status = 0u;
    }

    context->request = AsdFile_CreateRequestWithCallback(
        path, 0u, reinterpret_cast<void*>(kAsdLoadFileCallback), context);

    u32 read_mode = 0u;
    if ((flags & 1u) != 0u) {
        read_mode |= 1u;
    }
    if ((flags & 2u) != 0u) {
        read_mode |= 0x10u;
    }
    AsdFile_SetReadMode(context->request, read_mode);

    return AsdFile_SetRequestSize(context->request, size);
}
