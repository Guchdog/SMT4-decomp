#include "types.h"

namespace {

struct EftFileHeader {
    u32 pad_00;
    s32 item_count;    // +0x04 of header (= path + 0x0C)
    s32 effect_count;  // +0x08 of header (= path + 0x10)
    u8 pad_0C[0x90];
};
static_assert(offsetof(EftFileHeader, item_count) == 0x04);
static_assert(offsetof(EftFileHeader, effect_count) == 0x08);
static_assert(sizeof(EftFileHeader) == 0x9C);

struct EftRecord {
    f32 transform[8];  // +0x000..+0x020
    u8 pad_020[0x134];
    u8 pad_154[0xB0];
    f32 anim[8];       // +0x204..+0x224
    u32 field_224;     // +0x224
    u32 field_228;     // +0x228
    u8 pad_22C[0x118];
    u8 flag_344;       // +0x344
    u8 pad_345[3];
};
static_assert(offsetof(EftRecord, anim) == 0x204);
static_assert(offsetof(EftRecord, field_228) == 0x228);
static_assert(offsetof(EftRecord, flag_344) == 0x344);
static_assert(sizeof(EftRecord) == 0x348);

struct EftItem {
    u32 field_00;
    u32 field_04;
    s32 offset_x;  // +0x08
    s32 offset_y;  // +0x0C
    s32 offset_z;  // +0x10
};
static_assert(offsetof(EftItem, offset_x) == 0x08);
static_assert(sizeof(EftItem) == 0x14);

inline void* AsdMem_Alloc(u32 align_a, u32 align_b, u32 flags, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align_a, align_b, flags, size, count);
}
inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}
inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}
inline void AsdMem_Copy(void* dst, const void* src, u32 size) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002C5FF4u)(dst, src, size);
}
inline void AsdMem_CopyLarge(void* dst, const void* src, u32 size) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002BCF58u)(dst, src, size);
}
inline u32 AsdString_Length(const char* s) {
    return reinterpret_cast<u32 (*)(const char*)>(0x002C3290u)(s);
}
inline s32 AsdString_Compare(const char* a, const char* b) {
    return reinterpret_cast<s32 (*)(const char*, const char*)>(0x002AA7F4u)(a, b);
}
inline void* EftItem_Setup(const void* sub_name) {
    return reinterpret_cast<void* (*)(const void*)>(0x002216C0u)(sub_name);
}
inline void Eft_AttachRecords(s32 effect_id, void* work, s32 effect_count) {
    reinterpret_cast<void (*)(s32, void*, s32)>(0x002FDEF8u)(effect_id, work, effect_count);
}
inline void Eft_AttachItems(s32 effect_id, void* items, s32 item_count) {
    reinterpret_cast<void (*)(s32, void*, s32)>(0x0031BC30u)(effect_id, items, item_count);
}
inline void Eft_AttachHeader(s32 effect_id, const void* hdr_plus_0c) {
    reinterpret_cast<void (*)(s32, const void*)>(0x00215938u)(effect_id, hdr_plus_0c);
}
inline void Eft_SetNameA(s32 effect_id, const u8* name) {
    reinterpret_cast<void (*)(s32, const u8*)>(0x001AD19Cu)(effect_id, name);
}
inline void Eft_SetNameB(s32 effect_id, const u8* name) {
    reinterpret_cast<void (*)(s32, const u8*)>(0x001AD380u)(effect_id, name);
}
inline void Eft_SetNameC(s32 effect_id, const u8* name) {
    reinterpret_cast<void (*)(s32, const u8*)>(0x001AD124u)(effect_id, name);
}
inline void Eft_SetNameD(s32 effect_id, const u8* name) {
    reinterpret_cast<void (*)(s32, const u8*)>(0x001AD160u)(effect_id, name);
}

inline u8 scale_color_byte(s32 raw, f32 color_scale) {
    if (raw >= 0x1F) {
        return 0xFFu;
    }
    s32 value = static_cast<s32>(static_cast<f32>(raw) * color_scale);
    if (value >= 0x100) {
        value = 0xFF;
    }
    return static_cast<u8>(static_cast<u32>(value) & 0xFFu);
}

}  // namespace

