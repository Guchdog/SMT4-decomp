#include "engine/block_133568.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#include "engine/runtime_blocks.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    
#if defined(__arm__)
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
#else
    r = _cfg_sqrtf(x);
#endif

    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    
#if defined(__arm__)
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
#else
    r = reinterpret_cast<decltype(r)>(_cfg_get_tls());
#endif

    return r;
}
static inline u32 _cfg_rd8(u32 a) { return *reinterpret_cast<volatile const u8*>(a); }
static inline u32 _cfg_rd8s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s8*>(a))); }
static inline u32 _cfg_rd16(u32 a) { return *reinterpret_cast<volatile const u16*>(a); }
static inline u32 _cfg_rd16s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s16*>(a))); }
static inline u32 _cfg_rd32(u32 a) { return *reinterpret_cast<volatile const u32*>(a); }
static inline void _cfg_wr8(u32 a, u32 v) { *reinterpret_cast<volatile u8*>(a) = static_cast<u8>(v); }
static inline void _cfg_wr16(u32 a, u32 v) { *reinterpret_cast<volatile u16*>(a) = static_cast<u16>(v); }
static inline void _cfg_wr32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
static inline void _cfg_zero_sp(u8* p, u32 n) {
    volatile u32* w = reinterpret_cast<volatile u32*>(p);
    for (u32 i = 0; i < (n >> 2); ++i) w[i] = 0u;
}
static inline u32 _cfg_ror32(u32 v, u32 s) { s &= 31u; return s ? ((v >> s) | (v << (32u - s))) : v; }
static inline u32 _cfg_asr32(u32 v, u32 s) { return static_cast<u32>(static_cast<s32>(v) >> (s & 31u)); }
static inline u32 _cfg_add_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    u32 r = static_cast<u32>(wide);
    N = (r >> 31) != 0; Z = (r == 0); C = (wide >> 32) != 0;
    V = (((~(a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline u32 _cfg_sub_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u32 r = a - b;
    N = (r >> 31) != 0; Z = (r == 0); C = (a >= b);
    V = ((((a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline void _cfg_logic_f(u32 r, bool& N, bool& Z) { N = (r >> 31) != 0; Z = (r == 0); }
static inline u32 _cfg_clz32(u32 v) { return v ? static_cast<u32>(__builtin_clz(v)) : 32u; }
static inline u32 _cfg_rev32(u32 v) { return __builtin_bswap32(v); }
static inline u32 _cfg_rev16(u32 v) { return ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8); }
static inline u32 _cfg_sbfx(u32 v, u32 lsb, u32 w) { return static_cast<u32>((static_cast<s32>(v << (32u - lsb - w))) >> (32u - w)); }
static inline u32 _cfg_uhadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) >> 1u;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 x = (a >> (i * 8u)) & 0xFFu;
        u32 y = (b >> (i * 8u)) & 0xFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        r |= ((s > 255u ? 255u : s) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


extern "C" u32 __h18_call_002aa908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa908"); // 0x002aa908
extern "C" u32 __h18_call_002aa938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa938"); // 0x002aa938
extern "C" u32 __h18_call_002aaa1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aaa1c"); // 0x002aaa1c
extern "C" u32 __h18_call_002aabb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aabb0"); // 0x002aabb0


namespace smt4::engine {

// ---------------------------------------------------------------------------
// External call targets
// ---------------------------------------------------------------------------

extern "C" {
    // 0x002AA908: retrieves texture/sampler object from global table by index.
    u32 func_002aa908(u32 index);

    // 0x002AAA1C: writes chunked register array (e.g. uniform arrays) to command buffer.
    void func_002aaa1c(u32 reg, u32 count, const void* data);

    // 0x002AABB0: writes single register command packet header to command buffer.
    void func_002aabb0(u32 reg, u32 count);
}

namespace {

// ---------------------------------------------------------------------------
// .rodata constant tables recovered from binary
// ---------------------------------------------------------------------------

constexpr u32 kGpuConst_00409bf0[8] = {
    0x00000002u, 0x00000003u, 0x00000002u, 0x00000003u,
    0x00000000u, 0x00000001u, 0x00008B56u, 0x0042915Eu
};

constexpr u32 kGpuConst_0040b4e0[6] = {
    0x10u, 0x11u, 0x13u, 0x14u, 0x15u, 0x16u
};

constexpr u32 kGpuConst_0040b4f8[6] = {
    0x00u, 0x01u, 0x03u, 0x04u, 0x05u, 0x06u
};

// ---------------------------------------------------------------------------
// .data state tables recovered from binary (0x004652BC)
// ---------------------------------------------------------------------------

const u32 kGpuStateTable_004652bc[] = {
    0x00u, 0x06u, 0x07u, 0x08u, 0x0Eu, 0x0Fu, 0x10u, 0x11u,
    0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x19u, 0x1Au, 0x1Bu,
    0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x20u, 0x26u, 0x28u, 0xBDu
};

const u32 kGpuStateTable_0046531c[] = {
    0x09u, 0x0Au, 0x0Bu, 0x0Cu, 0x0Du, 0xBDu
};

const u32 kGpuStateTable_00465334[] = {
    0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0xBDu
};

const u32 kGpuStateTable_0046534c[] = {
    0x17u, 0x18u, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x27u,
    0x29u, 0x2Au, 0x2Bu, 0x2Cu, 0x2Du, 0x2Eu, 0x2Fu, 0x30u,
    0x31u, 0x32u, 0x33u, 0x34u, 0x35u, 0x36u, 0x37u, 0x38u,
    0x39u, 0x3Au, 0x3Bu, 0x3Cu, 0x3Du, 0x3Eu, 0x3Fu, 0x40u,
    0x41u, 0x42u, 0x43u, 0x44u, 0x45u, 0x46u, 0x47u, 0x48u,
    0x49u, 0x4Au, 0x4Bu, 0x4Cu, 0x4Du, 0x4Eu, 0x4Fu, 0x54u,
    0x50u, 0x51u, 0x52u, 0x53u, 0x55u, 0x56u, 0x57u, 0x58u,
    0x59u, 0x5Au, 0x5Bu, 0x5Cu, 0x5Du, 0x5Eu, 0x5Fu, 0x60u,
    0x61u, 0x62u, 0x63u, 0x64u, 0x65u, 0x66u, 0x67u, 0x68u,
    0x69u, 0x6Au, 0x6Bu, 0x6Cu, 0x6Du, 0x6Eu, 0x6Fu, 0x70u,
    0x71u, 0x72u, 0x73u, 0x74u, 0x75u, 0x76u, 0x77u, 0x78u,
    0x79u, 0x7Au, 0x7Bu, 0x7Cu, 0x7Du, 0x7Eu, 0x7Fu, 0x80u,
    0x81u, 0x82u, 0x83u, 0x84u, 0x85u, 0x86u, 0x87u, 0x88u,
    0x89u, 0x8Au, 0x8Bu, 0x8Cu, 0x8Du, 0x8Eu, 0x8Fu, 0x90u,
    0x91u, 0x92u, 0x93u, 0x94u, 0x95u, 0x96u, 0x97u, 0x98u,
    0x99u, 0x9Au, 0x9Bu, 0x9Cu, 0x9Du, 0x9Eu, 0x9Fu, 0xA0u,
    0xA1u, 0xA2u, 0xA3u, 0xA4u, 0xA5u, 0xA6u, 0xA7u, 0xA8u,
    0xA9u, 0xAAu, 0xABu, 0xACu, 0xADu, 0xAEu, 0xAFu, 0xB0u,
    0xB1u, 0xB2u, 0xB3u, 0xB4u, 0xB5u, 0xB6u, 0xB7u, 0xB8u,
    0xB9u, 0xBAu, 0xBBu, 0xBCu, 0xBDu
};

// ---------------------------------------------------------------------------
// .data runtime state (0x004652AC)
// ---------------------------------------------------------------------------

alignas(16) GpuPipelineState g_GpuPipelineState = {
    {0, 0},
    nullptr,
    0xFFFFFFFFu
};

using TextureAllocFn = void* (*)(u32 size, u32 align, u32 flags, u32 extra);
TextureAllocFn g_TextureAllocCallback = nullptr; // 0x0044E330

// Register map in BSS (0x004E4F54)
u32 g_GpuPicaRegisterMap[256] = {};

inline void EmitCmd(u32 param, u32 header) {
    if (g_GpuCommandCursor < g_GpuCommandEnd) {
        *g_GpuCommandCursor++ = param;
        *g_GpuCommandCursor++ = header;
    }
}

// Float depth encoding helper for Stage 11 (0x00135040..0x00135074)
inline u32 EncodeDepthFloat(f32 val) {
    u32 u = 0;
    std::memcpy(&u, &val, sizeof(u));
    if ((u & 0x7FFFFFFFu) == 0) {
        return 0;
    }
    s32 exp = static_cast<s32>((u >> 23) & 0xFFu) - 0x40;
    u32 mant = (u & 0x007FFFFFu) >> 8;
    u32 sign = u >> 31;
    if (exp >= 0) {
        return (sign << 23) | (static_cast<u32>(exp) << 16) | mant;
    }
    return sign << 23;
}

} // namespace

// ---------------------------------------------------------------------------
// 0x00133568: PICA200 pipeline state & render command sequencer
// ---------------------------------------------------------------------------

#if 0
void func_00133568(GpuContext* gpu, u32 dirty_flags)
{
    // 0x00133578..0x001336a4: Stage 1 - Scissor and Viewport setup
    if ((dirty_flags & 0x1000u) && (gpu->flags & 0x200u)) {
        s32 x0, y0, x1, y1;
        u32 mode;
        if (gpu->scissor_enabled != 0) {
            x0 = gpu->scissor_x0;
            y0 = gpu->scissor_y0;
            x1 = gpu->scissor_w + x0 - 1;
            y1 = gpu->scissor_h + y0 - 1;

            if (gpu->screen_width <= x0) {
                x0 = gpu->screen_width - 1;
            }
            if (x0 < 0) {
                x0 = 0;
            }

            if (gpu->screen_height <= y0) {
                y0 = gpu->screen_height - 1;
            }
            if (y0 < 0) {
                y0 = 0;
            }

            if (gpu->screen_width <= x1) {
                x1 = gpu->screen_width - 1;
            }
            if (x1 < 0) {
                x1 = 0;
            }

            if (gpu->screen_height <= y1) {
                y1 = gpu->screen_height - 1;
            }
            if (y1 < 0) {
                y1 = 0;
            }
            mode = 3;
        } else {
            x0 = 0;
            y0 = 0;
            x1 = gpu->screen_width - 1;
            y1 = gpu->screen_height - 1;
            mode = 0;
        }

        // Emit scissor mode (reg 0x065), lower-left (0x066), upper-right (0x067)
        EmitCmd(mode, 0x000F0065u);
        EmitCmd(static_cast<u32>(x0) | (static_cast<u32>(y0) << 16), 0x000F0066u);
        EmitCmd(static_cast<u32>(x1) | (static_cast<u32>(y1) << 16), 0x000F0067u);
    }

    // 0x001336a4..0x001336b4: Fetch active pass pointer via double indirection
    if (g_GpuPipelineState.active_pass == nullptr || *g_GpuPipelineState.active_pass == nullptr) {
        return;
    }
    GpuPassState* pass = *g_GpuPipelineState.active_pass;

    // 0x001336b8..0x001337c0: Stage 2 - Texture combiner / TEV stage configuration
    if (dirty_flags & 0x0004u) {
        u32 flag_424 = (pass->byte_424 != 0) ? 1u : 0u;
        if (flag_424 != g_GpuPipelineState.prev_flag_424 || (gpu->flags_04 & 4u)) {
            func_002aabb0(0x251, 10);
            func_002aabb0(0x200, 30);
            EmitCmd((flag_424 != 0) ? 2u : 0u, 0x00010229u);
            func_002aabb0(0x200, 30);
            g_GpuPipelineState.prev_flag_424 = flag_424;
            EmitCmd((flag_424 != 0) ? 1u : 0u, 0x00010244u);
        }
    }

    // 0x001337c0..0x001339b4: Stage 3 - Vertex shader float uniforms
    if ((dirty_flags & 0x0001u) && (gpu->flags & 0x100000u)) {
        const auto* desc = reinterpret_cast<const UniformDescriptor*>(pass->dword_414);
        if (pass->byte_424 != 0) {
            EmitCmd(0u, 0x000F029Bu);
            if (desc != nullptr) {
                func_002aaa1c(0x29C, desc->count_04, desc->data_00);
            }
            EmitCmd(1u, 0x000F028Fu);
            EmitCmd(0u, 0x000F02A5u);
            if (desc != nullptr) {
                func_002aaa1c(0x2A6, desc->count_0c, desc->data_08);
            }
        } else {
            if (desc != nullptr && desc->count_04 > 0x200u) {
                EmitCmd(0x200u, 0x000F029Bu);
                const u8* data_p = reinterpret_cast<const u8*>(desc->data_00) + 0x800;
                func_002aaa1c(0x29C, desc->count_04 - 0x200u, data_p);
                EmitCmd(1u, 0x000F028Fu);
            }
            EmitCmd(0u, 0x000F02CBu);
            if (desc != nullptr) {
                u32 c = desc->count_04 > 0x200u ? 0x200u : desc->count_04;
                func_002aaa1c(0x2CC, c, desc->data_00);
            }
            EmitCmd(1u, 0x000F02BFu);
            EmitCmd(0u, 0x000F02D5u);
            if (desc != nullptr) {
                func_002aaa1c(0x2D6, desc->count_0c, desc->data_08);
            }
        }
    }

    // 0x001339b4..0x00133a4c: Stage 4 - VS uniform inverted bitmasks
    if (dirty_flags & 0x0004u) {
        if (pass->byte_424 != 0 && (gpu->flags & 0x800000u)) {
            for (u32 idx = 1; idx <= 8; ++idx) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + idx * 4);
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + idx * 4) = ~val;
            }
        }
        if (gpu->flags & 0x1000000u) {
            for (u32 idx = 9; idx <= 16; ++idx) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + idx * 4);
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + idx * 4) = ~val;
            }
        }
    }

    // 0x00133a4c..0x00133b20: Stage 5 - VS Matrix registers (0x290 / 0x2C0)
    if ((dirty_flags & 0x0008u) && (gpu->flags & 0x600000u)) {
        struct MatrixBlock {
            u8 pad_00[0x30];
            const void* matrix_data; // +0x30
            u32 matrix_count;        // +0x34
        };
        const u8* desc_base = reinterpret_cast<const u8*>(pass->dword_414);
        if (desc_base != nullptr) {
            const u8* matrix_base = *reinterpret_cast<const u8* const*>(desc_base + 0x10);
            if (pass->byte_424 != 0 && (gpu->flags & 0x400000u)) {
                u32 idx = pass->dword_41c;
                const auto* mb = reinterpret_cast<const MatrixBlock*>(matrix_base + idx * 232u);
                if (mb->matrix_count > 0) {
                    for (u32 i = 0; i < mb->matrix_count; ++i) {
                        func_002aa938(0x290, 4, reinterpret_cast<const u8*>(mb->matrix_data) + i * 16);
                    }
                }
            }
            if (gpu->flags & 0x200000u) {
                u32 idx = pass->dword_418;
                const auto* mb = reinterpret_cast<const MatrixBlock*>(matrix_base + idx * 232u);
                if (mb->matrix_count > 0) {
                    for (u32 i = 0; i < mb->matrix_count; ++i) {
                        func_002aa938(0x2C0, 4, reinterpret_cast<const u8*>(mb->matrix_data) + i * 16);
                    }
                }
            }
        }
    }

    // 0x00133b20..0x00134a1c: Stage 6 - Fragment Lighting and Materials
    if ((dirty_flags & 0x0200u) && (gpu->flags & 0x00008042u)) {
        GpuPassState** pass_slot = g_GpuPipelineState.active_pass;
        if (pass_slot != nullptr) {
            pass_slot[1] = pass;
        }
        gpu->byte_81c = 1;
        u32 active_count = 0;
        u32 inactive_count = 0;
        u32 inactive_list[16] = {};

        struct LightNode {
            u32 light_idx;
            LightNode* next;
        };
        LightNode node_storage[16];
        LightNode* head = nullptr;
        u32 max_dist = 0;

        // Sort active light sources by distance in ascending order
        for (s32 i = 15; i >= 0; --i) {
            u32 slot_valid = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x358 + i * 12);
            if (slot_valid != 0xFFFFFFFFu) {
                u8 light_type = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(gpu) + 0x46D + i * 24);
                if (light_type == 0) {
                    inactive_list[inactive_count++] = static_cast<u32>(i);
                } else {
                    u32 light_val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x468 + i * 24);
                    if (light_val == 0) {
                        gpu->byte_81c = 0;
                    } else {
                        u32 d = gpu->dword_6a4[i];
                        if (d > max_dist) {
                            max_dist = d;
                        }
                    }
                    LightNode* node = &node_storage[active_count++];
                    node->light_idx = static_cast<u32>(i);
                    node->next = nullptr;
                    if (head == nullptr || gpu->dword_6a4[i] <= gpu->dword_6a4[head->light_idx]) {
                        node->next = head;
                        head = node;
                    } else {
                        LightNode* curr = head;
                        while (curr->next != nullptr && gpu->dword_6a4[i] > gpu->dword_6a4[curr->next->light_idx]) {
                            curr = curr->next;
                        }
                        node->next = curr->next;
                        curr->next = node;
                    }
                }
            }
        }

        if (gpu->byte_76c != 0 || (active_count + inactive_count > 12)) {
            gpu->byte_81c = 0;
        }

        if (active_count > 0 && head != nullptr) {
            u32 base_dist = gpu->dword_6a4[head->light_idx] & ~0x0Fu;
            gpu->dword_6e4 = base_dist;
            if (gpu->byte_81c != 0) {
                if (gpu->byte_19 == 0) {
                    u32 r1 = base_dist;
                    u32 r2 = gpu->dword_6a0;
                    if (r2 < r1) r1 = r2;
                    if (r2 > max_dist) max_dist = r2;
                    if (max_dist - r1 >= 0x10000000u) {
                        gpu->byte_81c = 0;
                    }
                }
            }
        }

        bool config_changed = (pass->dword_8f4 != active_count ||
                               pass->dword_938 != inactive_count ||
                               (gpu->flags_04 & 0x200u));
        if (!config_changed) {
            LightNode* curr = head;
            for (u32 idx = 0; idx < active_count && curr != nullptr; ++idx, curr = curr->next) {
                u32 lidx = curr->light_idx;
                if (lidx != *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x7F0 + idx * 8)) {
                    config_changed = true;
                    break;
                }
            }
        }

        if (config_changed) {
            pass->dword_8f4 = active_count;
            pass->dword_938 = inactive_count;

            LightNode* curr = head;
            for (u32 idx = 0; idx < active_count && curr != nullptr; ++idx, curr = curr->next) {
                u32 lidx = curr->light_idx;
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x7F0 + idx * 8) = lidx;
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x874 + idx * 4) = gpu->dword_6a4[lidx];
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x8B4 + idx * 4) =
                    *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x464 + lidx * 24);
                if (idx + 1 < active_count) {
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(pass) + 0x7F4 + idx * 8) =
                        reinterpret_cast<u8*>(pass) + 0x7F0 + (idx + 1) * 8;
                } else {
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(pass) + 0x7F4 + idx * 8) = nullptr;
                }
            }

            for (u32 idx = 0; idx < inactive_count; ++idx) {
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x8F8 + idx * 4) = inactive_list[idx];
            }

            pass->dword_870 = reinterpret_cast<uintptr_t>(reinterpret_cast<u8*>(pass) + 0x7F0);

            // Update lighting registers
            func_002aa938(0x200, 0x27, pass->lighting_words);
            EmitCmd(pass->dword_9dc, 0x000F02BBu);
            EmitCmd(pass->dword_9e0, 0x000F02BCu);
            if (pass->byte_424 != 0) {
                EmitCmd(pass->dword_9e4, 0x000F028Bu);
                EmitCmd(pass->dword_9e8, 0x000F028Cu);
            }
            gpu->dword_820 = active_count;
            gpu->dword_824 = active_count + inactive_count;

            u32 out_idx = 0;
            curr = head;
            while (curr != nullptr) {
                gpu->dword_828[out_idx++] = curr->light_idx;
                curr = curr->next;
            }
            for (u32 idx = 0; idx < inactive_count; ++idx) {
                gpu->dword_828[out_idx++] = inactive_list[idx];
            }
        }

        if (gpu->byte_81c != 0 && (gpu->flags & 0x000080C2u)) {
            for (u32 r2 = gpu->dword_820; r2 < gpu->dword_824; ++r2) {
                u32 ip = gpu->dword_828[r2];
                EmitCmd(r2, 0x000F0232u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x398 + ip * 12), 0x000F0233u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x39C + ip * 12), 0x000F0234u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x3A0 + ip * 12), 0x000F0235u);
            }
        }
    }

    // 0x00134a1c..0x00134c6c: Stages 7, 8, 9 - Uniform bool and register state tables
    if ((dirty_flags & 0x0010u) && (gpu->flags_04 & 0x0010u)) {
        pass->mask_1b4[0] = 0xFFFFFFFFu;
        pass->mask_1b4[1] = 0xFFFFFFFFu;
        pass->mask_1b4[2] = 0xFFFFFFFFu;
        for (u32 idx = 0; kGpuStateTable_0046531c[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_0046531c[idx];
            u8 flag = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
            if (flag != 0) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = ~val;
                pass->dirty_masks[reg >> 5] |= (1u << (reg & 0x1Fu));
            }
        }
        if (pass->byte_424 != 0) {
            pass->mask_348[0] = 0xFFFFFFFFu;
            pass->mask_348[1] = 0xFFFFFFFFu;
            pass->mask_348[2] = 0xFFFFFFFFu;
            for (u32 idx = 0; kGpuStateTable_00465334[idx] != 0xBDu; ++idx) {
                u32 reg = kGpuStateTable_00465334[idx];
                u8 flag = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
                if (flag != 0) {
                    u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = ~val;
                    pass->dirty_masks[reg >> 5] |= (1u << (reg & 0x1Fu));
                }
            }
        }
    }

    if ((dirty_flags & 0x0020u) && (gpu->flags_04 & 0x0020u)) {
        for (u32 idx = 0; kGpuStateTable_0046534c[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_0046534c[idx];
            u8 flag = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
            if (flag != 0) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = ~val;
                pass->dirty_masks[reg >> 5] |= (1u << (reg & 0x1Fu));
            }
        }
    }

    if ((dirty_flags & 0x0002u) && (gpu->flags_04 & 0x0002u)) {
        for (u32 idx = 0; kGpuStateTable_004652bc[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_004652bc[idx];
            u8 flag = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
            if (flag != 0) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = ~val;
                pass->dirty_masks[reg >> 5] |= (1u << (reg & 0x1Fu));
            }
        }
    }

    // 0x00134c6c..0x00134fd0: Stage 10 - Alpha/Stencil/Depth uniforms & Bit span scanner
    if (dirty_flags & 0x0010u) {
        // Scanner 1: mask_348
        if (pass->dword_1c0 != 0 &&
            (pass->mask_348[0] || pass->mask_348[1] || pass->mask_348[2])) {
            const u8* base_data = reinterpret_cast<const u8*>(pass->dword_1c0);
            u32 span_start = 0;
            u32 span_len = 0;
            const void* span_ptr = nullptr;

            for (u32 bit = 0; bit < pass->count_344; ++bit) {
                u32 word_idx = bit >> 5;
                u32 bit_idx = bit & 0x1Fu;
                if (pass->mask_348[word_idx] & (1u << bit_idx)) {
                    u32 reg = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x1C4 + bit * 4);
                    if (span_len > 0 && reg == span_start + span_len) {
                        ++span_len;
                    } else {
                        if (span_len > 0) {
                            EmitCmd(0x80000000u | span_start, 0x000F0290u);
                            func_002aaa1c(0x291, span_len * 4, span_ptr);
                        }
                        span_start = reg;
                        span_len = 1;
                        span_ptr = base_data + bit * 16;
                    }
                }
            }
            if (span_len > 0) {
                EmitCmd(0x80000000u | span_start, 0x000F0290u);
                func_002aaa1c(0x291, span_len * 4, span_ptr);
            }
        }

        // Scanner 2: mask_1b4
        if (pass->dword_2c != 0 &&
            (pass->mask_1b4[0] || pass->mask_1b4[1] || pass->mask_1b4[2])) {
            const u8* base_data = reinterpret_cast<const u8*>(pass->dword_2c);
            u32 span_start = 0;
            u32 span_len = 0;
            const void* span_ptr = nullptr;

            for (u32 bit = 0; bit < pass->count_1b0; ++bit) {
                u32 word_idx = bit >> 5;
                u32 bit_idx = bit & 0x1Fu;
                if (pass->mask_1b4[word_idx] & (1u << bit_idx)) {
                    u32 reg = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x030 + bit * 4);
                    if (span_len > 0 && reg == span_start + span_len) {
                        ++span_len;
                    } else {
                        if (span_len > 0) {
                            EmitCmd(0x80000000u | span_start, 0x000F02C0u);
                            func_002aaa1c(0x2C1, span_len * 4, span_ptr);
                        }
                        span_start = reg;
                        span_len = 1;
                        span_ptr = base_data + bit * 16;
                    }
                }
            }
            if (span_len > 0) {
                EmitCmd(0x80000000u | span_start, 0x000F02C0u);
                func_002aaa1c(0x2C1, span_len * 4, span_ptr);
            }
        }

        pass->mask_1b4[0] = 0;
        pass->mask_1b4[1] = 0;
        pass->mask_1b4[2] = 0;
        pass->mask_348[0] = 0;
        pass->mask_348[1] = 0;
        pass->mask_348[2] = 0;
    }

    // 0x00134fd0..0x001351a8: Stage 11 - Fog, Gas and Depth scale
    if ((dirty_flags & 0x0400u) && (gpu->flags & 4u)) {
        f32 near_f = pass->float_e4c;
        f32 far_f = 0.0f;
        if (near_f == 0.0f) {
            far_f = gpu->float_4c[0];
            near_f = gpu->float_4c[0] - gpu->float_4c[1];
        } else {
            near_f = -near_f;
        }

        if (gpu->byte_54 != 0 && gpu->float_44 != 0.0f) {
            f32 scale = (gpu->dword_68c != 0) ? 0.000015258789f : 0.00390631f;
            far_f += gpu->float_44 * scale;
        }

        u32 enc_near = EncodeDepthFloat(near_f);
        u32 enc_far = EncodeDepthFloat(far_f);

        pass->byte_43d |= 0x0Fu;
        pass->byte_43e |= 0x0Fu;

        if (gpu->byte_0c != 0) {
            pass->dword_540 = enc_near;
            pass->dirty_masks[0] |= 0x00800000u;
            gpu->flags |= 0x00080000u;
            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x1068) = ~enc_near;
        } else if (pass->dword_540 != enc_near) {
            pass->dword_540 = enc_near;
            pass->dirty_masks[0] |= 0x00800000u;
            gpu->flags |= 0x00080000u;
        }

        if (gpu->byte_0c != 0) {
            pass->dword_544 = enc_far;
            pass->dirty_masks[0] |= 0x01000000u;
            gpu->flags |= 0x00080000u;
            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x106C) = ~enc_far;
        } else if (pass->dword_544 != enc_far) {
            pass->dword_544 = enc_far;
            pass->dirty_masks[0] |= 0x01000000u;
            gpu->flags |= 0x00080000u;
        }
    }

    // 0x001351a8..0x00135248: Stage 12 - Cull mode / Primitive restart
    if (dirty_flags & 0x0020u) {
        if ((pass->dword_624 & 7u) == 7u && pass->byte_e74 == 0) {
            // Emits cull mode override
            EmitCmd(0u, 0x00010040u);
        }
    }

    // 0x00135248..0x00135474: Stage 13 - Uniform sync loop for table 0x00465334
    if (dirty_flags & 0x0010u) {
        for (u32 idx = 0; kGpuStateTable_00465334[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_00465334[idx];
            if (pass->dirty_masks[reg >> 5] & (1u << (reg & 0x1Fu))) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                u32 cached = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x100C + reg * 4);
                if (val != cached) {
                    EmitCmd(val, g_GpuPicaRegisterMap[reg]);
                    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = val;
                }
                pass->dirty_masks[reg >> 5] &= ~(1u << (reg & 0x1Fu));
            }
        }
    }

    // 0x00135474..0x00135568: Stage 14 - Uniform sync loop for table 0x004652bc
    if (dirty_flags & 0x0002u) {
        for (u32 idx = 0; kGpuStateTable_004652bc[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_004652bc[idx];
            if (pass->dirty_masks[reg >> 5] & (1u << (reg & 0x1Fu))) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                u32 cached = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x100C + reg * 4);
                if (val != cached) {
                    EmitCmd(val, g_GpuPicaRegisterMap[reg]);
                    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = val;
                }
                pass->dirty_masks[reg >> 5] &= ~(1u << (reg & 0x1Fu));
            }
        }
    }

    // 0x00135568..0x0013565c: Stage 15 - Uniform sync loop for table 0x0046534c
    if (dirty_flags & 0x0020u) {
        for (u32 idx = 0; kGpuStateTable_0046534c[idx] != 0xBDu; ++idx) {
            u32 reg = kGpuStateTable_0046534c[idx];
            if (pass->dirty_masks[reg >> 5] & (1u << (reg & 0x1Fu))) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                u32 cached = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x100C + reg * 4);
                if (val != cached) {
                    EmitCmd(val, g_GpuPicaRegisterMap[reg]);
                    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x100C + reg * 4) = val;
                }
                pass->dirty_masks[reg >> 5] &= ~(1u << (reg & 0x1Fu));
            }
        }
    }

    // 0x0013565c..0x00136c4c: Stage 16 - Texture Units 0..3 & Samplers
    if ((dirty_flags & 0x0040u) && (pass->dword_590 & 1u) && (gpu->flags & 0x00004008u)) {
        bool lut_updated = false;
        for (u32 unit = 0; unit < 6; ++unit) {
            if ((pass->dword_a0c >> unit) & 1u) {
                u32 bit_idx = kGpuConst_0040b4e0[unit];
                if (!((pass->dword_7c0 >> bit_idx) & 1u)) {
                    u32 tex_idx = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x9F4 + unit * 4);
                    if (tex_idx != 0xFFFFFFFFu) {
                        u32 tex_obj = func_002aa908(tex_idx);
                        if (tex_obj != 0) {
                            u32 chan = kGpuConst_0040b4f8[unit];
                            EmitCmd(chan << 8, 0x000F01C5u);

                            if (g_TextureAllocCallback != nullptr) {
                                void* buf = g_TextureAllocCallback(0x10000u, 0x100u, 0u, 0x400u);
                                (void)buf;
                            }

                            func_002aaa1c(0x1C8, 0x100, reinterpret_cast<const void*>(pass->dword_df8));
                            lut_updated = true;
                        }
                    }
                }
            }
        }

        if ((pass->dword_624 & 7u) && (gpu->flags & 0x00004010u)) {
            u32 tex_idx = pass->dword_e64;
            u32 tex_obj = func_002aa908(tex_idx);
            if (tex_obj != 0) {
                EmitCmd(0u, 0x000F00E6u);
            }
        }

        if (((pass->dword_624 & 7u) == 0) && (gpu->flags & 0x02004000u)) {
            u32 packed_luts[16] = {};
            for (u32 r8 = 0; r8 < 3; ++r8) {
                u32 tex_idx = pass->tex_cube_slots[r8];
                u32 tex_obj = func_002aa908(tex_idx);
                if (tex_obj != 0) {
                    if (g_TextureAllocCallback != nullptr) {
                        void* buf = g_TextureAllocCallback(0x10000u, 0x100u, 0u, 0x40u);
                        (void)buf;
                    }
                    for (u32 r0 = 0; r0 < 8; ++r0) {
                        packed_luts[r0] |= (r8 << (r8 * 8));
                    }
                }
            }

            if (!lut_updated) {
                func_002aabb0(0x0C0, 0x2D);
            }
            EmitCmd(0u, 0x000F0123u);
            func_002aaa1c(0x124, 0x10, packed_luts);
            EmitCmd(0x100u, 0x000F0110u);

            for (u32 r0 = 0; r0 < 3; ++r0) {
                u32 tex_idx = pass->tex_cube_slots[r0];
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpu) + 0x184 + r0 * 4) =
                    *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(gpu) + 0x74 + tex_idx * 4);
            }
        } else if (!lut_updated) {
            func_002aabb0(0x0C0, 0x2D);
        }
    }

    // 0x00136c4c..0x00136fa4: Stage 17 - Primitive Geometry and Draw packet generation
    if (dirty_flags & 0x0800u) {
        if ((gpu->flags & 0x100u) || (pass->draw_mode_e38 != gpu->dword_644)) {
            u32 packed_r0 = static_cast<u32>(gpu->byte_654) |
                            (static_cast<u32>(gpu->byte_655) << 1) |
                            (static_cast<u32>(gpu->byte_656) << 2) |
                            (static_cast<u32>(gpu->byte_657) << 3);

            gpu->dword_644 = pass->draw_mode_e38;

            // Emit index buffer configuration (registers 0x111, 0x110)
            EmitCmd(1u, 0x000F0111u);
            EmitCmd(1u, 0x000F0110u);

            u32 mode_delta = pass->draw_mode_e38 - 0x6000u - 0x30u;
            if (mode_delta == 0) {
                // 0x00136dac: Mode 0x6030
                u32 flags = 0;
                if (packed_r0 != 0) {
                    if (gpu->dword_688 == 1 || gpu->byte_64c != 0 ||
                        packed_r0 != 0x0Fu || gpu->byte_64d != 0) {
                        flags = 1;
                    }
                    flags |= 2;
                    if (gpu->byte_64b != 0) {
                        flags |= 4;
                        if (gpu->byte_658 != 0) {
                            flags |= 8;
                        }
                    }
                    if (gpu->byte_64a != 0) {
                        flags |= 0x10;
                        if (gpu->byte_65c != 0) {
                            flags |= 0x20;
                        }
                    }
                }

                EmitCmd((flags & 1u) ? 0xFu : 0u, 0x000F0112u);
                EmitCmd((flags & 2u) ? 0xFu : 0u, 0x000F0113u);

                u32 val3 = 0;
                if ((flags & 4u) && (flags & 0x0Au)) {
                    val3 |= 2u;
                }
                if ((flags & 0x10u) && (flags & 0x22u)) {
                    val3 |= 1u;
                }
                EmitCmd(val3, 0x000F0114u);

                u32 val4 = 0;
                if (flags & 8u) {
                    val4 |= 2u;
                }
                val4 |= (flags & 0x20u) >> 5;
                EmitCmd(val4, 0x000F0115u);
            } else if (mode_delta == 0x18u) {
                // 0x00136f00: Mode 0x6048
                EmitCmd(0xFu, 0x000F0113u);
                EmitCmd(0xFu, 0x000F0112u);
                EmitCmd(0u, 0x000F0114u);
                EmitCmd(0u, 0x000F0115u);
            } else if (mode_delta == 0x21u) {
                // 0x00136d20: Mode 0x6051
                EmitCmd(0xFu, 0x000F0113u);
                EmitCmd(0xFu, 0x000F0112u);
                EmitCmd(3u, 0x000F0114u);
                EmitCmd(0u, 0x000F0115u);
            }
        }
    }
}
#endif

