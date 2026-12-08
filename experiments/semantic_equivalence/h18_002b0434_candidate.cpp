#include "types.h"

namespace {

struct AsdFileRequestView {
    s32 state;                   // +0x000
    s32 pending;                 // +0x004
    s32 completed;               // +0x008
    void* buffer;                // +0x00C
    u32 field_10;                // +0x010
    u32 field_14;                // +0x014
    s32 file_size;               // +0x018
    u32 field_1c;                // +0x01C
    u8 mode;                     // +0x020
    u8 pad_21[3];                // +0x021..+0x024
    u32 read_mode;               // +0x024
    u32 request_size;            // +0x028
    char path[0x100];            // +0x02C
    void* file;                  // +0x12C
    void* callback;              // +0x130
    void* callback_arg;          // +0x134
    void* cancel_callback;       // +0x138
    AsdFileRequestView* next;    // +0x13C
    AsdFileRequestView* prev;    // +0x140
};

static_assert(offsetof(AsdFileRequestView, pending) == 0x004);
static_assert(offsetof(AsdFileRequestView, completed) == 0x008);
static_assert(offsetof(AsdFileRequestView, buffer) == 0x00C);
static_assert(offsetof(AsdFileRequestView, file_size) == 0x018);
static_assert(offsetof(AsdFileRequestView, mode) == 0x020);
static_assert(offsetof(AsdFileRequestView, request_size) == 0x028);
static_assert(offsetof(AsdFileRequestView, path) == 0x02C);
static_assert(offsetof(AsdFileRequestView, file) == 0x12C);
static_assert(offsetof(AsdFileRequestView, next) == 0x13C);
static_assert(offsetof(AsdFileRequestView, prev) == 0x140);
static_assert(sizeof(AsdFileRequestView) == 0x144);

struct AsdFileGlobalView {
    u8 field_00;                 // +0x000
    u8 pad_01[3];                // +0x001..+0x004
    u32 field_04;                // +0x004
    void* rom_buffer;            // +0x008
    AsdFileRequestView* head;    // +0x00C
    u32 mutex;                   // +0x010
};

static_assert(offsetof(AsdFileGlobalView, head) == 0x00C);
static_assert(offsetof(AsdFileGlobalView, mutex) == 0x010);

constexpr u32 kAsdFileGlobalAddr = 0x00465000u;

inline s32 AsdKernel_WaitProcessWideKey(
    void* out, const void* key, u32 value, u32 address, s32 timeout_lo, s32 timeout_hi) {
    return reinterpret_cast<s32 (*)(void*, const void*, u32, u32, s32, s32)>(0x002C42FCu)(
        out, key, value, address, timeout_lo, timeout_hi);
}

inline s32 AsdKernel_ReleaseMutex(void* out, u32 mutex, u32 flags) {
    return reinterpret_cast<s32 (*)(void*, u32, u32)>(0x002C5450u)(out, mutex, flags);
}

inline void AsdKernel_AbortOnFailure(s32 result) {
    reinterpret_cast<void (*)(s32)>(0x002C5468u)(result);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, count);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline s32 AsdString_Length(const char* s) {
    return reinterpret_cast<s32 (*)(const char*)>(0x002C3290u)(s);
}

inline void AsdString_Strcpy(char* dst, const char* src) {
    reinterpret_cast<void (*)(char*, const char*)>(0x002BF86Cu)(dst, src);
}

inline void UiText_Format(char* dst, const char* fmt, const char* arg) {
    // 0x002BE7FC is a Thumb entry; bit 0 selects Thumb state via BLX.
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FDu)(dst, fmt, arg);
}

}  // namespace

extern "C" void* h18_002b0434_candidate(const char* path, u8 mode) {
    auto* asd_file = reinterpret_cast<AsdFileGlobalView*>(kAsdFileGlobalAddr);

    u32 lock_key = asd_file->mutex;
    u32 lock_out = 0;
    s32 result = AsdKernel_WaitProcessWideKey(&lock_out, &lock_key, 1u, 0u, -1, -1);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }

    auto* request = static_cast<AsdFileRequestView*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(AsdFileRequestView), 1u));
    AsdMem_Zero(request, sizeof(AsdFileRequestView));

    if (asd_file->head == nullptr) {
        asd_file->head = request;
    } else {
        AsdFileRequestView* node = asd_file->head;
        while (node->next != nullptr) {
            node = node->next;
        }
        node->next = request;
        request->prev = node;
    }

    s32 length = AsdString_Length(path);
    if (length > 8) {
        length = 8;
    }
    bool has_scheme = false;
    for (s32 i = 0; i < length; ++i) {
        if (path[i] == ':') {
            has_scheme = true;
            break;
        }
    }

    if (has_scheme) {
        AsdString_Strcpy(request->path, path);
    } else {
        UiText_Format(request->path, "rom:/%s", path);
    }

    request->state = 0;
    request->mode = mode;
    request->buffer = nullptr;
    request->field_10 = 0u;
    request->field_14 = 0u;
    request->file_size = 0;
    request->request_size = 0x80u;
    request->file = nullptr;
    request->pending = 1;
    request->completed = 0;

    u32 release_slot = 0;
    result = AsdKernel_ReleaseMutex(&release_slot, asd_file->mutex, 1u);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }

    return request;
}
