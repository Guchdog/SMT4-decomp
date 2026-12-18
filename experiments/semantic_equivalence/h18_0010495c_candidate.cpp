#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct ShadowModelDesc {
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
static_assert(offsetof(ShadowModelDesc, target) == 0x00);
static_assert(offsetof(ShadowModelDesc, flag_04) == 0x04);
static_assert(offsetof(ShadowModelDesc, field_08) == 0x08);
static_assert(offsetof(ShadowModelDesc, field_0c) == 0x0C);
static_assert(offsetof(ShadowModelDesc, field_1c) == 0x1C);
static_assert(offsetof(ShadowModelDesc, flag_24) == 0x24);

struct ShadowObj0 {
    u32 vtable;   // +0x00
    u32 field_04; // +0x04
    u32 field_08; // +0x08
    f32 field_0c; // +0x0C
    u32 field_10; // +0x10
    u32 field_14; // +0x14
};
static_assert(sizeof(ShadowObj0) == 0x18);

struct ShadowObj1 {
    u32 vtable;      // +0x00
    ShadowObj0* obj; // +0x04
    u32 field_08;    // +0x08
};
static_assert(sizeof(ShadowObj1) == 0x0C);

struct ShadowObj2 {
    u32 vtable;   // +0x00
    u32 field_04; // +0x04
    u32 field_08; // +0x08
    u32 field_0c; // +0x0C
};
static_assert(sizeof(ShadowObj2) == 0x10);

struct AsdModelMgr {
    u8 pad_00[0x01];   // +0x00
    u8 flag_01;        // +0x01
    u8 pad_02[0x52];   // +0x02..+0x54
    void* shadow_node; // +0x54
    u8 pad_58[0x14];   // +0x58..+0x6C
    void* shadow_res;  // +0x6C
};
static_assert(offsetof(AsdModelMgr, flag_01) == 0x01);
static_assert(offsetof(AsdModelMgr, shadow_node) == 0x54);
static_assert(offsetof(AsdModelMgr, shadow_res) == 0x6C);

struct ShadowCtx {
    u8 pad_00[0x04];
    u32* ptr_04; // +0x04
};
static_assert(offsetof(ShadowCtx, ptr_04) == 0x04);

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

inline AsdModelMgr* ModelMgr() {
    return reinterpret_cast<AsdModelMgr*>(0x00464AF0u);
}

inline ShadowCtx* GetShadowCtx() {
    return reinterpret_cast<ShadowCtx*>(0x004DAE60u);
}

inline void Fn_0010BB08() {
    reinterpret_cast<void (*)()>(0x0010BB08u)();
}

inline void* Res_Load(const char* name, u32 a1, u32 a2) {
    return reinterpret_cast<void* (*)(const char*, u32, u32)>(0x002C32F0u)(name, a1, a2);
}

inline u32 StrLen(const char* str) {
    return reinterpret_cast<u32 (*)(const char*)>(0x002C3290u)(str);
}

inline void* Dict_Find(void** dict_ptr, const char* name, u32 len) {
    return reinterpret_cast<void* (*)(void**, const char*, u32)>(0x002C31E8u)(
        dict_ptr, name, len);
}

inline u32 GetCtxA() {
    return reinterpret_cast<u32 (*)()>(0x002C31D8u)();
}

inline u32 GetCtxB() {
    return reinterpret_cast<u32 (*)()>(0x002C31BCu)();
}

inline void Res_BindModel(void** out_res, u32 ctx, void* raw_res) {
    reinterpret_cast<void (*)(void**, u32, void*)>(0x001208B8u)(out_res, ctx, raw_res);
}

inline void Res_BindShader(void** out_res, u32 ctx, void* raw_res) {
    reinterpret_cast<void (*)(void**, u32, void*)>(0x002C2CF0u)(out_res, ctx, raw_res);
}

inline void* Scene_CreateNode(const ShadowModelDesc* desc, u32 ctx_b, u32 ctx_a) {
    return reinterpret_cast<void* (*)(const ShadowModelDesc*, u32, u32)>(0x002C3188u)(
        desc, ctx_b, ctx_a);
}

inline u32 Fn_002C2BE8(f32* vec_a, f32* vec_b) {
    return reinterpret_cast<u32 (*)(f32*, f32*)>(0x002C2BE8u)(vec_a, vec_b);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

} // namespace

