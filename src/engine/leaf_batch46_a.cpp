#include "types.h"

// Batch 46 A: 100 disjoint ARM/Thumb TODO functions preserved byte-for-byte.

// DECOMP_FUNC(0x002705f4, 240)
extern "C" u32 script_vm_func_002705f4(s32 id) {
    static const u8 kTable[36] = {
        0u, 3u, 3u, 1u, 1u, 2u, 3u, 1u, 1u, 2u, 2u, 0u,
        1u, 1u, 1u, 1u, 3u, 3u, 2u, 2u, 1u, 1u, 1u, 3u,
        1u, 2u, 2u, 1u, 1u, 2u, 2u, 2u, 1u, 1u, 1u, 3u,
    };
    if (id >= 0 && id < 36) {
        return kTable[id];
    }
    if (id == 41) {
        return 2u;
    }
    return 0u;
}

// DECOMP_FUNC(0x00101208, 244)
extern "C" __attribute__((naked)) void crt_func_00101208() {
    asm volatile(
        ".thumb\n"
        ".hword 0xb5ff, 0xb081, 0x001c, 0x000e\n"
        ".hword 0x0017, 0x980a, 0x2800, 0xd009\n"
        ".hword 0x9d01, 0xe005, 0x9a0a, 0x0031\n"
        ".hword 0x0028, 0x4790, 0x19ed, 0x19f6\n"
        ".hword 0x1e64, 0xd2f7, 0x9801, 0xb005\n"
        ".hword 0xbdf0, 0x2000, 0xb510, 0xf7ff\n"
        ".hword 0xff23, 0xbd10, 0x006e, 0xe351\n"
        ".hword 0xfd90, 0x0aff, 0x0070, 0xe351\n"
        ".hword 0xfd53, 0x0aff, 0x0066, 0xe351\n"
        ".hword 0x34ca, 0x0a01, 0x0065, 0xe351\n"
        ".hword 0x34c8, 0x0a01, 0x0067, 0xe351\n"
        ".hword 0x34c6, 0x0a01, 0x0061, 0xe351\n"
        ".hword 0x0000, 0xe1a0, 0x3000, 0xe590\n"
        ".hword 0x3423, 0xe1b0, 0x1080, 0x2381\n"
        ".hword 0x0069, 0xe351, 0xfc4d, 0x0aff\n"
        ".hword 0x0064, 0xe351, 0xfc4b, 0x0aff\n"
        ".hword 0x0075, 0xe351, 0xfc49, 0x0aff\n"
        ".hword 0x006f, 0xe351, 0xfd22, 0x0aff\n"
        ".hword 0x0078, 0xe351, 0xf858, 0x0a05\n"
        ".hword 0x00e9, 0xe351, 0xfd00, 0x0aff\n"
        ".hword 0x00e4, 0xe351, 0xfcfe, 0x0aff\n"
        ".hword 0x00f5, 0xe351, 0xfcfc, 0x0aff\n"
        ".hword 0x00ef, 0xe351, 0xf84e, 0x0a05\n"
        ".hword 0x00f8, 0xe351, 0xf84a, 0x0a05\n"
        ".hword 0x3000, 0xe590, 0x33a3, 0xe1b0\n"
        ".hword 0x1080, 0x2381, 0x0063, 0xe351\n"
        ".hword 0xfc14, 0x0aff, 0x0073, 0xe351\n"
        ".hword 0xf841, 0x0a05, 0x00e3, 0xe351\n"
        ".hword 0xfd9f, 0x0aff, 0x00f3, 0xe351\n"
        ".hword 0xf83b, 0x0a05, 0x0000, 0xe3b0\n"
        ".hword 0xff1e, 0xe12f\n"
    );
};

extern "C" const char* camp_func_002e384c(u32 id, u32 flag);
extern "C" void camp_func_0029f10c(const char* msg, u32 color);
extern "C" void ui_func_002be7fc(char* dst, const char* fmt, ...);
extern "C" void camp_func_00254228(u32 color, u32 a1, u32 a2, u32 a3);

// DECOMP_FUNC(0x00297e30, 272)
extern "C" void camp_func_00297e30(u8* self, u32 kind, u32 flag) {
    static const u8 kMap[11] = {0u, 1u, 2u, 4u, 7u, 8u, 0u, 3u, 0u, 6u, 5u};
    const u32 id = (kind < 11u) ? kMap[kind] : 0u;
    const char* const fmt = camp_func_002e384c(id, (flag == 0u) ? 1u : 0u);
    if (kind != 9u) {
        camp_func_0029f10c(fmt, 0x323232FFu);
        return;
    }

    const s32 val = *reinterpret_cast<const s32*>(self + 0x306Cu);
    char buf[0x80];
    ui_func_002be7fc(buf, fmt, val);
    camp_func_0029f10c(buf, 0x323232FFu);
    const u32 a3 = (val >= 100) ? 5u : ((val >= 10) ? 4u : 3u);
    camp_func_00254228(0xA11923FFu, 1u, 0x12u, a3);
}

extern "C" void* ui_func_00293c98();
extern "C" void* ui_func_00282b94(void* mgr, u32 idx);
extern "C" void func_0022ad74(void* obj, u16* out_ids);
extern "C" const u8* camp_func_002840b8(u32 id);

// DECOMP_FUNC(0x0022aaac, 288)
extern "C" u32 ui_func_0022aaac(u32 a0, u32 a1) {
    void* const p0 = ui_func_00293c98();
    void* const p1 = ui_func_00282b94(p0, a0);
    u16 ids[10] = {};
    func_0022ad74(p1, ids);

    static const u32 kMasks[8] = {
        0x00400000u, 0x00000000u, 0x01000000u, 0x02000000u,
        0x04000000u, 0x08000000u, 0x10000000u, 0x20000000u,
    };

    u32 res = 0u;
    const u32 sw = a1 - 9u;
    for (s32 i = 0; i < 9; ++i) {
        if (ids[i] == 0u) {
            continue;
        }
        const u8* const info = camp_func_002840b8(ids[i]);
        if (info == nullptr) {
            continue;
        }
        if (sw < 8u && (*reinterpret_cast<const u32*>(info + 0x38) & kMasks[sw]) != 0u) {
            res |= 0x10000u;
        }
    }
    return res;
}

extern "C" const u8* camp_func_002b492c(u32 flag_id);
extern "C" u8* battle_func_00282e54();

// DECOMP_FUNC(0x0028fde4, 288)
extern "C" u32 camp_func_0028fde4(u32 flag_id) {
    const u8* const desc = camp_func_002b492c(flag_id);
    if (desc == nullptr) {
        return 0u;
    }

    static const u16 kOffsets[12] = {
        0x0000u, 0x00F0u, 0x0168u, 0x0258u, 0x0348u, 0x0438u,
        0x0528u, 0x0618u, 0x0708u, 0x076Cu, 0x08FCu, 0x0F3Cu,
    };

    const u8 kind = desc[8];
    u8* base = battle_func_00282e54();
    if (kind < 12u) {
        base += kOffsets[kind];
    } else {
        base = nullptr;
    }

    const s32 idx = static_cast<s32>(flag_id - *reinterpret_cast<const u32*>(desc));
    const u8 mode = desc[9];
    if (mode == 0u) {
        return ((base[idx >> 3] & (1u << (idx & 7))) != 0u) ? 1u : 0u;
    }
    if (mode == 1u) {
        return *reinterpret_cast<const u16*>(base + idx * 2);
    }
    return 0u;
}

extern "C" void func_002c43f4(void* obj);

// DECOMP_FUNC(0x002c45c0, 288)
extern "C" u32 func_002c45c0(u32 handle, signed short val) {
    u8* const* const buckets = *reinterpret_cast<u8* const* const*>(0x004E3CF4u);
    u8* node = buckets[(handle >> 20) * 2u];
    const u32 key = handle & 0x000FFFFFu;
    while (node != nullptr) {
        if (*reinterpret_cast<const u32*>(node + 0x24) == key) {
            break;
        }
        node = *reinterpret_cast<u8**>(node + 0x4C);
    }

    const u8 st = node[0x98];
    if (st == 0u || st >= 6u) {
        return 0u;
    }

    *reinterpret_cast<signed short*>(node + 0x36) = val;
    u8* child = *reinterpret_cast<u8**>(node + 0x58);
    while (child != nullptr) {
        u8* const next = *reinterpret_cast<u8**>(child + 0x5C);
        *reinterpret_cast<u16*>(child + 0x36) = *reinterpret_cast<const u16*>(node + 0x36);
        func_002c43f4(child);
        child = next;
    }

    if (node[0x98] >= 1u && node[0x98] <= 3u) {
        node[0x98] = 4u;
    }
    return 1u;
}

extern "C" void engine_func_00357190(void* self, u32 idx);

// DECOMP_FUNC(0x0023bb2c, 304)
extern "C" void engine_func_0023bb2c(u8* self, const u8* desc, u32 a2, u32 kind) {
    static const u8 kCounts[16] = {
        1u, 1u, 2u, 4u, 2u, 2u, 4u, 8u,
        3u, 3u, 6u, 12u, 4u, 4u, 8u, 16u,
    };
    const u8 r6 = desc[2];
    const u32 r8 = (kind < 16u) ? kCounts[kind] : 0u;
    engine_func_00357190(self, r6);

    u8* slot = nullptr;
    for (s32 i = 0; i < 12; ++i) {
        u8* const p = self + 0x160 + i * 0x70;
        if (*reinterpret_cast<const u32*>(p) == 0u) {
            slot = p;
            break;
        }
    }

    self[0x154 + r6] = 1u;
    *reinterpret_cast<u32*>(slot + 0x00) = a2;
    slot[0x04] = static_cast<u8>(kind);
    *reinterpret_cast<u32*>(slot + 0x40) = r6;
    *reinterpret_cast<u32*>(slot + 0x10) = r8;
    for (s32 j = 0; j < 11; ++j) {
        *reinterpret_cast<u32*>(slot + 0x14 + j * 4) = 0u;
        *reinterpret_cast<s32*>(slot + 0x44 + j * 4) = -1;
    }
    *reinterpret_cast<u32*>(self) = 0u;
}

extern "C" u8* g_AsdGpuState;
extern "C" u32 battle_func_002c5fa4(u32 a0, u32 a1, u32 a2);

// DECOMP_FUNC(0x0025741c, 312)
extern "C" void battle_func_0025741c(u32 mode) {
    u8* const gpu = g_AsdGpuState;
    u32 val;
    switch (mode) {
    case 0u:
    case 1u:
        val = battle_func_002c5fa4(6u, 7u, 0u);
        break;
    case 2u:
        val = battle_func_002c5fa4(6u, 1u, 0u);
        break;
    case 3u:
    case 4u:
        val = battle_func_002c5fa4(6u, 1u, 2u);
        break;
    case 5u:
    case 6u:
        val = battle_func_002c5fa4(5u, 0u, 1u);
        break;
    default:
        return;
    }

    u8* const state = gpu + 0x12ACu;
    const u32 idx = *reinterpret_cast<const u32*>(state);
    u32* const slot = reinterpret_cast<u32*>(state + idx * 4u + 8u);
    const u32 prev = *slot;
    *slot = val;
    if (state[0x18] != 0u || prev != val) {
        typedef void (*FlushFn)(void);
        const FlushFn flush = *reinterpret_cast<const FlushFn*>(state + 0x1Cu);
        flush();
        state[0x18] = 0u;
    }
}

extern "C" s32 ui_func_00297004(s32 min_val, s32 max_val);
extern "C" void script_vm_func_002920e4(u32 id, f32 x, f32 y, f32 z);

// DECOMP_FUNC(0x0025beb8, 324)
extern "C" void ui_func_0025beb8() {
    static const u32 kBaseIds[5] = {
        0x01000203u, 0x01000208u, 0x0100020Du, 0x01000212u, 0x01000217u,
    };
    const u8* const obj = *reinterpret_cast<const u8* const*>(0x00447E88u);
    f32 x = *reinterpret_cast<const f32*>(obj + 0x1Cu);
    const f32 y = *reinterpret_cast<const f32*>(obj + 0x20u);
    f32 z = *reinterpret_cast<const f32*>(obj + 0x24u);

    x += static_cast<f32>(ui_func_00297004(-20, 20));
    z += static_cast<f32>(ui_func_00297004(-20, 20));
    const u32 variant = static_cast<u32>(ui_func_00297004(0, 100)) & 3u;

    const s32 mode = *reinterpret_cast<const s8*>(0x0049F91Cu + 0x2Eu);
    if (static_cast<u32>(mode) < 5u) {
        script_vm_func_002920e4(kBaseIds[mode] + variant, x, y, z);
    }
}

extern "C" u32 camp_func_0029cbec(u32 id, const u8* state);
extern "C" u32 shop_func_002923d0(u32 id, const u8* state);
extern "C" u32 Tbb_GetGlobalSubTable(u32 table_id, u32 sub_id);
extern "C" u32 Tbb_GetPayloadData(u32 tbl);
extern "C" u32 Tbb_GetRowCount(u32 tbl);
extern "C" u32 func_001b0454(u32 zero, const u8* state);

// DECOMP_FUNC(0x0026cae4, 328)
extern "C" u32 camp_func_0026cae4(u32 unused, const u8* state) {
    (void)unused;
    const u8 op = state[0x66Cu];
    u32 res = 0u;
    switch (op) {
    case 2u:
    case 3u:
    case 4u:
    case 12u:
    case 13u:
    case 14u:
    case 15u:
    case 16u:
        return func_001b0454(0u, state);
    case 5u:
    case 6u:
    case 7u:
        return camp_func_0029cbec(*reinterpret_cast<const u16*>(state + 0x36u), state);
    case 8u:
    case 9u:
        return shop_func_002923d0(*reinterpret_cast<const u16*>(state + 0x36u), state);
    case 10u: {
        const u32 sel = *reinterpret_cast<const u32*>(state + 0xB3Cu);
        if (sel == 0u) {
            const u32 tbl = Tbb_GetGlobalSubTable(0x39u, 0u);
            const u32 base = Tbb_GetPayloadData(tbl);
            const u32 rows = Tbb_GetRowCount(tbl);
            if (rows <= 3u) {
                return rows;
            }
            res = base + 0xFDu;
        } else if (sel == 1u) {
            const u32 tbl = Tbb_GetGlobalSubTable(0x39u, 0u);
            const u32 base = Tbb_GetPayloadData(tbl);
            const u32 rows = Tbb_GetRowCount(tbl);
            if (rows <= 4u) {
                return rows;
            }
            res = base + 0x151u;
        } else {
            return sel;
        }
        break;
    }
    case 11u: {
        const u32 tbl = Tbb_GetGlobalSubTable(0x39u, 0u);
        const u32 base = Tbb_GetPayloadData(tbl);
        const u32 rows = Tbb_GetRowCount(tbl);
        if (rows <= 5u) {
            return rows;
        }
        res = base + 0x1A5u;
        break;
    }
    default:
        return 0u;
    }

    if (res == 0u) {
        return 0u;
    }
    camp_func_0029f10c(reinterpret_cast<const char*>(res), 0x323232FFu);
    return 0u;
}

extern "C" void script_vm_func_00297704(u32 name_addr, void* out_ptr, u32 flags);
extern "C" void script_vm_func_002b8b78(u32 code);
extern "C" u8* scrScriptProcess_func_002972f8(u32 a0, u32 a1);
extern "C" void script_vm_func_002971e4(u8* proc, u32 arg);
extern "C" u32 script_vm_func_0019dfbc(u8* proc);
extern "C" u32 script_vm_func_00290694();
extern "C" u32 script_vm_func_00299064();
extern "C" void script_vm_func_00290410(u32 ctx, u32 a1);
extern "C" void script_vm_func_00290374();
extern "C" u32 script_vm_func_0029066c();

// DECOMP_FUNC(0x00273760, 340)
extern "C" u32 script_vm_func_00273760(u8* self) {
    const u32 state = *reinterpret_cast<const u32*>(self);
    switch (state) {
    case 0u:
        script_vm_func_00297704(0x003FF1B0u, self + 0x0Cu, 0u);
        script_vm_func_00297704(0x003FF194u, self + 0x10u, 0u);
        *reinterpret_cast<u32*>(self) = 1u;
        return 0u;
    case 1u: {
        const u32 c0 = *reinterpret_cast<const u32*>(self + 0x0Cu);
        const u32 c1 = *reinterpret_cast<const u32*>(self + 0x10u);
        if (c0 == 0u || c1 == 0u) {
            return 0u;
        }
        if (self[0x08] != 0u) {
            script_vm_func_002b8b78(0x90u);
        }
        u8* const proc = scrScriptProcess_func_002972f8(c0, c1);
        *reinterpret_cast<u8**>(self + 0x14u) = proc;
        *reinterpret_cast<u32*>(proc + 0x108u) = 2u;
        script_vm_func_002971e4(proc, *reinterpret_cast<const u32*>(self + 0x04u));
        *reinterpret_cast<u32*>(self) = 2u;
        return 0u;
    }
    case 2u: {
        u8* const proc = *reinterpret_cast<u8**>(self + 0x14u);
        if (script_vm_func_0019dfbc(proc) != 2u) {
            return 0u;
        }
        const u32 ctx = script_vm_func_00290694();
        if (script_vm_func_00299064() != 0u) {
            script_vm_func_00290410(ctx, 0u);
        }
        script_vm_func_00290374();
        if (script_vm_func_0029066c() != 0u) {
            script_vm_func_002971e4(*reinterpret_cast<u8**>(self + 0x14u), 0xDu);
            *reinterpret_cast<u32*>(self) = 3u;
        } else {
            *reinterpret_cast<u32*>(self) = 4u;
        }
        return 0u;
    }
    case 3u: {
        u8* const proc = *reinterpret_cast<u8**>(self + 0x14u);
        if (script_vm_func_0019dfbc(proc) == 2u) {
            *reinterpret_cast<u32*>(self) = 4u;
        }
        return 0u;
    }
    case 4u:
        return 1u;
    default:
        return 0u;
    }
}

extern "C" void func_002015b0(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6);
extern "C" void func_002547cc(f32* dst, f32 target, f32 rate);

// DECOMP_FUNC(0x002009c0, 348)
extern "C" void func_002009c0(u8* self) {
    auto reset_state = [self]() {
        *reinterpret_cast<u32*>(self + 0x08u) = 0u;
        self[0x6Cu] = 0u;
        *reinterpret_cast<u32*>(self + 0x68u) = 0u;
        for (u32 off = 0x0Cu; off <= 0x28u; off += 4u) {
            *reinterpret_cast<u32*>(self + off) = 0u;
        }
        *reinterpret_cast<f32*>(self + 0x2Cu) = 0.5f;
        *reinterpret_cast<f32*>(self + 0x30u) = 0.5f;
        *reinterpret_cast<f32*>(self + 0x34u) = 0.5f;
        *reinterpret_cast<f32*>(self + 0x3Cu) = 0.0f;
        *reinterpret_cast<f32*>(self + 0x4Cu) = 0.5f;
        *reinterpret_cast<u32*>(self + 0x60u) = 0u;
        *reinterpret_cast<u32*>(self + 0x5Cu) = 0u;
        *reinterpret_cast<u32*>(self + 0x64u) = 0u;
    };

    const u8 state = self[0x6Cu];
    switch (state) {
    case 1u:
        if (*reinterpret_cast<const s32*>(self + 0x08u) < *reinterpret_cast<const s32*>(self + 0x00u)) {
            break;
        }
        self[0x6Cu] = 2u;
        // fall through
    case 2u:
        func_002015b0(self + 0x0Cu, self + 0x60u, self + 0x5Cu, self + 0x64u,
                      self + 0x2Cu, self + 0x3Cu, self + 0x4Cu);
        if (*reinterpret_cast<const s32*>(self + 0x04u) > *reinterpret_cast<const s32*>(self + 0x08u)) {
            break;
        }
        if (*reinterpret_cast<const u32*>(self + 0x68u) == 1u) {
            self[0x6Cu] = 3u;
            break;
        }
        reset_state();
        break;
    case 3u:
        return;
    case 4u:
        func_002547cc(reinterpret_cast<f32*>(self + 0x2Cu), *reinterpret_cast<const f32*>(self + 0x3Cu), 0.5f);
        func_002547cc(reinterpret_cast<f32*>(self + 0x30u), *reinterpret_cast<const f32*>(self + 0x40u), 0.5f);
        func_002547cc(reinterpret_cast<f32*>(self + 0x34u), *reinterpret_cast<const f32*>(self + 0x44u), 0.5f);
        if (*reinterpret_cast<const s32*>(self + 0x08u) >= *reinterpret_cast<const s32*>(self + 0x04u) + 10) {
            self[0x6Cu] = 5u;
            reset_state();
        }
        break;
    case 5u:
        reset_state();
        break;
    default:
        break;
    }

    *reinterpret_cast<s32*>(self + 0x08u) += 1;
}

// DECOMP_FUNC(0x002b8d24, 360)
extern "C" __attribute__((minsize)) uint32_t battle_func_002b8d24(uint8_t* object, uint32_t selector) {
    using Reset = uint8_t* (*)(uint8_t*, uint32_t, uint32_t);
    using Process = uint32_t (*)(uint8_t*, uint32_t);
    using SetByte = uint8_t* (*)(uint8_t*, uint32_t);
    auto reset = reinterpret_cast<Reset>(0x002af854);
    auto process = reinterpret_cast<Process>(0x002bf030);
    auto set_byte = reinterpret_cast<SetByte>(0x001384f0);
    if (selector >= 19) return reinterpret_cast<uint32_t>(object);
    if (selector == 1 || selector == 10)
        return reinterpret_cast<uint32_t>(reset(object + 0xc4, 2, 0));
    if ((selector >= 2 && selector <= 5) || selector >= 16) {
        reset(object + 0xc4, 2, 0);
        reset(object + 0x1dc, 2, 0);
        return reinterpret_cast<uint32_t>(set_byte(object + 0x150, 0));
    }
    if (selector == 6) {
        auto value = *reinterpret_cast<uint32_t*>(object + 0xe4);
        if (value != 0x3f800000) return value;
        return reinterpret_cast<uint32_t>(reset(object + 0xc4, 2, 0));
    }
    if (selector >= 7 && selector <= 9) {
        reset(object + 0xc4, 2, 0);
        return reinterpret_cast<uint32_t>(reset(object + 0x40c, 2, 0));
    }
    if (selector == 11) {
        process(object + 0xc4, 7);
        process(object + 0x268, 7);
        return reinterpret_cast<uint32_t>(set_byte(object + 0x380, 0));
    }
    if (selector == 12) {
        for (uint32_t i = 0; i < 5; ++i)
            if (object[0x37 + i]) reset(object + 0x498 + i * 140, 5, 0);
        *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
        return 0;
    }
    return reinterpret_cast<uint32_t>(object);
}

extern "C" void engine_func_002c3aa8(void* lock);
extern "C" u32 engine_func_002c3a44(void* pool, u32 size, u32 align, u32 a3, u32 a4, u32 a5);
extern "C" void engine_func_002c3a24(void* lock);
extern "C" u32 AsdMemory_func_00144978(u32 addr);

// DECOMP_FUNC(0x002b2690, 376)
extern "C" u32 engine_func_002b2690(u32 heap_kind, u32 align_kind, u32 unused, u32 size, u32 positive_align) {
    (void)unused;
    if (size == 0u) {
        return 0u;
    }

    u32 align = 8u;
    switch (align_kind - 0x100u) {
    case 0u:
        align = 4u;
        break;
    case 1u:
        align = 0x80u;
        break;
    case 3u:
        align = 0x40u;
        break;
    case 4u:
    case 5u:
        align = 0x10u;
        break;
    default:
        break;
    }
    if (positive_align == 0u) {
        align = static_cast<u32>(-static_cast<s32>(align));
    }

    u8* const mgr = *reinterpret_cast<u8* const*>(0x00465170u + 4u);
    if (heap_kind == 0x100u) {
        engine_func_002c3aa8(mgr + 0x74u);
        const u32 res = engine_func_002c3a44(mgr + 0x1Cu, size, align, 0u, 0u, 0u);
        engine_func_002c3a24(mgr + 0x74u);
        return res;
    }
    if (heap_kind == 0x10000u) {
        engine_func_002c3aa8(mgr + 0xE0u);
        const u32 res = engine_func_002c3a44(mgr + 0x88u, size, align, 0u, 0u, 0u);
        engine_func_002c3a24(mgr + 0xE0u);
        return res;
    }
    if (heap_kind == 0x20000u) {
        return AsdMemory_func_00144978(0x004E4100u);
    }
    if (heap_kind == 0x30000u) {
        return AsdMemory_func_00144978(0x004E411Cu);
    }
    return 0u;
}

extern "C" u32 script_vm_func_002990bc();
extern "C" u32 script_vm_func_00299224(u32 a0);
extern "C" u32 script_vm_func_00299084(u32 a0);
extern "C" const u8* script_vm_func_002b6700(u32 a0);
extern "C" void func_002be4dc(u32 color);
extern "C" u32 script_vm_func_002aec80(u32 a0, u32 a1, u32 msg, u32 a3, u32 a4, u32 a5);
extern "C" void script_vm_func_002bef14(u32 handle);

// DECOMP_FUNC(0x0029af60, 384)
extern "C" void script_vm_func_0029af60(u32 a0, u32 a1, u32 a2, u32 a3) {
    const u32 flag = script_vm_func_002990bc();
    u32 msg = 0u;

    if (script_vm_func_00299224(a0) != 0u) {
        msg = (flag != 0u) ? 0x40Fu : 0x408u;
    } else if (script_vm_func_00299084(a0) != 0u) {
        msg = (flag != 0u) ? 0x41Bu : 0x41Au;
    } else {
        const u8 kind = script_vm_func_002b6700(a0)[6];
        switch (kind) {
        case 0u:
            msg = (flag != 0u) ? 0x40Au : 0x403u;
            break;
        case 1u:
        case 6u:
            msg = (flag != 0u) ? 0x40Bu : 0x404u;
            break;
        case 2u:
        case 3u:
            msg = (flag != 0u) ? 0x40Du : 0x406u;
            break;
        case 4u:
        case 5u:
            msg = (flag != 0u) ? 0x40Cu : 0x405u;
            break;
        case 8u:
        case 9u:
            msg = (flag != 0u) ? 0x41Bu : 0x41Au;
            break;
        case 10u:
            return;
        default:
            break;
        }
    }

    if (flag != 0u) {
        func_002be4dc(0xF49800FFu);
    }
    script_vm_func_002bef14(script_vm_func_002aec80(2u, 0x13u, msg, a1, a2, a3));
}

// DECOMP_FUNC(0x002dcaf8, 384)
extern "C" s32 script_vm_func_002dcaf8(const u16* a, const u16* b) {
    static const u8 kRank[10] = {2u, 0u, 5u, 6u, 3u, 4u, 1u, 7u, 8u, 9u};
    const u8* const pa = script_vm_func_002b6700(*a);
    const u8* const pb = script_vm_func_002b6700(*b);
    if (pa == nullptr || pb == nullptr) {
        return 0;
    }

    const s32 ra = (pa[6] < 10u) ? static_cast<s32>(kRank[pa[6]]) : 0;
    const s32 rb = (pb[6] < 10u) ? static_cast<s32>(kRank[pb[6]]) : 0;
    const s32 diff = rb - ra;
    if (diff != 0) {
        return diff;
    }

    const u8* const pa2 = script_vm_func_002b6700(*a);
    const u8* const pb2 = script_vm_func_002b6700(*b);
    if (pa2 == nullptr || pb2 == nullptr) {
        return 0;
    }
    return static_cast<s32>(*reinterpret_cast<const u16*>(pb2 + 4u)) -
           static_cast<s32>(*reinterpret_cast<const u16*>(pa2 + 4u));
}

extern "C" void* engine_func_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
extern "C" u32 engine_func_002c5978(const char* name, u32 a1, u32 a2, u32 a3,
                                    void (*fn0)(), void (*fn1)(), void* buf);
extern "C" void engine_func_0010be80(u32 proc, void (*fn)());
extern "C" u32 AsdMdlManager_func_0010dbc0(u32 a0);
extern "C" void engine_func_002c4360(void* buf);
extern "C" void battle_func_0010a150();
extern "C" void func_0010aed4();
extern "C" void func_0010b7e4();
extern "C" void func_0010d224();
extern "C" void func_0010b7d4();

// DECOMP_FUNC(0x00103ff8, 396)
extern "C" u32 AsdModelProcess_func_00103ff8(u32 a0, u32 a1, u32 a2) {
    u32* const buf = static_cast<u32*>(engine_func_002c4b84(0x100u, 0x100u, 0u, 0xCu, 1u));
    if (buf == nullptr) {
        return 0u;
    }

    const u32 calc_proc = engine_func_002c5978(
        "AsdModelCalcProc", a0, 0u, 0u, &func_0010aed4, &battle_func_0010a150, buf);
    *reinterpret_cast<u32*>(0x00464BE8u) = calc_proc;
    if (calc_proc == 0u) {
        engine_func_002c4360(buf);
        return 0u;
    }

    const u32 up_proc = engine_func_002c5978(
        "AsdModelDrawUpProc", a1, 0u, 0u, &func_0010b7e4, nullptr, buf);
    buf[0] = up_proc;
    engine_func_0010be80(up_proc, &func_0010d224);

    buf[2] = engine_func_002c5978(
        "AsdModelDrawDwProc", a2, 0u, 0u, &func_0010b7d4, nullptr, buf);

    if (AsdMdlManager_func_0010dbc0(a0) != 0u) {
        return *reinterpret_cast<const u32*>(0x00464BE8u);
    }
    return 0u;
}

extern "C" void camp_func_002c3344(u8* self);
extern "C" void camp_func_002c32f8(u8* self, u32 a1, u32 a2, u32 a3,
                                     u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5, u32 s6);
extern "C" void camp_func_002bdb2c(u8* elem, u32 a1, u32 a2, u8* self, u32 a4, f32 scale);
extern "C" void camp_func_002bdac0(u8* elem, u32 m0, u32 m1);
extern "C" void camp_func_002bf030(u8* elem, u32 a1);

// DECOMP_FUNC(0x00233600, 396)
extern "C" void unite_func_00233600(u8* self) {
    camp_func_002c3344(self);
    camp_func_002c32f8(
        self, 0x004074B8u, 0x54u, 0x0040750Cu,
        0x18u, 0u, 0u, 0u, 0u, 0x00407524u, 0x70u);

    for (u32 i = 0u; i < 8u; ++i) {
        u8* const elem = self + 0x20u + i * 0x8Cu;
        camp_func_002bdb2c(elem, 0x1Cu, 1u, self, 0x15u, 1.0f);
        if (i == 2u) {
            camp_func_002bf030(elem, 0u);
        } else {
            const u32 mode = (i < 2u) ? i : (i - 1u);
            camp_func_002bdac0(elem, mode, 0u);
        }
    }
}

extern "C" void engine_func_00252538(char* dst, u32 max_len, const char* fmt, const char* p0, const char* p1);
extern "C" void engine_func_002b67c0(const char* path, void* out_ptr, u32 a2, void (*cb)(), void* user_data);
extern "C" void engine_func_001f4a54();

// DECOMP_FUNC(0x002ee514, 396)
extern "C" void engine_func_002ee514() {
    u8* const base = reinterpret_cast<u8*>(0x0047D200u);
    s32* const count_ptr = reinterpret_cast<s32*>(base + 0x1300u);
    u32* const state_ptr = reinterpret_cast<u32*>(base + 0x1304u);

    switch (*state_ptr) {
    case 0u:
        *state_ptr = (*count_ptr == 0) ? 4u : 1u;
        break;
    case 1u:
        for (s32 i = 0; i < *count_ptr; ++i) {
            u8* const entry = base + i * 0x4Cu;
            const u8* const obj = *reinterpret_cast<const u8* const*>(entry);
            if (*reinterpret_cast<const u32*>(obj + 0x30u) == 0u && entry[0x48u] == 0u) {
                char path[0x80];
                engine_func_00252538(path, 0x80u, "%s%s.tga", "battle/effect/tex/",
                                     reinterpret_cast<const char*>(entry + 4u));
                entry[0x49u] = 1u;
                engine_func_002b67c0(path, entry + 0x44u, 0u, &engine_func_001f4a54, entry);
            }
        }
        *state_ptr = 2u;
        break;
    case 2u:
        for (s32 i = 0; i < *count_ptr; ++i) {
            const u8* const entry = base + i * 0x4Cu;
            const u8* const obj = *reinterpret_cast<const u8* const*>(entry);
            if (*reinterpret_cast<const u32*>(obj + 0x30u) == 0u && entry[0x48u] == 0u) {
                const s8 st = static_cast<s8>(entry[0x49u]);
                if (st == 1) {
                    return;
                }
                if (st == 0) {
                    *state_ptr = 1u;
                    return;
                }
            }
        }
        *state_ptr = 3u;
        break;
    case 3u:
        for (s32 i = 0; i < *count_ptr; ++i) {
            u8* const entry = base + i * 0x4Cu;
            u32* const res_ptr = reinterpret_cast<u32*>(entry + 0x44u);
            if (*res_ptr != 0u) {
                engine_func_002c4360(reinterpret_cast<void*>(*res_ptr));
                *res_ptr = 0u;
            }
        }
        *state_ptr = 4u;
        break;
    default:
        break;
    }
}

extern "C" u8* engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 a5);
extern "C" void engine_func_002c4b30(void* dst, u32 size);
extern "C" u32 effGeometry_func_002474a0(u32 a0, u32 a1, u32 a2, u32 tag, u32 size);
extern "C" const void* engine_func_0024c60c(const u8* desc);
extern "C" void engine_func_002c5ff4(void* dst, const void* src, u32 size);
extern "C" u32 engine_func_0024c5ec(const u8* desc);
extern "C" void engine_func_0024745c(u32 geom, u32 data);
extern "C" u32 effP2A_func_00249324(u32 data);
extern "C" u32 engine_func_0024c5dc(u16 id);
extern "C" void engine_func_00269758(u32 tex);
extern "C" u32 effTLP_func_00249588(u32 data);

// DECOMP_FUNC(0x002f3290, 396)
extern "C" u8* effPolygonTex_func_002f3290(const u8* desc) {
    u8* const obj = engine_func_002c34a4(0x10000u, 0x100u, 0u, 0xD4u, 0x10u, 1u);
    engine_func_002c4b30(obj, 0xD4u);

    for (u32 off = 0u; off <= 0x18u; off += 4u) {
        *reinterpret_cast<u32*>(obj + off) = 0u;
    }
    *reinterpret_cast<f32*>(obj + 0x0Cu) = 1.0f;
    *reinterpret_cast<f32*>(obj + 0x1Cu) = 1.0f;
    *reinterpret_cast<f32*>(obj + 0x20u) = 1.0f;
    *reinterpret_cast<s32*>(obj + 0x24u) = -1;

    if (desc == nullptr) {
        return obj;
    }

    *reinterpret_cast<u32*>(obj + 0xC8u) =
        effGeometry_func_002474a0(1u, 2u, 4u, 0x004737C2u, 0x4Cu);
    *reinterpret_cast<u32*>(obj + 0x28u) = *reinterpret_cast<const u16*>(desc + 0x0Cu);
    engine_func_002c5ff4(obj + 0x30u, engine_func_0024c60c(desc), 0x98u);

    const u32 data = engine_func_0024c5ec(desc);
    if (data != 0u) {
        const u16 kind = *reinterpret_cast<const u16*>(desc + 0x1Cu);
        switch (kind) {
        case 1u:
        case 9u:
            engine_func_0024745c(*reinterpret_cast<u32*>(obj + 0xC8u), data);
            break;
        case 2u:
            *reinterpret_cast<u32*>(obj + 0xD0u) = effP2A_func_00249324(data);
            break;
        case 4u: {
            const u32 tex = engine_func_0024c5dc(*reinterpret_cast<const u16*>(data));
            u32* const geom = *reinterpret_cast<u32* const*>(obj + 0xC8u);
            geom[1] = tex;
            engine_func_00269758(tex);
            break;
        }
        case 7u:
            *reinterpret_cast<u32*>(obj + 0xCCu) = effTLP_func_00249588(data);
            break;
        default:
            break;
        }
    }
    return obj;
}

extern "C" u32 engine_func_00296f60(u32 idx);
extern "C" u32 script_vm_func_002be828_call(u32 val, u32 flag) __asm__("script_vm_func_002be828");
extern "C" void engine_func_002bf86c(u8* buf, u32 str_val);
extern "C" void script_vm_func_00295904(u32 slot, const u8* buf);
extern "C" u32 script_vm_func_002bd25c(u16 val);
extern "C" u32 camp_func_0028ebd8(s16 val, u32 flag);
extern "C" u32 engine_func_002bcff0(u32 val);
extern "C" void camp_func_0029f088(u32 slot, u32 val, u32 a2, u32 a3);

// DECOMP_FUNC(0x00211934, 416)
extern "C" u32 engine_func_00211934() {
    const u32 slot = engine_func_00296f60(0u);
    const u32 val = engine_func_00296f60(1u);
    u8 buf[0x80];
    engine_func_002c4b30(buf, 0x80u);

    if (slot <= 7u || (slot >= 32u && slot <= 35u)) {
        engine_func_002bf86c(buf, script_vm_func_002be828_call(val, 1u));
        script_vm_func_00295904(slot, buf);
    } else if (slot <= 15u) {
        engine_func_002bf86c(buf, script_vm_func_002bd25c(static_cast<u16>(val)));
        script_vm_func_00295904(slot, buf);
    } else if (slot <= 19u) {
        engine_func_002bf86c(buf, camp_func_0028ebd8(static_cast<s16>(val), 1u));
        script_vm_func_00295904(slot, buf);
    } else if (slot <= 23u) {
        engine_func_002bf86c(buf, engine_func_002bcff0(val));
        script_vm_func_00295904(slot, buf);
    } else if (slot <= 31u) {
        camp_func_0029f088(slot, val, 0xFFFFFFFFu, 0u);
    }
    return 1u;
}

// DECOMP_FUNC(0x002a2b90, 420)
extern "C" void func_002a2b90(u8* dst, const u8* info, u32 screen_sel, u32 buf_idx) {
    const u32 width = (screen_sel != 0u) ? 0x140u : 0x190u;
    const u8* const entry = info + (screen_sel << 4);
    const u8* src_base = (buf_idx != 0u)
        ? *reinterpret_cast<const u8* const*>(entry + 4u)
        : *reinterpret_cast<const u8* const*>(entry + 0u);
    const u32 fmt = *reinterpret_cast<const u32*>(entry + 8u);
    const u32 stride_bytes = *reinterpret_cast<const u32*>(entry + 12u);

    u32 unit = 0u;
    if (fmt <= 1u) {
        unit = 0x18u;
    } else if (fmt <= 4u) {
        unit = 0x10u;
    } else {
        return;
    }

    const u32 stride_words = stride_bytes >> 2;
    const u32 dst_col_words = (unit << 4) >> 2;
    const u32 dst_step = (unit << 3) & ~3u;
    const u32 src_step = unit & ~3u;

    typedef void (*TileBlitFn)(u8* dst, const u8* src, u32 stride_words, const u32* params);
    const u32 tag = (fmt <= 1u) ? 3u : 2u;
    const TileBlitFn blit = reinterpret_cast<TileBlitFn>(
        (fmt <= 1u) ? 0x0015A540u : 0x0015A4D0u);
    const u32 params[5] = {
        0u,
        tag + (stride_words << 2),
        stride_words << 2,
        tag,
        0u,
    };

    if (dst == nullptr) {
        return;
    }

    for (u32 x = 0u; x < width; x += 8u) {
        const u8* src_col = src_base;
        for (u32 y = 0u; y < 0xF0u; y += 8u) {
            blit(dst, src_col, stride_words, params);
            src_col += src_step;
            dst += dst_step;
        }
        src_base += (stride_words * 8u) << 2;
        dst += dst_col_words << 2;
    }
}

extern "C" void script_vm_func_0027054c();
extern "C" void call_02d_func_0027b524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("02d_func_0027b524");
extern "C" void engine_func_002d4fe0(u8* s);
extern "C" void script_vm_func_00266c58();
extern "C" void script_vm_func_002819f4();
extern "C" void script_vm_func_002667b0(u32 a0);
extern "C" void script_vm_func_002668cc(u8* p, s32 a1, u32 a2);
extern "C" void script_vm_func_00266704(u8* p);

// DECOMP_FUNC(0x002fb7a0, 428)
extern "C" u32 engine_func_002fb7a0() {
    u8* s = *reinterpret_cast<u8* const*>(0x00447060u);
    u8* const g = reinterpret_cast<u8*>(0x0049F91Cu);
    const u32 state = *reinterpret_cast<const u32*>(s + 0x18u);

    switch (state) {
    case 0u: {
        const u8* const cam = *reinterpret_cast<const u8* const*>(0x00447E88u);
        const u32 cx = *reinterpret_cast<const u32*>(cam + 0x1Cu);
        const u32 cy = *reinterpret_cast<const u32*>(cam + 0x20u);
        const u32 cz = *reinterpret_cast<const u32*>(cam + 0x24u);
        *reinterpret_cast<u32*>(s + 0x20u) = cx;
        *reinterpret_cast<u32*>(s + 0x24u) = cy;
        *reinterpret_cast<u32*>(s + 0x28u) = cz;
        *reinterpret_cast<u32*>(s + 0x2Cu) = cx;
        *reinterpret_cast<f32*>(s + 0x30u) = 800.0f;
        *reinterpret_cast<u32*>(s + 0x34u) = cz;
        *reinterpret_cast<f32*>(s + 0xDCu) = 0.0f;
        s[0xE0u] = 1u;
        *reinterpret_cast<u32*>(s + 0x48u) = 0x63u;
        *reinterpret_cast<u32*>(g + 0x04u) = 0x63u;
        script_vm_func_0027054c();
        const u32 a0 = *reinterpret_cast<const u32*>(s + 0x40u);
        const u32 a1 = *reinterpret_cast<const u32*>(s + 0x48u);
        if (a0 == 0x65u) {
            call_02d_func_0027b524(a0, a1, 0x65u, 10u);
        } else {
            call_02d_func_0027b524(a0, a1, 0u, 0u);
        }
        *reinterpret_cast<u32*>(s + 0x18u) = 1u;
        *reinterpret_cast<u32*>(s + 0x1Cu) = 0u;
        break;
    }
    case 1u: {
        engine_func_002d4fe0(s);
        const s32 t = *reinterpret_cast<const s32*>(s + 0x1Cu) + 1;
        *reinterpret_cast<s32*>(s + 0x1Cu) = t;
        const f32 y0 = *reinterpret_cast<const f32*>(s + 0x24u);
        const f32 y1 = *reinterpret_cast<const f32*>(s + 0x30u);
        const f32 inv30 = 0.033333335f;
        u8* const cam = *reinterpret_cast<u8* const*>(0x00447E88u);
        *reinterpret_cast<f32*>(cam + 0x20u) = y0 + ((y1 - y0) * static_cast<f32>(t)) * inv30;
        if (t >= 30) {
            g[0x18u] = 0u;
            g[0x22Au] = 1u;
            *reinterpret_cast<f32*>(s + 0xDCu) = 1.0f;
            s[0xE0u] = 1u;
            *reinterpret_cast<u32*>(s + 0x18u) = 2u;
        }
        break;
    }
    case 2u:
        engine_func_002d4fe0(s);
        break;
    case 5u: {
        *reinterpret_cast<f32*>(s + 0x90u) = 200.0f;
        script_vm_func_00266c58();
        s = *reinterpret_cast<u8* const*>(0x00447060u);
        s[0x0Bu] = 0u;
        *reinterpret_cast<u32*>(s + 0xECu) &= ~2u;
        script_vm_func_002819f4();
        script_vm_func_002667b0(*reinterpret_cast<const u32*>(s + 0x40u));
        const s32 v40 = *reinterpret_cast<const s32*>(s + 0x40u);
        script_vm_func_002668cc(s + 0xECu, v40 - 0x64, *reinterpret_cast<const u32*>(s + 0x48u));
        script_vm_func_00266704(s + 0xECu);
        g[0x18u] = 0u;
        g[0x22Au] = 1u;
        break;
    }
    default:
        break;
    }
    return 0u;
}

extern "C" void FrameTex_func_00280d30(u32 a0);
extern "C" void btlStage_func_003c8280(u8* self);
extern "C" u32 engine_func_00340790(u8* self, u16 id);
extern "C" void battle_func_003406d8(u8* self, f32 x, f32 y, f32 z);
extern "C" void battle_func_0034073c(u8* self, f32 x, f32 y, f32 z);
extern "C" s32 ui_func_0025bd6c(u32 a0, u32 a1, u32 a2);
extern "C" void PlaceWin_SetPos(s32 win, u32 a1, f32 x, f32 y, f32 z);
extern "C" void battle_func_003c7f18(u8* self, u32 a1, u32 a2);
extern "C" void script_vm_func_00275c2c();
extern "C" void script_vm_func_0024f15c(u8* self);
extern "C" void battle_func_00340588(u8* self);
extern "C" void battle_func_00340674(u8* self);

// DECOMP_FUNC(0x003c83f0, 428)
extern "C" u32 battle_func_003c83f0(u8* self, u32 active) {
    if (active == 0u || *reinterpret_cast<const u32*>(0x004398D0u + 4u) == 0u) {
        return 0u;
    }

    u32* const state_ptr = reinterpret_cast<u32*>(self + 0x80u);
    switch (*state_ptr) {
    case 1u:
        FrameTex_func_00280d30(0u);
        btlStage_func_003c8280(self);
        *state_ptr = 2u;
        break;
    case 2u: {
        const u16 id = *reinterpret_cast<const u16*>(self + 0xB4u);
        if (id != 0u && engine_func_00340790(self, id) != 0u) {
            battle_func_003406d8(
                self,
                *reinterpret_cast<const f32*>(self + 0x90u),
                *reinterpret_cast<const f32*>(self + 0x94u),
                *reinterpret_cast<const f32*>(self + 0x98u));
            const u8* const p = *reinterpret_cast<const u8* const*>(0x004342C8u);
            battle_func_0034073c(self, 0.0f, *reinterpret_cast<const f32*>(p + 0x5A0u), 0.0f);
            const s32 win = ui_func_0025bd6c(0u, 0x004017F0u, 0u);
            *reinterpret_cast<s16*>(self + 0x8Cu) = static_cast<s16>(win);
            if (win >= 0) {
                PlaceWin_SetPos(win, 0u, 0.5f, 0.5f, 0.5f);
            }
            battle_func_003c7f18(
                self,
                *reinterpret_cast<const u32*>(self + 0x08u),
                *reinterpret_cast<const u32*>(self + 0x0Cu));
            *state_ptr = 4u;
        }
        break;
    }
    case 3u:
        if (*reinterpret_cast<const u32*>(self + 0xA0u) != 0u) {
            *reinterpret_cast<u32*>(self + 0xA0u) = 0u;
        }
        script_vm_func_00275c2c();
        script_vm_func_0024f15c(self);
        *state_ptr = 0u;
        break;
    case 4u: {
        battle_func_003406d8(
            self,
            *reinterpret_cast<const f32*>(self + 0x90u),
            *reinterpret_cast<const f32*>(self + 0x94u),
            *reinterpret_cast<const f32*>(self + 0x98u));
        const u8* const p = *reinterpret_cast<const u8* const*>(0x004342C8u);
        battle_func_0034073c(self, 0.0f, *reinterpret_cast<const f32*>(p + 0x5A0u), 0.0f);
        battle_func_00340588(self);
        battle_func_00340674(self);
        break;
    }
    default:
        break;
    }

    u16* const cnt = reinterpret_cast<u16*>(self + 0x9Cu);
    if (*cnt < 0xFFFFu) {
        *cnt += 1u;
    }
    return 0u;
}

extern "C" u16 camp_func_002aa2b0(u32 a0, u32 a1);
extern "C" void camp_func_002aa268(u8* elem, u32 a1, u32 a2);
extern "C" void func_002ae2b4(u8* ptr);

// DECOMP_FUNC(0x002ae874, 436)
extern "C" void camp_func_002ae874() {
    u8* const s = *reinterpret_cast<u8* const*>(0x0043DA28u + 4u);
    for (u32 i = 0u; i < 6u; ++i) {
        camp_func_002bf030(s + 0x34u + i * 0x8Cu, 0u);
        const u8 op = s[0x494u + i * 4u];
        if (op == 0u) {
            continue;
        }
        u32 arg1 = 0x1Fu + i;
        if (op == 7u) {
            arg1 = 0x73u;
        } else if (op == 8u) {
            arg1 = 0x59u;
        } else if (op == 9u) {
            arg1 = 0x85u;
        } else if (op >= 10u && op <= 16u) {
            arg1 = (i < 2u) ? 0x73u : ((i < 4u) ? 0x85u : 0x8Cu);
        }
        *reinterpret_cast<u16*>(s + 0x4ACu + i * 2u) = camp_func_002aa2b0(0x12u, arg1);
    }

    for (u32 j = 0u; j < 2u; ++j) {
        u8* const elem = s + 0x37Cu + j * 0x8Cu;
        if (s[0x4C8u] == 1u) {
            camp_func_002bdac0(elem, 2u, 0u);
        } else {
            camp_func_002aa268(elem, 0u, 0u);
        }
    }

    *reinterpret_cast<u32*>(s + 0x4B8u) = 0u;
    *reinterpret_cast<u16*>(s + 0x4BCu) = 0u;
    func_002ae2b4(s + 0x4BEu);
    s[0x4C6u] = 1u;

    u8* const s2 = *reinterpret_cast<u8* const*>(0x0043DA28u + 4u);
    *reinterpret_cast<u32*>(s2 + 0x0Cu) = 0u;
    *reinterpret_cast<u32*>(s2 + 0x10u) = 1u;
}

// DECOMP_FUNC(0x0033d324, 440)
extern "C" void ui_func_0033d324(u8* self) {
    u32* const state_ptr = reinterpret_cast<u32*>(self + 0x390u);
    switch (*state_ptr) {
    case 0u: {
        f32* const f398 = reinterpret_cast<f32*>(self + 0x398u);
        const f32 v = *f398 + 1.0f;
        *f398 = v;
        if (v >= 2.0f) {
            *state_ptr = 1u;
        }
        break;
    }
    case 1u: {
        f32* const f398 = reinterpret_cast<f32*>(self + 0x398u);
        f32* const f39c = reinterpret_cast<f32*>(self + 0x39Cu);
        f32* const f3a0 = reinterpret_cast<f32*>(self + 0x3A0u);
        const f32 v0 = *f398 + 1.0f;
        const f32 v1 = *f39c + 1.0f;
        const f32 v2 = *f3a0 + 1.0f;
        *f398 = v0;
        *f39c = v1;
        *f3a0 = v2;
        u32 done = 0u;
        if (v0 >= 4.0f) {
            done += 1u;
            *f398 = 4.0f;
        }
        if (v1 >= 4.0f) {
            done += 1u;
            *f39c = 4.0f;
        }
        if (v2 >= 8.0f) {
            done += 1u;
            *f3a0 = 8.0f;
        }
        if (done == 3u) {
            *state_ptr = 2u;
        }
        break;
    }
    case 2u: {
        const s32 count = *reinterpret_cast<const s32*>(self + 0x2F4u);
        for (s32 i = 0; i < count; ++i) {
            u8* const elem = self + i * 0x54;
            const s32 n = *reinterpret_cast<const s32*>(elem + 0x2Cu);
            if (n == 0 || n == 1) {
                continue;
            }
            f32* const tm_ptr = reinterpret_cast<f32*>(elem + 0x34u);
            const f32 tm = *tm_ptr + 1.0f;
            *tm_ptr = tm;
            if (elem[0x38u] != 0u) {
                if (tm >= 20.0f) {
                    *tm_ptr = 0.0f;
                    elem[0x38u] = 0u;
                }
            } else {
                if (tm >= 4.0f) {
                    s32* const cur_ptr = reinterpret_cast<s32*>(elem + 0x30u);
                    *cur_ptr = (*cur_ptr + 1) % n;
                    *tm_ptr = 0.0f;
                    elem[0x38u] = 1u;
                }
            }
        }
        break;
    }
    case 3u: {
        f32* const f394 = reinterpret_cast<f32*>(self + 0x394u);
        const f32 v = *f394 + 1.0f;
        *f394 = v;
        if (v >= 4.0f) {
            *f394 = 4.0f;
            *state_ptr = 4u;
        }
        break;
    }
    default:
        break;
    }
}

extern "C" void ui_func_002940ac(u32 a0, f32 sx, f32 sy, f32 sz);
extern "C" void ui_func_00282f00(f32 x, f32 y, f32 z);
extern "C" void ui_func_00294054(u32 a0, const u8* p);
extern "C" void ui_func_0020fe84(u32 a0, u32 a1, f32 x, f32 y);

// DECOMP_FUNC(0x00254890, 468)
extern "C" void ui_func_00254890(u8* self, u32 op) {
    const f32 kStep = 0.0005f;
    switch (op) {
    case 0u: {
        f32* const scale = reinterpret_cast<f32*>(self + 0x18u);
        if (*scale < 0.03f) {
            *scale += kStep;
            *reinterpret_cast<s32*>(self + 0x28u) += 1;
        }
        const f32 s = *scale;
        ui_func_002940ac(*reinterpret_cast<const u32*>(self + 0x1Cu), s, s, s);
        const s32 cnt = *reinterpret_cast<const s32*>(self + 0x28u);
        const f32 y = (cnt > 0) ? (6.3f + static_cast<f32>(cnt) * 0.08f) : 6.3f;
        ui_func_00282f00(0.0f, y, 4.5f);
        break;
    }
    case 1u: {
        f32* const scale = reinterpret_cast<f32*>(self + 0x18u);
        if (*scale > 0.012f) {
            *scale -= kStep;
            *reinterpret_cast<s32*>(self + 0x28u) -= 1;
        }
        const f32 s = *scale;
        ui_func_002940ac(*reinterpret_cast<const u32*>(self + 0x1Cu), s, s, s);
        const s32 cnt = *reinterpret_cast<const s32*>(self + 0x28u);
        const f32 y = (cnt > 0) ? (6.3f + static_cast<f32>(cnt) * 0.08f) : 6.3f;
        ui_func_00282f00(0.0f, y, 4.5f);
        break;
    }
    case 2u: {
        f32* const ang = reinterpret_cast<f32*>(self + 0x10u);
        f32 a = *ang + 5.0f;
        if (a > 360.0f) {
            a -= 360.0f;
        }
        *ang = a;
        ui_func_00294054(*reinterpret_cast<const u32*>(self + 0x1Cu), self + 0x0Cu);
        break;
    }
    case 3u: {
        f32* const ang = reinterpret_cast<f32*>(self + 0x10u);
        f32 a = *ang - 5.0f;
        if (a < 0.0f) {
            a += 360.0f;
        }
        *ang = a;
        ui_func_00294054(*reinterpret_cast<const u32*>(self + 0x1Cu), self + 0x0Cu);
        break;
    }
    case 4u: {
        const u32* const tbl = reinterpret_cast<const u32*>(0x00402930u);
        const u32 idx = *reinterpret_cast<const u32*>(self + 0x24u);
        ui_func_0020fe84(*reinterpret_cast<const u32*>(self + 0x1Cu), tbl[idx], 0.0f, 0.0f);
        break;
    }
    default:
        break;
    }
}

extern "C" u32* engine_func_002c54f0(u32 a0, u32 a1, u32 a2, u32 size, u32 align);
extern "C" u32 AsdText_func_002bda1c(u32 a0);
extern "C" void AsdText_func_00296de0(u32 txt, u32 a1, u32 a2, u32 a3, u32 s0, const void* str);
extern "C" void AsdTMTexTable_func_002c4e28(u32 id);
extern "C" void engine_func_002c5ab8(u32 id, u32 a1);
extern "C" u32 camp_func_002c4c00(const char* name, u32 a1, u32 a2, u32 a3,
                                  void (*fn0)(), void (*fn1)(), void* self, u32 extra);
extern "C" void script_vm_func_00221214_proc() __asm__("script_vm_func_00221214");
extern "C" void script_vm_func_002ed584();
extern "C" void ui_func_002ed5d0();

// DECOMP_FUNC(0x002d7b48, 468)
extern "C" void CommonBg_func_002d7b48() {
    static const u8 kLabel0[] = {
        0x82u, 0x64u, 0x82u, 0x8Eu, 0x82u, 0x87u, 0x82u, 0x81u, 0x82u, 0x87u, 0x82u, 0x85u, 0x00u,
    };
    static const u8 kLabel1[] = {
        0x82u, 0x6Fu, 0x82u, 0x8Cu, 0x82u, 0x85u, 0x82u, 0x81u, 0x82u, 0x93u, 0x82u, 0x85u,
        0x81u, 0x40u, 0x82u, 0x94u, 0x82u, 0x8Fu, 0x82u, 0x95u, 0x82u, 0x83u, 0x82u, 0x88u,
        0x81u, 0x40u, 0x82u, 0x94u, 0x82u, 0x88u, 0x82u, 0x85u, 0x81u, 0x40u, 0x82u, 0x89u,
        0x82u, 0x83u, 0x82u, 0x8Fu, 0x82u, 0x8Eu, 0x81u, 0x44u, 0x00u,
    };

    u32* const self = engine_func_002c54f0(0x100u, 0x100u, 0u, 0x24u, 1u);
    for (u32 i = 0u; i < 9u; ++i) {
        self[i] = 0u;
    }

    u8* const g = reinterpret_cast<u8*>(0x0043DC20u);
    *reinterpret_cast<u32**>(g + 8u) = self;

    const u32 t0 = AsdText_func_002bda1c(0u);
    self[3] = t0;
    AsdText_func_00296de0(t0, 3u, 0xFFFFFFFFu, 0u, 0u, kLabel0);

    const u32 t1 = AsdText_func_002bda1c(0u);
    self[4] = t1;
    AsdText_func_00296de0(t1, 3u, 0xFFFFFFFFu, 0u, 0u, kLabel1);

    AsdTMTexTable_func_002c4e28(0x2Du);
    engine_func_002c5ab8(0x2Du, 0u);

    const u32 g4 = *reinterpret_cast<const u32*>(*reinterpret_cast<const u32* const*>(g + 4u));
    const u32 calc_proc = camp_func_002c4c00(
        "COMBG EVE CALC", 2u, 8u, 0u,
        &script_vm_func_00221214_proc, &script_vm_func_002ed584, self, g4);
    self[0] = calc_proc;

    camp_func_002c4c00(
        "COMBG DDRAW", 0xE7u, 8u, 0u,
        &ui_func_002ed5d0, nullptr, self, calc_proc);
}

// DECOMP_FUNC(0x002bc9d8, 472)
extern "C" void engine_func_002bc9d8(u32 op, u32* out) {
    volatile u8* const render_state = reinterpret_cast<volatile u8*>(0x004c6290);
    u32 ctx_addr = *reinterpret_cast<volatile u32*>(render_state + 0x9c);
    volatile u32* const ctx = reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(ctx_addr));

    switch (op) {
        case 0x200:
            *out = ctx[0x2c / 4];
            break;
        case 0x201: {
            u32 cmp_ctx = *reinterpret_cast<volatile u32*>(render_state + 0xa0);
            *out = (cmp_ctx == ctx_addr && render_state[0x11] != 0) ? 1u : 0u;
            break;
        }
        case 0x202: {
            u32 cursor = *reinterpret_cast<volatile u32*>(0x004652a0);
            u32 diff = cursor - ctx[0x04 / 4];
            ctx[0x0c / 4] = diff;
            *out = diff;
            break;
        }
        case 0x203:
            *out = ctx[0x20 / 4];
            break;
        case 0x204:
            *out = ctx[0x08 / 4];
            break;
        case 0x205:
            *out = ctx[0x1c / 4];
            break;
        case 0x206:
            *out = ctx[0x04 / 4];
            break;
        case 0x207:
            *out = (ctx != nullptr) ? ctx[0] : 0u;
            break;
        case 0x208:
            *out = *reinterpret_cast<volatile u32*>(0x004652a0);
            break;
        case 0x209:
            *out = ctx[0x10 / 4];
            break;
        case 0x20a:
            *out = ctx[0x28 / 4];
            break;
        case 0x20b:
            *out = ctx[0x18 / 4];
            break;
        case 0x20c: {
            s32 idx = static_cast<s32>(ctx[0x28 / 4]);
            s32 count = static_cast<s32>(ctx[0x20 / 4]);
            if (count <= idx) {
                return;
            }
            const u8* base = reinterpret_cast<const u8*>(static_cast<uintptr_t>(ctx[0x18 / 4]));
            u8 kind = base[idx * 28];
            if (kind < 5) {
                *out = 0x310u + kind;
            }
            break;
        }
        case 0x20d: {
            s32 count = static_cast<s32>(ctx[0x20 / 4]);
            s32 idx = static_cast<s32>(ctx[0x28 / 4]);
            if (count <= idx) {
                return;
            }
            const u8* base = reinterpret_cast<const u8*>(static_cast<uintptr_t>(ctx[0x18 / 4]));
            if (base[idx * 28] != 1) {
                return;
            }
            out[0] = *reinterpret_cast<const u32*>(base + idx * 28 + 4);
            s32 idx2 = static_cast<s32>(ctx[0x28 / 4]);
            const u8* base2 = reinterpret_cast<const u8*>(static_cast<uintptr_t>(ctx[0x18 / 4]));
            out[1] = *reinterpret_cast<const u32*>(base2 + idx2 * 28 + 8);
            break;
        }
        case 0x20e:
            reinterpret_cast<void (*)(u32, void*, u32)>(0x0013aa60)(0x00400058, out, 4);
            break;
        default:
            break;
    }
}

extern "C" u32 battle_func_002931cc(u32 id);
extern "C" const u8* camp_func_002ae818(u32 id);

// DECOMP_FUNC(0x0019d650, 508)
extern "C" s32 battle_func_0019d650(const u32* a, const u32* b) {
    u32 fa = battle_func_002931cc(*a);
    u32 fb = battle_func_002931cc(*b);
    s32 res = 0;
    if ((fa & ~fb) != 0) {
        res = -1;
    }
    if ((fb & ~fa) != 0) {
        res = 1;
    }
    if (res != 0) {
        return res;
    }
    const u8* oa = camp_func_002ae818(*a);
    const u8* ob = camp_func_002ae818(*b);
    u16 va = *reinterpret_cast<const u16*>(oa + 0x24);
    u16 vb = *reinterpret_cast<const u16*>(ob + 0x24);
    return static_cast<s32>(va) - static_cast<s32>(vb);
}

extern "C" u32 shop_func_002ae650(u32 arg0);

// DECOMP_FUNC(0x002be548, 508)
extern "C" void script_vm_func_002be548(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 msg = 0;
    u32 matched = 0;
    u32 col = arg1;
    u32 kind = shop_func_002ae650(arg0);

    auto check_slot = [&](u32 offset) {
        const u16* slots = reinterpret_cast<const u16* (*)()>(0x002b66ec)();
        if (slots[offset / 2] == static_cast<u16>(arg0)) {
            matched = 1;
        }
    };

    switch (kind) {
        case 0: {
            const u8* p = reinterpret_cast<const u8* (*)(u32)>(0x002ae4c4)(arg0);
            u8 flag = p[0x53];
            if (flag == 0) {
                msg = 0x3ff;
            } else {
                msg = reinterpret_cast<u32 (*)(u32)>(0x002ae54c)(flag);
            }
            break;
        }
        case 1: {
            const u8* p = reinterpret_cast<const u8* (*)(u32)>(0x002b4854)(arg0);
            msg = reinterpret_cast<u32 (*)(u32)>(0x002ae54c)(p[0x6c]);
            break;
        }
        case 2:
            msg = 0x3f7;
            if (arg4 != 0) {
                check_slot(0x0);
            }
            break;
        case 3:
            msg = 0x3f8;
            if (arg4 != 0) {
                check_slot(0x2);
            }
            break;
        case 4:
            msg = 0x3fa;
            if (arg4 != 0) {
                check_slot(0x6);
            }
            break;
        case 5:
            msg = 0x3fb;
            if (arg4 != 0) {
                check_slot(0x8);
            }
            break;
        case 6:
            msg = 0x3fc;
            if (arg4 != 0) {
                check_slot(0xa);
            }
            break;
        case 7:
            msg = 0x3fd;
            if (arg4 != 0) {
                check_slot(0xc);
            }
            break;
        case 8:
            msg = 0x3f9;
            if (arg4 != 0) {
                check_slot(0x4);
            }
            break;
        case 9:
        case 10:
            msg = 0x3fe;
            break;
        default:
            break;
    }

    reinterpret_cast<void (*)(u32, u32, u32, u32, u32, u32)>(0x002aec80)(
        2, 0x13, msg, col, arg2, arg3);
    if (matched != 0) {
        reinterpret_cast<void (*)(u32, u32, u32, u32, u32, u32)>(0x002bf460)(
            2, 0x13, 0x417, arg1, arg2, arg3 + 1);
    }
}

extern "C" u32 script_vm_func_002c5e2c(const char* path);
extern "C" u32 battle_func_001d1b34();

// DECOMP_FUNC(0x001f4b68, 516)
extern "C" u32 script_vm_func_001f4b68() {
    volatile u32* const table = reinterpret_cast<volatile u32*>(0x00435d90);
    static const char* const kPaths[9] = {
        "battle/Legion/LegionMsg.mbm",
        "battle/Legion/LegionMsgTable.tbb",
        "battle/Legion/LegionScr.bf",
        "battle/Common/common.mbm",
        "battle/talk/TalkSystem.mbm",
        "battle/talk/TalkBaseData.tbb",
        "battle/Systematic.tbb",
        "event/quest/SubQuestGuest.mbm",
        "battle/BossDeadTable.tbb",
    };
    for (u32 i = 0; i < 9; ++i) {
        table[3 + i] = script_vm_func_002c5e2c(kPaths[i]);
    }
    u32 val = battle_func_001d1b34();
    return reinterpret_cast<u32 (*)(u32)>(0x002060cc)(val);
}

extern "C" void ui_func_00250fc4(u16 item_id, s32 count);
extern "C" const u8* camp_func_002b4854(u16 item_id);
extern "C" const u8* engine_func_002b47cc(u16 item_id);
extern "C" const u8* camp_func_0022e58c(u16 item_id);
extern "C" void script_vm_func_00295cbc(u16 item_id, s32 count);
extern "C" s32 camp_func_00297688();
extern "C" void shop_func_00295ea8(s32 delta);
extern "C" void camp_func_0029c0fc(u32 msg_id, u32 amount);

// DECOMP_FUNC(0x0023088c, 516)
extern "C" void shop_func_0023088c(const u16* item, s32 count, s32 pay_flag) {
    u16 id = item[0];
    if (id == 0) {
        return;
    }

    constexpr s32 kFallbackPrice = 99999999;
    s32 delta = 0;

    if (count < 0) {
        s32 qty = -count;
        ui_func_00250fc4(id, qty);
        if (pay_flag == 0) {
            return;
        }
        u16 id2 = item[0];
        s32 unit_price = 0;
        u32 kind = shop_func_002ae650(id2);
        if (kind == 1) {
            const u8* p = camp_func_002b4854(id2);
            unit_price = p ? *reinterpret_cast<const s32*>(p + 0x7c) : kFallbackPrice;
        } else if (kind >= 2 && kind <= 8) {
            const u8* p = engine_func_002b47cc(id2);
            unit_price = p ? *reinterpret_cast<const s32*>(p + 0xa0) : kFallbackPrice;
        } else if (kind == 10) {
            const u8* p = camp_func_0022e58c(id2);
            unit_price = p ? *reinterpret_cast<const s32*>(p + 0x2c) : kFallbackPrice;
        }
        u16 flags = item[1];
        if ((flags & 2) != 0) {
            s32 pct = static_cast<s32>((flags >> 2) & 0xff);
            unit_price = (pct * unit_price) / 100;
        }
        delta = unit_price * qty;
    } else {
        script_vm_func_00295cbc(id, count);
        if (pay_flag == 0) {
            return;
        }
        u16 id2 = item[0];
        s32 unit_price = 0;
        u32 kind = shop_func_002ae650(id2);
        if (kind == 1) {
            const u8* p = camp_func_002b4854(id2);
            unit_price = p ? *reinterpret_cast<const s32*>(p + 0x78) : kFallbackPrice;
        } else if (kind >= 2 && kind <= 8) {
            const u8* p = engine_func_002b47cc(id2);
            unit_price = p ? *reinterpret_cast<const s32*>(p + 0x9c) : kFallbackPrice;
        }
        u16 flags = item[1];
        if ((flags & 2) != 0) {
            s32 pct = static_cast<s32>((flags >> 2) & 0xff);
            unit_price = (pct * unit_price) / 100;
        }
        if (camp_func_00297688() == 2) {
            unit_price *= 3;
        }
        delta = (-unit_price) * count;
    }

    shop_func_00295ea8(delta);
    if (delta < 0) {
        camp_func_0029c0fc(0x1e, static_cast<u32>(-delta));
    } else {
        camp_func_0029c0fc(0x1f, static_cast<u32>(delta));
    }
}

extern "C" u32 engine_func_002bf85c(u32 handle);
extern "C" u32 engine_func_00141940(u32 handle, u32 key);
extern "C" u32 engine_func_0013071c(u8* obj, u32 key, u32 arg2, u32 arg3, u32 arg4);
extern "C" u32 engine_func_00140318(u8* obj, u32 key, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern "C" u32 engine_func_0014056c(u8* obj, u32 key, u32 arg2, u32 arg3, u32 arg4);
extern "C" u32 engine_func_002aca0c(u32 handle, u32 key);
extern "C" u32 engine_func_002ac8e4(u8* obj, u32 sub, u32 arg2, u32 arg4, u32 arg5);
extern "C" u32 engine_func_00130800(u8* obj, u32 ok, u32 arg2, u32 arg4);
extern "C" u32 engine_func_0013056c(u8* obj, u32 key, u32 arg2, u32 arg3, u32 arg4);

// DECOMP_FUNC(0x002af648, 524)
extern "C" u32 engine_func_002af648(u8* obj, u32 key, u32 arg2, u32 arg3, u32 arg4) {
    u32 handle = *reinterpret_cast<const u32*>(obj + 4);
    if (handle == 0 || engine_func_002bf85c(handle) == 0 || key == 0xffffffffu || arg2 == 0) {
        return 0;
    }

    u16* cnt_ptr = reinterpret_cast<u16*>(obj + 0x208);
    *cnt_ptr = static_cast<u16>(*cnt_ptr + 1);

    u32 ret = 0;
    if (obj[0x20a] == 0) {
        switch (key >> 24) {
            case 1: {
                u32 kind = engine_func_00141940(handle, key);
                if (kind == 1) {
                    ret = engine_func_0013071c(obj, key, arg2, arg3, arg4);
                } else if (kind == 3) {
                    ret = engine_func_00140318(obj, key, arg2, arg3, arg4, 0xffffffffu);
                }
                break;
            }
            case 2:
                ret = engine_func_0013056c(obj, key, arg2, arg3, arg4);
                break;
            case 3:
                ret = engine_func_0014056c(obj, key, arg2, arg3, arg4);
                break;
            case 5:
                if ((arg3 & 8) != 0) {
                    u32 sub = engine_func_002aca0c(handle, key);
                    ret = (engine_func_002ac8e4(obj, sub, arg2, arg4, 1) != 0) ? 1u : 0u;
                } else {
                    ret = 1u;
                }
                break;
            case 6: {
                u32 sub = engine_func_002aca0c(handle, key);
                u32 ok = engine_func_002ac8e4(obj, sub, arg2, arg4, 1);
                if (ok != 0) {
                    ret = engine_func_00130800(obj, ok, arg2, arg4);
                }
                break;
            }
            default:
                break;
        }
    }

    u16 next_cnt = static_cast<u16>(*cnt_ptr - 1);
    *cnt_ptr = next_cnt;
    if (next_cnt == 0) {
        obj[0x20a] = 0;
    }
    return ret;
}

extern "C" u32 ui_func_002bffbc(u32 btn);
extern "C" u32 ui_func_002b902c(u32 btn);
extern "C" void engine_func_00287590(u32 id);
extern "C" void script_vm_func_0029117c(u32 id);
extern "C" void camp_func_002a0640(u32 id, u32 a1, u32 a2);
extern "C" void script_vm_func_0029c650(u32 id);
extern "C" void engine_func_0018ae60(u32 id, u32 a1, u32 a2);
extern "C" void script_vm_func_00262bcc(u32 id, u32 a1);
extern "C" void battle_func_002c45b8(u32 ctx, u32 a1);

// DECOMP_FUNC(0x001e9518, 528)
extern "C" s32 ui_func_001e9518() {
    volatile u32* const* const state_ptr = reinterpret_cast<volatile u32* const*>(0x0044e110);
    volatile u32* state = *state_ptr;
    if (state[2] != 0x63 && ui_func_002bffbc(2) != 0) {
        state[2] = 0x63;
    }

    switch (state[2]) {
        case 0:
            state[2] = 1;
            state[3] = 0;
            return 0;
        case 0x63:
            battle_func_002c45b8((*state_ptr)[0], 0);
            return -1;
        case 1: {
            if (ui_func_002b902c(4) != 0) {
                s32 next = static_cast<s32>(state[4]) - 1;
                if (next > 9) {
                    state[4] = 0;
                } else if (next < 0) {
                    state[4] = 9;
                } else {
                    state[4] = static_cast<u32>(next);
                }
            }
            if (ui_func_002b902c(3) != 0) {
                s32 next = static_cast<s32>(state[4]) + 1;
                if (next > 9) {
                    state[4] = 0;
                } else if (next < 0) {
                    state[4] = 9;
                } else {
                    state[4] = static_cast<u32>(next);
                }
            }
            if (ui_func_002bffbc(0) != 0) {
                switch (state[4]) {
                    case 0:
                        engine_func_00287590(0x01000010);
                        break;
                    case 1:
                        script_vm_func_0029117c(0x1e);
                        break;
                    case 2:
                        camp_func_002a0640(0x01000004, 0, 0x3c);
                        break;
                    case 3:
                        camp_func_002a0640(0x01000007, 0, 0x3c);
                        break;
                    case 4:
                        script_vm_func_0029c650(0xf);
                        break;
                    case 5:
                        engine_func_0018ae60(0x01000009, 0, 0x3c);
                        break;
                    case 6:
                        engine_func_0018ae60(0x01000006, 0, 0x3c);
                        break;
                    case 7:
                        script_vm_func_00262bcc(0x01000010, 0xf);
                        break;
                    case 8:
                        script_vm_func_00262bcc(0x01000004, 0xf);
                        break;
                    case 9:
                        script_vm_func_00262bcc(0x01000009, 0xf);
                        break;
                    default:
                        break;
                }
            } else {
                ui_func_002bffbc(1);
            }
            return 0;
        }
        default:
            return 0;
    }
}

extern "C" u32 script_vm_func_002bffac();
extern "C" void func_00250aac(u32 val, char* out);
extern "C" void ui_func_002be7fc(char* dst, const char* fmt, ...);
extern "C" const char* script_vm_func_002bd1b0(u32 id, u32 a1);
extern "C" void engine_func_00253538(const char* s);
extern "C" void script_vm_func_0027e9e4(u32 a0, u32 a1);
extern "C" u32 script_vm_func_002bff9c();
extern "C" void script_vm_func_002bfdfc(u32 a0, u32 msg_id, u32 a2, u32 a3, float f0, float f1);

// DECOMP_FUNC(0x002e8558, 532)
extern "C" void script_vm_func_002e8558(u32 arg0, u32 arg1, u32 arg2) {
    static const u8 kFmt1[] = {
        0x25, 0x73, 0x81, 0x40, 0x82, 0x94, 0x82, 0x99, 0x82, 0x90, 0x82, 0x85,
        0x81, 0x69, 0x82, 0x93, 0x81, 0x6a, 0x81, 0x40, 0x82, 0x8f, 0x82, 0x86,
        0x81, 0x40, 0x82, 0x84, 0x82, 0x85, 0x82, 0x8d, 0x82, 0x8f, 0x82, 0x8e,
        0x81, 0x40, 0x82, 0x92, 0x82, 0x85, 0x82, 0x8d, 0x82, 0x81, 0x82, 0x89,
        0x82, 0x8e, 0x82, 0x89, 0x82, 0x8e, 0x82, 0x87, 0x81, 0x44, 0x00,
    };
    static const u8 kFmt2[] = {
        0x25, 0x73, 0x81, 0x46, 0x81, 0x40, 0x25, 0x73, 0x81, 0x40, 0x82, 0x71,
        0x82, 0x85, 0x82, 0x8d, 0x82, 0x81, 0x82, 0x89, 0x82, 0x8e, 0x82, 0x89,
        0x82, 0x8e, 0x82, 0x87, 0x00,
    };

    volatile u8* const g = *reinterpret_cast<volatile u8* const*>(0x00447a78);
    u32 ret_ffac = script_vm_func_002bffac();
    g[0x18] = 1;
    *reinterpret_cast<volatile u32*>(g + 0x1c) = 0;
    u32 a3 = ret_ffac | 4u;

    char buf1[0x80];
    char buf2[8];
    u32 msg_id = 0;

    switch (arg0) {
        case 6:
        case 10:
            g[0x18] = 0;
            return;
        case 7:
            func_00250aac(arg2, buf2);
            ui_func_002be7fc(buf1, reinterpret_cast<const char*>(kFmt1), buf2);
            msg_id = 0x00061abf;
            break;
        case 8:
        case 9:
        case 11: {
            func_00250aac(arg2, buf2);
            const char* name = script_vm_func_002bd1b0(script_vm_func_002bd25c(static_cast<u16>(arg1)), 0);
            ui_func_002be7fc(buf1, reinterpret_cast<const char*>(kFmt2), name, buf2);
            break;
        }
        default:
            break;
    }

    engine_func_00253538(buf1);
    script_vm_func_0027e9e4(0, 1);

    if (msg_id == 0) {
        if (arg2 == 0) {
            return;
        }
        switch (arg2) {
            case 1: msg_id = 0x0007a8f0; break;
            case 2: msg_id = 0x0007a8f1; break;
            case 3: msg_id = 0x0007a8f2; break;
            case 4: msg_id = 0x0007a8f3; break;
            case 5: msg_id = 0x0007a8f4; break;
            case 10: msg_id = 0x0007a8f5; break;
            case 15: msg_id = 0x0007a8f6; break;
            case 20: msg_id = 0x0007a8f7; break;
            default: msg_id = 0x0007a8f8; break;
        }
    }

    u32 v2 = script_vm_func_002bff9c();
    union { u32 u; float f; } scale = { 0x3f34fdf4u };
    script_vm_func_002bfdfc(1, msg_id, v2, a3, scale.f, scale.f);
}

extern "C" const u16* script_vm_func_002b66ec();
extern "C" s32 battle_func_0028ec78(s32 id);
extern "C" void camp_func_0029fae8(u8* list, s32 count, u32 a2, u32 a3, u32 s0, u32 s1);
extern "C" void camp_func_002831f0(u32 slot);
extern "C" void camp_func_0029edfc(u8* list, s32 idx);
extern "C" void script_vm_func_00293a74(u8* list);

// DECOMP_FUNC(0x0029a03c, 544)
extern "C" void engine_func_0029a03c(u32 slot) {
    u8* base = *reinterpret_cast<u8**>(0x0043da90);
    if (base[0x33] != 0 || slot < 0x11 || slot > 0x17) {
        return;
    }

    struct SlotCfg {
        u16 arr_off;
        u16 list_off;
        s16 min_id;
        s16 max_id;
    };
    static const SlotCfg kSlots[7] = {
        { 0x1e7c, 0x02a4, 0x003d, 0x00b4 },
        { 0x1f6c, 0x0308, 0x00b5, 0x012c },
        { 0x205c, 0x036c, 0x030d, 0x033e },
        { 0x20c0, 0x03d0, 0x012d, 0x01a4 },
        { 0x21b0, 0x0434, 0x01a5, 0x021c },
        { 0x22a0, 0x0498, 0x021d, 0x0294 },
        { 0x2390, 0x04fc, 0x0295, 0x030c },
    };

    u32 idx = slot - 0x11;
    const SlotCfg& cfg = kSlots[idx];
    u16 equip = script_vm_func_002b66ec()[idx];
    u16* arr = reinterpret_cast<u16*>(base + cfg.arr_off);
    u8* list = base + cfg.list_off;

    s32 count = 0;
    for (s32 id = cfg.min_id; id <= cfg.max_id; ++id) {
        if (battle_func_0028ec78(id) != 0) {
            arr[count++] = static_cast<u16>(id);
        }
    }

    camp_func_0029fae8(list, count, 9, 1, 1, 0);
    camp_func_002831f0(slot);

    s32 sel = 0;
    for (s32 i = 0; i < count + 1; ++i) {
        if (arr[i] == equip) {
            sel = i;
        }
    }

    camp_func_0029edfc(list, sel);
    script_vm_func_00293a74(list);
}

extern "C" void script_vm_func_002920e4(u32 id, float x, float y, float z);
extern "C" void engine_func_002533fc(u8* entry);

// DECOMP_FUNC(0x002c8804, 548)
extern "C" void script_vm_func_002c8804() {
    u8* const g44 = *reinterpret_cast<u8* const*>(0x00447a78);
    u8* const g49 = reinterpret_cast<u8*>(0x0049f91c);
    u8* const entry1 = g44 + 0xcc70;
    u8* const entry2 = g44 + 0xcc94;

    if (g49[0x22d] != 0) {
        if (static_cast<s8>(entry1[1]) == 0 && g49[0x18] == 0 && g44[0xcce0] == 0) {
            const float* pos = reinterpret_cast<const float*>(g49 + 0x230);
            script_vm_func_002920e4(0x010001ff, pos[0], pos[1], pos[2]);
        }
        entry1[1] = 1;
        entry1[2] = 1;
        const u32* src = reinterpret_cast<const u32*>(g49 + 0x230);
        u32* dst = reinterpret_cast<u32*>(entry1 + 0x0c);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        *reinterpret_cast<float*>(entry1 + 0x10) =
            *reinterpret_cast<const float*>(g49 + 0x234) + 200.0f;
        *reinterpret_cast<u32*>(entry1 + 0x18) = *reinterpret_cast<const u32*>(g49 + 0x23c);

        static const u8 kModeMap[18] = {
            0, 0, 3, 6, 7, 8, 0, 0, 0, 0, 1, 2, 1, 2, 4, 5, 4, 5,
        };
        u32 mode = *reinterpret_cast<const u32*>(g49 + 0x240);
        *reinterpret_cast<u32*>(entry1 + 0x1c) = (mode < 18) ? kModeMap[mode] : 0u;
    } else if (static_cast<s8>(entry1[1]) != 0) {
        entry1[1] = 0;
        entry1[2] = 1;
    }

    engine_func_002533fc(entry1);

    s32 v38 = *reinterpret_cast<const s32*>(g49 + 0x38);
    bool active = (v38 == 5 || v38 == 0x19 || v38 == 0x1a || v38 == 0x1f ||
                   v38 == 0x20 || v38 == 0x21 || v38 == 0x23 || v38 == 0x24);
    if (active && g49[0x18] == 0) {
        entry2[1] = 1;
        entry2[2] = 1;
        *reinterpret_cast<u32*>(entry2 + 0x0c) = *reinterpret_cast<const u32*>(g49 + 0x84);
        *reinterpret_cast<float*>(entry2 + 0x10) =
            *reinterpret_cast<const float*>(g49 + 0x88) + 10.0f;
        *reinterpret_cast<u32*>(entry2 + 0x14) = *reinterpret_cast<const u32*>(g49 + 0x8c);
        *reinterpret_cast<u32*>(entry2 + 0x18) = *reinterpret_cast<const u32*>(g49 + 0xa0);
    } else if (entry2[1] != 0) {
        entry2[1] = 0;
        entry2[2] = 1;
    }

    engine_func_002533fc(entry2);
}

extern "C" u32 script_vm_func_00291018(u32 bf, const char* name);
extern "C" void script_vm_func_002b8b78(u32 id);
extern "C" u32 camp_func_002c1830(u32 a0, u32 a1);
extern "C" u32 camp_func_0029f0cc();
extern "C" void script_vm_func_00289984();
extern "C" u32 script_vm_func_00292e94();
extern "C" u32 script_vm_func_0022ebbc();
extern "C" void script_vm_func_0029c660(u32 a0, u32 a1, u32 a2);
extern "C" u32 ui_func_00282d98();
extern "C" void camp_func_0029cee4(u32 a0);

// DECOMP_FUNC(0x003a334c, 548)
extern "C" void script_vm_func_003a334c(u32* obj) {
    switch (obj[2]) {
        case 0: {
            u32 entry = script_vm_func_00291018(obj[0x160 / 4], "shop_exit");
            script_vm_func_002971e4(reinterpret_cast<u8*>(static_cast<uintptr_t>(obj[0x168 / 4])), entry);
            script_vm_func_002b8b78(0x9e);
            obj[2] = 1;
            break;
        }
        case 1:
            if (script_vm_func_0019dfbc(reinterpret_cast<u8*>(static_cast<uintptr_t>(obj[0x168 / 4]))) == 2) {
                if (script_vm_func_00292e94() != 0 &&
                    script_vm_func_00292e94() <= script_vm_func_0022ebbc()) {
                    obj[2] = 2;
                } else {
                    obj[2] = 5;
                }
            } else if (camp_func_002c1830(1, 1) != 0 && camp_func_0029f0cc() != 0) {
                script_vm_func_00289984();
            }
            break;
        case 2:
            script_vm_func_00297704(static_cast<u32>(reinterpret_cast<uintptr_t>("battle/Result.bf")), &obj[0x370 / 4], 0);
            script_vm_func_00297704(static_cast<u32>(reinterpret_cast<uintptr_t>("battle/ResultMsg.mbm")), &obj[0x374 / 4], 0);
            obj[2] = 3;
            break;
        case 3: {
            u32 bf = obj[0x370 / 4];
            if (bf == 0) {
                return;
            }
            u32 mbm = obj[0x374 / 4];
            if (mbm == 0) {
                return;
            }
            u8* proc = scrScriptProcess_func_002972f8(bf, mbm);
            obj[0x378 / 4] = static_cast<u32>(reinterpret_cast<uintptr_t>(proc));
            *reinterpret_cast<u32*>(proc + 0x108) = 2;
            u32 entry = script_vm_func_00291018(obj[0x370 / 4], "ProcCharonRequestSecond");
            script_vm_func_002971e4(proc, entry);
            obj[2] = 4;
            break;
        }
        case 4:
            if (script_vm_func_0019dfbc(reinterpret_cast<u8*>(static_cast<uintptr_t>(obj[0x378 / 4]))) == 2) {
                obj[2] = 5;
            }
            break;
        case 5:
            script_vm_func_0029c660(0, 0xa, 0xff);
            script_vm_func_0029c660(1, 0xa, 0xff);
            obj[2] = 6;
            break;
        case 6:
            if (ui_func_00282d98() == 0) {
                camp_func_0029cee4(1);
                obj[1] = 0x12;
                obj[2] = 0;
            }
            break;
        default:
            break;
    }
}

extern "C" void engine_func_003db484(u32 ctx, u32 path_addr);
extern "C" u32 script_vm_func_00247084(u32 ctx);
extern "C" s32 script_vm_func_003359f4(u32* obj);
extern "C" u32 ui_func_002c0b94();
extern "C" s32 nn_sdk_func_0023f2f0(u32* obj);
extern "C" u32 battle_func_002bf41c(u32 handle);
extern "C" s32 camp_func_0023f1d0(u32* obj);
extern "C" void script_vm_func_00291be8();
extern "C" void script_vm_func_00291a5c();
extern "C" u32 script_vm_func_00293c98();
extern "C" s32 engine_func_0023eec0(u32* obj);

// DECOMP_FUNC(0x00335b84, 560)
extern "C" s32 script_vm_func_00335b84(u32* obj) {
    volatile u32* const global_ctx = reinterpret_cast<volatile u32*>(0x00435d18);
    switch (obj[0]) {
        case 0:
            engine_func_003db484(*global_ctx, 0x00400a54u);
            obj[0] = 1;
            if (script_vm_func_00247084(*global_ctx) == 0) {
                return 0;
            }
            obj[2] = 0;
            obj[0] = 2;
            return script_vm_func_003359f4(obj);
        case 1:
            if (script_vm_func_00247084(*global_ctx) == 0) {
                return 0;
            }
            obj[2] = 0;
            obj[0] = 2;
            return script_vm_func_003359f4(obj);
        case 2:
            return script_vm_func_003359f4(obj);
        case 3: {
            u32 bit = obj[1] & 1u;
            script_vm_func_00297704(bit ? 0x00400a34u : 0x00400a18u, &obj[3], 0);
            script_vm_func_00297704(bit ? 0x004009f8u : 0x004009d8u, &obj[5], 0);
            u8* bp = reinterpret_cast<u8*>(static_cast<uintptr_t>(ui_func_002c0b94() - 0xfffdb4d7u));
            if (*bp < 0xffu) {
                *bp = static_cast<u8>(*bp + 1u);
            }
            obj[0] = 4;
            return nn_sdk_func_0023f2f0(obj);
        }
        case 4:
            return nn_sdk_func_0023f2f0(obj);
        case 5:
            if (battle_func_002bf41c(obj[6]) != 0) {
                return 0;
            }
            obj[0] = 6;
            return camp_func_0023f1d0(obj);
        case 6:
            return camp_func_0023f1d0(obj);
        case 7: {
            if (script_vm_func_0019dfbc(reinterpret_cast<u8*>(static_cast<uintptr_t>(obj[4]))) != 2) {
                return 0;
            }
            script_vm_func_00291be8();
            script_vm_func_00291a5c();
            u32 base = script_vm_func_00293c98();
            if ((obj[1] & 1u) == 0 && *reinterpret_cast<const u32*>(static_cast<uintptr_t>(base + 0x4978u)) != 1u) {
                obj[0] = 8;
                return engine_func_0023eec0(obj);
            }
            *reinterpret_cast<u32*>(static_cast<uintptr_t>(base + 0x4978u)) = 1u;
            obj[0] = 9;
            return -1;
        }
        case 8:
            return engine_func_0023eec0(obj);
        case 9:
            return -1;
        default:
            return 0;
    }
}

extern "C" void engine_func_003950f8(u32 a1, u16* out);
extern "C" u32 camp_func_002992d8(u32 cur, u32 cand);

// DECOMP_FUNC(0x00253fa0, 564)
extern "C" void camp_func_00253fa0(u16* out, u32 arg1) {
    for (s32 i = 0; i < 18; ++i) {
        out[i] = 0x64;
    }
    engine_func_003950f8(arg1, out);
    u32 top6 = out[6] >> 10;
    if (top6 != 2 && top6 != 3) {
        out[6] = static_cast<u16>((out[6] & 0x03ffu) | 0x0400u);
    }

    const u16* eq = reinterpret_cast<const u16*>(script_vm_func_002b66ec()) + (0x34 / 2);
    u16 eq_copy[8];
    for (s32 i = 0; i < 8; ++i) {
        eq_copy[i] = eq[i];
    }

    for (s32 elem = 0; elem < 18; ++elem) {
        u32 cur = 0;
        for (s32 slot = 0; slot < 8; ++slot) {
            u16 id = eq_copy[slot];
            if (id == 0) {
                continue;
            }
            const u8* item = camp_func_002840b8(id);
            if (item == nullptr) {
                continue;
            }
            u32 v = *reinterpret_cast<const u32*>(item + 0x38);
            if (((v >> 6) & 0x1fu) != 5u) {
                continue;
            }
            if ((v & 0x000f0000u) != 0) {
                if (static_cast<s32>((v >> 11) & 0x1fu) != elem) {
                    continue;
                }
                u32 cand = 0;
                switch ((v >> 16) & 0xfu) {
                    case 1: cand = 5; break;
                    case 2: cand = 1; break;
                    case 3: cand = 3; break;
                    case 4: cand = 4; break;
                    default: cand = 0; break;
                }
                if (camp_func_002992d8(cur, cand) != 0) {
                    cur = cand;
                }
            } else {
                u32 mask = 0;
                switch (elem) {
                    case 6:
                    case 7:  mask = 0x00100000u; break;
                    case 11: mask = 0x01000000u; break;
                    case 12: mask = 0x02000000u; break;
                    case 13: mask = 0x04000000u; break;
                    case 14: mask = 0x08000000u; break;
                    case 15: mask = 0x10000000u; break;
                    case 16: mask = 0x20000000u; break;
                    default: break;
                }
                if ((v & mask) != 0) {
                    cur = 1;
                    break;
                }
            }
        }
        if (camp_func_002992d8(out[elem] >> 10, cur) != 0) {
            out[elem] = static_cast<u16>((out[elem] & 0x03ffu) | ((cur << 10) & 0xfc00u));
        }
    }
}

extern "C" const u32* script_vm_func_0027eb98(u32 ctx);

// DECOMP_FUNC(0x0022a824, 568)
extern "C" float ui_func_0022a824(u32 stat_kind, float actor_idx_f) {
    auto get_actor = [](s32 idx) -> const u8* {
        return static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), static_cast<u32>(idx)));
    };
    s32 actor_idx = static_cast<s32>(actor_idx_f);
    const u8* actor = get_actor(actor_idx);
    s32 buff = (actor != nullptr) ? *reinterpret_cast<const s16*>(actor + stat_kind * 2 + 0x72) : 0;
    s32 neg_buff = -buff;

    const u8* actor2 = get_actor(actor_idx);
    const float* tbl1 = reinterpret_cast<const float*>(0x00439a94);
    const float* tbl2 = reinterpret_cast<const float*>(0x00439ab0);
    float mul = 1.0f;

    switch (stat_kind) {
        case 7:
        case 8: {
            u16 f = *reinterpret_cast<const u16*>(actor2 + 0x1c6);
            mul = ((f & 0x10u) != 0) ? tbl1[6] : tbl1[buff + 3];
            break;
        }
        case 9: {
            mul = tbl2[neg_buff + 3];
            const u8* actor3 = get_actor(actor_idx);
            s32 extra = (actor3 != nullptr) ? *reinterpret_cast<const s16*>(actor3 + 0x8a) : 0;
            mul = tbl2[3 - extra] * mul;
            break;
        }
        case 10:
            mul = tbl1[neg_buff + 3];
            break;
        case 11: {
            mul = tbl2[buff + 3];
            const u8* actor3 = get_actor(actor_idx);
            s32 extra = (actor3 != nullptr) ? *reinterpret_cast<const s16*>(actor3 + 0x8a) : 0;
            mul = tbl2[extra + 3] * mul;
            break;
        }
        default:
            break;
    }

    const u32* flags_ptr = script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427c));
    if ((*flags_ptr & 0x200u) == 0) {
        if (stat_kind == 8) {
            const u8* a = get_actor(actor_idx);
            if (a != nullptr && *reinterpret_cast<const s16*>(a + 0x90) > 0) {
                mul *= 2.5f;
            }
            a = get_actor(actor_idx);
            if (a != nullptr && *reinterpret_cast<const s16*>(a + 0x8c) > 0) {
                mul *= 1.25f;
            }
            a = get_actor(actor_idx);
            if (a != nullptr && *reinterpret_cast<const s16*>(a + 0x94) > 0) {
                mul *= 3.0f;
            }
        } else if (stat_kind == 7) {
            const u8* a = get_actor(actor_idx);
            if (a != nullptr && *reinterpret_cast<const s16*>(a + 0x8e) > 0) {
                mul *= 2.5f;
            }
            a = get_actor(actor_idx);
            if (a != nullptr && *reinterpret_cast<const s16*>(a + 0x92) > 0) {
                mul *= 3.0f;
            }
        }
    }
    return mul;
}

extern "C" u32 script_vm_func_00290694();
extern "C" u32 script_vm_func_00287afc();
extern "C" void engine_func_0022b430(u8* obj, s32 map_id, s32 a2);
extern "C" u32 script_vm_func_002c2bd0(u32 ch);
extern "C" void ui_func_002a0678(u32 ch, u32 frames);
extern "C" void script_vm_func_0026fc24();
extern "C" u32 script_vm_func_002c0ba8(u32 flag);
extern "C" u32 script_vm_func_0027dbfc();
extern "C" void script_vm_func_00285f14(u32 a0);
extern "C" void script_vm_func_0027dd94(u32 a0);
extern "C" u32 script_vm_func_0027db38();
extern "C" void script_vm_func_00276c24(s32 a0, s32 a1);

// DECOMP_FUNC(0x003ba974, 580)
extern "C" void script_vm_func_003ba974(u8* obj) {
    u32 bf = *reinterpret_cast<const u32*>(obj + 0xd6c);
    u32 mbm = *reinterpret_cast<const u32*>(obj + 0xd70);
    u8* proc = scrScriptProcess_func_002972f8(bf, mbm);
    *reinterpret_cast<u32*>(obj + 0xd74) = static_cast<u32>(reinterpret_cast<uintptr_t>(proc));
    *reinterpret_cast<u32*>(proc + 0x108) = 2;

    s32 map_id = *reinterpret_cast<const s16*>(obj + 0x3c);
    u32 flag_7 = 0;
    if (script_vm_func_00290694() != 0 && script_vm_func_00287afc() == 6) {
        flag_7 = 1;
    }

    engine_func_0022b430(obj, map_id, -1);
    *reinterpret_cast<float*>(obj + 0x50) = 400.0f;
    *reinterpret_cast<float*>(obj + 0x54) = 240.0f;

    if (script_vm_func_002c2bd0(0) == 3) {
        ui_func_002a0678(0, 0xa);
    }
    if (script_vm_func_002c2bd0(1) == 3) {
        ui_func_002a0678(1, 0xa);
    }

    *reinterpret_cast<u32*>(obj + 0xdb0) = 0;
    script_vm_func_0026fc24();

    u32 bgm = (map_id == 3 || map_id == 4) ? 0x01000063u : 0x01000052u;
    if (script_vm_func_002c0ba8(0x18c) != 0) {
        bgm = 0x01000057u;
    }
    if (*reinterpret_cast<const u32*>(obj + 0x34) != bgm) {
        *reinterpret_cast<u32*>(obj + 0x34) = bgm;
        camp_func_002a0640(bgm, 0, 0x3c);
    }

    u8* const g49 = reinterpret_cast<u8*>(0x0049f91c);
    if (g49[0x2f8] != 0) {
        if (flag_7 != 0) {
            u32 v = script_vm_func_0027dbfc();
            if (v == 0 || v == 3) {
                *reinterpret_cast<u32*>(obj + 0xdb0) = 1;
                obj[0x6cc] = 1;
            } else if (v == 4) {
                *reinterpret_cast<u32*>(obj + 0xdb0) = 2;
            }
        } else {
            const u8* const g43 = *reinterpret_cast<const u8* const*>(0x00432fc8);
            if (g43[0xc1] != 0 || script_vm_func_0027dbfc() == 6) {
                script_vm_func_00285f14(2);
                script_vm_func_0027dd94(0);
            } else if (script_vm_func_0027dbfc() == 1) {
                script_vm_func_00285f14(1);
                script_vm_func_0027dd94(0);
                *reinterpret_cast<u32*>(obj + 0xdb0) = (script_vm_func_0027db38() != 0) ? 3u : 4u;
            } else if (script_vm_func_0027dbfc() == 5) {
                script_vm_func_00285f14(1);
                script_vm_func_0027dd94(0);
                *reinterpret_cast<u32*>(obj + 0xdb0) = 4u;
            }
        }
    }

    g49[0x34] = 0;
    *reinterpret_cast<u32*>(g49 + 0x00) = static_cast<u32>(map_id + 0xc8);
    *reinterpret_cast<u32*>(g49 + 0x14) = 3;
    g49[0x2f8] = 0;
    script_vm_func_00276c24(-1, -1);
}

extern "C" void func_002a8978(u8* obj);
extern "C" void engine_func_002a515c(u8* dst, u32 a1);
extern "C" const u16* engine_func_002aef6c(u32 a0, u32 a1);
extern "C" void engine_func_002aedcc(u8* obj, u16 id, s32 a2);

// DECOMP_FUNC(0x002a8ab0, 588)
extern "C" void engine_func_002a8ab0(u8* obj, u32 kind, s32 frames) {
    *reinterpret_cast<u32*>(obj + 0x24) = kind;
    auto dur = [&](float def) -> float {
        return (frames != 0) ? static_cast<float>(frames) : def;
    };

    switch (kind) {
        case 1:
            *reinterpret_cast<float*>(obj + 0x74) = dur(4.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 1.0f;
            obj[0x30] = 0;
            break;
        case 2:
            *reinterpret_cast<float*>(obj + 0x74) = dur(12.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 0.0f;
            obj[0x30] = 1;
            func_002a8978(obj);
            break;
        case 7:
            *reinterpret_cast<float*>(obj + 0x74) = dur(4.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 0.0f;
            obj[0x30] = 1;
            func_002a8978(obj);
            break;
        case 3:
            obj[0x8d] = 1;
            *reinterpret_cast<float*>(obj + 0x74) = dur(6.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 1.0f;
            *reinterpret_cast<float*>(obj + 0x88) = 1.0f;
            break;
        case 4:
            *reinterpret_cast<float*>(obj + 0x74) = dur(12.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 0.0f;
            *reinterpret_cast<float*>(obj + 0x88) = 1.0f;
            break;
        case 5:
            *reinterpret_cast<float*>(obj + 0x74) = dur(10.0f);
            break;
        case 6:
            *reinterpret_cast<float*>(obj + 0x74) = dur(10.0f);
            engine_func_002a515c(obj + 0x34, *reinterpret_cast<const u32*>(obj + 8));
            obj[0x30] = 1;
            *reinterpret_cast<float*>(obj + 0x5c) = 0.0f;
            *reinterpret_cast<float*>(obj + 0x58) = 0.0f;
            *reinterpret_cast<float*>(obj + 0x60) = 0.0f;
            *reinterpret_cast<float*>(obj + 0x28) = 0.0f;
            func_002a8978(obj);
            break;
        case 8:
            *reinterpret_cast<float*>(obj + 0x74) = dur(120.0f);
            obj[0x30] = 1;
            *reinterpret_cast<float*>(obj + 0x28) = 0.0f;
            *reinterpret_cast<float*>(obj + 0x2c) = 0.0f;
            func_002a8978(obj);
            break;
        case 9:
            *reinterpret_cast<float*>(obj + 0x74) = dur(120.0f);
            *reinterpret_cast<float*>(obj + 0x28) = 1.0f;
            obj[0x30] = 1;
            *reinterpret_cast<float*>(obj + 0x2c) = 0.0f;
            func_002a8978(obj);
            break;
        default:
            break;
    }

    if (obj[0x30] != 0 &&
        *reinterpret_cast<const u32*>(obj + 0x0c) == 0 &&
        *reinterpret_cast<const s32*>(obj + 0x14) == -1 &&
        *reinterpret_cast<const u32*>(obj + 0x04) != 0) {
        const u16* entry = engine_func_002aef6c(*reinterpret_cast<const u32*>(obj + 0x04), 1);
        engine_func_002aedcc(obj, entry[1], -1);
    }
}

extern "C" void AsdFont_func_0010a588(u32 count);
extern "C" u32 ui_func_002c4afc(const char* path);
extern "C" void AsdFont_func_002c4710(u32 slot, u32 handle);
extern "C" void ui_func_002c46e0(u32 slot, float offset);
extern "C" void ui_func_0010be60(u32 val);
extern "C" void InfoWin_Dismiss(u32 val);
extern "C" void AsdText_SetCodeField30(u32 addr);
extern "C" void ui_func_0010e570(u32 addr);
extern "C" void ui_func_0010e5cc(u32 val);
extern "C" void ui_func_0010d610(u32 a0, u32 a1);
extern "C" void ui_func_0010a620(u32 slot, u32 a1, u32 a2);
extern "C" void AsdText_SetCodeField14(u32 addr);
extern "C" void AsdText_SetCodeField1C(u32 addr);
extern "C" void ui_func_0010ba24(u32 slot, u32 a1, u32 addr);

// DECOMP_FUNC(0x00102aa0, 592)
extern "C" void ui_func_00102aa0() {
    AsdFont_func_0010a588(6);

    static const char* const kFonts[6] = {
        "font/rodin_6_6.bcfnt",
        "font/gmaru_9_9.bcfnt",
        "font/rodin_12_12.bcfnt",
        "font/rodin_14_14.bcfnt",
        "font/rodin_16_16.bcfnt",
        "font/demo_font.bcfnt",
    };
    for (u32 i = 0; i < 6; ++i) {
        AsdFont_func_002c4710(i, ui_func_002c4afc(kFonts[i]));
    }

    ui_func_002c46e0(0, -10.0f);
    ui_func_002c46e0(1, -2.0f);
    ui_func_002c46e0(2, 0.0f);
    ui_func_002c46e0(3, 0.0f);
    ui_func_002c46e0(4, 0.0f);

    ui_func_0010be60(3);
    InfoWin_Dismiss(5);
    AsdText_SetCodeField30(0x0043e1b8u);
    ui_func_0010e570(0x0043e1f8u);
    ui_func_0010e5cc(0xffffff00u);
    ui_func_0010d610(0x0010a290u, 0x0010c7b4u);
    ui_func_0010a620(0x0000f87au, 1, 0);
    ui_func_0010a620(0x0000f87bu, 4, 0);
    AsdText_SetCodeField14(0x001082b4u);
    AsdText_SetCodeField1C(0x00109aa0u);
    ui_func_0010ba24(0x0000f87au, 1, 0x00108018u);
    ui_func_0010ba24(0x0000f87bu, 4, 0x001092b0u);
    reinterpret_cast<void (*)(u32)>(0x0010debc)(0x00008190u);
}

extern "C" u32 func_00237738(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" u32 engine_func_00236958(u32 a0, s32 a1);

// DECOMP_FUNC(0x0023780c, 592)
extern "C" u32 func_0023780c(u32 a0, u32 a1, u32 a2) {
    auto resolve_rel = [](u32 base, u32 off) -> u32 {
        if (base == 0) {
            return 0;
        }
        u32 field = base + off;
        s32 rel = *reinterpret_cast<const s32*>(field);
        return rel == 0 ? 0 : (field + static_cast<u32>(rel));
    };

    u32 a0_28 = *reinterpret_cast<const u32*>(a0 + 0x28);
    if (a0_28 == 0) {
        return 0;
    }

    u32 r0_1 = resolve_rel(*reinterpret_cast<const u32*>(a0 + 8), 0x2c);
    u32 sb = r0_1 == 0 ? 0 : resolve_rel(r0_1, 0x28);

    (void)a2;
    u32 a1_vt = *reinterpret_cast<const u32*>(a1);
    using AllocFn = u32 (*)(u32, u32, u32);
    auto alloc_fn = reinterpret_cast<AllocFn>(*reinterpret_cast<const u32*>(a1_vt + 8));
    u32 alloc = alloc_fn(a1, 0x68, 4);

    u32 res = 0;
    u32 obj = 0;
    if (alloc == 0) {
        res = 0x80000000u;
    } else {
        obj = func_00237738(alloc, sb, a0, a1);
        u32 init_res = engine_func_00236958(obj, 1);
        if ((init_res & 0x80000000u) != 0) {
            if (obj != 0) {
                u32 obj_vt = *reinterpret_cast<const u32*>(obj);
                reinterpret_cast<void (*)(u32)>(*reinterpret_cast<const u32*>(obj_vt))(obj);
                u32 obj4 = *reinterpret_cast<const u32*>(obj + 4);
                u32 obj4_vt = *reinterpret_cast<const u32*>(obj4);
                reinterpret_cast<void (*)(u32, u32)>(
                    *reinterpret_cast<const u32*>(obj4_vt + 0xc))(obj4, obj);
                obj = 0;
            }
            res = 0x80000000u;
        } else if (obj == 0) {
            res = 0x80000000u;
        }
    }

    if ((res & 0x80000000u) != 0) {
        return res;
    }

    *reinterpret_cast<u32*>(a0 + 0x170) = obj;
    s32 count = *reinterpret_cast<const s32*>(*reinterpret_cast<const u32*>(obj + 8) + 0x10);
    for (s32 i = 0; i < count; ++i) {
        u32 cur_obj = *reinterpret_cast<const u32*>(a0 + 0x170);
        u32 base_info = resolve_rel(*reinterpret_cast<const u32*>(cur_obj + 8), 0x14);
        u32 entry = base_info == 0 ? 0 : resolve_rel(base_info + static_cast<u32>(i) * 16u, 0x28);
        u32 kind = *reinterpret_cast<const u32*>(entry + 0x10);

        u32 bound = 0;
        if (kind == 9) {
            bound = a0;
        } else if (kind == 12) {
            u32 t = *reinterpret_cast<const u32*>(a0 + 8);
            if (t != 0 && (*reinterpret_cast<const u32*>(t) & 0x40000002u) == 0x40000002u) {
                bound = t;
            }
        } else if (kind >= 13 && kind <= 16) {
            bound = *reinterpret_cast<const u32*>(a0 + 8);
        }

        u32* arr34 = *reinterpret_cast<u32* const*>(cur_obj + 0x34);
        arr34[i] = bound;

        u32 field8 = *reinterpret_cast<const u32*>(entry + 8);
        u32 field14 = *reinterpret_cast<const u32*>(entry + 0x14);
        u32 cur2 = *reinterpret_cast<const u32*>(a0 + 0x170);
        u32* arr44 = *reinterpret_cast<u32* const*>(cur2 + 0x44);
        if (kind == 9 && field14 == 0) {
            arr44[i] = a0 + 0x4c;
        } else {
            arr44[i] = bound + field8;
        }

        u32* arr24 = *reinterpret_cast<u32* const*>(cur2 + 0x24);
        arr24[i] = 0;

        u32* arr54 = *reinterpret_cast<u32* const*>(cur2 + 0x54);
        if (kind == 9) {
            arr54[i] = a0 + 0x14c;
        } else {
            arr54[i] = *reinterpret_cast<const u32*>(a0 + 0x148) + field8;
        }
    }

    *reinterpret_cast<u32*>(*reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(a0 + 0x28) + 0xc)) =
        *reinterpret_cast<const u32*>(a0 + 0x170);
    return res;
}

// DECOMP_FUNC(0x002e87e4, 596)
extern "C" __attribute__((naked)) void script_vm_func_002e87e4() {
    asm volatile(
        ".arm\n"
        ".hword 0x1080, 0xe28d, 0x0005, 0xe1a0\n"
        ".hword 0xa0ae, 0xebfd, 0x2080, 0xe28d\n"
        ".hword 0x1f61, 0xe28f, 0x000d, 0xe1a0\n"
        ".hword 0x57fe, 0xfaff, 0x41b4, 0xe59f\n"
        ".hword 0xf000, 0xe320, 0x001c, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x0008, 0xe1a0\n"
        ".hword 0x5803, 0xebff, 0x7000, 0xe1a0\n"
        ".hword 0x1080, 0xe28d, 0x0005, 0xe1a0\n"
        ".hword 0xa0a0, 0xebfd, 0x1000, 0xe3a0\n"
        ".hword 0x0007, 0xe1a0, 0x525e, 0xebff\n"
        ".hword 0x2000, 0xe1a0, 0x3080, 0xe28d\n"
        ".hword 0x1f5f, 0xe28f, 0x000d, 0xe1a0\n"
        ".hword 0x57ec, 0xfaff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x000a, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x0008, 0xe1a0\n"
        ".hword 0x57f1, 0xebff, 0x1000, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x5250, 0xebff\n"
        ".hword 0x2000, 0xe1a0, 0x1f5a, 0xe28f\n"
        ".hword 0x000d, 0xe1a0, 0x57df, 0xfaff\n"
        ".hword 0x4009, 0xe1a0, 0x000d, 0xe1a0\n"
        ".hword 0xab2b, 0xebfd, 0x1001, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x5853, 0xebfe\n"
        ".hword 0x0000, 0xe354, 0xf000, 0xe320\n"
        ".hword 0x000a, 0x0a00, 0xf000, 0xe320\n"
        ".hword 0x5dbc, 0xebff, 0x0a58, 0xed9f\n"
        ".hword 0x2000, 0xe1a0, 0x3006, 0xe1a0\n"
        ".hword 0x0a40, 0xeef0, 0x1004, 0xe1a0\n"
        ".hword 0x0001, 0xe3a0, 0x5d4d, 0xebff\n"
        ".hword 0xd08c, 0xe28d, 0x83f0, 0xe8bd\n"
        ".hword 0x0000, 0xe355, 0x4009, 0x01a0\n"
        ".hword 0xfff1, 0x0aff, 0x0001, 0xe355\n"
        ".hword 0x4130, 0x059f, 0xffee, 0x0aff\n"
        ".hword 0x0002, 0xe355, 0x4128, 0x059f\n"
        ".hword 0xffeb, 0x0aff, 0x0003, 0xe355\n"
        ".hword 0x4120, 0x059f, 0xffe8, 0x0aff\n"
        ".hword 0x0004, 0xe355, 0x4118, 0x059f\n"
        ".hword 0xffe5, 0x0aff, 0x0005, 0xe355\n"
        ".hword 0x4110, 0x059f, 0xffe2, 0x0aff\n"
        ".hword 0x000a, 0xe355, 0x4108, 0x059f\n"
        ".hword 0xffdf, 0x0aff, 0x000f, 0xe355\n"
        ".hword 0x4100, 0x059f, 0xffdc, 0x0aff\n"
        ".hword 0x0014, 0xe355, 0x40f8, 0x059f\n"
        ".hword 0x40f8, 0x159f, 0xffd8, 0xeaff\n"
        ".hword 0x7a78, 0x0044, 0xa906, 0x0007\n"
        ".hword 0x6082, 0x8c82, 0x8c82, 0x4081\n"
        ".hword 0x9382, 0x9082, 0x8582, 0x8382\n"
        ".hword 0x8982, 0x8682, 0x8982, 0x8582\n"
        ".hword 0x8482, 0x4081, 0x8982, 0x9482\n"
        ".hword 0x8582, 0x8d82, 0x9382, 0x4081\n"
        ".hword 0x8f82, 0x8282, 0x9482, 0x8182\n"
        ".hword 0x8982, 0x8e82, 0x8582, 0x8482\n"
        ".hword 0x4481, 0x0000, 0x7325, 0x4081\n"
        ".hword 0x9482, 0x9982, 0x9082, 0x8582\n"
        ".hword 0x6981, 0x9382, 0x6a81, 0x4081\n"
        ".hword 0x8f82, 0x8682, 0x4081, 0x8982\n"
        ".hword 0x9482, 0x8582, 0x8d82, 0x4081\n"
        ".hword 0x9282, 0x8582, 0x8d82, 0x8182\n"
        ".hword 0x8982, 0x8e82, 0x8982, 0x8e82\n"
        ".hword 0x8782, 0x4481, 0x0000, 0x0000\n"
        ".hword 0x1abf, 0x0006, 0x7325, 0x4681\n"
        ".hword 0x4081, 0x7325, 0x4081, 0x7182\n"
        ".hword 0x8582, 0x8d82, 0x8182, 0x8982\n"
        ".hword 0x8e82, 0x8982, 0x8e82, 0x8782\n"
        ".hword 0x0000, 0x0000, 0x6e82, 0x8282\n"
        ".hword 0x9482, 0x8182, 0x8982, 0x8e82\n"
        ".hword 0x8582, 0x8482, 0x4081, 0x9482\n"
        ".hword 0x8882, 0x8582, 0x4081, 0x8e82\n"
        ".hword 0x8582, 0x8582, 0x8482, 0x8582\n"
        ".hword 0x8482, 0x4081, 0x7325, 0x4481\n"
        ".hword 0x0000, 0x0000, 0xfdf4, 0x3f34\n"
        ".hword 0xa8f9, 0x0007, 0xa8fa, 0x0007\n"
        ".hword 0xa8fb, 0x0007, 0xa8fc, 0x0007\n"
        ".hword 0xa8fd, 0x0007, 0xa8fe, 0x0007\n"
        ".hword 0xa8ff, 0x0007, 0xa900, 0x0007\n"
        ".hword 0xa901, 0x0007\n"
    );
};

extern "C" void battle_func_00142928(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" void battle_func_00147860(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" void battle_func_0014295c(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);
extern "C" void battle_func_0014293c(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2);
extern "C" void battle_func_0014297c(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);

// DECOMP_FUNC(0x002ba5f8, 612)
extern "C" void battle_func_002ba5f8() {
    u8* state = reinterpret_cast<u8*>(0x004c6290u);
    if (state[0x18] == 1) {
        return;
    }

    u32 r5 = *reinterpret_cast<const u32*>(state + 0xa0);
    s32 idx = *reinterpret_cast<const s32*>(r5 + 0x24);
    s32 count = *reinterpret_cast<const s32*>(r5 + 0x20);
    if (count <= idx) {
        return;
    }

    while (true) {
        s32 limit_off = *reinterpret_cast<const s32*>(r5 + 0x28);
        s32 g14 = *reinterpret_cast<const s32*>(state + 0x14);
        if (g14 + limit_off <= idx) {
            return;
        }

        u32 base = *reinterpret_cast<const u32*>(r5 + 0x18);
        const u8* entry = reinterpret_cast<const u8*>(base + static_cast<u32>(idx) * 28u);
        u32 w4 = *reinterpret_cast<const u32*>(entry + 4);
        u32 w8 = *reinterpret_cast<const u32*>(entry + 8);
        u32 wc = *reinterpret_cast<const u32*>(entry + 0xc);
        u32 w10 = *reinterpret_cast<const u32*>(entry + 0x10);
        u32 w14 = *reinterpret_cast<const u32*>(entry + 0x14);
        u32 w18 = *reinterpret_cast<const u32*>(entry + 0x18);

        switch (entry[0]) {
            case 0:
                battle_func_00142928(w8, w4, wc, (~w10) & 1u);
                break;
            case 1:
                battle_func_00147860(w4, w8, (~(wc >> 2)) & 1u, wc & 1u);
                break;
            case 2: {
                u32 a1 = w4 + (wc & 0x007FFFFFu);
                u32 a3 = ((wc >> 15) & 0x300u) | 1u;
                u32 s1 = w10 + (w18 & 0x007FFFFFu);
                u32 s3 = ((w18 >> 15) & 0x300u) | 1u;
                battle_func_0014295c(w4, a1, w8, a3, w10, s1, w14, s3);
                break;
            }
            case 3: {
                u32 r1_lo = wc & 0xFFFFu;
                u32 r1_hi = wc >> 16;
                u32 r2_lo = w10 & 0xFFFFu;
                u32 r2_hi = w10 >> 16;

                u32 flags = (w14 >> 6) & 1u;
                if (!(r2_lo >= r1_lo && r2_hi >= r1_hi)) {
                    flags |= 4u;
                }
                flags |= (w14 << 8) & 0x700u;
                flags |= (w14 << 9) & 0x7000u;
                flags |= (w14 << 17) & 0x3000000u;
                flags |= (w14 << 7) & 0x10000u;
                flags |= (w14 >> 9) & 0x2u;
                flags |= (w14 >> 6) & 0x20u;

                battle_func_0014293c(w4, r1_lo, r1_hi, w8, r2_lo, r2_hi, flags);
                break;
            }
            case 4: {
                u32 lo10 = w10 & 0xFFFFu;
                u32 lo14 = w14 & 0xFFFFu;
                u32 s3 = (lo10 != 0 || lo14 != 0) ? 0xCu : 0x8u;
                battle_func_0014297c(w4, w8, wc, w10 >> 16, lo10, w14 >> 16, lo14, s3);
                break;
            }
            default:
                break;
        }

        idx = *reinterpret_cast<const s32*>(r5 + 0x24) + 1;
        *reinterpret_cast<s32*>(r5 + 0x24) = idx;
        if (entry[2] == 1) {
            state[0x18] = 1;
            return;
        }
        if (*reinterpret_cast<const s32*>(r5 + 0x20) <= idx) {
            return;
        }
    }
}

extern "C" void script_vm_func_00256bec(u32 a0, u32 a1);
extern "C" void ui_func_00227c48(u32 a0, u32 a1);
extern "C" u32 battle_func_002ae3f0(s32 id);
extern "C" void func_003385a4(u32 a0);
extern "C" void engine_func_003db7e8(u32 a0);
extern "C" void engine_func_003daabc(u32 a0);
extern "C" void engine_func_003d9fa0(u32 a0);
extern "C" void battle_func_003cf0c0(u32 a0, u32 a1);
extern "C" void engine_func_003db5a4(u32 a0);
extern "C" s32 engine_func_0027e964(u32 a0, u32 a1);
extern "C" u32 engine_func_00228060(u32 a0, u32 a1);
extern "C" void engine_func_0023e688(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0);
extern "C" void ui_func_003ccb70(u32 a0, u32 a1, u32 a2);
extern "C" void script_vm_func_0027e00c(u32 a0);
extern "C" void func_00246e5c(u32 a0, u32 a1);

// DECOMP_FUNC(0x003d3b70, 612)
extern "C" void engine_func_003d3b70(u32 a0, u32 a1) {
    *reinterpret_cast<u32*>(a1 + 0x570) = 0;
    *reinterpret_cast<u32*>(a1 + 0x574) = 0;
    *reinterpret_cast<u32*>(a1 + 0xc) = 0;
    *reinterpret_cast<u32*>(a1 + 0x584) = 0;
    *reinterpret_cast<u32*>(a1 + 0x588) = 0;
    *reinterpret_cast<u32*>(a1 + 0x58c) = 0;
    *reinterpret_cast<u32*>(a1 + 0x56c) = 0;
    *reinterpret_cast<u32*>(a1 + 0x1c) = 0;

    for (u32 i = 0; i < 0x85u; ++i) {
        s32* slot = reinterpret_cast<s32*>(a1 + 0x5a8 + i * 8u);
        slot[0] = -1;
        slot[1] = 0;
    }
    *reinterpret_cast<u8*>(a1 + 0x59c) = 0;

    u32 p0 = *reinterpret_cast<const u32*>(a0);
    script_vm_func_00256bec(a0, *reinterpret_cast<const u32*>(p0 + 0x84));
    ui_func_00227c48(a0, a1);

    *reinterpret_cast<u32*>(a1 + 0x594) = 0;
    p0 = *reinterpret_cast<const u32*>(a0);
    u32 flags44a0 = *reinterpret_cast<const u32*>(p0 + 0x44a0);
    if ((flags44a0 & 0x144u) == 0) {
        u32 flagse0 = *reinterpret_cast<const u32*>(p0 + 0xe0);
        if ((flagse0 & 0x08000000u) == 0) {
            if ((flagse0 & 0x04000000u) != 0) {
                *reinterpret_cast<u32*>(a1 + 0x594) = 0x16u;
            } else {
                u32 base28 = *reinterpret_cast<const u32*>(a1 + 0x28) + 0x100u;
                s16 kind = *reinterpret_cast<const s16*>(base28 + 0x4c);
                s32 id = 0;
                bool have_id = false;
                if (kind == 2 || kind == 3) {
                    id = *reinterpret_cast<const s16*>(base28 + 0x4e);
                    have_id = true;
                } else if (kind == 8) {
                    const u8* info = camp_func_002b4854(*reinterpret_cast<const u16*>(base28 + 0x4e));
                    u16 val = *reinterpret_cast<const u16*>(info + 0x62);
                    if (val != 0) {
                        id = static_cast<s32>(val);
                        have_id = true;
                    }
                }
                if (have_id && id > 0) {
                    u32 obj = battle_func_002ae3f0(id);
                    if (obj != 0) {
                        u8 b = *reinterpret_cast<const u8*>(obj + 0x57);
                        if (b != 0 && b != 1) {
                            *reinterpret_cast<u32*>(a1 + 0x594) = b;
                        }
                    }
                }
            }
        }
    }

    func_003385a4(*reinterpret_cast<const u32*>(a0));
    u32* g8 = reinterpret_cast<u32*>(0x00435d18u);
    engine_func_003db7e8(*g8);
    engine_func_003daabc(*g8);
    if (*reinterpret_cast<const u32*>(a1 + 0x594) == 9u) {
        engine_func_003d9fa0(*g8);
    }
    battle_func_003cf0c0(a0, a1);
    engine_func_003db5a4(*g8);

    u32 flag = (engine_func_0027e964(*reinterpret_cast<const u32*>(a0), 1) >= 0) ? 1u : 0u;
    u32 res = engine_func_00228060(*g8, flag);
    if (res != 0) {
        engine_func_0023e688(
            a0, a1,
            *reinterpret_cast<const u16*>(res + 0x12),
            *reinterpret_cast<const u16*>(res + 0x14),
            0);
    } else {
        engine_func_0023e688(a0, a1, 0xffffu, 0, 0);
    }

    ui_func_003ccb70(a0, a1, 0);
    script_vm_func_0027e00c(*g8);

    u32* gc8 = *reinterpret_cast<u32* const*>(0x004342c8u);
    gc8[0x634 / 4] = (gc8[0x634 / 4] & ~0x01000000u) | 0x4000u;

    u16 kind = *reinterpret_cast<const u16*>(*reinterpret_cast<const u32*>(a1 + 0x28) + 0x14c);
    if ((kind >= 1 && kind <= 3) || (kind >= 8 && kind <= 11)) {
        u32 cur_p0 = *reinterpret_cast<const u32*>(a0);
        func_00246e5c(cur_p0, *reinterpret_cast<const u32*>(cur_p0 + 0x49dc));
    }
}

extern "C" u32 script_vm_func_00247344();
extern "C" u32 script_vm_func_0024de30(u32 a0);

// DECOMP_FUNC(0x00240b9c, 616)
extern "C" u32 script_vm_func_00240b9c(u32 id) {
    const u8* p = script_vm_func_002b6700(id);
    if (p == nullptr) {
        return 0;
    }

    auto call_2990bc = reinterpret_cast<u32 (*)(u32)>(0x002990bcu);
    const u8* r4 = p + 0x100;

    u16 f9e = *reinterpret_cast<const u16*>(r4 + 0x9e);
    if (f9e != 0 && script_vm_func_002c0ba8(f9e) == 0) {
        return 0;
    }

    u16 fa8 = *reinterpret_cast<const u16*>(r4 + 0xa8);
    if (fa8 != 0 && script_vm_func_002c0ba8(fa8) != 0) {
        return 0;
    }

    static const u16 kReqOffsets[3] = {0xa0, 0xa2, 0xa4};
    for (u32 i = 0; i < 3; ++i) {
        u16 val = *reinterpret_cast<const u16*>(r4 + kReqOffsets[i]);
        if (val != 0 && call_2990bc(val) == 0) {
            return 0;
        }
    }

    u16 fa6 = *reinterpret_cast<const u16*>(r4 + 0xa6);
    switch (fa6) {
        case 1:
            if (script_vm_func_00247344() != 5) {
                return 0;
            }
            break;
        case 2:
            if (script_vm_func_00247344() != 4) {
                return 0;
            }
            break;
        case 3:
            if (script_vm_func_00247344() != 1) {
                return 0;
            }
            break;
        case 4:
            if (script_vm_func_0024de30(5) == 0) {
                return 0;
            }
            break;
        case 5:
            if (script_vm_func_0024de30(4) == 0) {
                return 0;
            }
            break;
        default:
            break;
    }

    u16 faa = *reinterpret_cast<const u16*>(r4 + 0xaa);
    if (faa != 0 && call_2990bc(faa) != 0) {
        return 0;
    }

    u16 fac = *reinterpret_cast<const u16*>(r4 + 0xac);
    if (fac != 0 && call_2990bc(fac) != 0) {
        return 0;
    }

    const u8* p2 = script_vm_func_002b6700(id);
    if (p2 == nullptr || (p2[7] & 4u) == 0) {
        return 1;
    }

    static const u32 kAnyFlags[8] = {
        0x675u, 0x676u, 0x677u, 0x678u,
        0x679u, 0x67au, 0x67bu, 0x674u,
    };
    for (u32 i = 0; i < 8; ++i) {
        if (script_vm_func_002c0ba8(kAnyFlags[i]) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" u32 engine_func_002b3398(u32 a0);

// DECOMP_FUNC(0x00124248, 624)
extern "C" void engine_func_00124248(u32 a0) {
    u32 flags = *reinterpret_cast<const u32*>(a0 + 0x34);
    if ((flags & 8u) != 0) {
        return;
    }

    u8 state = *reinterpret_cast<const u8*>(a0 + 0x44);
    const u32* vt = reinterpret_cast<const u32*>(0x00464d48u);

    switch (state) {
        case 5:
            *reinterpret_cast<u32*>(a0 + 0x30) += 1u;
            return;

        case 1: {
            bool r6 = (flags & 0x80u) != 0;
            if (!r6) {
                auto fn24 = reinterpret_cast<u32 (*)(u32)>(vt[0x24 / 4]);
                if (fn24(a0) == 1u) {
                    r6 = true;
                }
            }

            s32 f20 = *reinterpret_cast<const s32*>(a0 + 0x20);
            if (f20 == -1 || (r6 && (*reinterpret_cast<const u32*>(a0 + 0x34) & 2u) != 0)) {
                while (engine_func_002b3398(a0) == 0) {
                }
                *reinterpret_cast<u8*>(a0 + 0xad) = 1;
                return;
            }

            *reinterpret_cast<u8*>(a0 + 0xad) = 0;
            if (f20 < -1) {
                s32 limit = -f20;
                for (s32 i = 0; i < limit; ++i) {
                    if (engine_func_002b3398(a0) != 0) {
                        break;
                    }
                }
                *reinterpret_cast<u32*>(a0 + 0x24) = 0;
                return;
            }

            s32 next = *reinterpret_cast<const s32*>(a0 + 0x24) + 1;
            *reinterpret_cast<s32*>(a0 + 0x24) = next;
            if (next <= f20) {
                return;
            }
            engine_func_002b3398(a0);
            *reinterpret_cast<u32*>(a0 + 0x24) = 0;
            return;
        }

        case 2: {
            *reinterpret_cast<u32*>(a0 + 0x30) += 1u;
            auto fn28 = reinterpret_cast<u32 (*)(u32)>(vt[0x28 / 4]);

            if ((flags & 0x20u) != 0) {
                u32 idx = *reinterpret_cast<const u32*>(a0 + 8);
                u16 val = *reinterpret_cast<const u16*>(*reinterpret_cast<const u32*>(a0) + idx * 32u);
                if (val == 0xffffu) {
                    *reinterpret_cast<u32*>(a0 + 0x34) = flags | 0x40u;
                    return;
                }
                if ((flags & 0x80u) != 0) {
                    return;
                }
                u32 res = fn28(a0);
                if (res == 0) {
                    return;
                }
                *reinterpret_cast<u8*>(a0 + 0x44) = 1;
                *reinterpret_cast<u32*>(a0 + 0xc) = *reinterpret_cast<const u32*>(a0 + 8);
                *reinterpret_cast<u32*>(a0 + 0x10) = 0;
                if (res == 1u && (*reinterpret_cast<const u32*>(a0 + 0x34) & 0x400u) != 0) {
                    u32 fn18 = vt[0x18 / 4];
                    if (fn18 != 0) {
                        reinterpret_cast<void (*)(u32)>(fn18)(0);
                    }
                }
                return;
            }

            if ((flags & 0x80u) != 0) {
                return;
            }
            u32 res = fn28(a0);
            if (res == 0) {
                return;
            }
            u32 idx = *reinterpret_cast<const u32*>(a0 + 8);
            u16 val = *reinterpret_cast<const u16*>(*reinterpret_cast<const u32*>(a0) + idx * 32u);
            if (val == 0xffffu) {
                *reinterpret_cast<u8*>(a0 + 0x44) = 5;
                *reinterpret_cast<u32*>(a0 + 0x34) |= 0x10u;
            } else {
                *reinterpret_cast<u8*>(a0 + 0x44) = 1;
                *reinterpret_cast<u32*>(a0 + 0xc) = idx;
                *reinterpret_cast<u32*>(a0 + 0x10) = 0;
            }
            if (res == 1u && (*reinterpret_cast<const u32*>(a0 + 0x34) & 0x400u) != 0) {
                u32 fn18 = vt[0x18 / 4];
                if (fn18 != 0) {
                    reinterpret_cast<void (*)(u32)>(fn18)(0);
                }
            }
            return;
        }

        case 3:
            if (ui_func_002bffbc(0) != 0) {
                *reinterpret_cast<u8*>(a0 + 0x44) = 1;
            }
            return;

        case 4: {
            s32 cur = *reinterpret_cast<const s32*>(a0 + 0x28);
            s32 lim = *reinterpret_cast<const s32*>(a0 + 0x2c);
            if (cur < lim) {
                *reinterpret_cast<s32*>(a0 + 0x28) = cur + 1;
            } else {
                *reinterpret_cast<s32*>(a0 + 0x28) = 0;
                *reinterpret_cast<u8*>(a0 + 0x44) = 1;
                *reinterpret_cast<s32*>(a0 + 0x2c) = 0;
            }
            return;
        }

        default:
            return;
    }
}

extern "C" u32 script_vm_func_001c0854(u32 a0, u32 a1);
extern "C" void script_vm_func_00309a24(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2);
extern "C" void SaveLoad_Thread_func_002237a0(u32 a0, u32 a1);
extern "C" u32 engine_func_002c42fc(u32* out_a, u32* out_b, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2);
extern "C" void engine_func_002c5468(u32 a0, u32 a1);
extern "C" void engine_func_002e2ea0(u32 a0);
extern "C" void ui_func_002c5948(u32 a0);
extern "C" void camp_func_002c5918(u32 a0);
extern "C" void script_vm_func_002c58cc(u32 a0);
extern "C" void script_vm_func_00103c20(u32 a0);
extern "C" void script_vm_func_002a755c(u32 a0);

// DECOMP_FUNC(0x001a1bf8, 628)
extern "C" u32 script_vm_func_001a1bf8() {
    u32* g = reinterpret_cast<u32*>(0x0043e310u);
    u32 r4 = g[1];
    if (r4 == 0) {
        return 1;
    }

    u32 f50 = *reinterpret_cast<const u32*>(r4 + 0x50);
    u32 f54 = *reinterpret_cast<const u32*>(r4 + 0x54);
    if (f50 == 0 || f54 == 0) {
        return 0;
    }

    if (*reinterpret_cast<const u32*>(r4 + 0x58) == 0) {
        u8* proc = scrScriptProcess_func_002972f8(f50, f54);
        *reinterpret_cast<u32*>(r4 + 0x58) = static_cast<u32>(reinterpret_cast<uintptr_t>(proc));
        *reinterpret_cast<u32*>(proc + 0x108) = 2;
    }

    u32 state = *reinterpret_cast<const u32*>(r4 + 0xc);
    switch (state) {
        case 0: {
            if (*reinterpret_cast<const u32*>(g[1] + 4) == 1) {
                u32 h = script_vm_func_001c0854(0x000ff2aeu, 0);
                script_vm_func_00309a24(h, 6, 0x000ff2aeu, 0, 6, 0, g[2]);
            }
            SaveLoad_Thread_func_002237a0(r4, *reinterpret_cast<const u8*>(r4));
            *reinterpret_cast<u32*>(r4 + 0xc) = 6;
            break;
        }

        case 3:
            SaveLoad_Thread_func_002237a0(r4, *reinterpret_cast<const u8*>(r4));
            *reinterpret_cast<u32*>(r4 + 0xc) = 6;
            break;

        case 6: {
            u32 f44 = *reinterpret_cast<const u32*>(r4 + 0x44);
            if (f44 != 0) {
                u32 out_a = 0;
                u32 out_b = 0;
                u32 res = engine_func_002c42fc(&out_a, &out_b, 1, 0, 0, 0, f44);
                if ((res & 0x80000000u) != 0) {
                    engine_func_002c5468(res, 1);
                }
                if ((res << 22) == 0xff800000u) {
                    break;
                }
            }

            engine_func_002e2ea0(r4);
            if (*reinterpret_cast<const u8*>(0x0043e310u + 1u) != 0) {
                *reinterpret_cast<u32*>(r4 + 0xc) = 7;
                break;
            }

            s32 gc = static_cast<s32>(g[3]);
            if (gc == -1) {
                *reinterpret_cast<u32*>(r4 + 0xc) = 9;
                break;
            }

            ui_func_002c5948(1);
            camp_func_002c5918(1);
            script_vm_func_002c58cc(1);
            *reinterpret_cast<u32*>(r4 + 0xc) = 0xa;
            script_vm_func_002971e4(*reinterpret_cast<u8* const*>(r4 + 0x58), static_cast<u32>(gc));
            break;
        }

        case 7: {
            if (*reinterpret_cast<const u32*>(g[1] + 4) == 1) {
                script_vm_func_00103c20(1);
            }
            u32 cur = g[1];
            u32 p58 = *reinterpret_cast<const u32*>(cur + 0x58);
            if (p58 != 0) {
                script_vm_func_002a755c(p58);
                *reinterpret_cast<u32*>(cur + 0x58) = 0;
            }
            u32 p50 = *reinterpret_cast<const u32*>(cur + 0x50);
            if (p50 != 0) {
                engine_func_002c4360(reinterpret_cast<void*>(p50));
                *reinterpret_cast<u32*>(cur + 0x50) = 0;
            }
            u32 p54 = *reinterpret_cast<const u32*>(cur + 0x54);
            if (p54 != 0) {
                engine_func_002c4360(reinterpret_cast<void*>(p54));
                *reinterpret_cast<u32*>(cur + 0x54) = 0;
            }
            if (g[1] != 0) {
                engine_func_002c4360(reinterpret_cast<void*>(g[1]));
            }
            g[1] = 0;
            return 1;
        }

        case 9:
            *reinterpret_cast<u32*>(r4 + 0xc) = 7;
            break;

        case 10:
            if (script_vm_func_0019dfbc(*reinterpret_cast<u8* const*>(r4 + 0x58)) == 2u) {
                *reinterpret_cast<u32*>(r4 + 0xc) = 9;
            }
            break;

        default:
            break;
    }

    *reinterpret_cast<u32*>(r4 + 0x10) += 1u;
    return 0;
}

extern "C" u32 script_vm_func_0023d5e4(u32 entry, u32 skill, u32 flag);
extern "C" u32 camp_func_002a8a08();
extern "C" u32 script_vm_func_0023db14(s32 idx, u32 flag, u32 skill);

// DECOMP_FUNC(0x0028d5c4, 628)
extern "C" u32 camp_func_0028d5c4(s32 id) {
    if (id == 0) {
        return 1;
    }

    u32 skill = battle_func_002ae3f0(id);
    if (skill == 0) {
        return 1;
    }

    u32 f28 = *reinterpret_cast<const u32*>(skill + 0x28);
    u32 mode = (f28 >> 9) & 3u;
    if (mode != 2u && mode != 3u) {
        return 2;
    }

    u8 b23 = *reinterpret_cast<const u8*>(skill + 0x23);
    switch (b23) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 6:
        case 10:
            return 0;
        default:
            break;
    }

    u32 mgr = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
    if ((*reinterpret_cast<const u32*>(mgr + 0x44a8) & 0x02000000u) != 0) {
        return 0;
    }

    u32 sub = (*reinterpret_cast<const u32*>(skill + 0x28) >> 5) & 0xfu;
    bool check_party = false;
    bool check_stock = false;
    bool check_protag = false;
    bool check_partner = false;

    switch (sub) {
        case 0:
        case 1:
            check_stock = true;
            break;
        case 2:
        case 3:
            check_party = true;
            break;
        case 4:
            check_protag = true;
            break;
        case 5:
        case 6:
            check_party = true;
            check_stock = true;
            break;
        case 7:
        case 8:
            check_party = true;
            check_partner = true;
            break;
        default:
            break;
    }

    if ((*reinterpret_cast<const u32*>(skill + 0x38) & 0x4000u) != 0) {
        check_protag = true;
    }

    u32 arr = *reinterpret_cast<const u32*>(mgr + 0x1fc0);
    if (check_party) {
        for (s32 i = 0; i < 4; ++i) {
            u32 entry = arr + static_cast<u32>(i) * 648u;
            u32 flags = *reinterpret_cast<const u32*>(entry);
            if ((flags & 2u) != 0 || ((flags & 1u) != 0 && (flags & 0x40u) == 0)) {
                if (script_vm_func_0023d5e4(entry, skill, 0) == 0) {
                    return 0;
                }
            }
        }
    }

    if (check_stock) {
        for (s32 i = 4; i < 54; ++i) {
            u32 entry = arr + static_cast<u32>(i) * 648u;
            u32 flags = *reinterpret_cast<const u32*>(entry);
            if ((flags & 1u) != 0 && (flags & 0x40u) == 0) {
                if (script_vm_func_0023d5e4(entry, skill, 0) == 0) {
                    return 0;
                }
            }
        }
    }

    if (check_protag) {
        const u32* p = script_vm_func_0027eb98(*reinterpret_cast<const u32*>(0x0043427cu));
        if (p != nullptr && p[0x20 / 4] != 0) {
            if (script_vm_func_0023d5e4(p[0x20 / 4], skill, 1) == 0) {
                return 0;
            }
        }
    }

    if (check_partner) {
        u32 base = camp_func_002a8a08() + 0x9000u;
        s32 count = static_cast<s32>(*reinterpret_cast<const u8*>(base + 0x10b));
        for (s32 i = -1; i < count; ++i) {
            if (script_vm_func_0023db14(i, 0, skill) == 0) {
                return 0;
            }
        }
    }

    return 3;
}

extern "C" u32 camp_func_00292c04(u32 idx, u32 flag);
extern "C" u32 camp_func_002a89e4(s32 idx);
extern "C" u32 camp_func_00293c2c(u32 mgr);
extern "C" u32 camp_func_00292bb8(u32 r7);
extern "C" u32 battle_func_0023de14();
extern "C" u32 engine_func_0029eba8(u32 ptr);

// DECOMP_FUNC(0x00297f40, 632)
extern "C" u32 camp_func_00297f40(u32 a0, u32 a1) {
    if (a1 != 0 && *reinterpret_cast<const u32*>(a0 + 0x3048) == 6u) {
        return 0xb;
    }

    u32 base_9107 = camp_func_002a8a08() + 0x9107u;
    u32 sl = 0;
    u32 r6 = 0;

    for (s32 i = 0; i < 9; ++i) {
        u32 f305c = *reinterpret_cast<const u32*>(a0 + 0x305c);
        r6 = camp_func_00292c04(static_cast<u32>(i & 0xff), f305c == 0 ? 1u : 0u);

        u32 f305c_cur = *reinterpret_cast<const u32*>(a0 + 0x305c);
        u32 r7 = 0;
        if (f305c_cur != 0 && *reinterpret_cast<const s8*>(f305c_cur + base_9107) >= 0) {
            u32 b2 = camp_func_002a8a08() + 0x9107u;
            u32 f305c_2 = *reinterpret_cast<const u32*>(a0 + 0x305c);
            r7 = camp_func_002a89e4(*reinterpret_cast<const s8*>(f305c_2 + b2));
        }

        if (r6 != 0 && *reinterpret_cast<const u8*>(r6 + 1) == 1) {
            u16 f5c = *reinterpret_cast<const u16*>(r6 + 0x5c);
            if (f5c == 0 || script_vm_func_002c0ba8(f5c) != 0) {
                u16 f5e = *reinterpret_cast<const u16*>(r6 + 0x5e);
                if (f5e == 0 || battle_func_002931cc(f5e) != 0) {
                    bool ok = true;
                    if (*reinterpret_cast<const u8*>(r6 + 0x5b) != 0) {
                        u32 mgr = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
                        if ((*reinterpret_cast<const u32*>(mgr + 0x44a0) & 0x40000u) != 0) {
                            ok = false;
                        }
                    }

                    if (ok) {
                        u8 b0 = *reinterpret_cast<const u8*>(r6);
                        u8 b38d1 = *reinterpret_cast<const u8*>(a0 + 0x38d1);
                        if (b0 == 5 && b38d1 != 0) {
                            ok = false;
                        } else if (b0 == 2) {
                            u32 mgr0 = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
                            if (camp_func_00293c2c(mgr0) == 0) {
                                ok = false;
                            } else {
                                u32 mgr1 = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
                                if ((*reinterpret_cast<const u32*>(mgr1 + 0x44a0) & 0x40000u) != 0) {
                                    ok = false;
                                }
                            }
                        }

                        if (ok && b0 == 3 && *reinterpret_cast<const u32*>(a0 + 0x305c) != 0) {
                            if (r7 == 0) {
                                ok = false;
                                u32 cur5c = *reinterpret_cast<const u32*>(a0 + 0x305c);
                                u32 target = engine_func_0029eba8(a0 + 0x3088u + cur5c * 100u);
                                if (target == sl) {
                                    break;
                                }
                                sl += 1u;
                                continue;
                            }
                            if (camp_func_00292bb8(r7) == 0) {
                                ok = false;
                            }
                        }

                        if (ok) {
                            bool direct_match = false;
                            if (b0 == 6 || b0 == 8) {
                                direct_match = true;
                            } else if (*reinterpret_cast<const u32*>(a0 + 0x305c) != 0) {
                                direct_match = true;
                            } else if (battle_func_0023de14() == 0) {
                                direct_match = true;
                            }

                            if (direct_match) {
                                u32 cur5c = *reinterpret_cast<const u32*>(a0 + 0x305c);
                                u32 target = engine_func_0029eba8(a0 + 0x3088u + cur5c * 100u);
                                if (target == sl) {
                                    break;
                                }
                                sl += 1u;
                            }
                        }
                    }
                }
            }
        }
    }

    if (r6 == 0) {
        return 5;
    }

    switch (*reinterpret_cast<const u8*>(r6)) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 7;
        case 4:
            return 3;
        case 5:
            return 0xa;
        case 6:
            return 9;
        case 7:
            return 4;
        default:
            return 5;
    }
}

// DECOMP_FUNC(0x0016b024, 644)
extern "C" __attribute__((naked)) void func_0016b024() {
    asm volatile(
        ".arm\n"
        ".hword 0x0281, 0xea00, 0x8067, 0xffff\n"
        ".hword 0x8134, 0xffff, 0x8200, 0xffff\n"
        ".hword 0x82cd, 0xffff, 0x839a, 0xffff\n"
        ".hword 0x8467, 0xffff, 0x8534, 0xffff\n"
        ".hword 0x8600, 0xffff, 0x8801, 0xffff\n"
        ".hword 0x8b33, 0xffff, 0x8e67, 0xffff\n"
        ".hword 0x919b, 0xffff, 0x94cd, 0xffff\n"
        ".hword 0x9801, 0xffff, 0x9b33, 0xffff\n"
        ".hword 0x9e67, 0xffff, 0xa19b, 0xffff\n"
        ".hword 0xa4cd, 0xffff, 0xa801, 0xffff\n"
        ".hword 0xaccc, 0xffff, 0xb334, 0xffff\n"
        ".hword 0xb998, 0xffff, 0xc000, 0xffff\n"
        ".hword 0xc668, 0xffff, 0xcccc, 0xffff\n"
        ".hword 0xd334, 0xffff, 0xd998, 0xffff\n"
        ".hword 0xe000, 0xffff, 0xe668, 0xffff\n"
        ".hword 0xeccc, 0xffff, 0xf334, 0xffff\n"
        ".hword 0xf998, 0xffff, 0x0000, 0x0000\n"
        ".hword 0x0668, 0x0000, 0x0ccc, 0x0000\n"
        ".hword 0x1334, 0x0000, 0x1998, 0x0000\n"
        ".hword 0x2000, 0x0000, 0x2668, 0x0000\n"
        ".hword 0x2ccc, 0x0000, 0x3334, 0x0000\n"
        ".hword 0x3998, 0x0000, 0x4000, 0x0000\n"
        ".hword 0x4668, 0x0000, 0x4ccc, 0x0000\n"
        ".hword 0x5334, 0x0000, 0x57ff, 0x0000\n"
        ".hword 0x5b33, 0x0000, 0x5e67, 0x0000\n"
        ".hword 0x6199, 0x0000, 0x64cd, 0x0000\n"
        ".hword 0x67ff, 0x0000, 0x6b33, 0x0000\n"
        ".hword 0x6e65, 0x0000, 0x7199, 0x0000\n"
        ".hword 0x74cd, 0x0000, 0x77ff, 0x0000\n"
        ".hword 0x7a00, 0x0000, 0x7acc, 0x0000\n"
        ".hword 0x7b99, 0x0000, 0x7c66, 0x0000\n"
        ".hword 0x7d33, 0x0000, 0x7e00, 0x0000\n"
        ".hword 0x7ecc, 0x0000, 0x94cd, 0xffff\n"
        ".hword 0x9801, 0xffff, 0x9b33, 0xffff\n"
        ".hword 0x9e67, 0xffff, 0xa19b, 0xffff\n"
        ".hword 0xa4cd, 0xffff, 0xa801, 0xffff\n"
        ".hword 0xaccc, 0xffff, 0xb334, 0xffff\n"
        ".hword 0xb998, 0xffff, 0xc000, 0xffff\n"
        ".hword 0xc668, 0xffff, 0xcccc, 0xffff\n"
        ".hword 0xd334, 0xffff, 0xd998, 0xffff\n"
        ".hword 0xe000, 0xffff, 0xe668, 0xffff\n"
        ".hword 0xeccc, 0xffff, 0xf334, 0xffff\n"
        ".hword 0xf998, 0xffff, 0x0000, 0x0000\n"
        ".hword 0x0668, 0x0000, 0x0ccc, 0x0000\n"
        ".hword 0x1334, 0x0000, 0x1998, 0x0000\n"
        ".hword 0x2000, 0x0000, 0x2668, 0x0000\n"
        ".hword 0x2ccc, 0x0000, 0x3334, 0x0000\n"
        ".hword 0x3998, 0x0000, 0x4000, 0x0000\n"
        ".hword 0x4668, 0x0000, 0xb998, 0xffff\n"
        ".hword 0xc000, 0xffff, 0xc668, 0xffff\n"
        ".hword 0xcccc, 0xffff, 0xd334, 0xffff\n"
        ".hword 0xd998, 0xffff, 0xe000, 0xffff\n"
        ".hword 0xe668, 0xffff, 0xeccc, 0xffff\n"
        ".hword 0xf334, 0xffff, 0xf998, 0xffff\n"
        ".hword 0x0000, 0x0000, 0x0668, 0x0000\n"
        ".hword 0x0ccc, 0x0000, 0x1334, 0x0000\n"
        ".hword 0x1998, 0x0000, 0x2000, 0x0000\n"
        ".hword 0x2668, 0x0000, 0x2ccc, 0x0000\n"
        ".hword 0x3334, 0x0000, 0x3998, 0x0000\n"
        ".hword 0x4000, 0x0000, 0x4668, 0x0000\n"
        ".hword 0x4ccc, 0x0000, 0x5334, 0x0000\n"
        ".hword 0x57ff, 0x0000, 0x5b33, 0x0000\n"
        ".hword 0x5e67, 0x0000, 0x6199, 0x0000\n"
        ".hword 0x64cd, 0x0000, 0x67ff, 0x0000\n"
        ".hword 0x6b33, 0x0000, 0xb330, 0xffff\n"
        ".hword 0xbc94, 0xffff, 0xc5f4, 0xffff\n"
        ".hword 0xcf58, 0xffff, 0xd8bc, 0xffff\n"
        ".hword 0xe220, 0xffff, 0xeb80, 0xffff\n"
        ".hword 0xf4e4, 0xffff, 0xfe48, 0xffff\n"
        ".hword 0x07a8, 0x0000, 0x110c, 0x0000\n"
        ".hword 0x1a70, 0x0000, 0x23d4, 0x0000\n"
        ".hword 0x2d34, 0x0000, 0x3698, 0x0000\n"
        ".hword 0x3ffc, 0x0000, 0xcccc, 0xffff\n"
        ".hword 0xdc28, 0xffff, 0xeb84, 0xffff\n"
        ".hword 0xfae0, 0xffff, 0x0a3c, 0x0000\n"
        ".hword 0x1998, 0x0000, 0x28f4, 0x0000\n"
        ".hword 0x384c, 0x0000, 0xe664, 0xffff\n"
        ".hword 0xf4e4, 0xffff, 0x0368, 0x0000\n"
        ".hword 0x11e8, 0x0000, 0x2068, 0x0000\n"
        ".hword 0x2eec, 0x0000, 0x3d6c, 0x0000\n"
        ".hword 0x4bec, 0x0000\n"
    );
};

// DECOMP_FUNC(0x002eabf4, 652)
extern "C" u32 script_vm_func_002eabf4(u32 id) {
    if (id >= 61u) {
        return 0;
    }

    if (id == 6u) {
        const u32* g = reinterpret_cast<const u32*>(0x0049f91cu);
        u32 g0 = g[0];
        if ((g0 >= 0x19u && g0 <= 0x23u) || (g0 == 5u && g[1] == 6u)) {
            return 0xf;
        }
        return 0xe;
    }

    if (id == 7u) {
        const u32* g = reinterpret_cast<const u32*>(0x0049f91cu);
        if (g[0] == 0x1au || (g[0] == 5u && g[1] == 6u)) {
            return 0x11;
        }
        return 0x10;
    }

    static const u8 kTable[61] = {
        0x01u, 0x02u, 0x03u, 0x04u, 0x06u, 0x09u, 0x00u, 0x00u,
        0x12u, 0x13u, 0x07u, 0x08u, 0x20u, 0x20u, 0x00u, 0x20u,
        0x20u, 0x00u, 0x04u, 0x0cu, 0x0du, 0x0bu, 0x0du, 0x00u,
        0x14u, 0x15u, 0x16u, 0x14u, 0x14u, 0x20u, 0x0bu, 0x17u,
        0x18u, 0x19u, 0x0au, 0x1bu, 0x1au, 0x05u, 0x00u, 0x00u,
        0x17u, 0x00u, 0x07u, 0x21u, 0x08u, 0x08u, 0x22u, 0x23u,
        0x23u, 0x23u, 0x00u, 0x00u, 0x00u, 0x23u, 0x24u, 0x23u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x27u,
    };
    return kTable[id];
}

// DECOMP_FUNC(0x002b7c68, 672)
extern "C" __attribute__((naked)) void engine_func_002b7c68() {
    asm volatile(
        ".arm\n"
        ".hword 0x000f, 0xe92d, 0x4070, 0xe92d\n"
        ".hword 0x8b04, 0xed2d, 0x0a10, 0xee08\n"
        ".hword 0x1a90, 0xee08, 0x0074, 0xe59f\n"
        ".hword 0x5028, 0xe59d, 0x9a1a, 0xed9f\n"
        ".hword 0x402c, 0xe28d, 0x1c01, 0xe3a0\n"
        ".hword 0x2fac, 0xeb00, 0x005c, 0xe59f\n"
        ".hword 0x3004, 0xe1a0, 0x2005, 0xe1a0\n"
        ".hword 0x1c01, 0xe3a0, 0xea32, 0xfaff\n"
        ".hword 0x3000, 0xe1b0, 0x000d, 0x0a00\n"
        ".hword 0x1a49, 0xeeb0, 0x0040, 0xe59f\n"
        ".hword 0x0a68, 0xeef0, 0x0a48, 0xeeb0\n"
        ".hword 0x2030, 0xe59f, 0x100c, 0xe590\n"
        ".hword 0x3a41, 0xeeb0, 0x1a41, 0xeef0\n"
        ".hword 0x0010, 0xe590, 0x3a09, 0xeddf\n"
        ".hword 0x2a09, 0xeddf, 0x2a09, 0xed9f\n"
        ".hword 0xec21, 0xebff, 0x0a10, 0xee10\n"
        ".hword 0x8b04, 0xecbd, 0x0070, 0xe8bd\n"
        ".hword 0xf014, 0xe49d, 0x0000, 0x0000\n"
        ".hword 0x9780, 0x004d, 0x4a70, 0x0046\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0x4150\n"
        ".hword 0x0000, 0x4120, 0xb5ff, 0x000c\n"
        ".hword 0xb0c3, 0x0016, 0x2101, 0x9141\n"
        ".hword 0x9420, 0x9000, 0x466a, 0x9841\n"
        ".hword 0x1e41, 0x9141, 0x0081, 0x1f09\n"
        ".hword 0x0080, 0x5855, 0x1f00, 0xa920\n"
        ".hword 0x5808, 0x9042, 0x1040, 0x9942\n"
        ".hword 0x4370, 0x182c, 0x07c9, 0xd100\n"
        ".hword 0x1b80, 0x9a46, 0x1827, 0x0021\n"
        ".hword 0x0028, 0x4790, 0x2800, 0xdd0e\n"
        ".hword 0x0030, 0x0001, 0x4329, 0x0789\n"
        ".hword 0xd064, 0x7822, 0x7829, 0x702a\n"
        ".hword 0x7021, 0x1c6d, 0x1c64, 0x1e40\n"
        ".hword 0xd1f7, 0x1bad, 0x1ba4, 0x9a46\n"
        ".hword 0x0039, 0x0020, 0x4790, 0x2800\n"
        ".hword 0xdd23, 0x9a46, 0x0039, 0x0028\n"
        ".hword 0x4790, 0x2800, 0xdd0e, 0x0030\n"
        ".hword 0x0001, 0x4329, 0x0789, 0xd050\n"
        ".hword 0x783a, 0x7829, 0x702a, 0x7039\n"
        ".hword 0x1c6d, 0x1c7f, 0x1e40, 0xd1f7\n"
        ".hword 0x1bad, 0x1bbf, 0x0030, 0x0001\n"
        ".hword 0x4321, 0x0789, 0xd048, 0x783a\n"
        ".hword 0x7821, 0x7022, 0x7039, 0x1c64\n"
        ".hword 0x1c7f, 0x1e40, 0xd1f7, 0x1ba4\n"
        ".hword 0x1bbf, 0x0031, 0x000a, 0x4322\n"
        ".hword 0x1bb8, 0x0792, 0xd03f, 0x7803\n"
        ".hword 0x7822, 0x7023, 0x7002, 0x1c64\n"
        ".hword 0x1c40, 0x1e49, 0xd1f7, 0x1b87\n"
        ".hword 0x002c, 0x9740, 0x9a46, 0x19a4\n"
        ".hword 0x9940, 0x0020, 0x4790, 0x2800\n"
        ".hword 0xdbf8, 0x9a46, 0x1bbf, 0x9940\n"
        ".hword 0x0038, 0x4790, 0x2800, 0xdcf8\n"
        ".hword 0x42a7, 0xd932, 0x0030, 0x0001\n"
        ".hword 0x4321, 0x0789, 0xd026, 0x783a\n"
        ".hword 0x7821, 0x7022, 0x7039, 0x1c64\n"
        ".hword 0x1c7f, 0x1e40, 0xd1f7, 0x1ba4\n"
        ".hword 0x1bbf, 0xe7df, 0x6822, 0x6829\n"
        ".hword 0x1f00, 0xc504, 0xc402, 0xd1f9\n"
        ".hword 0xe79b, 0x683a, 0x6829, 0x1f00\n"
        ".hword 0xc504, 0xc702, 0xd1f9, 0xe7af\n"
        ".hword 0x683a, 0x6821, 0x1f00, 0xc404\n"
        ".hword 0xc702, 0xd1f9, 0xe7b7, 0x6803\n"
        ".hword 0x6822, 0x1f09, 0xc408, 0xc004\n"
        ".hword 0xd1f9, 0xe7c0, 0x683a, 0x6821\n"
        ".hword 0x1f00, 0xc404, 0xc702, 0xd1f9\n"
        ".hword 0xe7d9, 0x0030, 0x0001, 0x4321\n"
        ".hword 0x0789, 0xd022, 0x9a40, 0x7821\n"
        ".hword 0x7812, 0x7022, 0x9a40, 0x1c64\n"
        ".hword 0x7011, 0x9940, 0x1c49, 0x1e40\n"
        ".hword 0x9140, 0xd1f3, 0x1ba4, 0x1b60\n"
        ".hword 0x0031, 0xf00e, 0xeebe, 0x9942\n"
        ".hword 0x1e40, 0x1a09, 0x1e49, 0x4288\n"
        ".hword 0xdd1b, 0x290a, 0xdd15, 0x466b\n"
        ".hword 0x9a41, 0x0092, 0x509d, 0xab20\n"
        ".hword 0x5098, 0x9841, 0x1c40, 0x9041\n"
        ".hword 0xe01d, 0x9a40, 0x6821, 0x6812\n"
        ".hword 0xc404, 0x9a40, 0x6011, 0x9940\n"
        ".hword 0x1d09, 0x1f00, 0x9140, 0xd1f4\n"
        ".hword 0xe7dc, 0x280a, 0xdd13, 0x9042\n"
        ".hword 0xe72c, 0x280a, 0xdd09, 0x466b\n"
        ".hword 0x9a41, 0x0092, 0x509c, 0xab20\n"
        ".hword 0x5099, 0x9941, 0x1c49, 0x9141\n"
        ".hword 0xe7f1, 0x290a, 0xdd03, 0x9142\n"
        ".hword 0x9842, 0x0025, 0xe71a, 0x9841\n"
        ".hword 0x2800, 0xd000, 0xe70a, 0xb047\n"
    );
};

extern "C" u32 camp_func_0029f260(u32 ptr);
extern "C" u32 camp_func_0029f248(u32 ptr);

// DECOMP_FUNC(0x0028cde4, 684)
extern "C" void camp_func_0028cde4(u32 a0, u16* out_a, u16* out_b) {
    u32 mgr = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
    if ((*reinterpret_cast<const u32*>(mgr + 0x44a0) & 0x200u) != 0) {
        *out_a = 7;
        *out_b = 7;
        return;
    }

    u32 res = camp_func_00297f40(a0, 1) + 1u;
    switch (res) {
        case 0:
        case 9:
            *out_a = 5;
            *out_b = 0;
            return;

        case 1:
        case 7:
            *out_a = 1;
            *out_b = 0;
            return;

        case 2: {
            u32 p218 = a0 + 0x3218u;
            u32 sum = camp_func_0029f260(p218) + camp_func_0029f248(p218);
            u32 f305c = *reinterpret_cast<const u32*>(a0 + 0x305c);
            bool ok = false;
            if (f305c != 0) {
                ok = (sum == 0);
            } else if (sum == 0) {
                ok = true;
            } else if (sum == 1 && script_vm_func_002c0ba8(0x410u) != 0) {
                const u16* slots = script_vm_func_002b66ec();
                if (slots[1] != 0 && slots[2] != 0) {
                    ok = true;
                }
            }
            *out_a = ok ? 1 : 2;
            *out_b = static_cast<u16>(*reinterpret_cast<const u32*>(a0 + 0x3068));
            return;
        }

        case 3:
            *out_a = 3;
            *out_b = static_cast<u16>(*reinterpret_cast<const u32*>(a0 + 0x3068));
            return;

        case 4: {
            *out_a = 7;
            u32 mgr4 = static_cast<u32>(reinterpret_cast<uintptr_t>(ui_func_00293c98()));
            u32 p344 = a0 + 0x3344u;
            if ((*reinterpret_cast<const u32*>(mgr4 + 0x44a8) & 0x1000u) != 0) {
                u32 sum = camp_func_0029f260(p344) + camp_func_0029f248(p344);
                *out_b = static_cast<u16>(sum);
                return;
            }

            const u32* table = reinterpret_cast<const u32*>(0x00400fe4u + 0x2d4u);
            u32 match = 0;
            for (u32 i = 0; i < 6; ++i) {
                if (battle_func_002931cc(i + 0x2eu) == 0) {
                    continue;
                }
                u32 sum = camp_func_0029f260(p344) + camp_func_0029f248(p344);
                if (sum == match) {
                    *out_b = static_cast<u16>(table[i]);
                    return;
                }
                match += 1u;
            }
            return;
        }

        case 5:
            *out_a = 0xd;
            *out_b = 0;
            return;

        case 6:
            *out_a = 6;
            *out_b = 0;
            return;

        case 8: {
            *out_a = 8;
            u32 p2e0 = a0 + 0x32e0u;
            u32 idx = camp_func_0029f260(p2e0) + camp_func_0029f248(p2e0);
            *out_b = *reinterpret_cast<const u16*>(a0 + 0x3480u + idx * 2u);
            return;
        }

        case 10:
            *out_a = 4;
            *out_b = 0;
            return;

        case 11:
            *out_a = 9;
            *out_b = 0;
            return;

        case 12:
            *out_a = 0xe;
            *out_b = 0;
            return;

        default:
            return;
    }
}

extern "C" void func_0022ac9c(u32 a1, u32* out_idx);

// DECOMP_FUNC(0x002462a0, 692)
extern "C" u32 ui_func_002462a0(u32 a0, u32 a1, u32 a2, s32 a3) {
    if (a2 == 3u || a2 == 4u || (a2 >= 7u && a2 <= 9u)) {
        return 100u;
    }

    u32 r5 = 0;
    const u8* r8 = static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), a0));

    if (a1 == 6u || a1 == 7u) {
        const u8* p1 = static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), a0));
        if (p1 != nullptr && *reinterpret_cast<const s16*>(p1 + 0x9a) > 0) {
            r5 = 0x10000u;
        }
        const u8* p2 = static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), a0));
        if (p2 != nullptr && *reinterpret_cast<const s16*>(p2 + 0x98) > 0) {
            r5 |= 0x20000u;
        }
    }

    if (a1 != 0x11u) {
        if (a2 == 0u) {
            const u8* p = static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), a0));
            if (p != nullptr && *reinterpret_cast<const s16*>(p + 0x96) > 0) {
                r5 |= 0x20000u;
            }
        } else if (a2 == 1u && (a3 < 0 || a3 != 0x11)) {
            const u8* p = static_cast<const u8*>(ui_func_00282b94(ui_func_00293c98(), a0));
            if (p != nullptr && *reinterpret_cast<const s16*>(p + 0x98) > 0) {
                r5 |= 0x20000u;
            }
        }
    }

    u32 idx = 0;
    func_0022ac9c(a1, &idx);

    u16 val = *reinterpret_cast<const u16*>(r8 + idx * 2u + 0x1f2u);
    u32 r6 = val & 0x3ffu;
    switch (val >> 10) {
        case 1:
            r5 |= 0x10000u;
            break;
        case 2:
            r5 |= 0x80000000u;
            break;
        case 3:
            r5 |= 0x20000u;
            break;
        case 4:
            r5 |= 0x40000u;
            break;
        case 5:
            r5 |= 0x80000u;
            break;
        default:
            break;
    }

    u16 ids[10] = {};
    func_0022ad74(ui_func_00282b94(ui_func_00293c98(), a0), ids);
    u32 r7 = 0;
    for (u32 i = 0; i < 9u; ++i) {
        if (ids[i] == 0) {
            continue;
        }
        const u8* info = camp_func_002840b8(ids[i]);
        if (info == nullptr) {
            continue;
        }
        u32 w = *reinterpret_cast<const u32*>(info + 0x38);
        if (((w >> 11) & 0x1fu) != a1) {
            continue;
        }
        switch ((w >> 16) & 0xfu) {
            case 1:
                r7 |= 0x80000u;
                break;
            case 2:
                r7 |= 0x10000u;
                break;
            case 3:
                r7 |= 0x20000u;
                break;
            case 4:
                r7 |= 0x40000u;
                break;
            default:
                break;
        }
    }

    u32 res = r7 | r5;
    s32 c4 = *reinterpret_cast<const s32*>(r8 + 0xc4);
    if (c4 > 0 && idx != 0x11u) {
        if (static_cast<u32>(c4 - 1) == idx) {
            res |= 0x400000u;
        } else {
            res |= 0x220000u;
        }
    }

    if ((res & 0x80000u) != 0) {
        r6 = (r6 * 50u) / 100u;
    }
    return (res & 0xffff0000u) | r6;
}

extern "C" u32 script_vm_func_00140f9c(u32 g, u32 id, u32 f);
extern "C" u32 script_vm_func_001316ec(u32 g, u32 id, u32 f);
extern "C" u32 script_vm_func_001317bc(u32 g, u32 id, u32 f);
extern "C" u32 camp_func_002b46e8(u32 g, u32 id, u32 f);
extern "C" u32 Tbb_GetGlobalSubTable(u32 tbb_id, u32 sub_id);
extern "C" u32 Tbb_GetPayloadData(u32 sub);
extern "C" u32 Tbb_GetRowCount(u32 sub);
extern "C" u32 script_vm_func_002b48dc(const void* key, u32 payload, u32 rows, u32 stride, u32 cmp_fn);

// DECOMP_FUNC(0x002be828, 700)
extern "C" u32 script_vm_func_002be828(u32 id, u32 a1) {
    if (id == 0) {
        return 0;
    }

    const u8* desc = camp_func_002b492c(id);
    u8 kind = (desc != nullptr) ? desc[8] : 0;

    auto tbb_lookup = [&](u32 sub_id, u32 key_off, u32 stride, u32 cmp_fn) -> u32 {
        u8 key[0x58];
        *reinterpret_cast<u16*>(key + key_off) = static_cast<u16>(id);
        u32 sub = Tbb_GetGlobalSubTable(8, sub_id);
        if (sub == 0) {
            return 0;
        }
        u32 payload = Tbb_GetPayloadData(sub);
        u32 rows = Tbb_GetRowCount(sub);
        return script_vm_func_002b48dc(key, payload, rows, stride, cmp_fn);
    };

    u32 g = *reinterpret_cast<const u32*>(0x00433158u);
    switch (kind) {
        case 0: {
            u32 f = *reinterpret_cast<const u32*>(g + 0x3a0);
            u32 res = (f != 0) ? script_vm_func_00140f9c(g, id, f) : 0;
            if (res == 0) {
                res = tbb_lookup(0, 0x50u, 0x58u, 0x00138868u);
            }
            if (res == 0) {
                return 0;
            }
            return (a1 != 0) ? (res + 0x20u) : res;
        }

        case 1: {
            u32 res = static_cast<u32>(
                reinterpret_cast<uintptr_t>(camp_func_002b4854(static_cast<u16>(id))));
            if (res == 0) {
                return 0;
            }
            return (a1 != 0) ? (res + 0x20u) : res;
        }

        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8: {
            u32 res = static_cast<u32>(
                reinterpret_cast<uintptr_t>(engine_func_002b47cc(static_cast<u16>(id))));
            if (res == 0) {
                return 0;
            }
            return (a1 != 0) ? (res + 0x20u) : res;
        }

        case 9: {
            u32 f = *reinterpret_cast<const u32*>(g + 0x3c4);
            u32 res = (f != 0) ? script_vm_func_001316ec(g, id, f) : 0;
            if (res == 0) {
                res = tbb_lookup(3, 0x20u, 0x3cu, 0x00125d78u);
            }
            return res;
        }

        case 10: {
            u32 f = *reinterpret_cast<const u32*>(g + 0x3d0);
            u32 res = (f != 0) ? script_vm_func_001317bc(g, id, f) : 0;
            if (res == 0) {
                res = tbb_lookup(4, 0x20u, 0x30u, 0x00126470u);
            }
            return res;
        }

        case 11: {
            u32 f = *reinterpret_cast<const u32*>(g + 0x3dc);
            u32 res = (f != 0) ? camp_func_002b46e8(g, id, f) : 0;
            if (res == 0) {
                res = tbb_lookup(5, 0x20u, 0x2cu, 0x001263d8u);
            }
            return res;
        }

        default:
            return 0;
    }
}

extern "C" u32 camp_func_002890d0(u16 val);

// DECOMP_FUNC(0x00299b9c, 708)
extern "C" void engine_func_00299b9c(u32 kind) {
    if (kind >= 24u) {
        return;
    }

    const u32 r4 = *reinterpret_cast<const u32*>(0x0043da90u);
    auto* const cb_cbec = reinterpret_cast<void (*)(u32)>(0x0029cbec);
    auto* const cb_23d0 = reinterpret_cast<void (*)(u32)>(0x002923d0);

    if (kind == 9u) {
        const u32 idx = camp_func_0029f260(r4 + 0x1dcu) + camp_func_0029f248(r4 + 0x1dcu);
        cb_cbec(*reinterpret_cast<const u32*>(r4 + 0xe3cu + idx * 8u));
        return;
    }

    if (kind == 10u) {
        const u32 idx = camp_func_0029f260(r4 + 0x240u) + camp_func_0029f248(r4 + 0x240u);
        const u16 val = *reinterpret_cast<const u16*>(r4 + 0x1db4u + idx * 2u);
        if (val != 0u) {
            cb_cbec(camp_func_002890d0(val));
        } else {
            camp_func_0029f10c(nullptr, 0x323232ffu);
        }
        return;
    }

    if (kind < 11u) {
        return;
    }

    struct KindOffsets {
        u32 menu_off;
        u32 array_off;
    };
    static const KindOffsets kTable[13] = {
        {0x0b0u, 0x147cu}, // 11
        {0x114u, 0x14f4u}, // 12
        {0x178u, 0x1cc4u}, // 13
        {0u, 0u},          // 14
        {0u, 0u},          // 15
        {0u, 0u},          // 16
        {0x2a4u, 0x1e7cu}, // 17
        {0x308u, 0x1f6cu}, // 18
        {0x36cu, 0x205cu}, // 19
        {0x3d0u, 0x20c0u}, // 20
        {0x434u, 0x21b0u}, // 21
        {0x498u, 0x22a0u}, // 22
        {0x4fcu, 0x2390u}, // 23
    };

    const KindOffsets entry = kTable[kind - 11u];
    if (entry.menu_off == 0u) {
        return;
    }

    const u32 idx = camp_func_0029f260(r4 + entry.menu_off) + camp_func_0029f248(r4 + entry.menu_off);
    const u16 val = *reinterpret_cast<const u16*>(r4 + entry.array_off + idx * 2u);
    cb_23d0(val);
}

extern "C" void engine_func_00287e9c(u32 arg);
extern "C" void engine_func_00192464();
extern "C" void engine_func_0020cf24();
extern "C" void engine_func_002f5898();
extern "C" u32 engine_func_002c5e3c(const char* path, u32* out_size, u32 flags, u32 user);

// DECOMP_FUNC(0x001a863c, 744)
extern "C" void engine_func_001a863c() {
    engine_func_00287e9c(0u);
    engine_func_00192464();
    engine_func_0020cf24();
    engine_func_002f5898();
    AsdTMTexTable_func_002c4e28(0x1cu);
    engine_func_002c5ab8(0x1cu, 3u);
    engine_func_002c5ab8(0x1cu, 4u);

    u8* const base = reinterpret_cast<u8*>(0x0049f91cu);
    *reinterpret_cast<u32*>(base + 0x288u) = script_vm_func_002c5e2c("map/all/mapsys_scr.bf");
    *reinterpret_cast<u32*>(base + 0x28cu) = script_vm_func_002c5e2c("map/all/mapsys_mes.mbm");

    struct BamEntry {
        const char* path;
        u32 ptr_off;
        u32 size_off;
    };
    static const BamEntry kBams[13] = {
        {"map/all/damage.bam", 0x290u, 0x294u},
        {"player_arms/arm00.bam", 0x298u, 0x29cu},
        {"player_arms/arm01.bam", 0x2a0u, 0x2a4u},
        {"player_arms/arm02.bam", 0x2a8u, 0x2acu},
        {"player_arms/arm03.bam", 0x2b0u, 0x2b4u},
        {"map/all/pl_ring_in.bam", 0x2b8u, 0x2bcu},
        {"map/all/pl_ring_out.bam", 0x2c0u, 0x2c4u},
        {"map/all/area_next.bam", 0x2c8u, 0x2ccu},
        {"map/all/ar_hit.bam", 0x2d0u, 0x2d4u},
        {"map/unit/u001.bam", 0x2d8u, 0x2dcu},
        {"map/unit/u002.bam", 0x2e0u, 0x2e4u},
        {"map/unit/u004.bam", 0x2e8u, 0x2ecu},
        {"map/unit/u005.bam", 0x2f0u, 0x2f4u},
    };
    for (u32 i = 0; i < 13u; ++i) {
        *reinterpret_cast<u32*>(base + kBams[i].ptr_off) = engine_func_002c5e3c(
            kBams[i].path, reinterpret_cast<u32*>(base + kBams[i].size_off), 1u, 0x10u);
    }

    reinterpret_cast<void (*)()>(0x001b3c40)();
}

// DECOMP_FUNC(0x001ec5f4, 752)
extern "C" void camp_func_001ec5f4(u8* state) {
    u8* const* const g_ptr = reinterpret_cast<u8* const*>(0x0043daa8u);

    auto* const fn_1a06d4 = reinterpret_cast<void (*)()>(0x001a06d4u);
    auto* const fn_2976ac = reinterpret_cast<void (*)(u32)>(0x002976acu);
    auto* const fn_2959c4 = reinterpret_cast<void (*)()>(0x002959c4u);
    auto* const fn_297704 = reinterpret_cast<void (*)(const char*, void*, u32)>(0x00297704u);
    auto* const fn_2a6214 = reinterpret_cast<void (*)(u32, u32)>(0x002a6214u);
    auto* const fn_259a38 = reinterpret_cast<u32 (*)()>(0x00259a38u);
    auto* const fn_259a18 = reinterpret_cast<u32 (*)()>(0x00259a18u);
    auto* const fn_2631a4 = reinterpret_cast<u32 (*)()>(0x002631a4u);
    auto* const fn_2bd4a4 = reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x002bd4a4u);
    auto* const fn_2c3b44 = reinterpret_cast<void (*)(void*, u32)>(0x002c3b44u);
    auto* const fn_2597f4 = reinterpret_cast<u32 (*)()>(0x002597f4u);
    auto* const fn_2597cc = reinterpret_cast<u32 (*)(u32)>(0x002597ccu);
    auto* const fn_20043c = reinterpret_cast<void (*)(void*)>(0x0020043cu);
    auto* const fn_2c1a48 = reinterpret_cast<u32 (*)(const void*, const void*, u32)>(0x002c1a48u);
    auto* const fn_2599f8 = reinterpret_cast<void (*)()>(0x002599f8u);
    auto* const fn_2599bc = reinterpret_cast<void (*)(void*)>(0x002599bcu);
    auto* const fn_2bb490 = reinterpret_cast<void (*)(u32, u32)>(0x002bb490u);

    while (*reinterpret_cast<const u8*>(state + 0xd65u) == 0u) {
        const u32 st = *reinterpret_cast<const u32*>(state + 0xd68u);
        if (st == 0u) {
            fn_1a06d4();
            fn_2976ac(0x25u);
            fn_2959c4();
            fn_297704("camp/CecItemTable.tbl", state + 0xcecu, 0u);
            fn_297704("camp/CecUnionTable.tbl", state + 0xcf0u, 0u);
            fn_297704("camp/CecMain_scr.bf", state + 0xcf4u, 0u);
            fn_297704("camp/CecMain_msg.mbm", state + 0xcf8u, 0u);
            AsdTMTexTable_func_002c4e28(0x39u);
            fn_2a6214(0x39u, 0u);

            const u32 v1 = fn_259a38();
            const u32 v0 = fn_259a18();
            const u32 m = fn_2631a4();
            fn_2bd4a4(*g_ptr + 0x48u, m, v0, v1);

            if (fn_2631a4() == 0u) {
                fn_2c3b44(*g_ptr + 0x80u, 0x14u);
            }

            const u8 b = static_cast<u8>(fn_2597f4());
            *reinterpret_cast<u8*>(state + 0xd60u) = b;
            if (b != 0u && fn_2597cc(0x20u) != 0u) {
                u8 buf[0x54];
                fn_20043c(buf);
                if (fn_2c1a48(buf + 0x38u, *g_ptr + 0x80u, 0x14u) != 0u) {
                    if (*reinterpret_cast<const u16*>(*g_ptr + 0x90u) != 0u) {
                        fn_2599f8();
                        fn_2599bc(*g_ptr + 0x48u);
                    } else {
                        const u32 x1 = fn_259a38();
                        const u32 x0 = fn_259a18();
                        fn_2bd4a4(*g_ptr + 0x48u, 0u, x0, x1);
                        fn_2599f8();
                        fn_2599bc(*g_ptr + 0x48u);
                        fn_2c3b44(*g_ptr + 0x80u, 0x14u);
                    }
                }
            }
            *reinterpret_cast<u32*>(state + 0xd68u) = *reinterpret_cast<const u32*>(state + 0xd68u) + 1u;
        } else if (st == 1u) {
            if (*reinterpret_cast<const u32*>(state + 0xcecu) != 0u &&
                *reinterpret_cast<const u32*>(state + 0xcf0u) != 0u &&
                *reinterpret_cast<const u32*>(state + 0xcf4u) != 0u &&
                *reinterpret_cast<const u32*>(state + 0xcf8u) != 0u) {
                *reinterpret_cast<u32*>(state + 0xd68u) = 2u;
            }
        }
        fn_2bb490(0x00989680u, 0u);
    }
}

// DECOMP_FUNC(0x002274c8, 764)
extern "C" void ui_func_002274c8(u32 a0, u32 op, u16 arg2, u32 arg3, u32 arg4, u32 arg5) {
    (void)a0;
    u8* const r3 = *reinterpret_cast<u8* const*>(0x00439c88u + 0x20u);
    *reinterpret_cast<u8*>(r3 + 0xc9d8u) = 1u;
    *reinterpret_cast<u32*>(r3 + 0xc9e4u) = op;
    *reinterpret_cast<u16*>(r3 + 0xc9e8u) = arg2;
    *reinterpret_cast<u32*>(r3 + 0xc9dcu) = 0x28u;
    *reinterpret_cast<u32*>(r3 + 0xc9e0u) = 0u;

    char buf[0x44];
    buf[0] = '\0';

    auto* const fn_sprintf = reinterpret_cast<int (*)(char*, const char*, ...)>(0x002be7fcu);
    auto* const fn_25cec4 = reinterpret_cast<s32 (*)()>(0x0025cec4u);
    auto* const fn_25ce6c = reinterpret_cast<s32 (*)()>(0x0025ce6cu);
    auto* const fn_2b6e60 = reinterpret_cast<u8* (*)()>(0x002b6e60u);
    auto* const fn_2b6d94 = reinterpret_cast<const u8* (*)(s32, u32)>(0x002b6d94u);
    auto* const fn_31bcdc = reinterpret_cast<s32 (*)()>(0x0031bcdcu);
    auto* const fn_2b9364 = reinterpret_cast<const u8* (*)(u32)>(0x002b9364u);
    auto* const fn_24504c = reinterpret_cast<s32 (*)(u32)>(0x0024504cu);
    auto* const fn_2cd6a0 = reinterpret_cast<void (*)(s32)>(0x002cd6a0u);
    auto* const fn_2bcff0 = reinterpret_cast<const char* (*)(u32)>(0x002bcff0u);
    auto* const fn_21176c = reinterpret_cast<void (*)(s32, u32)>(0x0021176cu);
    auto* const fn_2be828 = reinterpret_cast<const char* (*)(u32, u32)>(0x002be828u);
    auto* const fn_200860 = reinterpret_cast<void (*)(s32)>(0x00200860u);
    auto* const fn_26ca0c = reinterpret_cast<void (*)()>(0x0026ca0cu);
    auto* const fn_26ca24 = reinterpret_cast<void (*)(const char*)>(0x0026ca24u);
    auto* const fn_26c9e8 = reinterpret_cast<void (*)(u32)>(0x0026c9e8u);

    const u32 cur_op = *reinterpret_cast<const u32*>(r3 + 0xc9e4u);
    if (cur_op < 13u) {
        if (cur_op == 1u) {
            s32 r5 = 0;
            if (arg3 != 0u) {
                const u32 menu = reinterpret_cast<u32>(r3 + 0x5678u);
                const u32 idx = camp_func_0029f260(menu) + camp_func_0029f248(menu);
                if (idx == 0u) {
                    fn_sprintf(buf, "Attack");
                    r5 = fn_25cec4();
                } else if (idx == 1u) {
                    fn_sprintf(buf, "Shoot");
                    r5 = fn_25ce6c();
                }
            } else if (arg5 != 0u) {
                u8* const p0 = fn_2b6e60();
                const u16 b = *reinterpret_cast<const u16*>(p0 + 0x606u);
                u8* const p1 = fn_2b6e60();
                const s16 a = *reinterpret_cast<const s16*>(p1 + 0x604u);
                const u8* const node = fn_2b6d94(a, b);
                const u32 flags = *reinterpret_cast<const u32*>(node + 8u);
                if (((flags >> 17u) & 0x1fu) == 1u) {
                    fn_sprintf(buf, "Shoot");
                } else {
                    fn_sprintf(buf, "Attack");
                }
                r5 = fn_31bcdc();
            } else {
                const u8* const info = fn_2b9364(arg4);
                if (info[0xau] == 1u) {
                    fn_sprintf(buf, "Shoot");
                } else {
                    fn_sprintf(buf, "Attack");
                }
                r5 = fn_24504c(arg4);
            }
            fn_2cd6a0(static_cast<s16>(r5));
        } else if (cur_op == 2u || cur_op == 3u) {
            const char* const name = fn_2bcff0(*reinterpret_cast<const u16*>(r3 + 0xc9e8u));
            fn_sprintf(buf, "%s", name);
            fn_21176c(*reinterpret_cast<const s16*>(r3 + 0xc9e8u), arg3 != 0u ? 1u : 0u);
        } else if (cur_op == 8u) {
            const char* const name = fn_2be828(*reinterpret_cast<const u16*>(r3 + 0xc9e8u), 0u);
            fn_sprintf(buf, "%s", name);
            fn_200860(*reinterpret_cast<const s16*>(r3 + 0xc9e8u));
        } else if (cur_op == 9u || cur_op == 10u || cur_op == 12u) {
            fn_sprintf(buf, arg2 != 0u ? "Return" : "Summon");
            fn_26ca0c();
        } else if (cur_op == 11u) {
            fn_sprintf(buf, "Run");
            fn_26ca0c();
        }
    }

    fn_26ca24(buf);
    fn_26c9e8(0u);
}

// DECOMP_FUNC(0x0010083c, 776)
extern "C" __attribute__((naked)) void crt_func_0010083c() {
    asm volatile(
        ".thumb\n"
        ".hword 0xc001, 0xe28f, 0xff1c, 0xe12f\n"
        ".hword 0x2088, 0xb510, 0xf1c6, 0xe800\n"
        ".hword 0x2800, 0xd001, 0x2100, 0x7001\n"
        ".hword 0xbd10, 0x2980, 0xd804, 0x2800\n"
        ".hword 0xd002, 0x7801, 0x2900, 0xd001\n"
        ".hword 0x2000, 0x4770, 0x2101, 0x7001\n"
        ".hword 0x3008, 0x4770, 0x2800, 0xd003\n"
        ".hword 0x0002, 0x3208, 0x4291, 0xd001\n"
        ".hword 0x2000, 0x4770, 0x2100, 0x7001\n"
        ".hword 0x4770, 0xffff, 0xc001, 0xe28f\n"
        ".hword 0xff1c, 0xe12f, 0x6811, 0x6802\n"
        ".hword 0x6a00, 0x0553, 0xd501, 0x7008\n"
        ".hword 0xe00a, 0x05d3, 0xd501, 0x8008\n"
        ".hword 0xe006, 0x0613, 0xd502, 0x17c2\n"
        ".hword 0xc105, 0xe001, 0x0652, 0x6008\n"
        ".hword 0x2001, 0x4770, 0x684b, 0x680a\n"
        ".hword 0x429a, 0xd202, 0x1c53, 0x600b\n"
        ".hword 0x7010, 0x4770, 0xb570, 0x0005\n"
        ".hword 0x000c, 0x0016, 0xf1c6, 0xe9b6\n"
        ".hword 0x6803, 0x20ff, 0x3002, 0x5cc0\n"
        ".hword 0x2801, 0xd005, 0x5d18, 0x2800\n"
        ".hword 0xd00d, 0x2001, 0x802c, 0xbd70\n"
        ".hword 0x20ff, 0x3004, 0x0032, 0x58c0\n"
        ".hword 0x0021, 0x181b, 0x33ff, 0x3304\n"
        ".hword 0x0028, 0x4798, 0xbd70, 0x2000\n"
        ".hword 0x43c0, 0xbd70, 0xf1bc, 0xea9c\n"
        ".hword 0xb570, 0xf051, 0xedf0, 0x6804\n"
        ".hword 0x0005, 0x2c00, 0xd115, 0x2020\n"
        ".hword 0xf1c5, 0xef96, 0x0004, 0xd012\n"
        ".hword 0x490a, 0x602c, 0x6061, 0x2000\n"
        ".hword 0x4909, 0x6020, 0x60a1, 0x7320\n"
        ".hword 0x4908, 0x6120, 0x6160, 0x2900\n"
        ".hword 0x61a0, 0xd001, 0xf7ff, 0xff80\n"
        ".hword 0x61e0, 0x0020, 0xbd70, 0xf1bc\n"
        ".hword 0xea7c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0909, 0x0010, 0x0000, 0x0000\n"
        ".hword 0x3830, 0x280a, 0xd201, 0x2001\n"
        ".hword 0x4770, 0x2000, 0x4770, 0xffff\n"
        ".hword 0xc017, 0xe28f, 0xff1c, 0xe12f\n"
        ".hword 0xb510, 0x6943, 0x2b00, 0xd002\n"
        ".hword 0x46c0, 0x46c0, 0xe001, 0xf7ff\n"
        ".hword 0xfe35, 0x2001, 0xbd10, 0x6812\n"
        ".hword 0x0001, 0x3124, 0x8482, 0x2200\n"
        ".hword 0x84c2, 0x2201, 0xe7ec, 0x6811\n"
        ".hword 0x2200, 0x43d2, 0xe7e8, 0xb570\n"
        ".hword 0x0005, 0x000c, 0x0016, 0xf1c6\n"
        ".hword 0xe94a, 0x6803, 0x20ff, 0x3002\n"
        ".hword 0x5cc0, 0x2801, 0xd007, 0x2cff\n"
        ".hword 0xd810, 0x5d18, 0x2800, 0xd00d\n"
        ".hword 0x2001, 0x702c, 0xbd70, 0x20ff\n"
        ".hword 0x3008, 0x0032, 0x58c0, 0x0021\n"
        ".hword 0x181b, 0x33ff, 0x3308, 0x0028\n"
        ".hword 0x4798, 0xbd70, 0x2000, 0x43c0\n"
        ".hword 0xbd70, 0xffff, 0xb5f8, 0x0004\n"
        ".hword 0x6800, 0x001f, 0x2301, 0x0001\n"
        ".hword 0x02db, 0x2603, 0x4018, 0x2a07\n"
        ".hword 0xdb05, 0x2800, 0xd001, 0xa517\n"
        ".hword 0xe006, 0xa517, 0xe004, 0x2800\n"
        ".hword 0xd001, 0xa516, 0xe000, 0xa516\n"
        ".hword 0x2010, 0x4381, 0x6021, 0x69a0\n"
        ".hword 0x1ec0, 0x2f00, 0x61a0, 0xd001\n"
        ".hword 0x1e40, 0x61a0, 0x0020, 0xf1c5\n"
        ".hword 0xffcf, 0x2f00, 0xd009, 0x6862\n"
        ".hword 0x68a1, 0x0038, 0x4790, 0x6a20\n"
        ".hword 0x1c40, 0x6220, 0x1cc0, 0x6220\n"
        ".hword 0xe006, 0x6a20, 0xe7fa, 0x6862\n"
        ".hword 0x7828, 0x68a1, 0x1c6d, 0x4790\n"
        ".hword 0x1e76, 0xd2f8, 0x0020, 0xf1c5\n"
        ".hword 0xffcd, 0xbdf8, 0x414e, 0x004e\n"
        ".hword 0x616e, 0x006e, 0x4e49, 0x0046\n"
        ".hword 0x6e69, 0x0066, 0xb5f7, 0x0016\n"
        ".hword 0xb08a, 0x4832, 0x4478, 0x466c\n"
        ".hword 0x0003, 0x337c, 0x6fc0, 0x685a\n"
        ".hword 0x689b, 0xc40d, 0x4b2d, 0x447b\n"
        ".hword 0x336e, 0x3308, 0xac03, 0xcb0d\n"
        ".hword 0xc40d, 0x2037, 0x01c0, 0x1808\n"
        ".hword 0x2137, 0x301b, 0xf1c5, 0xeb5c\n"
        ".hword 0x0005, 0x3d80, 0x000c, 0x3c1b\n"
        ".hword 0xd502, 0x4264, 0x2001, 0xe000\n"
        ".hword 0x2000, 0x2700, 0x9009, 0xe00f\n"
        ".hword 0x07e0, 0xd00b, 0x200c, 0x491f\n"
        ".hword 0x4378, 0x4479, 0x394e, 0x1841\n"
        ".hword 0x4668, 0x0032, 0xf1c5, 0xee9e\n"
        ".hword 0x466b, 0xc307, 0x1064, 0x1c7f\n"
        ".hword 0x2c00, 0xd1ed, 0x4f17, 0x447f\n"
        ".hword 0x3f2e, 0xe016, 0x07e8, 0xd012\n"
        ".hword 0x0120, 0x19c0, 0x0001, 0xc90e\n"
        ".hword 0x9106, 0x9308, 0x9207, 0x68c0\n"
        ".hword 0x42f0, 0xd101, 0x1998, 0x9008\n"
        ".hword 0x0032, 0xa906, 0xa803, 0xf1c5\n"
        ".hword 0xee82, 0xab03, 0xc307, 0x106d\n"
        ".hword 0x1c64, 0x2d00, 0xd1e6, 0x9809\n"
        ".hword 0x2800, 0xd005, 0x4669, 0x0032\n"
        ".hword 0xa803, 0xf054, 0xef70, 0xe004\n"
        ".hword 0x0032, 0x4669, 0xa803, 0xf1c5\n"
        ".hword 0xee6e, 0x9b0a, 0xc307, 0xb00d\n"
        ".hword 0xbdf0, 0x0000, 0xf820, 0x0031\n"
    );
};

// DECOMP_FUNC(0x00210fb0, 788)
extern "C" u32 script_vm_func_00210fb0(u8* state) {
    char buf[0x80];
    u32 ret = 0u;

    auto* const fn_2958a0 = reinterpret_cast<u32 (*)()>(0x002958a0u);
    auto* const fn_2971e4 = reinterpret_cast<void (*)(u32, u32)>(0x002971e4u);
    auto* const fn_19dfbc = reinterpret_cast<u32 (*)(u32)>(0x0019dfbcu);
    auto* const fn_259a18 = reinterpret_cast<u32 (*)()>(0x00259a18u);
    auto* const fn_29f088 = reinterpret_cast<void (*)(u32, s32, s32, u32)>(0x0029f088u);
    auto* const fn_2be828 = reinterpret_cast<const char* (*)(u32, u32)>(0x002be828u);
    auto* const fn_2bf86c = reinterpret_cast<void (*)(char*, const char*)>(0x002bf86cu);
    auto* const fn_295904 = reinterpret_cast<void (*)(u32, const char*)>(0x00295904u);
    auto* const fn_295cbc = reinterpret_cast<void (*)(u32, s32)>(0x00295cbcu);
    auto* const fn_2972e8 = reinterpret_cast<void (*)(u32)>(0x002972e8u);
    auto* const fn_28c13c = reinterpret_cast<void (*)()>(0x0028c13cu);
    auto* const fn_263164 = reinterpret_cast<u32 (*)()>(0x00263164u);
    auto* const fn_28c194 = reinterpret_cast<void (*)()>(0x0028c194u);

    switch (*reinterpret_cast<const u32*>(state + 0xd38u)) {
    case 0u:
        if (fn_2958a0() != 0u) {
            fn_2971e4(*reinterpret_cast<const u32*>(state + 0xd08u), 1u);
            *reinterpret_cast<u32*>(state + 0xd38u) += 1u;
        }
        break;
    case 1u:
        if (fn_19dfbc(*reinterpret_cast<const u32*>(state + 0xd08u)) == 2u) {
            *reinterpret_cast<u32*>(state + 0xd38u) += 1u;
            *reinterpret_cast<u32*>(state + 0xd50u) = 0u;
        }
        break;
    case 2u: {
        const u32 pair = *reinterpret_cast<const u32*>(0x004028a0u);
        u16 ids[2];
        ids[0] = static_cast<u16>(pair & 0xffffu);
        ids[1] = static_cast<u16>(pair >> 16);
        u32 idx = *reinterpret_cast<const u32*>(state + 0xd50u);
        const s32 val = *reinterpret_cast<const s32*>(state + 0xd48u + idx * 4u);
        if (val > 0 && fn_259a18() == 0u) {
            fn_29f088(1u, val, -1, 0u);
            const char* const s = fn_2be828(ids[idx], 1u);
            fn_2bf86c(buf, s);
            fn_295904(0u, buf);
            fn_2971e4(*reinterpret_cast<const u32*>(state + 0xd04u), 0xfu);
            *reinterpret_cast<u32*>(state + 0xd38u) = 3u;
            fn_295cbc(ids[idx], val);
            fn_2972e8(1u);
        } else if (fn_259a18() != 0u) {
            *reinterpret_cast<u32*>(state + 0xd38u) = 4u;
        } else {
            idx += 1u;
            *reinterpret_cast<u32*>(state + 0xd50u) = idx;
            *reinterpret_cast<u32*>(state + 0xd38u) = (static_cast<s32>(idx) >= 2) ? 4u : 2u;
        }
        break;
    }
    case 3u:
        if (fn_19dfbc(*reinterpret_cast<const u32*>(state + 0xd04u)) == 2u) {
            const u32 idx = *reinterpret_cast<const u32*>(state + 0xd50u) + 1u;
            *reinterpret_cast<u32*>(state + 0xd50u) = idx;
            *reinterpret_cast<u32*>(state + 0xd38u) = (static_cast<s32>(idx) < 2) ? 2u : 4u;
        }
        break;
    case 4u: {
        const s32 count = *reinterpret_cast<const s32*>(state + 0xd3cu);
        for (s32 i = 0; i < count; ++i) {
            u16* const slot = reinterpret_cast<u16*>(state + 0xd0cu + i * 2);
            if (*slot != 0u) {
                const u16 item = *slot;
                const char* const s = fn_2be828(item, 1u);
                fn_2bf86c(buf, s);
                fn_295904(0u, buf);
                fn_295cbc(item, 1);
                *slot = 0u;
                fn_2971e4(*reinterpret_cast<const u32*>(state + 0xd04u), 0xeu);
                *reinterpret_cast<u32*>(state + 0xd38u) += 1u;
                if (fn_19dfbc(*reinterpret_cast<const u32*>(state + 0xd04u)) == 2u) {
                    *reinterpret_cast<u32*>(state + 0xd38u) -= 1u;
                }
                return ret;
            }
        }
        u32 flags = *reinterpret_cast<const u32*>(state + 0xd58u);
        flags &= ~2u;
        *reinterpret_cast<u32*>(state + 0xd58u) = flags;
        if ((flags & 8u) != 0u) {
            *reinterpret_cast<u32*>(state + 0xd2cu) = 2u;
            *reinterpret_cast<u32*>(state + 0xd38u) = 0u;
            ret = 2u;
        } else if ((flags & 1u) != 0u) {
            *reinterpret_cast<u32*>(state + 0xd2cu) = 3u;
            *reinterpret_cast<u32*>(state + 0xd38u) = 0u;
            ret = 2u;
        } else if ((flags & 4u) != 0u) {
            *reinterpret_cast<u32*>(state + 0xd2cu) = 4u;
            *reinterpret_cast<u32*>(state + 0xd38u) = 0u;
            ret = 2u;
        } else if ((flags & 2u) != 0u) {
            *reinterpret_cast<u32*>(state + 0xd2cu) = 5u;
            *reinterpret_cast<u32*>(state + 0xd38u) = 0u;
            ret = 2u;
        } else {
            *reinterpret_cast<u32*>(state + 0xd38u) = 0xau;
            fn_28c13c();
        }
        break;
    }
    case 5u:
        if (fn_19dfbc(*reinterpret_cast<const u32*>(state + 0xd04u)) == 2u) {
            *reinterpret_cast<u32*>(state + 0xd38u) -= 1u;
        }
        break;
    case 10u:
        if (fn_263164() != 0u) {
            *reinterpret_cast<u32*>(state + 0xd38u) = 0u;
            fn_28c194();
            *reinterpret_cast<u32*>(state + 0xd2cu) = 6u;
            ret = 2u;
        }
        break;
    default:
        break;
    }
    return ret;
}

// DECOMP_FUNC(0x0016dab0, 792)
extern "C" __attribute__((naked)) void func_0016dab0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6ea3, 0xe1a0, 0x50c4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x609c, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0264, 0xbb00, 0x60dc, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x5ff0, 0xe92d\n"
        ".hword 0x1000, 0xe590, 0x2000, 0xe3a0\n"
        ".hword 0x30b2, 0xe0d1, 0x3803, 0xe1a0\n"
        ".hword 0x3003, 0xe093, 0x0046, 0x2a00\n"
        ".hword 0x2001, 0xe252, 0x0257, 0xbb00\n"
        ".hword 0x4048, 0xe590, 0x025a, 0xeb00\n"
        ".hword 0x0000, 0xe354, 0xe00c, 0x028f\n"
        ".hword 0x0c94, 0x0a00, 0x0000, 0xe356\n"
        ".hword 0x4006, 0x1084, 0x0c91, 0x1b00\n"
        ".hword 0xb03c, 0xe590, 0xb3b8, 0xe580\n"
        ".hword 0x4ff1, 0xe280, 0x5000, 0xe3a0\n"
        ".hword 0x6000, 0xe3a0, 0x7004, 0xe590\n"
        ".hword 0x7020, 0xe287, 0x0060, 0xe8a4\n"
        ".hword 0x7010, 0xe257, 0xfffc, 0x1aff\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0x4ff1, 0xe280\n"
        ".hword 0xc004, 0xe590, 0x07e0, 0xe894\n"
        ".hword 0x4008, 0xe284, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0009, 0xe157\n"
        ".hword 0xe007, 0xc1a0, 0x7009, 0xc1a0\n"
        ".hword 0x900e, 0xc1a0, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0x000a, 0xe158\n"
        ".hword 0xe008, 0xc1a0, 0x800a, 0xc1a0\n"
        ".hword 0xa00e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0xefef, 0xe280\n"
        ".hword 0x0180, 0xe88e, 0x7000, 0xe3a0\n"
        ".hword 0x8000, 0xe3a0, 0x0180, 0xe884\n"
        ".hword 0xfaba, 0xebff, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xffdc, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xb901, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffd3, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x3003, 0xe093\n"
        ".hword 0xb001, 0x23a0, 0xb000, 0x33a0\n"
        ".hword 0xb04c, 0xe580, 0x3003, 0xe093\n"
        ".hword 0xb03c, 0x3590, 0xb040, 0x2590\n"
        ".hword 0xb3b8, 0xe580, 0x2003, 0xe252\n"
        ".hword 0x0208, 0xbb00, 0x4d23, 0xe1a0\n"
        ".hword 0x3303, 0xe1a0, 0x2006, 0xe252\n"
        ".hword 0x0204, 0xbb00, 0x5048, 0xe590\n"
        ".hword 0x0004, 0xe155, 0x0c43, 0x1b00\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0xc004, 0xe590\n"
        ".hword 0x3003, 0xe093, 0x4f53, 0x228f\n"
        ".hword 0x4084, 0x328f, 0x2001, 0xe252\n"
        ".hword 0x01f8, 0xbb00, 0xe000, 0xe28f\n"
        ".hword 0xff14, 0xe12f, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xfff5, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xb901, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffed, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x1f00, 0x0f3f\n"
        ".hword 0x0408, 0x0102, 0x0e0b, 0x0d1b\n"
        ".hword 0x0703, 0x170c, 0x0a1d, 0x051e\n"
        ".hword 0x2f10, 0x3b37, 0x3d13, 0x093e\n"
        ".hword 0x061c, 0x1a15, 0x1133, 0x1412\n"
        ".hword 0x2018, 0x353c, 0x1619, 0x303a\n"
        ".hword 0x3231, 0x3427, 0x2d2b, 0x3839\n"
        ".hword 0x3623, 0x212e, 0x2225, 0x2c24\n"
        ".hword 0x282a, 0x2629, 0x5010, 0xe92d\n"
        ".hword 0x01ca, 0xeb00, 0x4050, 0xe24f\n"
        ".hword 0x4006, 0xe7d4, 0xcea3, 0xe1a0\n"
        ".hword 0x3183, 0xe1a0, 0x2003, 0xe252\n"
        ".hword 0x01d0, 0xbb00, 0xa00c, 0xe590\n"
        ".hword 0xb00a, 0xe08b, 0x0002, 0xe35c\n"
        ".hword 0xc009, 0x03a0, 0x01e0, 0x0b00\n"
        ".hword 0x4004, 0xe52d, 0x0001, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x012f, 0x1a00\n"
        ".hword 0x5fb2, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb008, 0xe28b\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0127, 0x1a00\n"
        ".hword 0x5faa, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xba02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0004, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x011e, 0x1a00, 0x5fa1, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xb008, 0xe28b, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x0116, 0x1a00, 0x5f99, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xba02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x0071, 0xea00\n"
    );
};

// DECOMP_FUNC(0x001740b0, 792)
extern "C" __attribute__((naked)) void func_001740b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6ea3, 0xe1a0, 0x50c4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x609c, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0264, 0xbb00, 0x60dc, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x5ff0, 0xe92d\n"
        ".hword 0x1000, 0xe590, 0x2000, 0xe3a0\n"
        ".hword 0x30b2, 0xe0d1, 0x3803, 0xe1a0\n"
        ".hword 0x3003, 0xe093, 0x0046, 0x2a00\n"
        ".hword 0x2001, 0xe252, 0x0257, 0xbb00\n"
        ".hword 0x4048, 0xe590, 0x025a, 0xeb00\n"
        ".hword 0x0000, 0xe354, 0xe00c, 0x028f\n"
        ".hword 0x0c94, 0x0a00, 0x0000, 0xe356\n"
        ".hword 0x4006, 0x1084, 0x0c91, 0x1b00\n"
        ".hword 0xb03c, 0xe590, 0xb3b8, 0xe580\n"
        ".hword 0x4ff1, 0xe280, 0x5000, 0xe3a0\n"
        ".hword 0x6000, 0xe3a0, 0x7004, 0xe590\n"
        ".hword 0x7020, 0xe287, 0x0060, 0xe8a4\n"
        ".hword 0x7010, 0xe257, 0xfffc, 0x1aff\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0x4ff1, 0xe280\n"
        ".hword 0xc004, 0xe590, 0x07e0, 0xe894\n"
        ".hword 0x4008, 0xe284, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0009, 0xe157\n"
        ".hword 0xe007, 0xc1a0, 0x7009, 0xc1a0\n"
        ".hword 0x900e, 0xc1a0, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0x000a, 0xe158\n"
        ".hword 0xe008, 0xc1a0, 0x800a, 0xc1a0\n"
        ".hword 0xa00e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0xefef, 0xe280\n"
        ".hword 0x0180, 0xe88e, 0x7000, 0xe3a0\n"
        ".hword 0x8000, 0xe3a0, 0x0180, 0xe884\n"
        ".hword 0xfaba, 0xebff, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xffdc, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xba01, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffd3, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x3003, 0xe093\n"
        ".hword 0xb001, 0x23a0, 0xb000, 0x33a0\n"
        ".hword 0xb04c, 0xe580, 0x3003, 0xe093\n"
        ".hword 0xb03c, 0x3590, 0xb040, 0x2590\n"
        ".hword 0xb3b8, 0xe580, 0x2003, 0xe252\n"
        ".hword 0x0208, 0xbb00, 0x4d23, 0xe1a0\n"
        ".hword 0x3303, 0xe1a0, 0x2006, 0xe252\n"
        ".hword 0x0204, 0xbb00, 0x5048, 0xe590\n"
        ".hword 0x0004, 0xe155, 0x0c43, 0x1b00\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0xc004, 0xe590\n"
        ".hword 0x3003, 0xe093, 0x4f53, 0x228f\n"
        ".hword 0x4084, 0x328f, 0x2001, 0xe252\n"
        ".hword 0x01f8, 0xbb00, 0xe000, 0xe28f\n"
        ".hword 0xff14, 0xe12f, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xfff5, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xba01, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffed, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x1f00, 0x0f3f\n"
        ".hword 0x0408, 0x0102, 0x0e0b, 0x0d1b\n"
        ".hword 0x0703, 0x170c, 0x0a1d, 0x051e\n"
        ".hword 0x2f10, 0x3b37, 0x3d13, 0x093e\n"
        ".hword 0x061c, 0x1a15, 0x1133, 0x1412\n"
        ".hword 0x2018, 0x353c, 0x1619, 0x303a\n"
        ".hword 0x3231, 0x3427, 0x2d2b, 0x3839\n"
        ".hword 0x3623, 0x212e, 0x2225, 0x2c24\n"
        ".hword 0x282a, 0x2629, 0x5010, 0xe92d\n"
        ".hword 0x01ca, 0xeb00, 0x4050, 0xe24f\n"
        ".hword 0x4006, 0xe7d4, 0xcea3, 0xe1a0\n"
        ".hword 0x3183, 0xe1a0, 0x2003, 0xe252\n"
        ".hword 0x01d0, 0xbb00, 0xa00c, 0xe590\n"
        ".hword 0xb00a, 0xe08b, 0x0002, 0xe35c\n"
        ".hword 0xc009, 0x03a0, 0x01e0, 0x0b00\n"
        ".hword 0x4004, 0xe52d, 0x0001, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x012f, 0x1a00\n"
        ".hword 0x5fb2, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb008, 0xe28b\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0127, 0x1a00\n"
        ".hword 0x5faa, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xbb02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0004, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x011e, 0x1a00, 0x5fa1, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xb008, 0xe28b, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x0116, 0x1a00, 0x5f99, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xbb02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x0071, 0xea00\n"
    );
};

// DECOMP_FUNC(0x0017a6b0, 792)
extern "C" __attribute__((naked)) void func_0017a6b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6ea3, 0xe1a0, 0x50c4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x609c, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0264, 0xbb00, 0x60dc, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x5ff0, 0xe92d\n"
        ".hword 0x1000, 0xe590, 0x2000, 0xe3a0\n"
        ".hword 0x30b2, 0xe0d1, 0x3803, 0xe1a0\n"
        ".hword 0x3003, 0xe093, 0x0046, 0x2a00\n"
        ".hword 0x2001, 0xe252, 0x0257, 0xbb00\n"
        ".hword 0x4048, 0xe590, 0x025a, 0xeb00\n"
        ".hword 0x0000, 0xe354, 0xe00c, 0x028f\n"
        ".hword 0x0c94, 0x0a00, 0x0000, 0xe356\n"
        ".hword 0x4006, 0x1084, 0x0c91, 0x1b00\n"
        ".hword 0xb03c, 0xe590, 0xb3b8, 0xe580\n"
        ".hword 0x4ff1, 0xe280, 0x5000, 0xe3a0\n"
        ".hword 0x6000, 0xe3a0, 0x7004, 0xe590\n"
        ".hword 0x7020, 0xe287, 0x0060, 0xe8a4\n"
        ".hword 0x7010, 0xe257, 0xfffc, 0x1aff\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0x4ff1, 0xe280\n"
        ".hword 0xc004, 0xe590, 0x07e0, 0xe894\n"
        ".hword 0x4008, 0xe284, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0009, 0xe157\n"
        ".hword 0xe007, 0xc1a0, 0x7009, 0xc1a0\n"
        ".hword 0x900e, 0xc1a0, 0x0007, 0xe155\n"
        ".hword 0xe005, 0xc1a0, 0x5007, 0xc1a0\n"
        ".hword 0x700e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0x000a, 0xe158\n"
        ".hword 0xe008, 0xc1a0, 0x800a, 0xc1a0\n"
        ".hword 0xa00e, 0xc1a0, 0x0008, 0xe156\n"
        ".hword 0xe006, 0xc1a0, 0x6008, 0xc1a0\n"
        ".hword 0x800e, 0xc1a0, 0xefef, 0xe280\n"
        ".hword 0x0180, 0xe88e, 0x7000, 0xe3a0\n"
        ".hword 0x8000, 0xe3a0, 0x0180, 0xe884\n"
        ".hword 0xfaba, 0xebff, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xffdc, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xba02, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffd3, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x3003, 0xe093\n"
        ".hword 0xb001, 0x23a0, 0xb000, 0x33a0\n"
        ".hword 0xb04c, 0xe580, 0x3003, 0xe093\n"
        ".hword 0xb03c, 0x3590, 0xb040, 0x2590\n"
        ".hword 0xb3b8, 0xe580, 0x2003, 0xe252\n"
        ".hword 0x0208, 0xbb00, 0x4d23, 0xe1a0\n"
        ".hword 0x3303, 0xe1a0, 0x2006, 0xe252\n"
        ".hword 0x0204, 0xbb00, 0x5048, 0xe590\n"
        ".hword 0x0004, 0xe155, 0x0c43, 0x1b00\n"
        ".hword 0xb000, 0xe3a0, 0xc008, 0xe590\n"
        ".hword 0xc004, 0xe52d, 0xc004, 0xe590\n"
        ".hword 0x3003, 0xe093, 0x4f53, 0x228f\n"
        ".hword 0x4084, 0x328f, 0x2001, 0xe252\n"
        ".hword 0x01f8, 0xbb00, 0xe000, 0xe28f\n"
        ".hword 0xff14, 0xe12f, 0xb010, 0xe28b\n"
        ".hword 0xc010, 0xe25c, 0xfff5, 0x1aff\n"
        ".hword 0xc004, 0xe49d, 0xa004, 0xe590\n"
        ".hword 0xba02, 0xe28b, 0xb00a, 0xe04b\n"
        ".hword 0xc010, 0xe25c, 0xffed, 0x1aff\n"
        ".hword 0x2000, 0xe590, 0x0002, 0xe041\n"
        ".hword 0x0002, 0xe240, 0x5ff0, 0xe8bd\n"
        ".hword 0xff1e, 0xe12f, 0x1f00, 0x0f3f\n"
        ".hword 0x0408, 0x0102, 0x0e0b, 0x0d1b\n"
        ".hword 0x0703, 0x170c, 0x0a1d, 0x051e\n"
        ".hword 0x2f10, 0x3b37, 0x3d13, 0x093e\n"
        ".hword 0x061c, 0x1a15, 0x1133, 0x1412\n"
        ".hword 0x2018, 0x353c, 0x1619, 0x303a\n"
        ".hword 0x3231, 0x3427, 0x2d2b, 0x3839\n"
        ".hword 0x3623, 0x212e, 0x2225, 0x2c24\n"
        ".hword 0x282a, 0x2629, 0x5010, 0xe92d\n"
        ".hword 0x01ca, 0xeb00, 0x4050, 0xe24f\n"
        ".hword 0x4006, 0xe7d4, 0xcea3, 0xe1a0\n"
        ".hword 0x3183, 0xe1a0, 0x2003, 0xe252\n"
        ".hword 0x01d0, 0xbb00, 0xa00c, 0xe590\n"
        ".hword 0xb00a, 0xe08b, 0x0002, 0xe35c\n"
        ".hword 0xc009, 0x03a0, 0x01e0, 0x0b00\n"
        ".hword 0x4004, 0xe52d, 0x0001, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x012f, 0x1a00\n"
        ".hword 0x5fb2, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb008, 0xe28b\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0127, 0x1a00\n"
        ".hword 0x5faa, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xba01, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0004, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x011e, 0x1a00, 0x5fa1, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xb008, 0xe28b, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x0116, 0x1a00, 0x5f99, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xba01, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x0071, 0xea00\n"
    );
};

// DECOMP_FUNC(0x002bad80, 796)
extern "C" u32* engine_func_002bad80(u32* out, u32 key) {
    out[0] = key;
    u32 res = 0x164a3u;
    const u32 hi = key & 0x3fc00u;
    const u32 r3 = hi >> 10;
    const u32 r2 = key & 0x3ffu;

    auto* const fn_155d20 = reinterpret_cast<s32 (*)(u32*)>(0x00155d20u);
    auto* const fn_2c14f4 = reinterpret_cast<void (*)(s32, u32)>(0x002c14f4u);

    if (hi == 0xd000u) {
        if (r2 >= 100u && r2 < 300u) {
            if (key == 0xe0a0d0a9u) {
                res = 0u;
            } else {
                u32 tmp = 0u;
                const s32 rc = fn_155d20(&tmp);
                if (rc < 0) {
                    fn_2c14f4(rc, 0u);
                }
                if (tmp != 0xd909u) {
                    res = tmp;
                }
            }
        } else if (key == 0xc920d019u) {
            res = 0x16afau;
        } else if (key == 0xc8a0d018u) {
            res = 0x17ffeu;
        } else if (key == 0xc920d017u) {
            res = 0x16afbu;
        } else if (key == 0xc960d00cu) {
            res = 0x16afdu;
        } else if (key == 0xc960d01bu) {
            res = 0x16afcu;
        } else {
            res = 0u;
        }
    } else if (hi == 0xa000u) {
        res = 0x169b8u + r2;
    } else if (hi == 0xb800u) {
        res = 0x16a1cu + r2;
    } else if (key == 0xc8a08035u) {
        res = 0x17f36u;
    } else if (hi == 0x4400u) {
        if (r2 >= 0x104u && r2 < 0x118u) {
            res = 0x16f79u;
        } else if (r2 >= 0x118u && r2 < 0x154u) {
            res = 0x16f7au;
        } else if (r2 >= 0x186u && r2 < 0x190u) {
            res = 0x17f3fu;
        } else if ((r2 >= 0xdcu && r2 <= 0xe5u) || (r2 >= 0x64u && r2 <= 0xb3u)) {
            res = 0x16f78u;
        } else {
            res = 0x16f7fu;
        }
    } else if (r3 == 0x4eu && r2 >= 0x100u) {
        switch (key) {
        case 0xc8a13900u:
            res = 0x16440u;
            break;
        case 0xc8a13901u:
            res = 0x16441u;
            break;
        case 0xc8a13902u:
            res = 0x16442u;
            break;
        case 0xc8a13904u:
            res = 0x16443u;
            break;
        case 0xc8a13905u:
            break;
        case 0xc8a13906u:
            res = 0x16446u;
            break;
        case 0xc8a13908u:
            res = 0x16b43u;
            break;
        case 0xc9413910u:
            res = 0x16379u;
            break;
        case 0xc9413911u:
            res = 0x167c4u;
            break;
        case 0xc9413912u:
            res = 0x16957u;
            break;
        case 0xc961391au:
            res = 0x17fffu;
            break;
        case 0xf9613903u:
            res = 0x16447u;
            break;
        default:
            res = 0u;
            break;
        }
    } else {
        res = 0u;
    }

    out[1] = res;
    return out;
}

// DECOMP_FUNC(0x00221214, 816)
extern "C" u32 script_vm_func_00221214() {
    auto* const fn_2c0ac8 = reinterpret_cast<u8* (*)()>(0x002c0ac8u);
    auto* const fn_2bf6d0 = reinterpret_cast<const u8* (*)(u32, u32)>(0x002bf6d0u);
    auto* const fn_29e2f4 = reinterpret_cast<s16 (*)(s16, s16, s16, s16)>(0x0029e2f4u);
    auto* const fn_29d8fc = reinterpret_cast<u32 (*)(s16)>(0x0029d8fcu);
    auto* const fn_2b9008 = reinterpret_cast<void (*)()>(0x002b9008u);
    auto* const fn_2b91c4 = reinterpret_cast<void (*)(u32)>(0x002b91c4u);
    auto* const fn_29c660 = reinterpret_cast<void (*)(u32, u32, s32)>(0x0029c660u);
    auto* const fn_289924 = reinterpret_cast<u32 (*)()>(0x00289924u);

    u8* const s = fn_2c0ac8();
    s32* const s_i32 = reinterpret_cast<s32*>(s);
    s_i32[0x20 / 4] = (s_i32[0x20 / 4] + 1) % 60;

    switch (static_cast<u32>(s_i32[0x04 / 4])) {
    case 0u: {
        s32 a18 = s_i32[0x18 / 4] + 1;
        s32 a1c = s_i32[0x1c / 4] + 1;
        s_i32[0x18 / 4] = a18;
        s_i32[0x1c / 4] = a1c;
        s32 sub = s_i32[0x08 / 4];
        if (a18 >= 8) {
            sub += 1;
            s_i32[0x18 / 4] = 0;
            s_i32[0x08 / 4] = sub;
            s_i32[0x1c / 4] = 0;
        }
        if (sub == 5) {
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 1;
            s_i32[0x08 / 4] = 0;
            const u8* const rect = fn_2bf6d0(0x2du, 0x11u);
            const u8* const sub_rect = *reinterpret_cast<const u8* const*>(rect + 0x0cu);
            const s16 p0 = static_cast<s16>(*reinterpret_cast<const u16*>(rect + 0x08u));
            const s16 p1 = static_cast<s16>(*reinterpret_cast<const u16*>(rect + 0x0au));
            const s16 p2 = static_cast<s16>(*reinterpret_cast<const u16*>(sub_rect + 0x00u));
            const s16 p3 = static_cast<s16>(*reinterpret_cast<const u16*>(sub_rect + 0x02u));
            *reinterpret_cast<s16*>(s + 0x14u) = fn_29e2f4(
                static_cast<s16>(p0 - 0x10),
                static_cast<s16>(p1 - 0x10),
                static_cast<s16>(p3 + 0x20),
                static_cast<s16>(p2 + 0x20));
        }
        break;
    }
    case 1u: {
        const u32 st = fn_29d8fc(*reinterpret_cast<const s16*>(s + 0x14u));
        s_i32[0x18 / 4] = (s_i32[0x18 / 4] + 1) % 15;
        s_i32[0x1c / 4] = (s_i32[0x1c / 4] + 1) % 60;
        if (st == 2u) {
            s_i32[0x18 / 4] = 0;
        } else if (st == 6u) {
            fn_2b9008();
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 2;
            s_i32[0x08 / 4] = 0;
            fn_2b91c4(0x010000cdu);
        }
        break;
    }
    case 2u: {
        const s32 a18 = s_i32[0x18 / 4] + 1;
        s_i32[0x18 / 4] = a18;
        if (a18 > 8) {
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 3;
            s_i32[0x08 / 4] = 0;
        }
        break;
    }
    case 3u: {
        const s32 a1c = s_i32[0x1c / 4] + 1;
        s_i32[0x1c / 4] = a1c;
        if (a1c > 4) {
            s_i32[0x18 / 4] = (s_i32[0x18 / 4] + 1) % 4;
            s_i32[0x1c / 4] = 0;
        }
        const s32 sub = s_i32[0x08 / 4] + 1;
        s_i32[0x08 / 4] = sub;
        if (sub > 90) {
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 4;
            s_i32[0x08 / 4] = 0;
        }
        break;
    }
    case 4u: {
        const s32 a1c = s_i32[0x1c / 4] + 1;
        s_i32[0x1c / 4] = a1c;
        if (a1c > 8) {
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 5;
            s_i32[0x08 / 4] = 0;
        }
        break;
    }
    case 5u: {
        if (s_i32[0x18 / 4] < 8) {
            s_i32[0x18 / 4] += 1;
        } else {
            s_i32[0x1c / 4] = (s_i32[0x1c / 4] + 1) % 12;
        }
        const s32 sub = s_i32[0x08 / 4] + 1;
        s_i32[0x08 / 4] = sub;
        if (sub > 56) {
            s_i32[0x18 / 4] = 0;
            s_i32[0x1c / 4] = 0;
            s_i32[0x04 / 4] = 6;
            s_i32[0x08 / 4] = 0;
            fn_29c660(0u, 0x1eu, -1);
            fn_29c660(1u, 0x1eu, -1);
        }
        break;
    }
    case 6u:
        if (fn_289924() != 0u) {
            const s32 sub = s_i32[0x08 / 4] + 1;
            s_i32[0x08 / 4] = sub;
            if (sub > 10) {
                s_i32[0x18 / 4] = 0;
                s_i32[0x1c / 4] = 0;
                s_i32[0x04 / 4] = 7;
                s_i32[0x08 / 4] = 0;
            }
        }
        break;
    default:
        break;
    }

    return 0u;
}

static s32 step_toward_25b98c(s32* val, s32 target) {
    s32 cur = *val;
    if (cur < target) {
        cur += 2;
        if (cur > target) {
            cur = target;
        }
        *val = cur;
    } else if (cur > target) {
        cur -= 2;
        if (cur < target) {
            cur = target;
        }
        *val = cur;
    }
    return *val;
}

// DECOMP_FUNC(0x0025b98c, 824)
extern "C" void func_0025b98c() {
    u8* const g1 = reinterpret_cast<u8*>(0x0049fb1cu);
    if (g1[0x2cu] != 0u) {
        return;
    }

    auto* const fn_24f1f8 = reinterpret_cast<u32 (*)()>(0x0024f1f8u);
    auto* const fn_24ae90 = reinterpret_cast<void (*)(u32)>(0x0024ae90u);
    auto* const fn_24ae7c = reinterpret_cast<void (*)(u32)>(0x0024ae7cu);
    auto* const fn_1dd0d8 = reinterpret_cast<void (*)(u32, u32, u32, u32, float, float)>(0x001dd0d8u);
    auto* const fn_1dd038 = reinterpret_cast<void (*)(u32, u32, u32, u32, float, float)>(0x001dd038u);

    u8* const r7 = g1 - 0x200u;
    const u32 mode = *reinterpret_cast<const u32*>(r7 + 0x3a8u);
    if (fn_24f1f8() != 0u || mode == 0u) {
        fn_24ae90(0u);
        fn_24ae7c(0u);
        return;
    }

    if (mode == 1u || mode == 2u) {
        if (mode == 1u) {
            fn_24ae7c(1u);
        } else {
            fn_24ae90(1u);
        }
        const u32 r = *reinterpret_cast<const u32*>(r7 + 0x3c0u);
        const u32 g = *reinterpret_cast<const u32*>(r7 + 0x3c4u);
        const u32 b = *reinterpret_cast<const u32*>(r7 + 0x3c8u);
        const u32 a = *reinterpret_cast<const u32*>(r7 + 0x3b8u);
        const u32 rgba = a | (b << 8) | (g << 16) | (r << 24);
        const u32 flag = (*reinterpret_cast<const u32*>(r7 + 0x3bcu) != 0u) ? 1u : 0u;
        const u32 h = *reinterpret_cast<const u32*>(r7 + 0x3b4u);
        const float x = static_cast<float>(*reinterpret_cast<const s32*>(r7 + 0x3acu));
        const float y = static_cast<float>(*reinterpret_cast<const s32*>(r7 + 0x3b0u));
        if (mode == 1u) {
            fn_1dd0d8(h, rgba, flag, 1u, x, y);
            fn_24ae90(0u);
        } else {
            fn_1dd038(h, rgba, flag, 1u, x, y);
            fn_24ae7c(0u);
        }
        return;
    }

    s32 r6 = (g1[0x28u] != 0u) ? -2 : static_cast<s32>(*reinterpret_cast<const s16*>(g1 + 0x24u));
    s32 alpha = *reinterpret_cast<const s32*>(r7 + 0x3b8u);
    fn_24ae90(1u);

    u32 r5 = 2u;
    if (*reinterpret_cast<const s32*>(r7) < 100) {
        s32* const g2_38 = reinterpret_cast<s32*>(0x00448c58u + 0x38u);
        if (r6 >= -2 && r6 <= 2) {
            s32 target = 32;
            if (r6 == -1) {
                target = -16;
            } else if (r6 == 0) {
                target = 0;
                r5 = 3u;
            } else if (r6 == 1) {
                target = 16;
                r5 = 3u;
            } else if (r6 == 2) {
                target = 32;
                r5 = 3u;
            }
            alpha += step_toward_25b98c(g2_38, target);
        }
        if (alpha < 0) {
            alpha = 0;
        } else if (alpha > 255) {
            alpha = 255;
        }
    }

    const u32 r = *reinterpret_cast<const u32*>(r7 + 0x3c0u);
    const u32 g = *reinterpret_cast<const u32*>(r7 + 0x3c4u);
    const u32 b = *reinterpret_cast<const u32*>(r7 + 0x3c8u);
    const u32 rgba = static_cast<u32>(alpha) | (b << 8) | (g << 16) | (r << 24);
    const u32 h = *reinterpret_cast<const u32*>(r7 + 0x3b4u);
    const float x = static_cast<float>(*reinterpret_cast<const s32*>(r7 + 0x3acu)) + 2.0f;
    const float y = static_cast<float>(*reinterpret_cast<const s32*>(r7 + 0x3b0u)) + 2.0f;
    fn_1dd038(h, rgba, 1u, r5, x, y);
    fn_24ae7c(0u);
}

// DECOMP_FUNC(0x002c68bc, 824)
extern "C" __attribute__((naked)) void func_002c68bc() {
    asm volatile(
        ".arm\n"
        ".hword 0xb5f8, 0x0005, 0x000e, 0x0017\n"
        ".hword 0x2b00, 0xd007, 0x0038, 0x4358\n"
        ".hword 0x1944, 0x1be4, 0x0020, 0x47b0\n"
        ".hword 0x42a5, 0xd1fa, 0x0028, 0x3808\n"
        ".hword 0xbdf8, 0xffff, 0x4770, 0x00c8\n"
        ".hword 0x4901, 0x1840, 0x4770, 0x0000\n"
        ".hword 0xfce4, 0x004e, 0xb5ff, 0x0004\n"
        ".hword 0xb081, 0x3024, 0x000d, 0x9000\n"
        ".hword 0x6821, 0x0688, 0xd504, 0x2210\n"
        ".hword 0x69e0, 0x4391, 0x6021, 0xe000\n"
        ".hword 0x2001, 0x42a8, 0xdd01, 0x1b47\n"
        ".hword 0xe000, 0x2700, 0x9804, 0x69a1\n"
        ".hword 0x197a, 0x1810, 0x1a08, 0x61a0\n"
        ".hword 0x6820, 0x06c0, 0xd402, 0x0020\n"
        ".hword 0xf000, 0xf84e, 0x2600, 0xe008\n"
        ".hword 0x9803, 0x6862, 0x68a1, 0x5d80\n"
        ".hword 0x4790, 0x6a20, 0x1c40, 0x1c76\n"
        ".hword 0x6220, 0x9804, 0x4286, 0xdbf3\n"
        ".hword 0x6820, 0x06c0, 0xd50a, 0x0020\n"
        ".hword 0xf000, 0xf83a, 0xe006, 0x6862\n"
        ".hword 0x68a1, 0x2030, 0x4790, 0x6a20\n"
        ".hword 0x1c40, 0x6220, 0x0038, 0x1e7f\n"
        ".hword 0x2800, 0xdcf4, 0xe007, 0x9800\n"
        ".hword 0x6862, 0x68a1, 0x5d40, 0x4790\n"
        ".hword 0x6a20, 0x1c40, 0x6220, 0x0028\n"
        ".hword 0x1e6d, 0x2800, 0xdcf3, 0x0020\n"
        ".hword 0xf000, 0xf834, 0x6820, 0x0600\n"
        ".hword 0xd502, 0x2002, 0xb005, 0xbdf0\n"
        ".hword 0x2001, 0xe7fb, 0x6809, 0x054a\n"
        ".hword 0xd502, 0x0600, 0x1600, 0x4770\n"
        ".hword 0x05c9, 0xd5fc, 0x0400, 0x1400\n"
        ".hword 0x4770, 0x6809, 0x054a, 0xd502\n"
        ".hword 0x0600, 0x0e00, 0x4770, 0x05c9\n"
        ".hword 0xd5fc, 0x0400, 0x0c00, 0x4770\n"
        ".hword 0xb570, 0x6985, 0x0004, 0x6800\n"
        ".hword 0x06c1, 0xd501, 0x2630, 0xe000\n"
        ".hword 0x2620, 0x07c0, 0xd007, 0xbd70\n"
        ".hword 0x6862, 0x68a1, 0x0030, 0x4790\n"
        ".hword 0x6a20, 0x1c40, 0x6220, 0x1e6d\n"
        ".hword 0xd5f6, 0xbd70, 0xb570, 0x6985\n"
        ".hword 0x0004, 0x6800, 0x07c0, 0xd107\n"
        ".hword 0xbd70, 0x6862, 0x68a1, 0x2020\n"
        ".hword 0x4790, 0x6a20, 0x1c40, 0x6220\n"
        ".hword 0x1e6d, 0xd5f6, 0xbd70, 0x680a\n"
        ".hword 0x7010, 0x1c52, 0x600a, 0x4770\n"
        ".hword 0x6901, 0x1c4a, 0x6102, 0x7808\n"
        ".hword 0x4770, 0xb500, 0xb08f, 0x9102\n"
        ".hword 0x2100, 0x9105, 0x4905, 0x9301\n"
        ".hword 0x4479, 0x9103, 0x0011, 0x9004\n"
        ".hword 0x4668, 0xf639, 0xfcf1, 0xb00f\n"
        ".hword 0xbd00, 0x0000, 0xffe5, 0xffff\n"
        ".hword 0xb570, 0x0006, 0x424a, 0x0008\n"
        ".hword 0x4390, 0xd00f, 0x202a, 0x1c74\n"
        ".hword 0x2500, 0x7030, 0xf000, 0xe8c4\n"
        ".hword 0x0003, 0x00a9, 0x2000, 0x585a\n"
        ".hword 0x0f11, 0x0112, 0x2909, 0xd92d\n"
        ".hword 0x3157, 0xe02c, 0x2904, 0xd013\n"
        ".hword 0xdc04, 0x2901, 0xd008, 0x2902\n"
        ".hword 0xd104, 0xe009, 0x2908, 0xd00f\n"
        ".hword 0x2910, 0xd011, 0x2000, 0xbd70\n"
        ".hword 0xf000, 0xe8aa, 0x6800, 0xe00e\n"
        ".hword 0xf000, 0xe8a6, 0x6840, 0xe00a\n"
        ".hword 0xf000, 0xe8a2, 0x6880, 0xe006\n"
        ".hword 0xf000, 0xe89e, 0x68c0, 0xe002\n"
        ".hword 0xf000, 0xe89a, 0x6900, 0x2800\n"
        ".hword 0xd006, 0x0880, 0x0080, 0x0001\n"
        ".hword 0x3940, 0x6bc9, 0x1808, 0xbd70\n"
        ".hword 0xa045, 0xbd70, 0x3130, 0x7021\n"
        ".hword 0x1c64, 0x1c40, 0x2808, 0xdbc7\n"
        ".hword 0x1c6d, 0x2d05, 0xdbc1, 0x2000\n"
        ".hword 0x7020, 0x0030, 0xbd70, 0xb5f8\n"
        ".hword 0x2900, 0xd001, 0x094b, 0xd001\n"
        ".hword 0x2000, 0xbdf8, 0x2a00, 0xd005\n"
        ".hword 0x7813, 0x2b2a, 0xd005, 0xf000\n"
        ".hword 0xf824, 0xbdf8, 0xf7ff, 0xffa0\n"
        ".hword 0xbdf8, 0x000f, 0x1c55, 0x2400\n"
        ".hword 0x9000, 0x2600, 0x0031, 0x7828\n"
        ".hword 0x1c6d, 0x2839, 0xd801, 0x3830\n"
        ".hword 0xe000, 0x3857, 0x0136, 0x4306\n"
        ".hword 0x1c49, 0x2908, 0xdbf3, 0x2001\n"
        ".hword 0x40a0, 0x4238, 0xd003, 0xf000\n"
        ".hword 0xe858, 0x00a1, 0x5046, 0x1c64\n"
        ".hword 0x2c05, 0xdbe6, 0x9800, 0x0039\n"
        ".hword 0xe7dc, 0xb5f8, 0x0006, 0x000c\n"
        ".hword 0x0015, 0x0788, 0xd50a, 0x4823\n"
        ".hword 0x0011, 0x4478, 0xf671, 0xeb4e\n"
        ".hword 0x0007, 0xd03b, 0xf000, 0xe840\n"
        ".hword 0x1c7f, 0x6047, 0x07e0, 0xd00a\n"
        ".hword 0x481c, 0x0029, 0x4478, 0x381a\n"
        ".hword 0x46c0, 0x46c0, 0x0007, 0xd02d\n"
        ".hword 0xf000, 0xe832, 0x6007, 0x0760\n"
        ".hword 0xd50a, 0x4816, 0x0029, 0x4478\n"
        ".hword 0x3834, 0x46c0, 0x46c0, 0x0007\n"
        ".hword 0xd020, 0xf000, 0xe826, 0x6087\n"
        ".hword 0x0720, 0xd50a, 0x480f, 0x0029\n"
        ".hword 0x4478, 0x384e, 0xf686, 0xeea6\n"
        ".hword 0x0007, 0xd013, 0xf000, 0xe818\n"
        ".hword 0x60c7, 0x06e0, 0xd50a, 0x4809\n"
        ".hword 0x0029, 0x4478, 0x3868, 0x46c0\n"
        ".hword 0x46c0, 0x0005, 0xd006, 0xf000\n"
        ".hword 0xe80c, 0x6105, 0x0021, 0x0030\n"
        ".hword 0xf7ff, 0xff36, 0xbdf8, 0x0000\n"
        ".hword 0x0043, 0x0000, 0x361a, 0x0016\n"
    );
};

// DECOMP_FUNC(0x003a2e64, 832)
extern "C" void shop_func_003a2e64(u8* state) {
    auto* const fn_291018 = reinterpret_cast<u32 (*)(u32, const char*)>(0x00291018u);
    auto* const fn_2971e4 = reinterpret_cast<void (*)(u32, u32)>(0x002971e4u);
    auto* const fn_19dfbc = reinterpret_cast<u32 (*)(u32)>(0x0019dfbcu);
    auto* const fn_27f10c = reinterpret_cast<u32 (*)()>(0x0027f10cu);
    auto* const fn_232a48 = reinterpret_cast<void (*)()>(0x00232a48u);
    auto* const fn_297128 = reinterpret_cast<void (*)()>(0x00297128u);
    auto* const fn_2a0f88 = reinterpret_cast<u32 (*)()>(0x002a0f88u);
    auto* const fn_2333d4 = reinterpret_cast<void (*)(u8*, u32)>(0x002333d4u);
    auto* const fn_2b8b78 = reinterpret_cast<void (*)(u32)>(0x002b8b78u);
    auto* const fn_2b9220 = reinterpret_cast<void (*)(u8*, u32)>(0x002b9220u);
    auto* const fn_2bef70 = reinterpret_cast<u32 (*)(u8*)>(0x002bef70u);
    auto* const fn_2bef7c = reinterpret_cast<u32 (*)(u8*)>(0x002bef7cu);
    auto* const fn_2313d4 = reinterpret_cast<void (*)(u8*, u32, u32)>(0x002313d4u);
    auto* const fn_29e8c0 = reinterpret_cast<void (*)(u32, u32)>(0x0029e8c0u);
    auto* const fn_230ae8 = reinterpret_cast<void (*)(u8*, u8*)>(0x00230ae8u);
    auto* const fn_2335a4 = reinterpret_cast<void (*)(u8*)>(0x002335a4u);
    auto* const fn_2334d8 = reinterpret_cast<void (*)(u8*, u32)>(0x002334d8u);
    auto* const fn_2337a0 = reinterpret_cast<u32 (*)(u8*)>(0x002337a0u);
    auto* const fn_2923d0 = reinterpret_cast<void (*)(u32)>(0x002923d0u);
    auto* const fn_29c6dc = reinterpret_cast<void (*)(u32, u32)>(0x0029c6dcu);
    auto* const fn_29c68c = reinterpret_cast<u32 (*)()>(0x0029c68cu);
    auto* const fn_3a1594 = reinterpret_cast<void (*)(u8*)>(0x003a1594u);
    auto* const fn_2339e8 = reinterpret_cast<void (*)(u32)>(0x002339e8u);
    auto* const fn_2339ac = reinterpret_cast<void (*)(u8*)>(0x002339acu);
    auto* const fn_2b9008 = reinterpret_cast<void (*)()>(0x002b9008u);

    const u32 op = *reinterpret_cast<const u32*>(state + 8u);
    switch (op) {
    case 0u: {
        const u32 id = fn_291018(*reinterpret_cast<const u32*>(state + 0x160u), "shop_Kantei1");
        fn_2971e4(*reinterpret_cast<const u32*>(state + 0x168u), id);
        (void)fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u));
        *reinterpret_cast<u32*>(state + 0x0cu) = 0u;
        *reinterpret_cast<u32*>(state + 0x15d58u) = 0u;
        *reinterpret_cast<u32*>(state + 0x15d5cu) = 0u;
        *reinterpret_cast<u32*>(state + 0x15d60u) = 0u;
        *reinterpret_cast<u8*>(state + 0x15d64u) = 0u;
        *reinterpret_cast<u8*>(state + 0x15d65u) = 0u;
        *reinterpret_cast<s32*>(state + 0x15d68u) = -1;
        *reinterpret_cast<u32*>(state + 8u) = 1u;
        break;
    }
    case 1u: {
        (void)fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u));
        const s32 cnt = *reinterpret_cast<const s32*>(state + 0x0cu) + 1;
        *reinterpret_cast<s32*>(state + 0x0cu) = cnt;
        if (cnt < 10) {
            return;
        }
        if (fn_27f10c() == 0u && fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u)) != 2u) {
            return;
        }
        fn_232a48();
        fn_297128();
        *reinterpret_cast<u32*>(state + 8u) = 2u;
        *reinterpret_cast<u32*>(state + 0x0cu) = 0u;
        break;
    }
    case 2u: {
        if (fn_2a0f88() == 0u) {
            return;
        }
        const u32 id = fn_291018(*reinterpret_cast<const u32*>(state + 0x160u), "shop_Kantei2");
        fn_2971e4(*reinterpret_cast<const u32*>(state + 0x168u), id);
        (void)fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u));
        fn_2333d4(state + 0x3a8u, 0u);
        fn_2b8b78(0x77u);
        *reinterpret_cast<u32*>(state + 8u) = 3u;
        break;
    }
    case 3u: {
        u8* const r6 = state + 0x3c8u;
        fn_2b9220(r6, 0u);
        const u32 r7 = fn_2bef70(r6);
        const u32 r1 = fn_2bef7c(r6);
        fn_2313d4(state + 0x380u, r1, r7);
        (void)fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u));
        if (static_cast<s8>(r6[0x8au]) == 0) {
            return;
        }
        fn_29e8c0(*reinterpret_cast<const u32*>(state + 0x15d20u), 0u);
        *reinterpret_cast<u32*>(state + 8u) = 4u;
        break;
    }
    case 4u: {
        (void)fn_19dfbc(*reinterpret_cast<const u32*>(state + 0x168u));
        u8* const r7 = state + 0x9ca8u;
        fn_230ae8(state + 0x828u, r7);
        u8* const vobj = *reinterpret_cast<u8* const*>(state + 0x85cu);
        const u32* const vtable = *reinterpret_cast<const u32* const*>(vobj);
        reinterpret_cast<void (*)(u8*, u8*)>(vtable[3])(vobj, r7);
        fn_2335a4(r7);
        fn_2334d8(state + 0x3a8u, 2u);
        fn_2334d8(state + 0x3a8u, 3u);
        const u32 idx = fn_2337a0(r7);
        fn_2923d0(*reinterpret_cast<const u16*>(state + 0x9d1eu + idx * 6u));
        if (fn_27f10c() == 0u) {
            return;
        }
        fn_232a48();
        fn_297128();
        *reinterpret_cast<u32*>(state + 8u) = 5u;
        *reinterpret_cast<u32*>(state + 0x0cu) = 0u;
        fn_29c6dc(*reinterpret_cast<const u32*>(state + 0x15d20u), 0u);
        break;
    }
    case 5u: {
        if (fn_2a0f88() == 0u || fn_29c68c() != 1u) {
            return;
        }
        fn_3a1594(state);
        fn_2339e8(*reinterpret_cast<const u32*>(state + 0x85cu));
        fn_2339ac(state + 0x828u);
        for (s32 i = 0; i < *reinterpret_cast<const s16*>(state + 0x15d50u); ++i) {
            fn_2b9008();
        }
        *reinterpret_cast<u32*>(state + 4u) = 3u;
        *reinterpret_cast<u32*>(state + 8u) = 0u;
        break;
    }
    default:
        break;
    }
}

// DECOMP_FUNC(0x003dd8ac, 852)
extern "C" __attribute__((naked)) void ui_func_003dd8ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x000e, 0xe351\n"
        ".hword 0x4002, 0xe1a0, 0x8b04, 0xed2d\n"
        ".hword 0x5003, 0xe1a0, 0x8ab7, 0xed9f\n"
        ".hword 0x9a48, 0xeeb0, 0x8a48, 0xeef0\n"
        ".hword 0xf101, 0x379f, 0x00c6, 0xea00\n"
        ".hword 0xd90c, 0x003d, 0xd92c, 0x003d\n"
        ".hword 0xd94c, 0x003d, 0xd9b8, 0x003d\n"
        ".hword 0xd9d8, 0x003d, 0xd9f8, 0x003d\n"
        ".hword 0xda68, 0x003d, 0xdbf0, 0x003d\n"
        ".hword 0xdad0, 0x003d, 0xdb3c, 0x003d\n"
        ".hword 0xdbf0, 0x003d, 0xdbf0, 0x003d\n"
        ".hword 0xdbe8, 0x003d, 0xdbc8, 0x003d\n"
        ".hword 0xf000, 0xe320, 0xd8e0, 0xebfa\n"
        ".hword 0x2000, 0xe3a0, 0x1004, 0xe1a0\n"
        ".hword 0x7d50, 0xebf9, 0x8b40, 0xeeb0\n"
        ".hword 0x9a41, 0xeeb0, 0x00b0, 0xea00\n"
        ".hword 0xf000, 0xe320, 0xd8d8, 0xebfa\n"
        ".hword 0x2000, 0xe3a0, 0x1004, 0xe1a0\n"
        ".hword 0xbf41, 0xebf9, 0x8b40, 0xeeb0\n"
        ".hword 0x9a41, 0xeeb0, 0x00a8, 0xea00\n"
        ".hword 0xf000, 0xe320, 0xd8d0, 0xebfa\n"
        ".hword 0x1004, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0x948c, 0xebfa, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x00a0, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x0020, 0xe311\n"
        ".hword 0x002a, 0x1a00, 0x06fe, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0x0034, 0x0a00\n"
        ".hword 0x0001, 0xe350, 0x0034, 0x0a00\n"
        ".hword 0x0002, 0xe350, 0x0004, 0x0a00\n"
        ".hword 0x0003, 0xe350, 0x0094, 0x1a00\n"
        ".hword 0x0003, 0xea00, 0x8a80, 0xeddf\n"
        ".hword 0x0091, 0xea00, 0x8a7f, 0xed9f\n"
        ".hword 0xfffb, 0xeaff, 0x8a7e, 0xed9f\n"
        ".hword 0xfff9, 0xeaff, 0xf000, 0xe320\n"
        ".hword 0xd8b5, 0xebfa, 0x2000, 0xe3a0\n"
        ".hword 0x1005, 0xe1a0, 0x7d25, 0xebf9\n"
        ".hword 0x8b40, 0xeeb0, 0x9a41, 0xeeb0\n"
        ".hword 0x0085, 0xea00, 0xf000, 0xe320\n"
        ".hword 0xd8ad, 0xebfa, 0x2000, 0xe3a0\n"
        ".hword 0x1005, 0xe1a0, 0xbf16, 0xebf9\n"
        ".hword 0x8b40, 0xeeb0, 0x9a41, 0xeeb0\n"
        ".hword 0x007d, 0xea00, 0xf000, 0xe320\n"
        ".hword 0xd8a5, 0xebfa, 0x1005, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x9461, 0xebfa\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0075, 0x0a00, 0x1000, 0xe590\n"
        ".hword 0x0020, 0xe311, 0x0002, 0x0a00\n"
        ".hword 0x8a5e, 0xed9f, 0x8a61, 0xeddf\n"
        ".hword 0x006f, 0xea00, 0x06fe, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x0001, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x0002, 0xe350, 0xffd6, 0x0aff\n"
        ".hword 0x0003, 0xe350, 0x0066, 0x1a00\n"
        ".hword 0xffd5, 0xeaff, 0x8a56, 0xed9f\n"
        ".hword 0xffcf, 0xeaff, 0x8a55, 0xed9f\n"
        ".hword 0xffcd, 0xeaff, 0x0150, 0xe59f\n"
        ".hword 0x0a54, 0xeddf, 0x0000, 0xe590\n"
        ".hword 0x1b01, 0xe280, 0x3d16, 0xe280\n"
        ".hword 0x0a66, 0xed91, 0x1008, 0xe893\n"
        ".hword 0x1b01, 0xe280, 0x0a60, 0xee30\n"
        ".hword 0x2588, 0xe590, 0x3a90, 0xee00\n"
        ".hword 0xca10, 0xee01, 0x2a90, 0xee01\n"
        ".hword 0x1f5a, 0xe281, 0x0a80, 0xee60\n"
        ".hword 0x1a00, 0xee21, 0x0a80, 0xee21\n"
        ".hword 0x1a03, 0xecd1, 0x0aa1, 0xee70\n"
        ".hword 0x1a02, 0xee31, 0x0a22, 0xee30\n"
        ".hword 0x1a03, 0xecd0, 0x8aa1, 0xee30\n"
        ".hword 0x8a02, 0xee71, 0x9a22, 0xee30\n"
        ".hword 0x0047, 0xea00, 0x00e8, 0xe59f\n"
        ".hword 0x0a3a, 0xeddf, 0x0000, 0xe590\n"
        ".hword 0x1b01, 0xe280, 0x2d16, 0xe280\n"
        ".hword 0x0a66, 0xed91, 0x1004, 0xe892\n"
        ".hword 0x3588, 0xe590, 0x0a60, 0xee30\n"
        ".hword 0x2a90, 0xee00, 0x3a90, 0xee01\n"
        ".hword 0x1a80, 0xee20, 0xca90, 0xee00\n"
        ".hword 0x1a80, 0xee61, 0x0a80, 0xee60\n"
        ".hword 0x0a5a, 0xed91, 0x1b01, 0xe280\n"
        ".hword 0x1f5b, 0xe281, 0x0a00, 0xee31\n"
        ".hword 0x2a02, 0xec91, 0x1aa2, 0xee31\n"
        ".hword 0x0a82, 0xee70, 0x1a03, 0xecd0\n"
        ".hword 0x8a21, 0xee30, 0x9a22, 0xee31\n"
        ".hword 0x8a82, 0xee70, 0x002c, 0xea00\n"
        ".hword 0x007c, 0xe59f, 0x0a1f, 0xeddf\n"
        ".hword 0x0000, 0xe590, 0x1b01, 0xe280\n"
        ".hword 0x3d16, 0xe280, 0x0a66, 0xed91\n"
        ".hword 0x1008, 0xe893, 0x2588, 0xe590\n"
        ".hword 0x0a60, 0xee30, 0x3a90, 0xee00\n"
        ".hword 0x2a90, 0xee01, 0x2a5a, 0xedd1\n"
        ".hword 0x1a80, 0xee20, 0xca90, 0xee00\n"
        ".hword 0x2a80, 0xee21, 0x1a5c, 0xedd1\n"
        ".hword 0x0a80, 0xee60, 0x0a5b, 0xed91\n"
        ".hword 0x1a22, 0xee31, 0x0a80, 0xee30\n"
        ".hword 0x0a21, 0xee72, 0x1a03, 0xecd0\n"
        ".hword 0x8a21, 0xee31, 0x8a02, 0xee70\n"
        ".hword 0x9aa2, 0xee30, 0x0012, 0xea00\n"
        ".hword 0x0000, 0x0000, 0x999a, 0x3f19\n"
        ".hword 0x999a, 0x3f79, 0xcccd, 0x403c\n"
        ".hword 0x0000, 0xbfc0, 0x6667, 0xc03e\n"
        ".hword 0x0000, 0xbf80, 0x42c8, 0x0043\n"
        ".hword 0x0000, 0x4120, 0xf000, 0xe320\n"
        ".hword 0xd831, 0xebfa, 0x2001, 0xe3a0\n"
        ".hword 0x1005, 0xe1a0, 0x7ca1, 0xebf9\n"
        ".hword 0x8b40, 0xeeb0, 0x9a41, 0xeeb0\n"
        ".hword 0x0001, 0xea00, 0x8a0e, 0xed1f\n"
        ".hword 0x8a13, 0xed5f, 0x1a49, 0xeeb0\n"
        ".hword 0x0b48, 0xeeb0, 0x8b04, 0xecbd\n"
        ".hword 0x8070, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0026c120, 864)
extern "C" __attribute__((naked)) void battle_func_0026c120() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0x5000, 0xe3a0\n"
        ".hword 0x4005, 0xe1a0, 0xa002, 0xe1a0\n"
        ".hword 0xb000, 0xe1a0, 0x9005, 0xe1a0\n"
        ".hword 0x8b04, 0xed2d, 0xd00c, 0xe24d\n"
        ".hword 0x8a14, 0xed9d, 0x9ed3, 0xeb00\n"
        ".hword 0x0901, 0xe280, 0x0e4a, 0xe280\n"
        ".hword 0x0000, 0xe590, 0x0b01, 0xe310\n"
        ".hword 0x9001, 0x13a0, 0x9ecd, 0xeb00\n"
        ".hword 0x8000, 0xe1a0, 0x0c49, 0xe280\n"
        ".hword 0x66f8, 0xe1d0, 0x76fa, 0xe1d0\n"
        ".hword 0x0000, 0xe356, 0x1001, 0x03a0\n"
        ".hword 0x1000, 0x13a0, 0x0007, 0xe156\n"
        ".hword 0x0001, 0xb3a0, 0x0000, 0xa3a0\n"
        ".hword 0x0018, 0xe35a, 0xf10a, 0x379f\n"
        ".hword 0x0096, 0xea00, 0xc1f4, 0x0026\n"
        ".hword 0xc210, 0x0026, 0xc220, 0x0026\n"
        ".hword 0xc220, 0x0026, 0xc1f4, 0x0026\n"
        ".hword 0xc22c, 0x0026, 0xc22c, 0x0026\n"
        ".hword 0xc2b4, 0x0026, 0xc2b4, 0x0026\n"
        ".hword 0xc1f4, 0x0026, 0xc3f0, 0x0026\n"
        ".hword 0xc210, 0x0026, 0xc1f4, 0x0026\n"
        ".hword 0xc1f4, 0x0026, 0xc2b4, 0x0026\n"
        ".hword 0xc2b4, 0x0026, 0xc2e4, 0x0026\n"
        ".hword 0xc2ec, 0x0026, 0xc2f4, 0x0026\n"
        ".hword 0xc2fc, 0x0026, 0xc304, 0x0026\n"
        ".hword 0xc310, 0x0026, 0xc35c, 0x0026\n"
        ".hword 0xc3a8, 0x0026, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x0a00, 0x4000, 0xe3e0\n"
        ".hword 0x007a, 0xea00, 0x5000, 0xe3e0\n"
        ".hword 0x4005, 0xe1a0, 0x0077, 0xea00\n"
        ".hword 0x0000, 0xe350, 0xfff8, 0x1aff\n"
        ".hword 0x5000, 0xe3e0, 0x0073, 0xea00\n"
        ".hword 0x0000, 0xe351, 0xfffb, 0x0aff\n"
        ".hword 0xfff3, 0xeaff, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x0a00, 0x0009, 0xe047\n"
        ".hword 0x1002, 0xe240, 0x0006, 0xe151\n"
        ".hword 0x2001, 0xe3e0, 0x0006, 0xb040\n"
        ".hword 0x4009, 0xe042, 0x5002, 0xb240\n"
        ".hword 0x0002, 0xea00, 0x0001, 0xe3e0\n"
        ".hword 0x4009, 0xe040, 0x5004, 0xe1a0\n"
        ".hword 0x0008, 0xe1a0, 0x9c9a, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x005e, 0x1a00, 0x01f8, 0xe59f\n"
        ".hword 0x0008, 0xe790, 0x0a01, 0xe310\n"
        ".hword 0x005a, 0x1a00, 0x0000, 0xe3a0\n"
        ".hword 0x3000, 0xe1a0, 0x0000, 0xe58d\n"
        ".hword 0x0004, 0xe58d, 0x0008, 0xe58d\n"
        ".hword 0x21d8, 0xe59f, 0x1020, 0xe59d\n"
        ".hword 0x000b, 0xe1a0, 0x9155, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x004e, 0xea00, 0x4009, 0xe3e0\n"
        ".hword 0x5004, 0xe1a0, 0x0008, 0xe1a0\n"
        ".hword 0x9c83, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0047, 0x1a00\n"
        ".hword 0x019c, 0xe59f, 0x0008, 0xe790\n"
        ".hword 0x0a01, 0xe310, 0x0043, 0x1a00\n"
        ".hword 0xffe7, 0xeaff, 0x4001, 0xe3a0\n"
        ".hword 0x0040, 0xea00, 0x4002, 0xe3a0\n"
        ".hword 0x003e, 0xea00, 0x4003, 0xe3a0\n"
        ".hword 0x003c, 0xea00, 0x4004, 0xe3a0\n"
        ".hword 0x003a, 0xea00, 0x0000, 0xe350\n"
        ".hword 0xffbd, 0x0aff, 0xffba, 0xeaff\n"
        ".hword 0x0000, 0xe350, 0x4001, 0x03e0\n"
        ".hword 0x5004, 0x01a0, 0x0004, 0x0a00\n"
        ".hword 0x0002, 0xe247, 0x0000, 0xe156\n"
        ".hword 0x0006, 0xc047, 0x4001, 0xe3e0\n"
        ".hword 0x5002, 0xc240, 0x0008, 0xe1a0\n"
        ".hword 0x9c65, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0029, 0x1a00\n"
        ".hword 0x0124, 0xe59f, 0x0008, 0xe790\n"
        ".hword 0x0a01, 0xe310, 0x0025, 0x1a00\n"
        ".hword 0xffc9, 0xeaff, 0x0000, 0xe350\n"
        ".hword 0x4002, 0x03e0, 0x5004, 0x01a0\n"
        ".hword 0x0004, 0x0a00, 0x0003, 0xe247\n"
        ".hword 0x0000, 0xe156, 0x0006, 0xc047\n"
        ".hword 0x4002, 0xe3e0, 0x5003, 0xc240\n"
        ".hword 0x0008, 0xe1a0, 0x9c52, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0016, 0x1a00, 0x00d8, 0xe59f\n"
        ".hword 0x0008, 0xe790, 0x0a01, 0xe310\n"
        ".hword 0x0012, 0x1a00, 0xffb6, 0xeaff\n"
        ".hword 0x0000, 0xe350, 0x4003, 0x03e0\n"
        ".hword 0x5004, 0x01a0, 0x0004, 0x0a00\n"
        ".hword 0x0004, 0xe247, 0x0000, 0xe156\n"
        ".hword 0x0006, 0xc047, 0x4003, 0xe3e0\n"
        ".hword 0x5004, 0xc240, 0x0008, 0xe1a0\n"
        ".hword 0x9c3f, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0003, 0x1a00\n"
        ".hword 0x008c, 0xe59f, 0x0008, 0xe790\n"
        ".hword 0x0a01, 0xe310, 0xffa4, 0x0aff\n"
        ".hword 0x0c49, 0xe288, 0x3020, 0xe59d\n"
        ".hword 0x16f8, 0xe1d0, 0x06fa, 0xe1d0\n"
        ".hword 0x2005, 0xe081, 0x0009, 0xe352\n"
        ".hword 0x5009, 0xc261, 0x1004, 0xe080\n"
        ".hword 0x0009, 0xe351, 0x4009, 0xc260\n"
        ".hword 0x5a10, 0xee00, 0x4a90, 0xee00\n"
        ".hword 0x0054, 0xe59f, 0x107b, 0xe6bf\n"
        ".hword 0x2000, 0xe3a0, 0x8ac0, 0xeef8\n"
        ".hword 0x9ae0, 0xeeb8, 0x0000, 0xe590\n"
        ".hword 0xe9bb, 0xebfe, 0x0ae8, 0xeebd\n"
        ".hword 0x0ac9, 0xeefd, 0x301e, 0xe3a0\n"
        ".hword 0x3004, 0xe5c0, 0x1a10, 0xee10\n"
        ".hword 0x2a90, 0xee10, 0x12b4, 0xe1c0\n"
        ".hword 0x22b6, 0xe1c0, 0x8a0a, 0xed80\n"
        ".hword 0xd00c, 0xe28d, 0x0001, 0xe3a0\n"
        ".hword 0x8b04, 0xecbd, 0xd010, 0xe28d\n"
        ".hword 0x8ff0, 0xe8bd, 0x44a0, 0x0000\n"
        ".hword 0x0175, 0x0100, 0x4290, 0x0043\n"
    );
};

// DECOMP_FUNC(0x002488a8, 868)
extern "C" __attribute__((naked)) void camp_func_002488a8() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x0008, 0xe351\n"
        ".hword 0xd008, 0xe24d, 0x5000, 0xe1a0\n"
        ".hword 0x7001, 0xe1a0, 0x8000, 0xe3a0\n"
        ".hword 0x6001, 0xe3a0, 0x4c02, 0xe280\n"
        ".hword 0xf101, 0x379f, 0x00c9, 0xea00\n"
        ".hword 0x88f0, 0x0024, 0x89e8, 0x0024\n"
        ".hword 0x8a50, 0x0024, 0x8bf8, 0x0024\n"
        ".hword 0x8bf8, 0x0024, 0x8b74, 0x0024\n"
        ".hword 0x8bf8, 0x0024, 0x8bb8, 0x0024\n"
        ".hword 0x2000, 0xe3a0, 0x1002, 0xe1a0\n"
        ".hword 0x0fb6, 0xe285, 0xd46f, 0xeb01\n"
        ".hword 0x82a8, 0xe585, 0x00b4, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x102e, 0x13a0\n"
        ".hword 0x1074, 0x1585, 0x0001, 0x0a00\n"
        ".hword 0x62a8, 0xe585, 0x0024, 0xea00\n"
        ".hword 0x00b5, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x0018, 0xe3a0\n"
        ".hword 0x0074, 0xe585, 0x62a8, 0xe585\n"
        ".hword 0x001d, 0xea00, 0x00b7, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0076, 0x13a0\n"
        ".hword 0x4001, 0x03a0, 0x0074, 0x1585\n"
        ".hword 0xfff0, 0x1aff, 0x0004, 0xe1a0\n"
        ".hword 0x97ae, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000f, 0x0a00\n"
        ".hword 0x0004, 0xe1a0, 0x2a16, 0xeb01\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0004, 0x1a00, 0x0004, 0xe1a0\n"
        ".hword 0xe8af, 0xeb00, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0005, 0x0a00\n"
        ".hword 0x12a8, 0xe595, 0x0101, 0xe085\n"
        ".hword 0x4074, 0xe580, 0x02a8, 0xe595\n"
        ".hword 0x1001, 0xe280, 0x12a8, 0xe585\n"
        ".hword 0x4001, 0xe284, 0x008d, 0xe354\n"
        ".hword 0xffe7, 0x3aff, 0x6000, 0xe58d\n"
        ".hword 0x6004, 0xe58d, 0x12a8, 0xe595\n"
        ".hword 0x3001, 0xe3a0, 0x200a, 0xe3a0\n"
        ".hword 0x0010, 0xe285, 0x5c45, 0xeb01\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xe535, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0083, 0xea00\n"
        ".hword 0x4001, 0xe3a0, 0x82a8, 0xe585\n"
        ".hword 0x0004, 0xe1a0, 0x29f4, 0xeb01\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0005, 0x0a00, 0x12a8, 0xe595\n"
        ".hword 0x0101, 0xe085, 0x4074, 0xe580\n"
        ".hword 0x02a8, 0xe595, 0x1001, 0xe280\n"
        ".hword 0x12a8, 0xe585, 0x4001, 0xe284\n"
        ".hword 0x008d, 0xe354, 0xfff1, 0x3aff\n"
        ".hword 0x6000, 0xe58d, 0x6004, 0xe58d\n"
        ".hword 0x12a8, 0xe595, 0x3001, 0xe3a0\n"
        ".hword 0x200a, 0xe3a0, 0x0010, 0xe285\n"
        ".hword 0x5c28, 0xeb01, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0069, 0xea00\n"
        ".hword 0x82a8, 0xe585, 0x00b4, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x000b, 0x0a00\n"
        ".hword 0x402e, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x29d7, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x002e, 0x1a00\n"
        ".hword 0x0004, 0xe1a0, 0xe870, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0029, 0x1a00, 0x000e, 0xea00\n"
        ".hword 0x00b5, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x4001, 0x03a0, 0x0011, 0x0a00\n"
        ".hword 0x4018, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x29c7, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x001e, 0x1a00\n"
        ".hword 0x0004, 0xe1a0, 0xe860, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0019, 0x1a00, 0x12a8, 0xe595\n"
        ".hword 0x0101, 0xe085, 0x4074, 0xe580\n"
        ".hword 0x02a8, 0xe595, 0x1001, 0xe280\n"
        ".hword 0x12a8, 0xe585, 0x0012, 0xea00\n"
        ".hword 0x0004, 0xe1a0, 0x29b6, 0xeb01\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000a, 0x1a00, 0x0004, 0xe1a0\n"
        ".hword 0xe84f, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0005, 0x1a00\n"
        ".hword 0x12a8, 0xe595, 0x0101, 0xe085\n"
        ".hword 0x4074, 0xe580, 0x02a8, 0xe595\n"
        ".hword 0x1001, 0xe280, 0x12a8, 0xe585\n"
        ".hword 0x4001, 0xe284, 0x008d, 0xe354\n"
        ".hword 0xffec, 0x3aff, 0x6000, 0xe58d\n"
        ".hword 0x6004, 0xe58d, 0x12a8, 0xe595\n"
        ".hword 0x3001, 0xe3a0, 0x200a, 0xe3a0\n"
        ".hword 0x0010, 0xe285, 0x5be5, 0xeb01\n"
        ".hword 0x02a8, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x0026, 0x1a00, 0x1008, 0xe595\n"
        ".hword 0x0005, 0xe1a0, 0xff4f, 0xebff\n"
        ".hword 0xd008, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x81f0, 0xe8bd, 0x0b01, 0xe285\n"
        ".hword 0x007c, 0xe280, 0x1001, 0xe3a0\n"
        ".hword 0x4000, 0xe1a0, 0xd929, 0xeb01\n"
        ".hword 0x0010, 0xe285, 0xf000, 0xe320\n"
        ".hword 0x59ac, 0xeb01, 0x2b01, 0xe280\n"
        ".hword 0x200e, 0xe282, 0x101d, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x356a, 0xeb01\n"
        ".hword 0x1058, 0xe59f, 0x00a0, 0xe3a0\n"
        ".hword 0x00b5, 0xe181, 0x000f, 0xea00\n"
        ".hword 0x2000, 0xe3a0, 0x1001, 0xe3a0\n"
        ".hword 0x0fb6, 0xe285, 0xd3bd, 0xeb01\n"
        ".hword 0x6c05, 0xe285, 0x4000, 0xe3a0\n"
        ".hword 0x02b4, 0xe1d6, 0x0000, 0xe350\n"
        ".hword 0x0005, 0xda00, 0xf000, 0xe320\n"
        ".hword 0xc108, 0xeb01, 0x02b4, 0xe1d6\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe150\n"
        ".hword 0xfff9, 0xcaff, 0x82b4, 0xe1c6\n"
        ".hword 0x7008, 0xe585, 0xd008, 0xe28d\n"
        ".hword 0x0001, 0xe3a0, 0x81f0, 0xe8bd\n"
        ".hword 0x0494, 0x0000\n"
    );
};

// DECOMP_FUNC(0x002a0fec, 880)
extern "C" __attribute__((naked)) void ui_func_002a0fec() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x6001, 0xe1a0, 0x101c, 0xe5b0\n"
        ".hword 0x0003, 0xe280, 0x734c, 0xe59f\n"
        ".hword 0x201e, 0xe284, 0x0000, 0xe7d1\n"
        ".hword 0x5020, 0xe284, 0x0018, 0xe587\n"
        ".hword 0x1002, 0xe7d1, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x1350, 0x101c, 0xe587\n"
        ".hword 0x0014, 0x0a00, 0x0004, 0xe1a0\n"
        ".hword 0xd9bc, 0xebff, 0x0a03, 0xed87\n"
        ".hword 0x0004, 0xe1a0, 0xd9b9, 0xebff\n"
        ".hword 0x000c, 0xe356, 0x0a04, 0xed87\n"
        ".hword 0xf106, 0x379f, 0x0072, 0xea00\n"
        ".hword 0x11d0, 0x002a, 0x11e0, 0x002a\n"
        ".hword 0x11f4, 0x002a, 0x1208, 0x002a\n"
        ".hword 0x1244, 0x002a, 0x1294, 0x002a\n"
        ".hword 0x12b8, 0x002a, 0x12d0, 0x002a\n"
        ".hword 0x12e8, 0x002a, 0x1300, 0x002a\n"
        ".hword 0x1318, 0x002a, 0x1330, 0x002a\n"
        ".hword 0x0000, 0xe351, 0x0002, 0x1351\n"
        ".hword 0xffe7, 0x1aff, 0x0004, 0xe1a0\n"
        ".hword 0xd9c7, 0xebff, 0x0000, 0xe587\n"
        ".hword 0x0004, 0xe1a0, 0xd9c4, 0xebff\n"
        ".hword 0x000c, 0xe356, 0x0004, 0xe587\n"
        ".hword 0xf106, 0x379f, 0x0018, 0xea00\n"
        ".hword 0x10dc, 0x002a, 0x10e8, 0x002a\n"
        ".hword 0x10f4, 0x002a, 0x1100, 0x002a\n"
        ".hword 0x113c, 0x002a, 0x114c, 0x002a\n"
        ".hword 0x1170, 0x002a, 0x1180, 0x002a\n"
        ".hword 0x1190, 0x002a, 0x11a0, 0x002a\n"
        ".hword 0x11b0, 0x002a, 0x11c0, 0x002a\n"
        ".hword 0x00d0, 0xe1c7, 0x0001, 0xe080\n"
        ".hword 0x0008, 0xea00, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe040, 0x0005, 0xea00\n"
        ".hword 0x00d0, 0xe1c7, 0x0190, 0xe000\n"
        ".hword 0x0002, 0xea00, 0x1000, 0xe1a0\n"
        ".hword 0x0000, 0xe597, 0x9413, 0xeb00\n"
        ".hword 0x0008, 0xe587, 0x201c, 0xe594\n"
        ".hword 0x0008, 0xe597, 0x1000, 0xe3a0\n"
        ".hword 0x1005, 0xe7c2, 0x101c, 0xe594\n"
        ".hword 0x1101, 0xe084, 0x003c, 0xe581\n"
        ".hword 0x001c, 0xe594, 0x0001, 0xe280\n"
        ".hword 0x001c, 0xe584, 0x81f0, 0xe8bd\n"
        ".hword 0x00d0, 0xe1c7, 0x0001, 0xe190\n"
        ".hword 0x0005, 0x1a00, 0x0006, 0xea00\n"
        ".hword 0x0000, 0xe597, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x1597, 0x0000, 0x1350\n"
        ".hword 0x0001, 0x0a00, 0x0001, 0xe3a0\n"
        ".hword 0xffe8, 0xeaff, 0x0000, 0xe3a0\n"
        ".hword 0xffe6, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xfffa, 0x1aff\n"
        ".hword 0xfff7, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xfff6, 0x0aff\n"
        ".hword 0xfff3, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xfff2, 0xaaff\n"
        ".hword 0xffef, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xffee, 0xdaff\n"
        ".hword 0xffeb, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xffea, 0xcaff\n"
        ".hword 0xffe7, 0xeaff, 0x00d0, 0xe1c7\n"
        ".hword 0x0001, 0xe150, 0xffe6, 0xbaff\n"
        ".hword 0xffe3, 0xeaff, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0a20, 0xee30\n"
        ".hword 0x0002, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0a60, 0xee30\n"
        ".hword 0x0a05, 0xed87, 0x0008, 0xea00\n"
        ".hword 0x000c, 0xe287, 0x0a02, 0xec90\n"
        ".hword 0x0a20, 0xee20, 0x0a05, 0xed87\n"
        ".hword 0x0003, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x1a20, 0xee80\n"
        ".hword 0x1a05, 0xed87, 0x201c, 0xe594\n"
        ".hword 0x0014, 0xe597, 0x1001, 0xe3a0\n"
        ".hword 0x1005, 0xe7c2, 0x101c, 0xe594\n"
        ".hword 0x1101, 0xe084, 0x003c, 0xe581\n"
        ".hword 0x001c, 0xe594, 0x0001, 0xe280\n"
        ".hword 0x001c, 0xe584, 0x81f0, 0xe8bd\n"
        ".hword 0x0a43, 0xed9f, 0x0a03, 0xedd7\n"
        ".hword 0x0a40, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x0a04, 0x0dd7, 0x0a40, 0x0ef4\n"
        ".hword 0xfa10, 0x0ef1, 0x0037, 0x1a00\n"
        ".hword 0x0038, 0xea00, 0x0008, 0xe587\n"
        ".hword 0x201c, 0xe594, 0x1000, 0xe3a0\n"
        ".hword 0x1005, 0xe7c2, 0x101c, 0xe594\n"
        ".hword 0x1101, 0xe084, 0x003c, 0xe581\n"
        ".hword 0x001c, 0xe594, 0x0001, 0xe280\n"
        ".hword 0x001c, 0xe584, 0x81f0, 0xe8bd\n"
        ".hword 0x0a2f, 0xed9f, 0x0a03, 0xedd7\n"
        ".hword 0x0a40, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x0a04, 0x1dd7, 0x0a40, 0x1ef4\n"
        ".hword 0xfa10, 0x1ef1, 0x0025, 0x0a00\n"
        ".hword 0x0022, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0a60, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x001d, 0x0a00\n"
        ".hword 0x001e, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0a60, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0017, 0x1a00\n"
        ".hword 0x0018, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0011, 0x3a00\n"
        ".hword 0x0012, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x000b, 0xca00\n"
        ".hword 0x000c, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0005, 0x9a00\n"
        ".hword 0x0006, 0xea00, 0x000c, 0xe287\n"
        ".hword 0x0a02, 0xec90, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0001, 0xba00\n"
        ".hword 0x0001, 0xe3a0, 0xffc6, 0xeaff\n"
        ".hword 0x0000, 0xe3a0, 0xffc4, 0xeaff\n"
        ".hword 0xde98, 0x0044, 0x0000, 0x0000\n"
    );
};

// DECOMP_FUNC(0x002be16c, 880)
extern "C" __attribute__((naked)) void engine_func_002be16c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x6001, 0xe1a0, 0x7002, 0xe1a0\n"
        ".hword 0x8003, 0xe1a0, 0x1020, 0xe3a0\n"
        ".hword 0x8b02, 0xed2d, 0xd04c, 0xe24d\n"
        ".hword 0x3084, 0xe28d, 0x4078, 0xe59d\n"
        ".hword 0x2080, 0xe59d, 0x8a1f, 0xed9d\n"
        ".hword 0x0008, 0xe28d, 0xd0f3, 0xfaff\n"
        ".hword 0x2008, 0xe28d, 0x3004, 0xe28d\n"
        ".hword 0x1020, 0xe3a0, 0x0028, 0xe28d\n"
        ".hword 0x2000, 0xe58d, 0xd0ed, 0xfaff\n"
        ".hword 0x0007, 0xe355, 0xf105, 0x379f\n"
        ".hword 0x000e, 0xea00, 0xe1e4, 0x002b\n"
        ".hword 0xe1ec, 0x002b, 0xe1ec, 0x002b\n"
        ".hword 0xe1ec, 0x002b, 0xe1f4, 0x002b\n"
        ".hword 0xe1f4, 0x002b, 0xe1fc, 0x002b\n"
        ".hword 0x1007, 0xe3a0, 0x0006, 0xea00\n"
        ".hword 0x1004, 0xe3a0, 0x0004, 0xea00\n"
        ".hword 0x100d, 0xe3a0, 0x0002, 0xea00\n"
        ".hword 0x1008, 0xe3a0, 0x0000, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x0007, 0xe355\n"
        ".hword 0x0091, 0xe000, 0xf105, 0x379f\n"
        ".hword 0x000e, 0xea00, 0xe234, 0x002b\n"
        ".hword 0xe23c, 0x002b, 0xe23c, 0x002b\n"
        ".hword 0xe23c, 0x002b, 0xe244, 0x002b\n"
        ".hword 0xe244, 0x002b, 0xe24c, 0x002b\n"
        ".hword 0x1007, 0xe3a0, 0x0006, 0xea00\n"
        ".hword 0x1004, 0xe3a0, 0x0004, 0xea00\n"
        ".hword 0x100d, 0xe3a0, 0x0002, 0xea00\n"
        ".hword 0x1008, 0xe3a0, 0x0000, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x0000, 0xe358\n"
        ".hword 0x0491, 0xe001, 0x0008, 0x0a00\n"
        ".hword 0x0001, 0xe358, 0x0000, 0x0041\n"
        ".hword 0x6000, 0x0086, 0x0004, 0x0a00\n"
        ".hword 0x0002, 0xe358, 0x0002, 0x1a00\n"
        ".hword 0x0000, 0xe041, 0x0fa0, 0xe080\n"
        ".hword 0x60c0, 0xe086, 0x0007, 0xe355\n"
        ".hword 0x4008, 0xe28d, 0xf105, 0x379f\n"
        ".hword 0x000e, 0xea00, 0xe2b4, 0x002b\n"
        ".hword 0xe2bc, 0x002b, 0xe2bc, 0x002b\n"
        ".hword 0xe2bc, 0x002b, 0xe2c4, 0x002b\n"
        ".hword 0xe2c4, 0x002b, 0xe2cc, 0x002b\n"
        ".hword 0x8007, 0xe3a0, 0x0006, 0xea00\n"
        ".hword 0x8004, 0xe3a0, 0x0004, 0xea00\n"
        ".hword 0x800d, 0xe3a0, 0x0002, 0xea00\n"
        ".hword 0x8008, 0xe3a0, 0x0000, 0xea00\n"
        ".hword 0x8000, 0xe3a0, 0x0008, 0xe5dd\n"
        ".hword 0x0000, 0xe350, 0x0060, 0x0a00\n"
        ".hword 0xa1c8, 0xe59f, 0xb00c, 0xe28a\n"
        ".hword 0x901a, 0xe28a, 0x00d0, 0xe1d4\n"
        ".hword 0x0020, 0xe350, 0x0056, 0x0a00\n"
        ".hword 0x002d, 0xe350, 0x0026, 0x0a00\n"
        ".hword 0x0008, 0xaa00, 0x0025, 0xe350\n"
        ".hword 0x0036, 0x0a00, 0x002a, 0xe350\n"
        ".hword 0x0038, 0x0a00, 0x002b, 0xe350\n"
        ".hword 0x0012, 0x0a00, 0x002c, 0xe350\n"
        ".hword 0x0006, 0x1a00, 0x0023, 0xea00\n"
        ".hword 0x002f, 0xe350, 0x0029, 0x0a00\n"
        ".hword 0x003a, 0xe350, 0x003c, 0x0a00\n"
        ".hword 0x003f, 0xe350, 0x0021, 0x0a00\n"
        ".hword 0x0007, 0xe355, 0xf105, 0x379f\n"
        ".hword 0x0054, 0xea00, 0xe4a4, 0x002b\n"
        ".hword 0xe474, 0x002b, 0xe47c, 0x002b\n"
        ".hword 0xe484, 0x002b, 0xe48c, 0x002b\n"
        ".hword 0xe494, 0x002b, 0xe49c, 0x002b\n"
        ".hword 0x0000, 0xe355, 0x200a, 0x03a0\n"
        ".hword 0x0031, 0x0a00, 0x0001, 0xe355\n"
        ".hword 0x200a, 0x01a0, 0x002e, 0x0a00\n"
        ".hword 0x0002, 0xe355, 0x200b, 0x01a0\n"
        ".hword 0x002b, 0x0a00, 0x0003, 0xe355\n"
        ".hword 0x211c, 0x059f, 0x0028, 0x0a00\n"
        ".hword 0x0026, 0xea00, 0x0000, 0xe355\n"
        ".hword 0x200b, 0x03a0, 0x0024, 0x0a00\n"
        ".hword 0x0002, 0xe355, 0x2009, 0x01a0\n"
        ".hword 0x0021, 0x0a00, 0x001f, 0xea00\n"
        ".hword 0x0000, 0xe355, 0x200c, 0x03a0\n"
        ".hword 0x001c, 0x1a00, 0x001c, 0xea00\n"
        ".hword 0x0000, 0xe355, 0x200e, 0x03a0\n"
        ".hword 0x0018, 0x1a00, 0x0018, 0xea00\n"
        ".hword 0x0000, 0xe355, 0x200f, 0x03a0\n"
        ".hword 0x0014, 0x1a00, 0x0014, 0xea00\n"
        ".hword 0x0000, 0xe355, 0x2010, 0x03a0\n"
        ".hword 0x0010, 0x1a00, 0x0010, 0xea00\n"
        ".hword 0x0000, 0xe355, 0x200d, 0x03a0\n"
        ".hword 0x000d, 0x0a00, 0x0001, 0xe355\n"
        ".hword 0x20a8, 0x059f, 0x000a, 0x0a00\n"
        ".hword 0x0002, 0xe355, 0x20a0, 0x059f\n"
        ".hword 0x0007, 0x0a00, 0x0003, 0xe355\n"
        ".hword 0x2098, 0x059f, 0x0004, 0x0a00\n"
        ".hword 0x0002, 0xea00, 0x0000, 0xe355\n"
        ".hword 0x2011, 0x03a0, 0x0000, 0x0a00\n"
        ".hword 0x2000, 0xe3a0, 0x7000, 0xe58d\n"
        ".hword 0x8a01, 0xed8d, 0x3006, 0xe1a0\n"
        ".hword 0x100d, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x0401, 0xeb00, 0x0001, 0xe5f4\n"
        ".hword 0x6008, 0xe086, 0x0000, 0xe350\n"
        ".hword 0xffa1, 0x1aff, 0xd04c, 0xe28d\n"
        ".hword 0x8b02, 0xecbd, 0x8ff0, 0xe8bd\n"
        ".hword 0x104c, 0xe59f, 0x000a, 0xea00\n"
        ".hword 0x1048, 0xe59f, 0x0008, 0xea00\n"
        ".hword 0x1044, 0xe59f, 0x0006, 0xea00\n"
        ".hword 0x1e7d, 0xe3a0, 0x0004, 0xea00\n"
        ".hword 0x1038, 0xe59f, 0x0002, 0xea00\n"
        ".hword 0x1034, 0xe59f, 0x0000, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x0001, 0xe080\n"
        ".hword 0x2030, 0xe240, 0xffe2, 0xeaff\n"
        ".hword 0x0417, 0x0000, 0x042f, 0x0000\n"
        ".hword 0x0416, 0x0000, 0x0422, 0x0000\n"
        ".hword 0x042e, 0x0000, 0x040c, 0x0000\n"
        ".hword 0x0418, 0x0000, 0x0424, 0x0000\n"
        ".hword 0x07da, 0x0000, 0x0bb8, 0x0000\n"
    );
};

// DECOMP_FUNC(0x0038315c, 900)
extern "C" __attribute__((naked)) void script_vm_func_0038315c() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x05c4, 0xe590, 0x0000, 0xe590\n"
        ".hword 0x6b92, 0xebf8, 0x0002, 0xe350\n"
        ".hword 0x6000, 0xe3a0, 0x0058, 0x0a00\n"
        ".hword 0x37f4, 0xebfc, 0x0000, 0xe350\n"
        ".hword 0x0054, 0x0a00, 0x37ec, 0xebfc\n"
        ".hword 0x5000, 0xe1a0, 0x0018, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0330, 0x059f\n"
        ".hword 0x0330, 0x159f, 0x1005, 0xe7d0\n"
        ".hword 0x0020, 0xe284, 0x0ac5, 0xeb00\n"
        ".hword 0x1324, 0xe59f, 0x6fd5, 0xebfc\n"
        ".hword 0x0001, 0xe375, 0x0047, 0x0a00\n"
        ".hword 0x0018, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0005, 0x0a00, 0x0000, 0xe355\n"
        ".hword 0x0025, 0x0a00, 0x56f4, 0xebfd\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x13a0\n"
        ".hword 0x6740, 0x1bfc, 0x1001, 0xe3a0\n"
        ".hword 0x000a, 0xe3a0, 0xf990, 0xebfc\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0038, 0x0a00, 0x0024, 0xe3a0\n"
        ".hword 0xf669, 0xebfc, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0033, 0x0a00\n"
        ".hword 0x02c8, 0xe59f, 0xd7eb, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x9b82, 0xebfb, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x8274, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x81a8, 0xebfb, 0x6d55, 0xe5c4\n"
        ".hword 0xf000, 0xe320, 0x37be, 0xebfc\n"
        ".hword 0x1018, 0xe5d4, 0x0fbc, 0xe584\n"
        ".hword 0x0000, 0xe351, 0x001c, 0x0a00\n"
        ".hword 0x37b9, 0xebfc, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0014, 0x0a00\n"
        ".hword 0x0017, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x152d, 0xebfb, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffd8, 0x1aff\n"
        ".hword 0x1000, 0xe3a0, 0x0001, 0xe3a0\n"
        ".hword 0x6d97, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0064, 0xe3a0\n"
        ".hword 0x0000, 0xe260, 0x1000, 0xe3a0\n"
        ".hword 0x6d87, 0xebfc, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xc909, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xffc9, 0xeaff, 0x0001, 0xe3a0\n"
        ".hword 0x0d55, 0xe5c4, 0x0000, 0xe3a0\n"
        ".hword 0x6706, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xcbbc, 0xebfd, 0x4004, 0xe284\n"
        ".hword 0x000b, 0xe3a0, 0x0041, 0xe884\n"
        ".hword 0x87f0, 0xe8bd, 0x0018, 0xe5d4\n"
        ".hword 0x500a, 0xe3a0, 0x700f, 0xe3a0\n"
        ".hword 0x0000, 0xe350, 0x8008, 0xe3a0\n"
        ".hword 0x9009, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x000c, 0x0a00, 0xc90f, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x50d8, 0xebfc, 0x0001, 0xe280\n"
        ".hword 0x0005, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x0065, 0xea00, 0x33ec, 0x0038\n"
        ".hword 0x3418, 0x0038, 0x3430, 0x0038\n"
        ".hword 0x345c, 0x0038, 0x3488, 0x0038\n"
        ".hword 0xf000, 0xe320, 0xc901, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x50ca, 0xebfc, 0x0001, 0xe370\n"
        ".hword 0xf000, 0xe320, 0x0006, 0x0a00\n"
        ".hword 0x0000, 0xe350, 0x000a, 0x0a00\n"
        ".hword 0x0001, 0xe350, 0x000d, 0x0a00\n"
        ".hword 0x0002, 0xe350, 0x0014, 0x1a00\n"
        ".hword 0x000f, 0xea00, 0x6008, 0xe584\n"
        ".hword 0x7004, 0xe584, 0xc873, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x000d, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x8152, 0xebfb, 0x8004, 0xe584\n"
        ".hword 0xf000, 0xe320, 0x0002, 0xea00\n"
        ".hword 0xf000, 0xe320, 0x814d, 0xebfb\n"
        ".hword 0x9004, 0xe584, 0x6008, 0xe584\n"
        ".hword 0x0003, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x8148, 0xebfb, 0x0004, 0xe284\n"
        ".hword 0x0060, 0xe880, 0xf000, 0xe320\n"
        ".hword 0x50aa, 0xebfc, 0x0001, 0xe370\n"
        ".hword 0xf000, 0xe320, 0x0003, 0x0a00\n"
        ".hword 0xf000, 0xe320, 0x50a5, 0xebfc\n"
        ".hword 0x0fbc, 0xe584, 0x87f0, 0xe8bd\n"
        ".hword 0x6fbc, 0xe584, 0x87f0, 0xe8bd\n"
        ".hword 0xf000, 0xe320, 0x14cc, 0xebfb\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x13a0\n"
        ".hword 0x66b8, 0x1bfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xc84f, 0xebfa\n"
        ".hword 0x7004, 0xe584, 0xf000, 0xe320\n"
        ".hword 0x000e, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x812e, 0xebfb, 0x1004, 0xe284\n"
        ".hword 0x0007, 0xe3a0, 0x0041, 0xe881\n"
        ".hword 0x0021, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x14bb, 0xebfb, 0x0000, 0xe350\n"
        ".hword 0x0000, 0x13a0, 0x66a7, 0x1bfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x8122, 0xebfb, 0x8004, 0xe584\n"
        ".hword 0x6008, 0xe584, 0x0016, 0xea00\n"
        ".hword 0xf000, 0xe320, 0x14b0, 0xebfb\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x13a0\n"
        ".hword 0x669c, 0x1bfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x8117, 0xebfb\n"
        ".hword 0x6008, 0xe584, 0x9004, 0xe584\n"
        ".hword 0x000b, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x14a5, 0xebfb, 0x0000, 0xe350\n"
        ".hword 0x0000, 0x13a0, 0x6691, 0x1bfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x810c, 0xebfb, 0x1004, 0xe284\n"
        ".hword 0x0000, 0xe3a0, 0x0060, 0xe881\n"
        ".hword 0x668a, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0x506c, 0xebfc, 0x0001, 0xe370\n"
        ".hword 0xf000, 0xe320, 0xffc5, 0x0aff\n"
        ".hword 0xffc0, 0xeaff, 0x5808, 0x0040\n"
        ".hword 0x580b, 0x0040, 0x32ff, 0x3232\n"
        ".hword 0x016f, 0x0100\n"
    );
};

// DECOMP_FUNC(0x00384304, 940)
extern "C" __attribute__((naked)) void engine_func_00384304() {
    asm volatile(
        ".arm\n"
        ".hword 0x4bf0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x8b02, 0xed2d, 0x0071, 0xe6af\n"
        ".hword 0xdf46, 0xe24d, 0x0010, 0xe5c5\n"
        ".hword 0x2011, 0xe5c5, 0x000b, 0xe350\n"
        ".hword 0xb000, 0xe3a0, 0x3021, 0xe5c5\n"
        ".hword 0x0058, 0x0a00, 0x0054, 0xca00\n"
        ".hword 0x0001, 0xe350, 0xb018, 0x05c5\n"
        ".hword 0x0006, 0x0a00, 0x0009, 0xe350\n"
        ".hword 0x0002, 0x03a0, 0x0052, 0x0a00\n"
        ".hword 0x000a, 0xe350, 0x004f, 0x0a00\n"
        ".hword 0x0001, 0xe3a0, 0x0018, 0xe5c5\n"
        ".hword 0x12b8, 0xe59f, 0x8aae, 0xed9f\n"
        ".hword 0x8aae, 0xeddf, 0x0e15, 0xe281\n"
        ".hword 0x115c, 0xe591, 0x000d, 0xe890\n"
        ".hword 0x4000, 0xe3a0, 0x100c, 0xe58d\n"
        ".hword 0x900d, 0xe1a0, 0x000d, 0xe88d\n"
        ".hword 0x3001, 0xe284, 0x0018, 0xe5d5\n"
        ".hword 0x1fa5, 0xe28f, 0x2100, 0xe799\n"
        ".hword 0x0090, 0xe28d, 0xe917, 0xfafc\n"
        ".hword 0x1007, 0xe3a0, 0x0090, 0xe28d\n"
        ".hword 0x5e8c, 0xebfc, 0x8104, 0xe085\n"
        ".hword 0x6ed1, 0xe288, 0x1001, 0xe3a0\n"
        ".hword 0x0d10, 0xe588, 0x70c2, 0xebfc\n"
        ".hword 0x0a48, 0xeeb0, 0x0000, 0xe596\n"
        ".hword 0x1000, 0xe3a0, 0xe9eb, 0xebfa\n"
        ".hword 0x0a48, 0xeeb0, 0x0000, 0xe596\n"
        ".hword 0x44e9, 0xebfd, 0x0000, 0xe596\n"
        ".hword 0x1000, 0xe3a0, 0x7375, 0xebfd\n"
        ".hword 0x0018, 0xe5d5, 0x3001, 0xe284\n"
        ".hword 0x1f91, 0xe28f, 0x2100, 0xe799\n"
        ".hword 0x0090, 0xe28d, 0xe8ff, 0xfafc\n"
        ".hword 0x1007, 0xe3a0, 0x0090, 0xe28d\n"
        ".hword 0x5e74, 0xebfc, 0x7b03, 0xe288\n"
        ".hword 0x7f4a, 0xe287, 0x1001, 0xe3a0\n"
        ".hword 0x0d28, 0xe588, 0x70aa, 0xebfc\n"
        ".hword 0x0a48, 0xeeb0, 0x0000, 0xe597\n"
        ".hword 0x1000, 0xe3a0, 0xe9d3, 0xebfa\n"
        ".hword 0x0a68, 0xeeb0, 0x0000, 0xe597\n"
        ".hword 0x44d1, 0xebfd, 0x0000, 0xe596\n"
        ".hword 0x1001, 0xe3a0, 0x735d, 0xebfd\n"
        ".hword 0x0000, 0xe597, 0x4001, 0xe284\n"
        ".hword 0x0006, 0xe354, 0x1000, 0xe590\n"
        ".hword 0x1002, 0xe381, 0x1000, 0xe580\n"
        ".hword 0x0008, 0xe590, 0x002c, 0xe590\n"
        ".hword 0xb1f6, 0xe5c0, 0xffc5, 0x3aff\n"
        ".hword 0x0b03, 0xe285, 0x0a75, 0xed9f\n"
        ".hword 0x0a51, 0xed80, 0x0021, 0xe5d5\n"
        ".hword 0x0002, 0xe350, 0x0019, 0x1a00\n"
        ".hword 0x0005, 0xea00, 0x000c, 0xe350\n"
        ".hword 0x000d, 0x1350, 0xffaf, 0x1aff\n"
        ".hword 0x0003, 0xe3a0, 0x0018, 0xe5c5\n"
        ".hword 0xffae, 0xeaff, 0x0018, 0xe5d5\n"
        ".hword 0x1f69, 0xe28f, 0x2100, 0xe799\n"
        ".hword 0x0090, 0xe28d, 0xe8d1, 0xfafc\n"
        ".hword 0x1007, 0xe3a0, 0x0090, 0xe28d\n"
        ".hword 0x5e46, 0xebfc, 0x1001, 0xe3a0\n"
        ".hword 0x0fb8, 0xe585, 0x707e, 0xebfc\n"
        ".hword 0x0018, 0xe5d5, 0x1d06, 0xe28f\n"
        ".hword 0x2100, 0xe799, 0x0090, 0xe28d\n"
        ".hword 0xe8c6, 0xfafc, 0x1000, 0xe3a0\n"
        ".hword 0x0090, 0xe28d, 0x71d9, 0xebfc\n"
        ".hword 0x6170, 0xe59f, 0x100a, 0xe1a0\n"
        ".hword 0x0006, 0xe1a0, 0xf7be, 0xebfc\n"
        ".hword 0x4000, 0xe1b0, 0xf000, 0xe320\n"
        ".hword 0x0006, 0x0a00, 0x1006, 0xe1a0\n"
        ".hword 0x0187, 0xebfd, 0x0b01, 0xe284\n"
        ".hword 0x00cc, 0xe280, 0xf7b1, 0xebfc\n"
        ".hword 0x0b01, 0xe240, 0x00cc, 0xe240\n"
        ".hword 0x4b03, 0xe285, 0x4feb, 0xe284\n"
        ".hword 0x0fac, 0xe585, 0xc3ac, 0xebfa\n"
        ".hword 0x0018, 0xe5d5, 0x2000, 0xe3a0\n"
        ".hword 0x1100, 0xe799, 0x0000, 0xe594\n"
        ".hword 0xc2ea, 0xebfa, 0x0000, 0xe594\n"
        ".hword 0x1000, 0xe3a0, 0xc2d1, 0xebfa\n"
        ".hword 0x21d0, 0xe1d5, 0x1f42, 0xe28f\n"
        ".hword 0x0010, 0xe28d, 0xe8a5, 0xfafc\n"
        ".hword 0x21d0, 0xe1d5, 0x1f47, 0xe28f\n"
        ".hword 0x0050, 0xe28d, 0xe8a1, 0xfafc\n"
        ".hword 0x1b01, 0xe285, 0x2000, 0xe3a0\n"
        ".hword 0x1f6b, 0xe281, 0x0010, 0xe28d\n"
        ".hword 0x4c5e, 0xebfc, 0x2000, 0xe3a0\n"
        ".hword 0x1e5b, 0xe285, 0x0050, 0xe28d\n"
        ".hword 0x4c5a, 0xebfc, 0x0018, 0xe5d5\n"
        ".hword 0x0002, 0xe350, 0x0003, 0x1350\n"
        ".hword 0x000b, 0x0a00, 0x0cef, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xf55a, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0004, 0x0a00\n"
        ".hword 0x0018, 0xe5d5, 0x0ce7, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xf5bd, 0xebff, 0x0018, 0xe5d5\n"
        ".hword 0xc3f2, 0xebfa, 0x0000, 0xe350\n"
        ".hword 0x0000, 0x13a0, 0x0c68, 0x1bfc\n"
        ".hword 0x10ff, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0xfa1c, 0xebfb, 0x10ff, 0xe3a0\n"
        ".hword 0x0001, 0xe3a0, 0xfa19, 0xebfb\n"
        ".hword 0x1001, 0xe3a0, 0x001c, 0xe3a0\n"
        ".hword 0x5eba, 0xebfc, 0xdf46, 0xe28d\n"
        ".hword 0x8b02, 0xecbd, 0x8bf0, 0xe8bd\n"
        ".hword 0x5808, 0x0040, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x3f80, 0x7325, 0x6e5f\n"
        ".hword 0x6370, 0x6425, 0x622e, 0x6d61\n"
        ".hword 0x0000, 0x0000, 0x7325, 0x6e5f\n"
        ".hword 0x6370, 0x6425, 0x615f, 0x6464\n"
        ".hword 0x2e31, 0x6162, 0x006d, 0x0000\n"
        ".hword 0x0000, 0x41f0, 0x7325, 0x622e\n"
        ".hword 0x6d61, 0x0000, 0x7325, 0x622e\n"
        ".hword 0x6563, 0x766e, 0x0000, 0x0000\n"
        ".hword 0x17f0, 0x0000, 0x7571, 0x7365\n"
        ".hword 0x5f74, 0x6563, 0x746e, 0x7265\n"
        ".hword 0x632f, 0x6e65, 0x6574, 0x2f72\n"
        ".hword 0x6563, 0x746e, 0x7265, 0x3025\n"
        ".hword 0x6432, 0x622e, 0x0066, 0x0000\n"
        ".hword 0x7571, 0x7365, 0x5f74, 0x6563\n"
        ".hword 0x746e, 0x7265, 0x632f, 0x6e65\n"
        ".hword 0x6574, 0x2f72, 0x6563, 0x746e\n"
        ".hword 0x7265, 0x3025, 0x6432, 0x6d2e\n"
        ".hword 0x6d62, 0x0000\n"
    );
};

// DECOMP_FUNC(0x001edc04, 944)
extern "C" __attribute__((naked)) void script_vm_func_001edc04() {
    asm volatile(
        ".arm\n"
        ".hword 0x03a0, 0xe59f, 0x4030, 0xe92d\n"
        ".hword 0xd014, 0xe24d, 0x4004, 0xe590\n"
        ".hword 0x0050, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x1054, 0x1594, 0x0000, 0x1351\n"
        ".hword 0x00da, 0x0a00, 0x2058, 0xe594\n"
        ".hword 0x0000, 0xe352, 0x0003, 0x1a00\n"
        ".hword 0xa5af, 0xeb02, 0x1002, 0xe3a0\n"
        ".hword 0x0058, 0xe584, 0x1108, 0xe580\n"
        ".hword 0x000c, 0xe594, 0x000d, 0xe350\n"
        ".hword 0xf100, 0x379f, 0x00cf, 0xea00\n"
        ".hword 0xdc88, 0x001e, 0xdf94, 0x001e\n"
        ".hword 0xdf94, 0x001e, 0xdf94, 0x001e\n"
        ".hword 0xdd34, 0x001e, 0xddd4, 0x001e\n"
        ".hword 0xde00, 0x001e, 0xdf80, 0x001e\n"
        ".hword 0xdfa0, 0x001e, 0xdf44, 0x001e\n"
        ".hword 0xdf94, 0x001e, 0xdf94, 0x001e\n"
        ".hword 0xdf38, 0x001e, 0x2000, 0xe3a0\n"
        ".hword 0x1002, 0xe1a0, 0x0006, 0xe3a0\n"
        ".hword 0x8977, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0008, 0x0a00\n"
        ".hword 0x0003, 0xe350, 0x000f, 0x0a00\n"
        ".hword 0x0004, 0xe350, 0x0016, 0x0a00\n"
        ".hword 0x22f0, 0xe59f, 0x1001, 0xe3a0\n"
        ".hword 0x0008, 0xe3a0, 0x1000, 0xe5c2\n"
        ".hword 0x0006, 0xea00, 0x12dc, 0xe59f\n"
        ".hword 0x0000, 0xe3a0, 0x0000, 0xe5c1\n"
        ".hword 0x0058, 0xe594, 0x1004, 0xe3a0\n"
        ".hword 0xa540, 0xeb02, 0x0009, 0xe3a0\n"
        ".hword 0x000c, 0xe584, 0x00a9, 0xea00\n"
        ".hword 0x12b8, 0xe59f, 0x0001, 0xe3a0\n"
        ".hword 0x0000, 0xe5c1, 0x0058, 0xe594\n"
        ".hword 0x1000, 0xe3a0, 0xa537, 0xeb02\n"
        ".hword 0x0004, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xfff4, 0xeaff, 0x1294, 0xe59f\n"
        ".hword 0x0001, 0xe3a0, 0x0000, 0xe5c1\n"
        ".hword 0x0058, 0xe594, 0x1003, 0xe3a0\n"
        ".hword 0xa52e, 0xeb02, 0x0004, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xffeb, 0xeaff\n"
        ".hword 0x0001, 0xe3a0, 0x5f02, 0xeb03\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x5ef3, 0xeb03, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x5edd, 0xeb03\n"
        ".hword 0x00e6, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x2b85, 0xeb03, 0x5244, 0xe59f\n"
        ".hword 0x0003, 0xe5d5, 0x0000, 0xe350\n"
        ".hword 0x0005, 0x1a00, 0x6f75, 0xeb02\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x6f59, 0xeb02, 0x0001, 0xe3a0\n"
        ".hword 0x0003, 0xe5c5, 0x0058, 0xe594\n"
        ".hword 0xc08a, 0xebfe, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x007d, 0x1a00\n"
        ".hword 0x0001, 0xe3a0, 0xf691, 0xeb01\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xadc6, 0xeb01, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xadbb, 0xeb01\n"
        ".hword 0x0058, 0xe594, 0x1001, 0xe3a0\n"
        ".hword 0xa506, 0xeb02, 0x0005, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xffc3, 0xeaff\n"
        ".hword 0x00e7, 0xe3a0, 0x2b66, 0xeb03\n"
        ".hword 0x0058, 0xe594, 0xf000, 0xe320\n"
        ".hword 0xc074, 0xebfe, 0x1001, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0xd66a, 0xeb00\n"
        ".hword 0x0006, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xffb8, 0xeaff, 0x0058, 0xe594\n"
        ".hword 0xc06c, 0xebfe, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xc4ad, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0002, 0x0a00, 0x1184, 0xe59f\n"
        ".hword 0x0001, 0xe3a0, 0x0002, 0xe5c1\n"
        ".hword 0x2044, 0xe594, 0x0000, 0xe352\n"
        ".hword 0x0010, 0x0a00, 0x0000, 0xe3a0\n"
        ".hword 0x1000, 0xe1a0, 0x0007, 0xe88d\n"
        ".hword 0x3000, 0xe1a0, 0x2001, 0xe3a0\n"
        ".hword 0x1008, 0xe28d, 0x000c, 0xe28d\n"
        ".hword 0x5928, 0xeb03, 0x1fa0, 0xe1b0\n"
        ".hword 0x5000, 0xe1a0, 0x5d80, 0x1b03\n"
        ".hword 0x0144, 0xe59f, 0x0b05, 0xe150\n"
        ".hword 0x0001, 0x13a0, 0x0000, 0x03a0\n"
        ".hword 0x0001, 0xe330, 0x0045, 0x1a00\n"
        ".hword 0x0004, 0xe1a0, 0xd406, 0xeb03\n"
        ".hword 0x00e6, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x2b39, 0xeb03, 0x5114, 0xe59f\n"
        ".hword 0x0001, 0xe5d5, 0x0000, 0xe350\n"
        ".hword 0x0001, 0xe3a0, 0x0011, 0x0a00\n"
        ".hword 0x5ea7, 0xeb03, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x5e98, 0xeb03\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x5e82, 0xeb03, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xa496, 0xeb02\n"
        ".hword 0x0000, 0xe3a0, 0x0002, 0xe5c5\n"
        ".hword 0x0058, 0xe594, 0x1002, 0xe3a0\n"
        ".hword 0xa4c0, 0xeb02, 0x0007, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xff7d, 0xeaff\n"
        ".hword 0xf000, 0xe320, 0x5e94, 0xeb03\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x5e85, 0xeb03, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x5e6f, 0xeb03\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xa483, 0xeb02, 0x0000, 0xe3a0\n"
        ".hword 0x0002, 0xe5c5, 0x0058, 0xe594\n"
        ".hword 0x1005, 0xe3a0, 0xa4ad, 0xeb02\n"
        ".hword 0x0009, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xff6a, 0xeaff, 0x0006, 0xe3a0\n"
        ".hword 0x000c, 0xe584, 0x0013, 0xea00\n"
        ".hword 0x0001, 0xe3a0, 0x5e7e, 0xeb03\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x5e6f, 0xeb03, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x5e59, 0xeb03\n"
        ".hword 0x0058, 0xe594, 0xf000, 0xe320\n"
        ".hword 0xc012, 0xebfe, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0008, 0x0a00\n"
        ".hword 0x0004, 0xea00, 0x0058, 0xe594\n"
        ".hword 0xc00c, 0xebfe, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0002, 0x0a00\n"
        ".hword 0xd014, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x8030, 0xe8bd, 0xd014, 0xe28d\n"
        ".hword 0x0001, 0xe3a0, 0x8030, 0xe8bd\n"
        ".hword 0xe310, 0x0043, 0x0000, 0xff80\n"
    );
};

// DECOMP_FUNC(0x00289b4c, 948)
extern "C" __attribute__((naked)) void CommonBg_func_00289b4c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x7000, 0xe3a0\n"
        ".hword 0xb304, 0xe59f, 0x8b06, 0xed2d\n"
        ".hword 0xd014, 0xe24d, 0x00d0, 0xe1db\n"
        ".hword 0x9abe, 0xeddf, 0x0000, 0xe350\n"
        ".hword 0x00a5, 0xca00, 0x0004, 0xe59b\n"
        ".hword 0x0000, 0xe350, 0x000a, 0x1a00\n"
        ".hword 0x12e4, 0xe59f, 0x0fb9, 0xe28f\n"
        ".hword 0x0000, 0xe1a0, 0x0001, 0xe3a0\n"
        ".hword 0x1c01, 0xe3a0, 0x0000, 0xe58d\n"
        ".hword 0x30e0, 0xe3a0, 0x2000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0xebf7, 0xeb00\n"
        ".hword 0x0004, 0xe58b, 0x4000, 0xe1a0\n"
        ".hword 0x10e0, 0xe3a0, 0xebde, 0xeb00\n"
        ".hword 0x12ec, 0xe59f, 0x02e4, 0xe59f\n"
        ".hword 0x5004, 0xe28d, 0x1000, 0xe58d\n"
        ".hword 0x3000, 0xe3a0, 0x0081, 0xe885\n"
        ".hword 0x2003, 0xe1a0, 0x1002, 0xe3a0\n"
        ".hword 0x0e2d, 0xe28f, 0xef66, 0xeb00\n"
        ".hword 0x12d4, 0xe59f, 0x0000, 0xe584\n"
        ".hword 0x3000, 0xe3a0, 0x0082, 0xe88d\n"
        ".hword 0x000c, 0xe58d, 0x2003, 0xe1a0\n"
        ".hword 0x10e5, 0xe3a0, 0x0faf, 0xe28f\n"
        ".hword 0x7008, 0xe58d, 0xebfe, 0xeb00\n"
        ".hword 0x12bc, 0xe59f, 0x0000, 0xe594\n"
        ".hword 0x3000, 0xe3a0, 0x0082, 0xe88d\n"
        ".hword 0x000c, 0xe58d, 0x12ac, 0xe59f\n"
        ".hword 0x2003, 0xe1a0, 0x0faa, 0xe28f\n"
        ".hword 0x7008, 0xe58d, 0xebf4, 0xeb00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xe5c5, 0xebfd, 0x6004, 0xe59b\n"
        ".hword 0x82a0, 0xe59f, 0x8aa8, 0xed9f\n"
        ".hword 0x8aa8, 0xeddf, 0x9aa8, 0xed9f\n"
        ".hword 0x5000, 0xe3a0, 0x0008, 0xe1a0\n"
        ".hword 0xdbdc, 0xeb00, 0x0a10, 0xee00\n"
        ".hword 0x0105, 0xe085, 0x4100, 0xe086\n"
        ".hword 0x00e1, 0xe3a0, 0x0a40, 0xeeb8\n"
        ".hword 0x0a06, 0xed84, 0xdbd5, 0xeb00\n"
        ".hword 0x0a10, 0xee00, 0x0013, 0xe3a0\n"
        ".hword 0x0a40, 0xeeb8, 0x0a07, 0xed84\n"
        ".hword 0xdbd0, 0xeb00, 0x0001, 0xe280\n"
        ".hword 0x0a10, 0xee00, 0x0013, 0xe3a0\n"
        ".hword 0x0a40, 0xeef8, 0x0a68, 0xeeb0\n"
        ".hword 0x0a88, 0xee00, 0x0a08, 0xed84\n"
        ".hword 0xdbc8, 0xeb00, 0x0001, 0xe280\n"
        ".hword 0x0a90, 0xee00, 0x0a68, 0xeeb0\n"
        ".hword 0x0014, 0xe3a0, 0x0a60, 0xeef8\n"
        ".hword 0x0a88, 0xee00, 0x0a09, 0xed84\n"
        ".hword 0xdbc0, 0xeb00, 0x0014, 0xe280\n"
        ".hword 0x0a10, 0xee00, 0x0a08, 0xedd4\n"
        ".hword 0x5001, 0xe285, 0x0a49, 0xeef4\n"
        ".hword 0x0a40, 0xeeb8, 0x0a08, 0xee20\n"
        ".hword 0xfa10, 0xeef1, 0x0a0a, 0xed84\n"
        ".hword 0x9a08, 0x0dc4, 0x0a09, 0xed94\n"
        ".hword 0x0a49, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x9a09, 0x0dc4, 0x0005, 0xe355\n"
        ".hword 0xffd1, 0xbaff, 0x91e8, 0xe59f\n"
        ".hword 0x80f0, 0xe3a0, 0xaa77, 0xed9f\n"
        ".hword 0xaa78, 0xeddf, 0x5000, 0xe3a0\n"
        ".hword 0xad88, 0xe189, 0x00f0, 0xe3a0\n"
        ".hword 0xdba8, 0xeb00, 0x0a10, 0xee00\n"
        ".hword 0x0105, 0xe085, 0x4100, 0xe086\n"
        ".hword 0x0013, 0xe3a0, 0x0a40, 0xeeb8\n"
        ".hword 0x0a1f, 0xed84, 0xdba1, 0xeb00\n"
        ".hword 0x0001, 0xe280, 0x0a10, 0xee00\n"
        ".hword 0x0014, 0xe3a0, 0x0a40, 0xeef8\n"
        ".hword 0x0a68, 0xeeb0, 0x0a88, 0xee00\n"
        ".hword 0x0a20, 0xed84, 0xdb99, 0xeb00\n"
        ".hword 0x0014, 0xe280, 0x0a10, 0xee00\n"
        ".hword 0xaa22, 0xed84, 0x78bc, 0xe1c4\n"
        ".hword 0x88be, 0xe1c4, 0x0002, 0xe3a0\n"
        ".hword 0x0a40, 0xeeb8, 0x0a08, 0xee20\n"
        ".hword 0x0a21, 0xed84, 0xdb8f, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0009, 0x1a00, 0x001e, 0xe3a0\n"
        ".hword 0xdb8a, 0xeb00, 0x18bc, 0xe1d4\n"
        ".hword 0x0000, 0xe041, 0x08bc, 0xe1c4\n"
        ".hword 0x001e, 0xe3a0, 0xdb85, 0xeb00\n"
        ".hword 0x18be, 0xe1d4, 0x0001, 0xe080\n"
        ".hword 0x08be, 0xe1c4, 0x0a20, 0xed94\n"
        ".hword 0x0a49, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x9a20, 0x0dc4, 0x0080, 0xe594\n"
        ".hword 0x0009, 0xe150, 0x0004, 0xaa00\n"
        ".hword 0x000a, 0xe150, 0x0002, 0x2a00\n"
        ".hword 0x0a10, 0xee00, 0x0a2a, 0xee20\n"
        ".hword 0x0a20, 0xed84, 0x5001, 0xe285\n"
        ".hword 0x0005, 0xe355, 0xffc8, 0xbaff\n"
        ".hword 0x9a04, 0xed86, 0x7008, 0xe586\n"
        ".hword 0x7014, 0xe586, 0x4004, 0xe59b\n"
        ".hword 0x0000, 0xe354, 0x000c, 0x0a00\n"
        ".hword 0x0008, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0009, 0x1a00, 0x0b01, 0xe3a0\n"
        ".hword 0xdb5f, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x03a0, 0x700c, 0x1584\n"
        ".hword 0x000c, 0x0584, 0x0001, 0xe3a0\n"
        ".hword 0x0008, 0xe584, 0x9a04, 0xedc4\n"
        ".hword 0x7014, 0xe584, 0x0000, 0xe5db\n"
        ".hword 0x0001, 0xe280, 0x0000, 0xe5cb\n"
        ".hword 0xd014, 0xe28d, 0x8b06, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd, 0xdc20, 0x0043\n"
        ".hword 0x0000, 0x3f80, 0x023a, 0x0000\n"
        ".hword 0x3a63, 0x535c, 0x544d, 0x5c34\n"
        ".hword 0x5258, 0x3644, 0x3638, 0x735c\n"
        ".hword 0x6464, 0x3473, 0x705c, 0x6f72\n"
        ".hword 0x7267, 0x6d61, 0x635c, 0x6d61\n"
        ".hword 0x5c70, 0x6f43, 0x6d6d, 0x6e6f\n"
        ".hword 0x6742, 0x435c, 0x6d6f, 0x6f6d\n"
        ".hword 0x426e, 0x2e67, 0x7063, 0x0070\n"
        ".hword 0xcc78, 0x001e, 0x090c, 0x001a\n"
        ".hword 0x4f43, 0x424d, 0x2047, 0x4143\n"
        ".hword 0x434c, 0x0000, 0xcc7c, 0x001e\n"
        ".hword 0x4f43, 0x424d, 0x2047, 0x4444\n"
        ".hword 0x4152, 0x0057, 0xd048, 0x001e\n"
        ".hword 0x015f, 0x0000, 0x4f43, 0x424d\n"
        ".hword 0x2047, 0x4444, 0x4152, 0x2057\n"
        ".hword 0x4146, 0x4544, 0x0000, 0x0000\n"
        ".hword 0x0131, 0x0000, 0xcccd, 0x3dcc\n"
        ".hword 0xcccd, 0xbdcc, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x42cc, 0xcccd, 0x3dcc\n"
        ".hword 0x0000, 0x4120\n"
    );
};

// DECOMP_FUNC(0x0021980c, 956)
extern "C" __attribute__((naked)) void ui_func_0021980c() {
    asm volatile(
        ".arm\n"
        ".hword 0x43f0, 0xe92d, 0x6000, 0xe3a0\n"
        ".hword 0x8b02, 0xed2d, 0xd06c, 0xe24d\n"
        ".hword 0x3064, 0xe28d, 0x2060, 0xe28d\n"
        ".hword 0x105c, 0xe28d, 0x0058, 0xe28d\n"
        ".hword 0x6000, 0xe58d, 0x0000, 0xe3a0\n"
        ".hword 0x001b, 0xe3a0, 0x99df, 0xeb02\n"
        ".hword 0x7354, 0xe59f, 0x8ad5, 0xed9f\n"
        ".hword 0x0000, 0xe350, 0x400c, 0xe247\n"
        ".hword 0x0005, 0x0a00, 0x8a00, 0xed84\n"
        ".hword 0x8a01, 0xed84, 0x8a02, 0xed84\n"
        ".hword 0x8a00, 0xed87, 0x8a01, 0xed87\n"
        ".hword 0x8a02, 0xed87, 0x0acc, 0xed9f\n"
        ".hword 0x1a18, 0xed9d, 0x0a01, 0xedd7\n"
        ".hword 0x001c, 0xe3a0, 0x0a00, 0xee41\n"
        ".hword 0x0a01, 0xedc7, 0x0a00, 0xedd7\n"
        ".hword 0x1a19, 0xed9d, 0x0a40, 0xee41\n"
        ".hword 0x0a00, 0xedc7, 0x9fcf, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0008, 0x1a00, 0x1a16, 0xed9d\n"
        ".hword 0x0abe, 0xed9f, 0x0a00, 0xedd4\n"
        ".hword 0x0a00, 0xee41, 0x0a00, 0xedc4\n"
        ".hword 0x0a02, 0xedd4, 0x1a17, 0xed9d\n"
        ".hword 0x0a40, 0xee41, 0x0a02, 0xedc4\n"
        ".hword 0x0017, 0xe3a0, 0x9fc1, 0xeb02\n"
        ".hword 0x8ab5, 0xeddf, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0a01, 0xed94\n"
        ".hword 0x0a68, 0xee30, 0x0a01, 0xed84\n"
        ".hword 0x0012, 0xe3a0, 0x9fb9, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0002, 0x0a00, 0x0a01, 0xed94\n"
        ".hword 0x0a28, 0xee30, 0x0a01, 0xed84\n"
        ".hword 0x52a0, 0xe59f, 0x1aa8, 0xed9f\n"
        ".hword 0x0018, 0xe245, 0x0a00, 0xedd5\n"
        ".hword 0x0a00, 0xed90, 0x0a60, 0xee30\n"
        ".hword 0x0a01, 0xed8d, 0x0a01, 0xed90\n"
        ".hword 0x0a01, 0xedd5, 0x0a60, 0xee30\n"
        ".hword 0x0a02, 0xed8d, 0x0a02, 0xed90\n"
        ".hword 0x0a02, 0xedd5, 0x0274, 0xe59f\n"
        ".hword 0x0a60, 0xee30, 0x0a03, 0xed8d\n"
        ".hword 0x1a02, 0xedd7, 0x0a02, 0xec97\n"
        ".hword 0x0a01, 0xee20, 0x0a81, 0xee60\n"
        ".hword 0x1a81, 0xee21, 0x0ac8, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0ac0, 0xeeb0\n"
        ".hword 0x0ac8, 0xeef4, 0x2001, 0x33a0\n"
        ".hword 0x2000, 0x23a0, 0x1a10, 0xee10\n"
        ".hword 0xfa10, 0xeef1, 0x0ae0, 0xeef0\n"
        ".hword 0x1ac8, 0xeeb4, 0x3001, 0x33a0\n"
        ".hword 0x3000, 0x23a0, 0xfa10, 0xeef1\n"
        ".hword 0x1ac1, 0xeeb0, 0x1a88, 0xeddf\n"
        ".hword 0xc001, 0x33a0, 0xc000, 0x23a0\n"
        ".hword 0x0000, 0xe151, 0x0003, 0xba00\n"
        ".hword 0x0a61, 0xee30, 0x1a10, 0xee10\n"
        ".hword 0x0000, 0xe151, 0xfffb, 0xaaff\n"
        ".hword 0x1a90, 0xee10, 0x0000, 0xe151\n"
        ".hword 0x0003, 0xba00, 0x0ae1, 0xee70\n"
        ".hword 0x1a90, 0xee10, 0x0000, 0xe151\n"
        ".hword 0xfffb, 0xaaff, 0x1a10, 0xee11\n"
        ".hword 0x0000, 0xe151, 0x0003, 0xba00\n"
        ".hword 0x1a61, 0xee31, 0x1a10, 0xee11\n"
        ".hword 0x0000, 0xe151, 0xfffb, 0xaaff\n"
        ".hword 0x1ac0, 0xeefc, 0x0000, 0xe352\n"
        ".hword 0x2004, 0xe28d, 0x0a90, 0xee11\n"
        ".hword 0x1ae0, 0xeefc, 0x0070, 0xe6ff\n"
        ".hword 0x1a90, 0xee11, 0x1ac1, 0xeefc\n"
        ".hword 0x1071, 0xe6ff, 0x80ff, 0xe201\n"
        ".hword 0x7a90, 0xee11, 0x0a90, 0xee01\n"
        ".hword 0x00ff, 0xe200, 0x7077, 0xe6ff\n"
        ".hword 0x90ff, 0xe207, 0x2a61, 0xeeb8\n"
        ".hword 0x1a90, 0xee01, 0x1184, 0xe59f\n"
        ".hword 0x2a61, 0xeef8, 0x7a90, 0xee01\n"
        ".hword 0x7200, 0xe081, 0x0208, 0xe081\n"
        ".hword 0x0a42, 0xee30, 0x3a01, 0xecb7\n"
        ".hword 0x1209, 0xe081, 0x1a61, 0xeef8\n"
        ".hword 0x2a00, 0xed90, 0x3a01, 0xedd0\n"
        ".hword 0x0ae2, 0xee70, 0x4a03, 0xec97\n"
        ".hword 0x0008, 0xe280, 0x2a00, 0xedd1\n"
        ".hword 0x5a02, 0xecd0, 0x3a24, 0xee00\n"
        ".hword 0x1a61, 0xee31, 0x1a01, 0xedd1\n"
        ".hword 0x1008, 0xe281, 0x2aa5, 0xee00\n"
        ".hword 0x6a02, 0xecd1, 0x4a05, 0xee00\n"
        ".hword 0x3a86, 0xee40, 0x0034, 0xe28d\n"
        ".hword 0x3a43, 0x1eb1, 0x2a26, 0xee41\n"
        ".hword 0x0000, 0xe353, 0x1a07, 0xee41\n"
        ".hword 0x2a42, 0x1eb1, 0x0000, 0xe35c\n"
        ".hword 0x6a42, 0xeeb1, 0x2a62, 0x1ef1\n"
        ".hword 0x1a21, 0xee23, 0x0a21, 0xee24\n"
        ".hword 0x5aa3, 0xee61, 0x4a22, 0xee64\n"
        ".hword 0x0a22, 0xee63, 0x2aa3, 0xee62\n"
        ".hword 0x3a23, 0xee23, 0x3a23, 0xee64\n"
        ".hword 0x5a04, 0xedcd, 0x5a64, 0xeeb0\n"
        ".hword 0x1a60, 0xeef0, 0x2a08, 0xedcd\n"
        ".hword 0x5a02, 0xee11, 0x1a82, 0xee14\n"
        ".hword 0x1a02, 0xee40, 0x0a82, 0xee00\n"
        ".hword 0x5a05, 0xed8d, 0x1a0a, 0xed8d\n"
        ".hword 0x1a06, 0xedcd, 0x0a09, 0xed8d\n"
        ".hword 0x6a0c, 0xed8d, 0x3a02, 0xec80\n"
        ".hword 0x601c, 0xe58d, 0x602c, 0xe58d\n"
        ".hword 0x603c, 0xe58d, 0x1010, 0xe28d\n"
        ".hword 0x0002, 0xe1a0, 0x4eec, 0xeb02\n"
        ".hword 0x0a00, 0xed95, 0x0a00, 0xedd4\n"
        ".hword 0x308c, 0xe59f, 0x008c, 0xe59f\n"
        ".hword 0x0a20, 0xee30, 0x2040, 0xe28d\n"
        ".hword 0x104c, 0xe28d, 0x0a10, 0xed8d\n"
        ".hword 0x0a01, 0xedd5, 0x1a01, 0xed94\n"
        ".hword 0x0a81, 0xee70, 0x0a11, 0xedcd\n"
        ".hword 0x1a02, 0xed95, 0x1a02, 0xedd4\n"
        ".hword 0x1a21, 0xee31, 0x1a12, 0xed8d\n"
        ".hword 0x1a01, 0xeddd, 0x0a21, 0xee30\n"
        ".hword 0x0a13, 0xed8d, 0x0a02, 0xed9d\n"
        ".hword 0x0a80, 0xee30, 0x0a14, 0xed8d\n"
        ".hword 0x0a03, 0xed9d, 0x0a00, 0xee31\n"
        ".hword 0x0a15, 0xed8d, 0xa146, 0xeb02\n"
        ".hword 0xd06c, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0x83f0, 0xe8bd, 0x9258, 0x004d\n"
        ".hword 0x0000, 0x0000, 0xcccd, 0x404c\n"
        ".hword 0x0000, 0x4120, 0x0000, 0x40a0\n"
        ".hword 0x9240, 0x004d, 0x0b61, 0x3f36\n"
        ".hword 0x0000, 0x4780, 0x0000, 0x4780\n"
        ".hword 0x7fc0, 0x0040, 0x9234, 0x004d\n"
        ".hword 0x8d20, 0x004d\n"
    );
};

// DECOMP_FUNC(0x003788a8, 956)
extern "C" __attribute__((naked)) void ui_func_003788a8() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0xd094, 0xe24d\n"
        ".hword 0x5000, 0xe1a0, 0x7003, 0xe1a0\n"
        ".hword 0x9002, 0xe1a0, 0x40d0, 0xe59d\n"
        ".hword 0x1000, 0xe592, 0x00bc, 0xe590\n"
        ".hword 0xb688, 0xeb01, 0xa000, 0xe1a0\n"
        ".hword 0x0000, 0xe597, 0x0000, 0xe354\n"
        ".hword 0x6000, 0xe3a0, 0x0028, 0xe58d\n"
        ".hword 0x0014, 0xe597, 0x002c, 0xe58d\n"
        ".hword 0x0014, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x0000, 0xe350, 0xa000, 0x11a0\n"
        ".hword 0x100a, 0xe1a0, 0x0050, 0xe28d\n"
        ".hword 0x0d96, 0xeb00, 0x1004, 0xe594\n"
        ".hword 0x0000, 0xe351, 0x000b, 0x0a00\n"
        ".hword 0x2028, 0xe28d, 0x0050, 0xe28d\n"
        ".hword 0xb8cd, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0x000f, 0x03a0, 0x0029, 0x0a00\n"
        ".hword 0x0050, 0xe28d, 0x0004, 0xe590\n"
        ".hword 0x1028, 0xe59d, 0x202c, 0xe28d\n"
        ".hword 0x1eab, 0xeb00, 0x0028, 0xe58d\n"
        ".hword 0x0098, 0xe59d, 0xc080, 0xe28d\n"
        ".hword 0x130c, 0xe59f, 0x8000, 0xe3a0\n"
        ".hword 0xb004, 0xe590, 0x0000, 0xe3e0\n"
        ".hword 0x0041, 0xe88c, 0x3004, 0xe3a0\n"
        ".hword 0x2008, 0xe3a0, 0x0008, 0xe28d\n"
        ".hword 0x357a, 0xfafd, 0x12e8, 0xe59f\n"
        ".hword 0x3004, 0xe3a0, 0x2008, 0xe3a0\n"
        ".hword 0x0030, 0xe28d, 0x3575, 0xfafd\n"
        ".hword 0x0098, 0xe59d, 0x1080, 0xe28d\n"
        ".hword 0x0000, 0xe35a, 0x009c, 0xe590\n"
        ".hword 0x0401, 0xe881, 0x0009, 0x0a00\n"
        ".hword 0x0000, 0xe354, 0x000d, 0x0a00\n"
        ".hword 0x0008, 0xe594, 0x0008, 0xe58d\n"
        ".hword 0x000c, 0xe594, 0x0010, 0xe58d\n"
        ".hword 0x0010, 0xe594, 0x0018, 0xe58d\n"
        ".hword 0x0014, 0xe594, 0x000c, 0xea00\n"
        ".hword 0x0000, 0xe35b, 0x0005, 0x03a0\n"
        ".hword 0x8001, 0x13a0, 0xfff1, 0x1aff\n"
        ".hword 0xd0a4, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x0004, 0xe597, 0x0008, 0xe58d\n"
        ".hword 0x0008, 0xe597, 0x0010, 0xe58d\n"
        ".hword 0x000c, 0xe597, 0x0018, 0xe58d\n"
        ".hword 0x0010, 0xe597, 0x4000, 0xe3a0\n"
        ".hword 0x0020, 0xe58d, 0x0000, 0xe3e0\n"
        ".hword 0x1008, 0xe28d, 0x6184, 0xe081\n"
        ".hword 0x0068, 0xe58d, 0x0004, 0xe595\n"
        ".hword 0x1000, 0xe596, 0x2068, 0xe28d\n"
        ".hword 0x5231, 0xebf7, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0023, 0x0a00\n"
        ".hword 0x1068, 0xe59d, 0x00bc, 0xe595\n"
        ".hword 0xb62e, 0xeb01, 0x2000, 0xe1b0\n"
        ".hword 0x2004, 0xe586, 0x0012, 0x0a00\n"
        ".hword 0x00bc, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x000c, 0x1280, 0x0000, 0xe58d\n"
        ".hword 0x0078, 0xe28d, 0x1004, 0xe080\n"
        ".hword 0x0030, 0xe28d, 0x3004, 0xe595\n"
        ".hword 0x0184, 0xe080, 0x0d72, 0xeb00\n"
        ".hword 0x0002, 0xe280, 0x0005, 0xe350\n"
        ".hword 0xf100, 0x379f, 0x0055, 0xea00\n"
        ".hword 0x8bc4, 0x0037, 0x8aac, 0x0037\n"
        ".hword 0x8ab8, 0x0037, 0x8ab8, 0x0037\n"
        ".hword 0x8aa0, 0x0037, 0x0000, 0xe35b\n"
        ".hword 0x0006, 0x03a0, 0x8001, 0x13a0\n"
        ".hword 0xffcc, 0x0aff, 0x0008, 0xea00\n"
        ".hword 0x0000, 0xe35b, 0x0003, 0x0a00\n"
        ".hword 0x0001, 0xea00, 0x0000, 0xe35b\n"
        ".hword 0x0040, 0x0a00, 0x8001, 0xe3a0\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe354\n"
        ".hword 0xffcd, 0x3aff, 0x10a0, 0xe595\n"
        ".hword 0x0098, 0xe59d, 0x202c, 0xe59d\n"
        ".hword 0x3008, 0xe285, 0x0965, 0xeb00\n"
        ".hword 0x0a04, 0xed99, 0x0a5f, 0xeddf\n"
        ".hword 0x4098, 0xe59d, 0x0ac0, 0xeeb8\n"
        ".hword 0x0004, 0xe1a0, 0x0a20, 0xee20\n"
        ".hword 0x0407, 0xeb00, 0x1014, 0xe5d9\n"
        ".hword 0x0004, 0xe1a0, 0x032f, 0xeb00\n"
        ".hword 0x1015, 0xe5d9, 0x0004, 0xe1a0\n"
        ".hword 0xf16e, 0xebfc, 0x1018, 0xe5d7\n"
        ".hword 0x0098, 0xe59d, 0x087f, 0xeb00\n"
        ".hword 0x11d9, 0xe1d7, 0x0098, 0xe59d\n"
        ".hword 0x08e1, 0xeb00, 0x1018, 0xe595\n"
        ".hword 0x0000, 0xe351, 0x0002, 0x0a00\n"
        ".hword 0x201c, 0xe595, 0x0098, 0xe59d\n"
        ".hword 0x0939, 0xeb00, 0x00c8, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x03a0\n"
        ".hword 0x0003, 0x0a00, 0x0001, 0xe350\n"
        ".hword 0x1000, 0x13a0, 0x0000, 0xe3a0\n"
        ".hword 0x10cc, 0x158d, 0x1028, 0xe59d\n"
        ".hword 0x008c, 0xe5cd, 0x00cc, 0xe59d\n"
        ".hword 0x0000, 0xe358, 0x1088, 0xe58d\n"
        ".hword 0x0090, 0xe58d, 0x0018, 0x0a00\n"
        ".hword 0x0004, 0xe595, 0x2088, 0xe28d\n"
        ".hword 0x1050, 0xe28d, 0x0050, 0xe58d\n"
        ".hword 0x00bc, 0xe595, 0x0054, 0xe58d\n"
        ".hword 0x0080, 0xe28d, 0x0058, 0xe58d\n"
        ".hword 0x0008, 0xe28d, 0x005c, 0xe58d\n"
        ".hword 0x0098, 0xe59d, 0x086d, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0x0009, 0x03a0\n"
        ".hword 0xff86, 0x0aff, 0x0025, 0xea00\n"
        ".hword 0xd0a4, 0xe28d, 0x0008, 0xe3a0\n"
        ".hword 0x8ff0, 0xe8bd, 0xd0a4, 0xe28d\n"
        ".hword 0x0012, 0xe3a0, 0x8ff0, 0xe8bd\n"
        ".hword 0xd0a4, 0xe28d, 0x00ff, 0xe3a0\n"
        ".hword 0x8ff0, 0xe8bd, 0x000c, 0xe59d\n"
        ".hword 0xa050, 0xe58d, 0x2088, 0xe28d\n"
        ".hword 0x0054, 0xe58d, 0x0034, 0xe59d\n"
        ".hword 0x1050, 0xe28d, 0x0064, 0xe58d\n"
        ".hword 0x0078, 0xe5dd, 0x0074, 0xe5cd\n"
        ".hword 0x0014, 0xe59d, 0x0058, 0xe58d\n"
        ".hword 0x003c, 0xe59d, 0x0068, 0xe58d\n"
        ".hword 0x0079, 0xe5dd, 0x0075, 0xe5cd\n"
        ".hword 0x001c, 0xe59d, 0x005c, 0xe58d\n"
        ".hword 0x0044, 0xe59d, 0x006c, 0xe58d\n"
        ".hword 0x007a, 0xe5dd, 0x0076, 0xe5cd\n"
        ".hword 0x0024, 0xe59d, 0x0060, 0xe58d\n"
        ".hword 0x004c, 0xe59d, 0x0070, 0xe58d\n"
        ".hword 0x007b, 0xe5dd, 0x0077, 0xe5cd\n"
        ".hword 0x0098, 0xe59d, 0x091b, 0xeb00\n"
        ".hword 0xd0a4, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x8ff0, 0xe8bd, 0xc158, 0x0014\n"
        ".hword 0x0204, 0x3c01\n"
    );
};

// DECOMP_FUNC(0x00323c00, 976)
extern "C" __attribute__((naked)) void ui_func_00323c00() {
    asm volatile(
        ".arm\n"
        ".hword 0x43f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x8001, 0xe3a0, 0x6001, 0xe1a0\n"
        ".hword 0x738c, 0xe59f, 0x5008, 0xe1a0\n"
        ".hword 0x8b08, 0xed2d, 0xd06c, 0xe24d\n"
        ".hword 0x0010, 0xe597, 0x0002, 0xe310\n"
        ".hword 0x0009, 0x1a00, 0x0001, 0xe3a0\n"
        ".hword 0x70e1, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x1a00, 0x0001, 0xe3a0\n"
        ".hword 0xa8d3, 0xebfc, 0x70dc, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x0a00\n"
        ".hword 0x5000, 0xe3a0, 0x0040, 0xe284\n"
        ".hword 0x9348, 0xe59f, 0x000f, 0xe890\n"
        ".hword 0xce33, 0xe289, 0x000f, 0xe88c\n"
        ".hword 0x033c, 0xe59f, 0x0009, 0xe5d0\n"
        ".hword 0x0000, 0xe350, 0x0328, 0x059f\n"
        ".hword 0xa8c9, 0x0bfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0000, 0xe1a0\n"
        ".hword 0x0314, 0xe59f, 0xf000, 0xe320\n"
        ".hword 0xa8b1, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0000, 0xe1a0\n"
        ".hword 0x9e33, 0xe289, 0xc040, 0xe284\n"
        ".hword 0x000f, 0xe899, 0x92fc, 0xe59f\n"
        ".hword 0x000f, 0xe88c, 0x0010, 0xe597\n"
        ".hword 0x72f4, 0xe59f, 0x0008, 0xe310\n"
        ".hword 0x5002, 0x1385, 0x0002, 0xe315\n"
        ".hword 0x001b, 0x0a00, 0x0068, 0xe594\n"
        ".hword 0x0018, 0xe310, 0x0018, 0x0a00\n"
        ".hword 0x10d0, 0xe289, 0x0c01, 0xe287\n"
        ".hword 0x100e, 0xe891, 0x0000, 0xe356\n"
        ".hword 0x100e, 0xe880, 0x0004, 0x0a00\n"
        ".hword 0x10e0, 0xe289, 0x0e11, 0xe287\n"
        ".hword 0x100e, 0xe891, 0x100e, 0xe880\n"
        ".hword 0x96b2, 0xebfc, 0x0c01, 0xe287\n"
        ".hword 0xc008, 0xe28d, 0x000e, 0xe890\n"
        ".hword 0x010c, 0xe597, 0x0014, 0xe58d\n"
        ".hword 0x000e, 0xe88c, 0x2040, 0xe28d\n"
        ".hword 0x1008, 0xe28d, 0x0004, 0xe1a0\n"
        ".hword 0x0000, 0xe1a0, 0xc040, 0xe28d\n"
        ".hword 0x000f, 0xe89c, 0xc040, 0xe284\n"
        ".hword 0x000f, 0xe88c, 0x0000, 0xe356\n"
        ".hword 0x0016, 0x0a00, 0x0004, 0xe1a0\n"
        ".hword 0x96b5, 0xebfc, 0x10e0, 0xe289\n"
        ".hword 0x0e11, 0xe287, 0x100e, 0xe891\n"
        ".hword 0x100e, 0xe880, 0x0a40, 0xed97\n"
        ".hword 0x0a44, 0xedd7, 0x0a60, 0xee30\n"
        ".hword 0x0a40, 0xed87, 0x0a41, 0xed97\n"
        ".hword 0x0a45, 0xedd7, 0x0a60, 0xee30\n"
        ".hword 0x0a41, 0xed87, 0x0a42, 0xed97\n"
        ".hword 0x0a46, 0xedd7, 0x0a60, 0xee30\n"
        ".hword 0x0a42, 0xed87, 0x0a47, 0xedd7\n"
        ".hword 0x0a43, 0xed97, 0x0a60, 0xee30\n"
        ".hword 0x0a43, 0xed87, 0x0003, 0xea00\n"
        ".hword 0x4040, 0xe284, 0x0c01, 0xe287\n"
        ".hword 0x100e, 0xe894, 0x100e, 0xe880\n"
        ".hword 0x1f42, 0xe287, 0x0f41, 0xe287\n"
        ".hword 0x8a7e, 0xed9f, 0x9a40, 0xedd7\n"
        ".hword 0x8a41, 0xedd7, 0x0000, 0xe356\n"
        ".hword 0xaa02, 0xec91, 0x10d0, 0xe289\n"
        ".hword 0x8a41, 0xed87, 0x0a40, 0xed97\n"
        ".hword 0x100e, 0xe891, 0x0a00, 0xee20\n"
        ".hword 0x0a02, 0xecd0, 0x0c01, 0xe287\n"
        ".hword 0x100e, 0xe880, 0x0aa0, 0xee00\n"
        ".hword 0x0a01, 0xee01, 0x9ac0, 0xeeb1\n"
        ".hword 0x0004, 0x0a00, 0x90e0, 0xe289\n"
        ".hword 0x0e11, 0xe287, 0x100e, 0xe899\n"
        ".hword 0x100e, 0xe880, 0x966f, 0xebfc\n"
        ".hword 0x0f42, 0xe287, 0x0a40, 0xedd7\n"
        ".hword 0x0a41, 0xed97, 0xba66, 0xed9f\n"
        ".hword 0x1a02, 0xec90, 0x0010, 0xe28d\n"
        ".hword 0x0a02, 0xedcd, 0x0a03, 0xed8d\n"
        ".hword 0x0a06, 0xedcd, 0x0a07, 0xed8d\n"
        ".hword 0x0a28, 0xee30, 0x1a02, 0xec80\n"
        ".hword 0x0020, 0xe28d, 0x0a07, 0xed8d\n"
        ".hword 0x0a48, 0xeeb4, 0x1a02, 0xec80\n"
        ".hword 0xfa10, 0xeef1, 0x0002, 0x1a00\n"
        ".hword 0x0a03, 0xed9d, 0x0a0b, 0xee30\n"
        ".hword 0x0a07, 0xed8d, 0x9ac8, 0xeeb4\n"
        ".hword 0x4150, 0xe59f, 0xfa10, 0xeef1\n"
        ".hword 0x0005, 0xda00, 0x0a49, 0xeeb0\n"
        ".hword 0x3000, 0xe3a0, 0x2003, 0xe1a0\n"
        ".hword 0x1004, 0xe1a0, 0x0018, 0xe28d\n"
        ".hword 0xd8b1, 0xebfb, 0x6018, 0xe28d\n"
        ".hword 0x0a68, 0xeef0, 0x000f, 0xe896\n"
        ".hword 0x6030, 0xe28d, 0x000f, 0xe886\n"
        ".hword 0x0a03, 0xed9d, 0x1a0b, 0xee30\n"
        ".hword 0x0a40, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x1a0d, 0xed8d, 0x000a, 0x0a00\n"
        ".hword 0x0a49, 0xeeb0, 0x3000, 0xe3a0\n"
        ".hword 0x10fc, 0xe59f, 0x2003, 0xe1a0\n"
        ".hword 0x0030, 0xe28d, 0xd8a0, 0xebfb\n"
        ".hword 0x3000, 0xe3a0, 0x2004, 0xe1a0\n"
        ".hword 0x1018, 0xe28d, 0x0030, 0xe28d\n"
        ".hword 0x7d2a, 0xebfc, 0x9a40, 0xedc7\n"
        ".hword 0x8a41, 0xedc7, 0x1f42, 0xe287\n"
        ".hword 0x6008, 0xe28d, 0xaa02, 0xec81\n"
        ".hword 0x0e11, 0xe287, 0x100e, 0xe896\n"
        ".hword 0x100e, 0xe880, 0x9631, 0xebfc\n"
        ".hword 0x0c01, 0xe287, 0x6050, 0xe28d\n"
        ".hword 0x000e, 0xe890, 0x010c, 0xe597\n"
        ".hword 0x005c, 0xe58d, 0x000e, 0xe886\n"
        ".hword 0x3000, 0xe3a0, 0x2004, 0xe1a0\n"
        ".hword 0x1050, 0xe28d, 0x0018, 0xe28d\n"
        ".hword 0x7d16, 0xebfc, 0x3000, 0xe3a0\n"
        ".hword 0x2004, 0xe1a0, 0x1050, 0xe28d\n"
        ".hword 0x0030, 0xe28d, 0x7d11, 0xebfc\n"
        ".hword 0x1078, 0xe59f, 0x0078, 0xe59f\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe1a0\n"
        ".hword 0x0010, 0xe3a0, 0x0101, 0xe88d\n"
        ".hword 0x3068, 0xe3a0, 0x2000, 0xe3a0\n"
        ".hword 0x1c01, 0xe3a0, 0x0801, 0xe3a0\n"
        ".hword 0x7d4b, 0xebfe, 0x9050, 0xe28d\n"
        ".hword 0x1009, 0xe3a0, 0x104c, 0xe899\n"
        ".hword 0x9004, 0xe280, 0x4018, 0xe580\n"
        ".hword 0x104e, 0xe889, 0x1000, 0xe3a0\n"
        ".hword 0xcd15, 0xebfc, 0xd06c, 0xe28d\n"
        ".hword 0x0005, 0xe1a0, 0x8b08, 0xecbd\n"
        ".hword 0x83f0, 0xe8bd, 0xf900, 0x0044\n"
        ".hword 0x8f40, 0x004d, 0xea80, 0x0044\n"
        ".hword 0x8b40, 0x004d, 0xa81c, 0x004e\n"
        ".hword 0x0000, 0x0000, 0x0000, 0xc000\n"
        ".hword 0xc0c0, 0xff00, 0x8080, 0xff80\n"
        ".hword 0x02d9, 0x0000, 0x93d8, 0x0040\n"
    );
};

// DECOMP_FUNC(0x003991c4, 976)
extern "C" __attribute__((naked)) void camp_func_003991c4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff8, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x6000, 0xe3a0, 0x7faf, 0xebfc\n"
        ".hword 0x0001, 0xe350, 0x7000, 0xe1a0\n"
        ".hword 0x0002, 0x1357, 0x0006, 0x1357\n"
        ".hword 0x00e4, 0x1a00, 0x7fae, 0xebfc\n"
        ".hword 0x1b01, 0xe284, 0x5000, 0xe1a0\n"
        ".hword 0x1f47, 0xe281, 0x0003, 0xe3a0\n"
        ".hword 0x1000, 0xe58d, 0x1080, 0xe084\n"
        ".hword 0x1b02, 0xe281, 0x12f0, 0xe1d1\n"
        ".hword 0x0005, 0xe151, 0x004f, 0x1a00\n"
        ".hword 0x0000, 0xe355, 0x004d, 0xda00\n"
        ".hword 0x1029, 0xe5d4, 0x8000, 0xe3a0\n"
        ".hword 0x6003, 0xe240, 0x0000, 0xe351\n"
        ".hword 0x0024, 0x0a00, 0x0005, 0xe1a0\n"
        ".hword 0x5996, 0xebfc, 0x0000, 0xe350\n"
        ".hword 0x01d0, 0x11c4, 0xb33c, 0xe59f\n"
        ".hword 0x9010, 0xe284, 0x01f8, 0x11c4\n"
        ".hword 0x0006, 0xe1a0, 0x1008, 0xe1a0\n"
        ".hword 0x169b, 0xe0e0, 0x0600, 0xe899\n"
        ".hword 0x11c0, 0xe1a0, 0x0fc0, 0xe041\n"
        ".hword 0x0180, 0xe040, 0x1080, 0xe086\n"
        ".hword 0x0000, 0xe59d, 0x00b8, 0xebfc\n"
        ".hword 0x0006, 0xe1a0, 0x869b, 0xe0e0\n"
        ".hword 0x6000, 0xe1a0, 0x01c0, 0xe1a0\n"
        ".hword 0x1fc6, 0xe040, 0x0000, 0xe59d\n"
        ".hword 0x118b, 0xebfc, 0x0000, 0xe59d\n"
        ".hword 0xf000, 0xe320, 0x9f01, 0xebfa\n"
        ".hword 0x0010, 0xe584, 0x0000, 0xe59d\n"
        ".hword 0x1444, 0xebfc, 0x1010, 0xe594\n"
        ".hword 0x6001, 0xe3a0, 0x0014, 0xe584\n"
        ".hword 0x0009, 0xe151, 0x000a, 0x0150\n"
        ".hword 0x0027, 0x0a00, 0x001e, 0xea00\n"
        ".hword 0xb2bc, 0xe59f, 0x1008, 0xe1a0\n"
        ".hword 0x0006, 0xe1a0, 0x9010, 0xe284\n"
        ".hword 0x169b, 0xe0e0, 0x0600, 0xe899\n"
        ".hword 0x8648, 0xe5c4, 0x11c0, 0xe1a0\n"
        ".hword 0x0fc0, 0xe041, 0x0200, 0xe040\n"
        ".hword 0x1006, 0xe080, 0x0d16, 0xe284\n"
        ".hword 0x0097, 0xebfc, 0x1008, 0xe1a0\n"
        ".hword 0x169b, 0xe0e6, 0x0d16, 0xe284\n"
        ".hword 0x11c6, 0xe1a0, 0x1fc6, 0xe041\n"
        ".hword 0x116b, 0xebfc, 0x0d16, 0xe284\n"
        ".hword 0xf000, 0xe320, 0x9ee1, 0xebfa\n"
        ".hword 0x0010, 0xe584, 0x0d16, 0xe284\n"
        ".hword 0x1424, 0xebfc, 0x1010, 0xe594\n"
        ".hword 0x6001, 0xe3a0, 0x0014, 0xe584\n"
        ".hword 0x0009, 0xe151, 0x000a, 0x0150\n"
        ".hword 0x0007, 0x0a00, 0x0244, 0xe59f\n"
        ".hword 0x8bad, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0002, 0xea00\n"
        ".hword 0x0001, 0xe280, 0x008a, 0xe350\n"
        ".hword 0xffa7, 0xbaff, 0x008b, 0xe3a0\n"
        ".hword 0x1080, 0xe084, 0x1b02, 0xe281\n"
        ".hword 0x12f0, 0xe1d1, 0x0005, 0xe151\n"
        ".hword 0x0035, 0x1a00, 0x808b, 0xe240\n"
        ".hword 0x0b01, 0xe284, 0x0f79, 0xe280\n"
        ".hword 0xa000, 0xe1a0, 0x9ec5, 0xebfa\n"
        ".hword 0x9000, 0xe1a0, 0x000a, 0xe1a0\n"
        ".hword 0x1408, 0xebfc, 0x0d16, 0xe284\n"
        ".hword 0xf000, 0xe320, 0x1405, 0xebfc\n"
        ".hword 0x1029, 0xe5d4, 0x6070, 0xe6bf\n"
        ".hword 0x0000, 0xe351, 0x000e, 0x1a00\n"
        ".hword 0x0001, 0xe3a0, 0x0648, 0xe5c4\n"
        ".hword 0x1006, 0xe3a0, 0x0d16, 0xe284\n"
        ".hword 0x113d, 0xebfc, 0x1008, 0xe1a0\n"
        ".hword 0x000a, 0xe1a0, 0x0060, 0xebfc\n"
        ".hword 0x0d16, 0xe284, 0xf000, 0xe320\n"
        ".hword 0x9eb0, 0xebfa, 0x0010, 0xe584\n"
        ".hword 0x0d16, 0xe284, 0x13f3, 0xebfc\n"
        ".hword 0x0014, 0xe584, 0x0002, 0xe357\n"
        ".hword 0x000a, 0x0a00, 0x0006, 0xe357\n"
        ".hword 0x0006, 0x0a00, 0x0005, 0xe1a0\n"
        ".hword 0x5922, 0xebfc, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0001, 0x0a00\n"
        ".hword 0x0170, 0xe59f, 0x8b78, 0xebfc\n"
        ".hword 0x6001, 0xe3a0, 0x000d, 0xea00\n"
        ".hword 0x000a, 0xe1a0, 0x9e9d, 0xebfa\n"
        ".hword 0x0009, 0xe150, 0xf000, 0xe320\n"
        ".hword 0xfff6, 0x1aff, 0x0d16, 0xe284\n"
        ".hword 0x13de, 0xebfc, 0x0006, 0xe150\n"
        ".hword 0xf000, 0xe320, 0xfff1, 0x1aff\n"
        ".hword 0xfff2, 0xeaff, 0x0001, 0xe280\n"
        ".hword 0x008e, 0xe350, 0xffc1, 0xbaff\n"
        ".hword 0x0029, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x02fc, 0x11d4, 0x007e, 0x1350\n"
        ".hword 0x003f, 0xda00, 0x0b02, 0xe284\n"
        ".hword 0x12f0, 0xe1d0, 0x0005, 0xe151\n"
        ".hword 0x000c, 0x1a00, 0x0000, 0xe59d\n"
        ".hword 0x1775, 0xebfc, 0x4000, 0xe1a0\n"
        ".hword 0x0000, 0xe59d, 0x176c, 0xebfc\n"
        ".hword 0x0004, 0xe080, 0x1001, 0xe240\n"
        ".hword 0x0000, 0xe351, 0x0000, 0xa59d\n"
        ".hword 0x1654, 0xabfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x002e, 0xea00\n"
        ".hword 0x12f2, 0xe1d0, 0x0005, 0xe151\n"
        ".hword 0x0011, 0x1a00, 0x0000, 0xe59d\n"
        ".hword 0x1765, 0xebfc, 0x4000, 0xe1a0\n"
        ".hword 0x0000, 0xe59d, 0x175c, 0xebfc\n"
        ".hword 0x0004, 0xe080, 0x4001, 0xe280\n"
        ".hword 0x0000, 0xe59d, 0x1703, 0xebfc\n"
        ".hword 0x0004, 0xe150, 0xf000, 0xe320\n"
        ".hword 0x001f, 0xda00, 0x0000, 0xe59d\n"
        ".hword 0x1004, 0xe1a0, 0x163f, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0019, 0xea00, 0x02f4, 0xe1d0\n"
        ".hword 0x0005, 0xe150, 0x0016, 0x1a00\n"
        ".hword 0x0000, 0xe59d, 0x16f5, 0xebfc\n"
        ".hword 0x5000, 0xe1a0, 0x1068, 0xe59f\n"
        ".hword 0x002e, 0xe3a0, 0x9868, 0xebfc\n"
        ".hword 0x4000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xa819, 0xebf8, 0x10ba, 0xe1d4\n"
        ".hword 0x0001, 0xe040, 0x0070, 0xe6bf\n"
        ".hword 0x0000, 0xe350, 0x0008, 0xba00\n"
        ".hword 0x100c, 0xe594, 0x10f2, 0xe1d1\n"
        ".hword 0x0000, 0xe151, 0x0004, 0xda00\n"
        ".hword 0x0590, 0xe000, 0xb2fd, 0xebfc\n"
        ".hword 0x1070, 0xe6bf, 0x0000, 0xe59d\n"
        ".hword 0x1622, 0xebfc, 0x0000, 0xe356\n"
        ".hword 0x0007, 0x11a0, 0x0000, 0x1a00\n"
        ".hword 0x0000, 0xe3a0, 0x8ff8, 0xe8bd\n"
        ".hword 0x2493, 0x9249, 0x8889, 0x8888\n"
        ".hword 0x016c, 0x0100, 0x014e, 0x0000\n"
    );
};

// DECOMP_FUNC(0x002ef28c, 984)
extern "C" __attribute__((naked)) void engine_func_002ef28c() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0xdb05, 0xe24d\n"
        ".hword 0x68e9, 0xebfe, 0x73bc, 0xe59f\n"
        ".hword 0x0000, 0xe350, 0x8000, 0xe3a0\n"
        ".hword 0x0008, 0x1a00, 0x0000, 0xe3a0\n"
        ".hword 0x5962, 0xebff, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0x9495, 0xebfd\n"
        ".hword 0x1000, 0xe3a0, 0x0001, 0xe3a0\n"
        ".hword 0x9492, 0xebfd, 0x8000, 0xe587\n"
        ".hword 0x0000, 0xe3a0, 0x9489, 0xebfd\n"
        ".hword 0x000e, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x00d2, 0xea00, 0xf318, 0x002e\n"
        ".hword 0xf3d8, 0x002e, 0xf438, 0x002e\n"
        ".hword 0xf464, 0x002e, 0xf490, 0x002e\n"
        ".hword 0xf62c, 0x002e, 0xf62c, 0x002e\n"
        ".hword 0xf62c, 0x002e, 0xf62c, 0x002e\n"
        ".hword 0xf62c, 0x002e, 0xf580, 0x002e\n"
        ".hword 0xf5ac, 0x002e, 0xf5d8, 0x002e\n"
        ".hword 0xf650, 0x002e, 0x0000, 0xe3a0\n"
        ".hword 0x9f0f, 0xebfe, 0x9000, 0xe1a0\n"
        ".hword 0x0001, 0xe3a0, 0x9f0c, 0xebfe\n"
        ".hword 0xa000, 0xe1a0, 0x6000, 0xe3a0\n"
        ".hword 0x4001, 0xe3a0, 0x500d, 0xe1a0\n"
        ".hword 0x0074, 0xe6ff, 0x8104, 0xe785\n"
        ".hword 0x2806, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0008, 0x0a00\n"
        ".hword 0x10b6, 0xe1d0, 0x0001, 0xe311\n"
        ".hword 0x0005, 0x0a00, 0x0003, 0xe5d0\n"
        ".hword 0x0000, 0xe159, 0x0002, 0xca00\n"
        ".hword 0x0000, 0xe15a, 0x4106, 0xa785\n"
        ".hword 0x6001, 0xa286, 0x4001, 0xe284\n"
        ".hword 0x0c05, 0xe354, 0xffed, 0xbaff\n"
        ".hword 0x0000, 0xe356, 0x00b0, 0xda00\n"
        ".hword 0x0001, 0xe246, 0x0070, 0xe6ff\n"
        ".hword 0x460c, 0xebff, 0x0100, 0xe795\n"
        ".hword 0x4070, 0xe6ff, 0xb43d, 0xebfe\n"
        ".hword 0x2000, 0xe3a0, 0x1004, 0xe1a0\n"
        ".hword 0xb42d, 0xebfe, 0x1001, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x9455, 0xebfd\n"
        ".hword 0x1004, 0xe1a0, 0x0001, 0xe3a0\n"
        ".hword 0x8000, 0xe587, 0x9451, 0xebfd\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0094, 0xea00, 0x0001, 0xe3a0\n"
        ".hword 0x9446, 0xebfd, 0x2000, 0xe3a0\n"
        ".hword 0x1002, 0xe1a0, 0x8bf8, 0xebfd\n"
        ".hword 0x4000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0x688b, 0xebfe, 0x0004, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x6825, 0xebfe\n"
        ".hword 0x1004, 0xe1a0, 0x0002, 0xe3a0\n"
        ".hword 0x9440, 0xebfd, 0x2001, 0xe3a0\n"
        ".hword 0x1000, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x6250, 0xebfd, 0x1002, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x9439, 0xebfd\n"
        ".hword 0x8000, 0xe587, 0xf000, 0xe320\n"
        ".hword 0x007c, 0xea00, 0x0002, 0xe3a0\n"
        ".hword 0x942e, 0xebfd, 0x2000, 0xe3a0\n"
        ".hword 0x100f, 0xe3a0, 0x6245, 0xebfd\n"
        ".hword 0x1003, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x942e, 0xebfd, 0x8000, 0xe587\n"
        ".hword 0xf000, 0xe320, 0x0071, 0xea00\n"
        ".hword 0x0000, 0xe597, 0x0001, 0xe280\n"
        ".hword 0x000f, 0xe350, 0x0000, 0xe587\n"
        ".hword 0x006c, 0xba00, 0x1004, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x9423, 0xebfd\n"
        ".hword 0x8000, 0xe587, 0xf000, 0xe320\n"
        ".hword 0x0066, 0xea00, 0x0001, 0xe3a0\n"
        ".hword 0x9418, 0xebfd, 0x0070, 0xe6ff\n"
        ".hword 0xf000, 0xe320, 0x27af, 0xebff\n"
        ".hword 0x4008, 0xe28d, 0x1080, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x559e, 0xebff\n"
        ".hword 0x5088, 0xe28d, 0x1080, 0xe3a0\n"
        ".hword 0x0005, 0xe1a0, 0x559a, 0xebff\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x940a, 0xebfd, 0x0070, 0xe6ff\n"
        ".hword 0xf000, 0xe320, 0x375f, 0xebff\n"
        ".hword 0x1000, 0xe1a0, 0x0004, 0xe1a0\n"
        ".hword 0x40e0, 0xebff, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x9401, 0xebfd\n"
        ".hword 0x0070, 0xe6ff, 0x1001, 0xe3a0\n"
        ".hword 0x36c7, 0xebff, 0x1000, 0xe1a0\n"
        ".hword 0x0005, 0xe1a0, 0x40d7, 0xebff\n"
        ".hword 0x1004, 0xe1a0, 0x0008, 0xe3a0\n"
        ".hword 0x98fa, 0xebfe, 0x1005, 0xe1a0\n"
        ".hword 0x0009, 0xe3a0, 0x98f7, 0xebfe\n"
        ".hword 0x001e, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x1529, 0xebff, 0x4000, 0xe1a0\n"
        ".hword 0x0014, 0xe3a0, 0x42f4, 0xebff\n"
        ".hword 0x8000, 0xe58d, 0x2000, 0xe597\n"
        ".hword 0x3006, 0xe3a0, 0x1038, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x96c5, 0xebfd\n"
        ".hword 0x1000, 0xe597, 0x0001, 0xe350\n"
        ".hword 0x0001, 0xe281, 0x0000, 0xe587\n"
        ".hword 0x0030, 0x1a00, 0x100a, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x93e7, 0xebfd\n"
        ".hword 0x8000, 0xe587, 0xf000, 0xe320\n"
        ".hword 0x002a, 0xea00, 0x0002, 0xe3a0\n"
        ".hword 0x93dc, 0xebfd, 0x2001, 0xe3a0\n"
        ".hword 0x100a, 0xe3a0, 0x61f3, 0xebfd\n"
        ".hword 0x100b, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x93dc, 0xebfd, 0x8000, 0xe587\n"
        ".hword 0xf000, 0xe320, 0x001f, 0xea00\n"
        ".hword 0x0000, 0xe597, 0x0001, 0xe280\n"
        ".hword 0x000a, 0xe350, 0x0000, 0xe587\n"
        ".hword 0x001a, 0xba00, 0x100c, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x93d1, 0xebfd\n"
        ".hword 0x8000, 0xe587, 0xf000, 0xe320\n"
        ".hword 0x0014, 0xea00, 0x0002, 0xe3a0\n"
        ".hword 0x93c6, 0xebfd, 0x4000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x3f8b, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0008, 0x0a00, 0x0004, 0xe1a0\n"
        ".hword 0x4531, 0xebff, 0x100c, 0xe590\n"
        ".hword 0x0001, 0xe351, 0x000a, 0x0a00\n"
        ".hword 0x1001, 0xe3a0, 0x0a12, 0xed9f\n"
        ".hword 0x0a0a, 0xed80, 0x1030, 0xe5c0\n"
        ".hword 0x100d, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x93ba, 0xebfd, 0x8000, 0xe587\n"
        ".hword 0xdb05, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x87f0, 0xe8bd, 0x1000, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x53dc, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xfff2, 0xeaff, 0xdb05, 0xe28d\n"
        ".hword 0x0001, 0xe3a0, 0x87f0, 0xe8bd\n"
        ".hword 0xcfa0, 0x0044, 0x0000, 0xbe80\n"
    );
};

// DECOMP_FUNC(0x0039b1b0, 988)
extern "C" __attribute__((naked)) void ui_func_0039b1b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x6000, 0xe1a0\n"
        ".hword 0x8b0c, 0xed2d, 0xd02c, 0xe24d\n"
        ".hword 0x9e55, 0xebfc, 0x4000, 0xe1a0\n"
        ".hword 0x000b, 0xe3a0, 0x0010, 0xe58d\n"
        ".hword 0x0c01, 0xe286, 0x0062, 0xe280\n"
        ".hword 0x7000, 0xe3a0, 0x001c, 0xe58d\n"
        ".hword 0x5b5c, 0xebfa, 0x1d5a, 0xe5d4\n"
        ".hword 0x9c0d, 0xe284, 0x8a02, 0xec90\n"
        ".hword 0x000c, 0xe351, 0xb364, 0x059f\n"
        ".hword 0xb36c, 0x159f, 0x9ad8, 0x0d9f\n"
        ".hword 0x9ad8, 0x0ddf, 0x9ad9, 0x1d9f\n"
        ".hword 0x9ad9, 0x1ddf, 0x3018, 0xe28d\n"
        ".hword 0x2014, 0xe28d, 0x100b, 0xe1a0\n"
        ".hword 0x0013, 0xe3a0, 0xc475, 0xebfa\n"
        ".hword 0x0010, 0xe596, 0x0020, 0xe310\n"
        ".hword 0x001c, 0xe59d, 0x7001, 0x03a0\n"
        ".hword 0x5d63, 0xebfa, 0x1020, 0xe28d\n"
        ".hword 0x0f59, 0xe286, 0x5ac2, 0xebfa\n"
        ".hword 0x4000, 0xe3a0, 0xcacb, 0xed9f\n"
        ".hword 0xcacb, 0xeddf, 0xdacb, 0xed9f\n"
        ".hword 0xdacb, 0xeddf, 0xa004, 0xe1a0\n"
        ".hword 0x5204, 0xe086, 0x06b2, 0xe1d5\n"
        ".hword 0x0000, 0xe350, 0x00b7, 0x0a00\n"
        ".hword 0x001c, 0xe59d, 0x5d59, 0xebfa\n"
        ".hword 0x16f2, 0xe1d5, 0x0001, 0xe150\n"
        ".hword 0x00b2, 0x1a00, 0x05da, 0xe1d9\n"
        ".hword 0x000c, 0xe350, 0x06d4, 0xe1d5\n"
        ".hword 0x0180, 0xe086, 0x1b88, 0xe590\n"
        ".hword 0x0b8c, 0xe590, 0x1a10, 0xee00\n"
        ".hword 0x0a90, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeef8, 0x0039, 0x0a00\n"
        ".hword 0x0a0d, 0xee20, 0x0a8d, 0xee60\n"
        ".hword 0x0ac0, 0xeebd, 0x0ae0, 0xeefd\n"
        ".hword 0x0a10, 0xee10, 0x1a90, 0xee10\n"
        ".hword 0x0070, 0xe6bf, 0x1071, 0xe6bf\n"
        ".hword 0x0a90, 0xee00, 0x36fa, 0xe1d5\n"
        ".hword 0x2a06, 0xeddd, 0x26fc, 0xe1d5\n"
        ".hword 0x3a90, 0xee01, 0x1a10, 0xee00\n"
        ".hword 0x2ae0, 0xeeb8, 0x0ae2, 0xeef8\n"
        ".hword 0x2a90, 0xee02, 0x1a05, 0xed9d\n"
        ".hword 0x1ae1, 0xeef8, 0x0ac0, 0xeeb8\n"
        ".hword 0x1ac1, 0xeeb8, 0x2ae2, 0xeef8\n"
        ".hword 0x2a89, 0xee01, 0x0a89, 0xee02\n"
        ".hword 0x1ac2, 0xeefd, 0x0ac0, 0xeebd\n"
        ".hword 0x0a90, 0xee11, 0x1a10, 0xee10\n"
        ".hword 0x0070, 0xe6bf, 0x0a10, 0xee00\n"
        ".hword 0x1071, 0xe6bf, 0x1a90, 0xee01\n"
        ".hword 0x2ac0, 0xeeb8, 0x0ae1, 0xeeb8\n"
        ".hword 0x1a69, 0xee72, 0x2a69, 0xee30\n"
        ".hword 0x0ae1, 0xeebd, 0x1ac2, 0xeefd\n"
        ".hword 0x0a10, 0xee10, 0x1a90, 0xee11\n"
        ".hword 0x0070, 0xe6bf, 0x0a10, 0xee00\n"
        ".hword 0x1071, 0xe6bf, 0x1a10, 0xee02\n"
        ".hword 0x1ac0, 0xeef8, 0x2ac2, 0xeeb8\n"
        ".hword 0x0011, 0x1a00, 0x0d2e, 0xe286\n"
        ".hword 0x0003, 0xe890, 0x0a10, 0xee00\n"
        ".hword 0x1a90, 0xee02, 0x3ac0, 0xeeb8\n"
        ".hword 0x0ae2, 0xeeb8, 0x2a48, 0xee73\n"
        ".hword 0x3a68, 0xee30, 0x0ae2, 0xeebd\n"
        ".hword 0x2ac3, 0xeefd, 0x0014, 0xea00\n"
        ".hword 0x0ac0, 0xeebd, 0x0ae0, 0xeefd\n"
        ".hword 0x0a10, 0xee10, 0x1a90, 0xee10\n"
        ".hword 0x0070, 0xe6bf, 0x1071, 0xe6bf\n"
        ".hword 0xffc6, 0xeaff, 0x0b80, 0xe596\n"
        ".hword 0x0fa0, 0xe080, 0x00c0, 0xe1a0\n"
        ".hword 0x0a10, 0xee00, 0x0b84, 0xe596\n"
        ".hword 0x0fa0, 0xe080, 0x0ac0, 0xeeb8\n"
        ".hword 0x00c0, 0xe1a0, 0x0a90, 0xee02\n"
        ".hword 0x2ae2, 0xeef8, 0x0a48, 0xee30\n"
        ".hword 0x2ae8, 0xee72, 0x0ac0, 0xeebd\n"
        ".hword 0x2ae2, 0xeefd, 0xbae0, 0xeefc\n"
        ".hword 0x0ac0, 0xeeb8, 0xbac1, 0xeebc\n"
        ".hword 0x0000, 0xe357, 0x0ae2, 0xeef8\n"
        ".hword 0x1a4c, 0xee30, 0x0aec, 0xee30\n"
        ".hword 0x0ac1, 0xee71, 0x0a40, 0xee32\n"
        ".hword 0xaae0, 0xeebd, 0xaac0, 0xeefd\n"
        ".hword 0x000b, 0x0a00, 0x001c, 0xe59d\n"
        ".hword 0x5cee, 0xebfa, 0x36f2, 0xe1d5\n"
        ".hword 0x0003, 0xe150, 0x0005, 0x1a00\n"
        ".hword 0x06d8, 0xe1d5, 0x36d0, 0xe1d6\n"
        ".hword 0x0003, 0xe150, 0x0001, 0x03a0\n"
        ".hword 0x0065, 0x05c5, 0x0000, 0x0a00\n"
        ".hword 0xa065, 0xe5c5, 0x0065, 0xe5d5\n"
        ".hword 0x0000, 0xe350, 0x003d, 0x0a00\n"
        ".hword 0x0069, 0xe5d5, 0x0000, 0xe350\n"
        ".hword 0x0a4d, 0x0eb0, 0x0a6d, 0x1eb0\n"
        ".hword 0x90aa, 0xebfc, 0x011c, 0xe59f\n"
        ".hword 0x1000, 0xe3a0, 0x5000, 0xe590\n"
        ".hword 0x0001, 0xe3a0, 0xaac0, 0xebfc\n"
        ".hword 0x5a01, 0xe285, 0x5f93, 0xe285\n"
        ".hword 0x3000, 0xe595, 0xc103, 0xe085\n"
        ".hword 0x3001, 0xe283, 0x8008, 0xe59c\n"
        ".hword 0xc103, 0xe085, 0x3000, 0xe585\n"
        ".hword 0x0008, 0xe58c, 0x3018, 0xe5d5\n"
        ".hword 0x0000, 0xe353, 0x0000, 0x0158\n"
        ".hword 0x0002, 0x0a00, 0x301c, 0xe595\n"
        ".hword 0xff33, 0xe12f, 0xa018, 0xe5c5\n"
        ".hword 0x1aea, 0xeeb8, 0x0a09, 0xed9d\n"
        ".hword 0x0a04, 0xeddd, 0x0004, 0xe28d\n"
        ".hword 0x200b, 0xe1a0, 0x1013, 0xe3a0\n"
        ".hword 0x0a01, 0xee30, 0x0ac0, 0xeebd\n"
        ".hword 0x0a00, 0xed8d, 0x0a03, 0xedcd\n"
        ".hword 0x0aca, 0xeef8, 0xba02, 0xec80\n"
        ".hword 0x0009, 0xe3a0, 0x0a08, 0xed9d\n"
        ".hword 0x0a20, 0xee30, 0x0ac0, 0xeebd\n"
        ".hword 0x3a10, 0xee10, 0x5501, 0xebfc\n"
        ".hword 0x0080, 0xe59f, 0x5000, 0xe590\n"
        ".hword 0x5a01, 0xe285, 0x5f93, 0xe285\n"
        ".hword 0x0000, 0xe595, 0x1100, 0xe085\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe585, 0x0100, 0xe085\n"
        ".hword 0x2018, 0xe5d5, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0xa018, 0xe5c5\n"
        ".hword 0x4001, 0xe284, 0x0010, 0xe354\n"
        ".hword 0xff40, 0x3aff, 0xd02c, 0xe28d\n"
        ".hword 0x8b0c, 0xecbd, 0x8ff0, 0xe8bd\n"
        ".hword 0x1b65, 0x0000, 0x9ba6, 0x3cc4\n"
        ".hword 0x0000, 0x40e0, 0x1b8d, 0x0000\n"
        ".hword 0x9ba6, 0x3c44, 0x0000, 0x4040\n"
        ".hword 0x0000, 0x4320, 0x0000, 0x42f0\n"
        ".hword 0x0000, 0x3f00, 0x0000, 0x3f80\n"
        ".hword 0xea00, 0x0044\n"
    );
};

// DECOMP_FUNC(0x003b9078, 992)
extern "C" __attribute__((naked)) void engine_func_003b9078() {
    asm volatile(
        ".arm\n"
        ".hword 0x43f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe590, 0x53a8, 0xe59f\n"
        ".hword 0xd024, 0xe24d, 0x0015, 0xe350\n"
        ".hword 0x7000, 0xe3a0, 0x6005, 0xe3a0\n"
        ".hword 0x00a1, 0x0a00, 0x0025, 0xca00\n"
        ".hword 0x1000, 0xe285, 0x000a, 0xe350\n"
        ".hword 0x1000, 0xe591, 0x9014, 0xe3a0\n"
        ".hword 0x8001, 0xe3a0, 0x002c, 0x0a00\n"
        ".hword 0x0009, 0xaa00, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x0280, 0x0076, 0x0a00\n"
        ".hword 0x0001, 0xe350, 0x0024, 0x1a00\n"
        ".hword 0x0000, 0xe3a0, 0x7000, 0xe585\n"
        ".hword 0x735a, 0xebfb, 0x000a, 0xe3a0\n"
        ".hword 0x006f, 0xea00, 0x000b, 0xe350\n"
        ".hword 0x0039, 0x0a00, 0x0014, 0xe350\n"
        ".hword 0x001b, 0x1a00, 0x0000, 0xe351\n"
        ".hword 0x0001, 0xe3a0, 0x003c, 0x0a00\n"
        ".hword 0xb90e, 0xebfb, 0x0004, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc839, 0xebf9\n"
        ".hword 0x009c, 0xe284, 0xf000, 0xe320\n"
        ".hword 0xc82c, 0xebf9, 0x009c, 0xe284\n"
        ".hword 0xf000, 0xe320, 0xc9cb, 0xebf9\n"
        ".hword 0x76cc, 0xe5c4, 0x0028, 0xe3a0\n"
        ".hword 0x7000, 0xe585, 0x005a, 0xea00\n"
        ".hword 0x001e, 0xe350, 0x0080, 0x0a00\n"
        ".hword 0x001f, 0xe350, 0x009d, 0x0a00\n"
        ".hword 0x0028, 0xe350, 0x00a7, 0x0a00\n"
        ".hword 0x0063, 0xe350, 0x0002, 0x1a00\n"
        ".hword 0x1d60, 0xe594, 0x0004, 0xe1a0\n"
        ".hword 0xfd2f, 0xebff, 0xd024, 0xe28d\n"
        ".hword 0x83f0, 0xe8bd, 0x0000, 0xe351\n"
        ".hword 0x00a3, 0x1a00, 0x0d60, 0xe594\n"
        ".hword 0x106c, 0xe5d0, 0x0030, 0xe351\n"
        ".hword 0x0018, 0x0a00, 0x206c, 0xe280\n"
        ".hword 0x1faa, 0xe28f, 0x000d, 0xe1a0\n"
        ".hword 0x1599, 0xfafc, 0x0d6c, 0xe594\n"
        ".hword 0x100d, 0xe1a0, 0x5f9d, 0xebfb\n"
        ".hword 0x5000, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0xb8e4, 0xebfb, 0x0090, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xfe6f, 0xebfb\n"
        ".hword 0x0d74, 0xe594, 0x1005, 0xe1a0\n"
        ".hword 0x7807, 0xebfb, 0x002c, 0xe594\n"
        ".hword 0x86cc, 0xe5c4, 0x0001, 0xe280\n"
        ".hword 0x0033, 0xea00, 0x0d74, 0xe594\n"
        ".hword 0x9377, 0xebf7, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffde, 0x1aff\n"
        ".hword 0x902c, 0xe584, 0xd024, 0xe28d\n"
        ".hword 0x83f0, 0xe8bd, 0xf000, 0xe320\n"
        ".hword 0xb8d0, 0xebfb, 0x0d60, 0xe594\n"
        ".hword 0x007c, 0xe5d0, 0x0000, 0xe350\n"
        ".hword 0x0011, 0x0a00, 0x5d20, 0xebfb\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000d, 0x0a00, 0x0d9c, 0xe594\n"
        ".hword 0x1034, 0xe3a0, 0x77ee, 0xebfb\n"
        ".hword 0x06cc, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0090, 0xe3a0, 0x86cc, 0x05c4\n"
        ".hword 0xfe4e, 0xebfb, 0x11f8, 0xe59f\n"
        ".hword 0x0000, 0xe3a0, 0x97b0, 0xebfb\n"
        ".hword 0x001e, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x0013, 0xea00, 0x0e58, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x000d, 0x0a00\n"
        ".hword 0x14fc, 0xe1d4, 0x009c, 0xe284\n"
        ".hword 0xc857, 0xebf9, 0x6000, 0xe1a0\n"
        ".hword 0x03fc, 0xe1d4, 0x5b03, 0xe284\n"
        ".hword 0x5f97, 0xe285, 0x0004, 0xe350\n"
        ".hword 0x0003, 0x1350, 0x0009, 0x0a00\n"
        ".hword 0x0e5c, 0xe594, 0x22da, 0xe1d6\n"
        ".hword 0x12f8, 0xe1d6, 0xc7af, 0xebf9\n"
        ".hword 0x002c, 0xe594, 0x7038, 0xe584\n"
        ".hword 0x0001, 0xe280, 0x002c, 0xe584\n"
        ".hword 0xd024, 0xe28d, 0x83f0, 0xe8bd\n"
        ".hword 0x22da, 0xe1d6, 0x0000, 0xe352\n"
        ".hword 0x0006, 0x1352, 0x0009, 0x0a00\n"
        ".hword 0x12f8, 0xe1d6, 0x0e5c, 0xe594\n"
        ".hword 0xc7a2, 0xebf9, 0x0000, 0xe595\n"
        ".hword 0x1000, 0xe3a0, 0xc83f, 0xebf9\n"
        ".hword 0x0000, 0xe595, 0x1001, 0xe3a0\n"
        ".hword 0xef6d, 0xebf9, 0xffeb, 0xeaff\n"
        ".hword 0x0e5c, 0xe594, 0x106b, 0xebfa\n"
        ".hword 0x22da, 0xe1d6, 0x12f8, 0xe1d6\n"
        ".hword 0x0000, 0xe595, 0xc795, 0xebf9\n"
        ".hword 0x0000, 0xe595, 0x1f4d, 0xe28f\n"
        ".hword 0x223d, 0xebfe, 0x0000, 0xe595\n"
        ".hword 0x1001, 0xe3a0, 0xc82f, 0xebf9\n"
        ".hword 0x0000, 0xe595, 0x1000, 0xe3a0\n"
        ".hword 0xffee, 0xeaff, 0x0038, 0xe594\n"
        ".hword 0x0001, 0xe280, 0x000f, 0xe350\n"
        ".hword 0x0038, 0xe584, 0x0063, 0xa3a0\n"
        ".hword 0x002c, 0xa584, 0xd024, 0xe28d\n"
        ".hword 0x83f0, 0xe8bd, 0x0000, 0xe3a0\n"
        ".hword 0xb87c, 0xebfb, 0x0d9c, 0xe594\n"
        ".hword 0xf000, 0xe320, 0x9318, 0xebf7\n"
        ".hword 0x0002, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xff7f, 0x1aff, 0x001f, 0xe3a0\n"
        ".hword 0x002c, 0xe584, 0x0004, 0xe1a0\n"
        ".hword 0xc7a0, 0xebf9, 0x009c, 0xe284\n"
        ".hword 0xf000, 0xe320, 0xc793, 0xebf9\n"
        ".hword 0x009c, 0xe284, 0xf000, 0xe320\n"
        ".hword 0xc932, 0xebf9, 0x76cc, 0xe5c4\n"
        ".hword 0x0001, 0xe3a0, 0x7000, 0xe585\n"
        ".hword 0xa957, 0xebfa, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0x158e, 0xebfb\n"
        ".hword 0x0d5c, 0xe594, 0x103f, 0xe5d0\n"
        ".hword 0x0d80, 0xe594, 0x159a, 0xebfb\n"
        ".hword 0xd024, 0xe28d, 0x83f0, 0xe8bd\n"
        ".hword 0x009c, 0xe284, 0xc7c5, 0xebf9\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xff63, 0x0aff, 0x0001, 0xe3a0\n"
        ".hword 0xb858, 0xebfb, 0x62f8, 0xe1c4\n"
        ".hword 0x7000, 0xe585, 0x76ce, 0xe5c4\n"
        ".hword 0xd024, 0xe28d, 0x83f0, 0xe8bd\n"
        ".hword 0x009c, 0xe284, 0xc7b9, 0xebf9\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xff57, 0x0aff, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0x62f8, 0xe1c4\n"
        ".hword 0x1573, 0xebfb, 0x0d5c, 0xe594\n"
        ".hword 0x103f, 0xe5d0, 0x0d80, 0xe594\n"
        ".hword 0x157f, 0xebfb, 0x7000, 0xe585\n"
        ".hword 0x76ce, 0xe5c4, 0xd024, 0xe28d\n"
        ".hword 0x83f0, 0xe8bd, 0xcfb8, 0x0044\n"
        ".hword 0x7325, 0x0000, 0x32ff, 0x3232\n"
        ".hword 0x696d, 0x616b, 0x6f64, 0x612f\n"
        ".hword 0x796b, 0x7275, 0x5f61, 0x6170\n"
        ".hword 0x6b72, 0x675f, 0x7461, 0x0065\n"
    );
};

// DECOMP_FUNC(0x00251fd8, 1000)
extern "C" __attribute__((naked)) void ui_func_00251fd8() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x8b02, 0xed2d, 0x002c, 0xe280\n"
        ".hword 0x5022, 0xe5d4, 0x1001, 0xe890\n"
        ".hword 0x8a40, 0xeeb0, 0x0000, 0xe355\n"
        ".hword 0xd030, 0xe24d, 0x6002, 0xe080\n"
        ".hword 0x5003, 0xe08c, 0x002d, 0x1a00\n"
        ".hword 0x0000, 0xe351, 0x0065, 0xe3a0\n"
        ".hword 0x0011, 0x0a00, 0x0001, 0xe351\n"
        ".hword 0x001b, 0x0a00, 0x0002, 0xe351\n"
        ".hword 0x0036, 0x0a00, 0x0003, 0xe351\n"
        ".hword 0x007e, 0x0a00, 0x0004, 0xe351\n"
        ".hword 0x0022, 0x1a00, 0x0020, 0xe5d4\n"
        ".hword 0x7000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x001e, 0x1a00, 0x0034, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x00bc, 0xaa00\n"
        ".hword 0x91a5, 0xeb01, 0x7076, 0xe5d0\n"
        ".hword 0x00bd, 0xea00, 0x1025, 0xe5d4\n"
        ".hword 0x3006, 0xe1a0, 0x0000, 0xe351\n"
        ".hword 0x1027, 0x05d4, 0x0004, 0xe58d\n"
        ".hword 0x0002, 0xe3a0, 0x0000, 0x0351\n"
        ".hword 0x2001, 0x13a0, 0x2000, 0x03a0\n"
        ".hword 0x1019, 0xe3a0, 0x5000, 0xe58d\n"
        ".hword 0x000b, 0xea00, 0x1020, 0xe5d4\n"
        ".hword 0x706f, 0xe3a0, 0x0000, 0xe351\n"
        ".hword 0x000b, 0x0a00, 0x0021, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0005, 0x0a00\n"
        ".hword 0x3006, 0xe1a0, 0x200e, 0xe3a0\n"
        ".hword 0x1019, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x00a0, 0xe88d, 0xb4e7, 0xeb01\n"
        ".hword 0xd030, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0x81f0, 0xe8bd, 0x2002, 0xe3a0\n"
        ".hword 0x0004, 0xe58d, 0x3006, 0xe1a0\n"
        ".hword 0x1019, 0xe3a0, 0x0002, 0xe1a0\n"
        ".hword 0x5000, 0xe58d, 0xb4dd, 0xeb01\n"
        ".hword 0x3006, 0xe1a0, 0x2003, 0xe3a0\n"
        ".hword 0x1019, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x00a0, 0xe88d, 0xffee, 0xeaff\n"
        ".hword 0x0020, 0xe5d4, 0x8000, 0xe3a0\n"
        ".hword 0x0000, 0xe350, 0xffeb, 0x1aff\n"
        ".hword 0x0034, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0003, 0xaa00, 0x9172, 0xeb01\n"
        ".hword 0x8000, 0xe3e0, 0xf000, 0xe320\n"
        ".hword 0x0003, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x5a2b, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0x84f6, 0x11d0, 0x0023, 0xe5d4\n"
        ".hword 0x7000, 0xe3e0, 0x0000, 0xe350\n"
        ".hword 0x001a, 0x1a00, 0x0034, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x0003, 0xaa00\n"
        ".hword 0x9163, 0xeb01, 0x27b2, 0xe1d0\n"
        ".hword 0xf000, 0xe320, 0x0002, 0xea00\n"
        ".hword 0xf000, 0xe320, 0x5a1c, 0xeb01\n"
        ".hword 0x24b4, 0xe1d0, 0x0001, 0xe3a0\n"
        ".hword 0x1000, 0xe3a0, 0x3000, 0xe1a0\n"
        ".hword 0x0013, 0xe112, 0x0008, 0x0a00\n"
        ".hword 0xc01c, 0xe594, 0x0001, 0xe15c\n"
        ".hword 0x1001, 0x1281, 0x0004, 0x1a00\n"
        ".hword 0x0070, 0xe6bf, 0x7979, 0xeb01\n"
        ".hword 0x7000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0x0002, 0xea00, 0x0001, 0xe280\n"
        ".hword 0x000b, 0xe350, 0xfff1, 0xbaff\n"
        ".hword 0x0007, 0xe1a0, 0xb0c6, 0xeb01\n"
        ".hword 0x0023, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0a75, 0xed9f\n"
        ".hword 0x0a00, 0xee28, 0xb54d, 0xeb01\n"
        ".hword 0x1013, 0xe3a0, 0x0019, 0xe3a0\n"
        ".hword 0xb53a, 0xeb01, 0x1000, 0xe3a0\n"
        ".hword 0x1000, 0xe58d, 0x10fa, 0xe1d0\n"
        ".hword 0x00f8, 0xe1d0, 0x306a, 0xe3a0\n"
        ".hword 0x2005, 0xe081, 0x1006, 0xe080\n"
        ".hword 0x0008, 0xe1a0, 0x9223, 0xeb01\n"
        ".hword 0x0023, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0xffaa, 0x0aff, 0xd030, 0xe28d\n"
        ".hword 0x0a48, 0xeeb0, 0x8b02, 0xecbd\n"
        ".hword 0x41f0, 0xe8bd, 0xb539, 0xea01\n"
        ".hword 0x0020, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0xffa2, 0x1aff, 0x0034, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x000a, 0xaa00\n"
        ".hword 0x9129, 0xeb01, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xac66, 0xeb01\n"
        ".hword 0x2000, 0xe1a0, 0x1e15, 0xe28f\n"
        ".hword 0x000d, 0xe1a0, 0xb166, 0xfa01\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x000a, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x59db, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0005, 0x0a00\n"
        ".hword 0x04b6, 0xe1d0, 0xabf3, 0xeb01\n"
        ".hword 0x2000, 0xe1a0, 0x1f46, 0xe28f\n"
        ".hword 0x000d, 0xe1a0, 0xb158, 0xfa01\n"
        ".hword 0x1011, 0xe3a0, 0x0019, 0xe3a0\n"
        ".hword 0xb50a, 0xeb01, 0x7000, 0xe1a0\n"
        ".hword 0x1001, 0xe3a0, 0x000d, 0xe1a0\n"
        ".hword 0x9398, 0xeb01, 0x200c, 0xe597\n"
        ".hword 0x10f8, 0xe1d7, 0x20f0, 0xe1d2\n"
        ".hword 0x0000, 0xe042, 0x0fa0, 0xe080\n"
        ".hword 0x80c0, 0xe081, 0x0034, 0xe594\n"
        ".hword 0x4000, 0xe3e0, 0x0000, 0xe350\n"
        ".hword 0x0003, 0xaa00, 0x9102, 0xeb01\n"
        ".hword 0x07b2, 0xe1d0, 0xf000, 0xe320\n"
        ".hword 0x0002, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x59bb, 0xeb01, 0x04b4, 0xe1d0\n"
        ".hword 0x10fa, 0xe1d7, 0x2a48, 0xeeb0\n"
        ".hword 0x0002, 0xe310, 0x0008, 0xe086\n"
        ".hword 0x1005, 0xe081, 0x0a10, 0xee00\n"
        ".hword 0x1a90, 0xee00, 0x4094, 0x159f\n"
        ".hword 0x200d, 0xe1a0, 0x1a24, 0xeddf\n"
        ".hword 0x1004, 0xe1a0, 0x0ac0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeef8, 0x0001, 0xe3a0\n"
        ".hword 0x1a20, 0xed9f, 0xb110, 0xeb01\n"
        ".hword 0xd030, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0x81f0, 0xe8bd, 0xf000, 0xe320\n"
        ".hword 0x59a5, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0x7048, 0x15d0, 0x1060, 0xe28f\n"
        ".hword 0x0010, 0xe28d, 0x2007, 0xe1a0\n"
        ".hword 0xb125, 0xfa01, 0x1015, 0xe3a0\n"
        ".hword 0x0019, 0xe3a0, 0xb4d7, 0xeb01\n"
        ".hword 0x2079, 0xe3a0, 0x1002, 0xe3a0\n"
        ".hword 0x3010, 0xe28d, 0x000e, 0xe88d\n"
        ".hword 0x3001, 0xe3a0, 0x10fa, 0xe1d0\n"
        ".hword 0x00f8, 0xe1d0, 0x2005, 0xe081\n"
        ".hword 0x1006, 0xe080, 0x0000, 0xe3a0\n"
        ".hword 0xaf73, 0xeb01, 0xd030, 0xe28d\n"
        ".hword 0x8b02, 0xecbd, 0x81f0, 0xe8bd\n"
        ".hword 0xd70a, 0x3ea3, 0x7325, 0x0000\n"
        ".hword 0x14ff, 0xdc0f, 0x0000, 0x0000\n"
        ".hword 0x999a, 0x3f19, 0x6425, 0x0000\n"
    );
};

// DECOMP_FUNC(0x0031e500, 1000)
extern "C" __attribute__((naked)) void ui_func_0031e500() {
    asm volatile(
        ".arm\n"
        ".hword 0x03bc, 0xe59f, 0x40f0, 0xe92d\n"
        ".hword 0xd09c, 0xe24d, 0x1014, 0xe280\n"
        ".hword 0x6008, 0xe28d, 0x103e, 0xe891\n"
        ".hword 0xe020, 0xe28d, 0x103e, 0xe886\n"
        ".hword 0x102c, 0xe280, 0x10fe, 0xe891\n"
        ".hword 0x10fe, 0xe88e, 0x104c, 0xe280\n"
        ".hword 0x4040, 0xe28d, 0xe050, 0xe28d\n"
        ".hword 0x100e, 0xe891, 0x100e, 0xe884\n"
        ".hword 0x105c, 0xe280, 0x10fe, 0xe891\n"
        ".hword 0x10fe, 0xe88e, 0x107c, 0xe280\n"
        ".hword 0x0088, 0xe590, 0x000e, 0xe891\n"
        ".hword 0x007c, 0xe58d, 0x5364, 0xe59f\n"
        ".hword 0x0070, 0xe28d, 0x7360, 0xe59f\n"
        ".hword 0x000e, 0xe880, 0x0004, 0xe595\n"
        ".hword 0x0088, 0xe280, 0x4007, 0xe7d0\n"
        ".hword 0x0007, 0xe3a0, 0x8c94, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0x6000, 0xe3a0\n"
        ".hword 0x0075, 0x0a00, 0x0008, 0xe3a0\n"
        ".hword 0x8c8f, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0x0071, 0x0a00, 0x001c, 0xe595\n"
        ".hword 0x000c, 0xe350, 0x004e, 0xaa00\n"
        ".hword 0x2000, 0xe3a0, 0x108c, 0xe28d\n"
        ".hword 0x0088, 0xe28d, 0x8583, 0xebfd\n"
        ".hword 0x1088, 0xe28d, 0x0a02, 0xec91\n"
        ".hword 0x8eb7, 0xebfd, 0x0ac1, 0xeddf\n"
        ".hword 0x4ac1, 0xed9f, 0x0a20, 0xee20\n"
        ".hword 0x0ac4, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x3abf, 0xed9f, 0x0002, 0xe314\n"
        ".hword 0x0abc, 0x3ddf, 0x1a43, 0xeeb0\n"
        ".hword 0x0a20, 0x3e30, 0x0019, 0x0a00\n"
        ".hword 0x101c, 0xe595, 0x0050, 0xe28d\n"
        ".hword 0x0101, 0xe080, 0x2a00, 0xed90\n"
        ".hword 0x2a01, 0xed50, 0x201c, 0xe595\n"
        ".hword 0x0ab4, 0xeddf, 0x1008, 0xe28d\n"
        ".hword 0x0000, 0xe352, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xda00, 0x3100, 0xe081\n"
        ".hword 0x1a00, 0xedd3, 0x3ae0, 0xee71\n"
        ".hword 0x3ac0, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x1aa0, 0x9e71, 0x0ae1, 0x9eb4\n"
        ".hword 0xfa10, 0x9ef1, 0x000b, 0x8a00\n"
        ".hword 0x0100, 0xe081, 0x1a00, 0xed90\n"
        ".hword 0x1a62, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x1a43, 0x0eb0, 0x0019, 0xea00\n"
        ".hword 0x101c, 0xe595, 0x0020, 0xe28d\n"
        ".hword 0x0101, 0xe080, 0x2a00, 0xed90\n"
        ".hword 0x2a01, 0xed50, 0xffe4, 0xeaff\n"
        ".hword 0x0001, 0xe280, 0x0006, 0xe350\n"
        ".hword 0xffe7, 0xbaff, 0x000f, 0xea00\n"
        ".hword 0x3100, 0xe081, 0x2a00, 0xedd3\n"
        ".hword 0x1ae0, 0xee72, 0x1ac0, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x0006, 0x8a00\n"
        ".hword 0x1aa0, 0xee72, 0x1ac0, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x0002, 0xba00\n"
        ".hword 0x0100, 0xe081, 0x1a00, 0xed90\n"
        ".hword 0x0002, 0xea00, 0x0001, 0xe280\n"
        ".hword 0x0006, 0xe350, 0xffef, 0xbaff\n"
        ".hword 0x4ac1, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x007a, 0x8a00, 0x2a41, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0001, 0x0282\n"
        ".hword 0x001c, 0x0585, 0x0020, 0x1a00\n"
        ".hword 0x0074, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x001f, 0x1a00, 0x000a, 0xe3a0\n"
        ".hword 0x8631, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0043, 0x1a00\n"
        ".hword 0x0002, 0xe3a0, 0x6a48, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0013, 0x1a00, 0x0001, 0xe3a0\n"
        ".hword 0x6a43, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000e, 0x1a00\n"
        ".hword 0x0009, 0xe3a0, 0x6a3e, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0009, 0x1a00, 0x000a, 0xe3a0\n"
        ".hword 0x6a39, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0004, 0x1a00\n"
        ".hword 0x0000, 0xe3a0, 0x6a34, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0047, 0x0a00, 0x601c, 0xe585\n"
        ".hword 0x0052, 0xea00, 0x000d, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x000e, 0xe350\n"
        ".hword 0x001f, 0x0a00, 0x0040, 0xea00\n"
        ".hword 0x0005, 0xe3a0, 0x860c, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x001e, 0x1a00, 0x0002, 0xe3a0\n"
        ".hword 0x6a23, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffee, 0x1aff\n"
        ".hword 0x0001, 0xe3a0, 0x6a1e, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xffe9, 0x1aff, 0x0009, 0xe3a0\n"
        ".hword 0x6a19, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffe4, 0x1aff\n"
        ".hword 0x000a, 0xe3a0, 0x6a14, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xffdf, 0x1aff, 0x0000, 0xe3a0\n"
        ".hword 0x6a0f, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffda, 0x1aff\n"
        ".hword 0x0021, 0xea00, 0x0006, 0xe3a0\n"
        ".hword 0x85ed, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0003, 0x0a00\n"
        ".hword 0x001c, 0xe595, 0x0001, 0xe280\n"
        ".hword 0x001c, 0xe585, 0x0018, 0xea00\n"
        ".hword 0x0002, 0xe3a0, 0x6a00, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xffcb, 0x1aff, 0x0001, 0xe3a0\n"
        ".hword 0x69fb, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffc6, 0x1aff\n"
        ".hword 0x0009, 0xe3a0, 0x69f6, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xffc1, 0x1aff, 0x000a, 0xe3a0\n"
        ".hword 0x69f1, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0xffbc, 0x1aff\n"
        ".hword 0x0000, 0xe3a0, 0x69ec, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xffb7, 0x1aff, 0x001c, 0xe595\n"
        ".hword 0x000f, 0xe350, 0x0009, 0x1a00\n"
        ".hword 0x0004, 0xe595, 0x0002, 0xe314\n"
        ".hword 0x0088, 0xe280, 0x1007, 0xe7f0\n"
        ".hword 0x1002, 0x0381, 0x1002, 0x13c1\n"
        ".hword 0x1000, 0xe5c0, 0x0030, 0xe59f\n"
        ".hword 0x844c, 0xebfe, 0x601c, 0xe585\n"
        ".hword 0xd09c, 0xe28d, 0x0004, 0xe1a0\n"
        ".hword 0x80f0, 0xe8bd, 0x42ac, 0x0040\n"
        ".hword 0xe2a8, 0x0043, 0x4b27, 0x0002\n"
        ".hword 0x2ee0, 0x4265, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x43b4, 0x0000, 0xbf80\n"
        ".hword 0x0000, 0x4120, 0x0170, 0x0100\n"
    );
};

// DECOMP_FUNC(0x0029feac, 1052)
extern "C" __attribute__((naked)) void camp_func_0029feac() {
    asm volatile(
        ".arm\n"
        ".hword 0x5ff0, 0xe92d, 0xde61, 0xe24d\n"
        ".hword 0x8000, 0xe1a0, 0x0024, 0xe358\n"
        ".hword 0xa001, 0xe1a0, 0x03f0, 0xe59f\n"
        ".hword 0x9000, 0xe3a0, 0x4000, 0xe590\n"
        ".hword 0xf108, 0x379f, 0x00f1, 0xea00\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0xff98, 0x0029\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0xffa4, 0x0029\n"
        ".hword 0x029c, 0x002a, 0xfff4, 0x0029\n"
        ".hword 0x029c, 0x002a, 0x015c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x01c0, 0x002a\n"
        ".hword 0x029c, 0x002a, 0xff6c, 0x0029\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x020c, 0x002a, 0x0254, 0x002a\n"
        ".hword 0xff6c, 0x0029, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x029c, 0x002a\n"
        ".hword 0x029c, 0x002a, 0x0278, 0x002a\n"
        ".hword 0xff64, 0x0029, 0xff64, 0x0029\n"
        ".hword 0x0058, 0xe3a0, 0x000b, 0xea00\n"
        ".hword 0x009e, 0xe3a0, 0x6300, 0xeb00\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x03f9, 0xeb00, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xf1cd, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x00c0, 0xea00, 0x005c, 0xe3a0\n"
        ".hword 0x62f5, 0xeb00, 0x00bd, 0xea00\n"
        ".hword 0x0053, 0xe3a0, 0x62f2, 0xeb00\n"
        ".hword 0x1002, 0xe3a0, 0x0024, 0xe3a0\n"
        ".hword 0x83c2, 0xeb00, 0x6000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x83b5, 0xeb00\n"
        ".hword 0x5000, 0xe1a0, 0x0006, 0xe1a0\n"
        ".hword 0x839e, 0xeb00, 0x0001, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0099, 0x8a00\n"
        ".hword 0x009a, 0xea00, 0x12d4, 0xe59f\n"
        ".hword 0xfc48, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x00a9, 0xea00\n"
        ".hword 0x0054, 0xe3a0, 0x62de, 0xeb00\n"
        ".hword 0x0b1b, 0xe284, 0x007c, 0xe280\n"
        ".hword 0x5000, 0xe1a0, 0xfc94, 0xebff\n"
        ".hword 0x6000, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0xfc8b, 0xebff, 0x0006, 0xe080\n"
        ".hword 0x7b1b, 0xe284, 0x0080, 0xe084\n"
        ".hword 0x0b1b, 0xe280, 0x10e0, 0xe5d7\n"
        ".hword 0x5eb2, 0xe1d0, 0x0000, 0xe351\n"
        ".hword 0x0013, 0x1a00, 0x0185, 0xe084\n"
        ".hword 0x6a01, 0xe280, 0x0a01, 0xe280\n"
        ".hword 0x0e39, 0xe280, 0xb00d, 0xe1a0\n"
        ".hword 0x0003, 0xe890, 0x1781, 0xe1a0\n"
        ".hword 0x08a0, 0xe181, 0x100b, 0xe1a0\n"
        ".hword 0x08a0, 0xe1a0, 0xf7ab, 0xebff\n"
        ".hword 0x6e39, 0xe286, 0x300b, 0xe1a0\n"
        ".hword 0x0003, 0xe896, 0x1781, 0xe1a0\n"
        ".hword 0x08a0, 0xe181, 0x1001, 0xe3a0\n"
        ".hword 0x28a0, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0xf712, 0xebff, 0x00e0, 0xe5d7\n"
        ".hword 0x0001, 0xe350, 0x0015, 0x1a00\n"
        ".hword 0x0185, 0xe084, 0x6a01, 0xe280\n"
        ".hword 0x0390, 0xe596, 0x0880, 0xe1a0\n"
        ".hword 0x08a0, 0xe1a0, 0x41dd, 0xeb00\n"
        ".hword 0x3000, 0xe1b0, 0xf000, 0xe320\n"
        ".hword 0x0006, 0x1a00, 0x0390, 0xe596\n"
        ".hword 0xb00d, 0xe1a0, 0x100b, 0xe1a0\n"
        ".hword 0x0880, 0xe1a0, 0x08a0, 0xe1a0\n"
        ".hword 0xf64f, 0xebff, 0x300b, 0xe1a0\n"
        ".hword 0x0390, 0xe596, 0x1001, 0xe3a0\n"
        ".hword 0x2880, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0x28a2, 0xe1a0, 0xf6f9, 0xebff\n"
        ".hword 0x00e0, 0xe5d7, 0x0002, 0xe350\n"
        ".hword 0x0068, 0x1a00, 0x0185, 0xe084\n"
        ".hword 0x5a01, 0xe280, 0x0390, 0xe595\n"
        ".hword 0x0100, 0xe1a0, 0x08a0, 0xe1a0\n"
        ".hword 0x41c4, 0xeb00, 0x3000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x0006, 0x1a00\n"
        ".hword 0x0390, 0xe595, 0x600d, 0xe1a0\n"
        ".hword 0x1006, 0xe1a0, 0x0100, 0xe1a0\n"
        ".hword 0x08a0, 0xe1a0, 0xf636, 0xebff\n"
        ".hword 0x3006, 0xe1a0, 0x0390, 0xe595\n"
        ".hword 0x1001, 0xe3a0, 0x0100, 0xe1a0\n"
        ".hword 0x28a0, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0xf6e0, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x004f, 0xea00\n"
        ".hword 0x0400, 0xe594, 0x0010, 0xe350\n"
        ".hword 0x0011, 0x1350, 0x0012, 0x1350\n"
        ".hword 0x004a, 0x0a00, 0x0055, 0xe3a0\n"
        ".hword 0x627f, 0xeb00, 0x0a09, 0xe284\n"
        ".hword 0x0f81, 0xe280, 0x5000, 0xe1a0\n"
        ".hword 0xfc35, 0xebff, 0x6000, 0xe1a0\n"
        ".hword 0x0005, 0xe1a0, 0xfc2c, 0xebff\n"
        ".hword 0x0006, 0xe080, 0x0080, 0xe084\n"
        ".hword 0x0a09, 0xe280, 0x02b0, 0xe1d0\n"
        ".hword 0xf290, 0xebff, 0x000e, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xf799, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0036, 0xea00, 0x005d, 0xe3a0\n"
        ".hword 0x626b, 0xeb00, 0x00f0, 0xe59f\n"
        ".hword 0x0004, 0xe7d0, 0x0000, 0xe350\n"
        ".hword 0x0030, 0x0a00, 0x3001, 0xe3a0\n"
        ".hword 0x2044, 0xe3a0, 0x1009, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x6169, 0xeb00\n"
        ".hword 0x2000, 0xe3a0, 0x3001, 0xe3a0\n"
        ".hword 0x1002, 0xe1a0, 0x0003, 0xe3a0\n"
        ".hword 0x6164, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0023, 0xea00\n"
        ".hword 0x0059, 0xe3a0, 0x6258, 0xeb00\n"
        ".hword 0x1002, 0xe3a0, 0x0024, 0xe3a0\n"
        ".hword 0x8328, 0xeb00, 0x6000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x831b, 0xeb00\n"
        ".hword 0x5000, 0xe1a0, 0x0006, 0xe1a0\n"
        ".hword 0x8304, 0xeb00, 0x0001, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0001, 0x9a00\n"
        ".hword 0x0055, 0xe285, 0xff64, 0xeaff\n"
        ".hword 0x0009, 0xe1a0, 0xff62, 0xeaff\n"
        ".hword 0x005a, 0xe3a0, 0x6246, 0xeb00\n"
        ".hword 0x1058, 0xe59f, 0x0000, 0xe3a0\n"
        ".hword 0xfba8, 0xebff, 0x0054, 0xe59f\n"
        ".hword 0x1001, 0xe3a0, 0x1004, 0xe7c0\n"
        ".hword 0x0008, 0xea00, 0x0400, 0xe594\n"
        ".hword 0x2000, 0xe3a0, 0x1003, 0xe3a0\n"
        ".hword 0x0408, 0xe584, 0x0f72, 0xe284\n"
        ".hword 0x760b, 0xeb00, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0x0332, 0xeb00\n"
        ".hword 0x0000, 0xe35a, 0x0400, 0x1594\n"
        ".hword 0x0404, 0x1584, 0x93fc, 0xe5a4\n"
        ".hword 0x8004, 0xe584, 0xde61, 0xe28d\n"
        ".hword 0x9ff0, 0xe8bd, 0xdd68, 0x0043\n"
        ".hword 0x32ff, 0x3232, 0x9431, 0x0000\n"
        ".hword 0x9430, 0x0000\n"
    );
};

// DECOMP_FUNC(0x003e2688, 1052)
extern "C" __attribute__((naked)) void ui_func_003e2688() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0xd0f4, 0xe24d\n"
        ".hword 0xc010, 0xe3a0, 0x5001, 0xe3a0\n"
        ".hword 0x7000, 0xe1a0, 0x80d0, 0xe28d\n"
        ".hword 0x90d4, 0xe28d, 0x03e8, 0xe59f\n"
        ".hword 0x00c8, 0xe58d, 0x0fc3, 0xe085\n"
        ".hword 0x00bc, 0xe58d, 0x0102, 0xe087\n"
        ".hword 0x00dc, 0xe58d, 0x0008, 0xe590\n"
        ".hword 0x2000, 0xe3a0, 0x41b2, 0xe1d0\n"
        ".hword 0x0002, 0xe1a0, 0x0015, 0xe114\n"
        ".hword 0x2001, 0x1282, 0xc001, 0xe25c\n"
        ".hword 0x0001, 0xe280, 0xfffa, 0x1aff\n"
        ".hword 0x0000, 0xe358, 0x20d0, 0x158d\n"
        ".hword 0x0000, 0xe359, 0x0103, 0xe087\n"
        ".hword 0x40d4, 0x158d, 0x0000, 0xe353\n"
        ".hword 0x00d8, 0xe58d, 0x00dc, 0xb59d\n"
        ".hword 0x2000, 0xe3a0, 0x40cc, 0xe28d\n"
        ".hword 0x60c0, 0xe28d, 0x0008, 0xe590\n"
        ".hword 0xc010, 0xe3a0, 0x71b2, 0xe1d0\n"
        ".hword 0x0002, 0xe1a0, 0x0015, 0xe117\n"
        ".hword 0x2001, 0x1282, 0xc001, 0xe25c\n"
        ".hword 0x0001, 0xe280, 0xfffa, 0x1aff\n"
        ".hword 0x0000, 0xe354, 0x20cc, 0x158d\n"
        ".hword 0x0000, 0xe356, 0x70c0, 0x158d\n"
        ".hword 0x0000, 0xe353, 0x00d8, 0xa59d\n"
        ".hword 0x00dc, 0xb59d, 0x8030, 0xe28d\n"
        ".hword 0x2000, 0xe3a0, 0x90ff, 0xe3a0\n"
        ".hword 0x6008, 0xe590, 0x0028, 0xe596\n"
        ".hword 0xb006, 0xe080, 0x032c, 0xe59f\n"
        ".hword 0x7000, 0xe3a0, 0x0102, 0xe788\n"
        ".hword 0x002c, 0xe596, 0x0000, 0xe350\n"
        ".hword 0x003d, 0xda00, 0x0000, 0xe3a0\n"
        ".hword 0xc187, 0xe08b, 0x3000, 0xe1a0\n"
        ".hword 0x0030, 0xea00, 0x40b4, 0xe1dc\n"
        ".hword 0x0315, 0xe114, 0x002c, 0x0a00\n"
        ".hword 0xa0b0, 0xe1dc, 0x401f, 0xe3a0\n"
        ".hword 0x0009, 0xe35a, 0xf10a, 0x379f\n"
        ".hword 0x0021, 0xea00, 0x27d0, 0x003e\n"
        ".hword 0x27dc, 0x003e, 0x27e4, 0x003e\n"
        ".hword 0x27f0, 0x003e, 0x2800, 0x003e\n"
        ".hword 0x2808, 0x003e, 0x2818, 0x003e\n"
        ".hword 0x2834, 0x003e, 0x2828, 0x003e\n"
        ".hword 0x4000, 0xe1a0, 0x0001, 0xe280\n"
        ".hword 0x0015, 0xea00, 0x4004, 0xe280\n"
        ".hword 0x0000, 0xea00, 0x4008, 0xe280\n"
        ".hword 0x0001, 0xe280, 0x0010, 0xea00\n"
        ".hword 0x0002, 0xe350, 0x400c, 0x3280\n"
        ".hword 0x000d, 0x2a00, 0xfff9, 0xeaff\n"
        ".hword 0x4010, 0xe3a0, 0x000a, 0xea00\n"
        ".hword 0x0002, 0xe350, 0x400e, 0x3280\n"
        ".hword 0x0007, 0x2a00, 0xfff3, 0xeaff\n"
        ".hword 0x0002, 0xe350, 0x4016, 0x3280\n"
        ".hword 0x0003, 0x2a00, 0xffef, 0xeaff\n"
        ".hword 0x0003, 0xe350, 0x4012, 0x3280\n"
        ".hword 0xffec, 0x3aff, 0xa183, 0xe1a0\n"
        ".hword 0xe102, 0xe798, 0x4a14, 0xe1a0\n"
        ".hword 0xaa19, 0xe1ce, 0x400a, 0xe184\n"
        ".hword 0x4102, 0xe788, 0x3001, 0xe283\n"
        ".hword 0x40b2, 0xe1dc, 0x0002, 0xe154\n"
        ".hword 0x0001, 0x1a00, 0x0004, 0xe353\n"
        ".hword 0xffc9, 0xbaff, 0x002c, 0xe596\n"
        ".hword 0x7001, 0xe287, 0x0007, 0xe150\n"
        ".hword 0xffc1, 0xcaff, 0x2001, 0xe282\n"
        ".hword 0x0007, 0xe352, 0xffb8, 0xbaff\n"
        ".hword 0x00dc, 0xe59d, 0x5210, 0xe59f\n"
        ".hword 0x10bc, 0xe59d, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x1010, 0xe285\n"
        ".hword 0x6020, 0xe285, 0x100e, 0xe891\n"
        ".hword 0x4008, 0xe590, 0x03c0, 0xe896\n"
        ".hword 0x0008, 0xe28d, 0x100e, 0xe880\n"
        ".hword 0x0018, 0xe28d, 0x03c0, 0xe880\n"
        ".hword 0x002d, 0x0a00, 0x10d0, 0xe59d\n"
        ".hword 0x104c, 0xe58d, 0x00d8, 0xe59d\n"
        ".hword 0x0008, 0xe590, 0x2008, 0xe590\n"
        ".hword 0x20c4, 0xe58d, 0x0014, 0xe5d0\n"
        ".hword 0x2008, 0xe59d, 0x3003, 0xe200\n"
        ".hword 0x2003, 0xe182, 0x0000, 0xe350\n"
        ".hword 0x2008, 0xe58d, 0x0020, 0x0a00\n"
        ".hword 0x2000, 0xe285, 0x0001, 0xe350\n"
        ".hword 0x2028, 0xe592, 0x2c01, 0xe382\n"
        ".hword 0x0002, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x000a, 0x0a00, 0x0018, 0xea00\n"
        ".hword 0x0102, 0xe386, 0x0018, 0xe58d\n"
        ".hword 0x00d8, 0xe59d, 0x2020, 0xe58d\n"
        ".hword 0x1010, 0xe59d, 0x0008, 0xe590\n"
        ".hword 0x0016, 0xe5d0, 0x0001, 0xe180\n"
        ".hword 0x0010, 0xe58d, 0x000e, 0xea00\n"
        ".hword 0x00d8, 0xe59d, 0x2020, 0xe58d\n"
        ".hword 0xc0ff, 0xe3e0, 0x3008, 0xe59d\n"
        ".hword 0x0008, 0xe590, 0x620c, 0xe1a0\n"
        ".hword 0x2017, 0xe5d0, 0x0015, 0xe5d0\n"
        ".hword 0xc402, 0xe08c, 0x2601, 0xe086\n"
        ".hword 0x100c, 0xe183, 0x1002, 0xe181\n"
        ".hword 0x0800, 0xe181, 0x0401, 0xe380\n"
        ".hword 0x0008, 0xe58d, 0x1124, 0xe59f\n"
        ".hword 0x2060, 0xe3a0, 0x0050, 0xe28d\n"
        ".hword 0x6974, 0xebfb, 0x00d4, 0xe59d\n"
        ".hword 0x147f, 0xe384, 0x18ff, 0xe381\n"
        ".hword 0x0050, 0xe58d, 0x00bc, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x00d0, 0xe59d\n"
        ".hword 0x0001, 0xe240, 0x0058, 0xe58d\n"
        ".hword 0x0060, 0xe58d, 0x00cc, 0xe59d\n"
        ".hword 0x2001, 0xe240, 0x0070, 0xe58d\n"
        ".hword 0x0030, 0xe59d, 0x2068, 0xe58d\n"
        ".hword 0x0078, 0xe58d, 0x0034, 0xe59d\n"
        ".hword 0x0080, 0xe58d, 0x0038, 0xe59d\n"
        ".hword 0x0084, 0xe58d, 0x003c, 0xe59d\n"
        ".hword 0x0088, 0xe58d, 0x0040, 0xe59d\n"
        ".hword 0x008c, 0xe58d, 0x0044, 0xe59d\n"
        ".hword 0x0090, 0xe58d, 0x0048, 0xe59d\n"
        ".hword 0x0094, 0xe58d, 0x00c8, 0xe59d\n"
        ".hword 0x10a8, 0xe58d, 0x1020, 0xe3a0\n"
        ".hword 0x00a0, 0xe58d, 0x0000, 0x13a0\n"
        ".hword 0x0002, 0x03a0, 0x0000, 0xe260\n"
        ".hword 0x2100, 0xe081, 0x00f8, 0xe59d\n"
        ".hword 0x1008, 0xe28d, 0x0dc5, 0xebf9\n"
        ".hword 0x00f8, 0xe59d, 0x2060, 0xe3a0\n"
        ".hword 0x1050, 0xe28d, 0x0dc1, 0xebf9\n"
        ".hword 0x00bc, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0013, 0x0a00, 0x004c, 0xe59d\n"
        ".hword 0x1094, 0xe5b5, 0x3008, 0xe5b5\n"
        ".hword 0x2001, 0xe240, 0xc008, 0xe595\n"
        ".hword 0x00c4, 0xe59d, 0x10dc, 0xe58d\n"
        ".hword 0x10c0, 0xe59d, 0x047f, 0xe380\n"
        ".hword 0x08ff, 0xe380, 0x2302, 0xe382\n"
        ".hword 0xc0ec, 0xe58d, 0x30e4, 0xe58d\n"
        ".hword 0x20e0, 0xe58d, 0x00e8, 0xe58d\n"
        ".hword 0x10d8, 0xe58d, 0x00f8, 0xe59d\n"
        ".hword 0x2018, 0xe3a0, 0x10d8, 0xe28d\n"
        ".hword 0x0daa, 0xebf9, 0xdf41, 0xe28d\n"
        ".hword 0x8ff0, 0xe8bd, 0x0703, 0x0103\n"
        ".hword 0x1f1f, 0x1f1f, 0x45f0, 0x0041\n"
        ".hword 0x4620, 0x0041\n"
    );
};

// DECOMP_FUNC(0x003271d0, 1060)
extern "C" __attribute__((naked)) void ui_func_003271d0() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x1008, 0xe3a0\n"
        ".hword 0x4001, 0xe3a0, 0x3e2d, 0xe28f\n"
        ".hword 0x8b08, 0xed2d, 0x2000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0x9b48, 0xebfc\n"
        ".hword 0x3fb5, 0xe28f, 0x2000, 0xe3a0\n"
        ".hword 0x1014, 0xe3a0, 0x0008, 0xe3a0\n"
        ".hword 0x9b43, 0xebfc, 0x3fb5, 0xe28f\n"
        ".hword 0x2000, 0xe3a0, 0x1020, 0xe3a0\n"
        ".hword 0x0008, 0xe3a0, 0x9b3e, 0xebfc\n"
        ".hword 0x0005, 0xe3a0, 0x4782, 0xebfe\n"
        ".hword 0x82d4, 0xe59f, 0x8ab3, 0xeddf\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x1a00\n"
        ".hword 0x0005, 0xe3a0, 0x9b56, 0xebfc\n"
        ".hword 0x477b, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x0a01, 0xed98\n"
        ".hword 0x4003, 0xe3a0, 0x0a68, 0xee30\n"
        ".hword 0x000f, 0xea00, 0x0006, 0xe3a0\n"
        ".hword 0x4773, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0007, 0x1a00\n"
        ".hword 0x0006, 0xe3a0, 0x9b48, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x476b, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0003, 0x0a00\n"
        ".hword 0x0a01, 0xed98, 0x4003, 0xe3a0\n"
        ".hword 0x0a28, 0xee30, 0x0a01, 0xed88\n"
        ".hword 0x0007, 0xe3a0, 0x4762, 0xebfe\n"
        ".hword 0x8a96, 0xed9f, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x1a00, 0x0007, 0xe3a0\n"
        ".hword 0x9b37, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x475a, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0002, 0x0a00, 0x4002, 0xe384\n"
        ".hword 0x8a8b, 0xeddf, 0x000d, 0xea00\n"
        ".hword 0x0008, 0xe3a0, 0x4752, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0007, 0x1a00, 0x0008, 0xe3a0\n"
        ".hword 0x9b27, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x474a, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0x8a48, 0x0ef0\n"
        ".hword 0x0000, 0x0a00, 0x4002, 0xe384\n"
        ".hword 0xaa48, 0xeeb0, 0x9a00, 0xed98\n"
        ".hword 0x9a02, 0xedd8, 0x9a4a, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0a69, 0x0eb0\n"
        ".hword 0x0a48, 0x0eb4, 0xfa10, 0x0ef1\n"
        ".hword 0x0096, 0x0a00, 0x71cc, 0xe59f\n"
        ".hword 0x0a4a, 0xeeb0, 0x0a4a, 0xeef0\n"
        ".hword 0x0f41, 0xe287, 0x9a40, 0xed87\n"
        ".hword 0xba48, 0xeeb0, 0x0a41, 0xed87\n"
        ".hword 0x9a42, 0xedc7, 0x0a43, 0xedc7\n"
        ".hword 0x0a40, 0xed97, 0x0a02, 0xecd0\n"
        ".hword 0x0a00, 0xee20, 0x0003, 0xe3a0\n"
        ".hword 0x0aa0, 0xee00, 0x0a01, 0xee01\n"
        ".hword 0xaac0, 0xeef1, 0x472c, 0xebfe\n"
        ".hword 0xba63, 0xeddf, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x1a00, 0x0003, 0xe3a0\n"
        ".hword 0x9b01, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x4724, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0004, 0x0a00, 0x0aaa, 0xee8b\n"
        ".hword 0x0a58, 0xeddf, 0x4002, 0xe384\n"
        ".hword 0x8a20, 0xee20, 0x0010, 0xea00\n"
        ".hword 0x0004, 0xe3a0, 0x471a, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0007, 0x1a00, 0x0004, 0xe3a0\n"
        ".hword 0x9aef, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x4712, 0xebfe\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0003, 0x0a00, 0x0aaa, 0xee8b\n"
        ".hword 0x0a47, 0xeddf, 0x4002, 0xe384\n"
        ".hword 0x8a20, 0xee20, 0x8a4b, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0043, 0x0a00\n"
        ".hword 0x0a48, 0xeeb0, 0x3ebc, 0xeb03\n"
        ".hword 0x0a4a, 0xeeb0, 0x9a40, 0xed87\n"
        ".hword 0x0f42, 0xe287, 0x1f51, 0xe287\n"
        ".hword 0x0a41, 0xed87, 0x9a02, 0xecc0\n"
        ".hword 0x0c01, 0xe287, 0x1a40, 0xed97\n"
        ".hword 0x2a50, 0xedd7, 0x7a53, 0xed97\n"
        ".hword 0x6a54, 0xedd7, 0x2a22, 0xee61\n"
        ".hword 0x1a02, 0xecd1, 0x1004, 0xe280\n"
        ".hword 0x5a57, 0xed97, 0x5a56, 0xedd7\n"
        ".hword 0x1a21, 0xee61, 0x2a02, 0xee21\n"
        ".hword 0x1a07, 0xee21, 0x0a02, 0xec91\n"
        ".hword 0x6a55, 0xed97, 0x4a58, 0xedd7\n"
        ".hword 0x3a5b, 0xed97, 0x2a26, 0xee40\n"
        ".hword 0x3a5a, 0xedd7, 0x4a59, 0xed97\n"
        ".hword 0x1a06, 0xee40, 0x2a25, 0xee00\n"
        ".hword 0x1a05, 0xee00, 0x2aa4, 0xee40\n"
        ".hword 0x1a84, 0xee40, 0x2aa3, 0xee00\n"
        ".hword 0x1a83, 0xee00, 0x2a00, 0xedc0\n"
        ".hword 0x1a03, 0xed80, 0x0004, 0xe280\n"
        ".hword 0x1a02, 0xecc0, 0x0c01, 0xe287\n"
        ".hword 0x9a40, 0xed97, 0x9a42, 0xedd7\n"
        ".hword 0x001e, 0xea00, 0x5055, 0x2020\n"
        ".hword 0x2620, 0x4420, 0x574f, 0x204e\n"
        ".hword 0x203a, 0x4548, 0x4749, 0x5448\n"
        ".hword 0x0000, 0x0000, 0x454c, 0x5446\n"
        ".hword 0x2620, 0x5220, 0x4749, 0x5448\n"
        ".hword 0x203a, 0x4944, 0x0052, 0x0000\n"
        ".hword 0x3152, 0x2020, 0x2620, 0x4c20\n"
        ".hword 0x2031, 0x2020, 0x203a, 0x4152\n"
        ".hword 0x4944, 0x5355, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x4120, 0x9270, 0x004d\n"
        ".hword 0x0000, 0x0000, 0x0000, 0xc120\n"
        ".hword 0xa81c, 0x004e, 0x0000, 0x42c8\n"
        ".hword 0xb8c2, 0x3db2, 0xb8c2, 0xbdb2\n"
        ".hword 0x0a4a, 0xeeb0, 0x9a40, 0xed87\n"
        ".hword 0x1f42, 0xe287, 0x0c01, 0xe287\n"
        ".hword 0x0a41, 0xed87, 0x9a02, 0xecc1\n"
        ".hword 0x5c01, 0xe287, 0x0a42, 0xedd7\n"
        ".hword 0x1a02, 0xec95, 0x0a01, 0xee21\n"
        ".hword 0x0aa1, 0xee01, 0x0aa0, 0xee00\n"
        ".hword 0x0ac0, 0xeef1, 0x0acb, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x0007, 0xda00\n"
        ".hword 0x2a61, 0xeeb0, 0x1a20, 0xeec1\n"
        ".hword 0x0a02, 0xed95, 0x1a00, 0xedc5\n"
        ".hword 0x1a20, 0xee82, 0x1a01, 0xed85\n"
        ".hword 0x2a20, 0xee80, 0x2a02, 0xed85\n"
        ".hword 0x100c, 0xe890, 0x1068, 0xe59f\n"
        ".hword 0x000c, 0xe590, 0x002c, 0xe581\n"
        ".hword 0x1020, 0xe281, 0x100c, 0xe881\n"
        ".hword 0x0058, 0xe59f, 0x0a00, 0xedd0\n"
        ".hword 0x0a02, 0xed90, 0x0001, 0xe3a0\n"
        ".hword 0x9aa8, 0xee00, 0x9a28, 0xee40\n"
        ".hword 0x9a00, 0xed88, 0x9a02, 0xedc8\n"
        ".hword 0x6281, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0007, 0x1a00\n"
        ".hword 0x0001, 0xe3a0, 0x9a72, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x6279, 0xebfe, 0x0000, 0xe350\n"
        ".hword 0x0602, 0x0384, 0x0000, 0x0a00\n"
        ".hword 0x0001, 0xe3c4, 0x8b08, 0xecbd\n"
        ".hword 0x81f0, 0xe8bd, 0xfe80, 0x0044\n"
        ".hword 0xfea0, 0x0044\n"
    );
};

// DECOMP_FUNC(0x0026d910, 1088)
extern "C" __attribute__((naked)) void camp_func_0026d910() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x6000, 0xe1a0\n"
        ".hword 0x5000, 0xe3a0, 0x0420, 0xe59f\n"
        ".hword 0x1001, 0xe3a0, 0x4000, 0xe590\n"
        ".hword 0x000a, 0xe3a0, 0x4fbf, 0xeb01\n"
        ".hword 0x7410, 0xe59f, 0x0000, 0xe350\n"
        ".hword 0x00cd, 0x0a00, 0x04d2, 0xe1d4\n"
        ".hword 0x2000, 0xe3a0, 0x0001, 0xe230\n"
        ".hword 0x0042, 0xe5c4, 0x0004, 0x0a00\n"
        ".hword 0x0b01, 0xe284, 0x1006, 0xe3a0\n"
        ".hword 0x00c8, 0xe280, 0x4057, 0xeb01\n"
        ".hword 0x0003, 0xea00, 0x0b01, 0xe284\n"
        ".hword 0x1004, 0xe3a0, 0x00c8, 0xe280\n"
        ".hword 0x4052, 0xeb01, 0x0007, 0xe1a0\n"
        ".hword 0x3a20, 0xeb01, 0x001c, 0xe594\n"
        ".hword 0x7000, 0xe3a0, 0x8001, 0xe3a0\n"
        ".hword 0x0006, 0xe350, 0x0002, 0x0a00\n"
        ".hword 0x0008, 0xe350, 0x0094, 0x1a00\n"
        ".hword 0x0041, 0xea00, 0x0042, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x000e, 0x0a00\n"
        ".hword 0x0d25, 0xe284, 0xc47d, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0b02, 0xe284\n"
        ".hword 0x0f69, 0xe280, 0x5000, 0xe1a0\n"
        ".hword 0xc464, 0xeb00, 0x0d25, 0xe284\n"
        ".hword 0xf000, 0xe320, 0xc61d, 0xeb00\n"
        ".hword 0x102c, 0xe594, 0x1081, 0xe081\n"
        ".hword 0x1000, 0xe081, 0x0005, 0xe1a0\n"
        ".hword 0x004d, 0xea00, 0x0b02, 0xe284\n"
        ".hword 0x0f69, 0xe280, 0x5000, 0xe1a0\n"
        ".hword 0xc614, 0xeb00, 0x0003, 0xe350\n"
        ".hword 0x0030, 0xa594, 0x0001, 0xa350\n"
        ".hword 0x702c, 0xd584, 0x802c, 0xc584\n"
        ".hword 0x981d, 0xeb00, 0x0005, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc463, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0d25, 0xe284\n"
        ".hword 0xc44c, 0xeb00, 0x0005, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc605, 0xeb00\n"
        ".hword 0x0003, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0012, 0xba00, 0x0030, 0xe594\n"
        ".hword 0x0001, 0xe350, 0x0009, 0xda00\n"
        ".hword 0x0005, 0xe1a0, 0xc5fd, 0xeb00\n"
        ".hword 0x102c, 0xe594, 0x1101, 0xe041\n"
        ".hword 0x1000, 0xe081, 0x0d25, 0xe284\n"
        ".hword 0xc4e5, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x000a, 0xea00\n"
        ".hword 0x1002, 0xe3a0, 0x0d25, 0xe284\n"
        ".hword 0xc4df, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0004, 0xea00\n"
        ".hword 0x0005, 0xe1a0, 0xc5ed, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0d25, 0xe284\n"
        ".hword 0xc4d7, 0xeb00, 0x0d25, 0xe284\n"
        ".hword 0x0050, 0xea00, 0x0042, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x001c, 0x0a00\n"
        ".hword 0x0b02, 0xe284, 0x0f82, 0xe280\n"
        ".hword 0x5000, 0xe1a0, 0xc439, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0b02, 0xe284\n"
        ".hword 0x0f9b, 0xe280, 0x6000, 0xe1a0\n"
        ".hword 0xc420, 0xeb00, 0x0005, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc5d9, 0xeb00\n"
        ".hword 0x0001, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0005, 0xaa00, 0x1000, 0xe3a0\n"
        ".hword 0x0006, 0xe1a0, 0xc4c0, 0xeb00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0039, 0xea00, 0x0005, 0xe1a0\n"
        ".hword 0xc5ce, 0xeb00, 0x102c, 0xe594\n"
        ".hword 0x1081, 0xe081, 0x1000, 0xe081\n"
        ".hword 0x0006, 0xe1a0, 0xc4b6, 0xeb00\n"
        ".hword 0x0031, 0xea00, 0x0b02, 0xe284\n"
        ".hword 0x0f9b, 0xe280, 0x6000, 0xe1a0\n"
        ".hword 0xc5c4, 0xeb00, 0x0004, 0xe350\n"
        ".hword 0x0030, 0xa594, 0x0001, 0xa350\n"
        ".hword 0x702c, 0xd584, 0x802c, 0xc584\n"
        ".hword 0x97cd, 0xeb00, 0x0006, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc413, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0b02, 0xe284\n"
        ".hword 0x0f82, 0xe280, 0x5000, 0xe1a0\n"
        ".hword 0xc3fa, 0xeb00, 0x0006, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xc5b3, 0xeb00\n"
        ".hword 0x0004, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0012, 0xba00, 0x0030, 0xe594\n"
        ".hword 0x0001, 0xe350, 0x0009, 0xda00\n"
        ".hword 0x0006, 0xe1a0, 0xc5ab, 0xeb00\n"
        ".hword 0x102c, 0xe594, 0x1101, 0xe041\n"
        ".hword 0x1000, 0xe081, 0x0005, 0xe1a0\n"
        ".hword 0xc493, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x000a, 0xea00\n"
        ".hword 0x1003, 0xe3a0, 0x0005, 0xe1a0\n"
        ".hword 0xc48d, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0004, 0xea00\n"
        ".hword 0x0006, 0xe1a0, 0xc59b, 0xeb00\n"
        ".hword 0x1000, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0xc485, 0xeb00, 0x0005, 0xe1a0\n"
        ".hword 0x97a1, 0xeb00, 0x5000, 0xe3a0\n"
        ".hword 0x102c, 0xe594, 0x6105, 0xe084\n"
        ".hword 0x06c8, 0xe596, 0x978b, 0xeb00\n"
        ".hword 0x0042, 0xe5d4, 0x0001, 0xe350\n"
        ".hword 0x06c8, 0xe596, 0x1001, 0x03a0\n"
        ".hword 0x1000, 0x13a0, 0x9762, 0xeb00\n"
        ".hword 0x5001, 0xe285, 0x0004, 0xe355\n"
        ".hword 0xfff2, 0xbaff, 0x5000, 0xe3a0\n"
        ".hword 0x102c, 0xe594, 0x6105, 0xe084\n"
        ".hword 0x06d8, 0xe596, 0x977d, 0xeb00\n"
        ".hword 0x0042, 0xe5d4, 0x0001, 0xe350\n"
        ".hword 0x06d8, 0xe596, 0x1001, 0x03a0\n"
        ".hword 0x1000, 0x13a0, 0x9754, 0xeb00\n"
        ".hword 0x5001, 0xe285, 0x0018, 0xe355\n"
        ".hword 0xfff2, 0xbaff, 0x001c, 0xe594\n"
        ".hword 0x0001, 0xe350, 0x96d6, 0x1b00\n"
        ".hword 0x5001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x0031, 0xea00, 0x0000, 0xe356\n"
        ".hword 0x002f, 0x0a00, 0x00c8, 0xe59f\n"
        ".hword 0x0004, 0xe7d0, 0x0000, 0xe350\n"
        ".hword 0x002b, 0x1a00, 0xc18e, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0027, 0x1a00, 0x1001, 0xe3a0\n"
        ".hword 0x0009, 0xe3a0, 0x4ee1, 0xeb01\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0021, 0x0a00, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0xc25e, 0xeb00\n"
        ".hword 0x0002, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xc23e, 0xeb00, 0x0001, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xc23b, 0xeb00\n"
        ".hword 0x0004, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xc238, 0xeb00, 0x0005, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xc235, 0xeb00\n"
        ".hword 0x001f, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xc232, 0xeb00, 0x0003, 0xe3a0\n"
        ".hword 0xf000, 0xe320, 0xc22f, 0xeb00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xc1dd, 0xeb00, 0x1001, 0xe3a0\n"
        ".hword 0x000f, 0xe3a0, 0x9632, 0xeb00\n"
        ".hword 0x0001, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0xcc8e, 0xeb00, 0x0007, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x3931, 0xeb01\n"
        ".hword 0x5001, 0xe3a0, 0x0005, 0xe1a0\n"
        ".hword 0x81f0, 0xe8bd, 0xdcf0, 0x0043\n"
        ".hword 0x016d, 0x0100, 0x17f0, 0x0000\n"
    );
};

// DECOMP_FUNC(0x003389c4, 1092)
extern "C" __attribute__((naked)) void camp_func_003389c4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x8b0a, 0xed2d\n"
        ".hword 0xd014, 0xe24d, 0x0088, 0xe590\n"
        ".hword 0x0001, 0xe350, 0x000a, 0x1350\n"
        ".hword 0x00f1, 0x1a00, 0x1001, 0xe3a0\n"
        ".hword 0x9af5, 0xed9f, 0x000d, 0xe1a0\n"
        ".hword 0x8a49, 0xeeb0, 0x8a48, 0xeef0\n"
        ".hword 0x2de9, 0xebfd, 0x9af1, 0xeddf\n"
        ".hword 0xaaf1, 0xed9f, 0xaaf1, 0xeddf\n"
        ".hword 0xbaf1, 0xed9f, 0xbaf1, 0xeddf\n"
        ".hword 0x4000, 0xe3a0, 0x900d, 0xe1a0\n"
        ".hword 0x0084, 0xe089, 0x00b0, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0x0019, 0x0a00\n"
        ".hword 0x2da3, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0015, 0x0a00\n"
        ".hword 0x0038, 0xe590, 0x0d80, 0xe1a0\n"
        ".hword 0x0ea0, 0xe1a0, 0x0006, 0xe350\n"
        ".hword 0xf100, 0x379f, 0x000f, 0xea00\n"
        ".hword 0x8a8c, 0x0033, 0x8a64, 0x0033\n"
        ".hword 0x8a6c, 0x0033, 0x8a74, 0x0033\n"
        ".hword 0x8a80, 0x0033, 0x8a88, 0x0033\n"
        ".hword 0x8aa9, 0xee78, 0x0007, 0xea00\n"
        ".hword 0x8a0a, 0xee38, 0x0005, 0xea00\n"
        ".hword 0x8a6b, 0xeeb0, 0x8a48, 0xeef0\n"
        ".hword 0x0002, 0xea00, 0x8aaa, 0xee78\n"
        ".hword 0x0000, 0xea00, 0x8a0b, 0xee38\n"
        ".hword 0x4001, 0xe284, 0x0009, 0xe354\n"
        ".hword 0xffde, 0xbaff, 0x8ac9, 0xeef4\n"
        ".hword 0xb334, 0xe59f, 0xfa10, 0xeef1\n"
        ".hword 0x8a49, 0x3ef0, 0x0002, 0x3a00\n"
        ".hword 0x0a90, 0xee18, 0x000b, 0xe150\n"
        ".hword 0x8a6b, 0xcef0, 0x8ac9, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x8a49, 0x3eb0\n"
        ".hword 0x0002, 0x3a00, 0x0a10, 0xee18\n"
        ".hword 0x000b, 0xe150, 0x8a6b, 0xceb0\n"
        ".hword 0x0001, 0xe3a0, 0x7533, 0xebfd\n"
        ".hword 0xcabe, 0xed9f, 0x0000, 0xe350\n"
        ".hword 0xa000, 0xe3a0, 0x0030, 0x1a00\n"
        ".hword 0x000a, 0xe3a0, 0x752d, 0xebfd\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x002b, 0x1a00, 0x0002, 0xe3a0\n"
        ".hword 0x7528, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0026, 0x1a00\n"
        ".hword 0x52a6, 0xebfd, 0x4000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xedd1, 0xebff\n"
        ".hword 0x0a10, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0a28, 0xee20, 0x0a0c, 0xee20\n"
        ".hword 0x0ac0, 0xeebd, 0x0a10, 0xee10\n"
        ".hword 0x0004, 0xe080, 0x4070, 0xe6bf\n"
        ".hword 0x0004, 0xe1a0, 0xeda9, 0xebff\n"
        ".hword 0x0000, 0xe354, 0xf000, 0xe320\n"
        ".hword 0x0001, 0x1a00, 0xf6e3, 0xebfd\n"
        ".hword 0xa2ba, 0xe1c0, 0xf000, 0xe320\n"
        ".hword 0xed9e, 0xebff, 0x4000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xedc1, 0xebff\n"
        ".hword 0x0a10, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0a08, 0xee20, 0x0a0c, 0xee20\n"
        ".hword 0x0ac0, 0xeebd, 0x0a10, 0xee10\n"
        ".hword 0x0004, 0xe080, 0x4070, 0xe6bf\n"
        ".hword 0x0004, 0xe1a0, 0xeda0, 0xebff\n"
        ".hword 0x0000, 0xe354, 0xf000, 0xe320\n"
        ".hword 0x0001, 0x1a00, 0xf6cf, 0xebfd\n"
        ".hword 0xa2bc, 0xe1c0, 0xf000, 0xe320\n"
        ".hword 0xbf93, 0xebfd, 0x0a09, 0xe280\n"
        ".hword 0x810b, 0xe5d0, 0xbf90, 0xebfd\n"
        ".hword 0x0000, 0xe358, 0x6000, 0xe1a0\n"
        ".hword 0x5000, 0xe3a0, 0x0074, 0xda00\n"
        ".hword 0x8a49, 0xeeb0, 0x0005, 0xe086\n"
        ".hword 0x0a09, 0xe280, 0x0fd0, 0xe1d0\n"
        ".hword 0x8a48, 0xeef0, 0x0000, 0xe350\n"
        ".hword 0x006a, 0xba00, 0xbf7b, 0xebfd\n"
        ".hword 0x7000, 0xe1b0, 0xf000, 0xe320\n"
        ".hword 0x0066, 0x0a00, 0x100d, 0xe1a0\n"
        ".hword 0xa000, 0xe58d, 0xa004, 0xe58d\n"
        ".hword 0xa008, 0xe58d, 0xa00c, 0xe58d\n"
        ".hword 0xa010, 0xe58d, 0x3ec9, 0xebfc\n"
        ".hword 0x4000, 0xe3a0, 0x0084, 0xe089\n"
        ".hword 0x00b0, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0x0019, 0x0a00, 0x2d20, 0xebfd\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0015, 0x0a00, 0x0038, 0xe590\n"
        ".hword 0x0d80, 0xe1a0, 0x0ea0, 0xe1a0\n"
        ".hword 0x0006, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x000f, 0xea00, 0x8c98, 0x0033\n"
        ".hword 0x8c70, 0x0033, 0x8c78, 0x0033\n"
        ".hword 0x8c80, 0x0033, 0x8c8c, 0x0033\n"
        ".hword 0x8c94, 0x0033, 0x8a29, 0xee38\n"
        ".hword 0x0007, 0xea00, 0x8a8a, 0xee78\n"
        ".hword 0x0005, 0xea00, 0x8a6b, 0xeeb0\n"
        ".hword 0x8a48, 0xeef0, 0x0002, 0xea00\n"
        ".hword 0x8a2a, 0xee38, 0x0000, 0xea00\n"
        ".hword 0x8a8b, 0xee78, 0x4001, 0xe284\n"
        ".hword 0x0009, 0xe354, 0xffde, 0xbaff\n"
        ".hword 0x8ac9, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x8a49, 0x3eb0, 0x0002, 0x3a00\n"
        ".hword 0x0a10, 0xee18, 0x000b, 0xe150\n"
        ".hword 0x8a6b, 0xceb0, 0x8ac9, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x8a49, 0x3ef0\n"
        ".hword 0x0002, 0x3a00, 0x0a90, 0xee18\n"
        ".hword 0x000b, 0xe150, 0x8a6b, 0xcef0\n"
        ".hword 0x1001, 0xe3a0, 0x0007, 0xe1a0\n"
        ".hword 0x9858, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0029, 0x1a00\n"
        ".hword 0x100a, 0xe3a0, 0x0007, 0xe1a0\n"
        ".hword 0x9852, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0023, 0x1a00\n"
        ".hword 0x1002, 0xe3a0, 0x0007, 0xe1a0\n"
        ".hword 0x984c, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x001d, 0x1a00\n"
        ".hword 0x00fe, 0xe1d7, 0x12ba, 0xe1d7\n"
        ".hword 0x0a10, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0a08, 0xee20, 0x0a0c, 0xee20\n"
        ".hword 0x0ac0, 0xeebd, 0x0a10, 0xee10\n"
        ".hword 0x0001, 0xe080, 0x4070, 0xe6bf\n"
        ".hword 0x1004, 0xe1a0, 0x0007, 0xe1a0\n"
        ".hword 0x17ac, 0xebfc, 0x0000, 0xe354\n"
        ".hword 0xa2ba, 0x01c7, 0x01f0, 0xe1d7\n"
        ".hword 0x12bc, 0xe1d7, 0x0a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a28, 0xee20\n"
        ".hword 0x0a0c, 0xee20, 0x0ac0, 0xeebd\n"
        ".hword 0x0a10, 0xee10, 0x0001, 0xe080\n"
        ".hword 0x4070, 0xe6bf, 0x1004, 0xe1a0\n"
        ".hword 0x0007, 0xe1a0, 0x0f86, 0xeb02\n"
        ".hword 0x0000, 0xe354, 0xa2bc, 0x01c7\n"
        ".hword 0x5001, 0xe285, 0x0008, 0xe155\n"
        ".hword 0xff8a, 0xbaff, 0x0001, 0xe3a0\n"
        ".hword 0x747e, 0xebfd, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000f, 0x0a00\n"
        ".hword 0x0007, 0xea00, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x4120, 0x0000, 0x40e0\n"
        ".hword 0x0000, 0x40a0, 0x0000, 0x4060\n"
        ".hword 0x0000, 0x42c8, 0x0000, 0x42c8\n"
        ".hword 0xd70a, 0x3c23, 0x0002, 0xe3a0\n"
        ".hword 0xa617, 0xebfc, 0xd014, 0xe28d\n"
        ".hword 0x0001, 0xe3a0, 0x8b0a, 0xecbd\n"
        ".hword 0x4ff0, 0xe8bd, 0xecfd, 0xeaff\n"
        ".hword 0xd014, 0xe28d, 0x8b0a, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0039d2ec, 1092)
extern "C" __attribute__((naked)) void ui_func_0039d2ec() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0f59, 0xe280, 0x8b02, 0xed2d\n"
        ".hword 0xd01c, 0xe24d, 0x1010, 0xe28d\n"
        ".hword 0x5290, 0xebfa, 0x040c, 0xe59f\n"
        ".hword 0x940c, 0xe59f, 0x7a12, 0xe285\n"
        ".hword 0x03e0, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x0030, 0x1a00, 0x1001, 0xe3a0\n"
        ".hword 0x0001, 0xe1a0, 0xa313, 0xebfc\n"
        ".hword 0x2000, 0xe1a0, 0x0000, 0xe599\n"
        ".hword 0x1003, 0xe3a0, 0x8727, 0xebfc\n"
        ".hword 0x0000, 0xe599, 0x1000, 0xe3a0\n"
        ".hword 0x927c, 0xebfc, 0x01b4, 0xe597\n"
        ".hword 0x63d0, 0xe59f, 0x4000, 0xe3a0\n"
        ".hword 0x0000, 0xe350, 0x001e, 0xda00\n"
        ".hword 0x0084, 0xe084, 0x0200, 0xe085\n"
        ".hword 0x0a06, 0xe280, 0x0f6d, 0xe280\n"
        ".hword 0x1000, 0xe5d0, 0x0000, 0xe351\n"
        ".hword 0x1001, 0x15d0, 0x0000, 0x1351\n"
        ".hword 0x0011, 0x0a00, 0x1a08, 0xedd0\n"
        ".hword 0x0a07, 0xedd0, 0x1010, 0xe28d\n"
        ".hword 0x1ae1, 0xeef8, 0x3ae0, 0xeef8\n"
        ".hword 0x2a02, 0xecd1, 0x3006, 0xe1a0\n"
        ".hword 0x0a0a, 0xed90, 0x1a09, 0xed90\n"
        ".hword 0x2003, 0xe1a0, 0x2a0b, 0xed90\n"
        ".hword 0x1a41, 0xeeb8, 0x1002, 0xe1a0\n"
        ".hword 0x0a83, 0xee71, 0x1a40, 0xeef8\n"
        ".hword 0x0aa2, 0xee33, 0x0001, 0xe1a0\n"
        ".hword 0x8dd4, 0xebfc, 0x01b4, 0xe597\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe150\n"
        ".hword 0xffe0, 0xcaff, 0x0000, 0xe599\n"
        ".hword 0x1003, 0xe3a0, 0x86e8, 0xebfc\n"
        ".hword 0x1000, 0xe3a0, 0x0003, 0xe3a0\n"
        ".hword 0xa2e2, 0xebfc, 0x2000, 0xe1a0\n"
        ".hword 0x0000, 0xe599, 0x1003, 0xe3a0\n"
        ".hword 0x86f6, 0xebfc, 0x8a06, 0xe285\n"
        ".hword 0x6000, 0xe3a0, 0x01b0, 0xe598\n"
        ".hword 0x0000, 0xe350, 0x0027, 0xda00\n"
        ".hword 0x0086, 0xe086, 0x0206, 0xe080\n"
        ".hword 0x0100, 0xe085, 0x4a05, 0xe280\n"
        ".hword 0x4ea9, 0xe284, 0x03b4, 0xe1d4\n"
        ".hword 0x0000, 0xe350, 0x001b, 0x0a00\n"
        ".hword 0x0048, 0xe594, 0x8427, 0xebfc\n"
        ".hword 0x0048, 0xe594, 0x00ff, 0xe200\n"
        ".hword 0xa593, 0xebfa, 0x0a0f, 0xed94\n"
        ".hword 0x1a05, 0xed9d, 0x1040, 0xe594\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a11, 0xedd4\n"
        ".hword 0x0086, 0xe1a0, 0x000b, 0xe280\n"
        ".hword 0x0a01, 0xee30, 0x0ac0, 0xeebd\n"
        ".hword 0x0a00, 0xed8d, 0x1004, 0xe58d\n"
        ".hword 0x0a02, 0xedcd, 0x000c, 0xe58d\n"
        ".hword 0x0a0e, 0xed94, 0x0a04, 0xeddd\n"
        ".hword 0x23b6, 0xe1d4, 0x0ac0, 0xeeb8\n"
        ".hword 0x1000, 0xe594, 0x0009, 0xe3a0\n"
        ".hword 0x0a20, 0xee30, 0x0ac0, 0xeebd\n"
        ".hword 0x3a10, 0xee10, 0x4d18, 0xebfc\n"
        ".hword 0x01b0, 0xe598, 0x6001, 0xe286\n"
        ".hword 0x0006, 0xe150, 0xffd7, 0xcaff\n"
        ".hword 0x0000, 0xe599, 0x1003, 0xe3a0\n"
        ".hword 0x86b1, 0xebfc, 0x0254, 0xe59f\n"
        ".hword 0x03e4, 0xe5d0, 0x0000, 0xe350\n"
        ".hword 0x0057, 0x0a00, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe3a0, 0xa2a7, 0xebfc\n"
        ".hword 0x2000, 0xe1a0, 0x0000, 0xe599\n"
        ".hword 0x1003, 0xe3a0, 0x86bb, 0xebfc\n"
        ".hword 0x0000, 0xe599, 0x1000, 0xe3a0\n"
        ".hword 0x9210, 0xebfc, 0x01b4, 0xe597\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0046, 0xda00, 0xa218, 0xe59f\n"
        ".hword 0x8a86, 0xed9f, 0x6040, 0xe24a\n"
        ".hword 0xb86a, 0xe1a0, 0x88c6, 0xe08b\n"
        ".hword 0x0084, 0xe084, 0x1200, 0xe085\n"
        ".hword 0x1a06, 0xe281, 0x1f6d, 0xe281\n"
        ".hword 0x0000, 0xe5d1, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x15d1, 0x0000, 0x1350\n"
        ".hword 0x0019, 0x0a00, 0x0a08, 0xed91\n"
        ".hword 0x0a07, 0xedd1, 0x1a0a, 0xed91\n"
        ".hword 0x2a09, 0xedd1, 0x3ac0, 0xeef8\n"
        ".hword 0x0ae0, 0xeeb8, 0x1a41, 0xeeb8\n"
        ".hword 0x2a62, 0xeef8, 0x1a04, 0xeddd\n"
        ".hword 0x3a05, 0xed9d, 0x0008, 0xe591\n"
        ".hword 0x2a0b, 0xed91, 0x0001, 0xe370\n"
        ".hword 0x0a83, 0xee73, 0x0a21, 0xee30\n"
        ".hword 0x1a48, 0xee71, 0x1ac8, 0xee32\n"
        ".hword 0x000a, 0x11a0, 0x000b, 0x01a0\n"
        ".hword 0x3000, 0xe1a0, 0x2003, 0xe1a0\n"
        ".hword 0x1002, 0xe1a0, 0x8d5f, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x001a, 0xea00, 0x00f6, 0xe1d1\n"
        ".hword 0x26d0, 0xe1d5, 0x0002, 0xe150\n"
        ".hword 0x0016, 0x1a00, 0x2020, 0xe281\n"
        ".hword 0x0a0a, 0xedd1, 0x0a07, 0xed91\n"
        ".hword 0x0008, 0xe591, 0x2a0b, 0xed91\n"
        ".hword 0x0ac0, 0xeeb8, 0x1a02, 0xec92\n"
        ".hword 0x2010, 0xe28d, 0x0001, 0xe370\n"
        ".hword 0x2a02, 0xecd2, 0x3ac1, 0xeef8\n"
        ".hword 0x1a60, 0xeeb8, 0x0006, 0x11a0\n"
        ".hword 0x0008, 0x01a0, 0x3000, 0xe1a0\n"
        ".hword 0x0a22, 0xee30, 0x2003, 0xe1a0\n"
        ".hword 0x1002, 0xe1a0, 0x0a83, 0xee73\n"
        ".hword 0x3a61, 0xeeb8, 0x1a48, 0xee71\n"
        ".hword 0x1a48, 0xee33, 0x8d41, 0xebfc\n"
        ".hword 0x01b4, 0xe597, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe150, 0xffbd, 0xcaff\n"
        ".hword 0x0000, 0xe599, 0x1003, 0xe3a0\n"
        ".hword 0x8655, 0xebfc, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe3a0, 0xa24f, 0xebfc\n"
        ".hword 0x2000, 0xe1a0, 0x0000, 0xe599\n"
        ".hword 0x1003, 0xe3a0, 0x8663, 0xebfc\n"
        ".hword 0x7b16, 0xe285, 0x7fa2, 0xe287\n"
        ".hword 0x6000, 0xe3a0, 0x0000, 0xe597\n"
        ".hword 0x0000, 0xe350, 0x800b, 0xc3a0\n"
        ".hword 0x0024, 0xda00, 0x0086, 0xe086\n"
        ".hword 0x0206, 0xe080, 0x0100, 0xe085\n"
        ".hword 0x4b03, 0xe280, 0x4fa2, 0xe284\n"
        ".hword 0x03b4, 0xe1d4, 0x0000, 0xe350\n"
        ".hword 0x0018, 0x0a00, 0x0048, 0xe594\n"
        ".hword 0x8392, 0xebfc, 0x0048, 0xe594\n"
        ".hword 0x00ff, 0xe200, 0xa4fe, 0xebfa\n"
        ".hword 0x0a0f, 0xed94, 0x0a05, 0xeddd\n"
        ".hword 0x0044, 0xe594, 0x0ac0, 0xeeb8\n"
        ".hword 0x1008, 0xe28d, 0x0a20, 0xee30\n"
        ".hword 0x0a10, 0xedd4, 0x0ac0, 0xeebd\n"
        ".hword 0x0a02, 0xec8d, 0x0101, 0xe881\n"
        ".hword 0x0009, 0xe3a0, 0x0a0e, 0xed94\n"
        ".hword 0x0a04, 0xeddd, 0x23b6, 0xe1d4\n"
        ".hword 0x0ac0, 0xeeb8, 0x1000, 0xe594\n"
        ".hword 0x0a20, 0xee30, 0x0ac0, 0xeebd\n"
        ".hword 0x3a10, 0xee10, 0x4c86, 0xebfc\n"
        ".hword 0x0000, 0xe597, 0x6001, 0xe286\n"
        ".hword 0x0006, 0xe150, 0xffda, 0xcaff\n"
        ".hword 0xf000, 0xe320, 0x8603, 0xebfc\n"
        ".hword 0x0000, 0xe599, 0x1003, 0xe3a0\n"
        ".hword 0x861d, 0xebfc, 0xd01c, 0xe28d\n"
        ".hword 0x8b02, 0xecbd, 0x8ff0, 0xe8bd\n"
        ".hword 0xf91c, 0x0049, 0xea00, 0x0044\n"
        ".hword 0x8000, 0xf080, 0x8080, 0xff80\n"
        ".hword 0x0000, 0x4000\n"
    );
};

// DECOMP_FUNC(0x001dfb60, 1116)
extern "C" __attribute__((naked)) void ui_func_001dfb60() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x8b02, 0xed2d, 0x83d5, 0xeb03\n"
        ".hword 0x4000, 0xe1a0, 0x000c, 0xe590\n"
        ".hword 0x6000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0006, 0x0a00, 0x0001, 0xe350\n"
        ".hword 0x009d, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x00d0, 0x0a00, 0x0003, 0xe350\n"
        ".hword 0x0101, 0x1a00, 0x00f3, 0xea00\n"
        ".hword 0x0048, 0xe594, 0x8ab5, 0xed9f\n"
        ".hword 0x0000, 0xe350, 0x001c, 0x0a00\n"
        ".hword 0x105c, 0xe5d4, 0x0000, 0xe351\n"
        ".hword 0x0019, 0x0a00, 0x0a16, 0xed94\n"
        ".hword 0x0aaf, 0xeddf, 0x1000, 0xe3a0\n"
        ".hword 0x0a20, 0xee30, 0x0a16, 0xed84\n"
        ".hword 0xd034, 0xeb02, 0x0a16, 0xedd4\n"
        ".hword 0x0ae0, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x0ac0, 0x9e30, 0x0a16, 0x9d84\n"
        ".hword 0x0a09, 0xed94, 0x0a48, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0060, 0x1594\n"
        ".hword 0x0000, 0x1350, 0x0008, 0x0a00\n"
        ".hword 0x1010, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0010, 0x1584\n"
        ".hword 0x0003, 0x0a00, 0x000a, 0xaa00\n"
        ".hword 0x0000, 0xe350, 0x000a, 0xca00\n"
        ".hword 0x0010, 0xe584, 0x0064, 0xe5d4\n"
        ".hword 0x7001, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x001e, 0x0a00, 0x0070, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0007, 0x1a00\n"
        ".hword 0x0003, 0xea00, 0x0000, 0xe350\n"
        ".hword 0xfff4, 0xcaff, 0x0000, 0xe3a0\n"
        ".hword 0xfff2, 0xeaff, 0x022c, 0xe59f\n"
        ".hword 0x6559, 0xeb03, 0x7070, 0xe5c4\n"
        ".hword 0x006c, 0xe594, 0x1220, 0xe59f\n"
        ".hword 0x0001, 0xe280, 0x2091, 0xe0c1\n"
        ".hword 0x2241, 0xe1a0, 0x1fc1, 0xe042\n"
        ".hword 0x2210, 0xe59f, 0x1201, 0xe041\n"
        ".hword 0x1101, 0xe081, 0x0081, 0xe080\n"
        ".hword 0x006c, 0xe584, 0x0068, 0xe594\n"
        ".hword 0x0001, 0xe280, 0x1000, 0xe1a0\n"
        ".hword 0x6092, 0xe0e1, 0x2241, 0xe1a0\n"
        ".hword 0x1fc1, 0xe042, 0x1201, 0xe041\n"
        ".hword 0x0081, 0xe080, 0x0068, 0xe584\n"
        ".hword 0x0a07, 0xed94, 0x0a48, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0006, 0x0a00\n"
        ".hword 0x0a73, 0xeddf, 0x0a20, 0xee20\n"
        ".hword 0x0a07, 0xed84, 0x0ac0, 0xeef0\n"
        ".hword 0x0a90, 0xee10, 0x05fe, 0xe350\n"
        ".hword 0x8a07, 0xbd84, 0x0a0a, 0xed94\n"
        ".hword 0x0a48, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x0032, 0x0a00, 0x0064, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x000f, 0x0a00\n"
        ".hword 0x0ac8, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x0006, 0xda00, 0x0a09, 0xedd4\n"
        ".hword 0x1a62, 0xed9f, 0x1a01, 0xee20\n"
        ".hword 0x0a80, 0xee30, 0x0a09, 0xed84\n"
        ".hword 0x1a0a, 0xed84, 0x0009, 0xea00\n"
        ".hword 0x0071, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x1a00, 0x0168, 0xe59f\n"
        ".hword 0x7071, 0xe5c4, 0x6522, 0xeb03\n"
        ".hword 0x0024, 0xe284, 0x0a02, 0xec90\n"
        ".hword 0x0a20, 0xee30, 0x0a09, 0xed84\n"
        ".hword 0x0ac8, 0xeeb4, 0x8a53, 0xeddf\n"
        ".hword 0xfa10, 0xeef1, 0x000a, 0x2a00\n"
        ".hword 0x0030, 0xe5d4, 0x8a09, 0xed84\n"
        ".hword 0x8a0a, 0xed84, 0x0000, 0xe350\n"
        ".hword 0x0009, 0x0a00, 0x1000, 0xe3a0\n"
        ".hword 0x0005, 0xe1a0, 0x920f, 0xeb03\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0003, 0xea00, 0x0a10, 0xee10\n"
        ".hword 0x05fe, 0xe350, 0x8a09, 0xcdc4\n"
        ".hword 0x8a0a, 0xcd84, 0xf000, 0xe320\n"
        ".hword 0x8862, 0xeb03, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0003, 0x0a00\n"
        ".hword 0x62fc, 0xeb03, 0x0000, 0xe350\n"
        ".hword 0x8a09, 0x0dc4, 0x8a0a, 0x0d84\n"
        ".hword 0x0a0b, 0xed94, 0x0a48, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0076, 0x0a00\n"
        ".hword 0x0a35, 0xeddf, 0x0a60, 0xee30\n"
        ".hword 0x0a0b, 0xed84, 0x0ac8, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0070, 0x8a00\n"
        ".hword 0x1044, 0xe594, 0x8a0b, 0xed84\n"
        ".hword 0x0000, 0xe351, 0x006c, 0xba00\n"
        ".hword 0x003c, 0xe594, 0x3b4c, 0xeb03\n"
        ".hword 0x0000, 0xe3e0, 0x0044, 0xe584\n"
        ".hword 0x0067, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x8846, 0xeb03, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0062, 0x1a00\n"
        ".hword 0x004c, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0005, 0x0a00, 0x1001, 0xe3a0\n"
        ".hword 0xd141, 0xeb02, 0x1002, 0xe3a0\n"
        ".hword 0x100c, 0xe5a4, 0x003c, 0xe584\n"
        ".hword 0x0059, 0xea00, 0x5064, 0xe59f\n"
        ".hword 0x103c, 0xe284, 0x3001, 0xe3a0\n"
        ".hword 0x0006, 0xe891, 0x0000, 0xe595\n"
        ".hword 0x3b72, 0xeb03, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0012, 0x0a00\n"
        ".hword 0x103c, 0xe284, 0x0000, 0xe595\n"
        ".hword 0x0006, 0xe891, 0x3801, 0xe3a0\n"
        ".hword 0x3b40, 0xeb03, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x000c, 0xea00\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x4000\n"
        ".hword 0x0171, 0x0100, 0x81b5, 0x1b4e\n"
        ".hword 0x8889, 0x8888, 0x3333, 0x3f33\n"
        ".hword 0x1eb8, 0x3f45, 0x0172, 0x0100\n"
        ".hword 0x0000, 0x3f80, 0xfbe7, 0x3e29\n"
        ".hword 0x3158, 0x0043, 0x03dc, 0xe1c4\n"
        ".hword 0x9700, 0xeb03, 0x0064, 0xe5d4\n"
        ".hword 0x600c, 0xe584, 0x0000, 0xe350\n"
        ".hword 0x1000, 0x13a0, 0x0032, 0x13a0\n"
        ".hword 0x96fa, 0x1b03, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0032, 0xea00\n"
        ".hword 0x0048, 0xe594, 0xd507, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x002d, 0x0a00, 0x2048, 0xe594\n"
        ".hword 0x0a04, 0xed94, 0x0a2d, 0xeddf\n"
        ".hword 0x30b8, 0xe59f, 0x0010, 0xe592\n"
        ".hword 0x1ac0, 0xeef8, 0x1a2a, 0xed9f\n"
        ".hword 0x11f2, 0xe1d0, 0x1a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x0ac0, 0xee30\n"
        ".hword 0x0a80, 0xee31, 0x0ac0, 0xeebd\n"
        ".hword 0x0a04, 0xed84, 0x11f4, 0xe1d0\n"
        ".hword 0x0a00, 0xedd3, 0x01f6, 0xe1d0\n"
        ".hword 0x1a10, 0xee00, 0x1a60, 0xeef1\n"
        ".hword 0x0a90, 0xee00, 0x1007, 0xe3a0\n"
        ".hword 0x0002, 0xe1a0, 0x0ac0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeef8, 0x0ac0, 0xee31\n"
        ".hword 0x0a20, 0xee30, 0x0a01, 0xee30\n"
        ".hword 0x0ac0, 0xeebd, 0x0a05, 0xed84\n"
        ".hword 0xd0b5, 0xeb02, 0x0003, 0xe3a0\n"
        ".hword 0x000c, 0xe584, 0x000c, 0xea00\n"
        ".hword 0x0048, 0xe594, 0xd4c2, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0007, 0x0a00, 0x1004, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x600c, 0xe584\n"
        ".hword 0xdc1b, 0xeb02, 0x0100, 0xe1a0\n"
        ".hword 0x0a10, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0a16, 0xed84, 0x0000, 0xe3a0\n"
        ".hword 0x8b02, 0xecbd, 0x81f0, 0xe8bd\n"
        ".hword 0x0000, 0x4348, 0x0000, 0x4343\n"
        ".hword 0xf7c4, 0x003f\n"
    );
};

// DECOMP_FUNC(0x001a090c, 1136)
extern "C" __attribute__((naked)) void engine_func_001a090c() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x03ec, 0xe59f\n"
        ".hword 0x8b08, 0xed2d, 0x5004, 0xe590\n"
        ".hword 0x0000, 0xe355, 0x0000, 0x03a0\n"
        ".hword 0x0112, 0x0a00, 0x1008, 0xe595\n"
        ".hword 0x1af5, 0xed9f, 0x0af5, 0xed9f\n"
        ".hword 0x8af5, 0xeddf, 0x0006, 0xe351\n"
        ".hword 0x0001, 0xe3a0, 0x7000, 0xe3a0\n"
        ".hword 0xf101, 0x379f, 0x0030, 0xea00\n"
        ".hword 0x0a10, 0x001a, 0x0964, 0x001a\n"
        ".hword 0x098c, 0x001a, 0x0a10, 0x001a\n"
        ".hword 0x09b4, 0x001a, 0x09e4, 0x001a\n"
        ".hword 0x0a05, 0xedd5, 0x0a90, 0xee10\n"
        ".hword 0x0ae0, 0xeef8, 0x0008, 0xe350\n"
        ".hword 0x0003, 0xa3a0, 0x0ac1, 0xee00\n"
        ".hword 0x0a04, 0xed85, 0x8a04, 0xadc5\n"
        ".hword 0x0021, 0xba00, 0x001f, 0xea00\n"
        ".hword 0x0a05, 0xedd5, 0x0a90, 0xee10\n"
        ".hword 0x0ae0, 0xeef8, 0x0008, 0xe350\n"
        ".hword 0x0a81, 0xee60, 0x0a04, 0xedc5\n"
        ".hword 0x0a04, 0xad85, 0x7008, 0xa585\n"
        ".hword 0x0017, 0xba00, 0x0009, 0xea00\n"
        ".hword 0x0a05, 0xedd5, 0x1a90, 0xee10\n"
        ".hword 0x0ae0, 0xeef8, 0x0008, 0xe351\n"
        ".hword 0x0a81, 0xee60, 0x0a04, 0xedc5\n"
        ".hword 0x000f, 0xba00, 0x1008, 0xe285\n"
        ".hword 0x0081, 0xe881, 0x0a04, 0xed85\n"
        ".hword 0x7014, 0xe585, 0x000a, 0xea00\n"
        ".hword 0x0a05, 0xedd5, 0x1a90, 0xee10\n"
        ".hword 0x0ae0, 0xeef8, 0x0008, 0xe351\n"
        ".hword 0x0a81, 0xee60, 0x0a04, 0xedc5\n"
        ".hword 0x0003, 0xba00, 0x000c, 0xe585\n"
        ".hword 0x0a04, 0xed85, 0x7014, 0xe585\n"
        ".hword 0x0008, 0xe585, 0x82fc, 0xe59f\n"
        ".hword 0x8abf, 0xed9f, 0x9abf, 0xeddf\n"
        ".hword 0x9abf, 0xed9f, 0x6000, 0xe3a0\n"
        ".hword 0x99de, 0xe248, 0x0106, 0xe086\n"
        ".hword 0x4100, 0xe085, 0x0a06, 0xed94\n"
        ".hword 0x0a08, 0xedd4, 0x1a0a, 0xed94\n"
        ".hword 0x1a07, 0xedd4, 0x2a09, 0xed94\n"
        ".hword 0x0a81, 0xee00, 0x1a01, 0xee42\n"
        ".hword 0x0a06, 0xed84, 0x0ae8, 0xeeb4\n"
        ".hword 0x1a07, 0xedc4, 0xfa10, 0xeef1\n"
        ".hword 0x0009, 0x8a00, 0x0a60, 0xeeb1\n"
        ".hword 0x8a06, 0xedc4, 0x0014, 0xe3a0\n"
        ".hword 0x0a08, 0xed84, 0x8055, 0xeb04\n"
        ".hword 0x0014, 0xe280, 0x0a10, 0xee00\n"
        ".hword 0x0a40, 0xeeb8, 0x0a09, 0xee20\n"
        ".hword 0x0a0a, 0xed84, 0x0018, 0xe594\n"
        ".hword 0x0008, 0xe150, 0x000a, 0xba00\n"
        ".hword 0x0a08, 0xed94, 0x8a06, 0xed84\n"
        ".hword 0x0014, 0xe3a0, 0x0a40, 0xeeb1\n"
        ".hword 0x0a08, 0xed84, 0x8047, 0xeb04\n"
        ".hword 0x0014, 0xe280, 0x0a10, 0xee00\n"
        ".hword 0x0a40, 0xeeb8, 0x0a09, 0xee20\n"
        ".hword 0x0a0a, 0xed84, 0x0a07, 0xed94\n"
        ".hword 0x0ae8, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x000a, 0x8a00, 0x0a09, 0xed94\n"
        ".hword 0x8a07, 0xedc4, 0x0014, 0xe3a0\n"
        ".hword 0x0a40, 0xeeb1, 0x0a09, 0xed84\n"
        ".hword 0x8038, 0xeb04, 0x0014, 0xe280\n"
        ".hword 0x0a10, 0xee00, 0x0a40, 0xeeb8\n"
        ".hword 0x0a09, 0xee20, 0x0a0a, 0xed84\n"
        ".hword 0x001c, 0xe594, 0x0009, 0xe150\n"
        ".hword 0x000a, 0xba00, 0x0a09, 0xed94\n"
        ".hword 0x9a07, 0xedc4, 0x0014, 0xe3a0\n"
        ".hword 0x0a40, 0xeeb1, 0x0a09, 0xed84\n"
        ".hword 0x802a, 0xeb04, 0x0014, 0xe280\n"
        ".hword 0x0a10, 0xee00, 0x0a40, 0xeeb8\n"
        ".hword 0x0a09, 0xee20, 0x0a0a, 0xed84\n"
        ".hword 0x6001, 0xe286, 0x0005, 0xe356\n"
        ".hword 0xffb9, 0xbaff, 0x91dc, 0xe59f\n"
        ".hword 0xa1e8, 0xe59f, 0xaa76, 0xeddf\n"
        ".hword 0xba76, 0xed9f, 0x9a76, 0xeddf\n"
        ".hword 0xaa77, 0xed9f, 0x6000, 0xe3a0\n"
        ".hword 0x80f0, 0xe3a0, 0x0106, 0xe086\n"
        ".hword 0x4100, 0xe085, 0x007c, 0xe284\n"
        ".hword 0x0a03, 0xec90, 0x08fc, 0xe1d4\n"
        ".hword 0x0a81, 0xee00, 0x0a10, 0xee01\n"
        ".hword 0x1ac1, 0xeeb8, 0x0a1f, 0xed84\n"
        ".hword 0x0ac1, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x001c, 0x8a00, 0x0a10, 0xee00\n"
        ".hword 0x0a60, 0xeef1, 0x107c, 0xe284\n"
        ".hword 0x0014, 0xe3a0, 0x0ac0, 0xeeb8\n"
        ".hword 0x0a02, 0xec81, 0x8007, 0xeb04\n"
        ".hword 0x0014, 0xe280, 0x0a10, 0xee00\n"
        ".hword 0x78bc, 0xe1c4, 0x88be, 0xe1c4\n"
        ".hword 0x0002, 0xe3a0, 0x0a40, 0xeeb8\n"
        ".hword 0x0a09, 0xee20, 0x0a21, 0xed84\n"
        ".hword 0x7ffe, 0xeb04, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0009, 0x1a00\n"
        ".hword 0x001e, 0xe3a0, 0x7ff9, 0xeb04\n"
        ".hword 0x18bc, 0xe1d4, 0x0000, 0xe041\n"
        ".hword 0x08bc, 0xe1c4, 0x001e, 0xe3a0\n"
        ".hword 0x7ff4, 0xeb04, 0x18be, 0xe1d4\n"
        ".hword 0x0001, 0xe080, 0x08be, 0xe1c4\n"
        ".hword 0x08fe, 0xe1d4, 0x0a1f, 0xedd4\n"
        ".hword 0x0a10, 0xee00, 0x0ac0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x001d, 0x8a00, 0x0a10, 0xee00\n"
        ".hword 0x0a20, 0xedd4, 0x107c, 0xe284\n"
        ".hword 0x0014, 0xe3a0, 0x0a60, 0xeef1\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a02, 0xec81\n"
        ".hword 0x7fe2, 0xeb04, 0x0014, 0xe280\n"
        ".hword 0x0a10, 0xee00, 0x78bc, 0xe1c4\n"
        ".hword 0x88be, 0xe1c4, 0x0002, 0xe3a0\n"
        ".hword 0x0a40, 0xeeb8, 0x0a09, 0xee20\n"
        ".hword 0x0a21, 0xed84, 0x7fd9, 0xeb04\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0009, 0x1a00, 0x001e, 0xe3a0\n"
        ".hword 0x7fd4, 0xeb04, 0x18bc, 0xe1d4\n"
        ".hword 0x0000, 0xe041, 0x08bc, 0xe1c4\n"
        ".hword 0x001e, 0xe3a0, 0x7fcf, 0xeb04\n"
        ".hword 0x18be, 0xe1d4, 0x0001, 0xe080\n"
        ".hword 0x08be, 0xe1c4, 0x0000, 0xe356\n"
        ".hword 0x0001, 0x1356, 0x0029, 0x1a00\n"
        ".hword 0x0004, 0xe595, 0x1007, 0xe1a0\n"
        ".hword 0x0a22, 0xed94, 0x2000, 0xe1a0\n"
        ".hword 0x1099, 0xe0e2, 0x13c2, 0xe1a0\n"
        ".hword 0x1fc2, 0xe041, 0x1201, 0xe041\n"
        ".hword 0x1181, 0xe081, 0x0001, 0xe080\n"
        ".hword 0x002d, 0xe350, 0x8a6a, 0xbe30\n"
        ".hword 0x0005, 0xba00, 0x004b, 0xe350\n"
        ".hword 0x8a0b, 0xbe30, 0x0002, 0xba00\n"
        ".hword 0x0073, 0xe350, 0x8a29, 0xbe30\n"
        ".hword 0x8a69, 0xae30, 0x8ae8, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x8a68, 0x3eb0\n"
        ".hword 0x0011, 0x3a00, 0x000d, 0xea00\n"
        ".hword 0xdc20, 0x0043, 0x0000, 0x3e00\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0x0000\n"
        ".hword 0x8000, 0x4398, 0x8000, 0x4398\n"
        ".hword 0x0000, 0x4361, 0xcccd, 0x3dcc\n"
        ".hword 0xd649, 0xf2b9, 0xa3d7, 0x4010\n"
        ".hword 0x999a, 0x3fd9, 0x3333, 0x4023\n"
        ".hword 0x0000, 0x437f, 0x0000, 0x437f\n"
        ".hword 0x0a10, 0xee18, 0x000a, 0xe150\n"
        ".hword 0x8a4a, 0xceb0, 0x8a22, 0xed84\n"
        ".hword 0x6001, 0xe286, 0x0005, 0xe356\n"
        ".hword 0xff81, 0xbaff, 0x0004, 0xe595\n"
        ".hword 0x1014, 0xe595, 0x0001, 0xe280\n"
        ".hword 0x0004, 0xe5a5, 0x1001, 0xe281\n"
        ".hword 0x0000, 0xe3a0, 0x1010, 0xe585\n"
        ".hword 0x8b08, 0xecbd, 0x87f0, 0xe8bd\n"
    );
};

// End of Batch 46 A.
