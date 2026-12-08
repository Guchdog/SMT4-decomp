#include "engine/runtime_blocks.h"

#include <cstdint>

extern "C" {
u32 func_003b03b0(const u8* data, u32* value, smt4::engine::ScriptCursor* cursor, u32 end);
void* func_003b01bc(void** allocator, u32 key, void* record);
void func_003af524(void* record, u32 key, void* channel_table);
void func_00397158(void* tree, void* node);
void func_00397208(void* slot);
u8* func_00397314(void* node);
u8* func_00397398(void* node);
void* func_003fca6c(void* out_pair, void* command_tree, void* entry);
u32 func_0022c198(u32 current, u32 requested);
void func_0022c1cc(void* node);
void func_0022c6f8(void* vector, u32 first, u32 last);
}

namespace {

using smt4::engine::ScriptCursor;
using smt4::engine::ScriptNode16;
using smt4::engine::ScriptNodeVector;
using smt4::engine::ScriptRuntimeState;

constexpr u32 kEventFailAddress = 0x0040FE80u;
constexpr u32 kEventAllocMessage = 0x0040FE40u;

struct ChildLinkNode {
    void* allocator;  // +0x00
    u8* variant;      // +0x04
    void* next;       // +0x08
    void* prev;       // +0x0C
};

struct ChildTreeEntry {
    u32 key;             // +0x00
    ChildLinkNode node;  // +0x04
};

struct KeyTreeNode {
    KeyTreeNode* left;    // +0x00
    KeyTreeNode* right;   // +0x04
    KeyTreeNode* parent;  // +0x08
    u8 color;             // +0x0C
    u8 pad_0d[3];         // +0x0D..+0x0F
    u32 key;              // +0x10
    ChildLinkNode link;   // +0x14..+0x23
};

static_assert(sizeof(ChildLinkNode) == 0x10, "ChildLinkNode size");
static_assert(sizeof(ChildTreeEntry) == 0x14, "ChildTreeEntry size");
static_assert(sizeof(KeyTreeNode) == 0x24, "KeyTreeNode size");

__attribute__((always_inline)) inline void* AllocCall(void* allocator, u32 size) {
    void** vtable = *reinterpret_cast<void***>(allocator);
    using AllocFn = void* (*)(void*, u32);
    return reinterpret_cast<AllocFn>(vtable[0])(allocator, size);
}

__attribute__((always_inline)) inline void FreeCall(void* allocator, void* ptr) {
    void** vtable = *reinterpret_cast<void***>(allocator);
    using FreeFn = void (*)(void*, void*);
    reinterpret_cast<FreeFn>(vtable[1])(allocator, ptr);
}

__attribute__((always_inline)) inline void LogAllocFail(void* allocator, u32 msg, u32 size) {
    void** vtable = *reinterpret_cast<void***>(allocator);
    using FailFn = void (*)(void*, u32, u32);
    reinterpret_cast<FailFn>(vtable[2])(allocator, msg, size);
}

__attribute__((always_inline)) inline void IntrusiveLinkDestroy(ChildLinkNode* p) {
    if (p->next == nullptr || p->next == p) {
        if (p->variant != nullptr) {
            void** vtable = *reinterpret_cast<void***>(p->variant);
            using DtorFn = void (*)(void*);
            reinterpret_cast<DtorFn>(vtable[0])(p->variant);
            FreeCall(p->allocator, p->variant);
        }
    } else {
        auto* next_node = static_cast<ChildLinkNode*>(p->next);
        auto* prev_node = static_cast<ChildLinkNode*>(p->prev);
        next_node->prev = prev_node;
        prev_node->next = next_node;
        p->next = nullptr;
        p->prev = nullptr;
    }
    p->variant = nullptr;
}

__attribute__((always_inline)) inline void IntrusiveLinkSwap(ChildLinkNode* a, ChildLinkNode* b) {
    ChildLinkNode temp{};
    temp.allocator = a->allocator;
    temp.variant = a->variant;
    temp.next = a->next;
    temp.prev = a->prev;
    if (a->prev != nullptr) {
        static_cast<ChildLinkNode*>(a->prev)->next = &temp;
    }
    a->prev = &temp;

    a->allocator = b->allocator;
    IntrusiveLinkDestroy(a);
    a->variant = b->variant;
    a->prev = b->prev;
    if (b->prev != nullptr) {
        static_cast<ChildLinkNode*>(b->prev)->next = a;
    }
    a->next = b;
    b->prev = a;

    b->allocator = temp.allocator;
    IntrusiveLinkDestroy(b);
    b->variant = temp.variant;
    b->prev = temp.prev;
    if (temp.prev != nullptr) {
        static_cast<ChildLinkNode*>(temp.prev)->next = b;
    }
    b->next = &temp;
    temp.prev = b;

    IntrusiveLinkDestroy(&temp);
}

KeyTreeNode* FindTreeKey(u8* tree, u32 key) {
    auto* header = reinterpret_cast<KeyTreeNode*>(tree + 0x08);
    auto* best = header;
    auto* node = *reinterpret_cast<KeyTreeNode**>(tree + 0x04);
    while (node != header) {
        if (node->key < key) {
            node = node->right;
        } else {
            best = node;
            node = node->left;
        }
    }
    if (best != header && best->key == key) {
        return best;
    }
    return nullptr;
}

u8* CommandTreeSuccessor(u8* node) {
    u8* right = *reinterpret_cast<u8**>(node + 0x0C);
    if (right != nullptr) {
        node = right;
        while (*reinterpret_cast<u8**>(node + 0x08) != nullptr) {
            node = *reinterpret_cast<u8**>(node + 0x08);
        }
        return node;
    }
    u8* parent = *reinterpret_cast<u8**>(node + 0x04);
    while (node == *reinterpret_cast<u8**>(parent + 0x0C)) {
        node = parent;
        parent = *reinterpret_cast<u8**>(parent + 0x04);
    }
    if (*reinterpret_cast<u8**>(node + 0x0C) != parent) {
        node = parent;
    }
    return node;
}

u32 CreateChildRecord(ScriptRuntimeState* state, u32 key, u8* parent_payload) {
    void* allocator = state->allocator;
    u8* record = static_cast<u8*>(AllocCall(allocator, 0x74u));
    if (record == nullptr) {
        return 0x44u;
    }

    *reinterpret_cast<void**>(record + 0x00) = allocator;
    *reinterpret_cast<void**>(record + 0x04) = allocator;
    for (u32 off = 0x08; off < 0x4C; off += 4) {
        *reinterpret_cast<u32*>(record + off) = 0;
    }
    const u32 list_head = static_cast<u32>(reinterpret_cast<std::uintptr_t>(record + 0x4C));
    *reinterpret_cast<u32*>(record + 0x4C) = list_head;
    *reinterpret_cast<u32*>(record + 0x50) = 0;
    *reinterpret_cast<u32*>(record + 0x54) = list_head;
    *reinterpret_cast<u32*>(record + 0x58) = list_head;
    *reinterpret_cast<void**>(record + 0x5C) = allocator;
    *reinterpret_cast<u32*>(record + 0x60) = 0;
    *reinterpret_cast<u32*>(record + 0x64) = 0;
    *reinterpret_cast<u32*>(record + 0x68) = 0;
    *reinterpret_cast<u32*>(record + 0x6C) = 0;
    *reinterpret_cast<u8*>(record + 0x70) = 1;

    const u32 parent_key = *reinterpret_cast<u32*>(parent_payload + 0x14);
    *reinterpret_cast<u32*>(record + 0x14) = parent_key;

    func_003af524(record, parent_key, state->channel_table);

    void* allocator_copy = allocator;
    u8* inserted = static_cast<u8*>(func_003b01bc(&allocator_copy, key, record));
    if (inserted == nullptr) {
        return 0x44u;
    }

    void** payload_vtable = *reinterpret_cast<void***>(inserted);
    using Slot6 = void (*)(void*, u8*);
    reinterpret_cast<Slot6>(payload_vtable[6])(inserted, parent_payload);
    using Slot4 = u32 (*)(void*);
    if (reinterpret_cast<Slot4>(payload_vtable[4])(inserted) != 0) {
        *reinterpret_cast<u32*>(inserted + 0x14) = *reinterpret_cast<u32*>(parent_payload + 0x14);
    }

#ifdef MUTANT_ZERO_TEMP_CREATE_CHILD
    u8 temp_a[0x30] = {};
    u8 temp_b[0x30] = {};
    u8 out_pair[8] = {};
    func_003fca6c(out_pair, state->command_tree, temp_b);
    func_0022c1cc(temp_b);
    func_0022c1cc(temp_a);
#else
    ChildLinkNode head{};
    ChildTreeEntry entry_a{};
    ChildTreeEntry entry_b{};
    u8 out_pair[8] = {};

    const u32 key_val = *reinterpret_cast<u32*>(parent_payload + 0x14);
    head.allocator = allocator;
    head.variant = inserted;
    head.next = &entry_b.node;
    head.prev = &entry_a.node;

    entry_a.key = key_val;
    entry_a.node.allocator = allocator;
    entry_a.node.variant = inserted;
    entry_a.node.next = &head;
    entry_a.node.prev = &entry_b.node;

    entry_b.key = key_val;
    entry_b.node.allocator = allocator;
    entry_b.node.variant = inserted;
    entry_b.node.next = &entry_a.node;
    entry_b.node.prev = &head;

    func_003fca6c(out_pair, state->command_tree, &entry_b);
    func_0022c1cc(&entry_b.node);
    func_0022c1cc(&entry_a.node);
    func_0022c1cc(&head);
#endif
    return 0;
}

u32 AppendNode(ScriptRuntimeState* state, u8* source) {
    ScriptNodeVector& vec = state->nodes;
    ScriptNode16* dest = nullptr;
    if (vec.capacity >= vec.size + 1) {
        dest = vec.begin + vec.size;
        func_0022c6f8(&vec, vec.size, vec.size);
        vec.size += 1;
    } else {
        const u32 new_capacity = func_0022c198(vec.capacity, vec.size + 1);
        void* allocator = vec.owner;
        u8* storage = static_cast<u8*>(AllocCall(allocator, new_capacity * 0x10u));
        if (storage == nullptr) {
            LogAllocFail(allocator, kEventAllocMessage, new_capacity * 0x10u);
            FreeCall(allocator, nullptr);
            return 0x44u;
        }
        auto* fresh = reinterpret_cast<ScriptNode16*>(storage);
        for (u32 i = 0; i < vec.size; ++i) {
            fresh[i] = vec.begin[i];
        }
        dest = fresh + vec.size;

        ScriptNodeVector old_vec = vec;
        vec.begin = fresh;
        vec.capacity = new_capacity;
        vec.size += 1;
        func_0022c6f8(&old_vec, 0, old_vec.size);
        FreeCall(old_vec.owner, old_vec.begin);
    }

    auto* links = reinterpret_cast<u32*>(source);
    dest->link_00 = links[0];
    dest->link_04 = links[1];
    dest->link_0c = links[3];
    auto* tail = reinterpret_cast<u8*>(static_cast<std::uintptr_t>(dest->link_0c));
    *reinterpret_cast<u32*>(tail + 0x08) = static_cast<u32>(reinterpret_cast<std::uintptr_t>(dest));
    dest->link_08 = static_cast<u32>(reinterpret_cast<std::uintptr_t>(source));
    links[3] = static_cast<u32>(reinterpret_cast<std::uintptr_t>(dest));
    return 0;
}

void EraseAndRebalanceKeyTreeNode(u8* tree, KeyTreeNode* node) {
    auto* header = reinterpret_cast<KeyTreeNode*>(tree + 0x08);
    KeyTreeNode* next_node = reinterpret_cast<KeyTreeNode*>(func_00397314(node));
    KeyTreeNode* fixup = nullptr;

    if (node->left == header || node->right == header) {
        if (*reinterpret_cast<KeyTreeNode**>(tree + 0x18) == node) {
            *reinterpret_cast<KeyTreeNode**>(tree + 0x18) = next_node;
        }
        if (*reinterpret_cast<KeyTreeNode**>(tree + 0x1C) == node) {
            *reinterpret_cast<KeyTreeNode**>(tree + 0x1C) =
                reinterpret_cast<KeyTreeNode*>(func_00397398(node));
        }

        KeyTreeNode* parent = node->parent;
        KeyTreeNode** parent_slot = nullptr;
        if (parent == header) {
            parent_slot = reinterpret_cast<KeyTreeNode**>(tree + 0x04);
        } else if (parent->left == node) {
            parent_slot = &parent->left;
        } else {
            parent_slot = &parent->right;
        }

        KeyTreeNode* child = (node->left != header) ? node->left : node->right;
        *parent_slot = child;
        child->parent = parent;

        fixup = *parent_slot;
        if (fixup == header) {
            fixup = node->parent;
        }
        void** tree_vtable = *reinterpret_cast<void***>(tree);
        using TreeFreeFn = void (*)(void*, void*);
        reinterpret_cast<TreeFreeFn>(tree_vtable[0])(tree, node);
    } else {
        KeyTreeNode** pred_slot = &node->left;
        KeyTreeNode* pred = node->left;
        while (pred->right != header) {
            pred_slot = &pred->right;
            pred = pred->right;
        }

        const u32 tmp_key = node->key;
        node->key = pred->key;
        pred->key = tmp_key;
        IntrusiveLinkSwap(&node->link, &pred->link);

        KeyTreeNode* pred_left = pred->left;
        pred_left->parent = pred->parent;
        *pred_slot = pred_left;

        fixup = pred_left;
        if (fixup == header) {
            fixup = pred->parent;
        }
        void** tree_vtable = *reinterpret_cast<void***>(tree);
        using TreeFreeFn = void (*)(void*, void*);
        reinterpret_cast<TreeFreeFn>(tree_vtable[0])(tree, pred);
    }

    *reinterpret_cast<u32*>(tree + 0x20) -= 1u;
    *reinterpret_cast<KeyTreeNode**>(tree + 0x10) = *reinterpret_cast<KeyTreeNode**>(tree + 0x04);

    while (fixup != header) {
        KeyTreeNode* parent = fixup->parent;
        if (parent == header) {
            break;
        }
        KeyTreeNode** slot = (parent->left == fixup) ? &parent->left : &parent->right;
        func_00397208(slot);
        fixup = parent;
    }
    func_00397208(tree + 0x04);
    *reinterpret_cast<KeyTreeNode**>(tree + 0x10) = *reinterpret_cast<KeyTreeNode**>(tree + 0x04);
}

void ResetFailureOutputs(ScriptRuntimeState* state) {
    state->output_words[0] = 0;
    state->output_words[1] = 0;
    state->output_words[2] = 0;
    state->output_words[3] = 0;
    state->output_1478 = 0x40u;
    state->output_147c = 0x10000u;
    state->output_1487 = 0;
    state->output_1489 = 0;
}

}  // namespace

