#include "types.h"

namespace {

constexpr u32 kCampLayoutRootPtrAddr = 0x0043DA90u;
constexpr u32 kGetStreamFnAddr = 0x002A0FACu;
constexpr u32 kGetCountFnAddr = 0x0029F0F4u;
constexpr u32 kQsortThumbEntryAddr = 0x002B7F0Bu;

inline u8* ReadCampLayoutRoot() {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(kCampLayoutRootPtrAddr));
}

inline u8* Camp_GetLayoutStream() {
    return reinterpret_cast<u8* (*)()>(static_cast<std::uintptr_t>(kGetStreamFnAddr))();
}

inline u32 Camp_GetSlotCount(void* slot) {
    return reinterpret_cast<u32 (*)(void*)>(static_cast<std::uintptr_t>(kGetCountFnAddr))(slot);
}

inline void qsort_thumb(void* base, u32 count, u32 size, u32 comparator_addr) {
    // 0x002B7F0A is a Thumb entry (with count > 10 -> 0x002B7D0C); bit 0 selects Thumb via BLX.
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(
        static_cast<std::uintptr_t>(kQsortThumbEntryAddr))(base, count, size, comparator_addr);
}

struct CampRule {
    u8 opcode;
    u32 variant0;
    u32 variant1;
};

template <std::size_t N>
void DispatchRuleFromSource(const CampRule (&rules)[N], const u8* cursor, void* dest, void* source,
                            u32 elem_size) {
    const u8 raw = *cursor;
    const u8 op = static_cast<u8>(raw & 0x7Fu);
    for (std::size_t i = 0; i < N; ++i) {
        if (rules[i].opcode == op) {
            const u32 count = Camp_GetSlotCount(source);
            const u32 comparator = (raw & 0x80u) ? rules[i].variant1 : rules[i].variant0;
            qsort_thumb(dest, count, elem_size, comparator);
            return;
        }
    }
}

template <std::size_t N>
void DispatchRuleWithCount(const CampRule (&rules)[N], const u8* cursor, void* dest, u32 count,
                           u32 elem_size) {
    const u8 raw = *cursor;
    const u8 op = static_cast<u8>(raw & 0x7Fu);
    for (std::size_t i = 0; i < N; ++i) {
        if (rules[i].opcode == op) {
            const u32 comparator = (raw & 0x80u) ? rules[i].variant1 : rules[i].variant0;
            qsort_thumb(dest, count, elem_size, comparator);
            return;
        }
    }
}

}  // namespace

