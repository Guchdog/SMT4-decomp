#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdTaskNode {
    u16 priority;      // +0x00
    u8 field_02;       // +0x02
    u8 type;           // +0x03
    u32 field_04;      // +0x04
    void* arg0;        // +0x08
    void* arg1;        // +0x0C
    void* arg2;        // +0x10
    f32 arg3;          // +0x14
    f32 arg4;          // +0x18
    AsdTaskNode* prev; // +0x1C
    AsdTaskNode* next; // +0x20
    u32 field_24;      // +0x24
    u32 field_28;      // +0x28
    u32 field_2c;      // +0x2C
    u32 field_30;      // +0x30
    u8 payload_start;  // +0x34
};

static_assert(offsetof(AsdTaskNode, priority) == 0x00);
static_assert(offsetof(AsdTaskNode, field_02) == 0x02);
static_assert(offsetof(AsdTaskNode, type) == 0x03);
static_assert(offsetof(AsdTaskNode, field_04) == 0x04);
static_assert(offsetof(AsdTaskNode, arg0) == 0x08);
static_assert(offsetof(AsdTaskNode, arg1) == 0x0C);
static_assert(offsetof(AsdTaskNode, arg2) == 0x10);
static_assert(offsetof(AsdTaskNode, arg3) == 0x14);
static_assert(offsetof(AsdTaskNode, arg4) == 0x18);
static_assert(offsetof(AsdTaskNode, prev) == 0x1C);
static_assert(offsetof(AsdTaskNode, next) == 0x20);
static_assert(offsetof(AsdTaskNode, field_24) == 0x24);
static_assert(offsetof(AsdTaskNode, field_30) == 0x30);
static_assert(offsetof(AsdTaskNode, payload_start) == 0x34);

struct AsdTaskList {
    AsdTaskNode* head; // +0x00
    AsdTaskNode* tail; // +0x04
    u32 count;         // +0x08
    u32 field_0c;      // +0x0C
};

static_assert(offsetof(AsdTaskList, head) == 0x00);
static_assert(offsetof(AsdTaskList, tail) == 0x04);
static_assert(offsetof(AsdTaskList, count) == 0x08);
static_assert(sizeof(AsdTaskList) == 0x10);

constexpr u32 kTaskListsAddr = 0x004C5830u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdWork_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C3B48u)(ptr, size);
}

} // namespace

extern "C" __attribute__((pcs("aapcs"))) void* h18_002861f8_candidate(
    void* arg0, void* arg1, void* arg2, f32 arg3, f32 arg4,
    u32 payload_size, u32 type, u16 priority, u32 init_payload) {
    const u32 block_size = payload_size + 0x34u;
    u8* const block = static_cast<u8*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, block_size, 1u));
    if (block == nullptr) {
        return nullptr;
    }

    auto* const node = reinterpret_cast<AsdTaskNode*>(block);
    node->type = static_cast<u8>(type);
    node->priority = priority;
    node->field_02 = 0u;
    node->field_04 = 0u;
    node->arg0 = arg0;
    node->arg1 = arg1;
    node->arg2 = arg2;
    node->arg3 = arg3;
    node->arg4 = arg4;
    node->prev = nullptr;
    node->next = nullptr;
    node->field_24 = 0u;
    node->field_28 = 0u;
    node->field_2c = 0u;
    node->field_30 = 0u;

    auto* const task_lists =
        reinterpret_cast<AsdTaskList*>(static_cast<std::uintptr_t>(kTaskListsAddr));
    AsdTaskList* const list = &task_lists[type];
    AsdTaskNode* const head = list->head;
    AsdTaskNode* const tail = list->tail;

    if (list->count == 0u) {
        list->head = node;
        list->tail = node;
    } else if (head->priority > node->priority) {
        AsdTaskNode* const previous = head->prev;
        node->prev = previous;
        node->next = head;
        if (previous != nullptr) {
            previous->next = node;
        }
        head->prev = node;
        list->head = node;
    } else if (tail != nullptr && tail->priority <= node->priority) {
        node->prev = tail;
        node->next = tail->next;
        tail->next = node;
        if (node->next != nullptr) {
            node->next->prev = node;
        }
        list->tail = node;
    } else {
        AsdTaskNode* current = list->head;
        while (current != nullptr && current->priority <= node->priority) {
            current = current->next;
        }
        if (current != nullptr) {
            AsdTaskNode* const previous = current->prev;
            node->prev = previous;
            node->next = current;
            if (previous != nullptr) {
                previous->next = node;
            }
            current->prev = node;
        }
    }

    ++list->count;

    u8* const payload = block + 0x34;
    if (init_payload != 0u) {
        AsdWork_Zero(payload, payload_size);
    }
    return payload;
}