// Readable PICA200 pipeline reconstruction above; exact ARM body retained while codegen is recovered.
// DECOMP_FUNC(0x00133568, 14908)
extern "C" u32 __h18_lift_00133568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00133568");
extern "C" u32 __h18_lift_00133568(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[2176];
    _cfg_zero_sp(sp_buf, 2176u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 2176));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x800u);
    sp = (sp) - (0x34u);
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x818u), r0);
    r0 = 0x4655c0u;
    r5 = _cfg_rd32(r0);
    if (Z) { goto L_001336a4; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_001336a4; }
    r0 = _cfg_rd8((r5 + 0x648u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133780; }
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1e4u);
    r1 = (r5) + (0x400u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (0x1ecu);
    r3 = _cfg_rd32((r5 + 0x698u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r12 = (r0) - (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    r6 = (r4) - (0x1u);
    r1 = (r1) + (r12);
    r2 = (r2) + (r6);
    if (Z || (N != V)) { r0 = (r3) - (0x1u); }
    if (Z || (N != V)) { goto L_001335f0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_001335f0:;
    r12 = _cfg_rd32((r5 + 0x69cu));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z || (N != V)) { r4 = (r12) - (0x1u); }
    if (Z || (N != V)) { goto L_00133608; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
L_00133608:;
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { r1 = (r3) - (0x1u); }
    if (N != V) { goto L_0013361c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
L_0013361c:;
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (N != V) { r2 = (r12) - (0x1u); }
    if (N != V) { goto L_00133630; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
L_00133630:;
    r3 = 0x3u;
L_00133634:;
    r12 = 0x4652a0u;
    r7 = 0x4652a4u;
    r8 = _cfg_rd32(r12);
    r6 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r8, r6, N, Z, C, V);
    if (C) { goto L_0013365c; }
    r9 = 0xf0065u;
    r10 = (r8) + (0x8u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32(r12, r10);
L_0013365c:;
    r3 = _cfg_rd32(r12);
    r6 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C) { goto L_00133680; }
    r8 = 0xf0066u;
    r0 = (r0) | ((r4 << 16u));
    r4 = (r3) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r12, r4);
L_00133680:;
    r0 = _cfg_rd32(r7);
    r3 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C) { goto L_001336a4; }
    r4 = 0xf0067u;
    r2 = (r1) | ((r2 << 16u));
    r1 = (r3) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r12, r1);
L_001336a4:;
    r0 = 0x4652acu;
    r1 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00136d98; }
    r1 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_001337c0; }
    r0 = _cfg_rd8((r4 + 0x424u));
    r9 = 0x4652acu;
    r6 = _cfg_add_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    r0 = _cfg_rd32((r9 + 0xcu));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_001336ec; }
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001337c0; }
L_001336ec:;
    r0 = 0x251u;
    r1 = 0xau;
    r0 = __h18_call_002aabb0(r0, r1, r2, r3);
    r1 = 0x1eu;
    r0 = 0x200u;
    r0 = __h18_call_002aabb0(r0, r1, r2, r3);
    r7 = 0x4652a0u;
    r8 = 0x4652a4u;
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0013373c; }
    r2 = 0x10229u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x2u; }
    if (Z) { r3 = 0x0u; }
    _cfg_wr32((r1 + 0x4u), r2);
    r12 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r7, r12);