extern "C" void h18_0010495c_candidate() {
    AsdModelMgr* const mgr = ModelMgr();
    mgr->flag_01 = 1u;

    Fn_0010BB08();

    void* const model_res = Res_Load("ShadowModel.bcmdl", 0u, 1u);
    mgr->shadow_res = model_res;

    void* dict = ResolveRelativeWord(mgr->shadow_res, 0x20u);
    void* target = nullptr;
    if (dict != nullptr) {
        const char* const name = "ShadowModel";
        const u32 len = StrLen(name);
        void* const entry = Dict_Find(&dict, name, len);
        if (entry != nullptr) {
            target = ResolveRelativeWord(entry, 0x0Cu);
        }
    }

    const u32 ctx_a0 = GetCtxA();
    Res_BindModel(&target, ctx_a0, mgr->shadow_res);

    const u32 ctx_b0 = GetCtxB();
    const u32 ctx_a1 = GetCtxA();
    ShadowModelDesc desc;
    desc.target = target;
    desc.flag_04 = 1u;
    desc.field_08 = 8u;
    desc.field_0c = 4u;
    desc.field_10 = 0u;
    desc.field_14 = 0u;
    desc.field_18 = 0u;
    desc.field_1c = 4u;
    desc.field_20 = 0u;
    desc.flag_24 = 1u;

    const void* const type_a = reinterpret_cast<const void*>(0x0044E858u);
    const void* const type_b = reinterpret_cast<const void*>(0x00472180u);

    void* const created = Scene_CreateNode(&desc, ctx_b0, ctx_a1);
    void* const cast_a = DynamicCastByType(created, type_a);
    mgr->shadow_node = DynamicCastByType(cast_a, type_b);

    void* shader_res = Res_Load("nwgfx_ShadowShader.bcsdr", 0u, 1u);
    const u32 ctx_b1 = GetCtxB();
    Res_BindShader(&shader_res, ctx_b1, shader_res);

    void* node_cur = ResolveRelativeWord(shader_res, 0x40u);
    if (node_cur != nullptr) {
        node_cur = ResolveRelativeWord(node_cur, 0x28u);
    }
    void* const shader_ref = ResolveRelativeWord(node_cur, 0x2Cu);
    void* const shader_ptr = ResolveRelativeWord(shader_ref, 0x00u);

    u8* const shadow_inner = *reinterpret_cast<u8**>(
        *reinterpret_cast<u8**>(static_cast<u8*>(mgr->shadow_node) + 0x164));
    *reinterpret_cast<void**>(shadow_inner + 0x20) = shader_ptr;
    u8* const shadow_sub = *reinterpret_cast<u8**>(shadow_inner + 0x08);
    *reinterpret_cast<u32*>(shadow_sub + 0x2A4) = 0u;

    void* const cast_b2 = DynamicCastByType(cast_a, type_b);
    u8* const inner_b2 = *reinterpret_cast<u8**>(
        *reinterpret_cast<u8**>(static_cast<u8*>(cast_b2) + 0x164));
    u8* const sub_b2 = *reinterpret_cast<u8**>(inner_b2 + 0x08);
    *reinterpret_cast<u32*>(sub_b2 + 0x140) |= 3u;

    u8* const inner_b3 = *reinterpret_cast<u8**>(
        *reinterpret_cast<u8**>(static_cast<u8*>(cast_b2) + 0x164));
    u8* const sub_b3 = *reinterpret_cast<u8**>(inner_b3 + 0x08);
    f32* const vec = reinterpret_cast<f32*>(sub_b3 + 0x44);
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    *reinterpret_cast<u32*>(sub_b3 + 0xDC) = Fn_002C2BE8(vec, vec);

    const f32 saved_param = **reinterpret_cast<f32**>(
        static_cast<u8*>(mgr->shadow_node) + 0x164);

    ShadowCtx* const ctx = GetShadowCtx();
    ShadowObj0* const obj0 = static_cast<ShadowObj0*>(
        AsdMem_Alloc(0x10000u, 0x100u, 0u, sizeof(ShadowObj0), 1u));
    if (obj0 != nullptr) {
        obj0->vtable = 0x004205C8u;
        obj0->field_04 = *ctx->ptr_04;
        obj0->field_08 = 2u;
        obj0->field_0c = saved_param;
        obj0->field_10 = 0u;
        obj0->field_14 = 0u;
    }
    ShadowObj0** const g_obj0 = reinterpret_cast<ShadowObj0**>(0x00472950u);
    *g_obj0 = obj0;

    ShadowObj1* const obj1 = static_cast<ShadowObj1*>(
        AsdMem_Alloc(0x10000u, 0x100u, 0u, sizeof(ShadowObj1), 1u));
    if (obj1 != nullptr) {
        obj1->vtable = 0x00420558u;
        obj1->obj = *g_obj0;
        obj1->field_08 = 0u;
    }
    *reinterpret_cast<ShadowObj1**>(0x00472954u) = obj1;

    ShadowObj2* const obj2 = static_cast<ShadowObj2*>(
        AsdMem_Alloc(0x10000u, 0x100u, 0u, sizeof(ShadowObj2), 1u));
    if (obj2 != nullptr) {
        obj2->vtable = 0x004204F0u;
        obj2->field_04 = *ctx->ptr_04;
        obj2->field_08 = *reinterpret_cast<u32*>(0x00464BBCu);
        obj2->field_0c = 0u;
    }
    *reinterpret_cast<ShadowObj2**>(0x00472958u) = obj2;
}