extern "C" u32 h18_00249fac_candidate(s32 effect_id, const u8* path) {
    u8* work = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, 0x3480, 1));
    AsdMem_Zero(work, 0x3480);

    if (path[0] != 'V' || path[1] != 'E' || path[2] != 'R') {
#ifdef MUTANT_BAD_MAGIC_RETURNS_ZERO
        return 0u;
#else
        return 0xFFu;
#endif
    }

    const s8 version = static_cast<s8>(path[4]);
    const s8 sub_version = static_cast<s8>(path[5]);
    u32 has_names = 0;
    u32 convert_items = 1;
    if (version >= '1') {
        if (sub_version >= '1') {
            has_names = 1;
        }
        if (sub_version >= '3') {
            convert_items = 0;
        }
    }

    const EftFileHeader* header = reinterpret_cast<const EftFileHeader*>(path + 8);
    const s32 effect_count = header->effect_count;
    const s32 item_count = header->item_count;

    // Not zero-initialized at entry; only scratch1..3 are initialized in the
    // `has_names == 0` path below.
    char scratch0[0x20];
    char scratch1[0x20];
    char scratch2[0x20];
    char scratch3[0x20];

    if (version >= '1' && sub_version >= '2') {
        if (sub_version >= '4') {
            AsdMem_Copy(work, path + 0x1E4, static_cast<u32>(effect_count) * 0x348u);
            const u8* record = path + 0x1E4 + effect_count * 0x348;
            AsdMem_Copy(scratch0, record, 0x20);
            if (has_names != 0) {
                AsdMem_Copy(scratch1, record + 0x8, 0x20);
                AsdMem_Copy(scratch2, record + 0x10, 0x20);
                AsdMem_Copy(scratch3, record + 0x18, 0x20);
            }
        } else {
            for (s32 i = 0; i < effect_count; ++i) {
                const u8* src = path + 0x1E4 + i * 0x228;
                EftRecord* dst = reinterpret_cast<EftRecord*>(work + i * sizeof(EftRecord));
                const f32* tx_src = reinterpret_cast<const f32*>(src);
                for (u32 k = 0; k < 8; ++k) {
                    dst->transform[k] = tx_src[k];
                }
                AsdMem_CopyLarge(dst->pad_020, src + 0x20, 0x134);
                AsdMem_CopyLarge(dst->pad_154, src + 0x154, 0xB0);
                dst->flag_344 = src[0x224];
                reinterpret_cast<u8*>(dst)[0x151] = 0;
                const f32* anim_src = reinterpret_cast<const f32*>(src + 0x204);
                for (u32 k = 0; k < 8; ++k) {
                    dst->anim[k] = anim_src[k];
                }
                dst->field_224 = 0;
                dst->field_228 = 0;
            }
            const u8* name_src = path + 0x1E4 + effect_count * 0x228;
            AsdMem_Copy(scratch0, name_src, 0x20);
            if (has_names != 0) {
                AsdMem_Copy(scratch1, name_src + 0x8, 0x20);
                AsdMem_Copy(scratch2, name_src + 0x10, 0x20);
                AsdMem_Copy(scratch3, name_src + 0x18, 0x20);
            }
        }
    } else if (has_names == 0) {
        u8* blocks[3] = {
            reinterpret_cast<u8*>(scratch1),
            reinterpret_cast<u8*>(scratch2),
            reinterpret_cast<u8*>(scratch3),
        };
        for (u32 i = 0; i < 3; ++i) {
            for (u32 k = 0; k < 0x20; ++k) {
                blocks[i][k] = (k < 3) ? 0xFFu : 0x00u;
            }
        }
    }

    const u8* name0 = reinterpret_cast<const u8*>(scratch0);
    const u8* name1 = reinterpret_cast<const u8*>(scratch1);
    const u8* name2 = reinterpret_cast<const u8*>(scratch2);
    const u8* name3 = reinterpret_cast<const u8*>(scratch3);

    if (version >= '1') {
        if (sub_version < '5') {
            u8* flag_a = work + 0x1FE;
            u8* flag_b = work + 0x1FF;
            u8* type = work + 0x344;
            for (s32 i = 0; i < effect_count; ++i) {
                if (*type == 3) {
                    *flag_a = 0xB4;
                    *flag_b = 0xB4;
                }
                flag_a += sizeof(EftRecord);
                flag_b += sizeof(EftRecord);
                type += sizeof(EftRecord);
            }
        }
        if (version == '1' && sub_version == '5') {
            s32 i = effect_count & 1;
            if (i != 0 && effect_count > 0) {
                work[0x150] &= static_cast<u8>(~8u);
            }
            while (i < effect_count) {
                u8* rec = work + i * sizeof(EftRecord);
                rec[0x150] &= static_cast<u8>(~8u);
                rec[0x498] &= static_cast<u8>(~8u);
                i += 2;
            }
        }
        if (version == '1' && sub_version <= '6') {
            scratch0[0] = 0;
            scratch0[8] = 0;
            scratch0[0x10] = 0;
            scratch0[0x18] = 0;
        }
    }