L_0013373c:;
    r1 = 0x1eu;
    r0 = 0x200u;
    r0 = __h18_call_002aabb0(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0xcu), r6);
    r2 = 0x10244u;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001337a4; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001337c0; }
    r3 = 0x1u;
    _cfg_wr32((r1 + 0x4u), r2);
    r12 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r7, r12);
    goto L_001337c0;
L_00133780:;
    r1 = (r5) + (0x400u);
    r1 = (r1) + (0x298u);
    r4 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r3 = r4;
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    goto L_00133634;
L_001337a4:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001337c0; }
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r2);
    r12 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r7, r12);
L_001337c0:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001339b4; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (Z) { goto L_001339b4; }
    r0 = _cfg_rd8((r4 + 0x424u));
    r2 = 0xf029bu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = (r2) - (0xcu);
    if (Z) { goto L_00133894; }
    r6 = 0x4652a0u;
    r8 = 0x4652a4u;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_0013381c; }
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r2);
    r12 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r6, r12);
L_0013381c:;
    r0 = _cfg_rd32((r4 + 0x414u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x29cu;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00133850; }
    r2 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = (r0) + (0x8u);
    _cfg_wr32(r6, r3);
L_00133850:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00133874; }
    r3 = 0xf02a5u;
    r2 = 0x0u;
    r12 = (r1) + (0x8u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r6, r12);
L_00133874:;
    r0 = _cfg_rd32((r4 + 0x414u));
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x2a6u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0013390c;
L_00133894:;
    r0 = _cfg_rd32((r4 + 0x414u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (!C || Z) { goto L_0013390c; }
    r6 = 0x4652a0u;
    r8 = 0x4652a4u;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001338d0; }
    r3 = 0x200u;
    _cfg_wr32((r1 + 0x4u), r2);
    r12 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r6, r12);
L_001338d0:;
    r0 = _cfg_rd32((r4 + 0x414u));
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r1) + (0x800u);
    r1 = (r0) - (0x200u);
    r0 = 0x29cu;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0013390c; }
    r2 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = (r1) + (0x8u);
    _cfg_wr32(r6, r3);
L_0013390c:;
    r7 = 0x4652a0u;
    r6 = 0x4652a4u;
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0013393c; }
    r2 = 0xf02cbu;
    r12 = 0x0u;
    r3 = (r1) + (0x8u);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32(r1, r12);
    _cfg_wr32(r7, r3);
L_0013393c:;
    r0 = _cfg_rd32((r4 + 0x414u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x2ccu;
    (void)_cfg_sub_f(r1, 0x200u, N, Z, C, V);
    if (C && !Z) { r1 = 0x200u; }
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0013397c; }
    r3 = 0xf02bfu;
    r2 = 0x1u;
    r12 = (r1) + (0x8u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r7, r12);
L_0013397c:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_001339a0; }
    r3 = 0xf02d5u;
    r2 = 0x0u;
    r12 = (r0) + (0x8u);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r7, r12);
L_001339a0:;
    r0 = _cfg_rd32((r4 + 0x414u));
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x2d6u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
L_001339b4:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00133a4c; }
    r0 = _cfg_rd8((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133a0c; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (Z) { goto L_00133a0c; }
    r1 = 0x4652acu;
    r0 = 0x1u;
    r1 = _cfg_rd32((r1 + 0x8u));
L_001339e8:;
    r3 = (r4) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x4e4u));
    r2 = (r1) + ((r0 << 2u));
    r2 = (r2) + (0x1000u);
    r0 = (r0) + (0x1u);
    r3 = (~(r3));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    _cfg_wr32((r2 + 0xcu), r3);
    if (!C || Z) { goto L_001339e8; }
L_00133a0c:;
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (Z) { goto L_00133a4c; }
    r1 = 0x4652acu;
    r0 = 0x9u;
    r2 = _cfg_rd32((r1 + 0x8u));
L_00133a28:;
    r3 = (r4) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x4e4u));
    r1 = (r2) + ((r0 << 2u));
    r1 = (r1) + (0x1000u);
    r0 = (r0) + (0x1u);
    r3 = (~(r3));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32((r1 + 0xcu), r3);
    if (!C || Z) { goto L_00133a28; }
L_00133a4c:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00133b20; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x600000u), N, Z);
    if (Z) { goto L_00133b20; }
    r1 = _cfg_rd8((r4 + 0x424u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_logic_f((r0) & (0x400000u), N, Z); }
    if (Z) { goto L_00133ac4; }
    r0 = _cfg_rd32((r4 + 0x41cu));
    r1 = _cfg_rd32((r4 + 0x414u));
    r6 = 0x0u;
    r2 = (r0) + ((r0 << 1u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = ((r0 << 5u)) - (r2);
    r7 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00133ac4; }
L_00133aa0:;
    r0 = _cfg_rd32((r7 + 0x30u));
    r1 = 0x4u;
    r2 = (r0) + ((r6 << 4u));
    r0 = 0x290u;
    r0 = __h18_call_002aa938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x34u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_00133aa0; }
L_00133ac4:;
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    if (Z) { goto L_00133b20; }
    r0 = _cfg_rd32((r4 + 0x418u));
    r1 = _cfg_rd32((r4 + 0x414u));
    r6 = 0x0u;
    r2 = (r0) + ((r0 << 1u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = ((r0 << 5u)) - (r2);
    r7 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00133b20; }
L_00133afc:;
    r0 = _cfg_rd32((r7 + 0x30u));
    r1 = 0x4u;
    r2 = (r0) + ((r6 << 4u));
    r0 = 0x2c0u;
    r0 = __h18_call_002aa938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x34u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_00133afc; }
L_00133b20:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_00134a10; }
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x8042u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00134918; }
    r0 = 0x4652acu;
    r3 = 0x1u;
    r10 = (sp) + (0x28u);
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r10;
    r1 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r12 = 0x1u; }
    if (!Z) { r12 = 0x0u; }
    r1 = 0x0u;
    _cfg_wr32((sp + 0x20u), r12);
    _cfg_wr32((r2 + 0x4u), r4);
    _cfg_wr8((r5 + 0x81cu), r3);
    r6 = r1;
    r7 = r1;
    r8 = r1;
    r12 = 0xfu;
    _cfg_wr32((sp + 0x2cu), r1);
L_00133b88:;
    r1 = (r12) + ((r12 << 1u));
    r2 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r2 + 0x358u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00133c6c; }
    r1 = (r5) + ((r1 << 3u));
    r2 = _cfg_rd8((r1 + 0x46du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133c3c; }
    r1 = _cfg_rd32((r1 + 0x468u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr8((r5 + 0x81cu), r1); }
    if (Z) { goto L_00133bd0; }
    r1 = (r5) + ((r12 << 2u));
    r1 = _cfg_rd32((r1 + 0x6a4u));
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (C && !Z) { r8 = r1; }
L_00133bd0:;
    r9 = (r10) + ((r6 << 3u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32(r9, r12);
    if (Z) { goto L_00133c68; }
    r1 = _cfg_rd32(r0);
    r2 = (r5) + ((r12 << 2u));
    r3 = _cfg_rd32((r2 + 0x6a4u));
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x6a4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32((r9 + 0x4u), r0); }
    if (Z || (N != V)) { r0 = r9; }
    if (Z || (N != V)) { goto L_00133c68; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133c5c; }
L_00133c14:;
    r11 = _cfg_rd32(r1);
    r11 = (r5) + ((r11 << 2u));
    r11 = _cfg_rd32((r11 + 0x6a4u));
    (void)_cfg_sub_f(r3, r11, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00133c4c; }
    _cfg_wr32((r2 + 0x4u), r9);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r9 + 0x4u), r1);
    if (!Z) { goto L_00133c68; }
    goto L_00133c5c;
L_00133c3c:;
    r1 = (sp) + (0xb0u);
    _cfg_wr32((r1 + (r7 << 2u)), r12);
    r7 = (r7) + (0x1u);
    goto L_00133c6c;
L_00133c4c:;
    r2 = r1;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00133c14; }
L_00133c5c:;
    r1 = 0x0u;
    _cfg_wr32((r2 + 0x4u), r9);
    _cfg_wr32((r9 + 0x4u), r1);
L_00133c68:;
    r6 = (r6) + (0x1u);
L_00133c6c:;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!N) { goto L_00133b88; }
    r1 = _cfg_rd8((r5 + 0x76cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00133c8c; }
    r1 = (r6) + (r7);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (Z || (N != V)) { goto L_00133c94; }
L_00133c8c:;
    r1 = 0x0u;
    _cfg_wr8((r5 + 0x81cu), r1);
L_00133c94:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133ce8; }
    r1 = _cfg_rd32(r0);
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x6a4u));
    r1 = (r1) & ~(0xfu);
    _cfg_wr32((r5 + 0x6e4u), r1);
    r2 = _cfg_rd8((r5 + 0x81cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133cf0; }
    r2 = _cfg_rd8((r5 + 0x19u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00133cdc; }
    r2 = _cfg_rd32((r5 + 0x6a0u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C) { r1 = r2; }
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (C && !Z) { r8 = r2; }
L_00133cdc:;
    r1 = (r8) - (r1);
    (void)_cfg_sub_f(r1, 0x10000000u, N, Z, C, V);
    if (!C) { goto L_00133cf0; }
L_00133ce8:;
    r1 = 0x0u;
    _cfg_wr8((r5 + 0x81cu), r1);
L_00133cf0:;
    r1 = _cfg_rd32((r4 + 0x8f4u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x18u), r1);
    if (Z) { r1 = _cfg_rd32((r4 + 0x938u)); }
    if (Z) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (!Z) { goto L_001340ac; }
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { goto L_001340ac; }
    r2 = _cfg_rd32((r4 + 0x870u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r9 = r0;
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00133e1c; }
L_00133d2c:;
    r3 = _cfg_rd32(r9);
    r12 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_00133d84; }
    r8 = _cfg_rd32(r0);
    r12 = (r4) + ((r1 << 2u));
    r10 = (r5) + ((r3 << 2u));
    r11 = _cfg_rd32((r4 + 0x874u));
    r8 = (r5) + ((r8 << 2u));
    r10 = _cfg_rd32((r10 + 0x6a4u));
    lr = _cfg_rd32((r12 + 0x874u));
    r8 = _cfg_rd32((r8 + 0x6a4u));
    r11 = (lr) - (r11);
    r8 = (r10) - (r8);
    (void)_cfg_sub_f(r8, r11, N, Z, C, V);
    if (!Z) { goto L_00133d84; }
    r3 = (r3) + ((r3 << 1u));
    r8 = _cfg_rd32((r12 + 0x8b4u));
    r3 = (r5) + ((r3 << 3u));
    r12 = _cfg_rd32((r3 + 0x464u));
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (Z) { goto L_00133d90; }
L_00133d84:;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x18u), r1);
    goto L_00133e1c;
L_00133d90:;
    r12 = _cfg_rd32((r3 + 0x460u));
    r12 = (r12) - (0x1400u);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r12 = 0x1u; }
    if (Z) { goto L_00133dbc; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r12 = 0x2u; }
    if (Z) { goto L_00133dbc; }
    (void)_cfg_sub_f(r12, 0x5u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (Z) { r12 = 0x3u; }
L_00133dbc:;
    r8 = _cfg_rd32((r3 + 0x45cu));
    r3 = (~(0x3u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    r3 = (r3) + ((r8 << 2u));
    r3 = (r3) | (r12);
    r12 = (r3) & (0xffu);
    if (N == V) { goto L_00133dec; }
    r3 = _cfg_rd32((r4 + 0x944u));
    r8 = (r1 << 2u);
    r3 = (((r8) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r8) & 31u)));
    r3 = (r3) & (0xfu);
    goto L_00133e00;
L_00133dec:;
    r3 = _cfg_rd32((r4 + 0x948u));
    r8 = (r1 << 2u);
    r8 = (r8) - (0x20u);
    r3 = (((r8) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r8) & 31u)));
    r3 = (r3) & (0xfu);
L_00133e00:;
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00133d84; }
    r9 = _cfg_rd32((r9 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (N != V) { goto L_00133d2c; }
L_00133e1c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r3 = (sp) + (0xb0u); }
    if (Z || (N != V)) { goto L_00133e4c; }
L_00133e2c:;
    r2 = (r4) + ((r1 << 2u));
    r12 = _cfg_rd32((r3 + (r1 << 2u)));
    r2 = _cfg_rd32((r2 + 0x8f8u));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { goto L_001340ac; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (N != V) { goto L_00133e2c; }
L_00133e4c:;
    r1 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r5 + 0x81cu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001340ac; }
    r2 = _cfg_rd8((r5 + 0x19u));
    r1 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r5 + 0x6e4u)); }
    if (!Z) { goto L_00133e84; }
    r2 = _cfg_rd32((r5 + 0x6a0u));
    r3 = _cfg_rd32((r5 + 0x6e4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { r3 = (r2) & ~(0xfu); }
L_00133e84:;
    r2 = _cfg_rd32((r5 + 0x6e4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r2 = _cfg_rd8((r4 + 0x425u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00133eb4; }
    r12 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r4 + 0x94cu));
    r12 = (r5) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x6a4u));
    r12 = (r12) - (r3);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z) { goto L_00133f18; }
L_00133eb4:;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r4 + 0x93cu));
    r0 = 0x1u;
    r2 = (r5) + ((r2 << 2u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x6a4u));
    r2 = (r2) - (r3);
    if (Z || (N != V)) { goto L_00133f00; }
L_00133ed4:;
    r1 = (r0) + ((r0 << 1u));
    r12 = _cfg_rd32((r4 + 0x94cu));
    r1 = (r4) + ((r1 << 2u));
    r0 = (r0) + (0x1u);
    r8 = _cfg_rd32((r1 + 0x94cu));
    r12 = (r8) - (r12);
    r12 = (r12) + (r2);
    _cfg_wr32((r1 + 0x94cu), r12);
    r1 = _cfg_rd32((r4 + 0x93cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00133ed4; }
L_00133f00:;
    _cfg_wr32((r4 + 0x94cu), r2);
    r0 = _cfg_rd32((r5 + 0x6e4u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r4 + 0x425u), r0); }
L_00133f18:;
    r12 = (r3 >> 3u);
    _cfg_wr32((r5 + 0x6e4u), r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x940u), r12);
    if (Z) { goto L_00133f5c; }
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00134918; }
    r3 = 0xf0200u;
    r6 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r2, r6);
    goto L_00134918;
L_00133f5c:;
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00133f8c; }
    r0 = _cfg_rd32((r4 + 0x93cu));
    r2 = (r4) + (0x940u);
    r0 = (r0) + ((r0 << 1u));
    r1 = (r0) + (0x1u);
    r0 = 0x200u;
    r0 = __h18_call_002aa938(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00134918;
L_00133f8c:;
    r2 = (r4) + (0x940u);
    r1 = 0x27u;
    r0 = 0x200u;
    r0 = __h18_call_002aa938(r0, r1, r2, r3);
    r1 = 0x4652a0u;
    r3 = 0x4652a4u;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_00133fc8; }
    r8 = _cfg_rd32((r4 + 0x9dcu));
    r12 = 0xf02bbu;
    r9 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32(r1, r9);
L_00133fc8:;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_00133fec; }
    r8 = _cfg_rd32((r4 + 0x9e0u));
    r12 = 0xf02bcu;
    r9 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32(r1, r9);
L_00133fec:;
    r0 = _cfg_rd8((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134044; }
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_0013401c; }
    r8 = _cfg_rd32((r4 + 0x9e4u));
    r12 = 0xf028bu;
    r9 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32(r1, r9);
L_0013401c:;
    r2 = _cfg_rd32(r3);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_00134044; }
    r3 = 0xf028cu;
    r12 = _cfg_rd32((r4 + 0x9e8u));
    r8 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r1, r8);
L_00134044:;
    r1 = _cfg_rd32((r4 + 0x870u));
    r2 = (r6) + (r7);
    _cfg_wr32((r5 + 0x824u), r2);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x820u), r6);
    if (Z || (N != V)) { goto L_0013407c; }
L_00134060:;
    r3 = _cfg_rd32(r1);
    r2 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0x828u), r3);
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00134060; }
L_0013407c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r3 = (sp) + (0xb0u); }
    if (Z || (N != V)) { goto L_00134918; }
