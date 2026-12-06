#include "engine/event_runtime.h"

namespace smt4::engine {
namespace {

constexpr u32 kEventResourceTableAddress = 0x00420D30u;
constexpr u32 kVectorInlineCapacity = 0x40000000u;
constexpr u32 kVectorCapacityMask = 0xC0000000u;

using EventAllocFn = void* (*)(void* owner, u32 size, u32 align);
using EventReleaseFn = void (*)(void* owner, void* block);

void* OwnerAllocate(void* owner, u32 size, u32 align) {
    void** vtable = *reinterpret_cast<void***>(owner);
    return reinterpret_cast<EventAllocFn>(vtable[2])(owner, size, align);
}

void OwnerRelease(void* owner, void* block) {
    if (owner == nullptr || block == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(owner);
    reinterpret_cast<EventReleaseFn>(vtable[3])(owner, block);
}

AsdPtrVector CreateArray(void* owner, u32 count, bool mutate_unmasked_capacity) {
    AsdPtrVector vec{};
    vec.ctx = owner;
    vec.capacity = mutate_unmasked_capacity ? count : (count & ~kVectorCapacityMask);
    if (count != 0) {
        void** block = static_cast<void**>(OwnerAllocate(owner, count * 4u, 0x20u));
        vec.begin = block;
        vec.end = block;
    }
    return vec;
}

constexpr u32 kReleaseOrder[15] = {
    14, 13, 12, 11, 5, 4, 10, 9, 8, 7, 6, 3, 2, 1, 0,
};

void ReleaseArrays(AsdPtrVector* arrays, bool mutate_forward_release) {
    if (mutate_forward_release) {
        for (u32 slot = 0; slot < 15; ++slot) {
            AsdPtrVector& array = arrays[slot];
            if (array.ctx != nullptr && array.begin != nullptr) {
                OwnerRelease(array.ctx, array.begin);
            }
        }
        return;
    }
    for (u32 slot : kReleaseOrder) {
        AsdPtrVector& array = arrays[slot];
        if (array.ctx != nullptr && array.begin != nullptr) {
            OwnerRelease(array.ctx, array.begin);
        }
    }
}

__attribute__((always_inline)) inline void* run_event_resource_table_ctor(
    const void* raw_counts,
    void* owner,
    bool mutate_wrong_order,
    bool mutate_unmasked_capacity,
    bool mutate_forward_release,
    bool mutate_ignore_active_gate) {
    const auto* counts = static_cast<const EventResourceCounts*>(raw_counts);

    AsdPtrVector arrays[15];
    for (u32 i = 0; i < 15; ++i) {
        arrays[i].ctx = owner;
        arrays[i].begin = nullptr;
        arrays[i].end = nullptr;
        arrays[i].capacity = kVectorInlineCapacity;
    }

    if (mutate_ignore_active_gate || counts->active != 0) {
        arrays[0] = CreateArray(owner, counts->count_04, mutate_unmasked_capacity);
        arrays[1] = CreateArray(owner, counts->count_08, mutate_unmasked_capacity);
        arrays[2] = CreateArray(owner, counts->count_0c, mutate_unmasked_capacity);
        arrays[3] = CreateArray(owner, counts->count_10, mutate_unmasked_capacity);
        if (mutate_wrong_order) {
            arrays[4] = CreateArray(owner, counts->count_14, mutate_unmasked_capacity);
            arrays[5] = CreateArray(owner, counts->count_2c, mutate_unmasked_capacity);
            arrays[6] = CreateArray(owner, counts->count_18, mutate_unmasked_capacity);
            arrays[7] = CreateArray(owner, counts->count_1c, mutate_unmasked_capacity);
            arrays[8] = CreateArray(owner, counts->count_20, mutate_unmasked_capacity);
            arrays[9] = CreateArray(owner, counts->count_24, mutate_unmasked_capacity);
            arrays[10] = CreateArray(owner, counts->count_28, mutate_unmasked_capacity);
        } else {
            arrays[6] = CreateArray(owner, counts->count_18, mutate_unmasked_capacity);
            arrays[7] = CreateArray(owner, counts->count_1c, mutate_unmasked_capacity);
            arrays[8] = CreateArray(owner, counts->count_20, mutate_unmasked_capacity);
            arrays[9] = CreateArray(owner, counts->count_24, mutate_unmasked_capacity);
            arrays[10] = CreateArray(owner, counts->count_28, mutate_unmasked_capacity);
            arrays[4] = CreateArray(owner, counts->count_14, mutate_unmasked_capacity);
            arrays[5] = CreateArray(owner, counts->count_2c, mutate_unmasked_capacity);
        }
        arrays[11] = CreateArray(owner, counts->count_30, mutate_unmasked_capacity);
        arrays[12] = CreateArray(owner, counts->count_34, mutate_unmasked_capacity);
        arrays[13] = CreateArray(owner, counts->count_38, mutate_unmasked_capacity);
        arrays[14] = CreateArray(owner, counts->count_3c, mutate_unmasked_capacity);
    }

    void* storage = OwnerAllocate(owner, sizeof(EventResourceTable), 4u);
    if (storage == nullptr) {
        ReleaseArrays(arrays, mutate_forward_release);
        return nullptr;
    }

    auto* table = static_cast<EventResourceTable*>(storage);
    table->vtable = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(kEventResourceTableAddress));
    table->owner = owner;

    for (u32 i = 0; i < 15; ++i) {
        table->arrays[i] = arrays[i];
        arrays[i].begin = nullptr;
        arrays[i].end = nullptr;
        arrays[i].capacity &= kVectorCapacityMask;
    }

    return table;
}

} // namespace

} // namespace smt4::engine

extern "C" {

void* h18_0011d9fc_candidate(const void* counts, void* owner) {
    return smt4::engine::run_event_resource_table_ctor(
        counts, owner, false, false, false, false);
}

void* h18_0011d9fc_mutant_wrong_array_order(const void* counts, void* owner) {
    return smt4::engine::run_event_resource_table_ctor(
        counts, owner, true, false, false, false);
}

void* h18_0011d9fc_mutant_unmasked_capacity(const void* counts, void* owner) {
    return smt4::engine::run_event_resource_table_ctor(
        counts, owner, false, true, false, false);
}

void* h18_0011d9fc_mutant_forward_release_on_fail(const void* counts, void* owner) {
    return smt4::engine::run_event_resource_table_ctor(
        counts, owner, false, false, true, false);
}

void* h18_0011d9fc_mutant_ignore_active_gate(const void* counts, void* owner) {
    return smt4::engine::run_event_resource_table_ctor(
        counts, owner, false, false, false, true);
}

} // extern "C"
