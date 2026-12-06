#include "engine/aoc.h"
#include "engine/asd_symbols.h"

namespace smt4::engine {

extern "C" {
    u32   UiTMSpr_func_0014f3fc(void* sprite);                                // 0x0014f3fc
    void* AsdWork_Alloc2(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag); // 0x002bf798
    void  UiTMSpr_func_0014f070(void* sprite, void* buffer);                  // 0x0014f070
    void  UiTMSpr_func_0014f30c(void* sprite, void* buffer);                  // 0x0014f30c
    void  UiTMSpr_func_0014f1cc(void* sprite, void* buffer);                  // 0x0014f1cc
    void  AsdMem_Free(void* ptr);                                             // 0x002c4360
}

namespace {

__attribute__((always_inline)) inline void* run_aoc_tex_ctrl_upload(
    void* tm_spr,
    u32 flags,
    u32 size,
    bool mutate_wrong_arena,
    bool mutate_skip_free,
    bool mutate_wrong_upload) {
    auto* const sprite = static_cast<AocTMSpr*>(tm_spr);

    // 0x002A466C..0x002A4688: only the 0x10/0x20/0x30 high nibbles are handled.
    const u32 type = sprite->type & 0xF0U;
    if (type != 0x10U && type != 0x20U && type != 0x30U) {
        return sprite;
    }

    // 0x002A468C..0x002A4698: query required work buffer size.
    const u32 work_size = UiTMSpr_func_0014f3fc(sprite);
    if (work_size == 0U) {
        return sprite;
    }

    // 0x002A469C..0x002A4778: select arena from bit 0 and allocator flag from bit 1.
    const u32 arena = mutate_wrong_arena
        ? (((flags & 1U) != 0U) ? 0x100U : 0x10000U)
        : (((flags & 1U) != 0U) ? 0x10000U : 0x100U);
    const u32 alloc_flag = ((flags & 2U) != 0U) ? 0U : 1U;
    void* const buffer = AsdWork_Alloc2(arena, 0x100U, 0U, work_size, size, alloc_flag);

    // 0x002A477C..0x002A47D0: dispatch upload routine by type nibble.
    switch (type) {
    case 0x10U:
        UiTMSpr_func_0014f070(sprite, buffer);
        break;
    case 0x20U:
        if (mutate_wrong_upload) {
            UiTMSpr_func_0014f070(sprite, buffer);
        } else {
            UiTMSpr_func_0014f30c(sprite, buffer);
        }
        break;
    case 0x30U:
        UiTMSpr_func_0014f1cc(sprite, buffer);
        break;
    default:
        break;
    }

    // 0x002A47D4..0x002A47E4: free source sprite and return allocated buffer.
    if (!mutate_skip_free) {
        AsdMem_Free(sprite);
    }
    return buffer;
}

} // namespace

} // namespace smt4::engine

extern "C" {

void* h18_002a465c_candidate(void* tm_spr, u32 flags, u32 size) {
    return smt4::engine::run_aoc_tex_ctrl_upload(tm_spr, flags, size, false, false, false);
}

void* h18_002a465c_mutant_wrong_arena(void* tm_spr, u32 flags, u32 size) {
    return smt4::engine::run_aoc_tex_ctrl_upload(tm_spr, flags, size, true, false, false);
}

void* h18_002a465c_mutant_skip_free(void* tm_spr, u32 flags, u32 size) {
    return smt4::engine::run_aoc_tex_ctrl_upload(tm_spr, flags, size, false, true, false);
}

void* h18_002a465c_mutant_wrong_upload(void* tm_spr, u32 flags, u32 size) {
    return smt4::engine::run_aoc_tex_ctrl_upload(tm_spr, flags, size, false, false, true);
}

} // extern "C"