L_0013408c:;
    r2 = _cfg_rd32((r3 + (r1 << 2u)));
    r12 = (r5) + ((r0 << 2u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r7, r1, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r12 + 0x828u), r2);
    if (!Z && (N == V)) { goto L_0013408c; }
    goto L_00134918;
L_001340ac:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = r0;
    r1 = 0x0u;
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (!Z && (N == V)) { r12 = (r6) - (0x1u); }
    if (Z || (N != V)) { goto L_00134120; }
L_001340c4:;
    r9 = _cfg_rd32(r2);
    r3 = (r4) + ((r1 << 3u));
    r8 = (r4) + ((r1 << 2u));
    _cfg_wr32((r3 + 0x7f0u), r9);
    r9 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    r9 = (r5) + ((r9 << 2u));
    r9 = _cfg_rd32((r9 + 0x6a4u));
    _cfg_wr32((r8 + 0x874u), r9);
    r9 = _cfg_rd32(r2);
    r9 = (r9) + ((r9 << 1u));
    r9 = (r5) + ((r9 << 3u));
    r9 = _cfg_rd32((r9 + 0x464u));
    _cfg_wr32((r8 + 0x8b4u), r9);
    if (Z) { _cfg_wr32((r3 + 0x7f4u), r10); }
    if (Z) { goto L_00134114; }
    r8 = (r3) + (0x400u);
    r8 = (r8) + (0x3f8u);
    _cfg_wr32((r3 + 0x7f4u), r8);
    r2 = _cfg_rd32((r2 + 0x4u));
L_00134114:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (N != V) { goto L_001340c4; }
L_00134120:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r3 = (sp) + (0xb0u); }
    if (Z || (N != V)) { goto L_00134148; }
L_00134130:;
    r12 = _cfg_rd32((r3 + (r1 << 2u)));
    r2 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r7, r1, N, Z, C, V);
    _cfg_wr32((r2 + 0x8f8u), r12);
    if (!Z && (N == V)) { goto L_00134130; }
L_00134148:;
    r1 = (r4) + (0x7f0u);
    _cfg_wr32((r4 + 0x870u), r1);
    _cfg_wr32((r4 + 0x8f4u), r6);
    _cfg_wr32((r4 + 0x938u), r7);
    r1 = _cfg_rd32((r5 + 0x5d8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r5 + 0x19u));
    if (Z) { goto L_001342bc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001342cc; }
L_00134170:;
    r2 = _cfg_rd32((r5 + 0x6e4u));
    r1 = 0x0u;
    r2 = _cfg_asr32(r2, 3u);
    _cfg_wr32((r4 + 0x940u), r2);
    _cfg_wr8((r4 + 0x425u), r1);
L_00134184:;
    r1 = _cfg_rd8((r5 + 0x81cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134728; }
    r12 = 0x0u;
    r1 = (r5) + (0x400u);
    r1 = (r1) + (0x58u);
    _cfg_wr32((sp + 0xf0u), r12);
    _cfg_wr32((sp + 0x104u), r1);
    r1 = (r5) + (0x6a0u);
    _cfg_wr32((sp + 0xacu), r1);
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x13cu);
    _cfg_wr32((sp + 0x10u), r12);
    _cfg_wr32((sp + 0x100u), r1);
    r1 = (r4) + (0x800u);
    r2 = r12;
    r3 = 0x1u;
    r1 = (r1) + (0x14cu);
    _cfg_wr32((r4 + 0x93cu), r12);
L_001341d0:;
    r12 = (r4) + ((r3 << 2u));
    r8 = 0x0u;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x27u, N, Z, C, V);
    _cfg_wr32((r12 + 0x940u), r8);
    if (N != V) { goto L_001341d0; }
    r3 = 0x1u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r12 = 0x0u;
    _cfg_wr32((sp + 0x1cu), r3);
    if (Z || (N != V)) { goto L_001346b4; }
    r3 = (r4) + (0x800u);
    r3 = (r3) + (0x148u);
    _cfg_wr32((sp + 0x10cu), r3);
    r3 = (r4) + (0x800u);
    r3 = (r3) + (0x144u);
    _cfg_wr32((sp + 0x110u), r3);
L_00134214:;
    r3 = _cfg_rd32((sp + 0xacu));
    { u32 _b = r0;
    r8 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    r10 = _cfg_rd32((r3 + 0x44u));
    _cfg_wr32((sp + 0x108u), r11);
    r11 = _cfg_rd32((sp + 0xacu));
    lr = (r8) + ((r8 << 1u));
    r3 = r9;
    r8 = (r11) + ((r8 << 2u));
    lr = (r5) + ((lr << 3u));
    r11 = _cfg_rd32((r8 + 0x4u));
    r8 = (lr) + (0x400u);
    lr = _cfg_rd32((lr + 0x460u));
    r10 = (r11) - (r10);
    r8 = (r8) + (0x58u);
    (void)_cfg_sub_f(lr, 0x1400u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    _cfg_wr32((sp + 0x24u), r10);
    if (Z) { goto L_00134290; }
    r10 = (lr) - (0x1400u);
    r10 = _cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { r3 = r9; }
    if (Z) { goto L_00134290; }
    (void)_cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (Z) { r9 = 0x2u; }
    if (Z) { r3 = r9; }
    if (Z) { goto L_00134290; }
    (void)_cfg_sub_f(r10, 0x5u, N, Z, C, V);
    if (Z) { r9 = 0x3u; }
    if (Z) { r3 = 0x4u; }
L_00134290:;
    r11 = _cfg_rd32((r8 + 0x4u));
    r10 = (~(0x3u));
    (void)_cfg_sub_f(r12, 0x8u, N, Z, C, V);
    r10 = (r10) + ((r11 << 2u));
    r9 = (r9) | (r10);
    if (N == V) { goto L_001342fc; }
    r10 = _cfg_rd32((r4 + 0x944u));
    r11 = (r12 << 2u);
    r10 = (r10) | ((((r11 & 0xFFu) >= 32u) ? 0u : (r9 << (r11 & 31u))));
    r9 = _cfg_rd32((sp + 0x110u));
    goto L_00134310;
L_001342bc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr8((r5 + 0x81cu), r1); }
    if (!Z) { goto L_00134170; }
L_001342cc:;
    r1 = _cfg_rd32((r5 + 0x6a0u));
    r2 = _cfg_rd32((r5 + 0x6e4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { r2 = (r1) & ~(0xfu); }
    if (N != V) { r1 = 0x1u; }
    if (N == V) { r1 = 0x0u; }
    if (N != V) { _cfg_wr32((r5 + 0x6e4u), r2); }
    _cfg_wr8((r4 + 0x425u), r1);
    r1 = _cfg_rd32((r5 + 0x6e4u));
    r1 = _cfg_asr32(r1, 3u);
    _cfg_wr32((r4 + 0x940u), r1);
    goto L_00134184;
L_001342fc:;
    r11 = (r12 << 2u);
    r10 = _cfg_rd32((r4 + 0x948u));
    r11 = (r11) - (0x20u);
    r10 = (r10) | ((((r11 & 0xFFu) >= 32u) ? 0u : (r9 << (r11 & 31u))));
    r9 = _cfg_rd32((sp + 0x10cu));
L_00134310:;
    _cfg_wr32(r9, r10);
    r9 = _cfg_rd32((r8 + 0xcu));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013437c; }
    r9 = _cfg_rd32((sp + 0x1cu));
    r11 = _cfg_rd32((r8 + 0x4u));
    r10 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r3, r9, N, Z, C, V);
    if (!C || Z) { lr = r9; }
    r11 = (r11) * (r3);
    if (C && !Z) { lr = r3; }
    r10 = (r10) + (r3);
    r9 = (r3) - (0x1u);
    r10 = (r10) - (0x1u);
    r9 = (r10) & ~(r9);
    r3 = (r9) + (r11);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32((sp + 0x1cu), lr);
    if (Z) { goto L_001343c4; }
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (C) { goto L_001343f0; }
L_00134368:;
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = (r2 << 2u);
    r0 = (r0) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r12 << (r3 & 31u))));
    _cfg_wr32((r1 + 0x4u), r0);
    goto L_00134404;
L_0013437c:;
    r0 = _cfg_rd32((sp + 0x24u));
    r8 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r1 + 0x4u));
    r9 = (r0) | (r12);
    r0 = (r8) * (r3);
    _cfg_wr32((r1 + 0x4u), r9);
    r8 = _cfg_rd32((r1 + 0x8u));
    r3 = 0x10000000u;
    r0 = (r3) | ((r0 << 16u));
    r0 = (r0) | (r8);
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x93cu));
    r1 = (r1) + (0xcu);
    r3 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x100u));
    _cfg_wr32(r0, r3);
    goto L_001346a4;
L_001343c4:;
    r3 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32(r1, r3);
    r9 = _cfg_rd32(r0);
    r3 = _cfg_rd32((sp + 0xacu));
    r0 = _cfg_rd32((r8 + 0xcu));
    r3 = (r3) + ((r9 << 2u));
    _cfg_wr32((sp + 0xf0u), r0);
    r3 = _cfg_rd32((r3 + 0x4u));
    r0 = (r0) + (r3);
    _cfg_wr32((sp + 0xfcu), r0);
    goto L_00134368;
L_001343f0:;
    r3 = (r2 << 2u);
    r0 = _cfg_rd32((r1 + 0x8u));
    r3 = (r3) - (0x20u);
    r0 = (r0) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r12 << (r3 & 31u))));
    _cfg_wr32((r1 + 0x8u), r0);
L_00134404:;
    r0 = (r12) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (Z) { goto L_00134540; }
    r0 = _cfg_rd32((sp + 0x108u));
    r3 = _cfg_rd32((sp + 0xacu));
    r10 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd32(r0);
    r9 = _cfg_rd32((r3 + 0x44u));
    r3 = (r3) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x4u));
    r9 = (r3) - (r9);
    (void)_cfg_sub_f(r9, r10, N, Z, C, V);
    if (!C || Z) { goto L_00134540; }
    r10 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((sp + 0x104u));
    r8 = _cfg_rd32((r8 + 0xcu));
    r0 = (r0) + ((r10 << 3u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_00134540; }
    r0 = _cfg_rd32((sp + 0xfcu));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_00134540; }
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((sp + 0xf8u), r0); }
    if (Z) { goto L_00134540; }
L_00134474:;
    r0 = _cfg_rd32((sp + 0x24u));
    r8 = (0xcu) - (r2);
    r3 = (r9) - (r0);
    r0 = (r3) - (r11);
    r0 = (r0 >> 2u);
    r3 = (r0) & (0x3u); _cfg_logic_f(r3, N, Z);
    if (!Z) { r3 = 0x1u; }
    r3 = (r3) + ((r0 >> 2u));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (C && !Z) { goto L_00134658; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134628; }
    r3 = _cfg_rd32((sp + 0x10u));
    _cfg_logic_f((r0) & (0x3u), N, Z);
    r3 = (r3) + (0x3u);
    r3 = (r3) & ~(0x3u);
    r3 = (r3) + ((r0 << 2u));
    _cfg_wr32((sp + 0x10u), r3);
    if (Z) { goto L_0013457c; }
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (C) { goto L_00134558; }
    r9 = _cfg_rd32((r1 + 0x4u));
    r8 = (r0) & (0x3u);
    r3 = (r2 << 2u);
    r8 = (r8) + (0xbu);
    r3 = (r9) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r8 << (r3 & 31u))));
    _cfg_wr32((r1 + 0x4u), r3);
    goto L_00134574;
L_00134540:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0xf8u), r0);
    r3 = _cfg_rd32(r1);
    r0 = _cfg_rd32((sp + 0xf0u));
    r9 = (r3) + (r0);
    goto L_00134474;
L_00134558:;
    r3 = (r2 << 2u);
    r9 = _cfg_rd32((r1 + 0x8u));
    r8 = (r0) & (0x3u);
    r3 = (r3) - (0x20u);
    r8 = (r8) + (0xbu);
    r3 = (r9) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r8 << (r3 & 31u))));
    _cfg_wr32((r1 + 0x8u), r3);
L_00134574:;
    r2 = (r2) + (0x1u);
    r0 = (r0) & ~(0x3u);
L_0013457c:;
    (void)_cfg_add_f(r0, 0x80000001u, N, Z, C, V);
    if (C && !Z) { r3 = 0xfu; }
    if (!C || Z) { goto L_001345c8; }
L_00134588:;
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (C) { goto L_001345a4; }
    r9 = _cfg_rd32((r1 + 0x4u));
    r8 = (r2 << 2u);
    r8 = (r9) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r3 << (r8 & 31u))));
    _cfg_wr32((r1 + 0x4u), r8);
    goto L_001345b8;
L_001345a4:;
    r8 = (r2 << 2u);
    r9 = _cfg_rd32((r1 + 0x8u));
    r8 = (r8) - (0x20u);
    r8 = (r9) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r3 << (r8 & 31u))));
    _cfg_wr32((r1 + 0x8u), r8);
L_001345b8:;
    r0 = _cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_00134588; }
    goto L_00134628;
L_001345c8:;
    r3 = (~(0x2u));
    r0 = (r3) - (r0);
    r8 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_asr32(r0, 31u);
    lr = (r0) + ((r3 >> 30u));
    r0 = _cfg_asr32(lr, 2u);
    r0 = (0x0u) - (r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00134628; }
    r9 = _cfg_rd32((r1 + 0x8u));
    r3 = 0x0u;
    r11 = 0xfu;
L_001345f8:;
    r10 = (r2) + (r3);
    (void)_cfg_sub_f(r10, 0x8u, N, Z, C, V);
    r10 = (r10 << 2u);
    if (C) { r10 = (r10) - (0x20u); }
    r3 = (r3) + (0x1u);
    r10 = (((r10) & 0xFFu) >= 32u ? 0u : ((r11) << ((r10) & 31u)));
    if (!C) { r8 = (r8) | (r10); }
    if (C) { r9 = (r9) | (r10); }
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001345f8; }
    r2 = (r2) - (_cfg_asr32(lr, 2u));
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
L_00134628:;
    r0 = _cfg_rd32((sp + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001346a4; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r3 = _cfg_rd32((sp + 0x10u));
    r3 = (r3) + (r0);
    r0 = (r0) - (0x1u);
    r3 = (r3) - (0x1u);
    r0 = (r3) & ~(r0);
    r3 = _cfg_rd32((sp + 0xf0u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z) { goto L_00134664; }
L_00134658:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x81cu), r0);
    goto L_00134728;
L_00134664:;
    r0 = _cfg_rd32((sp + 0xf0u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r8 = (r0 << 16u);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r8) | ((r2 << 28u));
    r0 = (r0) | (r3);
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = (r1 + 0x8u);
    r0 = _cfg_rd32((r4 + 0x93cu));
    r2 = 0x0u;
    r1 = (r1) + (0x4u);
    r3 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x100u));
    _cfg_wr32(r0, r3);
L_001346a4:;
    r0 = _cfg_rd32((sp + 0x108u));
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (N != V) { goto L_00134214; }
L_001346b4:;
    r0 = _cfg_rd8((r5 + 0x81cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134728; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r4) + (0x800u); }
    r0 = 0x0u;
    if (!Z && (N == V)) { r2 = 0x10000u; }
    if (!Z && (N == V)) { r1 = (r1) + (0x148u); }
    if (Z || (N != V)) { goto L_001346f4; }
L_001346d8:;
    r3 = (r0) + (r6);
    r12 = _cfg_rd32((r4 + 0x948u));
    r0 = (r0) + (0x1u);
    r3 = (r12) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r2 << (r3 & 31u))));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    _cfg_wr32(r1, r3);
    if (!Z && (N == V)) { goto L_001346d8; }
L_001346f4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134714; }
    r1 = _cfg_rd32((r4 + 0x948u));
    r2 = (r6) + (r7);
    r3 = 0xf0000000u;
    r2 = (r3) + ((r2 << 28u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x948u), r1);
L_00134714:;
    r0 = _cfg_rd8((r5 + 0x19u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x93cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V); }
    if (Z) { goto L_00134658; }
L_00134728:;
    r0 = (r6) + (r7);
    _cfg_wr32((r5 + 0x820u), r6);
    r8 = 0x76543210u;
    r9 = 0xfedcba98u;
    _cfg_wr32((r5 + 0x824u), r0);
    r1 = _cfg_rd32((r4 + 0x870u));
    r3 = 0x0u;
    r2 = (r4) + (0x9e0u);
    _cfg_wr32((r4 + 0x9dcu), r3);
    r12 = (r4) + (0x800u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = r3;
    r12 = (r12) + (0x1dcu);
    if (!Z && (N == V)) { goto L_00134770; }
    goto L_001347dc;
L_00134768:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_00134798; }
L_00134770:;
    r8 = _cfg_rd32(r1);
    r3 = _cfg_rd32((r4 + 0x9dcu));
    r9 = (r0 << 2u);
    r8 = (r8) + ((r8 << 1u));
    r8 = (r4) + ((r8 << 2u));
    r8 = _cfg_rd32((r8 + 0x358u));
    r8 = (r8) & (0xfu);
    r3 = (r3) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r8 << (r9 & 31u))));
    _cfg_wr32(r12, r3);
    goto L_001347c0;
L_00134798:;
    r8 = _cfg_rd32(r1);
    r9 = (r0 << 2u);
    r3 = _cfg_rd32((r4 + 0x9e0u));
    r9 = (r9) - (0x20u);
    r8 = (r8) + ((r8 << 1u));
    r8 = (r4) + ((r8 << 2u));
    r8 = _cfg_rd32((r8 + 0x358u));
    r8 = (r8) & (0xfu);
    r3 = (r3) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r8 << (r9 & 31u))));
    _cfg_wr32(r2, r3);
L_001347c0:;
    r8 = _cfg_rd32(r1);
    r3 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r3 + 0x828u), r8);
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_00134768; }
L_001347dc:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r3 = (sp) + (0xb0u); }
    if (Z || (N != V)) { goto L_0013485c; }
L_001347ec:;
    r6 = _cfg_rd32((r3 + (r1 << 2u)));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_0013481c; }
    r6 = (r6) + ((r6 << 1u));
    r8 = _cfg_rd32((r4 + 0x9dcu));
    r6 = (r4) + ((r6 << 2u));
    r9 = (r0 << 2u);
    r6 = _cfg_rd32((r6 + 0x358u));
    r6 = (r6) & (0xfu);
    r6 = (r8) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r6 << (r9 & 31u))));
    _cfg_wr32(r12, r6);
    goto L_00134840;
