#include "types.h"
#include "engine/engine_blocks.h"

using smt4::engine::AsdPtrVector;
using smt4::engine::AsdRenderNode16;
using smt4::engine::AsdRenderNode8;
using smt4::engine::RenderListContext;
using smt4::engine::RenderListSource;

extern "C" {
s32 AsdFlag_TestAndSet(u32* flag);  // 0x002C00D4 (Thumb)

extern u32 g_RenderInit_471f74;
extern u32 g_RenderInit_471f70;
extern u32 g_RenderInit_471f6c;
extern u32 g_RenderInit_471f68;
extern u32 g_RenderInit_471f64;
extern u32 g_RenderInit_471f60;
extern u32 g_RenderInit_471f5c;
extern u32 g_RenderInit_471f58;
extern u32 g_RenderInit_471f54;
extern u32 g_RenderInit_471f50;
extern u32 g_RenderInit_471f4c;
extern u32 g_RenderInit_471f48;

extern AsdRenderNode8 g_RenderNode_471f78;
extern AsdRenderNode8 g_RenderNode_471f80;
extern AsdRenderNode8 g_RenderNode_471f88;
extern AsdRenderNode8 g_RenderNode_471f90;
extern AsdRenderNode8 g_RenderNode_471f98;
extern AsdRenderNode8 g_RenderNode_471fa0;
extern AsdRenderNode8 g_RenderNode_471fa8;
extern AsdRenderNode8 g_RenderNode_471fb0;
extern AsdRenderNode8 g_RenderNode_471fb8;
extern AsdRenderNode8 g_RenderNode_471fc0;
extern AsdRenderNode8 g_RenderNode_471fc8;
extern AsdRenderNode16 g_RenderNode_4e9db8;
}

