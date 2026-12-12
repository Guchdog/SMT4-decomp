#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdProcessPool {
    void* buckets;       // +0x00
    u32 bucket_count;    // +0x04
    u32 field_08;        // +0x08
    u32 process_count;   // +0x0C
    u32 field_10;        // +0x10
    u32 next_id;         // +0x14
    u8 id_table[0x200];  // +0x18 (0x004E3D0C)
};

static_assert(offsetof(AsdProcessPool, buckets) == 0x00);
static_assert(offsetof(AsdProcessPool, bucket_count) == 0x04);
static_assert(offsetof(AsdProcessPool, process_count) == 0x0C);
static_assert(offsetof(AsdProcessPool, next_id) == 0x14);
static_assert(offsetof(AsdProcessPool, id_table) == 0x18);
static_assert(sizeof(AsdProcessPool) == 0x218);

constexpr u32 kProcessPoolAddr = 0x004E3CF4u;

inline void AsdMem_FillBytes(void* dst, u32 size, u8 val) {
    reinterpret_cast<void (*)(void*, u32, u8)>(0x002C4450u)(dst, size, val);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

} // namespace

extern "C" void* h18_00102e80_candidate(u32 count) {
    auto* const pool =
        reinterpret_cast<AsdProcessPool*>(static_cast<std::uintptr_t>(kProcessPoolAddr));

    AsdMem_FillBytes(pool->id_table, sizeof(pool->id_table), 1u);
    pool->bucket_count = count;

    void* const buckets = AsdMem_Alloc(0x100u, 0x100u, 0u, count * 8u, 1u);
    pool->buckets = buckets;
    pool->next_id = 1u;
    return buckets;
}
