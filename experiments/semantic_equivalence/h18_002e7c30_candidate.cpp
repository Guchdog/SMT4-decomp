#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffParticleBehavior {
    u8 pad_00[0x08];   // +0x00..+0x08
    u32 element_count; // +0x08
};
static_assert(offsetof(EffParticleBehavior, element_count) == 0x08);

struct EffParticle {
    u8 pad_00[0x0C];               // +0x00..+0x0C
    u16 type;                      // +0x0C
    u8 pad_0e[0x26];               // +0x0E..+0x34
    void** particles;              // +0x34
    void* particle_alloc;          // +0x38
    void** parts;                  // +0x3C
    void* part_alloc;              // +0x40
    void* p2a;                     // +0x44
    void* tlp;                     // +0x48
    EffParticleBehavior* behavior; // +0x4C
    u8 pad_50[0x04];               // +0x50..+0x54
    u32 width;                     // +0x54
    u32 height;                    // +0x58
};
static_assert(offsetof(EffParticle, type) == 0x0C);
static_assert(offsetof(EffParticle, particles) == 0x34);
static_assert(offsetof(EffParticle, particle_alloc) == 0x38);
static_assert(offsetof(EffParticle, parts) == 0x3C);
static_assert(offsetof(EffParticle, part_alloc) == 0x40);
static_assert(offsetof(EffParticle, p2a) == 0x44);
static_assert(offsetof(EffParticle, tlp) == 0x48);
static_assert(offsetof(EffParticle, behavior) == 0x4C);
static_assert(offsetof(EffParticle, width) == 0x54);
static_assert(offsetof(EffParticle, height) == 0x58);
static_assert(sizeof(EffParticle) == 0x5C);

inline void Ui_FreeP2A(void* p2a) {
    reinterpret_cast<void (*)(void*)>(0x00257390u)(p2a);
}

inline void* EffP2A_Clone(const void* p2a) {
    return reinterpret_cast<void* (*)(const void*)>(0x0025722Cu)(p2a);
}

inline void EffParticle_DestroyElem5(void* elem) {
    reinterpret_cast<void (*)(void*)>(0x002C24E4u)(elem);
}

inline void* EffParts_CloneElem5(const void* elem) {
    return reinterpret_cast<void* (*)(const void*)>(0x0024FDA4u)(elem);
}

inline void EffParticle_DestroyElem6(void* elem) {
    reinterpret_cast<void (*)(void*)>(0x002C2430u)(elem);
}

inline void* EffParts_CloneElem6(const void* elem) {
    return reinterpret_cast<void* (*)(const void*)>(0x002490E0u)(elem);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void* AsdMem_AllocEffect(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline void Engine_FreeTlp(void* tlp) {
    reinterpret_cast<void (*)(void*)>(0x0025733Cu)(tlp);
}

inline void* Engine_CloneTlp(const void* tlp) {
    return reinterpret_cast<void* (*)(const void*)>(0x0025721Cu)(tlp);
}

} // namespace

extern "C" void h18_002e7c30_candidate(EffParticle* dest, const EffParticle* source) {
    switch (source->type) {
    case 1:
    case 4:
    case 9:
        dest->width = source->width;
        dest->height = source->height;
        break;

    case 2:
        if (dest->p2a != nullptr) {
            Ui_FreeP2A(dest->p2a);
        }
        dest->p2a = EffP2A_Clone(source->p2a);
        break;

    case 5: {
        const u32 element_count = source->behavior->element_count;
        if (element_count == 0u) {
            return;
        }
        if (dest->particle_alloc != nullptr) {
            for (u32 i = 0u; i < element_count; ++i) {
                EffParticle_DestroyElem5(dest->particles[i]);
            }
            AsdMem_Free(dest->particle_alloc);
            dest->particles = nullptr;
            dest->particle_alloc = nullptr;
        }
        const u32 bytes = element_count * 4u;
        if (bytes == 0u) {
            return;
        }
        void** const array = static_cast<void**>(
            AsdMem_AllocEffect(0x10000u, 0x100u, 0u, bytes, 0x10u, 1u));
        dest->particle_alloc = array;
        dest->particles = array;
        for (u32 i = 0u; i < element_count; ++i) {
            dest->particles[i] = EffParts_CloneElem5(source->particles[0]);
        }
        break;
    }

    case 6: {
        const u32 element_count = source->behavior->element_count;
        if (element_count == 0u) {
            return;
        }
        if (dest->part_alloc != nullptr) {
            for (u32 i = 0u; i < element_count; ++i) {
                EffParticle_DestroyElem6(dest->parts[i]);
            }
            AsdMem_Free(dest->part_alloc);
            dest->parts = nullptr;
            dest->part_alloc = nullptr;
        }
        const u32 bytes = element_count * 4u;
        if (bytes == 0u) {
            return;
        }
        void** const array = static_cast<void**>(
            AsdMem_AllocEffect(0x10000u, 0x100u, 0u, bytes, 0x10u, 1u));
        dest->part_alloc = array;
        dest->parts = array;
        for (u32 i = 0u; i < element_count; ++i) {
            dest->parts[i] = EffParts_CloneElem6(source->parts[0]);
        }
        break;
    }

    case 7:
        if (dest->tlp != nullptr) {
            Engine_FreeTlp(dest->tlp);
        }
        dest->tlp = Engine_CloneTlp(source->tlp);
        break;

    default:
        break;
    }

    dest->type = source->type;
}