namespace {

using AsdAllocFn = void* (*)(void* owner, u32 size, u32 align);
using AsdReleaseFn = void (*)(void* owner, void* block);

void* Allocate(void* owner, u32 size, u32 align) {
    void** vtable = *reinterpret_cast<void***>(owner);
    return reinterpret_cast<AsdAllocFn>(vtable[2])(owner, size, align);
}

void Release(void* owner, void* block) {
    if (owner == nullptr || block == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(owner);
    reinterpret_cast<AsdReleaseFn>(vtable[3])(owner, block);
}

void ReplaceVector(AsdPtrVector* target, const AsdPtrVector& temp) {
    const AsdPtrVector old = *target;
    *target = temp;
    if (old.begin != nullptr) {
        Release(old.ctx, old.begin);
    }
}

void GrowInlineEight(AsdPtrVector* vec, s32 requested) {
    void** block = static_cast<void**>(
        Allocate(vec->ctx, static_cast<u32>(requested) << 2, 0x20));
    if (block == nullptr) {
        return;
    }
    s32 count = 0;
    for (void** it = vec->begin; it != vec->end; ++it) {
        block[count++] = *it;
    }
    void* old = vec->begin;
    if (old != nullptr) {
        Release(vec->ctx, old);
    }
    const u32 tag = vec->capacity & 0xC0000000u;
    vec->begin = block;
    vec->end = block + count;
    vec->capacity = tag | static_cast<u32>(requested);
}

void ResizeVector(AsdPtrVector* vec, s32 requested) {
    const u32 capacity = vec->capacity & 0xC0000000u;
    const s32 count = static_cast<s32>(vec->end - vec->begin);
    if (requested < count) {
        vec->end = vec->begin + (requested < 0 ? 0 : requested);
        return;
    }
    if ((vec->capacity & 0x3FFFFFFFu) < static_cast<u32>(requested)) {
        if (vec->ctx != nullptr && capacity == 0x40000000u) {
            GrowInlineEight(vec, requested);
            return;
        }
        vec->end = vec->begin + static_cast<s32>(vec->capacity & 0x3FFFFFFFu);
        return;
    }
    vec->end = vec->begin + requested;
}

template <typename Node>
void EnsureNode(u32* flag, Node* node, void* vtable, u8 visible, u8 enabled) {
    if ((*flag & 1u) == 0 && AsdFlag_TestAndSet(flag) != 0) {
        node->vtable = vtable;
        node->visible = visible;
        node->enabled = enabled;
    }
}

void EnsureRenderNodes() {
    EnsureNode(&::g_RenderInit_471f74, &::g_RenderNode_471f78,
               reinterpret_cast<void*>(0x00421BECu), 1, 0);
    EnsureNode(&::g_RenderInit_471f70, &::g_RenderNode_471f80,
               reinterpret_cast<void*>(0x00421BC8u), 0, 0);
    EnsureNode(&::g_RenderInit_471f6c, &::g_RenderNode_471f88,
               reinterpret_cast<void*>(0x00421C10u), 1, 0);
    EnsureNode(&::g_RenderInit_471f68, &::g_RenderNode_471f90,
               reinterpret_cast<void*>(0x00421C58u), 1, 0);
    EnsureNode(&::g_RenderInit_471f64, &::g_RenderNode_471f98,
               reinterpret_cast<void*>(0x00421C7Cu), 1, 0);
    EnsureNode(&::g_RenderInit_471f60, &::g_RenderNode_471fa0,
               reinterpret_cast<void*>(0x00421CB0u), 1, 0);
    EnsureNode(&::g_RenderInit_471f5c, &::g_RenderNode_471fa8,
               reinterpret_cast<void*>(0x00421C34u), 0, 0);
    EnsureNode(&::g_RenderInit_471f58, &::g_RenderNode_471fb0,
               reinterpret_cast<void*>(0x0042134Cu), 1, 1);
    EnsureNode(&::g_RenderInit_471f54, &::g_RenderNode_471fb8,
               reinterpret_cast<void*>(0x00421328u), 1, 1);
    EnsureNode(&::g_RenderInit_471f50, &::g_RenderNode_471fc0,
               reinterpret_cast<void*>(0x00421268u), 1, 1);
    EnsureNode(&::g_RenderInit_471f4c, &::g_RenderNode_471fc8,
               reinterpret_cast<void*>(0x004213A0u), 1, 1);

    if ((::g_RenderInit_471f48 & 1u) == 0 &&
        AsdFlag_TestAndSet(&::g_RenderInit_471f48) != 0) {
        ::g_RenderNode_4e9db8.vtable = reinterpret_cast<void*>(0x00421170u);
        ::g_RenderNode_4e9db8.visible = 1;
        ::g_RenderNode_4e9db8.enabled = 1;
        ::g_RenderNode_4e9db8.extra = reinterpret_cast<void*>(0x0042134Cu);
        ::g_RenderNode_4e9db8.flag_0c = 1;
        ::g_RenderNode_4e9db8.flag_0d = 1;
    }
}

void* SelectRenderNode(u32 id) {
    switch (id) {
    case 0:  return &::g_RenderNode_471f78;
    case 1:  return &::g_RenderNode_471f80;
    case 2:  return &::g_RenderNode_471f88;
    case 3:  return &::g_RenderNode_471fa0;
    case 4:  return &::g_RenderNode_4e9db8;
    case 5:  return &::g_RenderNode_471f90;
    case 6:  return &::g_RenderNode_471f98;
    case 7:  return &::g_RenderNode_471fa8;
    case 8:  return &::g_RenderNode_471fb0;
    case 9:  return &::g_RenderNode_471fc0;
    case 10: return &::g_RenderNode_471fb8;
    case 11: return &::g_RenderNode_471fc8;
    default: return nullptr;
    }
}

AsdPtrVector MakeVector(void* owner, void** block, u32 count) {
    AsdPtrVector vec{};
    vec.ctx = owner;
    vec.begin = block;
    vec.end = block;
    vec.capacity = count;
    return vec;
}

inline u32* IdArray(RenderListSource* source) {
    return source->rel_1c != 0
               ? reinterpret_cast<u32*>(reinterpret_cast<u8*>(source) + 0x1C +
                                          source->rel_1c)
               : nullptr;
}

bool RebuildList(void* allocator, AsdPtrVector* target, s32 list_count,
                 u32 list_bytes) {
    void** block = static_cast<void**>(Allocate(allocator, list_bytes, 4));
    if (block == nullptr) {
        return false;
    }
    ReplaceVector(target,
                  MakeVector(allocator, block, static_cast<u32>(list_count)));
    ResizeVector(target, list_count);
    return true;
}

}  // namespace

extern "C" s32 h18_00236958_candidate(void* ctx_raw, s32 requested) {
    auto* ctx = static_cast<RenderListContext*>(ctx_raw);
    RenderListSource* source = ctx->source;
    const s32 command_count = source->count_18;

    void** command_block = static_cast<void**>(
        Allocate(ctx->allocator, static_cast<u32>(command_count) << 2, 4));
    if (command_block == nullptr) {
        return static_cast<s32>(0x80000000u);
    }

    ReplaceVector(&ctx->commands,
                  MakeVector(ctx->allocator, command_block,
                             static_cast<u32>(command_count)));

    if (command_count > 0) {
        for (s32 i = 0; i < command_count; ++i) {
            const u32 id = IdArray(source)[i];
            EnsureRenderNodes();
            void* node = SelectRenderNode(id);

            void** end = ctx->commands.end;
            ctx->commands.end = end + 1;
            if (end != nullptr) {
                *end = node;
            }
        }
    }

    const s32 list_count = source->count_10;
    const u32 list_bytes = static_cast<u32>(list_count) << 2;

    if (!RebuildList(ctx->allocator, &ctx->list_a, list_count, list_bytes)) {
        return static_cast<s32>(0x80000000u);
    }
    if (!RebuildList(ctx->allocator, &ctx->list_b, list_count, list_bytes)) {
        return static_cast<s32>(0x80000000u);
    }
    if (!RebuildList(ctx->allocator, &ctx->list_c, list_count, list_bytes)) {
        return static_cast<s32>(0x80000000u);
    }
    if (requested != 0) {
        if (!RebuildList(ctx->allocator, &ctx->list_d, list_count, list_bytes)) {
            return static_cast<s32>(0x80000000u);
        }
    }

    return 0;
}
