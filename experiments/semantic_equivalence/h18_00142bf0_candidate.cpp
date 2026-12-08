#include "engine/runtime_blocks.h"

#include <cstdint>

extern "C" {
u32 func_00147994(u32 address);
void func_002aa938(u32 reg, u32 count, const void* data);
}

namespace {

using smt4::engine::LcdRegisterBlock;
using smt4::engine::LcdRenderConfig;

constexpr std::uintptr_t kLcdGpuStateAddr = 0x004655C0u;
constexpr std::uintptr_t kGpuCommandCursorAddr = 0x004652A0u;
constexpr std::uintptr_t kGpuCommandEndAddr = 0x004652A4u;

constexpr u32 kLcdCommandData = 0x000F008Eu;
constexpr u32 kLcdChannel0Reg = 0x81u;
constexpr u32 kLcdChannel0Count = 0x0Au;
constexpr u32 kLcdChannel1Reg = 0x91u;
constexpr u32 kLcdChannel1Count = 0x06u;
constexpr u32 kLcdChannel2Reg = 0x99u;
constexpr u32 kLcdChannel2Count = 0x06u;

constexpr f32 kLcdColorScale = 255.0f;
constexpr f32 kLcdAlphaBias = 16.0f;
constexpr f32 kLcdAlphaScale = 256.0f;
constexpr f32 kLcdAlphaMax = 8191.0f;
constexpr f32 kLcdAlphaWrap = 4096.0f;

__attribute__((always_inline)) inline void ApplyFormatSelector(u32 selector, u32& field, u32 shift) {
    if (selector == 0x2901u) {
        field = (field & ~(7u << shift)) | (2u << shift);
    } else if (selector == 0x812Du) {
        field = (field & ~(7u << shift)) | (1u << shift);
    } else if (selector == 0x812Fu) {
        field &= ~(7u << shift);
    } else if (selector == 0x8370u) {
        field = (field & ~(7u << shift)) | (3u << shift);
    }
}

__attribute__((always_inline)) inline u32 FloatToBits(f32 value) {
    union {
        f32 f;
        u32 u;
    } bits{value};
    return bits.u;
}

__attribute__((always_inline)) inline u32 PackAlphaSize(f32 alpha, u32 size) {
    if (alpha == 0.0f) {
        return size & ~0x1FFFu;
    }
    const u32 raw = FloatToBits(alpha);
    if (((raw << 1) >> 24) == 0xFFu) {
        return size & ~0x1FFFu;
    }

    f32 scaled = (alpha + kLcdAlphaBias) * kLcdAlphaScale;
    if (0.0f > scaled) {
        scaled = 0.0f;
    }
    const u32 scaled_raw = FloatToBits(scaled);
    if (scaled_raw >= 0x46000000u) {
        scaled = kLcdAlphaMax;
        scaled -= kLcdAlphaWrap;
    } else if (scaled_raw < 0x45800000u) {
        scaled += kLcdAlphaWrap;
    } else {
        scaled -= kLcdAlphaWrap;
    }
    return (size & ~0x1FFFu) | (static_cast<u32>(scaled) & 0x1FFFu);
}

__attribute__((always_inline)) inline u32 PackColor(const LcdRenderConfig* config) {
    const u32 r = static_cast<u32>(config->color_18 * kLcdColorScale);
    const u32 g = static_cast<u32>(config->color_1c * kLcdColorScale);
    const u32 b = static_cast<u32>(config->color_20 * kLcdColorScale);
    const u32 a = static_cast<u32>(config->color_24 * kLcdColorScale);
    return (r & 0xFFu) | ((g & 0xFFu) << 8) | ((b & 0xFFu) << 16) |
           ((a & 0xFFu) << 24);
}

__attribute__((always_inline)) inline void SubmitChannel(u32 screen, LcdRegisterBlock* regs, const LcdRenderConfig* config) {
    const u32 physical = func_00147994(config->address_34);

    u32* address_slot = nullptr;
    const void* packet_data = nullptr;
    u32 reg = 0;
    u32 count = 0;
    u32 flag_bit = 0;
    if (screen == 0u) {
        address_slot = &regs->address0_14;
        packet_data = &regs->color0_04;
        reg = kLcdChannel0Reg;
        count = kLcdChannel0Count;
        flag_bit = 1u;
    } else if (screen == 1u) {
        address_slot = &regs->address1_54;
        packet_data = &regs->color1_44;
        reg = kLcdChannel1Reg;
        count = kLcdChannel1Count;
        flag_bit = 2u;
    } else {
        address_slot = &regs->address2_74;
        packet_data = &regs->color2_64;
        reg = kLcdChannel2Reg;
        count = kLcdChannel2Count;
        flag_bit = 4u;
    }

    *address_slot = (*address_slot & 0xC0000000u) | (physical >> 3);
    regs->flags_00 |= flag_bit;

#ifndef H18_MUTANT_EXTRA_BEFORE_MODE
    if (screen != 0u) {
        u32* extra = (screen == 1u) ? &regs->extra1_58 : &regs->extra2_78;
        *extra = (*extra & ~0xFu) | (config->field_50 & 0xFu);
    }
#endif

#ifdef H18_MUTANT_NULL_SUBMIT_DATA
    packet_data = nullptr;
#endif
    func_002aa938(reg, count, packet_data);

    if (screen == 0u) {
        u32*& cursor = *reinterpret_cast<u32**>(kGpuCommandCursorAddr);
        u32* end = *reinterpret_cast<u32* const*>(kGpuCommandEndAddr);
        if (cursor < end) {
            cursor[0] = regs->extra0_38;
            cursor[1] = kLcdCommandData;
            cursor += 2;
        }
    }
}

}  // namespace