extern "C" void h18_002831f0_candidate(u32 layout_opcode) {
    u8* gpu = ReadCampLayoutRoot();
    u8* stream = Camp_GetLayoutStream();

    switch (layout_opcode) {
    case 9: {
        static constexpr CampRule kRules[] = {
            {0x0Bu, 0x0025779Cu, 0x00249950u},
            {0x20u, 0x0021910Cu, 0x002F26F4u},
            {0x0Du, 0x001F5E38u, 0x002DC6C4u},
            {0x0Fu, 0x002C6CA4u, 0x002F80E4u},
            {0x11u, 0x00218FE8u, 0x002F25D0u},
            {0x03u, 0x0021904Cu, 0x002F2634u},
        };
        DispatchRuleFromSource(kRules, stream + 1, gpu + 0x0E3Cu, gpu + 0x1DCu, 8u);
        return;
    }
    case 10: {
        void* count_slot = gpu + 0x240u;
        void* dest = gpu + 0x1DB4u;
        u32 nonzero = 0;
        s32 count = static_cast<s32>(Camp_GetSlotCount(count_slot));
        for (s32 i = 0; count > i; ++i) {
            const u16 value = *reinterpret_cast<const u16*>(gpu + 0x1DB4u + static_cast<u32>(i) * 2u);
            if (value != 0u) {
                nonzero += 1u;
            }
            count = static_cast<s32>(Camp_GetSlotCount(count_slot));
        }
        static constexpr CampRule kRules[] = {
            {0x0Bu, 0x002E4684u, 0x003132B0u},
            {0x0Eu, 0x002DCC78u, 0x0030BE4Cu},
            {0x0Fu, 0x002E446Cu, 0x003131E8u},
            {0x11u, 0x002DC52Cu, 0x0030BCB4u},
            {0x03u, 0x002DC5CCu, 0x0030BD54u},
        };
        DispatchRuleWithCount(kRules, stream + 2, dest, nonzero, 2u);
        return;
    }
    case 11: {
        static constexpr CampRule kRules[] = {
            {0x0Cu, 0x00219540u, 0x002F284Cu},
            {0x10u, 0x00206F30u, 0x002E49ECu},
            {0x03u, 0x00206F7Cu, 0x002E4A38u},
        };
        DispatchRuleFromSource(kRules, stream + 3, gpu + 0x147Cu, gpu + 0x0B0u, 2u);
        return;
    }
    case 13: {
        static constexpr CampRule kRules[] = {
            {0x21u, 0x002E4968u, 0x0031339Cu},
            {0x10u, 0x002E491Cu, 0x00313350u},
            {0x03u, 0x002E4998u, 0x003133C8u},
        };
        DispatchRuleFromSource(kRules, stream + 4, gpu + 0x1CC4u, gpu + 0x178u, 2u);
        return;
    }
    case 17:
    case 18: {
        void* dest = (layout_opcode == 17u) ? (gpu + 0x1E7Cu) : (gpu + 0x1F6Cu);
        void* source = (layout_opcode == 17u) ? (gpu + 0x2A4u) : (gpu + 0x308u);
        const u8* cursor = (layout_opcode == 17u) ? (stream + 5) : (stream + 6);
        static constexpr CampRule kRules[] = {
            {0x06u, 0x00206DCCu, 0x002E47B8u},
            {0x11u, 0x002E4764u, 0x003132FCu},
            {0x12u, 0x002DCCD0u, 0x0030BEA4u},
            {0x03u, 0x002193E0u, 0x002F27A0u},
        };
        DispatchRuleFromSource(kRules, cursor, dest, source, 2u);
        return;
    }
    case 19: {
        static constexpr CampRule kRules[] = {
            {0x06u, 0x00206DCCu, 0x002E47B8u},
            {0x1Fu, 0x00219434u, 0x002F27F4u},
            {0x13u, 0x00206D38u, 0x002E46D0u},
            {0x03u, 0x002193E0u, 0x002F27A0u},
        };
        DispatchRuleFromSource(kRules, stream + 7, gpu + 0x205Cu, gpu + 0x36Cu, 2u);
        return;
    }
    case 20:
    case 21:
    case 22: {
        void* dest = nullptr;
        void* source = nullptr;
        const u8* cursor = nullptr;
        if (layout_opcode == 20u) {
            dest = gpu + 0x20C0u;
            source = gpu + 0x3D0u;
            cursor = stream + 8;
        } else if (layout_opcode == 21u) {
            dest = gpu + 0x21B0u;
            source = gpu + 0x434u;
            cursor = stream + 9;
        } else {
            dest = gpu + 0x22A0u;
            source = gpu + 0x498u;
            cursor = stream + 10;
        }
        static constexpr CampRule kRules[] = {
            {0x04u, 0x001F6384u, 0x002DCE58u},
            {0x24u, 0x00206EF0u, 0x002E48DCu},
            {0x25u, 0x00206E30u, 0x002E481Cu},
            {0x26u, 0x00206EB0u, 0x002E489Cu},
            {0x27u, 0x00206D8Cu, 0x002E4724u},
            {0x28u, 0x00206E70u, 0x002E485Cu},
            {0x03u, 0x002193E0u, 0x002F27A0u},
            {0x32u, 0x002DCD68u, 0x0030BF38u},
        };
        DispatchRuleFromSource(kRules, cursor, dest, source, 2u);
        return;
    }
    case 23: {
        static constexpr CampRule kRules[] = {
            {0x33u, 0x002DCD38u, 0x0030BF0Cu},
            {0x03u, 0x002193E0u, 0x002F27A0u},
        };
        DispatchRuleFromSource(kRules, stream + 11, gpu + 0x2390u, gpu + 0x4FCu, 2u);
        return;
    }
    case 12:
    case 14:
    case 15:
    case 16:
    default:
        return;
    }
}
