#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAddrStrlen = 0x002C3290u;
constexpr u32 kAddrStrncmp = 0x002B45F8u;

using FnStrlen = u32 (*)(const char* s);
using FnStrncmp = s32 (*)(const char* a, const char* b, u32 n);

struct ArchiveItem {
    u32 name_off; // +0x00
    u32 range;    // +0x04 (bits 0..7 = start_id, bits 16..23 = end_id)
};
static_assert(sizeof(ArchiveItem) == 8u, "ArchiveItem size");

struct ArchiveEntry {
    u8 pad_00[0x30];    // +0x00..+0x2F
    u32 items_off;      // +0x30
    u32 count;          // +0x34
    u32 strings_off;    // +0x38
};
static_assert(offsetof(ArchiveEntry, items_off) == 0x30u, "items_off offset");
static_assert(offsetof(ArchiveEntry, count) == 0x34u, "count offset");
static_assert(offsetof(ArchiveEntry, strings_off) == 0x38u, "strings_off offset");

struct ArchiveTable {
    u32 default_idx;               // +0x00
    u32 alt_idx;                   // +0x04
    u32 pad_08;                    // +0x08
    const ArchiveEntry* entries[]; // +0x0C
};
static_assert(offsetof(ArchiveTable, default_idx) == 0x00u, "default_idx offset");
static_assert(offsetof(ArchiveTable, alt_idx) == 0x04u, "alt_idx offset");
static_assert(offsetof(ArchiveTable, entries) == 0x0Cu, "entries offset");

struct LookupResult {
    u8 kind;                  // +0x00
    u8 expected_bank;         // +0x01
    u8 start_id;              // +0x02
    u8 end_id;                // +0x03
    const char* matched_name; // +0x04
};
static_assert(offsetof(LookupResult, kind) == 0x00u, "kind offset");
static_assert(offsetof(LookupResult, expected_bank) == 0x01u, "expected_bank offset");
static_assert(offsetof(LookupResult, start_id) == 0x02u, "start_id offset");
static_assert(offsetof(LookupResult, end_id) == 0x03u, "end_id offset");
static_assert(offsetof(LookupResult, matched_name) == 0x04u, "matched_name offset");

} // namespace

extern "C" u32 h18_002c15d8_candidate(
    const ArchiveTable* table, LookupResult* out, const char* query) {
    const u32 idx = (out->kind == 1u) ? table->alt_idx : table->default_idx;
    const auto* const entry = table->entries[idx];
    const auto* const base = reinterpret_cast<const u8*>(entry);
    const auto* const items = reinterpret_cast<const ArchiveItem*>(base + entry->items_off);
    const char* const strings = reinterpret_cast<const char*>(base + entry->strings_off);

    const u32 len = reinterpret_cast<FnStrlen>(kAddrStrlen)(query);
    const u32 count = entry->count;
    for (u32 i = 0u; i < count; ++i) {
        const char* const name = strings + items[i].name_off;
        if (reinterpret_cast<FnStrncmp>(kAddrStrncmp)(query, name, len) != 0) {
            continue;
        }
        const char term = name[len];
        if (term != '\0' && term != '.') {
            continue;
        }

        out->matched_name = name;
        const u8 start = static_cast<u8>(items[i].range & 0xFFu);
        const u8 end = static_cast<u8>((items[i].range >> 16) & 0xFFu);
        out->start_id = start;
        out->end_id = end;

        if (start >= 0x88u) {
            return 0u;
        }
        if (start >= 0x78u) {
            out->start_id = static_cast<u8>(start - 0x78u);
            out->end_id = static_cast<u8>(end - 0x78u);
            return (out->expected_bank == 4u) ? 1u : 0u;
        }
        if (start >= 0x70u) {
            out->start_id = static_cast<u8>(start - 0x70u);
            out->end_id = static_cast<u8>(end - 0x70u);
            return (out->expected_bank == 3u) ? 1u : 0u;
        }
        if (start >= 0x10u) {
            out->start_id = static_cast<u8>(start - 0x10u);
            out->end_id = static_cast<u8>(end - 0x10u);
            return (out->expected_bank == 2u) ? 1u : 0u;
        }
        return (out->expected_bank == 1u) ? 1u : 0u;
    }

    return 0u;
}