extern "C" u32 h18_003b11a8_candidate(void* raw_state, u32 index, void* raw_cursor, u32 end) {
    auto* state = static_cast<ScriptRuntimeState*>(raw_state);
    auto* cursor = static_cast<ScriptCursor*>(raw_cursor);

    u32 key = 0;
    u32 value = 0;

    if (func_003b03b0(reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(cursor->position)) + index,
                      &key, cursor, end) == 0) {
        ResetFailureOutputs(state);
        return 0x43u;
    }

    if (func_003b03b0(reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(cursor->position)) + index,
                      &value, cursor, end) == 0) {
        ResetFailureOutputs(state);
        return 0x43u;
    }

    if (key == 0) {
        cursor->position += value;
        return 0x100u;
    }

    u8* const tree = state->key_tree;
    KeyTreeNode* node = FindTreeKey(tree, key);
    void* variant = nullptr;

    if (node != nullptr) {
        variant = node->link.variant;
    } else {
        void* allocator_copy = state->allocator;
        variant = func_003b01bc(&allocator_copy, key, nullptr);
        if (variant == nullptr) {
            return 0x44u;
        }

        void* tree_alloc = *reinterpret_cast<void**>(tree + 0x24);
        node = static_cast<KeyTreeNode*>(AllocCall(tree_alloc, 0x24u));
        if (node == nullptr) {
            LogAllocFail(tree_alloc, kEventAllocMessage, 0x24u);
            void** var_vtable = *reinterpret_cast<void***>(variant);
            using DtorFn = void (*)(void*);
            reinterpret_cast<DtorFn>(var_vtable[0])(variant);
            FreeCall(state->allocator, variant);
            return 0x44u;
        }

        auto* header = reinterpret_cast<KeyTreeNode*>(tree + 0x08);
        KeyTreeNode* walk = *reinterpret_cast<KeyTreeNode**>(tree + 0x04);
        KeyTreeNode* parent = header;
        KeyTreeNode** insert_slot = reinterpret_cast<KeyTreeNode**>(tree + 0x04);
        while (walk != header) {
            parent = walk;
            if (walk->key < key) {
                insert_slot = &walk->right;
                walk = walk->right;
            } else {
                insert_slot = &walk->left;
                walk = walk->left;
            }
        }

        node->key = key;
        node->link.allocator = state->allocator;
        node->link.variant = static_cast<u8*>(variant);
        node->link.next = nullptr;
        node->link.prev = nullptr;
        node->parent = parent;
        node->left = header;
        node->right = header;
        node->color = 1;
        *insert_slot = node;
        func_00397158(tree, node);
    }

    if (*reinterpret_cast<u32*>(static_cast<u8*>(variant) + 0x08) != value) {
        ResetFailureOutputs(state);
#ifdef MUTANT_WRONG_ERROR_CODE
        return 0x43u;
#else
        return 0x45u;
#endif
    }

    void** vtable = *reinterpret_cast<void***>(variant);
    using Slot3 = u32 (*)(void*, u32);
    if (reinterpret_cast<Slot3>(vtable[3])(variant, cursor->position + index) == 0) {
        ResetFailureOutputs(state);
#ifdef MUTANT_WRONG_ERROR_CODE
        return 0x43u;
#else
        return 0x45u;
#endif
    }

    using Slot4 = u32 (*)(void*);
    if (reinterpret_cast<Slot4>(vtable[4])(variant) == 0) {
        if (AppendNode(state, reinterpret_cast<u8*>(&node->link)) == 0x44u) {
            return 0x44u;
        }
#ifndef MUTANT_SKIP_RBTREE_ERASE
        EraseAndRebalanceKeyTreeNode(tree, node);
#endif
    } else {
        u8* const command_tree = state->command_tree;
        u8* const sentinel = *reinterpret_cast<u8**>(command_tree + 0x14);
        const u32 payload_key = *reinterpret_cast<u32*>(static_cast<u8*>(variant) + 0x14);

        u8* lower = sentinel;
        u8* walk = *reinterpret_cast<u8**>(sentinel + 0x04);
        while (walk != nullptr) {
            if (*reinterpret_cast<u32*>(walk + 0x10) < payload_key) {
                walk = *reinterpret_cast<u8**>(walk + 0x0C);
            } else {
                lower = walk;
                walk = *reinterpret_cast<u8**>(walk + 0x08);
            }
        }

        u8* header = sentinel;
        walk = *reinterpret_cast<u8**>(sentinel + 0x04);
        while (walk != nullptr) {
            if (payload_key < *reinterpret_cast<u32*>(walk + 0x10)) {
                header = walk;
                walk = *reinterpret_cast<u8**>(walk + 0x08);
            } else {
                walk = *reinterpret_cast<u8**>(walk + 0x0C);
            }
        }

        if (lower == sentinel) {
            if (CreateChildRecord(state, key, static_cast<u8*>(variant)) == 0x44u) {
                return 0x44u;
            }
        } else {
            for (u8* it = lower; it != header; it = CommandTreeSuccessor(it)) {
                u8* payload = *reinterpret_cast<u8**>(it + 0x18);
                u8* child = *reinterpret_cast<u8**>(payload + 0x10);
                if (*reinterpret_cast<u8*>(child + 0x70) != 0) {
                    if (state->callback_1480 != nullptr) {
                        state->callback_1480(kEventFailAddress, payload_key);
                    }
                    return 0x53u;
                }
            }

            bool matched_any = false;
            for (u8* it = lower; it != header; it = CommandTreeSuccessor(it)) {
                u8* payload = *reinterpret_cast<u8**>(it + 0x18);
                if (*reinterpret_cast<u32*>(payload + 0x04) !=
                    *reinterpret_cast<u32*>(static_cast<u8*>(variant) + 0x04)) {
                    continue;
                }
                void** payload_vtable = *reinterpret_cast<void***>(payload);
                using Slot5 = u8* (*)(void*, void*);
                u8* matched = reinterpret_cast<Slot5>(payload_vtable[5])(payload, variant);
                if (matched != nullptr) {
                    u8* child = *reinterpret_cast<u8**>(matched + 0x10);
                    *reinterpret_cast<u8*>(child + 0x70) = 1;
                    matched_any = true;
                    break;
                }
            }

            if (!matched_any) {
                if (CreateChildRecord(state, key, static_cast<u8*>(variant)) == 0x44u) {
                    return 0x44u;
                }
            }
        }
    }

    cursor->position += value;
    if (cursor->position <= end) {
        return 0u;
    }

    ResetFailureOutputs(state);
    return 0x43u;
}
