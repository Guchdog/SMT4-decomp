#include "types.h"

extern "C" {
void engine_func_002c15d8(void* ctx_ptr, void* out_param, const char* query);
s32 engine_func_003decd0(void* ctx);
void* AsdMemory_func_00262ac0(u32 size);
s32 engine_func_0023b17c(void* ctx, s32 index, s32 channel);
void* AsdMemory_func_002c23f8(u32 size);
void* EnemyGrRenderer_func_0023b03c(void* obj, s32 count);
void engine_func_0035729c(void* obj, const void* attr_desc, void* ctx, s32 index, s32 channel);
}

namespace h18_00349c70 {

constexpr u32 kShaderLookupBase = 0x0047E54Cu;
constexpr u32 kRendererAllocSize = 0x7ACu;

struct AttrQuery {
    u8 flags[4];
    u32 value;
};

struct AttrDescTable {
    u8 count;
    u8 pad_01[3];
    u8 usages[4];
    u32 reserved[2];
    AttrQuery* ptrs[12];
};

struct RenderChannelOut {
    u32 reserved_00;
    void** col_arr;
    void** pos_arr;
    void** tex_arr;
    s32 count;
};

inline AttrQuery make_attr_query() {
    AttrQuery q;
    q.flags[0] = 0;
    q.flags[1] = 1;
    q.flags[2] = 0xFF;
    q.flags[3] = 0xFF;
    q.value = 0;
    return q;
}

inline void init_channel_renderer(
    void** arr, s32 index, s32 channel, void* ctx, const AttrDescTable* attr_desc) {
    s32 n = engine_func_0023b17c(ctx, index, channel);
    if (n != 0) {
        void* obj = AsdMemory_func_002c23f8(kRendererAllocSize);
        if (obj != nullptr) {
            obj = EnemyGrRenderer_func_0023b03c(obj, n);
        }
        arr[index] = obj;
        engine_func_0035729c(obj, attr_desc, ctx, index, channel);
    }
}

}  // namespace h18_00349c70

extern "C" void func_00349c70(void* out, void* ctx) {
    using namespace h18_00349c70;

    auto* out_desc = static_cast<RenderChannelOut*>(out);
    void* shader_ctx = reinterpret_cast<void*>(kShaderLookupBase + 8u);

    AttrQuery pos_attr = make_attr_query();
    AttrQuery col_attr = make_attr_query();
    AttrQuery tex_attr = make_attr_query();

    engine_func_002c15d8(shader_ctx, &pos_attr, "Position");
    engine_func_002c15d8(shader_ctx, &col_attr, "Color");
    engine_func_002c15d8(shader_ctx, &tex_attr, "aTexCoord");

    AttrDescTable attr_desc;
    for (u32 i = 0; i < sizeof(AttrDescTable) / sizeof(u32); ++i) {
        reinterpret_cast<volatile u32*>(&attr_desc)[i] = 0;
    }
    attr_desc.count = 3;
    attr_desc.usages[0] = 7;
    attr_desc.usages[1] = 0x0F;
    attr_desc.usages[2] = 0x0B;
    attr_desc.ptrs[0] = &tex_attr;
    attr_desc.ptrs[1] = &col_attr;
    attr_desc.ptrs[2] = &pos_attr;

    s32 count = engine_func_003decd0(ctx);
    out_desc->count = count;
    out_desc->pos_arr = static_cast<void**>(AsdMemory_func_00262ac0(static_cast<u32>(count) << 2));
    out_desc->col_arr = static_cast<void**>(AsdMemory_func_00262ac0(static_cast<u32>(out_desc->count) << 2));
    out_desc->tex_arr = static_cast<void**>(AsdMemory_func_00262ac0(static_cast<u32>(out_desc->count) << 2));

    for (s32 i = 0; i < out_desc->count; ++i) {
        out_desc->pos_arr[i] = nullptr;
        out_desc->col_arr[i] = nullptr;
        out_desc->tex_arr[i] = nullptr;
    }

    for (s32 i = 0; i < out_desc->count; ++i) {
        init_channel_renderer(out_desc->pos_arr, i, 5, ctx, &attr_desc);
        init_channel_renderer(out_desc->col_arr, i, 4, ctx, &attr_desc);
        init_channel_renderer(out_desc->tex_arr, i, 6, ctx, &attr_desc);
    }
}
