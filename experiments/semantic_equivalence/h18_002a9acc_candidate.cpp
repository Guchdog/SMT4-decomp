#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct PtrVec {
    u32 allocator; // +0x00
    void** begin;  // +0x04
    void** end;    // +0x08
    u32 cap_flags; // +0x0C (low 30 bits = capacity, top 2 bits = 0b01)
};
static_assert(sizeof(PtrVec) == 0x10);

struct CreateDescSrc {
    u8 flag_00;    // +0x00
    u8 flag_01;    // +0x01
    u8 pad_02[2];  // +0x02..+0x04
    u32 field_04;  // +0x04
    u32 field_08;  // +0x08
    u32 field_0c;  // +0x0C
    u32 field_10;  // +0x10
    u32 field_14;  // +0x14
    u32 field_18;  // +0x18
    u32 field_1c;  // +0x1C
};
static_assert(sizeof(CreateDescSrc) == 0x20);

struct CreateDescRaw {
    void* target;  // +0x00
    u8 flag_04;    // +0x04
    u8 pad_05[3];  // +0x05..+0x08
    u32 field_08;  // +0x08
    u32 field_0c;  // +0x0C
    u32 field_10;  // +0x10
    u32 field_14;  // +0x14
    u32 field_18;  // +0x18
    u32 field_1c;  // +0x1C
    u32 field_20;  // +0x20
    u8 flag_24;    // +0x24
};
static_assert(offsetof(CreateDescRaw, flag_24) == 0x24);

struct ResHolder {
    void* raw; // +0x00
};

struct ModelWork {
    u32 flags;          // +0x00
    u8 pad_04[0x18];    // +0x04..+0x1C
    s16 mat_indices[3]; // +0x1C..+0x22
    u8 pad_22[0x02];    // +0x22..+0x24
    void** models;      // +0x24
    u32 model_count;    // +0x28
    void* first_model;  // +0x2C
    u8 pad_30[0x60];    // +0x30..+0x90
    u8 group_index;     // +0x90
};
static_assert(offsetof(ModelWork, mat_indices) == 0x1C);
static_assert(offsetof(ModelWork, models) == 0x24);
static_assert(offsetof(ModelWork, model_count) == 0x28);
static_assert(offsetof(ModelWork, first_model) == 0x2C);
static_assert(offsetof(ModelWork, group_index) == 0x90);

struct GroupEntry {
    u8 pad_00[0x0C]; // +0x00..+0x0C
    void* root_node; // +0x0C
    u32 group_id;    // +0x10
    PtrVec vec;      // +0x14..+0x24
};
static_assert(offsetof(GroupEntry, root_node) == 0x0C);
static_assert(offsetof(GroupEntry, group_id) == 0x10);
static_assert(offsetof(GroupEntry, vec) == 0x14);

inline void* ResolveRelativeWord(const void* base, u32 offset) {
    const u8* const slot = static_cast<const u8*>(base) + offset;
    const s32 delta = *reinterpret_cast<const s32*>(slot);
    if (delta == 0) {
        return nullptr;
    }
    return const_cast<u8*>(slot + delta);
}

inline void* DynamicCastByType(void* obj, const void* target_type) {
    if (obj == nullptr) {
        return nullptr;
    }
    void* const vtable = *reinterpret_cast<void**>(obj);
    using GetTypeFn = const void* (*)(void*);
    const GetTypeFn get_type = reinterpret_cast<const GetTypeFn*>(vtable)[2];
    const void* type = get_type(obj);
    while (type != nullptr) {
        if (type == target_type) {
            return obj;
        }
        type = *reinterpret_cast<const void* const*>(type);
    }
    return nullptr;
}

inline void Fn_002A691C(ResHolder* holder, u32 flag) {
    reinterpret_cast<void (*)(ResHolder*, u32)>(0x002A691Cu)(holder, flag);
}

inline void Fn_002A671C(ResHolder* holder, u32 flag) {
    reinterpret_cast<void (*)(ResHolder*, u32)>(0x002A671Cu)(holder, flag);
}

