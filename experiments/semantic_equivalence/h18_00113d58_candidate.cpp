#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdFileObject {
    void** vtable;   // +0x00
    u32 field_04;    // +0x04: file handle, bit 0 = owned
    u32 field_08;    // +0x08
    u32 field_0c;    // +0x0C
    u32 field_10;    // +0x10
    u32 field_14;    // +0x14
};

static_assert(offsetof(AsdFileObject, field_04) == 0x04);
static_assert(offsetof(AsdFileObject, field_14) == 0x14);
static_assert(sizeof(AsdFileObject) == 0x18);

struct AsdFileVTableSlot {
    void** vtable;   // +0x00
    u32 field_04;    // +0x04
    u32 field_08;    // +0x08
    void* self;      // +0x0C
};

struct AsdFileRequestView {
    s32 state;                   // +0x000
    s32 pending;                 // +0x004
    s32 completed;               // +0x008
    void* buffer;                // +0x00C
    u32 field_10;                // +0x010
    u32 field_14;                // +0x014
    u32 file_size;               // +0x018
    u32 field_1c;                // +0x01C
    u8 mode;                     // +0x020
    u8 pad_21[3];                // +0x021..+0x024
    u32 read_mode;               // +0x024
    u32 request_size;            // +0x028
    char path[0x100];            // +0x02C
    AsdFileObject* file;         // +0x12C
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
static_assert(offsetof(AsdFileRequestView, read_mode) == 0x024);
static_assert(offsetof(AsdFileRequestView, request_size) == 0x028);
static_assert(offsetof(AsdFileRequestView, path) == 0x02C);
static_assert(offsetof(AsdFileRequestView, file) == 0x12C);
static_assert(offsetof(AsdFileRequestView, callback) == 0x130);
static_assert(offsetof(AsdFileRequestView, callback_arg) == 0x134);
static_assert(offsetof(AsdFileRequestView, cancel_callback) == 0x138);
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
    u32 field_14[4];             // +0x014..+0x024
    u32 sync;                    // +0x024
};

static_assert(offsetof(AsdFileGlobalView, field_04) == 0x004);
static_assert(offsetof(AsdFileGlobalView, head) == 0x00C);
static_assert(offsetof(AsdFileGlobalView, mutex) == 0x010);
static_assert(offsetof(AsdFileGlobalView, sync) == 0x024);

constexpr u32 kAsdFileGlobalAddr = 0x00465000u;
constexpr u32 kAsdFileObjectVTableTable = 0x00420870u;
constexpr u32 kAsdFileReadLockAddr = 0x00465124u;

inline void AsdSync_Wait(void* sync) {
    reinterpret_cast<void (*)(void*)>(0x002C3628u)(sync);
}

inline void AsdSync_Lock(void* sync) {
    reinterpret_cast<void (*)(void*)>(0x00138F5Cu)(sync);
}

inline void AsdThread_Sleep(u32 lo, u32 hi) {
    reinterpret_cast<void (*)(u32, u32)>(0x002BB490u)(lo, hi);
}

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

inline void* AsdMemory_func_002c23f8(u32 size) {
    return reinterpret_cast<void* (*)(u32)>(0x002C23F8u)(size);
}

inline void* AsdWork_Alloc2(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002BF798u)(
        a0, a1, a2, size, a4, flag);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

// Thumb callees: bit 0 selects Thumb state via BLX.
inline int MbsInit(void* state) {
    return reinterpret_cast<int (*)(void*)>(0x002B9427u)(state);
}

inline u32 MbrLen(const char* s, u32 n, void* state) {
    return reinterpret_cast<u32 (*)(const char*, u32, void*)>(0x002B9409u)(s, n, state);
}

inline u32 MbrToWc(u16* out, const char* s, u32 n, void* state) {
    return reinterpret_cast<u32 (*)(u16*, const char*, u32, void*)>(0x002C6389u)(
        out, s, n, state);
}

inline s32 AsdFile_Open(void* out, const u16* path, u32 mode) {
    return reinterpret_cast<s32 (*)(void*, const u16*, u32)>(0x002BB8E4u)(out, path, mode);
}