L_0013481c:;
    r6 = (r6) + ((r6 << 1u));
    r8 = (r0 << 2u);
    r6 = (r4) + ((r6 << 2u));
    r9 = _cfg_rd32((r4 + 0x9e0u));
    r6 = _cfg_rd32((r6 + 0x358u));
    r8 = (r8) - (0x20u);
    r6 = (r6) & (0xfu);
    r6 = (r9) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r6 << (r8 & 31u))));
    _cfg_wr32(r2, r6);
L_00134840:;
    r6 = _cfg_rd32((r3 + (r1 << 2u)));
    r8 = (r5) + ((r0 << 2u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r8 + 0x828u), r6);
    if (N != V) { goto L_001347ec; }
L_0013485c:;
    r2 = (r4) + (0x940u);
    r1 = 0x27u;
    r0 = 0x200u;
    r0 = __h18_call_002aa938(r0, r1, r2, r3);
    r3 = 0x4652a0u;
    r1 = 0x4652a4u;
    r0 = _cfg_rd32(r3);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_0013489c; }
    r6 = 0xf02bbu;
    r12 = _cfg_rd32((r4 + 0x9dcu));
    r7 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r3, r7);
L_0013489c:;
    r2 = _cfg_rd32(r3);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_001348c0; }
    r6 = _cfg_rd32((r4 + 0x9e0u));
    r12 = 0xf02bcu;
    r7 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32(r3, r7);
L_001348c0:;
    r0 = _cfg_rd8((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134918; }
    r2 = _cfg_rd32(r3);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_001348f0; }
    r6 = _cfg_rd32((r4 + 0x9e4u));
    r12 = 0xf028bu;
    r7 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32(r3, r7);
L_001348f0:;
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00134918; }
    r2 = 0xf028cu;
    r12 = _cfg_rd32((r4 + 0x9e8u));
    r6 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r3, r6);
L_00134918:;
    r0 = _cfg_rd8((r5 + 0x81cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134a10; }
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x80c2u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00134a10; }
    r0 = _cfg_rd32((r5 + 0x824u));
    r2 = _cfg_rd32((r5 + 0x820u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C || Z) { goto L_00134a10; }
    r8 = 0xf0232u;
    r0 = 0x4652a0u;
    r7 = (r8) | (_cfg_asr32(r1, 6u));
    r11 = (r8) + (_cfg_asr32(r1, 14u));
    lr = (r7) + (_cfg_asr32(r1, 14u));
    r1 = 0x4652a4u;
L_00134960:;
    r12 = (r5) + ((r2 << 2u));
    r3 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r12 + 0x828u));
    r6 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C) { goto L_00134984; }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r8);
    }
    r9 = (r3) + (0x8u);
    _cfg_wr32(r0, r9);
L_00134984:;
    r3 = _cfg_rd32(r0);
    r6 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C) { goto L_001349b0; }
    r9 = (r12) + ((r12 << 1u));
    r10 = (r3) + (0x8u);
    r9 = (r5) + ((r9 << 2u));
    r9 = _cfg_rd32((r9 + 0x398u));
    _cfg_wr32((r3 + 0x4u), r7);
    _cfg_wr32(r3, r9);
    _cfg_wr32(r0, r10);
L_001349b0:;
    r3 = _cfg_rd32(r0);
    r6 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C) { goto L_001349d8; }
    r9 = (r12) + ((r12 << 1u));
    r10 = (r3) + (0x8u);
    r9 = (r5) + ((r9 << 2u));
    r9 = _cfg_rd32((r9 + 0x39cu));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    _cfg_wr32(r0, r10);
L_001349d8:;
    r6 = _cfg_rd32(r1);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C) { goto L_00134a00; }
    r6 = (r12) + ((r12 << 1u));
    r9 = (r3) + (0x8u);
    r6 = (r5) + ((r6 << 2u));
    r6 = _cfg_rd32((r6 + 0x3a0u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, lr);
    }
    _cfg_wr32(r0, r9);
L_00134a00:;
    r3 = _cfg_rd32((r5 + 0x824u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_00134960; }
L_00134a10:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134c6c; }
    r1 = _cfg_rd32((sp + 0x858u));
    r1 = (r1) & (0x10u);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00134b4c; }
    r0 = 0x46531cu;
    r3 = (~(0x0u));
    _cfg_wr32((r4 + 0x1bcu), r3);
    _cfg_wr32((r4 + 0x1b8u), r3);
    _cfg_wr32((r4 + 0x1b4u), r3);
    r2 = _cfg_rd32(r0);
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00134ab8; }
    r2 = (r0) - (0x70u);
    r12 = (r4) + (0x400u);
    r6 = _cfg_rd32((r2 + 0x8u));
    r7 = 0x1u;
    r12 = (r12) + (0x26u);
L_00134a64:;
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r8 = _cfg_rd8((r2 + r12));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134aa8; }
    r8 = (r4) + ((r2 << 2u));
    r2 = (r6) + ((r2 << 2u));
    r8 = _cfg_rd32((r8 + 0x4e4u));
    r9 = (r2) + (0x1000u);
    r2 = (~(r8));
    _cfg_wr32((r9 + 0xcu), r2);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r9 = (r2) & (0x1fu);
    r8 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r8 << 2u));
    r8 = _cfg_rd32((r2 + 0x7d8u));
    r8 = (r8) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r7 << (r9 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r8);
L_00134aa8:;
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_00134a64; }
L_00134ab8:;
    r0 = _cfg_rd8((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134b4c; }
    r2 = 0x465334u;
    _cfg_wr32((r4 + 0x350u), r3);
    _cfg_wr32((r4 + 0x34cu), r3);
    _cfg_wr32((r4 + 0x348u), r3);
    r0 = _cfg_rd32(r2);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00134b4c; }
    r0 = (r2) - (0x88u);
    r3 = (r4) + (0x400u);
    r12 = _cfg_rd32((r0 + 0x8u));
    r6 = 0x1u;
    r3 = (r3) + (0x26u);
L_00134af8:;
    r0 = _cfg_rd32((r2 + (r1 << 2u)));
    r7 = _cfg_rd8((r0 + r3));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134b3c; }
    r7 = (r4) + ((r0 << 2u));
    r0 = (r12) + ((r0 << 2u));
    r7 = _cfg_rd32((r7 + 0x4e4u));
    r0 = (r0) + (0x1000u);
    r7 = (~(r7));
    _cfg_wr32((r0 + 0xcu), r7);
    r0 = _cfg_rd32((r2 + (r1 << 2u)));
    r8 = (r0) & (0x1fu);
    r7 = _cfg_asr32(r0, 5u);
    r0 = (r4) + ((r7 << 2u));
    r7 = _cfg_rd32((r0 + 0x7d8u));
    r7 = (r7) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r6 << (r8 & 31u))));
    _cfg_wr32((r0 + 0x7d8u), r7);
L_00134b3c:;
    r1 = (r1) + (0x1u);
    r0 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r0, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_00134af8; }
L_00134b4c:;
    r0 = _cfg_rd32((sp + 0x858u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) & (0x20u);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00134bdc; }
    r1 = 0x46534cu;
    r0 = 0x0u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00134bdc; }
    r2 = (r1) - (0xa0u);
    r12 = (r4) + (0x400u);
    r6 = _cfg_rd32((r2 + 0x8u));
    r3 = 0x1u;
    r12 = (r12) + (0x26u);
L_00134b88:;
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    r7 = _cfg_rd8((r2 + r12));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134bcc; }
    r7 = (r4) + ((r2 << 2u));
    r2 = (r6) + ((r2 << 2u));
    r7 = _cfg_rd32((r7 + 0x4e4u));
    r2 = (r2) + (0x1000u);
    r7 = (~(r7));
    _cfg_wr32((r2 + 0xcu), r7);
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    r8 = (r2) & (0x1fu);
    r7 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r7 << 2u));
    r7 = _cfg_rd32((r2 + 0x7d8u));
    r7 = (r7) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r3 << (r8 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r7);
L_00134bcc:;
    r0 = (r0) + (0x1u);
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_00134b88; }
L_00134bdc:;
    r0 = _cfg_rd32((sp + 0x858u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) & (0x2u);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00134c6c; }
    r1 = 0x4652bcu;
    r0 = 0x0u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00134c6c; }
    r2 = (r1) - (0x10u);
    r12 = (r4) + (0x400u);
    r3 = _cfg_rd32((r2 + 0x8u));
    r6 = 0x1u;
    r12 = (r12) + (0x26u);
L_00134c18:;
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    r7 = _cfg_rd8((r2 + r12));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134c5c; }
    r7 = (r4) + ((r2 << 2u));
    r8 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd32((r7 + 0x4e4u));
    r7 = 0x100cu;
    r2 = (~(r2));
    _cfg_wr32((r7 + r8), r2);
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    r8 = (r2) & (0x1fu);
    r7 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r7 << 2u));
    r7 = _cfg_rd32((r2 + 0x7d8u));
    r7 = (r7) | ((((r8 & 0xFFu) >= 32u) ? 0u : (r6 << (r8 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r7);
L_00134c5c:;
    r0 = (r0) + (0x1u);
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_00134c18; }
L_00134c6c:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00134fd0; }
    r0 = _cfg_rd32((r4 + 0x1b4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x1b8u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00134cb4; }
    r0 = _cfg_rd32((r4 + 0x1bcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x348u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00134cb4; }
    r0 = _cfg_rd32((r4 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x350u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00134fd0; }
L_00134cb4:;
    r9 = _cfg_rd32((r4 + 0x1c0u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134e34; }
    r0 = _cfg_rd32((r4 + 0x348u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r4 + 0x34cu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r4 + 0x350u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00134e34; }
    r2 = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r7 = 0x1u;
    r12 = r2;
    r10 = r2;
    r6 = r2;
    if (!Z) { goto L_00134d30; }
L_00134cf8:;
    r1 = (r6 >> 5u);
    r0 = (r6) & (0x1fu);
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x348u));
    r0 = (((r0) & 0xFFu) >= 32u ? 0u : ((r1) >> ((r0) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (r6) & ~(0x1fu); }
    if (Z) { r6 = (r0) + (0x20u); }
    if (!Z) { r6 = (r6) + (0x1u); }
    r3 = (r6) & (0x1fu);
    r0 = (r6 >> 5u);
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x348u));
    _cfg_logic_f((r1) & ((((r3 & 0xFFu) >= 32u) ? 0u : (r7 << (r3 & 31u)))), N, Z);
    if (Z) { goto L_00134cf8; }
L_00134d30:;
    r0 = _cfg_rd32((r4 + 0x344u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C || Z) { goto L_00134e34; }
L_00134d3c:;
    r0 = (r4) + ((r6 << 2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r8 = _cfg_rd32((r0 + 0x1c4u));
    if (Z) { goto L_00134d9c; }
    r0 = (r8) - (r12);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (Z) { r10 = (r10) + (0x1u); }
    if (Z) { goto L_00134da8; }
    r0 = 0x4652a4u;
    r3 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00134d90; }
    lr = r3;
    r3 = 0xf0290u;
    r12 = (r12) | (0x80000000u);
    r11 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r12);
    _cfg_wr32(lr, r11);
L_00134d90:;
    r0 = 0x291u;
    r1 = (r10 << 2u);
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
L_00134d9c:;
    r12 = r8;
    r10 = 0x1u;
    r2 = (r9) + ((r6 << 4u));
L_00134da8:;
    r0 = _cfg_rd32((r4 + 0x344u));
    r6 = (r6) + (0x1u);
L_00134db0:;
    r8 = (r6) & (0x1fu);
    r1 = (r6 >> 5u);
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x348u));
    _cfg_logic_f((r1) & ((((r8 & 0xFFu) >= 32u) ? 0u : (r7 << (r8 & 31u)))), N, Z);
    if (!Z) { goto L_00134de8; }
    goto L_00134de0;
L_00134dcc:;
    r1 = (((r8) & 0xFFu) >= 32u ? 0u : ((r1) >> ((r8) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = (r6) & ~(0x1fu); }
    if (Z) { r6 = (r1) + (0x20u); }
    if (!Z) { r6 = (r6) + (0x1u); }
    goto L_00134db0;
L_00134de0:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_00134dcc; }
L_00134de8:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_00134d3c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134e34; }
    r3 = 0x4652a0u;
    r0 = 0x4652a4u;
    r1 = _cfg_rd32(r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00134e28; }
    r6 = 0xf0290u;
    r12 = (r12) | (0x80000000u);
    r7 = (r1) + (0x8u);
    _cfg_wr32((r1 + 0x4u), r6);
    _cfg_wr32(r1, r12);
    _cfg_wr32(r3, r7);
L_00134e28:;
    r0 = 0x291u;
    r1 = (r10 << 2u);
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
L_00134e34:;
    r9 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134fb4; }
    r0 = _cfg_rd32((r4 + 0x1b4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r4 + 0x1b8u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r4 + 0x1bcu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00134fb4; }
    r2 = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r8 = 0x1u;
    r11 = r2;
    r12 = r2;
    r6 = r2;
    if (!Z) { goto L_00134eb0; }
L_00134e78:;
    r0 = (r6 >> 5u);
    r1 = (r6) & (0x1fu);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x1b4u));
    r0 = (((r1) & 0xFFu) >= 32u ? 0u : ((r0) >> ((r1) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (r6) & ~(0x1fu); }
    if (Z) { r6 = (r0) + (0x20u); }
    if (!Z) { r6 = (r6) + (0x1u); }
    r3 = (r6) & (0x1fu);
    r0 = (r6 >> 5u);
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r1) & ((((r3 & 0xFFu) >= 32u) ? 0u : (r8 << (r3 & 31u)))), N, Z);
    if (Z) { goto L_00134e78; }
L_00134eb0:;
    r0 = _cfg_rd32((r4 + 0x1b0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C || Z) { goto L_00134fb4; }
L_00134ebc:;
    r0 = (r4) + ((r6 << 2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = _cfg_rd32((r0 + 0x30u));
    if (Z) { goto L_00134f1c; }
    r0 = (r7) - (r11);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (Z) { r12 = (r12) + (0x1u); }
    if (Z) { goto L_00134f28; }
    r0 = 0x4652a4u;
    r3 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00134f10; }
    lr = r3;
    r3 = 0xf02c0u;
    r10 = (r11) | (0x80000000u);
    r11 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r10);
    _cfg_wr32(lr, r11);
L_00134f10:;
    r0 = 0x2c1u;
    r1 = (r12 << 2u);
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
L_00134f1c:;
    r11 = r7;
    r12 = 0x1u;
    r2 = (r9) + ((r6 << 4u));
L_00134f28:;
    r1 = _cfg_rd32((r4 + 0x1b0u));
    r6 = (r6) + (0x1u);
L_00134f30:;
    r3 = (r6) & (0x1fu);
    r0 = (r6 >> 5u);
    r0 = (r4) + ((r0 << 2u));
    r10 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r10) & ((((r3 & 0xFFu) >= 32u) ? 0u : (r8 << (r3 & 31u)))), N, Z);
    if (!Z) { goto L_00134f68; }
    goto L_00134f60;
L_00134f4c:;
    r0 = (((r3) & 0xFFu) >= 32u ? 0u : ((r10) >> ((r3) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (r6) & ~(0x1fu); }
    if (Z) { r6 = (r0) + (0x20u); }
    if (!Z) { r6 = (r6) + (0x1u); }
    goto L_00134f30;
L_00134f60:;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (C && !Z) { goto L_00134f4c; }
L_00134f68:;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (C && !Z) { goto L_00134ebc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00134fb4; }
    r1 = 0x4652a0u;
    r0 = 0x4652a4u;
    r3 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C) { goto L_00134fa8; }
    r6 = 0xf02c0u;
    r8 = (r11) | (0x80000000u);
    r7 = (r3) + (0x8u);
    _cfg_wr32((r3 + 0x4u), r6);
    _cfg_wr32(r3, r8);
    _cfg_wr32(r1, r7);
L_00134fa8:;
    r0 = 0x2c1u;
    r1 = (r12 << 2u);
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
L_00134fb4:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1b4u), r0);
    _cfg_wr32((r4 + 0x1b8u), r0);
    _cfg_wr32((r4 + 0x1bcu), r0);
    _cfg_wr32((r4 + 0x348u), r0);
    _cfg_wr32((r4 + 0x34cu), r0);
    _cfg_wr32((r4 + 0x350u), r0);
