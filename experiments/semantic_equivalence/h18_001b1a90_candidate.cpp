#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kDebugTextStateAddr = 0x004724C8u;
constexpr u32 kDebugTextXAddr = kDebugTextStateAddr + 0x0Cu;      // 0x004724D4
constexpr u32 kDebugTextYAddr = kDebugTextStateAddr + 0x10u;      // 0x004724D8
constexpr u32 kDebugTextColorAddr = kDebugTextStateAddr + 0x14u;  // 0x004724DC

constexpr u32 kEffListHeadAddr = 0x004EA7D4u;
constexpr u32 kEffListTailAddr = 0x004EA7E8u;

template <typename T>
inline T read_at(const void* base, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

template <typename T>
inline void write_at(void* base, std::size_t offset, T value) {
    *reinterpret_cast<T*>(static_cast<u8*>(base) + offset) = value;
}

inline s32 read_global_s32(u32 addr) {
    return *reinterpret_cast<const s32*>(static_cast<std::uintptr_t>(addr));
}

inline void write_global_s32(u32 addr, s32 value) {
    *reinterpret_cast<s32*>(static_cast<std::uintptr_t>(addr)) = value;
}

inline void ui_func_002829f0(s32 x, s32 y, s32 w, s32 h) {
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(0x002829F0u)(x, y, w, h);
}

inline void ui_func_00282944(s32 x, s32 y, s32 w, s32 h, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, u32, u32)>(0x00282944u)(
        x, y, w, h, a4, a5);
}

// 0x002BE7FC is Thumb code in code.bin; bit 0 must be set for interworking blx.
template <typename... Args>
inline void ui_func_002be7fc(char* dst, const char* fmt, Args... args) {
    reinterpret_cast<void (*)(char*, const char*, ...)>(0x002BE7FCu | 1u)(
        dst, fmt, args...);
}

inline u8* engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<u8* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline s32 ui_func_002c615c(s32 num, s32 den) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x002C615Cu)(num, den);
}

inline u32 ui_func_002c6c10(u32 num, u32 den) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002C6C10u)(num, den);
}

inline void advance_y(s32 delta) {
    write_global_s32(kDebugTextYAddr, read_global_s32(kDebugTextYAddr) + delta);
}

inline void format_from_table(
    char* buf,
    const char* label,
    u32 idx,
    const char* const* table,
    std::size_t count,
    const char* fallback) {
    const char* fmt = (idx < count) ? table[idx] : fallback;
    if (fmt != nullptr) {
        ui_func_002be7fc(buf, fmt, label);
    }
}

}  // namespace