inline void Fn_002A65A8(ResHolder* holder, u32 flag) {
    reinterpret_cast<void (*)(ResHolder*, u32)>(0x002A65A8u)(holder, flag);
}

inline u32 GetCtxA() {
    return reinterpret_cast<u32 (*)()>(0x002C31D8u)();
}

inline u32 GetCtxB() {
    return reinterpret_cast<u32 (*)()>(0x002C31BCu)();
}

inline u32 Res_BindShader(ResHolder* holder, u32 ctx_b, void* raw) {
    return reinterpret_cast<u32 (*)(ResHolder*, u32, void*)>(0x002C2CF0u)(holder, ctx_b, raw);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void* Scene_CreateFromSrc(const CreateDescSrc* desc, u32 a1, void* target, u32 ctx_a) {
    return reinterpret_cast<void* (*)(const CreateDescSrc*, u32, void*, u32)>(0x002B3CB0u)(
        desc, a1, target, ctx_a);
}

inline void* Scene_CreateRaw(const CreateDescRaw* desc, u32 ctx_b, u32 ctx_a) {
    return reinterpret_cast<void* (*)(const CreateDescRaw*, u32, u32)>(0x002C3188u)(
        desc, ctx_b, ctx_a);
}

inline u32 Fn_0014E9F4(void* model) {
    return reinterpret_cast<u32 (*)(void*)>(0x0014E9F4u)(model);
}

inline u32 Vec_Reserve(PtrVec* vec, u32 new_cap) {
    return reinterpret_cast<u32 (*)(PtrVec*, u32)>(0x002AF528u)(vec, new_cap);
}

inline void Fn_001524D0(s16* mat_indices, s32 fill) {
    reinterpret_cast<void (*)(s16*, s32)>(0x001524D0u)(mat_indices, fill);
}

inline u32 StrLen(const char* s) {
    return reinterpret_cast<u32 (*)(const char*)>(0x002C3290u)(s);
}

inline s32 StrNCmp(const char* a, const char* b, u32 n) {
    return reinterpret_cast<s32 (*)(const char*, const char*, u32)>(0x002B45F8u)(a, b, n);
}

inline void* Dict_Find(void** dict_ptr, const char* name, u32 len) {
    return reinterpret_cast<void* (*)(void**, const char*, u32)>(0x002C31E8u)(
        dict_ptr, name, len);
}

inline void Fn_00150158(void* a, void* b) {
    reinterpret_cast<void (*)(void*, void*)>(0x00150158u)(a, b);
}

inline u32 Fn_002AF604(void* root, void* node) {
    return reinterpret_cast<u32 (*)(void*, void*)>(0x002AF604u)(root, node);
}

inline u32 VecPushBack(PtrVec* vec, void* val) {
    const s32 count = static_cast<s32>(vec->end - vec->begin);
    const s32 cap = static_cast<s32>(vec->cap_flags & ~0xC0000000u);
    if (cap <= count) {
        const u32 new_cap = (cap == 0) ? 1u : (static_cast<u32>(cap) << 1);
        if (Vec_Reserve(vec, new_cap) == 0u) {
            return 0u;
        }
    }
    if (vec->end != nullptr) {
        *vec->end = val;
    }
    ++vec->end;
    return 1u;
}

inline void VecDestroy(PtrVec* vec) {
    vec->end = vec->begin;
    if (vec->allocator != 0u && vec->begin != nullptr) {
        void* const vtable = *reinterpret_cast<void**>(vec->allocator);
        using FreeFn = void (*)(u32, void**);
        const FreeFn free_fn = reinterpret_cast<const FreeFn*>(vtable)[3];
        free_fn(vec->allocator, vec->begin);
    }
}

} // namespace