L_00134fd0:;
    r0 = _cfg_rd32((sp + 0x858u));
    s[17] = 0x0u;
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_001351a8; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001351a8; }
    r0 = (r4) + (0xc00u);
    s[1] = _cfg_rd32((r0 + 0x24cu));
    _cfg_vcmp_f(s[1], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = (r5) + (0x4cu); }
    if (Z) { { u32 _b = r0; s[0] = _cfg_rd32(_b + 0u); s[1] = _cfg_rd32(_b + 4u); } }
    r0 = _cfg_rd8((r5 + 0x54u));
    if (Z) { s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1])); }
    if (!Z) { s[0] = s[17]; }
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_rd32((r5 + 0x44u)); }
    if (!Z) { _cfg_vcmp_f(s[2], s[17], N, Z, C, V); }
    if (!Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_00135040; }
    r0 = _cfg_rd32((r5 + 0x68cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = 0x33800001u; }
    if (Z) { s[3] = 0x37800080u; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
L_00135040:;
    r0 = s[1];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00135058; }
    r1 = (r0 << 1u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
L_00135058:;
    r2 = (r0 << 9u);
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r2 >> 16u);
    r0 = (r0 >> 31u);
    if (N == V) { r1 = (r2) | ((r1 << 16u)); }
    if (N == V) { r2 = (r1) | ((r0 << 23u)); }
    if (N != V) { r2 = (r0 << 23u); }
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001350b8; }
    r0 = s[0];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0013509c; }
    r1 = (r0 << 1u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
L_0013509c:;
    r3 = (r0 << 9u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = (r3 >> 16u);
    r0 = (r0 >> 31u);
    if (N == V) { r1 = (r3) | ((r1 << 16u)); }
    if (N == V) { r0 = (r1) | ((r0 << 23u)); }
    if (N != V) { r0 = (r0 << 23u); }
L_001350b8:;
    r3 = _cfg_rd8((r4 + 0x43du));
    r3 = (r3) | (0xfu);
    _cfg_wr8((r4 + 0x43du), r3);
    r1 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135108; }
    _cfg_wr32((r4 + 0x540u), r2);
    r3 = _cfg_rd32((r4 + 0x7d8u));
    r1 = 0x4652acu;
    r3 = (r3) | (0x800000u);
    _cfg_wr32((r4 + 0x7d8u), r3);
    r2 = _cfg_rd32(r5);
    r2 = (r2) | (0x80000u);
    _cfg_wr32(r5, r2);
    r2 = _cfg_rd32((r4 + 0x540u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (~(r2));
    r2 = 0x1068u;
    _cfg_wr32((r2 + r3), r1);
    goto L_00135130;
L_00135108:;
    r1 = _cfg_rd32((r4 + 0x540u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00135130; }
    _cfg_wr32((r4 + 0x540u), r2);
    r2 = _cfg_rd32((r4 + 0x7d8u));
    r2 = (r2) | (0x800000u);
    _cfg_wr32((r4 + 0x7d8u), r2);
    r1 = _cfg_rd32(r5);
    r1 = (r1) | (0x80000u);
    _cfg_wr32(r5, r1);
L_00135130:;
    r2 = _cfg_rd8((r4 + 0x43eu));
    r2 = (r2) | (0xfu);
    _cfg_wr8((r4 + 0x43eu), r2);
    r1 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135180; }
    _cfg_wr32((r4 + 0x544u), r0);
    r2 = _cfg_rd32((r4 + 0x7d8u));
    r2 = (r2) | (0x1000000u);
    _cfg_wr32((r4 + 0x7d8u), r2);
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x80000u);
    _cfg_wr32(r5, r0);
    r0 = 0x4652acu;
    r1 = _cfg_rd32((r4 + 0x544u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (~(r1));
    r0 = (r0) + (0x1000u);
    _cfg_wr32((r0 + 0x6cu), r1);
    goto L_001351a8;
L_00135180:;
    r1 = _cfg_rd32((r4 + 0x544u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001351a8; }
    _cfg_wr32((r4 + 0x544u), r0);
    r1 = _cfg_rd32((r4 + 0x7d8u));
    r1 = (r1) | (0x1000000u);
    _cfg_wr32((r4 + 0x7d8u), r1);
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x80000u);
    _cfg_wr32(r5, r0);
L_001351a8:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00135248; }
    r1 = _cfg_rd32((r4 + 0x624u));
    r0 = 0x7u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00135218; }
    r0 = _cfg_rd8((r4 + 0xe74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x4652acu;
    if (Z) { goto L_001351f4; }
    r2 = _cfg_rd32((r4 + 0x630u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x7e0u);
    r1 = (r1) + (0x1000u);
    _cfg_wr32((r1 + 0x158u), r2);
    r1 = _cfg_rd32((r4 + 0x7e0u));
    r1 = (r1) & ~(0x80000u);
    goto L_00135214;
L_001351f4:;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x630u));
    r0 = (r0) + (0x1000u);
    r1 = (~(r1));
    _cfg_wr32((r0 + 0x158u), r1);
    r1 = _cfg_rd32((r4 + 0x7e0u));
    r0 = (r4) + (0x7e0u);
    r1 = (r1) | (0x80000u);
L_00135214:;
    _cfg_wr32(r0, r1);
L_00135218:;
    r0 = _cfg_rd32((r4 + 0x590u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00135248; }
L_00135228:;
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r4) + ((r1 << 4u));
    r1 = _cfg_rd8((r1 + 0xa20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00135248; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00135228; }
L_00135248:;
    r0 = _cfg_rd32((sp + 0x858u));
    lr = 0x4e4f54u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00135474; }
    r0 = 0x465334u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00135340; }
    r2 = (r0) - (0x88u);
    r6 = 0x4652a0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    r9 = (r4) + (0x400u);
    r3 = 0x1u;
    r9 = (r9) + (0x26u);
    _cfg_wr32((sp + 0xcu), r2);
L_00135288:;
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r12) & (0x1fu);
    r2 = _cfg_asr32(r12, 5u);
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x7d8u));
    _cfg_logic_f((r2) & ((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_00135330; }
    r2 = _cfg_rd32((sp + 0xcu));
    r7 = (r4) + ((r12 << 2u));
    r7 = (r7) + (0x400u);
    r2 = (r2) + ((r12 << 2u));
    r12 = _cfg_rd8((r12 + r9));
    r8 = (r2) + (0x1000u);
    r7 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xcu);
    if (Z) { goto L_00135314; }
    r10 = _cfg_rd32(r7);
    r2 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r10, r2, N, Z, C, V);
    if (Z) { goto L_00135314; }
    r2 = 0x4652a4u;
    r11 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (!C || Z) { goto L_0013530c; }
    _cfg_wr32(r2, r10);
    r2 = (r2 + 0x4u);
    r10 = _cfg_rd32((r0 + (r1 << 2u)));
    r11 = (r2) + (0x4u);
    r10 = _cfg_rd32((lr + (r10 << 2u)));
    r12 = (r10) | ((r12 << 16u));
    _cfg_wr32(r2, r12);
    _cfg_wr32(r6, r11);
L_0013530c:;
    r2 = _cfg_rd32(r7);
    _cfg_wr32(r8, r2);
L_00135314:;
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r2) & (0x1fu);
    r12 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r12 << 2u));
    r12 = _cfg_rd32((r2 + 0x7d8u));
    r12 = (r12) & ~((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r12);
L_00135330:;
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_00135288; }
L_00135340:;
    r0 = 0x46531cu;
    r1 = 0x0u;
    goto L_00135394;
L_00135394:;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00135474; }
    r2 = (r0) - (0x70u);
    r6 = 0x4652a0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    r9 = (r4) + (0x400u);
    r3 = 0x1u;
    r9 = (r9) + (0x26u);
    _cfg_wr32((sp + 0xcu), r2);
L_001353bc:;
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r12) & (0x1fu);
    r2 = _cfg_asr32(r12, 5u);
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x7d8u));
    _cfg_logic_f((r2) & ((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_00135464; }
    r2 = _cfg_rd32((sp + 0xcu));
    r7 = (r4) + ((r12 << 2u));
    r7 = (r7) + (0x400u);
    r2 = (r2) + ((r12 << 2u));
    r12 = _cfg_rd8((r12 + r9));
    r8 = (r2) + (0x1000u);
    r7 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xcu);
    if (Z) { goto L_00135448; }
    r10 = _cfg_rd32(r7);
    r2 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r10, r2, N, Z, C, V);
    if (Z) { goto L_00135448; }
    r2 = 0x4652a4u;
    r11 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (!C || Z) { goto L_00135440; }
    _cfg_wr32(r2, r10);
    r2 = (r2 + 0x4u);
    r10 = _cfg_rd32((r0 + (r1 << 2u)));
    r11 = (r2) + (0x4u);
    r10 = _cfg_rd32((lr + (r10 << 2u)));
    r12 = (r10) | ((r12 << 16u));
    _cfg_wr32(r2, r12);
    _cfg_wr32(r6, r11);
L_00135440:;
    r2 = _cfg_rd32(r7);
    _cfg_wr32(r8, r2);
L_00135448:;
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r2) & (0x1fu);
    r12 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r12 << 2u));
    r12 = _cfg_rd32((r2 + 0x7d8u));
    r12 = (r12) & ~((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r12);
L_00135464:;
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_001353bc; }
L_00135474:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00135568; }
    r0 = 0x4652bcu;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_00135568; }
    r2 = (r0) - (0x10u);
    r6 = 0x4652a0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    r9 = (r4) + (0x400u);
    r3 = 0x1u;
    r9 = (r9) + (0x26u);
    _cfg_wr32((sp + 0xcu), r2);
L_001354b0:;
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r12) & (0x1fu);
    r2 = _cfg_asr32(r12, 5u);
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x7d8u));
    _cfg_logic_f((r2) & ((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_00135558; }
    r2 = _cfg_rd32((sp + 0xcu));
    r7 = (r4) + ((r12 << 2u));
    r7 = (r7) + (0x400u);
    r2 = (r2) + ((r12 << 2u));
    r12 = _cfg_rd8((r12 + r9));
    r8 = (r2) + (0x1000u);
    r7 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xcu);
    if (Z) { goto L_0013553c; }
    r10 = _cfg_rd32(r7);
    r2 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r10, r2, N, Z, C, V);
    if (Z) { goto L_0013553c; }
    r2 = 0x4652a4u;
    r11 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (!C || Z) { goto L_00135534; }
    _cfg_wr32(r2, r10);
    r2 = (r2 + 0x4u);
    r10 = _cfg_rd32((r0 + (r1 << 2u)));
    r11 = (r2) + (0x4u);
    r10 = _cfg_rd32((lr + (r10 << 2u)));
    r12 = (r10) | ((r12 << 16u));
    _cfg_wr32(r2, r12);
    _cfg_wr32(r6, r11);
L_00135534:;
    r2 = _cfg_rd32(r7);
    _cfg_wr32(r8, r2);
L_0013553c:;
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r12 = _cfg_asr32(r2, 5u);
    r2 = (r2) & (0x1fu);
    r12 = (r4) + ((r12 << 2u));
    r7 = _cfg_rd32((r12 + 0x7d8u));
    r2 = (r7) & ~((((r2 & 0xFFu) >= 32u) ? 0u : (r3 << (r2 & 31u))));
    _cfg_wr32((r12 + 0x7d8u), r2);
L_00135558:;
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_001354b0; }
L_00135568:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0013565c; }
    r0 = 0x46534cu;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (Z) { goto L_0013565c; }
    r2 = (r0) - (0xa0u);
    r6 = 0x4652a0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    r9 = (r4) + (0x400u);
    r3 = 0x1u;
    r9 = (r9) + (0x26u);
    _cfg_wr32((sp + 0xcu), r2);
L_001355a4:;
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r7 = (r12) & (0x1fu);
    r2 = _cfg_asr32(r12, 5u);
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x7d8u));
    _cfg_logic_f((r2) & ((((r7 & 0xFFu) >= 32u) ? 0u : (r3 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_0013564c; }
    r2 = _cfg_rd32((sp + 0xcu));
    r7 = (r4) + ((r12 << 2u));
    r7 = (r7) + (0x400u);
    r2 = (r2) + ((r12 << 2u));
    r12 = _cfg_rd8((r12 + r9));
    r8 = (r2) + (0x1000u);
    r7 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xcu);
    if (Z) { goto L_00135630; }
    r10 = _cfg_rd32(r7);
    r2 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r10, r2, N, Z, C, V);
    if (Z) { goto L_00135630; }
    r2 = 0x4652a4u;
    r11 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (!C || Z) { goto L_00135628; }
    _cfg_wr32(r2, r10);
    r2 = (r2 + 0x4u);
    r10 = _cfg_rd32((r0 + (r1 << 2u)));
    r11 = (r2) + (0x4u);
    r10 = _cfg_rd32((lr + (r10 << 2u)));
    r12 = (r10) | ((r12 << 16u));
    _cfg_wr32(r2, r12);
    _cfg_wr32(r6, r11);
L_00135628:;
    r2 = _cfg_rd32(r7);
    _cfg_wr32(r8, r2);
L_00135630:;
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    r12 = (r2) & (0x1fu);
    r7 = _cfg_asr32(r2, 5u);
    r2 = (r4) + ((r7 << 2u));
    r7 = _cfg_rd32((r2 + 0x7d8u));
    r12 = (r7) & ~((((r12 & 0xFFu) >= 32u) ? 0u : (r3 << (r12 & 31u))));
    _cfg_wr32((r2 + 0x7d8u), r12);
L_0013564c:;
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r0 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0xbdu, N, Z, C, V);
    if (!Z) { goto L_001355a4; }
L_0013565c:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00136c4c; }
    r0 = _cfg_rd32((r4 + 0x590u));
    s[21] = 0x45800000u;
    s[20] = 0x45000000u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00135da4; }
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x4008u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00135da4; }
    r9 = 0xf01c5u;
    r10 = 0xfffu;
    r8 = 0x45800000u;
    s[22] = 0x44ffe000u;
    r7 = 0x0u;
L_001356a4:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    r0 = (((r7) & 0xFFu) >= 32u ? 0u : ((r0) >> ((r7) & 31u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001358f4; }
    r0 = 0x40b4e0u;
    r1 = _cfg_rd32((r0 + (r7 << 2u)));
    r0 = _cfg_rd32((r4 + 0x7c0u));
    r0 = (((r1) & 0xFFu) >= 32u ? 0u : ((r0) >> ((r1) & 31u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001358f4; }
    r0 = (r4) + ((r7 << 2u));
    r0 = _cfg_rd32((r0 + 0x9f4u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00135900; }
    r1 = (r5) + ((r0 << 2u));
    r11 = _cfg_rd32((r1 + 0x74u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135900; }
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_00135900; }
    r0 = (r5) + ((r7 << 2u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r0 + 0x10cu));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x190u));
    if (!Z) { goto L_00135784; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001358f4; }
    r1 = 0x4652a0u;
    r0 = 0x4652a4u;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_00135758; }
    r0 = 0x40b4f8u;
    r12 = _cfg_rd32((r0 + (r7 << 2u)));
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32((r0 + 0x214u));
    r3 = (r3) | ((r12 << 8u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r9);
    }
    r12 = (r2) + (0x8u);
    _cfg_wr32(r1, r12);
L_00135758:;
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((r6 + 0x804u));
    { u32 _a = (r0 + 0x190u); u32 _wb = (r0 + 0x190u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r3 = _cfg_rd32((r0 + 0x84u));
    r0 = 0x1c8u;
    r2 = (r2) + ((r3 << 2u));
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x190u), r0);
    goto L_001358f4;
L_00135784:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135798; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x190u), r0);
L_00135798:;
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x10cu), r11);
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x1cu);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((r6 + 0x81cu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001358a8; }
    r0 = _cfg_rd32((r6 + 0x804u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001357f0; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001357ec; }
    r3 = 0x400u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001357ec:;
    _cfg_wr32((r6 + 0x804u), r0);
L_001357f0:;
    r1 = 0x0u;
    r12 = r10;
    r3 = 0xffu;
L_001357fc:;
    r2 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00135820; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r3, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0013596c; }
L_00135820:;
    r0 = 0x0u;
L_00135824:;
    r11 = _cfg_rd32((r6 + 0x804u));
    r2 = (r2) + (0x400u);
    _cfg_wr32((r11 + (r1 << 2u)), r0);
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r2 = (r2 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 >> 24u), N, Z, C, V); }
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_00135880; }
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[18], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[18] = _cfg_u32((-_cfg_f32(s[18]))); }
    if (!C) { r2 = 0x800u; }
    if (C) { r2 = 0x0u; }
    r11 = s[18];
    (void)_cfg_sub_f(r11, 0x45000000u, N, Z, C, V);
    if (N == V) { s[18] = s[22]; }
    s[0] = static_cast<u32>(_cfg_f32(s[18]));
    r11 = s[0];
    r2 = (r2) | (r11);
L_00135880:;
    r2 = (r0) | ((r2 << 12u));
    r0 = _cfg_rd32((r6 + 0x804u));
    _cfg_wr32((r0 + (r1 << 2u)), r2);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (N != V) { goto L_001357fc; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r1 = (r0) & ~(0x1u);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32(r0, r1);
L_001358a8:;
    r2 = 0x4652a0u;
    r0 = 0x4652a4u;
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001358dc; }
    r0 = 0x40b4f8u;
    r3 = _cfg_rd32((r0 + (r7 << 2u)));
    _cfg_wr32((r1 + 0x4u), r9);
    r12 = (r3 << 8u);
    r3 = (r1) + (0x8u);
    _cfg_wr32(r1, r12);
    _cfg_wr32(r2, r3);
L_001358dc:;
    r2 = _cfg_rd32((r6 + 0x804u));
    r1 = 0x100u;
    r0 = 0x1c8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_001358f4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001356a4; }
L_00135900:;
    r7 = 0x0u;
L_00135904:;
    r0 = ((r7 << 3u)) - (r7);
    r8 = (r4) + ((r0 << 4u));
    r0 = _cfg_rd8((r8 + 0xa20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135d98; }
    r0 = _cfg_rd32((r4 + 0xa0cu));
    r0 = (r0 << 25u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00135b74; }
    r0 = _cfg_rd32((r4 + 0x7c0u));
    r1 = (r7) + (0x8u);
    r0 = (((r1) & 0xFFu) >= 32u ? 0u : ((r0) >> ((r1) & 31u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00135b74; }
    goto L_00135988;
L_0013596c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = s[0];
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r0 = r12; }
    if (!Z && (N == V)) { r0 = s[0]; }
    goto L_00135824;
L_00135988:;
    r0 = _cfg_rd32((r8 + 0xa80u));
    r1 = (r5) + ((r0 << 2u));
    r10 = _cfg_rd32((r1 + 0x74u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r9 = (r5) + ((r7 << 2u));
    r6 = r0;
    r0 = _cfg_rd32((r9 + 0x124u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    r0 = _cfg_rd32((r9 + 0x1a8u));
    if (!Z) { goto L_00135a14; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135b74; }
    r1 = 0x4652a0u;
    r0 = 0x4652a4u;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_001359f0; }
    r3 = _cfg_rd32((r9 + 0x22cu));
    r12 = (r7 << 8u);
    r10 = 0xf01c5u;
    r11 = (r12) + (0x800u);
    r3 = (r3) | (r11);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r10);
    }
    r12 = (r2) + (0x8u);
    _cfg_wr32(r1, r12);
L_001359f0:;
    r2 = _cfg_rd32((r9 + 0x22cu));
    r0 = _cfg_rd32((r6 + 0x804u));
    r1 = _cfg_rd32((r9 + 0x1a8u));
    r2 = (r0) + ((r2 << 2u));
    r0 = 0x1c8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r9 + 0x1a8u), r0);
    goto L_00135b74;
L_00135a14:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r9 + 0x1a8u), r0); }
    _cfg_wr32((r9 + 0x124u), r10);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r10 = (r6) + (0x800u);
    r10 = (r10) + (0x1cu);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00135b28; }
    r0 = _cfg_rd32((r6 + 0x804u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00135a70; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00135a6c; }
    r3 = 0x400u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00135a6c:;
    _cfg_wr32((r6 + 0x804u), r0);
L_00135a70:;
    r9 = 0xfffu;
    r12 = 0x45800000u;
    r1 = 0x0u;
    r3 = 0xffu;
L_00135a80:;
    r2 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00135aa4; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r3, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00135b8c; }