extern "C" void h18_001b1a90_candidate(u8* work, void* display_ctx) {
    if ((read_at<u32>(work, 0x10) & 1u) != 0u) {
        return;
    }
    if (read_at<s32>(work, 0x18) == 0) {
        return;
    }

    const u32 cb_addr = read_at<u32>(work, 0x24);
    if (cb_addr != 0u && display_ctx != nullptr) {
        const u32 arg_ptr = read_at<u32>(work, 0x2C);
        const u32 arg = (arg_ptr != 0u)
                            ? read_at<u32>(
                                  reinterpret_cast<const u8*>(
                                      static_cast<std::uintptr_t>(arg_ptr)),
                                  0)
                            : 0u;
        reinterpret_cast<void (*)(u32)>(static_cast<std::uintptr_t>(cb_addr))(arg);
    }

    if ((read_at<u32>(work, 0x10) & 0x80u) != 0u) {
        return;
    }

    const char* title = read_at<const char*>(work, 0x00);
    const s32 x = read_at<s32>(work, 0x04);
    s32 y = read_at<s32>(work, 0x08);
    char buf[0x60];

    if (title != nullptr) {
        ui_func_002be7fc(buf, "%s", title);
        ui_func_002829f0(x, y, 0x96, 0x0E);
        write_global_s32(kDebugTextXAddr, x + 2);
        write_global_s32(kDebugTextYAddr, y + 2);
        write_global_s32(kDebugTextColorAddr, 5);
        advance_y(0x0A);
        y += 0x12;
    }

    const s32 count_for_box = read_at<s32>(work, 0x18);
    if ((read_at<u32>(work, 0x10) & 4u) == 0u) {
        ui_func_002829f0(x, y, 0x96, 4 + count_for_box * 10);
    }
    write_global_s32(kDebugTextXAddr, x + 2);
    write_global_s32(kDebugTextYAddr, y + 2);

    const u32 flags = read_at<u32>(work, 0x10);
    const u8* items = read_at<const u8*>(work, 0x14);
    const s32 sel_idx = ((flags & 0x10u) != 0u) ? (read_at<s32>(work, 0x18) + 1)
                                                : read_at<s32>(work, 0x0C);
    const s32 count = read_at<s32>(work, 0x18);
    if (count <= 0) {
        return;
    }

    static constexpr const char* const kCase17Fmts[] = {
        "%-7s:OPQ",
        "%-7s:SEMI",
        "%-7s:ADD",
        "%-7s:SUB_1",
        "%-7s:SUB_2",
        "%-7s:NEG_1",
        "%-7s:NEG_2",
    };
    static constexpr const char* const kCase20Fmts[] = {
        "%-7s:FIX",
        "%-7s:RANDOM",
        "%-7s:ALIGN",
    };
    static constexpr const char* const kCase25_26Fmts[] = {
        "%-7s:MODEL",
        "%-7s:INVOKE",
        "%-7s:TARGET",
        "%-7s:IPARTY",
        "%-7s:TPARTY",
        "%-7s:ALL",
        "%-7s:LKG_A",
        "%-7s:LKG_B",
        "%-7s:IGNORE",
    };
    static constexpr const char* const kCase27Fmts[] = {
        "%-7s:IGNORE",
        "%-7s:MODEL",
        "%-7s:INVOKE",
        "%-7s:TARGET",
        "%-7s:IPARTY",
        "%-7s:TPARTY",
        "%-7s:WORLD",
    };
    static constexpr const char* const kCase28Fmts[] = {
        "%-7s:BOTTOM",
        "%-7s:MIDDLE",
        "%-7s:PEAK",
        "%-7s:TOP",
        "%-7s:GROUND",
    };
    static constexpr const char* const kCase29Fmts[] = {
        "%-7s:FRONT",
        "%-7s:R45",
        "%-7s:R90",
        "%-7s:R135",
        "%-7s:BACK",
        "%-7s:L135",
        "%-7s:L90",
        "%-7s:L45",
        "%-7s:CENTER",
        "%-7s:CAMERA",
        "%-7s:CAMERA_Y",
    };
    static constexpr const char* const kCase2AFmts[] = {
        "%-7s:OFF",
        "%-7s:INVOKE",
        "%-7s:TARGET",
        "%-7s:IPARTY",
        "%-7s:TPARTY",
        "%-7s:WORLD",
        "%-7s:LKG_A",
        "%-7s:LKG_B",
        "%-7s:IGNORE",
    };
    static constexpr const char* const kCase2DFmts[] = {
        "%-7s:NORMAL",
        "%-7s:WARP",
    };
    static constexpr const char* const kCase2EFmts[] = {
        "%-7s:NON",
        "%-7s:PLAYER",
        "%-7s:ENEMY",
    };
    static constexpr const char* const kCase2FFmts[] = {
        "%-7s:NON",
        "%-7s:KIZETU",
        "%-7s:NUSATU",
        "%-7s:DOUYOU",
        "%-7s:PANIC",
        "%-7s:KYOUHU",
        "%-7s:YKKUSO",
        "%-7s:HYKETU",
        "%-7s:SHOCK",
        "%-7s:POISON",
        "%-7s:O_LIMT",
        "%-7s:O_HEAT",
        "%-7s:BOMB",
        "%-7s:DEAD",
    };
    static constexpr const char* const kCase30Fmts[] = {
        "%-7s:WAIT   %X",
        "%-7s:MOVE   %X",
        "%-7s:DAMAGE %X",
        "%-7s:BADST  %X",
        "%-7s:ATTACK %X",
        "%-7s:ATKCB2 %X",
        "%-7s:ATKCB3 %X",
        "%-7s:MAGIC  %X",
        "%-7s:DOWN   %X",
        "%-7s:DWNWIT %X",
        "%-7s:DWNRET %X",
        "%-7s:SLIP   %X",
        "%-7s:PCREDY %X",
        "%-7s:PCWAIT %X",
        "%-7s:PCACT  %X",
        "%-7s:PEWAIT %X",
        "%-7s:PRSNAL %X",
        "%-7s:DYING  %X",
        "%-7s:DEAD   %X",
        "%-7s:REVIVL %X",
        "%-7s:WIN    %X",
        "%-7s:ITEM   %X",
        "%-7s:AVOID  %X",
        "%-7s:MIX S  %X",
        "%-7s:MIX A %X",
        "%-7s:MIX R  %X",
        "%-7s:DEF  %X",
        "%-7s:CPROT %X",
    };
    static constexpr const char* const kCase33Fmts[] = {
        "%-7s:WAIT",
        "%-7s:LOOP",
        "%-7s:STOP",
    };
    static constexpr const char* const kCase36Fmts[] = {
        "%-7s:BACK",
        "%-7s:FRONT",
    };
    static constexpr const char* const kCase37Fmts[] = {
        "%-7s:3D",
        "%-7s:2D",
    };
    static constexpr const char* const kCase38Fmts[] = {
        "%-7s:OFF",
        "%-7s:ON",
        "%-7s:PARTY",
    };
    static constexpr const char* const kCase3AFmts[] = {
        "%-7s:ALL",
        "%-7s:EPARTY",
        "%-7s:TARGET",
        "%-7s:ROUNDP",
    };
    static constexpr const char* const kCase3BFmts[] = {
        "%-7s:NORMAL",
        "%-7s:EFFECT",
        "%-7s:SOUND",
    };
    static constexpr const char* const kCase3CFmts[] = {
        "%-7s:BSE",
        "%-7s:COMSE",
        "%-7s:MOTSE",
    };
    static constexpr const char* const kCase3DFmts[] = {
        "%-7s:CHANGE",
        "%-7s:ADD",
    };
    static constexpr const char* const kCase3EFmts[] = {
        "%-7s:AMBIENT",
        "%-7s:FRAGMENT",
        "%-7s:VERTEX",
        "%-7s:HEMISPHERE",
    };

    for (s32 i = 0; i < count; ++i) {
        const u8* item = items + static_cast<std::size_t>(i) * 0x18u;
        const s32 item_val = read_at<s32>(item, 0x10);
        s32 color = (i == sel_idx) ? 4 : 0;
        if (item_val == -1) {
            color += 8;
        } else if (item_val == -2) {
            color = 2;
        }
        write_global_s32(kDebugTextColorAddr, color);

        f32 scale = read_at<f32>(item, 0x14);
        s32 scale_int = static_cast<s32>(scale);
        if (scale_int == 0) {
            scale_int = 1;
        }
        if (scale == 0.0f) {
            scale = 1.0f;
        }

        const u8 type = read_at<u8>(item, 0x04);
        const char* label = read_at<const char*>(item, 0x00);
        const u8* data_ptr = read_at<const u8*>(item, 0x08);
        const u32 param = read_at<u32>(item, 0x0C);

        switch (type) {
        case 0x00:
            advance_y(0x0A);
            break;
        case 0x01:
            ui_func_002be7fc(buf, "%-7s:%-d", label, ui_func_002c615c(read_at<s8>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x02:
            ui_func_002be7fc(buf, "%-7s:%-d", label, ui_func_002c615c(read_at<u8>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x03:
            ui_func_002be7fc(buf, "%-7s:%-d", label, ui_func_002c615c(read_at<s16>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x04:
            ui_func_002be7fc(buf, "%-7s:%-d", label, ui_func_002c615c(read_at<u16>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x05:
            ui_func_002be7fc(buf, "%-7s:%-d", label, ui_func_002c615c(read_at<s32>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x06:
            ui_func_002be7fc(
                buf,
                "%-7s:%-d",
                label,
                ui_func_002c6c10(read_at<u32>(data_ptr, 0), static_cast<u32>(scale_int)));
            advance_y(0x0A);
            break;
        case 0x07:
            ui_func_002be7fc(
                buf,
                "%-7s:%-X",
                label,
                ui_func_002c6c10(read_at<u32>(data_ptr, 0), static_cast<u32>(scale_int)));
            advance_y(0x0A);
            break;
        case 0x08:
            ui_func_002be7fc(
                buf,
                "%-7s:%-4.1f",
                label,
                static_cast<double>(read_at<f32>(data_ptr, 0) / scale));
            advance_y(0x0A);
            break;
        case 0x09: {
            const s32 word_idx = static_cast<s32>(param) >> 28;
            const u32 word = read_at<u32>(
                data_ptr, static_cast<std::size_t>(word_idx) * 4u);
            const char* state = ((param & word & 0x0FFFFFFFu) != 0u) ? "ON" : "OFF";
            ui_func_002be7fc(buf, "%-7s:%-s", label, state);
            advance_y(0x0A);
            break;
        }
        case 0x0A:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, ((read_at<u32>(data_ptr, 0) & param) != 0u) ? "ON" : "OFF");
            advance_y(0x0A);
            break;
        case 0x0B:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, ((read_at<u32>(data_ptr, 0) & param) != 0u) ? "OFF" : "ON");
            advance_y(0x0A);
            break;
        case 0x0C:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, ((read_at<u16>(data_ptr, 0) & param) != 0u) ? "ON" : "OFF");
            advance_y(0x0A);
            break;
        case 0x0D:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, ((read_at<u8>(data_ptr, 0) & param) != 0u) ? "ON" : "OFF");
            advance_y(0x0A);
            break;
        case 0x0E:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u8>(data_ptr, 0) != 0u) ? "ON" : "OFF");
            advance_y(0x0A);
            break;
        case 0x0F:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u8>(data_ptr, 0) != 0u) ? "OFF" : "ON");
            advance_y(0x0A);
            break;
        case 0x10:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u16>(data_ptr, 0) != 0u) ? "OFF" : "ON");
            advance_y(0x0A);
            break;
        case 0x11:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u32>(data_ptr, 0) != 0u) ? "ON" : "OFF");
            advance_y(0x0A);
            break;
        case 0x12:
        case 0x13: {
            const u32 raw = read_at<u32>(data_ptr, 0);
            ui_func_00282944(
                read_global_s32(kDebugTextXAddr) + 4,
                read_global_s32(kDebugTextYAddr),
                0x20,
                0x20,
                0x80000000u,
                raw);
            write_global_s32(kDebugTextColorAddr, 2);
            ui_func_002be7fc(buf, "%7s:", label);
            write_global_s32(kDebugTextColorAddr, color);
            ui_func_002be7fc(buf, "        %-d", raw & 0xFFu);
            advance_y(0x0A);
            break;
        }
        case 0x14: {
            const u32 raw = read_at<u32>(data_ptr, 0);
            write_global_s32(kDebugTextColorAddr, 4);
            ui_func_002be7fc(buf, "%7s:", label);
            write_global_s32(kDebugTextColorAddr, color);
            ui_func_002be7fc(buf, "        %-d", (raw >> 8) & 0xFFu);
            advance_y(0x0A);
            break;
        }
        case 0x15: {
            const u32 raw = read_at<u32>(data_ptr, 0);
            write_global_s32(kDebugTextColorAddr, 5);
            ui_func_002be7fc(buf, "%7s:", label);
            write_global_s32(kDebugTextColorAddr, color);
            ui_func_002be7fc(buf, "        %-d", (raw >> 16) & 0xFFu);
            advance_y(0x0A);
            break;
        }
        case 0x16: {
            const u32 raw = read_at<u32>(data_ptr, 0);
            write_global_s32(kDebugTextColorAddr, 6);
            ui_func_002be7fc(buf, "%7s:", label);
            write_global_s32(kDebugTextColorAddr, color);
            ui_func_002be7fc(buf, "        %-d", (raw >> 24) & 0xFFu);
            advance_y(0x0A);
            break;
        }
        case 0x17:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase17Fmts, 7, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x18: {
            const f32 x0 = static_cast<f32>(read_global_s32(kDebugTextXAddr) - 2);
            const f32 y0 = static_cast<f32>(read_global_s32(kDebugTextYAddr) + 2);
            const s32 sx0 = static_cast<s32>(x0);
            const s32 sy0 = static_cast<s32>(y0);
            const s32 sx1 = static_cast<s32>(x0 + 150.0f);
            u8* const node = engine_func_002c34a4(0x10000u, 0x100u, 0u, 0x68u, 0x10u, 1u);
            write_at<s32>(node, 0x04, 6);
            write_at<s32>(node, 0x08, sx0);
            write_at<s32>(node, 0x0C, sy0);
            write_at<s32>(node, 0x10, sx1);
            write_at<s32>(node, 0x14, sy0);
            write_at<u32>(node, 0x18, 0xFFFFC040u);
            u8* const head_struct = reinterpret_cast<u8*>(static_cast<std::uintptr_t>(kEffListHeadAddr));
            u8* const tail_struct = reinterpret_cast<u8*>(static_cast<std::uintptr_t>(kEffListTailAddr));
            if (read_at<u32>(head_struct, 0x0C) == 0u) {
                write_at<u8*>(head_struct, 0x0C, node);
            } else {
                u8* const tail = read_at<u8*>(tail_struct, 0x0C);
                write_at<u8*>(tail, 0x00, node);
            }
            write_at<u8*>(tail_struct, 0x0C, node);
            write_at<u32>(node, 0x00, 0u);
            advance_y(5);
            break;
        }
        case 0x19:
            if (label != nullptr) {
                write_global_s32(kDebugTextColorAddr, 5);
                ui_func_002be7fc(buf, "%-s", label);
            }
            advance_y(0x0A);
            break;
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
            if (param == 0x00FFFFFFu || item_val == 0x00FFFFFF) {
                ui_func_002be7fc(buf, "%-12s", label);
            } else if (param == 0x00FFFFFEu || item_val == 0x00FFFFFE) {
                write_global_s32(kDebugTextColorAddr, color + 8);
                ui_func_002be7fc(buf, "%-12s", label);
            } else {
                ui_func_002be7fc(buf, "%-12s>>", label);
            }
            advance_y(0x0A);
            break;
        case 0x20:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase20Fmts, 3, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x21:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u8>(data_ptr, 0) != 0u) ? "CNVRGE" : "SPREAD");
            advance_y(0x0A);
            break;
        case 0x22:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u8>(data_ptr, 0) != 0u) ? "CENTER" : "FREE");
            advance_y(0x0A);
            break;
        case 0x23:
            ui_func_002be7fc(
                buf, "%-7s:%-3.2f", label, static_cast<double>(read_at<f32>(data_ptr, 0)));
            advance_y(0x0A);
            break;
        case 0x24:
            ui_func_002be7fc(
                buf, "%-7s:%-s", label, (read_at<u8>(data_ptr, 0) != 0u) ? "CYLNDR" : "SPHERE");
            advance_y(0x0A);
            break;
        case 0x25:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase25_26Fmts, 9, nullptr);
            advance_y(0x0A);
            break;
        case 0x26:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase25_26Fmts, 9, nullptr);
            advance_y(0x0A);
            break;
        case 0x27:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase27Fmts, 7, nullptr);
            advance_y(0x0A);
            break;
        case 0x28:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase28Fmts, 5, nullptr);
            advance_y(0x0A);
            break;
        case 0x29:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase29Fmts, 11, nullptr);
            advance_y(0x0A);
            break;
        case 0x2A:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0) >> 16, kCase2AFmts, 9, nullptr);
            advance_y(0x0A);
            break;
        case 0x2B:
            ui_func_002be7fc(
                buf, "%-7s:%-1.3f", label, static_cast<double>(read_at<f32>(data_ptr, 0)));
            advance_y(0x0A);
            break;
        case 0x2C:
            ui_func_002be7fc(
                buf, "%-7s:%-d %%", label, ui_func_002c615c(read_at<s16>(data_ptr, 0), scale_int));
            advance_y(0x0A);
            break;
        case 0x2D:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase2DFmts, 2, "%-7s:----");
            advance_y(0x0A);
            break;
        case 0x2E:
            format_from_table(
                buf, label, read_at<u16>(data_ptr, 0), kCase2EFmts, 3, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x2F:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase2FFmts, 14, "%-7s:????");
            advance_y(0x0A);
            break;
        case 0x30: {
            const u16 val = read_at<u16>(data_ptr, 0);
            if (val < 0x1Cu) {
                ui_func_002be7fc(buf, kCase30Fmts[val], label, static_cast<u32>(val));
            }
            advance_y(0x0A);
            break;
        }
        case 0x31:
        case 0x32:
        case 0x34:
            ui_func_002be7fc(buf, "%-7s:ERROR", label);
            advance_y(0x0A);
            break;
        case 0x33:
            format_from_table(
                buf, label, read_at<u16>(data_ptr, 0), kCase33Fmts, 3, nullptr);
            advance_y(0x0A);
            break;
        case 0x35: {
            const u32 val = read_at<u32>(data_ptr, 0);
            if (val == 1u) {
                ui_func_002be7fc(buf, "%-7s:RAND", label);
            } else if (val == 2u) {
                ui_func_002be7fc(buf, "%-7s:TURN", label);
            } else {
                ui_func_002be7fc(buf, "%-7s:OFF", label);
            }
            advance_y(0x0A);
            break;
        }
        case 0x36:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase36Fmts, 2, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x37:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase37Fmts, 2, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x38:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase38Fmts, 3, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x39:
            ui_func_002be7fc(buf, "%-7s:------", label);
            advance_y(0x0A);
            break;
        case 0x3A:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase3AFmts, 4, nullptr);
            advance_y(0x0A);
            break;
        case 0x3B:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase3BFmts, 3, "%-7s:---");
            advance_y(0x0A);
            break;
        case 0x3C:
            format_from_table(
                buf, label, read_at<u8>(data_ptr, 0), kCase3CFmts, 3, "%-7s:---");
            write_global_s32(kDebugTextColorAddr, (i == sel_idx) ? 4 : 5);
            advance_y(0x0A);
            break;
        case 0x3D:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase3DFmts, 2, nullptr);
            advance_y(0x0A);
            break;
        case 0x3E:
            format_from_table(
                buf, label, read_at<u32>(data_ptr, 0), kCase3EFmts, 4, nullptr);
            advance_y(0x0A);
            break;
        default:
            break;
        }
    }
}