extern "C" u32 h18_00142bf0_candidate(void* cfg, u32 screen) {
    const LcdRenderConfig* config = static_cast<const LcdRenderConfig*>(cfg);
    if (config == nullptr) {
        return 0x502u;
    }

    u8* gpu = *reinterpret_cast<u8* const*>(kLcdGpuStateAddr);
    const u8 present = gpu[0x104u + screen];
    const u32 invalid = config->address_34 == 0u ? 0x502u : 0u;
    LcdRegisterBlock* regs = reinterpret_cast<LcdRegisterBlock*>(gpu + 0x770u);

    if (present == 0u || config->address_34 == 0u) {
        if (screen == 0u) {
            regs->flags_00 &= ~1u;
        } else if (screen == 1u) {
            regs->flags_00 &= ~2u;
        } else if (screen == 2u) {
            regs->flags_00 &= ~4u;
        } else {
#ifdef H18_MUTANT_WRONG_SCREEN_RETURN
            return 0u;
#else
            return 0x501u;
#endif
        }
        return present != 0u ? invalid : 0u;
    }

    const u32 packed = PackColor(config);
    if (screen > 2u) {
        return 0u;
    }

    u32* color = nullptr;
    u32* format = nullptr;
    u32* control = nullptr;
    u32* size = nullptr;
    u32* extra = nullptr;
    if (screen == 0u) {
        color = &regs->color0_04;
        format = &regs->format0_08;
        control = &regs->control0_0c;
        size = &regs->size0_10;
        extra = &regs->extra0_38;
    } else if (screen == 1u) {
        color = &regs->color1_44;
        format = &regs->format1_48;
        control = &regs->control1_4c;
        size = &regs->size1_50;
        extra = &regs->extra1_58;
    } else {
        color = &regs->color2_64;
        format = &regs->format2_68;
        control = &regs->control2_6c;
        size = &regs->size2_70;
        extra = &regs->extra2_78;
    }

    if (screen == 0u) {
        *color = packed;
        *format = (*format & ~0x7FF07FFu) |
                  ((config->field_40 << 16) & 0x07FF0000u) |
                  (config->field_44 & 0x7FFu);
    }
    *size = PackAlphaSize(config->alpha_28, *size);

    if (screen != 0u) {
        *control &= ~0xC0u;
    }

#ifdef H18_MUTANT_EXTRA_BEFORE_MODE
    *extra = (*extra & ~0xFu) | (config->field_50 & 0xFu);
#else
    if (screen == 0u) {
        *extra = (*extra & ~0xFu) | (config->field_50 & 0xFu);
    }
#endif

    const u32 mode = config->mode_48;
    bool mode_ok = false;
    if (screen == 0u) {
        mode_ok = (mode >= 0x1906u && mode <= 0x190Au) ||
                  mode == 0x6040u || mode == 0x6050u ||
                  mode == 0x6700u || mode == 0x675Au || mode == 0x675Bu;
    } else {
        mode_ok = (mode >= 0x1906u && mode <= 0x190Au) ||
                  mode == 0x6050u || mode == 0x6700u ||
                  mode == 0x675Au || mode == 0x675Bu;
    }
    if (!mode_ok) {
        return 0x502u;
    }

    if (screen == 0u && mode == 0x6040u) {
        *control &= ~0x71000000u;
        *size &= ~0xF000000u;
        *size &= ~0xF0000u;
        *size &= ~0x1FFFu;
        *control |= 0x20000006u;
        *control |= 0x100000u;
        *control = (*control & ~0x7000u & ~0x730u) | 0x1100u;
        SubmitChannel(screen, regs, config);
        return 0u;
    }
    if (screen == 0u && mode == 0x6050u) {
        *control &= ~0x30u;
        *size &= ~0xF000000u;
        *size &= ~0xF0000u;
        *size &= ~0x1FFFu;
        *control &= ~0x70000000u;
        *control &= ~6u;
        *control &= ~0x7700u;
        *color = 0u;
        SubmitChannel(screen, regs, config);
        return 0u;
    }
    if (screen != 0u && mode == 0x6050u) {
        *control = (*control & ~2u & ~4u & ~0x7700u);
        *size &= ~0xF000000u;
        *size &= ~0xF0000u;
        *size &= ~0x1FFFu;
        *color = 0u;
    } else {
        if (screen == 0u) {
            const u32 mode_flag = *reinterpret_cast<const u32*>(gpu + 0xF8u);
            if (mode_flag == 0x6E00u) {
                *control = (*control & ~0x70000000u) | 0x30000000u;
            } else {
                *control &= ~0x70000000u;
            }
        } else {
            *color = packed;
        }

        ApplyFormatSelector(config->format_08, *control, 12u);
        ApplyFormatSelector(config->format_0c, *control, 8u);

        if (config->mode_00 == 0x2600u) {
            *control &= ~2u;
        } else if (config->mode_00 == 0x2601u) {
            *control |= 2u;
        }

        const u32 count_mask = ((config->count_68 - 1u) & 0xFu) << 16;
        const s32 nibble_source = config->field_14;
        const u32 nibble =
            nibble_source < 0 ? 0u : (static_cast<u32>(nibble_source) & 0xFu);

        switch (config->mode_04) {
        case 0x2600u:
            *size &= ~0xF000000u;
            *control &= ~4u;
            *size &= ~0xF0000u;
            *control &= ~0x1000000u;
            break;
        case 0x2601u:
            *size &= ~0xF000000u;
            *control |= 4u;
            *size &= ~0xF0000u;
            *control &= ~0x1000000u;
            break;
        case 0x2700u:
            *control &= ~4u;
            *size = (*size & ~0xF0000u) | count_mask;
            *size = (*size & ~0xF000000u) | (nibble << 24);
            *control &= ~0x1000000u;
            break;
        case 0x2701u:
            *control |= 4u;
            *size = (*size & ~0xF0000u) | count_mask;
            *size = (*size & ~0xF000000u) | (nibble << 24);
            *control &= ~0x1000000u;
            break;
        case 0x2702u:
            *control &= ~4u;
            *size = (*size & ~0xF0000u) | count_mask;
            *size = (*size & ~0xF000000u) | (nibble << 24);
            *control |= 0x1000000u;
            break;
        case 0x2703u:
            *control |= 4u;
            *size = (*size & ~0xF0000u) | count_mask;
            *size = (*size & ~0xF000000u) | (nibble << 24);
            *control |= 0x1000000u;
            break;
        default:
            break;
        }
    }

    *control &= ~0x30u;
    if (mode == 0x675Au) {
        *control |= 0x20u;
    }

    if (screen != 0u) {
        *format = (*format & ~0x7FF07FFu) |
                  ((config->field_40 << 16) & 0x07FF0000u) |
                  (config->field_44 & 0x7FFu);
    }

    SubmitChannel(screen, regs, config);
    return 0u;
}
