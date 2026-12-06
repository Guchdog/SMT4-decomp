#include "types.h"
#include "engine/engine_blocks.h"

#include <cstdint>

using smt4::engine::DrawStream;
using smt4::engine::EngineDrawDesc;
using smt4::engine::EngineDrawPacked;

extern "C" {
extern u32 g_EngineDrawSentinel_44e858;

void* engine_func_0012f0ec(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012becc(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012e6a4(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* ui_func_0012c97c(void* ctx, EngineDrawPacked* packed,
                       const void* packet, u32 call_word);
void* func_0012b570(void* ctx, EngineDrawPacked* packed,
                    const void* packet, u32 call_word);
void* engine_func_0012b7c4(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word, u32 scale_bits);
void* engine_func_0012acdc(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012b1ac(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012c348(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012daac(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_0012ecdc(void* ctx, EngineDrawPacked* packed,
                           const void* packet, u32 call_word);
void* engine_func_002b3cb0(const void* packet, void* ctx,
                           EngineDrawPacked* packed, u32 call_word);

void func_002b4454(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 f0_bits, u32 f1_bits);
void func_0012e3a0(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 f0_bits, u32 f1_bits,
                   u32 f2_bits, u32 f3_bits, u32 f4_bits);
void func_0012c69c(DrawStream* stream, EngineDrawPacked* packed,
                   const void* packet);
void func_0012ea84(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 one);
void func_0012d99c(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 one);
void func_0012b478(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 field_0c);
void func_0012c090(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 one);
void func_0012abe4(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 one);
void func_0012b0b4(DrawStream* stream, EngineDrawPacked* packed,
                   u32 flags, u32 four, u32 field_08, u32 one);
void func_0012b638(DrawStream* stream, EngineDrawPacked* packed,
                   const void* packet);
void func_0012b728(DrawStream* stream, EngineDrawPacked* packed,
                   const void* packet);
void func_0012d314(DrawStream* stream, EngineDrawPacked* packed);
void* func_0012d444(EngineDrawPacked* packed, const void* packet,
                    u32 call_word);
void func_002b43b0(DrawStream* stream);

void func_00132904(EngineDrawDesc* desc, DrawStream* out, DrawStream* out2,
                   u32 zero, EngineDrawPacked* packed, u32 w1, u32 w2,
                   u32 w3);
}  // extern "C"

namespace {

struct DrawPacket16 {
    u32 flags;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
};

struct DrawPacket32 {
    u32 flags;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
};

u32* AlignTo(u32* pointer, u32 align) {
    const std::uintptr_t value = reinterpret_cast<std::uintptr_t>(pointer);
    return reinterpret_cast<u32*>((value + align - 1) & ~(align - 1));
}

u32* AddBytes(u32* pointer, u32 bytes) {
    return reinterpret_cast<u32*>(reinterpret_cast<std::uintptr_t>(pointer)
                                  + bytes);
}

void ReserveAtAlign(DrawStream* stream, u32 header) {
    stream->cursor = AddBytes(AlignTo(stream->cursor, stream->align), header);
}

void ReservePayload32(DrawStream* stream, u32 payload) {
    const u32 old_align = stream->align;
    stream->align = 0x20;
    if (stream->max_align < 0x20) {
        stream->max_align = 0x20;
    }
    stream->cursor = AddBytes(AlignTo(stream->cursor, 0x20), payload);
    stream->align = old_align;
    if (stream->max_align < old_align) {
        stream->max_align = old_align;
    }
}

void ReserveHeaderPayload32(DrawStream* stream, u32 header, u32 payload) {
    ReserveAtAlign(stream, header);
    ReservePayload32(stream, payload);
}

void InitPacket16(DrawPacket16& packet, const EngineDrawDesc* desc,
                  bool copy_field_1c) {
    packet.flags = 0;
    u8* bytes = reinterpret_cast<u8*>(&packet.flags);
    bytes[0] = desc->field_04;
    bytes[1] = desc->field_24;
    packet.field_04 = desc->field_0c;
    packet.field_08 = desc->field_08;
    packet.field_0c = copy_field_1c ? desc->field_1c : 1u;
}

void InitPacket32(DrawPacket32& packet, const EngineDrawDesc* desc) {
    packet.flags = 0;
    u8* bytes = reinterpret_cast<u8*>(&packet.flags);
    bytes[0] = desc->field_04;
    bytes[1] = desc->field_24;
    packet.field_04 = desc->field_0c;
    packet.field_08 = desc->field_08;
    packet.field_0c = desc->field_1c;
    packet.field_10 = desc->field_10;
    packet.field_14 = desc->field_14;
    packet.field_18 = desc->field_18;
    packet.field_1c = 0;
}

}  // namespace

extern "C" s32 h18_002aad14_candidate(EngineDrawDesc* desc, DrawStream* out,
                                      DrawStream* out2, void* ctx,
                                      EngineDrawPacked* packed, u32 call_word,
                                      u32 scale_bits, void* tail_arg,
                                      s32 commit) {
    if (packed == nullptr) {
        return 0;
    }

    void* result = nullptr;
    const u32 tag = packed->tag;

    switch (tag) {
        case 0x40000000u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012f0ec(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                ReserveHeaderPayload32(out, 0x4C, packet.field_08 << 2);
                ReserveAtAlign(out, 0x14);
                if (packet.field_04 != 0) {
                    ReserveAtAlign(out, packet.field_04 << 2);
                }
                const s8 flag1 = static_cast<s8>(
                    reinterpret_cast<const u8*>(&packet.flags)[1]);
                if (flag1 != 0 && packed->count_28 != 0) {
                    const u32 count = packed->count_28;
                    ReserveAtAlign(out, 0x2C);
                    ReserveAtAlign(out, count << 2);
                    ReserveAtAlign(out, (count * packet.field_0c) << 2);
                }
            }
            break;
        }
        case 0x40000002u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012becc(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                ReserveAtAlign(out, 0x148);
                func_002b4454(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x40000006u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, false);
            if (commit == 0) {
                result = ui_func_0012c97c(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012c69c(out, packed, &packet);
            }
            break;
        }
        case 0x4000000Au: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012ecdc(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012ea84(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x40000012u: {
            DrawPacket32 packet{};
            InitPacket32(packet, desc);
            if (commit == 0) {
                result = engine_func_0012e6a4(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                ReserveAtAlign(out, 0x220);
                func_0012e3a0(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c, packet.field_10,
                              packet.field_14, packet.field_18);
            }
            break;
        }
        case 0x40000042u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, false);
            if (commit == 0) {
                result = engine_func_0012daac(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012d99c(out, packed, packet.flags, packet.field_04,
                              packet.field_08, 1);
            }
            break;
        }
        case 0x40000092u: {
            DrawPacket32 packet{};
            InitPacket32(packet, desc);
            u8* count_base = reinterpret_cast<u8*>(packed) + 0xE0;
            const u32 rel = *reinterpret_cast<u32*>(count_base);
            u8* lane_base = (rel != 0) ? count_base + rel : nullptr;
            const u32 count = (lane_base != nullptr)
                            ? *reinterpret_cast<u32*>(lane_base + 0x18) : 0;

            if (commit == 0) {
                result = engine_func_002b3cb0(&packet, ctx, packed, call_word);
            } else if (out != nullptr) {
                ReservePayload32(out, count << 6);
                ReserveHeaderPayload32(out, 0x60, count << 6);
                ReservePayload32(out, (count + (count << 1)) << 4);
                ReservePayload32(out, (count + (count << 1)) << 4);

                ReserveAtAlign(out, 0x14);
                if (packet.field_04 != 0) {
                    ReserveAtAlign(out, packet.field_04 << 2);
                }
                ReserveAtAlign(out, 0x14);
                if (packet.field_04 != 0) {
                    ReserveAtAlign(out, packet.field_04 << 2);
                }

                ReserveAtAlign(out, 0x234);
                func_0012e3a0(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c, packet.field_10,
                              packet.field_14, packet.field_18);

                const s8 flag1 = static_cast<s8>(
                    reinterpret_cast<const u8*>(&packet.flags)[1]);
                if (flag1 != 0 && static_cast<s32>(packed->count_28) > 0) {
                    u8* base = (packed->rel_2c != 0)
                             ? reinterpret_cast<u8*>(packed) + 0x2C
                                   + packed->rel_2c
                             : nullptr;
                    for (s32 i = 0; i < static_cast<s32>(packed->count_28);
                         ++i) {
                        u8* entry = base + (i << 4);
                        u32 rel_entry = *reinterpret_cast<u32*>(entry + 0x28);
                        u8* record = (rel_entry != 0)
                                   ? entry + 0x28 + rel_entry
                                   : nullptr;
                        if (record == nullptr) {
                            continue;
                        }
                        if ((*reinterpret_cast<u32*>(record + 4) & 1u) == 0) {
                            continue;
                        }
                        if (*reinterpret_cast<u32*>(record + 0xC) != 1) {
                            continue;
                        }
                        ReserveAtAlign(out, 0x68);
                        func_002b43b0(out);
                        break;
                    }
                }
            }
            break;
        }
        case 0x400000A2u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = func_0012b570(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012b478(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x40000112u: {
            DrawPacket32 packet{};
            InitPacket32(packet, desc);
            packet.field_08 = packed->count_20 + packed->rel_e0
                            + desc->field_20;
            packet.field_0c = 1;
            packet.field_1c = ((0x40000112u & ~tag) == 0)
                            ? (packed->rel_e0 + desc->field_20)
                            : 0;
            if (commit == 0) {
                result = engine_func_0012b7c4(ctx, packed, &packet, call_word,
                                              scale_bits);
            } else {
                if (out != nullptr) {
                    func_0012b638(out, packed, &packet);
                }
                if (out2 != nullptr) {
                    func_0012b728(out2, packed, &packet);
                }
            }
            break;
        }
        case 0x40000122u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012c348(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012c090(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x40000222u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012acdc(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012abe4(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x40000422u: {
            DrawPacket16 packet{};
            InitPacket16(packet, desc, true);
            if (commit == 0) {
                result = engine_func_0012b1ac(ctx, packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012b0b4(out, packed, packet.flags, packet.field_04,
                              packet.field_08, packet.field_0c);
            }
            break;
        }
        case 0x00800000u: {
            DrawPacket16 packet{};
            if (commit == 0) {
                result = func_0012d444(packed, &packet, call_word);
            } else if (out != nullptr) {
                func_0012d314(out, packed);
            }
            break;
        }
        default:
            break;
    }

    if (commit == 0) {
        if (result != nullptr) {
            void** vtable = *reinterpret_cast<void***>(result);
            using ResultFn = void* (*)(void*);
            void* node = reinterpret_cast<ResultFn>(vtable[2])(result);
            while (node != nullptr && node != &g_EngineDrawSentinel_44e858) {
                node = *reinterpret_cast<void**>(node);
            }
            if (node == &g_EngineDrawSentinel_44e858 && tail_arg != nullptr) {
                func_00132904(
                    desc, nullptr, nullptr,
                    static_cast<u32>(reinterpret_cast<std::uintptr_t>(result)),
                    packed, call_word, scale_bits, 0);
            }
        }
    } else if (tail_arg != nullptr) {
        func_00132904(desc, out, out2, 0, packed, 0, 0, 1);
    }

    return static_cast<s32>(reinterpret_cast<std::uintptr_t>(result));
}