L_00135aa4:;
    r0 = 0x0u;
L_00135aa8:;
    r11 = _cfg_rd32((r6 + 0x804u));
    r2 = (r2) + (0x400u);
    _cfg_wr32((r11 + (r1 << 2u)), r0);
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r2 = (r2 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 >> 24u), N, Z, C, V); }
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_00135b04; }
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[16] = _cfg_u32((-_cfg_f32(s[16]))); }
    if (!C) { r2 = 0x800u; }
    if (C) { r2 = 0x0u; }
    r11 = s[16];
    (void)_cfg_sub_f(r11, 0x45000000u, N, Z, C, V);
    if (N == V) { s[16] = s[22]; }
    s[0] = static_cast<u32>(_cfg_f32(s[16]));
    r11 = s[0];
    r2 = (r2) | (r11);
L_00135b04:;
    r2 = (r0) | ((r2 << 12u));
    r0 = _cfg_rd32((r6 + 0x804u));
    _cfg_wr32((r0 + (r1 << 2u)), r2);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (N != V) { goto L_00135a80; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r10, r0);
L_00135b28:;
    r2 = 0x4652a0u;
    r0 = 0x4652a4u;
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00135b5c; }
    r3 = (r7 << 8u);
    r12 = (r3) + (0x800u);
    r3 = 0xf01c5u;
    r9 = (r1) + (0x8u);
    _cfg_wr32((r1 + 0x4u), r3);
    _cfg_wr32(r1, r12);
    _cfg_wr32(r2, r9);
L_00135b5c:;
    r2 = _cfg_rd32((r6 + 0x804u));
    r1 = 0x100u;
    r0 = 0x1c8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_00135b74:;
    r0 = _cfg_rd32((r4 + 0x7c0u));
    r1 = (r7) + (0x18u);
    r0 = (((r1) & 0xFFu) >= 32u ? 0u : ((r0) >> ((r1) & 31u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00135ba8; }
    goto L_00135d98;
L_00135b8c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = s[0];
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r0 = r9; }
    if (!Z && (N == V)) { r0 = s[0]; }
    goto L_00135aa8;
L_00135ba8:;
    r0 = _cfg_rd32((r8 + 0xa8cu));
    r1 = (r5) + ((r0 << 2u));
    r9 = _cfg_rd32((r1 + 0x74u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r8 = (r5) + ((r7 << 2u));
    r6 = r0;
    r0 = _cfg_rd32((r8 + 0x144u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    r0 = _cfg_rd32((r8 + 0x1c8u));
    if (!Z) { goto L_00135c38; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00135d98; }
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00135c14; }
    r12 = _cfg_rd32((r8 + 0x24cu));
    r3 = 0xf01c5u;
    r9 = (r7 << 8u);
    r10 = (r9) + (0x1000u);
    r12 = (r12) | (r10);
    _cfg_wr32((r0 + 0x4u), r3);
    r9 = (r0) + (0x8u);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r2, r9);
L_00135c14:;
    r2 = _cfg_rd32((r8 + 0x24cu));
    r0 = _cfg_rd32((r6 + 0x804u));
    r1 = _cfg_rd32((r8 + 0x1c8u));
    r2 = (r0) + ((r2 << 2u));
    r0 = 0x1c8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r8 + 0x1c8u), r0);
    goto L_00135d98;
L_00135c38:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r8 + 0x1c8u), r0); }
    _cfg_wr32((r8 + 0x144u), r9);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r9 = (r6) + (0x800u);
    r9 = (r9) + (0x1cu);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00135d4c; }
    r0 = _cfg_rd32((r6 + 0x804u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00135c94; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00135c90; }
    r3 = 0x400u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00135c90:;
    _cfg_wr32((r6 + 0x804u), r0);
L_00135c94:;
    r8 = 0xfffu;
    r12 = 0x45800000u;
    r1 = 0x0u;
    r3 = 0xffu;
L_00135ca4:;
    r2 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00135cc8; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r3, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00135df0; }
L_00135cc8:;
    r0 = 0x0u;
L_00135ccc:;
    r10 = _cfg_rd32((r6 + 0x804u));
    r2 = (r2) + (0x400u);
    _cfg_wr32((r10 + (r1 << 2u)), r0);
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r2 = (r2 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 >> 24u), N, Z, C, V); }
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_00135d28; }
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[19], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[19] = _cfg_u32((-_cfg_f32(s[19]))); }
    if (!C) { r2 = 0x800u; }
    if (C) { r2 = 0x0u; }
    r10 = s[19];
    (void)_cfg_sub_f(r10, 0x45000000u, N, Z, C, V);
    if (N == V) { s[19] = s[22]; }
    s[0] = static_cast<u32>(_cfg_f32(s[19]));
    r10 = s[0];
    r2 = (r2) | (r10);
L_00135d28:;
    r0 = (r0) | ((r2 << 12u));
    r2 = _cfg_rd32((r6 + 0x804u));
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (N != V) { goto L_00135ca4; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r9, r0);
L_00135d4c:;
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00135d80; }
    r3 = (r7 << 8u);
    r12 = (r3) + (0x1000u);
    r3 = 0xf01c5u;
    r8 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r2, r8);
L_00135d80:;
    r2 = _cfg_rd32((r6 + 0x804u));
    r1 = 0x100u;
    r0 = 0x1c8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_00135d98:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00135904; }
L_00135da4:;
    r0 = _cfg_rd32((r4 + 0xe0cu));
    s[18] = 0x437f0000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013671c; }
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x4020u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_0013671c; }
    r1 = 0x409bf0u;
    r2 = (sp) + (0x820u);
    r8 = 0x45800000u;
    r7 = 0x0u;
    { u32 _a = (r1 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r10 = (sp) + (0x820u);
    s[22] = 0x457ff000u;
    s[19] = 0x3f800000u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_00135e20;
L_00135df0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = s[0];
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r0 = r8; }
    if (!Z && (N == V)) { r0 = s[0]; }
    goto L_00135ccc;
L_00135e0c:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00135e20; }
    r0 = _cfg_rd32((r4 + 0x594u));
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_0013604c; }
L_00135e20:;
    r0 = (r4) + ((r7 << 2u));
    r0 = _cfg_rd32((r0 + 0xdf0u));
    r1 = (r5) + ((r0 << 2u));
    r11 = _cfg_rd32((r1 + 0x74u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r9 = (r5) + ((r7 << 2u));
    r6 = r0;
    r0 = _cfg_rd32((r9 + 0x164u));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    r0 = _cfg_rd32((r9 + 0x1e8u));
    if (!Z) { goto L_00135eb0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00136040; }
    r0 = 0x4652a4u;
    r1 = 0x4652a0u;
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_00135e8c; }
    r11 = _cfg_rd32((r10 + (r7 << 2u)));
    r12 = _cfg_rd32((r9 + 0x26cu));
    r3 = 0xf00afu;
    r12 = (r12) | ((r11 << 8u));
    _cfg_wr32((r0 + 0x4u), r3);
    r11 = (r0) + (0x8u);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r1, r11);
L_00135e8c:;
    r0 = _cfg_rd32((r9 + 0x26cu));
    r2 = _cfg_rd32((r6 + 0x810u));
    r1 = _cfg_rd32((r9 + 0x1e8u));
    r2 = (r2) + ((r0 << 2u));
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r9 + 0x1e8u), r0);
    goto L_00136040;
L_00135eb0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r9 + 0x1e8u), r0); }
    _cfg_wr32((r9 + 0x164u), r11);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r9 = (r6) + (0x800u);
    r9 = (r9) + (0x1cu);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00135ff4; }
    r0 = _cfg_rd32((r6 + 0x810u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00135f0c; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00135f08; }
    r3 = 0x200u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00135f08:;
    _cfg_wr32((r6 + 0x810u), r0);
L_00135f0c:;
    r12 = 0xfffu;
    r1 = 0x0u;
    r3 = 0xffu;
L_00135f18:;
    r2 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00135f3c; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r3, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00135fa8; }
L_00135f3c:;
    r0 = 0x0u;
L_00135f40:;
    r11 = _cfg_rd32((r6 + 0x810u));
    _cfg_wr32((r11 + (r1 << 2u)), r0);
    s[0] = _cfg_rd32((r2 + 0x204u));
    r2 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r2 = (r2 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 >> 24u), N, Z, C, V); }
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_00135fd0; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[17]; }
    if (!Z && (N == V)) { goto L_00135fc4; }
    r2 = s[16];
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (N != V) { r2 = s[16]; }
    if (N == V) { s[16] = s[22]; }
    if (N != V) { (void)_cfg_sub_f(r2, 0x45000000u, N, Z, C, V); }
    if (N != V) { goto L_00135fc4; }
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = s[0];
    goto L_00135fd0;
L_00135fa8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = s[0];
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r0 = r12; }
    if (!Z && (N == V)) { r0 = s[0]; }
    goto L_00135f40;
L_00135fc4:;
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = s[0];
L_00135fd0:;
    r2 = (r0) | ((r2 << 12u));
    r0 = _cfg_rd32((r6 + 0x810u));
    _cfg_wr32((r0 + (r1 << 2u)), r2);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00135f18; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x8u);
    _cfg_wr32(r9, r0);
L_00135ff4:;
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136028; }
    r12 = _cfg_rd32((r10 + (r7 << 2u)));
    r3 = 0xf00afu;
    r9 = (r12 << 8u);
    _cfg_wr32((r0 + 0x4u), r3);
    r12 = (r0) + (0x8u);
    _cfg_wr32(r0, r9);
    _cfg_wr32(r2, r12);
L_00136028:;
    r2 = _cfg_rd32((r6 + 0x810u));
    r1 = 0x80u;
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_00136040:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00135e0c; }
L_0013604c:;
    r0 = _cfg_rd32((r4 + 0x594u));
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_0013627c; }
    r0 = _cfg_rd32((r4 + 0xdf8u));
    r1 = (r5) + ((r0 << 2u));
    r7 = _cfg_rd32((r1 + 0x74u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r5 + 0x16cu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x1f0u));
    if (!Z) { goto L_001360f0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013627c; }
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_001360b4; }
    r3 = 0xf00afu;
    r12 = _cfg_rd32((r5 + 0x274u));
    r7 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r2, r7);
L_001360b4:;
    r2 = _cfg_rd32((r5 + 0x274u));
    r0 = _cfg_rd32((r6 + 0x814u));
    r1 = _cfg_rd32((r5 + 0x1f0u));
    r2 = (r0) + ((r2 << 2u));
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x1f0u), r0);
    goto L_0013627c;
L_001360f0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r5 + 0x1f0u), r0); }
    _cfg_wr32((r5 + 0x16cu), r7);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r7 = (r6) + (0x800u);
    r7 = (r7) + (0x1cu);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00136234; }
    r0 = _cfg_rd32((r6 + 0x814u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013614c; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00136148; }
    r3 = 0x200u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00136148:;
    _cfg_wr32((r6 + 0x814u), r0);
L_0013614c:;
    r12 = 0xfffu;
    r1 = 0x0u;
    r2 = 0xffu;
L_00136158:;
    r3 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r3 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_0013617c; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r2, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_001361e8; }
L_0013617c:;
    r0 = 0x0u;
L_00136180:;
    r9 = _cfg_rd32((r6 + 0x814u));
    _cfg_wr32((r9 + (r1 << 2u)), r0);
    s[0] = _cfg_rd32((r3 + 0x204u));
    r3 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r3 = (r3 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r2, (r3 >> 24u), N, Z, C, V); }
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_00136210; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[17], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[17]; }
    if (!Z && (N == V)) { goto L_00136204; }
    r3 = s[0];
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (N != V) { r3 = s[0]; }
    if (N == V) { s[0] = s[22]; }
    if (N != V) { (void)_cfg_sub_f(r3, 0x45000000u, N, Z, C, V); }
    if (N != V) { goto L_00136204; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r3 = s[0];
    goto L_00136210;
L_001361e8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = s[0];
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r0 = r12; }
    if (!Z && (N == V)) { r0 = s[0]; }
    goto L_00136180;
L_00136204:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r3 = s[0];
L_00136210:;
    r3 = (r0) | ((r3 << 12u));
    r0 = _cfg_rd32((r6 + 0x814u));
    _cfg_wr32((r0 + (r1 << 2u)), r3);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00136158; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32(r7, r0);
L_00136234:;
    r0 = 0x4652a4u;
    r3 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136264; }
    r2 = 0xf00afu;
    r12 = 0x0u;
    r7 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r3, r7);
L_00136264:;
    r2 = _cfg_rd32((r6 + 0x814u));
    r1 = 0x80u;
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_0013627c:;
    r0 = 0x0u;
L_00136280:;
    r1 = (r4) + ((r0 << 2u));
    r2 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0xdfcu));
    r2 = _cfg_rd32((r2 + 0x170u));
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x74u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_001362ac; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00136280; }
L_001362ac:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r9 = (sp) + (0x8u);
    if (Z) { goto L_00136314; }
    r8 = 0x1ffu;
    r7 = 0x0u;
    s[23] = 0x3f000000u;
    s[22] = 0x43000000u;
    r11 = 0xffu;
    r9 = r7;
L_001362d0:;
    r0 = (r4) + ((r7 << 2u));
    r0 = _cfg_rd32((r0 + 0xdfcu));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r5) + ((r7 << 2u));
    r10 = (r6) + (0x800u);
    r1 = _cfg_rd32((r0 + 0x1f4u));
    r10 = (r10) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x1f4u), r9); }
    r0 = _cfg_rd32((r6 + 0x81cu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0013662c; }
    r0 = _cfg_rd32((r6 + 0x818u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001364fc; }
    goto L_00136528;
L_00136314:;
    r0 = _cfg_rd32((r5 + 0x1f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x1f8u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0013633c; }
    r0 = _cfg_rd32((r5 + 0x1fcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x200u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0013671c; }
L_0013633c:;
    r8 = 0x0u;
    r7 = 0x200u;
    r0 = r8;
    r12 = r8;
L_0013634c:;
    r1 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd32((r1 + 0x1f4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013637c; }
    r3 = _cfg_rd32((r1 + 0x278u));
    _cfg_wr32((r1 + 0x1f4u), r12);
    (void)_cfg_sub_f(r3, r7, N, Z, C, V);
    if (!C) { r7 = r3; }
    r2 = (r2) + (r3);
    r3 = (r2) - (0x1u);
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (C && !Z) { r8 = r3; }
L_0013637c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0013634c; }
    r10 = 0x0u;
    r11 = 0xffu;
L_00136390:;
    r0 = (r4) + ((r10 << 2u));
    r0 = _cfg_rd32((r0 + 0xdfcu));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    if (!C || Z) { r1 = (r10 << 3u); }
    r6 = r7;
    if (!C || Z) { r2 = (((r1) & 0xFFu) >= 32u ? 0u : ((r11) << ((r1) & 31u))); }
    if (C && !Z) { goto L_001363d4; }
L_001363b0:;
    r12 = _cfg_rd32((r0 + 0x818u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r12 = _cfg_rd8((r12 + r6));
    r3 = (r3) & ~(r2);
    r3 = (r3) | ((((r1 & 0xFFu) >= 32u) ? 0u : (r12 << (r1 & 31u))));
    _cfg_wr32((r9 + (r6 << 2u)), r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C || Z) { goto L_001363b0; }
L_001363d4:;
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00136390; }
    (void)_cfg_sub_f(r7, 0x100u, N, Z, C, V);
    if (C) { goto L_001364a8; }
    (void)_cfg_sub_f(r8, 0x100u, N, Z, C, V);
    if (!C) { goto L_00136474; }
    r6 = 0x4652a0u;
    r10 = 0x4652a4u;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136420; }
    r2 = 0xf00afu;
    r12 = (r7) | (0x400u);
    r3 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r6, r3);
L_00136420:;
    r1 = (0x100u) - (r7);
    r2 = (r9) + ((r7 << 2u));
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136458; }
    r2 = 0xf00afu;
    r3 = 0x500u;
    r12 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32(r6, r12);
L_00136458:;
    r2 = (r9) + (0x400u);
    r1 = (r8) - (0xffu);
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0013671c;
L_00136474:;
    r1 = 0x4652a0u;
    r0 = 0x4652a4u;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_001364dc; }
    r3 = 0xf00afu;
    r6 = (r7) | (0x400u);
    r12 = (r2) + (0x8u);
    _cfg_wr32((r2 + 0x4u), r3);
    _cfg_wr32(r2, r6);
    _cfg_wr32(r1, r12);
    goto L_001364dc;
L_001364a8:;
    r2 = 0x4652a0u;
    r0 = 0x4652a4u;
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001364dc; }
    r3 = (r7) - (0x100u);
    r12 = (r3) | (0x500u);
    r3 = 0xf00afu;
    r6 = (r1) + (0x8u);
    _cfg_wr32((r1 + 0x4u), r3);
    _cfg_wr32(r1, r12);
    _cfg_wr32(r2, r6);
L_001364dc:;
    r0 = (r8) - (r7);
    r1 = (r0) + (0x1u);
    r2 = (r9) + ((r7 << 2u));
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0013671c;
L_001364fc:;
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00136524; }
    r3 = 0x200u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00136524:;
    _cfg_wr32((r6 + 0x818u), r0);
L_00136528:;
    s[1] = s[18];
    r1 = 0x0u;
L_00136530:;
    s[2] = s[23];
    r0 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd32((r6 + 0x818u));
    s[0] = _cfg_rd32((r0 + 0x4u));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[19]; }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    _cfg_wr8((r2 + r1), r0);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (N != V) { goto L_00136530; }
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (N != V) { s[16] = s[17]; }
    if (N != V) { r0 = 0x43800000u; }
    if (N == V) { goto L_00136618; }
L_00136578:;
    r2 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = s[0];
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r2 = (r2 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r11, (r2 >> 24u), N, Z, C, V); }
    if (Z) { r2 = _cfg_rd32((r6 + 0x818u)); }
    if (Z) { _cfg_wr8((r2 + r1), r9); }
    if (Z) { goto L_0013660c; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[16]; }
    if (!Z && (N == V)) { goto L_001365f8; }
    r2 = s[0];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { r2 = s[0]; }
    if (N == V) { s[0] = s[1]; }
    if (N != V) { (void)_cfg_sub_f(r2, 0x43000000u, N, Z, C, V); }
    if (N != V) { goto L_001365f8; }
    r3 = _cfg_rd32((r6 + 0x818u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[22]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = s[0];
    _cfg_wr8((r3 + r1), r2);
    goto L_0013660c;
L_001365f8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[22]));
    r3 = _cfg_rd32((r6 + 0x818u));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = s[0];
    _cfg_wr8((r3 + r1), r2);