#ifndef MUTANT_SKIP_SUFFIX_STRIP
    for (s32 i = 0; i < effect_count; ++i) {
        u8* record = work + i * sizeof(EftRecord);
        u32 sub_count = record[0x151];
        if (sub_count == 0) {
            sub_count = 1;
        }
        for (u32 j = 0; j < sub_count; ++j) {
            u8* sub = record + j * 0x28;
            const u32 len = AsdString_Length(reinterpret_cast<const char*>(sub + 0x204));
            if (len < 3) {
                continue;
            }
            u8* suffix = sub + 0x201 + len;
            if (AsdString_Compare(reinterpret_cast<const char*>(suffix), "_35") == 0 ||
                AsdString_Compare(reinterpret_cast<const char*>(suffix), "_53") == 0) {
                *suffix = 0;
            }
        }
    }
#endif

    for (s32 i = 0; i < effect_count; ++i) {
        u8* record = work + i * sizeof(EftRecord);
        u32 sub_count = record[0x151];
        if (sub_count == 0) {
            sub_count = 1;
        }
        for (u32 j = 0; j < sub_count; ++j) {
            u8* sub = record + j * 0x28;
            const u32 value = static_cast<u32>(
                reinterpret_cast<std::uintptr_t>(EftItem_Setup(sub + 0x204)));
            *reinterpret_cast<u32*>(sub + 0x228) = value;
        }
        *reinterpret_cast<u32*>(record + 0x14C) =
            *reinterpret_cast<const u32*>(record + 0x228);
    }

    EftItem* items = static_cast<EftItem*>(AsdMem_Alloc(0x100, 0x100, 0, 0x140, 1));
    AsdMem_CopyLarge(
        items,
        reinterpret_cast<const u8*>(header) + 0x9C,
        static_cast<u32>(item_count) * sizeof(EftItem));

    if (convert_items != 0) {
#ifdef MUTANT_WRONG_COLOR_SCALE
        const f32 color_scale = 4.0f;
#else
        const f32 color_scale = 8.226f;  // 0x41039DB2
#endif
        const f32 position_scale = 0.000244140625f;  // 0x39800000 (1/4096)

        for (s32 i = 0; i < effect_count; ++i) {
            u8* record = work + i * sizeof(EftRecord);
            for (u32 j = 0; j < 4; ++j) {
                u8* color = record + 0x57 + j * 0x44;
                if (*color != 0) {
                    *color = scale_color_byte(static_cast<s32>(*color), color_scale);
                }
                s32* wide = reinterpret_cast<s32*>(record + 0x1A0 + j * 0x18);
                if (*wide != 0) {
                    *wide = static_cast<s32>(scale_color_byte(*wide, color_scale));
                }
            }
            for (u32 k = 0; k < 3; ++k) {
                s32* fixed = reinterpret_cast<s32*>(record + 0x140 + k * 4);
                *reinterpret_cast<f32*>(fixed) = static_cast<f32>(*fixed) * position_scale;
            }
        }

        u8* name_blocks[4] = {
            reinterpret_cast<u8*>(scratch0),
            reinterpret_cast<u8*>(scratch1),
            reinterpret_cast<u8*>(scratch2),
            reinterpret_cast<u8*>(scratch3),
        };
        for (u32 i = 0; i < 4; ++i) {
            for (u32 k = 0; k < 4; ++k) {
                u8* name = name_blocks[i] + k * 8;
                if (name[3] == 0) {
                    continue;
                }
                name[3] = scale_color_byte(static_cast<s32>(name[3]), color_scale);
            }
        }

        for (s32 i = 0; i < item_count; ++i) {
            s32* fixed = &items[i].offset_x;
            *reinterpret_cast<f32*>(fixed) = static_cast<f32>(*fixed) * position_scale;
            fixed = &items[i].offset_y;
            *reinterpret_cast<f32*>(fixed) = static_cast<f32>(*fixed) * position_scale;
            fixed = &items[i].offset_z;
            *reinterpret_cast<f32*>(fixed) = static_cast<f32>(*fixed) * position_scale;
        }
    }

    Eft_AttachRecords(effect_id, work, effect_count);
    Eft_AttachItems(effect_id, items, item_count);
    Eft_AttachHeader(effect_id, reinterpret_cast<const u8*>(header) + 0x0C);
    Eft_SetNameA(effect_id, name0);
    Eft_SetNameB(effect_id, name1);
    Eft_SetNameC(effect_id, name2);
    Eft_SetNameD(effect_id, name3);

    AsdMem_Free(work);
    AsdMem_Free(items);
    return static_cast<u32>(effect_id);
}
