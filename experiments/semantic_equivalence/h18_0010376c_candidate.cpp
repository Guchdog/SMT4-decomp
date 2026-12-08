#include "types.h"
#include <cstdint>

namespace {

struct AsdMemoryBlockView {
    u32 start;                // +0x00
    u32 size;                 // +0x04
    AsdMemoryBlockView* prev; // +0x08
    AsdMemoryBlockView* next; // +0x0C
};

static_assert(offsetof(AsdMemoryBlockView, size) == 0x04);
static_assert(offsetof(AsdMemoryBlockView, prev) == 0x08);
static_assert(offsetof(AsdMemoryBlockView, next) == 0x0C);
static_assert(sizeof(AsdMemoryBlockView) == 0x10);

struct AsdMemoryBlockTreeView {
    void* root; // +0x00
    void* tail; // +0x04
    u32 count;  // +0x08
};

static_assert(offsetof(AsdMemoryBlockTreeView, tail) == 0x04);
static_assert(offsetof(AsdMemoryBlockTreeView, count) == 0x08);
static_assert(sizeof(AsdMemoryBlockTreeView) == 0x0C);

struct AsdMemoryRegionView {
    u32 field_00;                // +0x00
    u32 field_04;                // +0x04
    u32 field_08;                // +0x08
    AsdMemoryBlockTreeView tree; // +0x0C
    u32 size;                    // +0x18
};

static_assert(offsetof(AsdMemoryRegionView, field_04) == 0x04);
static_assert(offsetof(AsdMemoryRegionView, field_08) == 0x08);
static_assert(offsetof(AsdMemoryRegionView, tree) == 0x0C);
static_assert(offsetof(AsdMemoryRegionView, size) == 0x18);
static_assert(sizeof(AsdMemoryRegionView) == 0x1C);

struct AsdMemoryLockView {
    u32 field_00; // +0x00
    u32 owner;    // +0x04
    u32 count;    // +0x08
};

static_assert(offsetof(AsdMemoryLockView, owner) == 0x04);
static_assert(offsetof(AsdMemoryLockView, count) == 0x08);
static_assert(sizeof(AsdMemoryLockView) == 0x0C);

struct AsdMemoryHeapView {
    u8 pad_00[0x14];            // +0x000..+0x014
    u32 field_14;               // +0x014
    u32 field_18;               // +0x018
    u8 pad_1c[0x64];            // +0x01C..+0x080
    u32 heap_start;             // +0x080
    u32 heap_size;              // +0x084
    u8 block_pool[0x58];        // +0x088
    AsdMemoryLockView lock;     // +0x0E0
    u32 region2_start;          // +0x0EC
    u32 region2_size;           // +0x0F0
    u32 region2_start_dup;      // +0x0F4
    u32 region3_start;          // +0x0F8
    u32 region3_size;           // +0x0FC
    u32 field_100;              // +0x100
};

static_assert(offsetof(AsdMemoryHeapView, field_14) == 0x014);
static_assert(offsetof(AsdMemoryHeapView, field_18) == 0x018);
static_assert(offsetof(AsdMemoryHeapView, heap_start) == 0x080);
static_assert(offsetof(AsdMemoryHeapView, heap_size) == 0x084);
static_assert(offsetof(AsdMemoryHeapView, block_pool) == 0x088);
static_assert(offsetof(AsdMemoryHeapView, lock) == 0x0E0);
static_assert(offsetof(AsdMemoryHeapView, region2_start) == 0x0EC);
static_assert(offsetof(AsdMemoryHeapView, region2_size) == 0x0F0);
static_assert(offsetof(AsdMemoryHeapView, region2_start_dup) == 0x0F4);
static_assert(offsetof(AsdMemoryHeapView, region3_start) == 0x0F8);
static_assert(offsetof(AsdMemoryHeapView, region3_size) == 0x0FC);
static_assert(offsetof(AsdMemoryHeapView, field_100) == 0x100);

struct AsdMemoryGlobalView {
    u8 field_00;             // +0x00
    u8 pad_01[3];            // +0x01..+0x04
    AsdMemoryHeapView* heap; // +0x04
    void* pool_100;          // +0x08
    void* pool_20000;        // +0x0C
    void* pool_30000;        // +0x10
    u32 block_handle;        // +0x14
    u32 block_handle_hi;     // +0x18
};

static_assert(offsetof(AsdMemoryGlobalView, heap) == 0x04);
static_assert(offsetof(AsdMemoryGlobalView, pool_100) == 0x08);
static_assert(offsetof(AsdMemoryGlobalView, pool_20000) == 0x0C);
static_assert(offsetof(AsdMemoryGlobalView, pool_30000) == 0x10);
static_assert(offsetof(AsdMemoryGlobalView, block_handle) == 0x14);
static_assert(offsetof(AsdMemoryGlobalView, block_handle_hi) == 0x18);

constexpr u32 kAsdMemoryGlobalAddr = 0x00465170u;
constexpr u32 kAsdMemoryRegion2Addr = 0x004E4100u;
constexpr u32 kAsdMemoryRegion3Addr = 0x004E411Cu;
constexpr u32 kAsdMemoryPool100VTable = 0x00420580u;
constexpr u32 kAsdMemoryPool20000VTable = 0x00420440u;
constexpr u32 kAsdMemoryPool30000VTable = 0x004204B8u;

inline u32 AsdGpu_HeapStart() {
    return reinterpret_cast<u32 (*)()>(0x002C3B98u)();
}

inline u32 AsdGpu_HeapSize() {
    return reinterpret_cast<u32 (*)()>(0x002C3B88u)();
}

inline void AsdWork_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C3B48u)(ptr, size);
}