L_0013660c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (N != V) { goto L_00136578; }
L_00136618:;
    r0 = _cfg_rd32((r6 + 0x818u));
    _cfg_wr8((r0 + r1), r9);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x20u);
    _cfg_wr32(r10, r0);
L_0013662c:;
    r3 = (r7 << 3u);
    r0 = 0x0u;
    r2 = (((r3) & 0xFFu) >= 32u ? 0u : ((r11) << ((r3) & 31u)));
    r1 = (sp) + (0x8u);
L_0013663c:;
    r10 = _cfg_rd32((r6 + 0x818u));
    r12 = _cfg_rd32((r1 + (r0 << 2u)));
    r10 = _cfg_rd8((r10 + r0));
    r12 = (r12) & ~(r2);
    r12 = (r12) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r10 << (r3 & 31u))));
    _cfg_wr32((r1 + (r0 << 2u)), r12);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (N != V) { goto L_0013663c; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001362d0; }
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0013671c; }
    r6 = 0x4652a0u;
    r8 = 0x4652a4u;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_001366a4; }
    r2 = 0xf00afu;
    r3 = 0x400u;
    r12 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32(r6, r12);
L_001366a4:;
    r7 = (sp) + (0x8u);
    r2 = r7;
    r1 = 0x100u;
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001366dc; }
    r3 = 0xf00afu;
    r2 = 0x500u;
    r12 = (r1) + (0x8u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r6, r12);
L_001366dc:;
    r2 = (r7) + (0x400u);
    r1 = 0x100u;
    r0 = 0xb0u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
    r0 = 0x0u;
L_001366f8:;
    r1 = (r4) + ((r0 << 2u));
    r2 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0xdfcu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x74u));
    _cfg_wr32((r2 + 0x170u), r1);
    if (N != V) { goto L_001366f8; }
L_0013671c:;
    r0 = _cfg_rd32((r4 + 0x624u));
    _cfg_logic_f((r0) & (0x7u), N, Z);
    if (Z) { goto L_00136944; }
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x4010u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_00136944; }
    r0 = _cfg_rd32((r4 + 0xe64u));
    r1 = (r5) + ((r0 << 2u));
    r7 = _cfg_rd32((r1 + 0x74u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r5 + 0x180u));
    r8 = 0xf00e6u;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x204u));
    if (!Z) { goto L_001367b8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00136944; }
    r2 = 0x4652a0u;
    r0 = 0x4652a4u;
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136794; }
    r3 = _cfg_rd32((r5 + 0x288u));
    r12 = (r1) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r2, r12);
L_00136794:;
    r0 = _cfg_rd32((r5 + 0x288u));
    r2 = _cfg_rd32((r6 + 0x808u));
    r1 = _cfg_rd32((r5 + 0x204u));
    r2 = (r2) + ((r0 << 2u));
    r0 = 0xe8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x204u), r0);
    goto L_00136944;
L_001367b8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r5 + 0x204u), r0); }
    _cfg_wr32((r5 + 0x180u), r7);
    r0 = _cfg_rd32((r6 + 0x81cu));
    r7 = (r6) + (0x800u);
    r7 = (r7) + (0x1cu);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00136904; }
    r0 = _cfg_rd32((r6 + 0x808u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00136814; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00136810; }
    r3 = 0x200u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00136810:;
    _cfg_wr32((r6 + 0x808u), r0);
L_00136814:;
    r9 = 0x45800000u;
    r12 = 0x7ffu;
    r1 = 0x0u;
    s[2] = 0x40000000u;
    s[3] = 0x45fff800u;
    r2 = 0xffu;
    r3 = r1;
L_00136830:;
    r0 = (r6) + ((r1 << 2u));
    s[0] = _cfg_rd32((r0 + 0x204u));
    r10 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { r10 = (r10 << 1u); }
    if (!Z) { (void)_cfg_sub_f(r2, (r10 >> 24u), N, Z, C, V); }
    if (Z) { r10 = _cfg_rd32((r6 + 0x808u)); }
    if (Z) { _cfg_wr32((r10 + (r1 << 2u)), r3); }
    if (Z) { goto L_001368b4; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_vcmp_f(s[17], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[1] = s[17]; }
    if (!Z && (N == V)) { goto L_001368a0; }
    r10 = s[1];
    (void)_cfg_sub_f(r10, 0x46000000u, N, Z, C, V);
    if (N != V) { r10 = s[1]; }
    if (N == V) { s[1] = s[3]; }
    if (N != V) { (void)_cfg_sub_f(r10, r9, N, Z, C, V); }
    if (N != V) { goto L_001368a0; }
    r11 = _cfg_rd32((r6 + 0x808u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[21]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r10 = s[0];
    _cfg_wr32((r11 + (r1 << 2u)), r10);
    goto L_001368b4;
L_001368a0:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[21]));
    r11 = _cfg_rd32((r6 + 0x808u));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r10 = s[0];
    _cfg_wr32((r11 + (r1 << 2u)), r10);
L_001368b4:;
    s[0] = _cfg_rd32((r0 + 0x4u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_001368d4; }
    r0 = (r0 << 1u);
    (void)_cfg_sub_f(r2, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00136958; }
L_001368d4:;
    r0 = 0x0u;
L_001368d8:;
    r10 = r0;
    r0 = _cfg_rd32((r6 + 0x808u));
    r11 = _cfg_rd32((r0 + (r1 << 2u)));
    r10 = (r11) | ((r10 << 13u));
    _cfg_wr32((r0 + (r1 << 2u)), r10);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00136830; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r7, r0);
L_00136904:;
    r0 = 0x4652a4u;
    r2 = 0x4652a0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_0013692c; }
    r3 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    }
    r12 = (r0) + (0x8u);
    _cfg_wr32(r2, r12);
L_0013692c:;
    r2 = _cfg_rd32((r6 + 0x808u));
    r1 = 0x80u;
    r0 = 0xe8u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x818u), r0);
L_00136944:;
    r1 = _cfg_rd32((r4 + 0x624u));
    r0 = 0x7u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00136c4c; }
    goto L_00136974;
L_00136958:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x45000000u, N, Z, C, V);
    if (N != V) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (N == V) { r0 = r12; }
    if (N != V) { r0 = s[0]; }
    goto L_001368d8;
L_00136974:;
    r0 = _cfg_rd32((sp + 0x854u));
    r1 = 0x2004000u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00136c4c; }
L_0013698c:;
    r2 = (r4) + ((r0 << 2u));
    r1 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd32((r2 + 0xe78u));
    r3 = _cfg_rd32((r1 + 0x184u));
    r2 = (r5) + ((r2 << 2u));
    r1 = _cfg_rd32((r2 + 0x74u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_001369b8; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0013698c; }
L_001369b8:;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00136c4c; }
    r8 = 0x0u;
    s[16] = s[17];
    _cfg_wr32((sp + 0x10u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    _cfg_wr32((sp + 0x20u), r8);
    _cfg_wr32((sp + 0x24u), r8);
    s[19] = 0x42fe0000u;
    _cfg_wr32((sp + 0x28u), r8);
    _cfg_wr32((sp + 0x2cu), r8);
    _cfg_wr32((sp + 0x30u), r8);
    _cfg_wr32((sp + 0x34u), r8);
    _cfg_wr32((sp + 0x38u), r8);
    r9 = 0x20u;
    _cfg_wr32((sp + 0x3cu), r8);
    _cfg_wr32((sp + 0x40u), r8);
    _cfg_wr32((sp + 0x44u), r8);
    _cfg_wr32((sp + 0x48u), r8);
    _cfg_wr32((sp + 0x4cu), r8);
L_00136a10:;
    r0 = (r4) + ((r8 << 2u));
    r0 = _cfg_rd32((r0 + 0xe78u));
    r0 = __h18_call_002aa908(r0, r1, r2, r3);
    r6 = r0;
    r10 = (r0) + (0x800u);
    r0 = _cfg_rd32((r0 + 0x81cu));
    r10 = (r10) + (0x1cu);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00136b0c; }
    r0 = _cfg_rd32((r6 + 0x80cu));
    r7 = (r6) + (0x800u);
    r7 = (r7) + (0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00136a74; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00136a70; }
    r3 = 0x40u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00136a70:;
    _cfg_wr32((r6 + 0x80cu), r0);
L_00136a74:;
    lr = 0x43800000u;
    r0 = 0x0u;
    r2 = 0xffu;
L_00136a80:;
    r1 = (r6) + ((r0 << 2u));
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r3 = s[0];
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00136aa8; }
    r3 = (r3 << 1u);
    (void)_cfg_sub_f(r2, (r3 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00136b94; }
L_00136aa8:;
    r3 = 0x0u;
L_00136aac:;
    r12 = _cfg_rd32((r6 + 0x80cu));
    _cfg_wr32((r12 + (r0 << 2u)), r3);
    s[0] = _cfg_rd32((r1 + 0x24u));
    r11 = _cfg_rd32(r7);
    r12 = (r9) + ((r0 << 2u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r3 = s[0];
    r3 = (r3) & (0x7fu);
    _cfg_wr32((r11 + r12), r3);
    s[0] = _cfg_rd32((r1 + 0x24u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00136af4; }
    r1 = _cfg_rd32((r6 + 0x80cu));
    r3 = (r3) | (0x80u);
    _cfg_wr32((r1 + r12), r3);
L_00136af4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00136a80; }
    r0 = _cfg_rd32((r6 + 0x81cu));
    r0 = (r0) & ~(0x4u);
    _cfg_wr32(r10, r0);
L_00136b0c:;
    r3 = (r6) + (0x800u);
    r0 = 0x0u;
    r1 = (sp) + (0x10u);
    r2 = (r8 << 3u);
    r3 = (r3) + (0xcu);
L_00136b20:;
    r12 = _cfg_rd32((r6 + 0x80cu));
    r7 = (r9) + ((r0 << 2u));
    r10 = _cfg_rd32((r1 + (r0 << 2u)));
    r7 = _cfg_rd32((r12 + r7));
    r12 = (r1) + ((r0 << 2u));
    r7 = (r10) | ((((r2 & 0xFFu) >= 32u) ? 0u : (r7 << (r2 & 31u))));
    _cfg_wr32((r1 + (r0 << 2u)), r7);
    r7 = _cfg_rd32(r3);
    r10 = _cfg_rd32((r12 + 0x20u));
    r7 = _cfg_rd32((r7 + (r0 << 2u)));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r7 = (r10) | ((((r2 & 0xFFu) >= 32u) ? 0u : (r7 << (r2 & 31u))));
    _cfg_wr32((r12 + 0x20u), r7);
    if (N != V) { goto L_00136b20; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00136a10; }
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00136c4c; }
    goto L_00136bac;
L_00136b94:;
    r3 = s[0];
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(_cfg_f32(s[0])); }
    if (Z || (N != V)) { r3 = 0xffu; }
    if (!Z && (N == V)) { r3 = s[0]; }
    goto L_00136aac;
L_00136bac:;
    r0 = _cfg_rd32((sp + 0x818u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00136bc4; }
    r1 = 0x2du;
    r0 = 0xc0u;
    r0 = __h18_call_002aabb0(r0, r1, r2, r3);
L_00136bc4:;
    r6 = 0x4652a0u;
    r7 = 0x4652a4u;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136bf0; }
    r3 = 0xf0123u;
    r2 = 0x0u;
    r12 = (r1) + (0x8u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r6, r12);
L_00136bf0:;
    r2 = (sp) + (0x10u);
    r1 = 0x10u;
    r0 = 0x124u;
    r0 = __h18_call_002aaa1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136c24; }
    r2 = 0x0u;
    r12 = 0x100u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x8u);
    _cfg_wr32(r6, r3);
L_00136c24:;
    r0 = 0x0u;
L_00136c28:;
    r1 = (r4) + ((r0 << 2u));
    r2 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0xe78u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x74u));
    _cfg_wr32((r2 + 0x184u), r1);
    if (N != V) { goto L_00136c28; }
L_00136c4c:;
    r0 = _cfg_rd32((sp + 0x858u));
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (Z) { goto L_00136d98; }
    r0 = _cfg_rd32((sp + 0x854u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { goto L_00136c78; }
    r0 = _cfg_rd32((r4 + 0xe38u));
    r1 = _cfg_rd32((r5 + 0x644u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00136d98; }
L_00136c78:;
    r0 = _cfg_rd8((r5 + 0x656u));
    r1 = _cfg_rd32((r4 + 0xe38u));
    r2 = _cfg_rd8((r5 + 0x654u));
    r4 = _cfg_rd8((r5 + 0x655u));
    r3 = _cfg_rd8((r5 + 0x657u));
    r12 = 0x4652a0u;
    r6 = 0x4652a4u;
    _cfg_wr32((r5 + 0x644u), r1);
    r0 = (r0 << 2u);
    r1 = _cfg_rd32(r12);
    r7 = _cfg_rd32(r6);
    r2 = (r2) | ((r4 << 1u));
    r0 = (r0) | ((r3 << 3u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    r0 = (r0) | (r2);
    if (C) { goto L_00136ccc; }
    r4 = 0xf0111u;
    r3 = 0x1u;
    r7 = (r1) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r12, r7);
L_00136ccc:;
    r2 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { goto L_00136cf0; }
    r4 = 0xf0110u;
    r3 = 0x1u;
    r7 = (r2) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r12, r7);
L_00136cf0:;
    r3 = 0xf0112u;
    r1 = _cfg_rd32((r5 + 0x644u));
    r2 = (r3) + (0x2u);
    r1 = (r1) - (0x6000u);
    r1 = _cfg_sub_f(r1, 0x30u, N, Z, C, V);
    r7 = (r3) | (_cfg_asr32(r3, 18u));
    r4 = (r2) | (_cfg_asr32(r2, 19u));
    if (Z) { goto L_00136dac; }
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (Z) { goto L_00136f00; }
    (void)_cfg_sub_f(r1, 0x21u, N, Z, C, V);
    if (!Z) { goto L_00136d98; }
    r1 = _cfg_rd32(r12);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136d40; }
    r5 = 0xfu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r8 = (r1) + (0x8u);
    _cfg_wr32(r12, r8);
L_00136d40:;
    r0 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136d64; }
    r5 = 0xfu;
    _cfg_wr32((r0 + 0x4u), r3);
    r7 = (r0) + (0x8u);
    _cfg_wr32(r0, r5);
    _cfg_wr32(r12, r7);
L_00136d64:;
    r1 = _cfg_rd32(r12);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136d88; }
    r3 = 0x3u;
    _cfg_wr32((r1 + 0x4u), r2);
    r5 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r12, r5);
L_00136d88:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_00136f78; }
L_00136d98:;
    sp = (sp) + (0x800u);
    sp = (sp) + (0x34u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00136dac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00136de8; }
    r1 = _cfg_rd32((r5 + 0x688u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00136de0; }
    r1 = _cfg_rd8((r5 + 0x64cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00136de0; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x64du)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00136de4; }
L_00136de0:;
    r0 = 0x1u;
L_00136de4:;
    r1 = 0x2u;
L_00136de8:;
    r8 = _cfg_rd8((r5 + 0x64bu));
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x4u; }
    if (Z) { r1 = 0x0u; }
    r0 = (r0) | (r1);
    if (!Z) { r1 = _cfg_rd8((r5 + 0x658u)); }
    r8 = _cfg_rd8((r5 + 0x64au));
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r1 = 0x0u; }
    if (!Z) { r1 = 0x8u; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = (r0) | (r1);
    if (!Z) { r1 = 0x10u; }
    if (Z) { r1 = 0x0u; }
    r0 = (r0) | (r1);
    if (!Z) { r1 = _cfg_rd32((r5 + 0x65cu)); }
    r5 = _cfg_rd32(r12);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r1 = 0x0u; }
    if (!Z) { r1 = 0x20u; }
    r0 = (r0) | (r1);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C) { goto L_00136e68; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r8 = 0xfu; }
    if (Z) { r8 = 0x0u; }
    _cfg_wr32((r5 + 0x4u), r3);
    r9 = (r5) + (0x8u);
    _cfg_wr32(r5, r8);
    _cfg_wr32(r12, r9);
L_00136e68:;
    r3 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C) { goto L_00136e90; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r5 = 0xfu; }
    if (Z) { r5 = 0x0u; }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r8 = (r3) + (0x8u);
    _cfg_wr32(r12, r8);
L_00136e90:;
    r3 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C) { goto L_00136ed4; }
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0xau), N, Z); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { r5 = 0x2u; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x22u), N, Z); }
    if (Z) { r7 = 0x0u; }
    if (!Z) { r7 = 0x1u; }
    r5 = (r5) | (r7);
    _cfg_wr32((r3 + 0x4u), r2);
    r7 = (r3) + (0x8u);
    _cfg_wr32(r3, r5);
    _cfg_wr32(r12, r7);
L_00136ed4:;
    r2 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_00136d98; }
    r2 = (r0) & (0x8u); _cfg_logic_f(r2, N, Z);
    r3 = (r0) & (0x20u);
    if (!Z) { r2 = 0x2u; }
    r2 = (r2) | ((r3 >> 5u));
    r3 = (r1) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    goto L_00136f84;
L_00136f00:;
    r0 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136f20; }
    r5 = 0xfu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r8 = (r0) + (0x8u);
    _cfg_wr32(r12, r8);
L_00136f20:;
    r1 = _cfg_rd32(r12);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136f44; }
    r5 = 0xfu;
    _cfg_wr32((r1 + 0x4u), r3);
    r7 = (r1) + (0x8u);
    _cfg_wr32(r1, r5);
    _cfg_wr32(r12, r7);
L_00136f44:;
    r1 = _cfg_rd32(r12);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_00136f68; }
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r2);
    r5 = (r1) + (0x8u);
    _cfg_wr32(r1, r3);
    _cfg_wr32(r12, r5);
L_00136f68:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00136d98; }
L_00136f78:;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (r0) + (0x8u);
L_00136f84:;
    _cfg_wr32(r12, r3);
    goto L_00136d98;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

} // namespace smt4::engine
