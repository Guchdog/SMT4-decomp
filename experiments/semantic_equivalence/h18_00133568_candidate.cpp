#include "engine/block_133568.h"

#include <cstdint>
#include <cstring>

using smt4::engine::GpuContext;
using smt4::engine::GpuPassState;
using smt4::engine::GpuPipelineState;
using smt4::engine::UniformDescriptor;

namespace {

constexpr u32 ADDR_GPU_CMD_CURSOR = 0x004652A0u;
constexpr u32 ADDR_GPU_CMD_END    = 0x004652A4u;
constexpr u32 ADDR_GPU_PIPELINE   = 0x004652ACu;
constexpr u32 ADDR_LCD_GPU_STATE  = 0x004655C0u;
constexpr u32 ADDR_TEX_ALLOC_CB   = 0x0044E330u;
constexpr u32 ADDR_PICA_REG_MAP   = 0x004E4F54u;

constexpr u32 ADDR_FUNC_002AA908  = 0x002AA908u;
constexpr u32 ADDR_FUNC_002AA938  = 0x002AA938u;
constexpr u32 ADDR_FUNC_002AAA1C  = 0x002AAA1Cu;
constexpr u32 ADDR_FUNC_002AABB0  = 0x002AABB0u;

using TextureAllocFn = void* (*)(u32 size, u32 align, u32 flags, u32 extra);

inline u32 call_002aa908(u32 index) {
    return reinterpret_cast<u32 (*)(u32)>(ADDR_FUNC_002AA908)(index);
}

inline void call_002aa938(u32 reg, u32 count, const void* data) {
    reinterpret_cast<void (*)(u32, u32, const void*)>(ADDR_FUNC_002AA938)(reg, count, data);
}

inline void call_002aaa1c(u32 reg, u32 count, const void* data) {
    reinterpret_cast<void (*)(u32, u32, const void*)>(ADDR_FUNC_002AAA1C)(reg, count, data);
}

inline void call_002aabb0(u32 reg, u32 count) {
    reinterpret_cast<void (*)(u32, u32)>(ADDR_FUNC_002AABB0)(reg, count);
}

constexpr u32 kGpuConst_0040b4e0[6] = {
    0x10u, 0x11u, 0x13u, 0x14u, 0x15u, 0x16u
};

constexpr u32 kGpuConst_0040b4f8[6] = {
    0x00u, 0x01u, 0x03u, 0x04u, 0x05u, 0x06u
};

constexpr u32 kGpuStateTable_004652bc[] = {
    0x00u, 0x06u, 0x07u, 0x08u, 0x0Eu, 0x0Fu, 0x10u, 0x11u,
    0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x19u, 0x1Au, 0x1Bu,
    0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x20u, 0x26u, 0x28u, 0xBDu
};

constexpr u32 kGpuStateTable_0046531c[] = {
    0x09u, 0x0Au, 0x0Bu, 0x0Cu, 0x0Du, 0xBDu
};

constexpr u32 kGpuStateTable_00465334[] = {
    0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0xBDu
};

constexpr u32 kGpuStateTable_0046534c[] = {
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

inline void EmitCmd(u32 param, u32 header) {
    u32*& cursor = *reinterpret_cast<u32**>(ADDR_GPU_CMD_CURSOR);
    u32* end = *reinterpret_cast<u32* const*>(ADDR_GPU_CMD_END);
    if (cursor < end) {
        *cursor++ = param;
        *cursor++ = header;
    }
}

inline u32 EncodeDepthFloat(f32 val) {
    union {
        f32 f;
        u32 u;
    } conv = {val};
    u32 u = conv.u;
    s32 exp = 0;
    if ((u & 0x7FFFFFFFu) != 0) {
        exp = static_cast<s32>((u >> 23) & 0xFFu) - 0x40;
    }
    u32 mant = (u & 0x007FFFFFu) >> 7;
    u32 sign = u >> 31;
    if (exp >= 0) {
        return (sign << 23) | (static_cast<u32>(exp) << 16) | mant;
    }
    return sign << 23;
}

inline void MarkTableDirty(GpuPassState* pass, u8* shadow_base, const u32* table) {
    for (u32 idx = 0; table[idx] != 0xBDu; ++idx) {
        u32 reg = table[idx];
        u8 flag = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
        if (flag != 0) {
            u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
            *reinterpret_cast<u32*>(shadow_base + 0x100C + reg * 4) = ~val;
            pass->dirty_masks[reg >> 5] |= (1u << (reg & 0x1Fu));
        }
    }
}

inline void SyncTableRegs(GpuPassState* pass, u8* shadow_base, const u32* table, const u32* reg_map) {
    for (u32 idx = 0; table[idx] != 0xBDu; ++idx) {
        u32 reg = table[idx];
        if (pass->dirty_masks[reg >> 5] & (1u << (reg & 0x1Fu))) {
            u8 mask = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pass) + 0x426 + reg);
            if (mask != 0) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + reg * 4);
                u32 cached = *reinterpret_cast<const u32*>(shadow_base + 0x100C + reg * 4);
                if (val != cached) {
                    EmitCmd(val, reg_map[reg] | (static_cast<u32>(mask) << 16));
                    *reinterpret_cast<u32*>(shadow_base + 0x100C + reg * 4) = val;
                }
            }
            pass->dirty_masks[reg >> 5] &= ~(1u << (reg & 0x1Fu));
        }
    }
}

} // namespace