inline void AsdMemBlock_Init(void* block_pool, u32 start, u32 size, u32 align) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x002C3B1Cu)(block_pool, start, size, align);
}

inline void AsdMemBlock_InitLock(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3B00u)(lock);
}

inline void AsdMemLock_Acquire(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3AA8u)(lock);
}

inline void* AsdMemBlock_Alloc(
    void* block_pool, u32 size, s32 align, u32 a3, u32 a4, u32 a5) {
    return reinterpret_cast<void* (*)(void*, u32, s32, u32, u32, u32)>(0x002C3A44u)(
        block_pool, size, align, a3, a4, a5);
}

inline void AsdMemLock_Release(void* lock) {
    reinterpret_cast<void (*)(void*)>(0x002C3A24u)(lock);
}

inline void* AsdMemBlock_Release(void* block_pool, void* block, u32 size) {
    return reinterpret_cast<void* (*)(void*, void*, u32)>(0x0011BF0Cu)(block_pool, block, size);
}

inline u32 AsdGpu_BankStart(u32 kind) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C39A4u)(kind);
}

inline u32 AsdGpu_BankEnd(u32 kind) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C3968u)(kind);
}

inline void AsdGpu_SetRegions(
    u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    reinterpret_cast<void (*)(u32, u32, u32, u32, u32, u32, u32, u32)>(0x0010A10Cu)(
        a0, a1, a2, a3, s0, s1, s2, s3);
}

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMemBlockTree_Insert(void* tree, void* node) {
    reinterpret_cast<void (*)(void*, void*)>(0x002C38D4u)(tree, node);
}

void InitMemoryRegion(AsdMemoryRegionView* region, u32 start, u32 size) {
    region->field_00 = 0;
    region->field_04 = 0;
    region->field_08 = 0;
    region->tree.root = nullptr;
    region->tree.tail = nullptr;
    region->tree.count = 0;
    region->size = size;

    auto* node = static_cast<AsdMemoryBlockView*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x10u, 1u));
    node->prev = nullptr;
    node->next = nullptr;
    node->start = start;
    node->size = size;
    AsdMemBlockTree_Insert(&region->tree, node);
}

void* CreatePoolObject(u32 vtable) {
    void* pool = AsdMem_AllocAlign(0x100u, 0x100u, 0u, 4u, 1u);
    if (pool != nullptr) {
        *static_cast<u32*>(pool) = vtable;
    }
    return pool;
}

}  // namespace

extern "C" void h18_0010376c_candidate(void) {
    auto* asd_mem = reinterpret_cast<AsdMemoryGlobalView*>(kAsdMemoryGlobalAddr);

    const u32 heap_start = AsdGpu_HeapStart();
    asd_mem->heap->heap_start = heap_start;
    const u32 heap_size = AsdGpu_HeapSize();
    asd_mem->heap->heap_size = heap_size;
    AsdWork_Zero(reinterpret_cast<void*>(asd_mem->heap->heap_start), heap_size);

    AsdMemBlock_Init(
        asd_mem->heap->block_pool,
        asd_mem->heap->heap_start,
        asd_mem->heap->heap_size,
        0x100u);
    AsdMemBlock_InitLock(&asd_mem->heap->lock);

    if (asd_mem->heap->heap_size > 0x02000100u) {
        const u32 reserve = asd_mem->heap->heap_size + 0xFE000080u;
        AsdMemLock_Acquire(&asd_mem->heap->lock);
        void* block = AsdMemBlock_Alloc(
            asd_mem->heap->block_pool, reserve, -0x80, 0u, 0u, 0u);
        AsdMemLock_Release(&asd_mem->heap->lock);
        asd_mem->block_handle = static_cast<u32>(reinterpret_cast<std::uintptr_t>(block));

        AsdMemLock_Acquire(&asd_mem->heap->lock);
        AsdMemBlock_Release(asd_mem->heap->block_pool, block, 0x100u);
        AsdMemLock_Release(&asd_mem->heap->lock);
    }

    asd_mem->heap->region2_start = AsdGpu_BankStart(0x20000u);
    asd_mem->heap->region2_size =
        AsdGpu_BankEnd(0x20000u) - asd_mem->heap->region2_start;
    asd_mem->heap->region2_start_dup = asd_mem->heap->region2_start;

    asd_mem->heap->region3_start = AsdGpu_BankStart(0x30000u);
    asd_mem->heap->region3_size =
        AsdGpu_BankEnd(0x30000u) - asd_mem->heap->region3_start;
    asd_mem->heap->field_100 = asd_mem->heap->region3_start;

    AsdMemoryHeapView* heap = asd_mem->heap;
    AsdGpu_SetRegions(
        heap->field_14,
        heap->field_18,
        heap->heap_start,
        heap->heap_size,
        heap->region2_start,
        heap->region2_size,
        heap->region3_start,
        heap->region3_size);

    InitMemoryRegion(
        reinterpret_cast<AsdMemoryRegionView*>(kAsdMemoryRegion2Addr),
        asd_mem->heap->region2_start,
        asd_mem->heap->region2_size);
    InitMemoryRegion(
        reinterpret_cast<AsdMemoryRegionView*>(kAsdMemoryRegion3Addr),
        asd_mem->heap->region3_start,
        asd_mem->heap->region3_size);

    asd_mem->pool_100 = CreatePoolObject(kAsdMemoryPool100VTable);
    asd_mem->pool_20000 = CreatePoolObject(kAsdMemoryPool20000VTable);
    asd_mem->field_00 = 0;
    asd_mem->pool_30000 = CreatePoolObject(kAsdMemoryPool30000VTable);
}
