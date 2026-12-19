#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using s8 = std::int8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAddrStrcmp = 0x002AA7F4u;
using FnStrcmp = s32 (*)(const char* a, const char* b);

struct PatriciaNode {
    u32 bit_index;    // +0x00
    u16 left_idx;     // +0x04
    u16 right_idx;    // +0x06
    u32 name_rel_off; // +0x08 (offset relative to &this->name_rel_off)
    u32 payload;      // +0x0C
};
static_assert(sizeof(PatriciaNode) == 0x10u, "PatriciaNode size");
static_assert(offsetof(PatriciaNode, left_idx) == 0x04u, "left_idx offset");
static_assert(offsetof(PatriciaNode, right_idx) == 0x06u, "right_idx offset");
static_assert(offsetof(PatriciaNode, name_rel_off) == 0x08u, "name_rel_off offset");

struct PatriciaHeader {
    u8 pad_00[0x0C]; // +0x00..+0x0B
    u32 root_ref;    // +0x0C (also node[0].bit_index)
    u16 root_idx;    // +0x10
    u16 pad_12;      // +0x12
};
static_assert(offsetof(PatriciaHeader, root_ref) == 0x0Cu, "root_ref offset");
static_assert(offsetof(PatriciaHeader, root_idx) == 0x10u, "root_idx offset");

struct PatriciaTree {
    const PatriciaHeader* header; // +0x00
};

} // namespace

extern "C" const PatriciaNode* h18_002c31e8_candidate(
    const PatriciaTree* tree, const char* key, u32 key_len) {
    const auto* const hdr = tree->header;
    const auto* const nodes =
        reinterpret_cast<const PatriciaNode*>(reinterpret_cast<const u8*>(hdr) + 0x0Cu);

    const PatriciaNode* node = &nodes[hdr->root_idx];
    u32 prev_bit = hdr->root_ref;
    while (prev_bit > node->bit_index) {
        prev_bit = node->bit_index;
        const u32 byte_idx = prev_bit >> 3;
        const u32 bit_pos = prev_bit & 7u;
        const bool go_right =
            (byte_idx < key_len) && (((static_cast<s32>(static_cast<s8>(key[byte_idx])) >> bit_pos) & 1) != 0);
        const u16 next_idx = go_right ? node->right_idx : node->left_idx;
        node = &nodes[next_idx];
    }

    if (node->name_rel_off != 0u) {
        const char* const name =
            reinterpret_cast<const char*>(&node->name_rel_off) + node->name_rel_off;
        if (reinterpret_cast<FnStrcmp>(kAddrStrcmp)(key, name) == 0) {
            return node;
        }
    }
    return nullptr;
}