extern "C" void h18_00133568_candidate(void* gpu, u32 dirty_flags) {
    GpuContext* gpu_arg = static_cast<GpuContext*>(gpu);
    GpuContext* lcd_gpu = *reinterpret_cast<GpuContext* const*>(ADDR_LCD_GPU_STATE);

    // Stage 1: Scissor and Viewport setup
    if ((dirty_flags & 0x1000u) && (gpu_arg->flags & 0x200u)) {
        s32 x0, y0, x1, y1;
        u32 mode;
        if (lcd_gpu->scissor_enabled != 0) {
            x0 = lcd_gpu->scissor_x0;
            y0 = lcd_gpu->scissor_y0;
            x1 = lcd_gpu->scissor_w + x0 - 1;
            y1 = lcd_gpu->scissor_h + y0 - 1;

            if (lcd_gpu->screen_width <= x0) {
                x0 = lcd_gpu->screen_width - 1;
            }
            if (x0 < 0) {
                x0 = 0;
            }

            if (lcd_gpu->screen_height <= y0) {
                y0 = lcd_gpu->screen_height - 1;
            }
            if (y0 < 0) {
                y0 = 0;
            }

            if (lcd_gpu->screen_width <= x1) {
                x1 = lcd_gpu->screen_width - 1;
            }
            if (x1 < 0) {
                x1 = 0;
            }

            if (lcd_gpu->screen_height <= y1) {
                y1 = lcd_gpu->screen_height - 1;
            }
            if (y1 < 0) {
                y1 = 0;
            }
            mode = 3;
        } else {
            x0 = 0;
            y0 = 0;
            x1 = lcd_gpu->screen_width - 1;
            y1 = lcd_gpu->screen_height - 1;
            mode = 0;
        }

        EmitCmd(mode, 0x000F0065u);
        EmitCmd(static_cast<u32>(x0) | (static_cast<u32>(y0) << 16), 0x000F0066u);
        EmitCmd(static_cast<u32>(x1) | (static_cast<u32>(y1) << 16), 0x000F0067u);
    }

    GpuPipelineState& pipeline = *reinterpret_cast<GpuPipelineState*>(ADDR_GPU_PIPELINE);
    if (pipeline.active_pass == nullptr || *pipeline.active_pass == nullptr) {
        return;
    }
    GpuPassState* pass = *pipeline.active_pass;
    u8* shadow_base = reinterpret_cast<u8*>(pipeline.active_pass);

    // Stage 2: Texture combiner / TEV stage configuration
    if (dirty_flags & 0x0004u) {
        u32 flag_424 = (pass->byte_424 != 0) ? 1u : 0u;
        if (flag_424 != pipeline.prev_flag_424 || (lcd_gpu->flags_04 & 4u)) {
            call_002aabb0(0x251, 10);
            call_002aabb0(0x200, 30);
            EmitCmd((flag_424 != 0) ? 2u : 0u, 0x00010229u);
            call_002aabb0(0x200, 30);
            pipeline.prev_flag_424 = flag_424;
            EmitCmd((flag_424 != 0) ? 1u : 0u, 0x00010244u);
        }
    }

    // Stage 3: Vertex shader float uniforms
    if ((dirty_flags & 0x0001u) && (gpu_arg->flags & 0x100000u)) {
        const auto* desc = reinterpret_cast<const UniformDescriptor*>(pass->dword_414);
        if (pass->byte_424 != 0) {
            EmitCmd(0u, 0x000F029Bu);
            if (desc != nullptr) {
                call_002aaa1c(0x29C, desc->count_04, desc->data_00);
            }
            EmitCmd(1u, 0x000F028Fu);
            EmitCmd(0u, 0x000F02A5u);
            if (desc != nullptr) {
                call_002aaa1c(0x2A6, desc->count_0c, desc->data_08);
            }
        } else {
                if (desc != nullptr && desc->count_04 > 0x200u) {
                EmitCmd(0x200u, 0x000F029Bu);
                const u8* data_p = reinterpret_cast<const u8*>(desc->data_00) + 0x800;
                call_002aaa1c(0x29C, desc->count_04 - 0x200u, data_p);
                EmitCmd(1u, 0x000F028Fu);
            }
        }
        EmitCmd(0u, 0x000F02CBu);
        if (desc != nullptr) {
            u32 c = desc->count_04 > 0x200u ? 0x200u : desc->count_04;
            call_002aaa1c(0x2CC, c, desc->data_00);
        }
        EmitCmd(1u, 0x000F02BFu);
        EmitCmd(0u, 0x000F02D5u);
        if (desc != nullptr) {
            call_002aaa1c(0x2D6, desc->count_0c, desc->data_08);
        }
    }

    // Stage 4: VS uniform inverted bitmasks
    if (dirty_flags & 0x0004u) {
        if (pass->byte_424 != 0 && (gpu_arg->flags & 0x800000u)) {
            for (u32 idx = 1; idx <= 8; ++idx) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + idx * 4);
                *reinterpret_cast<u32*>(shadow_base + 0x100C + idx * 4) = ~val;
            }
        }
        if (gpu_arg->flags & 0x1000000u) {
            for (u32 idx = 9; idx <= 16; ++idx) {
                u32 val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x4E4 + idx * 4);
                *reinterpret_cast<u32*>(shadow_base + 0x100C + idx * 4) = ~val;
            }
        }
    }

    // Stage 5: VS Matrix registers (0x290 / 0x2C0)
    if ((dirty_flags & 0x0008u) && (gpu_arg->flags & 0x600000u)) {
        struct MatrixBlock {
            u8 pad_00[0x30];
            const void* matrix_data;
            u32 matrix_count;
        };
        const u8* desc_base = reinterpret_cast<const u8*>(pass->dword_414);
        if (desc_base != nullptr) {
            const u8* matrix_base = *reinterpret_cast<const u8* const*>(desc_base + 0x10);
            if (pass->byte_424 != 0 && (gpu_arg->flags & 0x400000u)) {
                u32 idx = pass->dword_41c;
                const auto* mb = reinterpret_cast<const MatrixBlock*>(matrix_base + idx * 232u);
                if (mb->matrix_count > 0) {
                    for (u32 i = 0; i < mb->matrix_count; ++i) {
                        call_002aa938(0x290, 4, reinterpret_cast<const u8*>(mb->matrix_data) + i * 16);
                    }
                }
            }
            if (gpu_arg->flags & 0x200000u) {
                u32 idx = pass->dword_418;
                const auto* mb = reinterpret_cast<const MatrixBlock*>(matrix_base + idx * 232u);
                if (mb->matrix_count > 0) {
                    for (u32 i = 0; i < mb->matrix_count; ++i) {
                        call_002aa938(0x2C0, 4, reinterpret_cast<const u8*>(mb->matrix_data) + i * 16);
                    }
                }
            }
        }
    }

    // Stage 6: Fragment Lighting and Materials
    if ((dirty_flags & 0x0200u) && (gpu_arg->flags & 0x00008042u)) {
        GpuPassState** pass_slot = pipeline.active_pass;
        if (pass_slot != nullptr) {
            pass_slot[1] = pass;
        }
        lcd_gpu->byte_81c = 1;
        u32 active_count = 0;
        u32 inactive_count = 0;
        u32 inactive_list[16];

        struct LightNode {
            u32 light_idx;
            LightNode* next;
        };
        LightNode node_storage[16];
        LightNode* head = nullptr;
        u32 max_dist = 0;

        for (s32 i = 15; i >= 0; --i) {
            u32 slot_valid = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x358 + i * 12);
            if (slot_valid != 0xFFFFFFFFu) {
                u8 light_type = *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x46D + i * 24);
                if (light_type == 0) {
                    inactive_list[inactive_count++] = static_cast<u32>(i);
                } else {
                    u32 light_val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x468 + i * 24);
                    if (light_val == 0) {
                        lcd_gpu->byte_81c = 0;
                    } else {
                        u32 d = lcd_gpu->dword_6a4[i];
                        if (d > max_dist) {
                            max_dist = d;
                        }
                    }
                    LightNode* node = &node_storage[active_count++];
                    node->light_idx = static_cast<u32>(i);
                    node->next = nullptr;
                    if (head == nullptr || lcd_gpu->dword_6a4[i] <= lcd_gpu->dword_6a4[head->light_idx]) {
                        node->next = head;
                        head = node;
                    } else {
                        LightNode* curr = head;
                        while (curr->next != nullptr && lcd_gpu->dword_6a4[i] > lcd_gpu->dword_6a4[curr->next->light_idx]) {
                            curr = curr->next;
                        }
                        node->next = curr->next;
                        curr->next = node;
                    }
                }
            }
        }

        if (lcd_gpu->byte_76c != 0 || (active_count + inactive_count > 12)) {
            lcd_gpu->byte_81c = 0;
        }

        if (active_count > 0 && head != nullptr) {
            u32 base_dist = lcd_gpu->dword_6a4[head->light_idx] & ~0x0Fu;
            lcd_gpu->dword_6e4 = base_dist;
            if (lcd_gpu->byte_81c != 0 && lcd_gpu->byte_19 == 0) {
                u32 r1 = base_dist;
                u32 r2 = lcd_gpu->dword_6a0;
                if (r2 < r1) r1 = r2;
                if (r2 > max_dist) max_dist = r2;
                if (max_dist - r1 >= 0x10000000u) {
                    lcd_gpu->byte_81c = 0;
                }
            }
        }

        bool config_changed = (pass->dword_8f4 != active_count ||
                               pass->dword_938 != inactive_count ||
                               (lcd_gpu->flags_04 & 0x200u));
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
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x874 + idx * 4) = lcd_gpu->dword_6a4[lidx];
                *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pass) + 0x8B4 + idx * 4) =
                    *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x464 + lidx * 24);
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

            if (lcd_gpu->dword_5d8 == 0 && lcd_gpu->byte_19 == 0) {
                lcd_gpu->byte_81c = 0;
            }
            if (lcd_gpu->byte_19 == 0) {
                if (lcd_gpu->dword_6a0 < lcd_gpu->dword_6e4) {
                    lcd_gpu->dword_6e4 = lcd_gpu->dword_6a0 & ~0x0Fu;
                    pass->byte_425 = 1;
                } else {
                    pass->byte_425 = 0;
                }
            } else {
                pass->byte_425 = 0;
            }
            pass->lighting_words[0] = static_cast<u32>(static_cast<s32>(lcd_gpu->dword_6e4) >> 3);

            if (lcd_gpu->byte_81c != 0) {
                pass->dword_93c = 0;
                for (u32 k = 1; k < 0x27u; ++k) {
                    pass->lighting_words[k] = 0;
                }
                // Simplified light-binning fallback: if active_count == 0, still sets lighting_words[2]
                if (active_count > 0) {
                    if (inactive_count > 0) {
                        for (u32 k = 0; k < inactive_count; ++k) {
                            pass->lighting_words[2] |= (0x10000u << (k + active_count));
                        }
                    }
                    pass->lighting_words[2] |= (0xF0000000u + ((active_count + inactive_count) << 28));
                }
                if (lcd_gpu->byte_19 == 0 && pass->dword_93c == 12u) {
                    lcd_gpu->byte_81c = 0;
                }
            }

            lcd_gpu->dword_820 = active_count;
            lcd_gpu->dword_824 = active_count + inactive_count;

            pass->dword_9dc = 0;
            pass->dword_9e0 = 0;
            pass->dword_9e4 = 0x76543210u;
            pass->dword_9e8 = 0xFEDCBA98u;

            u32 out_idx = 0;
            curr = head;
            while (curr != nullptr) {
                u32 lidx = curr->light_idx;
                u32 slot_val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x358 + lidx * 12) & 0xFu;
                if (out_idx < 8u) {
                    pass->dword_9dc |= (slot_val << (out_idx * 4u));
                } else {
                    pass->dword_9e0 |= (slot_val << ((out_idx - 8u) * 4u));
                }
                lcd_gpu->dword_828[out_idx++] = lidx;
                curr = curr->next;
            }
            for (u32 idx = 0; idx < inactive_count; ++idx) {
                u32 lidx = inactive_list[idx];
                u32 slot_val = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x358 + lidx * 12) & 0xFu;
                if (out_idx < 8u) {
                    pass->dword_9dc |= (slot_val << (out_idx * 4u));
                } else {
                    pass->dword_9e0 |= (slot_val << ((out_idx - 8u) * 4u));
                }
                lcd_gpu->dword_828[out_idx++] = lidx;
            }

            call_002aa938(0x200, 0x27, pass->lighting_words);
            EmitCmd(pass->dword_9dc, 0x000F02BBu);
            EmitCmd(pass->dword_9e0, 0x000F02BCu);
            if (pass->byte_424 != 0) {
                EmitCmd(pass->dword_9e4, 0x000F028Bu);
                EmitCmd(pass->dword_9e8, 0x000F028Cu);
            }
        }

        if (lcd_gpu->byte_81c != 0 && (gpu_arg->flags & 0x000080C2u)) {
            for (u32 r2 = lcd_gpu->dword_820; r2 < lcd_gpu->dword_824; ++r2) {
                u32 ip = lcd_gpu->dword_828[r2];
                EmitCmd(r2, 0x000F0232u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x398 + ip * 12), 0x000F0233u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x39C + ip * 12), 0x000F0234u);
                EmitCmd(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x3A0 + ip * 12), 0x000F0235u);
            }
        }
    }

    // Stages 7, 8, 9: Uniform bool and register state tables
    if ((dirty_flags & 0x0010u) && (lcd_gpu->flags_04 & 0x0010u)) {
        pass->mask_1b4[0] = 0xFFFFFFFFu;
        pass->mask_1b4[1] = 0xFFFFFFFFu;
        pass->mask_1b4[2] = 0xFFFFFFFFu;
        MarkTableDirty(pass, shadow_base, kGpuStateTable_0046531c);
        if (pass->byte_424 != 0) {
            pass->mask_348[0] = 0xFFFFFFFFu;
            pass->mask_348[1] = 0xFFFFFFFFu;
            pass->mask_348[2] = 0xFFFFFFFFu;
            MarkTableDirty(pass, shadow_base, kGpuStateTable_00465334);
        }
    }

    if ((dirty_flags & 0x0020u) && (lcd_gpu->flags_04 & 0x0020u)) {
        MarkTableDirty(pass, shadow_base, kGpuStateTable_0046534c);
    }

    if ((dirty_flags & 0x0002u) && (lcd_gpu->flags_04 & 0x0002u)) {
        MarkTableDirty(pass, shadow_base, kGpuStateTable_004652bc);
    }

    // Stage 10: Alpha/Stencil/Depth uniforms & Bit span scanner
    if (dirty_flags & 0x0010u) {
        if (pass->dword_1c0 != 0 &&
            (pass->mask_348[0] || pass->mask_348[1] || pass->mask_348[2])) {
            const u8* base_data = reinterpret_cast<const u8*>(pass->dword_1c0);
            u32 span_start = 0;
            u32 span_len = 0;
            const void* span_ptr = nullptr;

            for (u32 bit = 0; bit < pass->count_344; ++bit) {
                if (pass->mask_348[bit >> 5] & (1u << (bit & 0x1Fu))) {
                    u32 reg = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x1C4 + bit * 4);
                    if (span_len > 0 && reg == span_start + span_len) {
                        ++span_len;
                    } else {
                        if (span_len > 0) {
                            EmitCmd(0x80000000u | span_start, 0x000F0290u);
                            call_002aaa1c(0x291, span_len * 4, span_ptr);
                        }
                        span_start = reg;
                        span_len = 1;
                        span_ptr = base_data + bit * 16;
                    }
                }
            }
            if (span_len > 0) {
                EmitCmd(0x80000000u | span_start, 0x000F0290u);
                call_002aaa1c(0x291, span_len * 4, span_ptr);
            }
        }

        if (pass->dword_2c != 0 &&
            (pass->mask_1b4[0] || pass->mask_1b4[1] || pass->mask_1b4[2])) {
            const u8* base_data = reinterpret_cast<const u8*>(pass->dword_2c);
            u32 span_start = 0;
            u32 span_len = 0;
            const void* span_ptr = nullptr;

            for (u32 bit = 0; bit < pass->count_1b0; ++bit) {
                if (pass->mask_1b4[bit >> 5] & (1u << (bit & 0x1Fu))) {
                    u32 reg = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x030 + bit * 4);
                    if (span_len > 0 && reg == span_start + span_len) {
                        ++span_len;
                    } else {
                        if (span_len > 0) {
                            EmitCmd(0x80000000u | span_start, 0x000F02C0u);
                            call_002aaa1c(0x2C1, span_len * 4, span_ptr);
                        }
                        span_start = reg;
                        span_len = 1;
                        span_ptr = base_data + bit * 16;
                    }
                }
            }
            if (span_len > 0) {
                EmitCmd(0x80000000u | span_start, 0x000F02C0u);
                call_002aaa1c(0x2C1, span_len * 4, span_ptr);
            }
        }

        pass->mask_1b4[0] = 0;
        pass->mask_1b4[1] = 0;
        pass->mask_1b4[2] = 0;
        pass->mask_348[0] = 0;
        pass->mask_348[1] = 0;
        pass->mask_348[2] = 0;
    }

    // Stage 11: Fog, Gas and Depth scale
    if ((dirty_flags & 0x0400u) && (gpu_arg->flags & 4u)) {
        f32 near_f = pass->float_e4c;
        f32 far_f = 0.0f;
        if (near_f == 0.0f) {
            far_f = lcd_gpu->float_4c[0];
            near_f = lcd_gpu->float_4c[0] - lcd_gpu->float_4c[1];
        } else {
            near_f = -near_f;
        }

        if (lcd_gpu->byte_54 != 0 && lcd_gpu->float_44 != 0.0f) {
            union {
                u32 u;
                f32 f;
            } scale_bits = {(lcd_gpu->dword_68c != 0) ? 0x33800001u : 0x37800080u};
            far_f += lcd_gpu->float_44 * scale_bits.f;
        }

        u32 enc_near = EncodeDepthFloat(near_f);
        u32 enc_far = (far_f == 0.0f) ? 0u : EncodeDepthFloat(far_f);

        pass->byte_43d |= 0x0Fu;
        pass->byte_43e |= 0x0Fu;

        if (lcd_gpu->byte_0c != 0) {
            pass->dword_540 = enc_near;
            pass->dirty_masks[0] |= 0x00800000u;
            lcd_gpu->flags |= 0x00080000u;
            *reinterpret_cast<u32*>(shadow_base + 0x1068) = ~enc_near;
        } else if (pass->dword_540 != enc_near) {
            pass->dword_540 = enc_near;
            pass->dirty_masks[0] |= 0x00800000u;
            lcd_gpu->flags |= 0x00080000u;
        }

        if (lcd_gpu->byte_0c != 0) {
            pass->dword_544 = enc_far;
            pass->dirty_masks[0] |= 0x01000000u;
            lcd_gpu->flags |= 0x00080000u;
            *reinterpret_cast<u32*>(shadow_base + 0x106C) = ~enc_far;
        } else if (pass->dword_544 != enc_far) {
            pass->dword_544 = enc_far;
            pass->dirty_masks[0] |= 0x01000000u;
            lcd_gpu->flags |= 0x00080000u;
        }
    }

    // Stage 12: Cull mode / Primitive restart
    if (dirty_flags & 0x0020u) {
        if ((pass->dword_624 & 7u) == 7u) {
            if (pass->byte_e74 != 0) {
                *reinterpret_cast<u32*>(shadow_base + 0x1158) = pass->dword_630;
                pass->dirty_masks[2] &= ~0x00080000u;
            } else {
                *reinterpret_cast<u32*>(shadow_base + 0x1158) = ~pass->dword_630;
                pass->dirty_masks[2] |= 0x00080000u;
            }
        }
    }

    const u32* reg_map = reinterpret_cast<const u32*>(ADDR_PICA_REG_MAP);

    // Stage 13: Uniform sync loops for tables 0x00465334 and 0x0046531c
    if (dirty_flags & 0x0010u) {
        SyncTableRegs(pass, shadow_base, kGpuStateTable_00465334, reg_map);
        SyncTableRegs(pass, shadow_base, kGpuStateTable_0046531c, reg_map);
    }

    // Stage 14: Uniform sync loop for table 0x004652bc
    if (dirty_flags & 0x0002u) {
        SyncTableRegs(pass, shadow_base, kGpuStateTable_004652bc, reg_map);
    }

    // Stage 15: Uniform sync loop for table 0x0046534c
    if (dirty_flags & 0x0020u) {
        SyncTableRegs(pass, shadow_base, kGpuStateTable_0046534c, reg_map);
    }

    // Stage 16: Texture Units 0..3 & Samplers
    if (dirty_flags & 0x0040u) {
        TextureAllocFn alloc_cb = *reinterpret_cast<TextureAllocFn const*>(ADDR_TEX_ALLOC_CB);
        bool lut_updated = false;
        if ((pass->dword_590 & 1u) && (gpu_arg->flags & 0x00004008u)) {
            for (u32 unit = 0; unit < 6; ++unit) {
                if ((pass->dword_a0c >> unit) & 1u) {
                    u32 bit_idx = kGpuConst_0040b4e0[unit];
                    if (!((pass->dword_7c0 >> bit_idx) & 1u)) {
                        u32 tex_idx = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pass) + 0x9F4 + unit * 4);
                        if (tex_idx == 0xFFFFFFFFu) {
                            break;
                        }
                        u32 handle = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x74 + tex_idx * 4);
                        if (handle == 0) {
                            break;
                        }
                        u8* tex_obj = reinterpret_cast<u8*>(call_002aa908(tex_idx));
                        if (tex_obj == nullptr) {
                            break;
                        }
                        u32* cached_handle = reinterpret_cast<u32*>(reinterpret_cast<u8*>(lcd_gpu) + 0x10C + unit * 4);
                        u32* cached_count = reinterpret_cast<u32*>(reinterpret_cast<u8*>(lcd_gpu) + 0x190 + unit * 4);
                        u32 chan = kGpuConst_0040b4f8[unit];
                        if (*cached_handle == handle) {
                            if (*cached_count != 0) {
                                u32 off_214 = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x214 + unit * 4);
                                EmitCmd(off_214 | (chan << 8), 0x000F01C5u);
                                u8* lut_buf = *reinterpret_cast<u8* const*>(tex_obj + 0x804);
                                call_002aaa1c(0x1C8, *cached_count, lut_buf + off_214 * 4);
                                *cached_count = 0;
                            }
                        } else {
                            if (*cached_count != 0) {
                                *cached_count = 0;
                            }
                            *cached_handle = handle;
                            u32& obj_flags = *reinterpret_cast<u32*>(tex_obj + 0x81C);
                            if (obj_flags & 1u) {
                                void*& lut_buf = *reinterpret_cast<void**>(tex_obj + 0x804);
                                if (lut_buf == nullptr && alloc_cb != nullptr) {
                                    lut_buf = alloc_cb(0x10000u, 0x100u, 0u, 0x400u);
                                }
                                obj_flags &= ~1u;
                            }
                            EmitCmd(chan << 8, 0x000F01C5u);
                            call_002aaa1c(0x1C8, 0x100, *reinterpret_cast<const void* const*>(tex_obj + 0x804));
                            lut_updated = true;
                        }
                    }
                }
            }
        }

        if ((pass->dword_624 & 7u) != 0 && (gpu_arg->flags & 0x00004010u)) {
            u32 tex_idx = pass->dword_e64;
            u32 handle = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x74 + tex_idx * 4);
            u8* tex_obj = reinterpret_cast<u8*>(call_002aa908(tex_idx));
            u32& cached_handle = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(lcd_gpu) + 0x180);
            u32& cached_count = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(lcd_gpu) + 0x204);
            if (cached_handle == handle) {
                if (cached_count != 0) {
                    u32 off_288 = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x288);
                    EmitCmd(off_288, 0x000F00E6u);
                    u8* lut_buf = *reinterpret_cast<u8* const*>(tex_obj + 0x808);
                    call_002aaa1c(0x0E8, cached_count, lut_buf + off_288 * 4);
                    cached_count = 0;
                    lut_updated = true;
                }
            } else {
                if (cached_count != 0) {
                    cached_count = 0;
                }
                cached_handle = handle;
                u32& obj_flags = *reinterpret_cast<u32*>(tex_obj + 0x81C);
                if (obj_flags & 2u) {
                    void*& lut_buf = *reinterpret_cast<void**>(tex_obj + 0x808);
                    if (lut_buf == nullptr && alloc_cb != nullptr) {
                        lut_buf = alloc_cb(0x10000u, 0x100u, 0u, 0x200u);
                    }
                    obj_flags &= ~2u;
                }
                EmitCmd(0u, 0x000F00E6u);
                call_002aaa1c(0x0E8, 0x80, *reinterpret_cast<const void* const*>(tex_obj + 0x808));
                lut_updated = true;
            }
        }

        if (((pass->dword_624 & 7u) == 7u) && (gpu_arg->flags & 0x02004000u)) {
            bool any_changed = false;
            for (u32 r0 = 0; r0 < 3; ++r0) {
                u32 tex_idx = pass->tex_cube_slots[r0];
                u32 handle = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x74 + tex_idx * 4);
                u32 cached = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x184 + r0 * 4);
                if (handle != cached) {
                    any_changed = true;
                    break;
                }
            }
            if (any_changed) {
                u32 packed_luts[16];
                for (u32 k = 0; k < 16; ++k) {
                    packed_luts[k] = 0;
                }
                for (u32 r8 = 0; r8 < 3; ++r8) {
                    u32 tex_idx = pass->tex_cube_slots[r8];
                    u8* tex_obj = reinterpret_cast<u8*>(call_002aa908(tex_idx));
                    if (tex_obj != nullptr) {
                        u32& obj_flags = *reinterpret_cast<u32*>(tex_obj + 0x81C);
                        if (obj_flags & 4u) {
                            void*& lut_buf = *reinterpret_cast<void**>(tex_obj + 0x80C);
                            if (lut_buf == nullptr && alloc_cb != nullptr) {
                                lut_buf = alloc_cb(0x10000u, 0x100u, 0u, 0x40u);
                            }
                            obj_flags &= ~4u;
                        }
                        const u32* lut_words = *reinterpret_cast<const u32* const*>(tex_obj + 0x80C);
                        if (lut_words != nullptr) {
                            for (u32 r0 = 0; r0 < 8; ++r0) {
                                packed_luts[r0] |= ((lut_words[8 + r0] & 0xFFu) << (r8 * 8u));
                                packed_luts[8 + r0] |= ((lut_words[r0] & 0xFFu) << (r8 * 8u));
                            }
                        }
                    }
                }
                if (!lut_updated) {
                    call_002aabb0(0x0C0, 0x2D);
                }
                EmitCmd(0u, 0x000F0123u);
                call_002aaa1c(0x124, 0x10, packed_luts);
                EmitCmd(0u, 0x100u);
                for (u32 r0 = 0; r0 < 3; ++r0) {
                    u32 tex_idx = pass->tex_cube_slots[r0];
                    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(lcd_gpu) + 0x184 + r0 * 4) =
                        *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lcd_gpu) + 0x74 + tex_idx * 4);
                }
            }
        }
    }

    // Stage 17: Primitive Geometry and Draw packet generation
    if (dirty_flags & 0x0800u) {
        if ((gpu_arg->flags & 0x100u) || (pass->draw_mode_e38 != lcd_gpu->dword_644)) {
            u32 packed_r0 = static_cast<u32>(lcd_gpu->byte_654) |
                            (static_cast<u32>(lcd_gpu->byte_655) << 1) |
                            (static_cast<u32>(lcd_gpu->byte_656) << 2) |
                            (static_cast<u32>(lcd_gpu->byte_657) << 3);

            lcd_gpu->dword_644 = pass->draw_mode_e38;

            EmitCmd(1u, 0x000F0111u);
            EmitCmd(1u, 0x000F0110u);

            u32 mode_delta = pass->draw_mode_e38 - 0x6000u - 0x30u;
            if (mode_delta == 0) {
                u32 flags = 0;
                if (packed_r0 != 0) {
                    if (lcd_gpu->dword_688 == 1 || lcd_gpu->byte_64c != 0 ||
                        packed_r0 != 0x0Fu || lcd_gpu->byte_64d != 0) {
                        flags = 1;
                    }
                    flags |= 2;
                    if (lcd_gpu->byte_64b != 0) {
                        flags |= 4;
                        if (lcd_gpu->byte_658 != 0) {
                            flags |= 8;
                        }
                    }
                    if (lcd_gpu->byte_64a != 0) {
                        flags |= 0x10;
                        if (lcd_gpu->byte_65c != 0) {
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
                EmitCmd(0xFu, 0x000F0113u);
                EmitCmd(0xFu, 0x000F0112u);
                EmitCmd(0u, 0x000F0114u);
                EmitCmd(0u, 0x000F0115u);
            } else if (mode_delta == 0x21u) {
                EmitCmd(0xFu, 0x000F0113u);
                EmitCmd(0xFu, 0x000F0112u);
                EmitCmd(3u, 0x000F0114u);
                EmitCmd(0u, 0x000F0115u);
            }
        }
    }
}
