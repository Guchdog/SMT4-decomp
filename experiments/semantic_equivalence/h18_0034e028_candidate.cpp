#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct S4FsReader {
    u32 field_00;       // +0x00
    u32 field_04;       // +0x04
    u32 field_08;       // +0x08
    u32 field_0c;       // +0x0C
    u64 file_size;      // +0x10
    u32 field_18;       // +0x18
    u32 field_1c;       // +0x1C
    void* buffer;       // +0x20
    u8 pad_24[0x0C];    // +0x24..+0x2F
    u8 thread[0x08];    // +0x30
    void* file;         // +0x38
    void* sink;         // +0x3C
    u32 lock;           // +0x40
    u8 pad_44[0x08];    // +0x44..+0x4B
    u32 event_a;        // +0x4C
    u32 event_b;        // +0x50
    u32* event_a_ptr;   // +0x54
    u32* event_b_ptr;   // +0x58
};
static_assert(offsetof(S4FsReader, file_size) == 0x10);
static_assert(offsetof(S4FsReader, field_18) == 0x18);
static_assert(offsetof(S4FsReader, buffer) == 0x20);
static_assert(offsetof(S4FsReader, thread) == 0x30);
static_assert(offsetof(S4FsReader, file) == 0x38);
static_assert(offsetof(S4FsReader, sink) == 0x3C);
static_assert(offsetof(S4FsReader, lock) == 0x40);
static_assert(offsetof(S4FsReader, event_a) == 0x4C);
static_assert(offsetof(S4FsReader, event_b) == 0x50);
static_assert(offsetof(S4FsReader, event_a_ptr) == 0x54);
static_assert(offsetof(S4FsReader, event_b_ptr) == 0x58);

struct S4FsReaderHeap {
    u32 field_00;  // +0x00
    u32 field_04;  // +0x04
    u32 base;      // +0x08
    u32 size;      // +0x0C
    u8 flag_10;    // +0x10
    u8 pad_11[7];  // +0x11..+0x17
};
static_assert(offsetof(S4FsReaderHeap, base) == 0x08);
static_assert(offsetof(S4FsReaderHeap, size) == 0x0C);
static_assert(offsetof(S4FsReaderHeap, flag_10) == 0x10);
static_assert(sizeof(S4FsReaderHeap) == 0x18);

struct S4FsReaderGlobal {
    void* work_buffer;     // +0x00
    S4FsReaderHeap* heap;  // +0x04
};
static_assert(offsetof(S4FsReaderGlobal, work_buffer) == 0x00);
static_assert(offsetof(S4FsReaderGlobal, heap) == 0x04);

struct S4ThreadDesc {
    u32 flags;
    u32 desc0;
    u32 desc1;
    u32 desc2;
};
static_assert(sizeof(S4ThreadDesc) == 0x10);

constexpr u32 kS4FsReaderGlobalAddr = 0x0044D130u;
constexpr u32 kS4FsReaderEntry = 0x0034E230u;
constexpr u32 kS4FsReaderDesc0 = 0x003F7100u;
constexpr u32 kS4FsReaderDesc1 = 0x003F7224u;
constexpr u32 kS4FsReaderDesc2 = 0x003F71B8u;

inline void AsdLock_Init(u32* lock) {
    reinterpret_cast<void (*)(u32*)>(0x002C3B00u)(lock);
}

inline s32 AsdEvent_Create(u32* out, u32 reset_type) {
    return reinterpret_cast<s32 (*)(u32*, u32)>(0x002B5A04u)(out, reset_type);
}

inline void AsdKernel_AbortOnFailure(s32 result) {
    reinterpret_cast<void (*)(s32)>(0x002C5468u)(result);
}

inline void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline void* AsdMemory_Alloc(u32 size) {
    return reinterpret_cast<void* (*)(u32)>(0x002C23F8u)(size);
}

inline void AsdHeap_Init(void* heap, void* buffer, u32 size) {
    reinterpret_cast<void (*)(void*, void*, u32)>(0x002BCF34u)(heap, buffer, size);
}

inline s32 AsdThread_Create(
    void* thread,
    const S4ThreadDesc* desc,
    u32 entry,
    S4FsReader** arg,
    u32 stack_top,
    u32 priority,
    s32 processor,
    u32 arg7) {
    return reinterpret_cast<s32 (*)(
        void*, const S4ThreadDesc*, u32, S4FsReader**, u32, u32, s32, u32)>(0x002BCE50u)(
        thread, desc, entry, arg, stack_top, priority, processor, arg7);
}

inline s32 AsdEvent_Signal(u32 event) {
    register u32 r0 asm("r0") = event;
    asm volatile("svc #0x18" : "+r"(r0) : : "r1", "r2", "r3", "memory");
    return static_cast<s32>(r0);
}

}  // namespace

extern "C" u32 h18_0034e028_candidate(S4FsReader* reader, void* file, void* sink) {
    reader->file = file;
    auto* const* const file_vtable = *reinterpret_cast<void* const* const*>(file);
    const u32 file_size = reinterpret_cast<u32 (*)(void*)>(file_vtable[9])(file);
    reader->file_size = static_cast<u64>(file_size);

    reader->sink = sink;
    auto* const* const sink_vtable = *reinterpret_cast<void* const* const*>(sink);
    reader->buffer = reinterpret_cast<void* (*)(void*, u32, u32)>(sink_vtable[0])(
        sink, 0x40000u, 4u);

    reader->field_00 = 0u;
    reader->field_04 = 0u;
    reader->field_08 = 0u;
    reader->field_0c = 0u;
    reader->field_18 = 0u;
    reader->field_1c = 0u;

    AsdLock_Init(&reader->lock);

    u32 handle = 0u;
    s32 res = AsdEvent_Create(&handle, 0u);
    if (res >= 0) {
        reader->event_a = handle;
    } else {
        AsdKernel_AbortOnFailure(res);
    }

    handle = 0u;
    res = AsdEvent_Create(&handle, 0u);
    if (res >= 0) {
        reader->event_b = handle;
    } else {
        AsdKernel_AbortOnFailure(res);
    }

    reader->event_a_ptr = &reader->event_a;
    reader->event_b_ptr = &reader->event_b;

    auto* const global = reinterpret_cast<S4FsReaderGlobal*>(
        static_cast<std::uintptr_t>(kS4FsReaderGlobalAddr));
    global->work_buffer = AsdWork_Alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u);

    auto* const heap = static_cast<S4FsReaderHeap*>(AsdMemory_Alloc(sizeof(S4FsReaderHeap)));
    if (heap != nullptr) {
        heap->field_00 = 0u;
        heap->field_04 = 0u;
        heap->base = 0u;
        heap->size = 0u;
        heap->flag_10 = 0u;
    }
    global->heap = heap;

    AsdHeap_Init(global->heap, global->work_buffer, 0x1000u);

    S4FsReader* thread_arg = reader;
    const S4ThreadDesc desc = {
        4u,
        kS4FsReaderDesc0,
        kS4FsReaderDesc1,
        kS4FsReaderDesc2,
    };
    const u32 stack_top = global->heap->base + global->heap->size;
    const s32 thread_res = AsdThread_Create(
        reader->thread,
        &desc,
        kS4FsReaderEntry,
        &thread_arg,
        stack_top,
        4u,
        -2,
        0u);
    if (thread_res < 0) {
        AsdKernel_AbortOnFailure(thread_res);
    }

    const s32 sig_res = AsdEvent_Signal(reader->event_a);
    if (sig_res < 0) {
        AsdKernel_AbortOnFailure(sig_res);
    }

    return 1u;
}
