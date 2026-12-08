#include "types.h"

namespace {

struct AsdMemoryBlockView {
    u32 start;                // +0x00
    u32 size;                 // +0x04
    AsdMemoryBlockView* prev; // +0x08
    AsdMemoryBlockView* next; // +0x0C
};

static_assert(offsetof(AsdMemoryBlockView, start) == 0x00);
static_assert(offsetof(AsdMemoryBlockView, size) == 0x04);
static_assert(offsetof(AsdMemoryBlockView, prev) == 0x08);
static_assert(offsetof(AsdMemoryBlockView, next) == 0x0C);
static_assert(sizeof(AsdMemoryBlockView) == 0x10);

struct AsdMemoryBlockTreeView {
    void* root; // +0x00
    void* tail; // +0x04
    u32 count;  // +0x08
};

static_assert(offsetof(AsdMemoryBlockTreeView, root) == 0x00);
static_assert(offsetof(AsdMemoryBlockTreeView, tail) == 0x04);
static_assert(offsetof(AsdMemoryBlockTreeView, count) == 0x08);
static_assert(sizeof(AsdMemoryBlockTreeView) == 0x0C);

struct AsdMemBlockHeapView {
    AsdMemoryBlockTreeView tree;   // +0x00
    AsdMemoryBlockView* free_head; // +0x0C
    AsdMemoryBlockView* free_tail; // +0x10
    s32 free_count;                // +0x14
    u32 free_bytes;                // +0x18
};

static_assert(offsetof(AsdMemBlockHeapView, tree) == 0x00);
static_assert(offsetof(AsdMemBlockHeapView, free_head) == 0x0C);
static_assert(offsetof(AsdMemBlockHeapView, free_tail) == 0x10);
static_assert(offsetof(AsdMemBlockHeapView, free_count) == 0x14);
static_assert(offsetof(AsdMemBlockHeapView, free_bytes) == 0x18);
static_assert(sizeof(AsdMemBlockHeapView) == 0x1C);

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMemBlockTree_Insert(void* tree, void* node) {
    reinterpret_cast<void (*)(void*, void*)>(0x002C38D4u)(tree, node);
}

}  // namespace

extern "C" void* h18_00144978_candidate(void* heap_ptr, u32 size) {
    auto* heap = static_cast<AsdMemBlockHeapView*>(heap_ptr);

    AsdMemoryBlockView* block = heap->free_head;
    while (block != nullptr && block->size < size) {
        block = block->next;
    }
    if (block == nullptr) {
        return nullptr;
    }

    if ((size & 0x7Fu) != 0u) {
        size += 0x80u - (size & 0x7Fu);
    }

    if (block->size == size) {
        heap->free_bytes -= block->size;

        AsdMemoryBlockView* prev = block->prev;
        AsdMemoryBlockView* next = block->next;
        if (prev != nullptr) {
            prev->next = next;
        } else {
            heap->free_head = next;
        }
        if (next != nullptr) {
            next->prev = prev;
        } else {
            heap->free_tail = prev;
        }
        block->prev = nullptr;
        block->next = nullptr;

        heap->free_count -= 1;
        AsdMemBlockTree_Insert(heap, block);
        return reinterpret_cast<void*>(block->start);
    }

    auto* node = static_cast<AsdMemoryBlockView*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x10u, 1u));
    node->prev = nullptr;
    node->next = nullptr;
    node->start = block->start;
    node->size = size;

    block->start += size;
    block->size -= size;
    heap->free_bytes -= node->size;

    AsdMemBlockTree_Insert(heap, node);
    return reinterpret_cast<void*>(node->start);
}
