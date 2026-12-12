#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct S4AudioHeap {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u8 field_10;
    u8 pad_11[7];
};
static_assert(offsetof(S4AudioHeap, field_08) == 0x08);
static_assert(offsetof(S4AudioHeap, field_0C) == 0x0C);
static_assert(offsetof(S4AudioHeap, field_10) == 0x10);
static_assert(sizeof(S4AudioHeap) == 0x18);

struct S4AudioDevice {
    u32 field_00;
    void* device;
    void* buffer;
    void* heap_buffer;
    S4AudioHeap* heap;
    u32 count;
    u32 field_18;
    u32 field_1C;
};
static_assert(offsetof(S4AudioDevice, device) == 0x04);
static_assert(offsetof(S4AudioDevice, buffer) == 0x08);
static_assert(offsetof(S4AudioDevice, heap_buffer) == 0x0C);
static_assert(offsetof(S4AudioDevice, heap) == 0x10);
static_assert(offsetof(S4AudioDevice, count) == 0x14);
static_assert(offsetof(S4AudioDevice, field_18) == 0x18);
static_assert(offsetof(S4AudioDevice, field_1C) == 0x1C);
static_assert(sizeof(S4AudioDevice) == 0x20);

struct S4ThreadDesc {
    u32 count;
    u32 fn0;
    u32 fn1;
    u32 fn2;
};
static_assert(sizeof(S4ThreadDesc) == 0x10);

constexpr u32 kS4AudioDeviceAddr = 0x0044D0F8u;
constexpr u32 kS4AudioThreadAddr = 0x0044D128u;
constexpr u32 kMobiclipLockAddr = 0x004C40F8u;
constexpr u32 kS4AudioThreadEntryAddr = 0x0034E928u;

inline void AsdSound_InitDsp() {
    reinterpret_cast<void (*)()>(0x0011BD78u)();
}

inline u32 nn_sdk_func_0035a52c(void* data, u32 size, u32 a2, u32 a3) {
    return reinterpret_cast<u32 (*)(void*, u32, u32, u32)>(0x0035A52Cu)(data, size, a2, a3);
}

inline void engine_func_0011be44() {
    reinterpret_cast<void (*)()>(0x0011BE44u)();
}

inline void engine_func_0011cb3c() {
    reinterpret_cast<void (*)()>(0x0011CB3Cu)();
}

inline void engine_func_002bce38(f32 value) {
    reinterpret_cast<void (*)(f32)>(0x002BCE38u)(value);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline void AsdMemBlock_InitLock(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3B00u)(lock);
}

inline void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, a4, flag);
}

inline S4AudioHeap* AsdMemory_func_002c23f8(u32 size) {
    return reinterpret_cast<S4AudioHeap* (*)(u32)>(0x002C23F8u)(size);
}

inline void AsdHeap_Init(void* heap, void* buffer, u32 size) {
    reinterpret_cast<void (*)(void*, void*, u32)>(0x002BCF34u)(heap, buffer, size);
}

inline s32 AsdThread_Create(
    void* out,
    const S4ThreadDesc* desc,
    u32 entry,
    u32* arg,
    u32 stack_size,
    u32 priority,
    s32 processor,
    u32 arg7) {
    return reinterpret_cast<s32 (*)(
        void*, const S4ThreadDesc*, u32, u32*, u32, u32, s32, u32)>(0x002BCE50u)(
        out, desc, entry, arg, stack_size, priority, processor, arg7);
}

inline void AsdKernel_AbortOnFailure(s32 result) {
    reinterpret_cast<void (*)(s32)>(0x002C5468u)(result);
}

} // namespace

extern "C" u32 h18_0034e64c_candidate(void* device, u32 count, void* data, u32 size) {
    AsdSound_InitDsp();
    if (data != nullptr && size != 0u) {
        nn_sdk_func_0035a52c(data, size, 0xFFu, 0xFFu);
    } else {
        engine_func_0011be44();
    }
    engine_func_0011cb3c();
    engine_func_002bce38(1.0f);

    auto* const audio = reinterpret_cast<S4AudioDevice*>(
        static_cast<std::uintptr_t>(kS4AudioDeviceAddr));
    if (audio->device != nullptr) {
        return 0u;
    }

    audio->count = count;
    audio->device = device;

    using DeviceAllocFn = void* (*)(void*, u32, u32);
    auto* const vtable = *reinterpret_cast<DeviceAllocFn* const*>(device);
    void* const buffer = vtable[0](device, count * 0x70u, 4u);
    audio->buffer = buffer;
    if (buffer == nullptr) {
        audio->device = nullptr;
        audio->count = 0u;
        return 0u;
    }

    AsdMem_Zero(buffer, audio->count * 0x70u);
    audio->field_18 = 0u;
    audio->field_1C = 0u;

    AsdMemBlock_InitLock(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(kMobiclipLockAddr)));

    audio->heap_buffer = AsdWork_Alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u);

    S4AudioHeap* const heap = AsdMemory_func_002c23f8(0x18u);
    if (heap != nullptr) {
        heap->field_00 = 0u;
        heap->field_04 = 0u;
        heap->field_08 = 0u;
        heap->field_0C = 0u;
        heap->field_10 = 0u;
    }
    audio->heap = heap;

    AsdHeap_Init(heap, audio->heap_buffer, 0x1000u);

    u32 thread_arg = 0u;
    const S4ThreadDesc thread_desc{
        4u,
        0x00123BACu,
        0x00123BD8u,
        0x00123BC8u,
    };
    const s32 res = AsdThread_Create(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kS4AudioThreadAddr)),
        &thread_desc,
        kS4AudioThreadEntryAddr,
        &thread_arg,
        heap->field_08 + heap->field_0C,
        2u,
        -2,
        0u);
    if (res < 0) {
        AsdKernel_AbortOnFailure(res);
    }

    return 1u;
}