extern "C" void h18_002a9acc_candidate(
    ResHolder* holder, ModelWork* out_work, u32 flags, void* src) {
    constexpr u32 kFlagBase = 0x02020000u;
    constexpr u32 kFlagAlt = 0x02030000u;

    if ((flags & 0x08u) != 0u) {
        Fn_002A691C(holder, kFlagBase);
    } else if ((flags & 0x40u) != 0u) {
        Fn_002A691C(holder, kFlagAlt);
    }

    if ((flags & 0x20u) != 0u) {
        Fn_002A671C(holder, kFlagBase);
    } else if ((flags & 0x100u) != 0u) {
        Fn_002A671C(holder, kFlagAlt);
    }

    if ((flags & 0x10u) != 0u) {
        Fn_002A65A8(holder, kFlagBase);
    } else if ((flags & 0x80u) != 0u) {
        Fn_002A65A8(holder, kFlagAlt);
    }

    const u32 bind_ctx = GetCtxB();
    const u32 bind_ret = Res_BindShader(holder, bind_ctx, holder->raw);
    u8* const model_mgr = reinterpret_cast<u8*>(0x00464AF0u);
    if ((bind_ret & 0x80000000u) != 0u && (bind_ret & 0x02u) != 0u) {
        void* const fallback = *reinterpret_cast<void**>(model_mgr + 0x7C);
        Res_BindShader(holder, GetCtxB(), fallback);
    }

    PtrVec temp_vec;
    temp_vec.allocator = GetCtxB();
    temp_vec.begin = nullptr;
    temp_vec.end = nullptr;
    temp_vec.cap_flags = 0x40000000u;

    u32 any_flag = 0u;
    const u32 model_count = *reinterpret_cast<const u32*>(static_cast<const u8*>(holder->raw) + 0x1C);
    out_work->model_count = model_count;
    out_work->models = static_cast<void**>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, model_count << 2, 1u));

    void* const dict = ResolveRelativeWord(holder->raw, 0x20u);
    u8* cur = (dict != nullptr) ? (static_cast<u8*>(dict) + 0x1C) : nullptr;
    u8* const end = cur + (model_count << 4);

    const void* const type_a = reinterpret_cast<const void*>(0x0044E858u);
    const void* const type_b = reinterpret_cast<const void*>(0x00472288u);

    bool loop_ran = false;
    u32 out_idx = 0u;
    while (cur != end) {
        void* model = nullptr;
        if (src != nullptr) {
            u8* const src_sub = *reinterpret_cast<u8**>(static_cast<u8*>(src) + 0x2C);
            void* const target = ResolveRelativeWord(cur, 0x0Cu);
            const u32 ctx_a = GetCtxA();
            CreateDescSrc desc;
            desc.flag_00 = 1u;
            desc.flag_01 = 1u;
            desc.field_04 = 4u;
            desc.field_08 = 8u;
            desc.field_0c = 1u;
            desc.field_10 = 0u;
            desc.field_14 = 0u;
            desc.field_18 = 0u;
            desc.field_1c = *reinterpret_cast<u32*>(src_sub + 0x220);
            model = Scene_CreateFromSrc(&desc, 0u, target, ctx_a);
        } else {
            void* const target = ResolveRelativeWord(cur, 0x0Cu);
            const u32 ctx_b = GetCtxB();
            const u32 ctx_a = GetCtxA();
            CreateDescRaw desc;
            desc.target = target;
            desc.flag_04 = 1u;
            desc.field_08 = 8u;
            desc.field_0c = 4u;
            desc.field_10 = 4u;
            desc.field_14 = 0u;
            desc.field_18 = 0u;
            desc.field_1c = 4u;
            desc.field_20 = 0u;
            desc.flag_24 = 1u;
            model = DynamicCastByType(Scene_CreateRaw(&desc, ctx_b, ctx_a), type_a);
        }

        if (Fn_0014E9F4(model) != 0u) {
            any_flag = 1u;
            out_work->flags |= 2u;
        }

        VecPushBack(&temp_vec, model);

        out_work->models[out_idx] = DynamicCastByType(model, type_b);
        ++out_idx;
        cur += 0x10;
        loop_ran = true;
    }

    if (any_flag != 0u) {
        u32* const counter = reinterpret_cast<u32*>(model_mgr + 0x40);
        *counter += 1u;
    }

    void* const first = out_work->models[0];
    out_work->first_model = first;

    if (loop_ran) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(first) + 0x08);
        if (sub != nullptr) {
            const u32 bits = *reinterpret_cast<const u32*>(sub);
            if ((0x40000092u & ~bits) != 0u) {
                sub = nullptr;
            }
        }
        u8* const res_e0 = static_cast<u8*>(ResolveRelativeWord(sub, 0xE0u));
        Fn_001524D0(out_work->mat_indices, -1);

        const s32 mat_count = *reinterpret_cast<const s32*>(res_e0 + 0x18);
        const char* const* const names = reinterpret_cast<const char* const*>(0x00464BD8u);
        for (s32 m = 0; m < mat_count; ++m) {
            void* const mat_base = ResolveRelativeWord(res_e0, 0x1Cu);
            void* const mat = (mat_base != nullptr)
                                  ? ResolveRelativeWord(static_cast<u8*>(mat_base) + (m << 4), 0x28u)
                                  : nullptr;
            const char* const mat_name = static_cast<const char*>(ResolveRelativeWord(mat, 0x00u));
            for (s32 k = 0; k < 3; ++k) {
                const char* const target_name = names[k];
                const u32 len = StrLen(target_name);
                if (StrNCmp(mat_name, target_name, len) == 0) {
                    void* mat_dict = ResolveRelativeWord(res_e0, 0x1Cu);
                    s32 found_idx = -1;
                    if (mat_dict != nullptr && target_name != nullptr) {
                        void* const entry = Dict_Find(&mat_dict, target_name, StrLen(target_name));
                        if (entry != nullptr) {
                            const ptrdiff_t diff = static_cast<u8*>(entry) - static_cast<u8*>(mat_dict) - 0x1C;
                            found_idx = static_cast<s32>(diff >> 4);
                        }
                    }
                    out_work->mat_indices[k] = static_cast<s16>(found_idx);
                    break;
                }
            }
        }
    }

    if (model_mgr[3] != 0u) {
        u8* const first_bytes = static_cast<u8*>(out_work->first_model);
        void** const begin_164 = *reinterpret_cast<void***>(first_bytes + 0x164);
        void** const end_168 = *reinterpret_cast<void***>(first_bytes + 0x168);
        const s32 count_164 = static_cast<s32>(end_168 - begin_164);

        void* const fallback = *reinterpret_cast<void**>(model_mgr + 0x7C);
        void* sh_cur = ResolveRelativeWord(fallback, 0x40u);
        if (sh_cur != nullptr) {
            sh_cur = ResolveRelativeWord(sh_cur, 0x28u);
        }
        void* const sh_ref = ResolveRelativeWord(sh_cur, 0x2Cu);
        void* const sh_ptr = ResolveRelativeWord(sh_ref, 0x00u);

        for (s32 i = 0; i < count_164; ++i) {
            u8* const item = static_cast<u8*>(
                (*reinterpret_cast<void***>(static_cast<u8*>(out_work->first_model) + 0x164))[i]);
            *reinterpret_cast<void**>(item + 0x20) = sh_ptr;
            u8* const item_sub = *reinterpret_cast<u8**>(item + 0x08);
            *reinterpret_cast<u32*>(item_sub + 0x2A4) = 0u;
        }
    }

    for (void** it_a = temp_vec.begin; it_a != temp_vec.end; ++it_a) {
        for (void** it_b = temp_vec.begin; it_b != temp_vec.end; ++it_b) {
            Fn_00150158(*it_a, *it_b);
        }
    }

    GroupEntry* const* const group_table = reinterpret_cast<GroupEntry* const*>(0x00464B8Cu);
    GroupEntry* const group = group_table[out_work->group_index];
    for (void** it = temp_vec.begin; it != temp_vec.end; ++it) {
        u8* const node = static_cast<u8*>(*it);
        if (*reinterpret_cast<void**>(node + 0x0C) != nullptr) {
            continue;
        }
        void* const root = group->root_node;
        if (root != nullptr) {
            if (root == node || Fn_002AF604(root, node) != 0u) {
                continue;
            }
        }
        if (*reinterpret_cast<void**>(node + 0x0C) != nullptr) {
            continue;
        }
        if (VecPushBack(&group->vec, node) != 0u) {
            *reinterpret_cast<u32*>(node + 0x0C) = group->group_id;
        }
    }

    VecDestroy(&temp_vec);
}