inline void AsdFile_NotifyClose() {
    reinterpret_cast<void (*)()>(0x002BCE48u)();
}

inline void AsdFile_ReleaseHandle(void* handle) {
    reinterpret_cast<void (*)(void*)>(0x002B93F0u)(handle);
}

inline void AsdMemLock_Acquire(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3AA8u)(lock);
}

inline void AsdMemLock_Release(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3A24u)(lock);
}

void AcquireMutexChecked(AsdFileGlobalView* asd_file, u32* lock_out) {
    u32 lock_key = asd_file->mutex;
    const s32 result = AsdKernel_WaitProcessWideKey(lock_out, &lock_key, 1u, 0u, -1, -1);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }
}

void ReleaseMutexChecked(AsdFileGlobalView* asd_file, void* out_slot) {
    const s32 result = AsdKernel_ReleaseMutex(out_slot, asd_file->mutex, 1u);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }
}

}  // namespace

extern "C" void h18_00113d58_candidate(void) {
    auto* asd_file = reinterpret_cast<AsdFileGlobalView*>(kAsdFileGlobalAddr);

    u16 wide_path[0x100];
    u32 lock_out = 0;
    u32 open_out = 0;
    u32 convert_state[2];

    struct OpenDesc {
        void* handle_slot;
        u32 mode;
    } open_desc;

    for (;;) {
        AsdSync_Wait(&asd_file->sync);
        if (asd_file->field_00 != 0) {
            return;
        }

        AcquireMutexChecked(asd_file, &lock_out);
        AsdFileRequestView* request = asd_file->head;
        ReleaseMutexChecked(asd_file, wide_path);

        for (;;) {
            if (request == nullptr) {
                if (asd_file->field_00 != 0) {
                    return;
                }
                AsdSync_Lock(&asd_file->sync);
                AsdThread_Sleep(0x002DC6C0u, 0u);
                break;
            }

            if (asd_file->field_00 != 0) {
                return;
            }

            if (request->state == 4 || request->state == 5) {
                AcquireMutexChecked(asd_file, &lock_out);
                request->pending -= request->completed;

                if (request->pending > 0) {
                    ReleaseMutexChecked(asd_file, wide_path);
                    AcquireMutexChecked(asd_file, &lock_out);
                    request = request->next;
                    ReleaseMutexChecked(asd_file, wide_path);
                    continue;
                }

                AsdFileRequestView* prev = request->prev;
                AsdFileRequestView* next = request->next;
                if (prev != nullptr) {
                    prev->next = next;
                    if (next != nullptr) {
                        next->prev = prev;
                    }
                } else {
                    asd_file->head = next;
                    if (next != nullptr) {
                        next->prev = nullptr;
                    }
                }

                if (request->field_10 == 0 && request->buffer != nullptr) {
                    AsdMem_Free(request->buffer);
                }
                request->buffer = nullptr;
                AsdMem_Free(request);

                request = next;
                ReleaseMutexChecked(asd_file, wide_path);
                continue;
            }

            if (request->cancel_callback != nullptr) {
                AcquireMutexChecked(asd_file, &lock_out);
                using CancelFn = void (*)(char*);
                reinterpret_cast<CancelFn>(request->cancel_callback)(request->path);
                request->cancel_callback = nullptr;
                ReleaseMutexChecked(asd_file, wide_path);
            }

            if (request->state == 0) {
                auto* file = static_cast<AsdFileObject*>(AsdMemory_func_002c23f8(sizeof(AsdFileObject)));
                if (file != nullptr) {
                    file->field_04 = 0u;
                    const auto* slot =
                        reinterpret_cast<const AsdFileVTableSlot*>(kAsdFileObjectVTableTable);
                    void** vtable = slot->vtable;
                    file->vtable = vtable;
                    file->field_08 = 0u;
                    file->field_0c = 0u;
                    file->field_10 = 0u;
                    file->field_14 = 0u;

                    const u32 base_offset =
                        *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(vtable) - 0x30);
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(file) + base_offset) =
                        slot->self;
                }
                request->file = file;

                open_desc.handle_slot = &file->field_04;
                open_desc.mode = 1u;

                convert_state[0] = 0u;
                convert_state[1] = 0u;
                MbsInit(convert_state);

                u16* out = wide_path;
                const char* cursor = request->path;
                u32 length = 0;
                while ((length = MbrLen(cursor, 0x105u, convert_state)) != 0u) {
                    if (MbrToWc(out, cursor, length, convert_state) == 0u) {
                        break;
                    }
                    ++out;
                    cursor += length;
                }
                *out = 0u;

                file->field_10 = 0u;
                file->field_14 = 0u;
                file->field_08 = 0u;
                file->field_0c = 0u;

                const s32 open_result =
                    AsdFile_Open(open_desc.handle_slot, wide_path, open_desc.mode);
                if ((open_result & static_cast<s32>(0x80000000u)) != 0) {
                    request->state = 5;
                }

                using SizeFn = u32 (*)(void*);
                request->file_size = reinterpret_cast<SizeFn>(file->vtable[0x24 / 4])(file);

                // ARM EABI aligns u64 offset to r2:r3, leaving r1 as padding and origin on stack.
                using SeekFn = void (*)(void*, u64, u32);
                reinterpret_cast<SeekFn>(file->vtable[0x0C / 4])(file, 0ull, 0u);

                if (request->buffer == nullptr) {
                    switch (request->read_mode) {
                        case 0x10u:
                            request->buffer = AsdWork_Alloc2(
                                0x100u, 0x100u, 0u, request->file_size, request->request_size, 0u);
                            break;
                        case 1u:
                            request->buffer = AsdWork_Alloc2(
                                0x10000u, 0x100u, 0u, request->file_size, request->request_size, 1u);
                            break;
                        case 0x11u:
                            request->buffer = AsdWork_Alloc2(
                                0x10000u, 0x100u, 0u, request->file_size, request->request_size, 0u);
                            break;
                        default:
                            request->buffer = AsdWork_Alloc2(
                                0x100u, 0x100u, 0u, request->file_size, request->request_size, 1u);
                            break;
                    }
                }

                void* read_lock = *reinterpret_cast<void* const*>(kAsdFileReadLockAddr);
                AsdMemLock_Acquire(read_lock);
                asd_file->field_04 = 1u;

                using ReadFn = s32 (*)(void*, u32*, void*, u32);
                const s32 read_result = reinterpret_cast<ReadFn>(file->vtable[0x28 / 4])(
                    file, &open_out, request->buffer, request->file_size);

                asd_file->field_04 = 0u;
                AsdMemLock_Release(read_lock);
                if ((read_result & static_cast<s32>(0x80000000u)) != 0) {
                    request->state = 5;
                }

                AsdFileObject* object = request->file;
                const u32 handle = object->field_04;
                if ((handle & ~1u) != 0u) {
                    if ((handle & 1u) != 0u) {
                        AsdFile_NotifyClose();
                    }
                    AsdFile_ReleaseHandle(reinterpret_cast<void*>(handle & ~1u));
                    object->field_04 = 0u;
                }

                if (request->file != nullptr) {
                    using DtorFn = void (*)(void*);
                    reinterpret_cast<DtorFn>(file->vtable[1])(file);
                }

                request->state = 3;
                request->file = nullptr;
                request->state = 4;
            } else if (request->state == 3) {
                request->state = 4;
            }

            if (request->state == 4 || request->state == 5) {
                if (request->callback != nullptr) {
                    AcquireMutexChecked(asd_file, &lock_out);
                    void* arg = request->callback_arg;
                    if (arg == nullptr) {
                        arg = request;
                    }
                    using CallbackFn = void (*)(void*);
                    reinterpret_cast<CallbackFn>(request->callback)(arg);
                    ReleaseMutexChecked(asd_file, wide_path);
                }
            }

            AcquireMutexChecked(asd_file, &lock_out);
            request = request->next;
            ReleaseMutexChecked(asd_file, wide_path);
        }
    }
}
