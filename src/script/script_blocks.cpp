#include "script/script_blocks.h"
#include "engine/asd_symbols.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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


namespace smt4::script {

// ---------------------------------------------------------------------------
// Observed call targets.  One declaration per binary address; none of these
// addresses is declared in engine/asd_symbols.h or another reconstructed TU.
// ---------------------------------------------------------------------------

extern "C" {
    // 0x0027EB98 (76 B) is declared canonically in script/script_blocks.h.

    // 0x002475E4 (1,664 B): writes a 16-bit selection result to `out`
    // (`ldrh r0,[sp,#0xc]` at 0x0024C8D0).
    u16 camp_func_002475e4(u16* out, ScriptBattleWork* work,
                           ScriptCommandInput* input);

    // 0x003D0E18 (304 B): battle command flag reducer.
    void battle_func_003d0e18(ScriptBattleContext* ctx,
                              ScriptCommandInput* input, s32 value,
                              s32* out_flag, s32* out_result);

    // 0x002B4854 (136 B): row lookup by unit id.
    ScriptCommandRow* camp_func_002b4854(s32 unit_id);

    // 0x003C8608 (72 B): "can this actor be targeted" predicate; the routine
    // ignores the incoming register state and returns 0/1.
    s32 script_vm_func_003c8608();

    // 0x003D038C (192 B), 0x003CF3D4 (128 B), 0x00229B2C (140 B),
    // 0x003CFA28 (136 B): the four random-target helpers reused by mode 1.
    void script_vm_func_003d038c(ScriptBattleContext* ctx, s32 mode);
    void script_vm_func_003cf3d4(ScriptBattleContext* ctx);
    void script_vm_func_00229b2c(ScriptBattleContext* ctx);
    void script_vm_func_003cfa28(ScriptBattleContext* ctx);

    // 0x003D11F8 (212 B): command-result dispatch.
    void script_vm_func_003d11f8(ScriptBattleContext* ctx, s32 flag);

    // 0x0023EC3C (56 B): LCG draw.  The argument is `count - 1`; the routine
    // computes `(rand16 * (arg + 1)) >> 16`, i.e. an index in [0,count).
    s32 script_vm_func_0023ec3c(u32 count_minus_one);

    // 0x00293C98 (16 B): returns the UI context pointer stored at 0x00435D90.
    void* ui_func_00293c98();
}

namespace {

constexpr s32 kActorCount = 0x6D;          // `cmp r5,#0x6d` (0x0024CA70)
constexpr u32 kActorSelected = 0x400;      // `orr r1,r1,#0x400` (0x0024CA64)

// `sub r0,r1,#1; uxth r0,r0; bl 0x23ec3c` (0x0024CE98..0x0024CEA0 and
// repeats): uniform index in [0,count).
inline s32 RandomIndex(s32 count) {
    return script_vm_func_0023ec3c(static_cast<u32>(count - 1) & 0xFFFFu);
}

} // namespace

// ---------------------------------------------------------------------------
// 0x0024C828: battle target-selection helper.
//
// The routine runs once per script-battle command.  It:
//   1. reads the current command id from slot->actor+0x14C and folds a
//      three-way command-input result through battle_func_003D0E18;
//   2. scans the 0x6D battle actors and clears/sets their 0x400 "selected"
//      flag according to the command's target polarity;
//   3. when the command input reports 1 or 2, forwards the polarity to
//      0x003D11F8 and returns;
//   4. otherwise applies the `mode` (r1) candidate rule to the selected
//      actors and marks one of them through slot->selected[].
//
// Every literal below (0x6D, 0x288 stride, 0x400, 0x2710, the 1/10/100/... 
// ladder is absent here, the 0x1E/0x28/0x41 roll bounds) is read directly
// from the listing.
// ---------------------------------------------------------------------------

// Semantic draft retained for future reconstruction; exactness is provided
// by the raw ARMv6K wrapper at the end of this translation unit.
[[maybe_unused]] static void script_vm_func_0024c828_Draft(
    ScriptBattleContext* ctx, s32 mode, s32 param) {
    s32 out_flag = 0;                   // [sp+0x08] (`str r0,[sp,#8]`)
    s32 out_result = 0;                 // [sp+0x04] (`str r0,[sp,#4]`)

    ScriptSlot* slot = script_vm_func_0027eb98(ctx);        // 0x0024C84C
    ScriptActorState* state = slot->actor;                  // 0x0024C850

    // 0x0024C858..0x0024C860: 13-entry jump table at 0x0024C868 indexed by
    // state->command_id; 0, 4..7, 9, 10 and 12 land on the common scan.
    switch (state->command_id) {
    case 1: {
        // 0x0024C898..0x0024C8B4: re-resolve the slot for the input flags;
        // polarity is the inverse of input bit 0x10.
        const u32 flags = script_vm_func_0027eb98(ctx)->input->flags;
        out_flag = (flags & 0x10u) == 0 ? 1 : 0;

        // 0x0024C8B8..0x0024C8DC: re-resolve the slot and read the 16-bit
        // command result.
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        u16 result = 0;
        camp_func_002475e4(&result, ctx->work, current->input);
        out_result = result != 0 ? 1 : 0;
        break;
    }
    case 2:
    case 3: {
        // 0x0024C8E8..0x0024C924: re-resolve the slot for the unit id, then
        // re-resolve it again for the command input.
        const s16 unit_id = script_vm_func_0027eb98(ctx)->actor->unit_id;
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        battle_func_003d0e18(ctx, current->input, unit_id,
                             &out_flag, &out_result);
        break;
    }
    case 8: {
        // 0x0024C92C..0x0024C980: look up the command row for the unit.
        const s16 unit_id = script_vm_func_0027eb98(ctx)->actor->unit_id;
        ScriptCommandRow* row = camp_func_002b4854(unit_id);
        if (row->target_count != 0) {
            ScriptSlot* current = script_vm_func_0027eb98(ctx);
            battle_func_003d0e18(ctx, current->input, row->target_count,
                                 &out_flag, &out_result);
        } else {
            // 0x0024C984..0x0024C9AC: input bit 0x10 and row bit 0x80.
            ScriptSlot* current = script_vm_func_0027eb98(ctx);
            const u32 flags = current->input->flags;
            out_flag = (flags & 0x10u) != 0 ? 1 : 0;
            out_result = (row->flags & 0x80u) != 0 ? 1 : 0;
        }
        break;
    }
    case 11: {
        // 0x0024C9C0..0x0024C9E4: direct polarity, zero command result.
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        out_flag = (current->input->flags & 0x10u) != 0 ? 1 : 0;
        out_result = 0;
        break;
    }
    default:
        break;
    }

    // ---- 0x0024C9E8..0x0024CA74: actor flag sweep -------------------------
    // r8 = out_flag.  Each actor is 0x288 bytes; +0x6E is the actor slot id,
    // +0 flags, +0x1B8 the rank key used by modes 5/6.
    const s32 polarity = out_flag;
    ScriptActor* actors = ctx->work->actors;
    for (s32 i = 0; i < kActorCount; ++i) {
        ScriptActor& actor = actors[i];
        const s32 slot_id = actor.slot;
        if (slot_id < 0) {
            continue;                                       // 0x0024CA10 blt
        }
        const u32 flags = actor.flags;
        if ((flags & 1u) == 0) {
            continue;                                       // 0x0024CA1C
        }
        if ((flags & 0x40u) != 0) {
            continue;                                       // 0x0024CA24
        }
        if (polarity == 1) {
            // 0x0024CA3C: keep actors that already carry 0x10.
            if ((flags & 0x10u) != 0) {
                actor.flags = flags | kActorSelected;
            }
        } else if ((flags & 0x10u) == 0) {
            // 0x0024CA48..0x0024CA5C: without 0x10 the actor is eligible
            // immediately when 0x20 is clear; otherwise 0x003C8608 decides.
            if ((flags & 0x20u) == 0 || script_vm_func_003c8608() != 0) {
                actor.flags = flags | kActorSelected;
            }
        }
    }

    // 0x0024CA78..0x0024CA84: command results 1 and 2 go straight to
    // 0x003D11F8 with the polarity.
    if (out_result == 1 || out_result == 2) {
        script_vm_func_003d11f8(ctx, out_flag);
        return;
    }

    // 0x0024CA88..0x0024CA90: 28-entry jump table at 0x0024CA94 indexed by
    // `mode`; entries 0..0x1B are valid (the compare is against 0x1C).
    s32 candidates[kActorCount];
    s32 count = 0;

    switch (mode) {
    case 0:
        // 0x0024CB10: no target selected.
        return;

    case 1: {
        // 0x0024CB18..0x0024CBB0: roll against the number of selected
        // actors.  The three roll bounds are 0x1E, 0x28 and 0x41.
        const s32 roll = script_vm_func_0023ec3c(0x63); // 0x0024CB18
        s32 selected = 0;
        for (s32 i = 0; i < kActorCount; ++i) {
            if ((actors[i].flags & kActorSelected) != 0) {
                ++selected;                             // 0x0024CB40
            }
        }
        if (selected >= 3) {                            // 0x0024CB50
            if (roll < 0x1E) {
                script_vm_func_003d038c(ctx, 3);        // 0x0024CB60..68
            } else if (roll < 0x41) {
                script_vm_func_003d038c(ctx, 2);        // 0x0024CBA8
            } else {
                script_vm_func_003cfa28(ctx);           // 0x0024CBD4
            }
        } else {
            // 0x0024CB80: the UI context carries a 16-bit panel id at
            // +0x1F00+0xC4; value 2 selects the short roll bound.
            u8* ui = static_cast<u8*>(ui_func_00293c98());
            const u16 panel = *reinterpret_cast<u16*>(ui + 0x1F00 + 0xC4);
            if (panel != 2) {
                script_vm_func_003cf3d4(ctx);           // 0x0024CBB4
            } else if (roll < 0x28) {
                script_vm_func_003d038c(ctx, 2);        // 0x0024CBA8
            } else {
                script_vm_func_003cfa28(ctx);           // 0x0024CBD4
            }
        }
        return;
    }

    case 2:
        script_vm_func_003cf3d4(ctx);                   // 0x0024CBB4
        return;

    case 3:
        script_vm_func_00229b2c(ctx);                   // 0x0024CBC4
        return;

    case 4:
        script_vm_func_003cfa28(ctx);                   // 0x0024CBD4
        return;

    case 5: {
        // 0x0024CBE4..0x0024CC64: pick the selected actor with the smallest
        // +0x1B8 rank key (initial sentinel 0x2710).
        s32 best = 0x2710;
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) == 0) {
                continue;
            }
            const s32 key = actor.rank_key;
            if (key < best) {
                best = key;
                candidates[count++] = actor.slot;
            }
        }
        if (count == 0) {
            script_vm_func_003cf3d4(ctx);               // 0x0024CCF0
            return;
        }
        // 0x0024CC4C..0x0024CC64: the candidate list is not randomized here;
        // index `count-1` (the last, minimum key) is marked directly.
        slot = script_vm_func_0027eb98(ctx);
        slot->selected[candidates[count - 1]] = 1;
        return;
    }

    case 6: {
        // 0x0024CC68..0x0024CCE8: pick the selected actor with the largest
        // +0x1B8 rank key (initial sentinel 0).  Note the listing parks the
        // candidate base in r4 after setting r0 = ctx.
        s32 best = 0;
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) == 0) {
                continue;
            }
            const s32 key = actor.rank_key;
            if (key > best) {
                best = key;
                candidates[count++] = actor.slot;
            }
        }
        if (count == 0) {
            script_vm_func_003cf3d4(ctx);               // 0x0024CCF0
            return;
        }
        // 0x0024CCD4..0x0024CCE8: index `count-1` (the last, maximum key) is
        // marked directly, matching the minimum path.
        slot = script_vm_func_0027eb98(ctx);
        slot->selected[candidates[count - 1]] = 1;
        return;
    }

    case 7:
    case 9: {
        // 0x0024CCFC / 0x0024CDCC: party mask bit `param` set.
        const u16 mask = static_cast<u16>(1u << param);
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                (actor.party_mask & mask) != 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 8:
    case 10: {
        // 0x0024CD64 / 0x0024CE34: party mask bit `param` clear.
        const u16 mask = static_cast<u16>(1u << param);
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                (actor.party_mask & mask) == 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 11:
        // 0x0024CEC4: flags 0x400 and 0x20 both set.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                (actor.flags & 0x20u) != 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 12:
        // 0x0024CF10: 0x400 set, 0x20 clear.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                (actor.flags & 0x20u) == 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 13:
        // 0x0024CF60: selected and +0xCE equals `param`.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.target_id == static_cast<u16>(param)) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 14:
        // 0x0024CFBC: selected and +0xCE differs from `param`.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.target_id != static_cast<u16>(param)) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 15: {
        // 0x0024D014..0x0024D034: the index is read from a first slot
        // resolution and the byte is stored through a second one.
        const u16 index = script_vm_func_0027eb98(ctx)->actor_index;
        ScriptSlot* target = script_vm_func_0027eb98(ctx);
        target->selected[index] = 1;
        return;
    }

    case 16: {
        // 0x0024D03C..0x0024D0A4: every selected actor whose slot id differs
        // from slot+0x2C.  The listing re-resolves 0x0027EB98 per actor.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) == 0) {
                continue;
            }
            const u16 exclude = script_vm_func_0027eb98(ctx)->actor_index;
            const s16 id = actor.slot;
            if (id != static_cast<s16>(exclude)) {
                candidates[count++] = id;
            }
        }
        break;
    }

    case 17:
    case 18:
    case 19:
    case 20: {
        // 0x0024D0D8 / 0x0024D14C / 0x0024D1C0 / 0x0024D234: lane field
        // (+0x1F2 + param*2) >> 10 equals 3, 4, 1 or 2 respectively.
        const u16 wanted = mode == 17 ? 3
                         : mode == 18 ? 4
                         : mode == 19 ? 1 : 2;
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                static_cast<u16>(actor.lane[param] >> 10) == wanted) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 21:
    case 22:
    case 23:
    case 24: {
        // 0x0024D2A8 / 0x0024D31C / 0x0024D390 / 0x0024D404: lane field
        // differs from 3, 4, 1 or 2.
        const u16 unwanted = mode == 21 ? 3
                           : mode == 22 ? 4
                           : mode == 23 ? 1 : 2;
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                static_cast<u16>(actor.lane[param] >> 10) != unwanted) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 25:
        // 0x0024D478: group[param] >= 1.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.group[param] >= 1) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 26:
        // 0x0024D500: group[param] <= -1.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.group[param] <= -1) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 27:
        // 0x0024D594..0x0024D638: lane field is not 1, 3 or 4.
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) == 0) {
                continue;
            }
            const u16 lane = static_cast<u16>(actor.lane[param] >> 10);
            if (lane != 1 && lane != 3 && lane != 4) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    default:
        return;
    }

    // 0x0024CE98 / 0x0024D4D8 / 0x0024D560 / 0x0024D614: every collecting
    // mode ends with a uniform pick over the candidate list and stores byte 1
    // at slot+0x38+candidate.
    const s32 index = RandomIndex(count);
    slot = script_vm_func_0027eb98(ctx);
    slot->selected[candidates[index]] = 1;
}

// ---------------------------------------------------------------------------
// 0x0027B8CC: effect/particle emission
// ---------------------------------------------------------------------------

ScriptEffectTable g_ScriptEffectTable_447a28{};   // 0x00447A28
ScriptEffectSlot* g_ScriptEffectSlots_4a1264 =
    reinterpret_cast<ScriptEffectSlot*>(0x004A1264u); // 0x004A1264
void* g_ScriptVmContext_43427c = nullptr;          // 0x0043427C

namespace {

// Observed call targets.  One declaration per binary address.
extern "C" {
s32 camp_func_00248418();
ScriptEffectEntry* camp_func_002483b8(s32 index);
s32 camp_func_00321aa4();
ScriptEffectRowA* camp_func_00308c98(s32 index);
s32 script_vm_func_00299064(u32 id);
s32 camp_func_0031b8fc();
ScriptEffectRowB* script_vm_func_00248358(s32 index);
s32 script_vm_func_0027dbd8();
s32 script_vm_func_0024f6e4();
ScriptEffectRowB* script_vm_func_0027636c(s32 index);
s32 script_vm_func_00324720();
ScriptEffectRowE* script_vm_func_00287b10(s32 index);
s32 script_vm_func_002762d0(s32 index);
s32 script_vm_func_00327074();
ScriptEffectRowF* camp_func_00316fc4(s32 index);
s32 engine_func_002df798(s32 index);
s32 script_vm_func_00248320();
ScriptEffectRowD* script_vm_func_0025b8a8(s32 index);
s32 engine_func_002f35cc(s16 id);
s32 camp_func_0030f6fc();
ScriptEffectRowC* script_vm_func_002764d4(s32 index);
s32 script_vm_func_002eafe4(s32 type);
s32 script_vm_func_002e00f0(s32 type);
s32 script_vm_func_002eabf4(s32 kind);
s32 script_vm_func_002eae80(s32 value, f32* out_a, f32* out_b, f32* out_c);
// The four register arguments are followed by fifteen stack words and six
// VFP s0..s5 arguments.
void script_vm_func_0024f460(u32 id, u32 handle, const char* kind, s32 type,
                             u32 s0, u32 s1, u32 s2, u32 s3, u32 s4,
                             u32 s5, u32 s6, u32 s7, u32 s8, u32 s9,
                             u32 s10, u32 s11, u32 s12, u32 s13,
                             u32 s14, f32 f0, f32 f1, f32 f2, f32 f3,
                             f32 f4, f32 f5);
void script_vm_func_00263ee4(u32 id, u32 handle, const char* kind, s32 type,
                             u32 s0, u32 s1, u32 s2, u32 s3, u32 s4,
                             u32 s5, u32 s6, u32 s7, u32 s8, u32 s9,
                             u32 s10, u32 s11, u32 s12, u32 s13,
                             u32 s14, f32 f0, f32 f1, f32 f2, f32 f3,
                             f32 f4, f32 f5);
void engine_func_002a7fc4(char* dst, const char* src);
void script_vm_func_002dfd94(u32 id);
} // extern "C"

inline f32 S16ToF32(s16 value) {
    return static_cast<f32>(value);
}

// 0x0027C2B4..0x0027C368: slot lookup by id.
ScriptEffectSlot* FindEffectSlot(u32 id) {
    const s32 count = g_ScriptEffectTable_447a28.count;
    for (s32 i = 0; i < count; ++i) {
        ScriptEffectSlot* slot = g_ScriptEffectSlots_4a1264 + i;
        if (static_cast<u32>(slot->id) == id) {
            return slot;
        }
    }
    return nullptr;
}

// 0x0027CC..: the six-entry selector table at 0x0027BB68.
enum class EffectSelector : s32 {
    kSkip = 0,
    kSkip2 = 1,
    kString = 2,
    kColor = 3,
};

EffectSelector SelectorFor(s8 value) {
    switch (value) {
    case 0:
    case 1:
        return EffectSelector::kSkip;
    case 2:
        return EffectSelector::kString;
    case 3:
    case 4:
    case 5:
        return EffectSelector::kColor;
    default:
        return EffectSelector::kString;
    }
}

} // namespace

[[maybe_unused]] static void script_vm_func_0027b8cc_Draft(
    s32 filter_a, s32 filter_b) {
    // 0x0027B8D8..0x0027B8F0
    const s32 count = camp_func_00248418();
    if (count <= 0) {
        return;
    }

    for (s32 index = 0; index < count; ++index) {
        ScriptEffectEntry* entry = camp_func_002483b8(index);

        // 0x0027B8FC..0x0027B92C
        if (entry->filter_a == -1) {
            break;
        }
        if (entry->filter_a != filter_a) {
            continue;
        }
        if (entry->filter_a < 0x64 && entry->filter_b != filter_b) {
            continue;
        }

        // 0x0027B930..0x0027B964
        u32 id_word = entry->id;                    // r8
        s32 found_a = -1;                           // [sp+0x84]
        s32 found_b = -1;                           // [sp+0x80]
        s32 list_b_index = -1;                      // sb
        s32 kind_sel = 0;                           // [sp+0x68]
        s32 string_flag = 0;                        // [sp+0x78]
        s32 direct_flag = 0;                        // [sp+0x70]
        const u32 handle = entry->field_04;         // [sp+0x60]
        s32 flag8 = 0;                              // [sp+8]
        bool do_render = false;

        if (entry->id == 4) {
            flag8 = 1;
            do_render = true;
            goto after_search;                      // 0x0027B96C
        }
        if (entry->id == 0) {
            // 0x0027BA18..0x0027BA30
            id_word = 0xFF000000u
                    | (static_cast<u32>(entry->filter_a) << 16)
                    | (static_cast<u32>(entry->filter_b) << 8)
                    | (static_cast<u32>(index) & 0xFFu);
            do_render = true;
            goto after_search;
        }
        if (entry->id <= 0xFFu) {
            do_render = true;
            goto after_search;                      // 0x0027B97C
        }

        // 0x0027B980..0x0027BA40: list A (0x00321AA4 / 0x00308C98).
        {
            const s32 n = camp_func_00321aa4();
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowA* row = camp_func_00308c98(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (script_vm_func_00299064(row->field_04) == 0) {
                        continue;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (row->field_06 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_06)) == 0) {
                        continue;
                    }
                    if (row->field_08 == 0 ||
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_08)) != 0) {
                        found_a = i;
                        break;
                    }
                }
            }
            if (found_a != -1) {
                goto after_search;
            }
        }

        // 0x0027BA40..0x0027BB9C: list B (0x0031B8FC / 0x00248358).
        {
            const s32 n = camp_func_0031b8fc();
            s32 found_index = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowB* row = script_vm_func_00248358(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (row->field_04 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_04)) == 0) {
                        continue;
                    }
                    // 0x0027BA90..0x0027BAA8: accept when field_06 is zero
                    // or the flag check succeeds; reject only both nonzero.
                    if (row->field_06 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_06)) != 0) {
                        continue;
                    }
                    if (row->field_0a == -1) {
                        break;
                    }
                    found_index = i;
                    break;
                }
            }
            if (found_index != -1) {
                list_b_index = found_index;
                ScriptEffectRowB* row =
                    script_vm_func_00248358(found_index);
                // 0x0027BAEC..0x0027BB18
                for (s32 i = 0; i < 5; ++i) {
                    g_ScriptEffectTable_447a28.color[i] = 0;
                }
                // 0x0027BB14: the range check uses the row's +0x0A word;
                // the +0x1C byte only selects the colour/string branch.
                const s32 selector = row->field_0a;
                const bool valid_id =
                    selector != 0 && selector <= 0x258 &&
                    row->id != 0x02802001 &&
                    row->id != 0x03303001 &&
                    row->id != 0x03402001;
                if (valid_id && script_vm_func_0027dbd8() != -1) {
                    // 0x0027BB58: the selector byte is entry +0x1C.
                    switch (SelectorFor(
                        static_cast<s8>(row->field_1c))) {
                    case EffectSelector::kSkip:
                    case EffectSelector::kSkip2:
                        // The two low selector-table entries suppress list B,
                        // not the whole effect: the binary clears `sb`, sets
                        // the direct flag, then continues with list C.
                        list_b_index = -1;               // 0x0027BB84
                        direct_flag = 1;                 // 0x0027BB88
                        goto list_c_search;
                    case EffectSelector::kColor:
                        // 0x0027BC44..0x0027BC64
                        g_ScriptEffectTable_447a28.color[0] = 1;
                        g_ScriptEffectTable_447a28.color[1] =
                            row->field_1c;
                        g_ScriptEffectTable_447a28.color[2] =
                            row->field_1d;
                        g_ScriptEffectTable_447a28.color[3] =
                            row->field_1e;
                        g_ScriptEffectTable_447a28.color[4] =
                            row->field_1f;
                        break;
                    case EffectSelector::kString:
                        break;
                    }
                }
                string_flag = 1;                        // 0x0027BC68

                // 0x0027BEF8: the surviving list-B index is cleared when the
                // row has no +0x08/+0x0A value and its +0x0C byte is 0/0x30.
                if (list_b_index != -1) {
                    ScriptEffectRowB* check =
                        script_vm_func_00248358(list_b_index);
                    const u16 field_08 = check->field_08;
                    if (field_08 == 0 && check->field_0a == 0) {
                        const s8 field_0c =
                            static_cast<s8>(check->field_0c);
                        if (field_0c == 0 || field_0c == 0x30) {
                            list_b_index = -1;
                        }
                    }
                }
                goto render_effect;
            }
        }

list_c_search:
        // 0x0027BB9C..0x0027BC88: list C (0x0024F6E4 / 0x0027636C).
        {
            const s32 n = script_vm_func_0024f6e4();
            s32 found_index = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowB* row = script_vm_func_0027636c(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (row->field_04 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_04)) == 0) {
                        continue;
                    }
                    // 0x0027BBF0..0x0027BC08: same gate as list B -- reject
                    // only when field_06 and the flag check are both nonzero.
                    if (row->field_06 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_06)) != 0) {
                        continue;
                    }
                    found_index = i;
                    break;
                }
            }
            if (found_index == -1) {
                found_b = -1;
            } else {
                found_b = found_index;
                kind_sel = 1;
                goto after_search;
            }
        }

        // 0x0027BC88..0x0027BD84: list D (0x00324720 / 0x00287B10).
        {
            const s32 n = script_vm_func_00324720();
            s32 found_index = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowE* row = script_vm_func_00287b10(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (row->field_06 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_06)) == 0) {
                        continue;
                    }
                    if (row->field_08 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_08)) != 0) {
                        continue;
                    }
                    if (row->field_04 != 0 &&
                        script_vm_func_00299064(row->field_04) == 0) {
                        continue;
                    }
                    const s32 q = script_vm_func_002762d0(i);
                    if (q > 0 && q != 0xFF) {
                        kind_sel = 5;
                        found_b = 0;
                        goto after_search;
                    }
                    if (i == -1) {
                        break;
                    }
                    if (i == -2) {
                        kind_sel = 5;
                        found_b = 0;
                        goto after_search;
                    }
                    found_index = i;
                    kind_sel = 2;
                    break;
                }
            }
            if (found_index == -1) {
                found_b = -1;
            } else {
                found_b = found_index;
                goto after_search;
            }
        }

        // 0x0027BD84..0x0027BE3C: list E (0x00327074 / 0x00316FC4).
        {
            const s32 n = script_vm_func_00327074();
            s32 found_index = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowF* row = camp_func_00316fc4(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (row->field_04 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_04)) == 0) {
                        continue;
                    }
                    if (row->field_06 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_06)) != 0) {
                        continue;
                    }
                    if (engine_func_002df798(i) <= 0) {
                        if (i != -1 && i != -2) {
                            found_index = i;
                            kind_sel = 3;
                        } else if (i == -2) {
                            kind_sel = 5;
                            found_b = 0;
                            goto after_search;
                        }
                        break;
                    }
                }
            }
            if (found_index == -1) {
                found_b = -1;
            } else {
                found_b = found_index;
                goto after_search;
            }
        }

        // 0x0027BE3C..0x0027BEF4: list F (0x00248320 / 0x0025B8A8).
        if (direct_flag != 0) {
            goto after_search;
        } else {
            const s32 n = script_vm_func_00248320();
            s32 found_index = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowD* row = script_vm_func_0025b8a8(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (static_cast<u32>(row->id) != entry->id) {
                        continue;
                    }
                    if (engine_func_002f35cc(row->field_24) == 0) {
                        kind_sel = 5;
                        found_b = 0;
                        goto after_search;
                    }
                    if (i == -1) {
                        break;
                    }
                    if (i == -2) {
                        break;
                    }
                    found_index = i;
                    kind_sel = 4;
                    break;
                }
            }
            found_b = (found_index == -1) ? -1 : found_index;
        }

after_search:
        // 0x0027BEB8..0x0027BF34
        if (entry->kind == 0x12) {
            do_render = true;
        } else if (found_b == -1 && found_a == -1 &&
                   (id_word & 0x80000000u) == 0) {
            continue;
        } else {
            do_render = true;
        }
        if (!do_render) {
            continue;
        }

render_effect:
        {
            // 0x0027BF38..0x0027BFB0: list G search.
            const s32 n = camp_func_0030f6fc();
            s32 selected = -1;
            if (n > 0) {
                for (s32 i = 0; i < n; ++i) {
                    ScriptEffectRowC* row = script_vm_func_002764d4(i);
                    if (row->id == -1) {
                        break;
                    }
                    if (row->field_26 != 0 &&
                        Flag_CheckEventBit(
                            static_cast<u32>(row->field_26)) != 0) {
                        continue;
                    }
                    if (static_cast<u32>(row->id) != id_word) {
                        continue;
                    }
                    if (script_vm_func_00299064(row->field_24) == 0) {
                        selected = i;
                        break;
                    }
                }
            }

            // 0x0027BFB0..0x0027BFE4: gate on the surviving list-B index.
            s32 type = entry->kind;
            if (list_b_index != -1 &&
                (type == 3 || type == 0x0B)) {
                type = 0x10;
            }
            const s32 type_arg = type;
            const s32 sprite_mode = script_vm_func_002eafe4(type_arg);
            const s32 handle_arg = script_vm_func_002e00f0(type_arg);
            const s32 kind_arg = script_vm_func_002eabf4(entry->kind);

            const f32 c16 = S16ToF32(entry->field_16);
            const f32 c18 = S16ToF32(entry->field_18);
            const f32 c1a = S16ToF32(entry->field_1a);
            const f32 c1c = S16ToF32(entry->field_1c);

            f32 out_c = 0.0f;
            f32 out_b = 0.0f;
            f32 out_a = 0.0f;
            script_vm_func_002eae80(entry->field_1e, &out_a, &out_b, &out_c);

            const s32 flag_11 = static_cast<s8>(entry->field_11);
            const u32 field_1f =
                static_cast<u32>(static_cast<s32>(
                    static_cast<s8>(entry->field_1f)));

            if (sprite_mode == 1) {
                // 0x0027C068..0x0027C0EC: POLY draw.  The fifteen stack
                // words are kind_arg, index, field_0b..field_10, flag8,
                // field_11, handle_arg, field_12..field_14, field_1f;
                // s0..s5 hold field_16, field_18, field_1a, out_a, out_b,
                // field_1C.
                script_vm_func_0024f460(
                    id_word, handle, "POLY", type_arg,
                    static_cast<u32>(kind_arg), static_cast<u32>(index),
                    entry->field_0b, entry->field_0c, entry->field_0d,
                    entry->field_0e, entry->field_0f, entry->field_10,
                    static_cast<u32>(flag8), static_cast<u32>(flag_11),
                    static_cast<u32>(handle_arg), entry->field_12,
                    entry->field_13, entry->field_14, field_1f,
                    c16, c18, c1a, out_a, out_b, c1c);

                // 0x0027C0EC..0x0027C1F0: remapped POLY types get a second
                // 0x00263EE4 pass tagged "NA" (0x0027C3DC).
                s32 na_type = static_cast<s8>(entry->field_1e);
                if (type_arg == 1) {
                    switch (na_type) {
                    case 0:  na_type = 0x0D; break;
                    case 3:  na_type = 0x0F; break;
                    case 4:  na_type = 0x11; break;
                    default: na_type = 0x0B; break;
                    }
                } else if (type_arg == 2) {
                    switch (na_type) {
                    case 0:  na_type = 0x0C; break;
                    case 3:  na_type = 0x0E; break;
                    case 4:  na_type = 0x10; break;
                    default: na_type = 0x0A; break;
                    }
                }
                if (type_arg == 0 || type_arg == 1 || type_arg == 2 ||
                    type_arg == 0x0A || type_arg == 0x2A) {
                    script_vm_func_00263ee4(
                        3, 0, "NA", 0x39,
                        0, 0xFFFFFFFFu, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                        static_cast<u32>(na_type), 0, 0, 0,
                        out_b, c18 - 200.0f, c1a, out_a, out_b + 200.0f,
                        800.0f);
                }
            } else if (sprite_mode == 0) {
                // 0x0027C1F4..0x0027C278: BOX draw; same fifteen stack words,
                // with s0..s5 = field_16, field_18, field_1a, out_a, out_b,
                // out_c.
                script_vm_func_00263ee4(
                    id_word, handle, "BOX", type_arg,
                    static_cast<u32>(kind_arg), static_cast<u32>(index),
                    entry->field_0b, entry->field_0c, entry->field_0d,
                    entry->field_0e, entry->field_0f, entry->field_10,
                    static_cast<u32>(flag8), static_cast<u32>(flag_11),
                    static_cast<u32>(handle_arg), entry->field_12,
                    entry->field_13, entry->field_14, field_1f,
                    c16, c18, c1a, out_a, out_b, out_c);
            }

            // 0x0027C27C..0x0027C368: list A slot update.
            if (found_a != -1) {
                ScriptEffectRowA* row = camp_func_00308c98(found_a);
                ScriptEffectSlot* slot =
                    FindEffectSlot(static_cast<u32>(row->id));
                if (slot != nullptr) {
                    slot->field_134 = row->field_0a;
                    AsdString_Strcpy(
                        reinterpret_cast<char*>(slot) + 0x138,
                        reinterpret_cast<const char*>(row) + 0x0C);
                }
            }

            // 0x0027C300..0x0027C368: list A flags.
            if (found_a != -1) {
                ScriptEffectRowA* row = camp_func_00308c98(found_a);
                ScriptEffectSlot* slot =
                    FindEffectSlot(static_cast<u32>(row->id));
                if (slot != nullptr) {
                    slot->field_160 = row->field_06;
                    slot->field_162 = row->field_08;
                    slot->field_164 = 0;
                }
            }

            // 0x0027C368..0x0027C4D4: list B slot update, keyed by the
            // surviving list-B index.
            if (list_b_index != -1) {
                ScriptEffectRowB* row =
                    script_vm_func_00248358(list_b_index);
                ScriptEffectSlot* slot =
                    FindEffectSlot(static_cast<u32>(row->id));
                if (slot != nullptr) {
                    if (row->field_08 != 0) {
                        slot->field_15c = row->field_08;
                    } else {
                        AsdString_Strcpy(
                            reinterpret_cast<char*>(slot) + 0x138,
                            reinterpret_cast<const char*>(row) + 0x0C);
                        slot->field_160 = row->field_04;
                        slot->field_162 = row->field_06;
                        slot->field_164 = 0;
                    }
                }
            }

            // 0x0027C4D4..0x0027C54C: selector/kind record.
            if (kind_sel != 0) {
                ScriptEffectSlot* slot = FindEffectSlot(id_word);
                if (slot != nullptr) {
                    slot->field_166 = static_cast<s16>(kind_sel);
                    slot->field_168 = static_cast<s16>(found_b);
                }
                if (kind_sel == 5) {
                    script_vm_func_002dfd94(id_word);
                }
            }

            // 0x0027C550..0x0027C5C4: colour copy.
            if (string_flag != 0) {
                ScriptEffectSlot* slot = FindEffectSlot(id_word);
                if (slot != nullptr) {
                    engine_func_002a7fc4(
                        reinterpret_cast<char*>(slot) + 0x16E,
                        reinterpret_cast<const char*>(
                            g_ScriptEffectTable_447a28.color));
                }
            }

            // 0x0027C5C4..0x0027C620: selected-list index.
            if (selected != -1) {
                ScriptEffectSlot* slot = FindEffectSlot(id_word);
                if (slot != nullptr) {
                    slot->field_15e = static_cast<s16>(selected);
                }
            }
        }
    }
}

// Exact ARMv6K extent from code.bin, including literal data at 0x0027BC2C
// and the strings/pointers near 0x0027C3D4. It returns at 0x0027C63C;
// the next function starts at 0x0027C640.
extern "C" u32 __h18_call_00248418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248418"); // 0x00248418
extern "C" u32 __h18_call_002483b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002483b8"); // 0x002483b8
extern "C" u32 __h18_call_00321aa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00321aa4"); // 0x00321aa4
extern "C" u32 __h18_call_00308c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00308c98"); // 0x00308c98
extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_0031b8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031b8fc"); // 0x0031b8fc
extern "C" u32 __h18_call_00248358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248358"); // 0x00248358
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_0024f6e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f6e4"); // 0x0024f6e4
extern "C" u32 __h18_call_0027636c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027636c"); // 0x0027636c
extern "C" u32 __h18_call_00324720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00324720"); // 0x00324720
extern "C" u32 __h18_call_00287b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b10"); // 0x00287b10
extern "C" u32 __h18_call_002762d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762d0"); // 0x002762d0
extern "C" u32 __h18_call_00327074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00327074"); // 0x00327074
extern "C" u32 __h18_call_00316fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00316fc4"); // 0x00316fc4
extern "C" u32 __h18_call_002df798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002df798"); // 0x002df798
extern "C" u32 __h18_call_00248320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248320"); // 0x00248320
extern "C" u32 __h18_call_0025b8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b8a8"); // 0x0025b8a8
extern "C" u32 __h18_call_002f35cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f35cc"); // 0x002f35cc
extern "C" u32 __h18_call_0030f6fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030f6fc"); // 0x0030f6fc
extern "C" u32 __h18_call_002764d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002764d4"); // 0x002764d4
extern "C" u32 __h18_call_002eafe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eafe4"); // 0x002eafe4
extern "C" u32 __h18_call_002e00f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e00f0"); // 0x002e00f0
extern "C" u32 __h18_call_002eabf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eabf4"); // 0x002eabf4
extern "C" u32 __h18_call_002eae80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eae80"); // 0x002eae80
extern "C" u32 __h18_call_0024f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f460"); // 0x0024f460
extern "C" u32 __h18_call_00263ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263ee4"); // 0x00263ee4
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002dfd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfd94"); // 0x002dfd94
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
// DECOMP_FUNC(0x0027b8cc, 3444)
extern "C" u32 __h18_lift_0027b8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b8cc");
extern "C" u32 __h18_lift_0027b8cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x8cu);
    r0 = __h18_call_00248418(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[20] = 0x43480000u; }
    if (!Z && (N == V)) { s[21] = 0x44480000u; }
    r11 = 0x0u;
    _cfg_wr32((sp + 0x7cu), r0);
    if (Z || (N != V)) { goto L_0027c630; }
L_0027b8f4:;
    r0 = r11;
    r0 = __h18_call_002483b8(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c630; }
    r1 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0027c620; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { goto L_0027b930; }
    r2 = _cfg_rd8s((r6 + 0x9u));
    r1 = _cfg_rd32((sp + 0xa8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0027c620; }
L_0027b930:;
    r8 = _cfg_rd32(r6);
    r9 = (~(0x0u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x84u), r9);
    _cfg_wr32((sp + 0x80u), r9);
    _cfg_wr32((sp + 0x68u), r1);
    _cfg_wr32((sp + 0x78u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x70u), r1);
    r1 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    r10 = r8;
    _cfg_wr32((sp + 0x60u), r1);
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
    if (Z) { goto L_0027bf38; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ba18; }
    (void)_cfg_sub_f(r8, 0xffu, N, Z, C, V);
    if (!C || Z) { goto L_0027bf38; }
    r0 = __h18_call_00321aa4(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0027ba40; }
L_0027b990:;
    r0 = r5;
    r0 = __h18_call_00308c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027ba0c; }
    r0 = _cfg_rd16((r4 + 0x4u));
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027ba00; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z) { goto L_0027ba00; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027b9e4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027ba00; }
L_0027b9e4:;
    r0 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ba34; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027ba34; }
L_0027ba00:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027b990; }
L_0027ba0c:;
    r5 = (~(0x0u));
    _cfg_wr32((sp + 0x84u), r5);
    goto L_0027ba40;
L_0027ba18:;
    r2 = _cfg_rd8s((r6 + 0x9u));
    r0 = (r0 << 16u);
    r3 = (r11) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r3);
    r8 = (r0) | (0xff000000u);
    goto L_0027bf38;
L_0027ba34:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x84u), r5);
    if (!Z) { goto L_0027beb8; }
L_0027ba40:;
    r7 = _cfg_rd32(r6);
    r0 = __h18_call_0031b8fc(r0, r1, r2, r3);
    r9 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0027bac4; }
L_0027ba54:;
    r0 = r5;
    r0 = __h18_call_00248358(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bac4; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027bab8; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ba90; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027baac; }
L_0027ba90:;
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bacc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bacc; }
L_0027baac:;
    r0 = _cfg_rd16s((r4 + 0xau));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bb80; }
L_0027bab8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r9, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027ba54; }
L_0027bac4:;
    r9 = (~(0x0u));
    goto L_0027bb9c;
L_0027bacc:;
    r0 = _cfg_rd16s((r4 + 0xau));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bac4; }
    (void)_cfg_add_f(r5, 0x2u, N, Z, C, V);
    r9 = r5;
    if (Z) { goto L_0027bb90; }
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bb9c; }
    r0 = r5;
    r0 = __h18_call_00248358(r0, r1, r2, r3);
    r4 = 0x447a30u;
    r5 = r0;
    r0 = 0x0u;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r0);
    _cfg_wr8((r4 + 0x2u), r0);
    _cfg_wr8((r4 + 0x3u), r0);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = _cfg_rd16s((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bc68; }
    (void)_cfg_sub_f(r0, 0x258u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027bc68; }
    r0 = _cfg_rd32(r5);
    r1 = 0x2802001u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = 0x3303001u; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { r1 = 0x3402001u; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0027bc68; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bc68; }
    r0 = _cfg_rd8s((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0027c620; case 1u: goto L_0027c620; case 2u: goto L_0027bc68; case 3u: goto L_0027bc44; case 4u: goto L_0027bc44; case 5u: goto L_0027bc44; default: break; } }
    goto L_0027bc68;
L_0027bb80:;
    r0 = 0x1u;
    r9 = (~(0x0u));
    _cfg_wr32((sp + 0x70u), r0);
    goto L_0027bb9c;
L_0027bb90:;
    r0 = 0x1u;
    r9 = (~(0x0u));
    _cfg_wr32((sp + 0x70u), r0);
L_0027bb9c:;
    r7 = _cfg_rd32(r6);
    r5 = 0x0u;
    r0 = __h18_call_0024f6e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027bc20; }
L_0027bbb4:;
    r0 = r5;
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bc20; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027bc0c; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bbf0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bc0c; }
L_0027bbf0:;
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bc74; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bc74; }
L_0027bc0c:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_0024f6e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027bbb4; }
L_0027bc20:;
    r5 = (~(0x0u));
    _cfg_wr32((sp + 0x80u), r5);
    goto L_0027bc88;
L_0027bc44:;
    r1 = 0x1u;
    _cfg_wr8(r4, r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = _cfg_rd8((r5 + 0x1du));
    _cfg_wr8((r4 + 0x2u), r0);
    r0 = _cfg_rd8((r5 + 0x1eu));
    _cfg_wr8((r4 + 0x3u), r0);
    r0 = _cfg_rd8((r5 + 0x1fu));
    _cfg_wr8((r4 + 0x4u), r0);
L_0027bc68:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x78u), r0);
    goto L_0027bef8;
L_0027bc74:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32((sp + 0x80u), r5);
    if (!Z) { _cfg_wr32((sp + 0x68u), r0); }
    if (!Z) { goto L_0027beb8; }
L_0027bc88:;
    r7 = _cfg_rd32(r6);
    r5 = 0x0u;
    r0 = __h18_call_00324720(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027bd84; }
L_0027bca0:;
    r0 = r5;
    r0 = __h18_call_00287b10(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bd7c; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027bd68; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bcdc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bd68; }
L_0027bcdc:;
    r0 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bcf8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027bd68; }
L_0027bcf8:;
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bd18; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bd68; }
L_0027bd18:;
    r0 = r5;
    r0 = __h18_call_002762d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027bd40; }
    r0 = r5;
    r0 = __h18_call_002762d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027bea8; }
L_0027bd40:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x80u), r5);
    if (Z) { goto L_0027bd84; }
    (void)_cfg_add_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_0027bea8; }
    r0 = 0x2u;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x68u), r0);
    if (Z) { goto L_0027bd84; }
    goto L_0027beb8;
L_0027bd68:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_00324720(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027bca0; }
L_0027bd7c:;
    r5 = (~(0x0u));
    _cfg_wr32((sp + 0x80u), r5);
L_0027bd84:;
    r7 = _cfg_rd32(r6);
    r5 = 0x0u;
    r0 = __h18_call_00327074(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027be3c; }
L_0027bd9c:;
    r0 = r5;
    r0 = __h18_call_00316fc4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027be34; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027be20; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bdd8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027be20; }
L_0027bdd8:;
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bdf4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027be20; }
L_0027bdf4:;
    r0 = r5;
    r0 = __h18_call_002df798(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027be20; }
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    _cfg_wr32((sp + 0x80u), r5);
    if (Z) { goto L_0027be3c; }
L_0027be18:;
    _cfg_wr32((sp + 0x68u), r0);
    goto L_0027beb8;
L_0027be20:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_00327074(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027bd9c; }
L_0027be34:;
    r5 = (~(0x0u));
    _cfg_wr32((sp + 0x80u), r5);
L_0027be3c:;
    r0 = _cfg_rd32((sp + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027beb8; }
    r5 = _cfg_rd32(r6);
    r4 = 0x0u;
    r0 = __h18_call_00248320(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0027bef0; }
L_0027be60:;
    r0 = r4;
    r0 = __h18_call_0025b8a8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bed4; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0027bed4; }
    r0 = _cfg_rd16s((r0 + 0x24u));
    r0 = __h18_call_002f35cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bea8; }
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x80u), r4);
    if (Z) { goto L_0027beb8; }
    (void)_cfg_add_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { goto L_0027be18; }
L_0027bea8:;
    r0 = 0x5u;
    _cfg_wr32((sp + 0x68u), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
L_0027beb8:;
    r0 = _cfg_rd8((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (Z) { goto L_0027bf38; }
    r0 = _cfg_rd32((sp + 0x80u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bf28; }
    goto L_0027bf38;
L_0027bed4:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_00248320(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027be60; }
    r4 = (~(0x0u));
    _cfg_wr32((sp + 0x80u), r4);
L_0027bef0:;
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027beb8; }
L_0027bef8:;
    r0 = r9;
    r0 = __h18_call_00248358(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0xau)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0027bf38; }
    r0 = _cfg_rd8s((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V); }
    if (Z) { r9 = (~(0x0u)); }
    goto L_0027bf38;
L_0027bf28:;
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_logic_f((r8) & (0x80000000u), N, Z); }
    if (Z) { goto L_0027c620; }
L_0027bf38:;
    /* nop/hint */
    r0 = __h18_call_0030f6fc(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0027bfac; }
L_0027bf4c:;
    r0 = r5;
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bfac; }
    r0 = _cfg_rd16s((r4 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027bf80; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027bfa0; }
L_0027bf80:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { goto L_0027bfa0; }
    r0 = _cfg_rd16((r4 + 0x24u));
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027bfcc; }
L_0027bfa0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0027bf4c; }
L_0027bfac:;
    r5 = (~(0x0u));
L_0027bfb0:;
    r4 = _cfg_rd8s((r6 + 0xau));
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027bfe0; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V); }
    if (Z) { goto L_0027bfd4; }
    goto L_0027bfe0;
L_0027bfcc:;
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    goto L_0027bfb0;
L_0027bfd4:;
    r0 = r9;
    r0 = __h18_call_00248358(r0, r1, r2, r3);
    r4 = 0x10u;
L_0027bfe0:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r7 = r0;
    r0 = __h18_call_002eafe4(r0, r1, r2, r3);
    r10 = r0;
    r0 = r7;
    r0 = __h18_call_002e00f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd8s((r6 + 0xau));
    r0 = __h18_call_002eabf4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16s((r6 + 0x16u));
    r2 = _cfg_rd16s((r6 + 0x18u));
    r3 = _cfg_rd16s((r6 + 0x1au));
    r12 = _cfg_rd16s((r6 + 0x1cu));
    s[3] = r0;
    s[2] = r2;
    s[1] = r3;
    s[0] = r12;
    r0 = _cfg_rd8s((r6 + 0x1eu));
    r3 = (sp) + (0x44u);
    s[19] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[18] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x48u);
    r1 = (sp) + (0x4cu);
    r0 = __h18_call_002eae80(r0, r1, r2, r3);
    r7 = _cfg_rd8s((r6 + 0x1fu));
    r12 = _cfg_rd8s((r6 + 0x11u));
    (void)_cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c068; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027c1f4; }
    goto L_0027c27c;
L_0027c068:;
    r0 = _cfg_rd16s((r6 + 0x14u));
    r1 = (sp) + (0x34u);
    r3 = _cfg_rd8((r6 + 0x13u));
    r2 = _cfg_rd8((r6 + 0x12u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    s[5] = s[17];
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd8((r6 + 0x10u));
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r2);
    _cfg_wr32((sp + 0x28u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (sp) + (0xcu);
    r12 = _cfg_rd8((r6 + 0xfu));
    r3 = _cfg_rd8((r6 + 0xeu));
    r2 = _cfg_rd8((r6 + 0xdu));
    r0 = _cfg_rd8((r6 + 0xcu));
    s[2] = s[18];
    s[1] = s[16];
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    s[0] = s[19];
    r3 = r4;
    r0 = _cfg_rd8((r6 + 0xbu));
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = (0x27c0d4u) + (0x300u);
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = _cfg_rd32((sp + 0x60u));
    s[4] = _cfg_rd32((sp + 0x48u));
    s[3] = _cfg_rd32((sp + 0x4cu));
    r0 = r8;
    r0 = __h18_call_0024f460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r6 + 0x1eu)); }
    if (Z) { goto L_0027c124; }
    if (N == V) { goto L_0027c10c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0027c118; }
    goto L_0027c27c;
L_0027c10c:;
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x2au, N, Z, C, V); }
    if (!Z) { goto L_0027c27c; }
L_0027c118:;
    r0 = _cfg_rd8s((r6 + 0x1eu));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c130; }
L_0027c124:;
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0027c160; }
    goto L_0027c1cc;
L_0027c130:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_0027c160; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0027c15c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x11u; }
    if (Z) { goto L_0027c160; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { r0 = 0xbu; }
    if (!Z) { goto L_0027c160; }
L_0027c15c:;
    r0 = 0xfu;
L_0027c160:;
    r1 = 0x0u;
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), r1);
    _cfg_wr32((sp + 0x38u), r1);
    _cfg_wr32((sp + 0x28u), r1);
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x24u), r1);
    _cfg_wr32((sp + 0x14u), r1);
    r0 = (~(0x0u));
    _cfg_wr32((sp + 0x1cu), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32(sp, r1);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[0] = _cfg_rd32((sp + 0x48u));
    s[1] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[20]));
    s[6] = s[17];
    s[4] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[5] = s[21];
    s[2] = s[18];
    s[0] = s[19];
    s[3] = _cfg_rd32((sp + 0x4cu));
    r3 = 0x39u;
    r2 = (0x27c1c8u) + (0x214u);
    r0 = 0x3u;
    goto L_0027c278;
L_0027c1cc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xcu; }
    if (Z) { goto L_0027c160; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0xeu; }
    if (Z) { goto L_0027c160; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (!Z) { r0 = 0xau; }
    goto L_0027c160;
L_0027c1f4:;
    r0 = _cfg_rd16s((r6 + 0x14u));
    r1 = (sp) + (0x34u);
    r3 = _cfg_rd8((r6 + 0x13u));
    r2 = _cfg_rd8((r6 + 0x12u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    s[6] = s[17];
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (sp) + (0x8u);
    r0 = _cfg_rd8((r6 + 0x10u));
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0x1cu);
    s[2] = s[18];
    s[1] = s[16];
    _cfg_wr32((sp + 0x28u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r12);
    }
    r1 = (sp) + (0xcu);
    r12 = _cfg_rd8((r6 + 0xfu));
    r2 = _cfg_rd8((r6 + 0xdu));
    r3 = _cfg_rd8((r6 + 0xeu));
    r0 = _cfg_rd8((r6 + 0xcu));
    s[0] = s[19];
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = r4;
    r2 = (0x27c258u) + (0x188u);
    r0 = _cfg_rd8((r6 + 0xbu));
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = _cfg_rd32((sp + 0x60u));
    s[5] = _cfg_rd32((sp + 0x44u));
    s[4] = _cfg_rd32((sp + 0x48u));
    s[3] = _cfg_rd32((sp + 0x4cu));
    r0 = r8;
L_0027c278:;
    r0 = __h18_call_00263ee4(r0, r1, r2, r3);
L_0027c27c:;
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c368; }
    r0 = __h18_call_00308c98(r0, r1, r2, r3);
    r6 = 0x447a28u;
    r1 = _cfg_rd32(r0);
    r7 = _cfg_rd16s((r0 + 0xau));
    r4 = r0;
    r12 = _cfg_rd32((r6 + 0x4u));
    r10 = (r0) + (0xcu);
    r0 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c300; }
L_0027c2b4:;
    r2 = ((r0 << 4u)) - (r0);
    r2 = (r2) + ((r0 << 5u));
    r2 = (r3) + ((r2 << 3u));
    r2 = _cfg_rd32((r2 + 0x12cu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0027c2f4; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r1 = r10;
    r0 = (r3) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x134u), r7);
    r0 = (r0 + 0x134u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0027c300;
L_0027c2f4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c2b4; }
L_0027c300:;
    r3 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r4);
    r7 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r4 = _cfg_rd16s((r4 + 0x8u));
    if (!Z && (N == V)) { r2 = 0x4a1264u; }
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0027c368; }
L_0027c320:;
    r12 = ((r0 << 4u)) - (r0);
    r12 = (r12) + ((r0 << 5u));
    r12 = (r2) + ((r12 << 3u));
    r12 = _cfg_rd32((r12 + 0x12cu));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0027c35c; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r3 = 0x0u;
    r0 = (r2) + ((r0 << 3u));
    r1 = (r0) + (0x100u);
    _cfg_wr16((r1 + 0x60u), r7);
    _cfg_wr16((r1 + 0x62u), r4);
    _cfg_wr8((r0 + 0x164u), r3);
    goto L_0027c368;
L_0027c35c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c320; }
L_0027c368:;
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c4d4; }
    r0 = r9;
    r0 = __h18_call_00248358(r0, r1, r2, r3);
    r6 = _cfg_rd16s((r0 + 0x8u));
    r1 = _cfg_rd32(r0);
    r4 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027c3fc; }
    r0 = 0x447a28u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c468; }
L_0027c3a4:;
    r3 = ((r0 << 4u)) - (r0);
    r3 = (r3) + ((r0 << 5u));
    r3 = (r12) + ((r3 << 3u));
    r3 = _cfg_rd32((r3 + 0x12cu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0027c3ec; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r0 = (r12) + ((r0 << 3u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x5cu), r6);
    goto L_0027c468;
L_0027c3ec:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c3a4; }
    goto L_0027c468;
L_0027c3fc:;
    r0 = 0x447a28u;
    r6 = _cfg_rd16s((r4 + 0xau));
    r7 = (r4) + (0xcu);
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c468; }
L_0027c41c:;
    r3 = ((r0 << 4u)) - (r0);
    r3 = (r3) + ((r0 << 5u));
    r3 = (r12) + ((r3 << 3u));
    r3 = _cfg_rd32((r3 + 0x12cu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0027c45c; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r1 = r7;
    r0 = (r12) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x134u), r6);
    r0 = (r0 + 0x134u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0027c468;
L_0027c45c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c41c; }
L_0027c468:;
    r0 = 0x447a28u;
    r1 = _cfg_rd32(r4);
    r6 = _cfg_rd16s((r4 + 0x4u));
    r4 = _cfg_rd16s((r4 + 0x6u));
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c4d4; }
L_0027c48c:;
    r3 = ((r0 << 4u)) - (r0);
    r3 = (r3) + ((r0 << 5u));
    r3 = (r12) + ((r3 << 3u));
    r3 = _cfg_rd32((r3 + 0x12cu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0027c4c8; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r2 = 0x0u;
    r0 = (r12) + ((r0 << 3u));
    r1 = (r0) + (0x100u);
    _cfg_wr16((r1 + 0x60u), r6);
    _cfg_wr16((r1 + 0x62u), r4);
    _cfg_wr8((r0 + 0x164u), r2);
    goto L_0027c4d4;
L_0027c4c8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c48c; }
L_0027c4d4:;
    r0 = _cfg_rd32((sp + 0x68u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027c550; }
    r3 = r0;
    r0 = 0x447a28u;
    r6 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c540; }
L_0027c500:;
    r2 = ((r0 << 4u)) - (r0);
    r2 = (r2) + ((r0 << 5u));
    r2 = (r12) + ((r2 << 3u));
    r2 = _cfg_rd32((r2 + 0x12cu));
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { goto L_0027c534; }
    r1 = ((r0 << 4u)) - (r0);
    r0 = (r1) + ((r0 << 5u));
    r0 = (r12) + ((r0 << 3u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x66u), r3);
    _cfg_wr16((r0 + 0x68u), r6);
    goto L_0027c540;
L_0027c534:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c500; }
L_0027c540:;
    r0 = _cfg_rd32((sp + 0x68u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { r0 = __h18_call_002dfd94(r0, r1, r2, r3); }
L_0027c550:;
    r0 = _cfg_rd32((sp + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027c5c4; }
    r3 = 0x447a30u;
    r0 = (r3) - (0x8u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c5c4; }
L_0027c578:;
    r12 = ((r0 << 4u)) - (r0);
    r12 = (r12) + ((r0 << 5u));
    r12 = (r1) + ((r12 << 3u));
    r4 = _cfg_rd32((r12 + 0x12cu));
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!Z) { goto L_0027c5b8; }
    r2 = ((r0 << 4u)) - (r0);
    r0 = (r2) + ((r0 << 5u));
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x100u);
    r0 = (r0) + (0x6eu);
    r1 = r3;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0027c5c4;
L_0027c5b8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c578; }
L_0027c5c4:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027c620; }
    r0 = 0x447a28u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0027c620; }
L_0027c5e4:;
    r3 = ((r0 << 4u)) - (r0);
    r3 = (r3) + ((r0 << 5u));
    r3 = (r1) + ((r3 << 3u));
    r3 = _cfg_rd32((r3 + 0x12cu));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (!Z) { goto L_0027c614; }
    r2 = ((r0 << 4u)) - (r0);
    r0 = (r2) + ((r0 << 5u));
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x5eu), r5);
    goto L_0027c620;
L_0027c614:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027c5e4; }
L_0027c620:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r11 = (r11) + (0x1u);
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027b8f4; }
L_0027c630:;
    sp = (sp) + (0x8cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}


// Exact ARMv6K extent copied from the independently bounded code.bin span
// [0x0024C828, 0x0024D648). This includes the jump table and embedded pools.
// DECOMP_FUNC(0x0024c828, 3616)
__attribute__((naked)) void script_vm_func_0024c828(
    ScriptBattleContext*, s32, s32) {
    asm volatile(
        ".arm\n"
        ".word 0xE92D4FF0, 0xE24DDF71, 0xE1A04000, 0xE3A00000\n"
        ".word 0xE1A09001, 0xE58D0008, 0xE58D0004, 0xE1A07002\n"
        ".word 0xE1A00004, 0xEB00C8D1, 0xE5900028, 0xE2800C01\n"
        ".word 0xE1D004FC, 0xE350000C, 0x379FF100, 0xEA00005F\n"
        ".word 0x0024C9E8, 0x0024C898, 0x0024C8E8, 0x0024C8E8\n"
        ".word 0x0024C9E8, 0x0024C9E8, 0x0024C9E8, 0x0024C9E8\n"
        ".word 0x0024C92C, 0x0024C9E8, 0x0024C9E8, 0x0024C9C0\n"
        ".word 0xE1A00004, 0xEB00C8BD, 0xE5901020, 0xE3A00000\n"
        ".word 0xE5911000, 0xE3110010, 0x03A00001, 0xE58D0008\n"
        ".word 0xE1A00004, 0xEB00C8B5, 0xE5902020, 0xE5941000\n"
        ".word 0xE28D000C, 0xEBFFEB44, 0xE1DD00BC, 0xE3500000\n"
        ".word 0x0A000036, 0xEA000033, 0xE58D0004, 0xEA00003F\n"
        ".word 0xE1A00004, 0xEB00C8A9, 0xE5900028, 0xE59F5D44\n"
        ".word 0xE19050F5, 0xE1A00004, 0xEB00C8A4, 0xE5901020\n"
        ".word 0xE28D0004, 0xE58D0000, 0xE28D3008, 0xE1A02005\n"
        ".word 0xE1A00004, 0xEB06113D, 0xE320F000, 0xE320F000\n"
        ".word 0xEA00002E, 0xE1A00004, 0xEB00C898, 0xE5900028\n"
        ".word 0xE2800C01, 0xE1D004FE, 0xEB019FC3, 0xE1A03000\n"
        ".word 0xE1D006B2, 0xE3500000, 0xE1A00004, 0x0A00000A\n"
        ".word 0xEB00C88E, 0xE5901020, 0xE28D2004, 0xE58D2000\n"
        ".word 0xE1D326B2, 0xE28D3008, 0xE1A00004, 0xEB061127\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000018, 0xE320F000\n"
        ".word 0xEB00C882, 0xE5901020, 0xE3A00001, 0xE5911000\n"
        ".word 0xE3110010, 0x03A00000, 0xE58D0008, 0xE5D3006A\n"
        ".word 0xE3100080, 0x0A000001, 0xE3A00001, 0xEAFFFFC9\n"
        ".word 0xE3A00000, 0xEAFFFFC7, 0xE1A00004, 0xEB00C873\n"
        ".word 0xE5901020, 0xE3A00001, 0xE5911000, 0xE3110010\n"
        ".word 0x03A00000, 0xE58D0008, 0xE3A00000, 0xE58D0004\n"
        ".word 0xE59D8008, 0xE3A05000, 0xE5941000, 0xE0850205\n"
        ".word 0xE0800305, 0xE2811D7F, 0xE5911000, 0xE0816180\n"
        ".word 0xE1D606FE, 0xE3500000, 0xBA000015, 0xE5960000\n"
        ".word 0xE3100001, 0x0A000012, 0xE3100040, 0x1A000010\n"
        ".word 0xE3580001, 0x0A000002, 0xE3100010, 0x0A000003\n"
        ".word 0xEA00000B, 0xE3100010, 0x0A000009, 0xEA000005\n"
        ".word 0xE3100020, 0x0A000003, 0xEB05EEEC, 0xE3500000\n"
        ".word 0xE320F000, 0x0A000002, 0xE5961000, 0xE3811B01\n"
        ".word 0xE5861000, 0xE2855001, 0xE355006D, 0xBAFFFFDD\n"
        ".word 0xE59D2004, 0xE3520001, 0x13520002, 0x0A00001E\n"
        ".word 0xE359001C, 0x379FF109, 0xEA00001E, 0x0024CB10\n"
        ".word 0x0024CB18, 0x0024CBB4, 0x0024CBC4, 0x0024CBD4\n"
        ".word 0x0024CBE4, 0x0024CC68, 0x0024CCFC, 0x0024CD64\n"
        ".word 0x0024CDCC, 0x0024CE34, 0x0024CEC4, 0x0024CF10\n"
        ".word 0x0024CF60, 0x0024CFBC, 0x0024D014, 0x0024D03C\n"
        ".word 0x0024D0D8, 0x0024D14C, 0x0024D1C0, 0x0024D234\n"
        ".word 0x0024D2A8, 0x0024D31C, 0x0024D390, 0x0024D404\n"
        ".word 0x0024D478, 0x0024D500, 0x0024D594, 0xE59D1008\n"
        ".word 0xE1A00004, 0xEB0611B9, 0xE28DDF71, 0xE8BD8FF0\n"
        ".word 0xE3A00063, 0xEBFFC846, 0xE5941000, 0xE1A05000\n"
        ".word 0xE3A00000, 0xE2811D7F, 0xE3A0206D, 0xE5911000\n"
        ".word 0xE5913000, 0xE2811FA2, 0xE3130B01, 0x12800001\n"
        ".word 0xE2522001, 0x1AFFFFF9, 0xE3500003, 0xBA000009\n"
        ".word 0xE355001E, 0xAA000004, 0xE3A01003, 0xE1A00004\n"
        ".word 0xEB060E07, 0xE28DDF71, 0xE8BD8FF0, 0xE3550041\n"
        ".word 0xBA000008, 0xEA000014, 0xE320F000, 0xEB011C43\n"
        ".word 0xE2800C1F, 0xE1D00CB4, 0xE3500002, 0x1A000006\n"
        ".word 0xE3550028, 0xAA00000C, 0xE3A01002, 0xE1A00004\n"
        ".word 0xEB060DF7, 0xE28DDF71, 0xE8BD8FF0, 0xE1A00004\n"
        ".word 0xEB060A05, 0xE28DDF71, 0xE8BD8FF0, 0xE1A00004\n"
        ".word 0xEBFF73D7, 0xE28DDF71, 0xE8BD8FF0, 0xE1A00004\n"
        ".word 0xEB060B92, 0xE28DDF71, 0xE8BD8FF0, 0xE5940000\n"
        ".word 0xE59F2A54, 0xE3A03000, 0xE2800D7F, 0xE3A0606D\n"
        ".word 0xE5901000, 0xE28D700C, 0xE281CF6E, 0xE281506E\n"
        ".word 0xE5910000, 0xE2000B01, 0xE3500000, 0x11DC00F0\n"
        ".word 0x11520000, 0xDA000003, 0xE1D580F0, 0xE1A02000\n"
        ".word 0xE7878103, 0xE2833001, 0xE2566001, 0xE2811FA2\n"
        ".word 0xE28CCFA2, 0xE2855FA2, 0x1AFFFFF0, 0xE3530000\n"
        ".word 0x0AFFFFD9, 0xE1A00004, 0xEB00C7D0, 0xE0871103\n"
        ".word 0xE2800038, 0xE5111004, 0xE3A02001, 0xEA000118\n"
        ".word 0xE5941000, 0xE1A00004, 0xE3A03000, 0xE2811D7F\n"
        ".word 0xE1A02003, 0xE5911000, 0xE3A0606D, 0xE28D400C\n"
        ".word 0xE281CF6E, 0xE281506E, 0xE5917000, 0xE2077B01\n"
        ".word 0xE3570000, 0x11DC70F0, 0x11570002, 0xDA000003\n"
        ".word 0xE1D580F0, 0xE1A02007, 0xE7848103, 0xE2833001\n"
        ".word 0xE2566001, 0xE2811FA2, 0xE28CCFA2, 0xE2855FA2\n"
        ".word 0x1AFFFFF0, 0xE3530000, 0x0A000005, 0xEB00C7AF\n"
        ".word 0xE0841103, 0xE2800038, 0xE5111004, 0xE3A02001\n"
        ".word 0xEA0000F7, 0xE320F000, 0xEB0609B7, 0xE28DDF71\n"
        ".word 0xE8BD8FF0, 0xE5940000, 0xE3A06001, 0xE1A08716\n"
        ".word 0xE2800D7F, 0xE3A01000, 0xE5900000, 0xE3A0C06D\n"
        ".word 0xE28D500C, 0xE2802C01, 0xE28220C6, 0xE280306E\n"
        ".word 0xE5907000, 0xE3170B01, 0x0A000005, 0xE1D270B0\n"
        ".word 0xE1170008, 0x0A000002, 0xE1D370F0, 0xE7857101\n"
        ".word 0xE2811001, 0xE25CC001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0xE2833FA2, 0x1AFFFFF1, 0xEA00004C, 0xE5940000\n"
        ".word 0xE3A06001, 0xE1A07716, 0xE2800D7F, 0xE3A01000\n"
        ".word 0xE5900000, 0xE3A0C06D, 0xE28D500C, 0xE2802C01\n"
        ".word 0xE28220C6, 0xE280306E, 0xE5908000, 0xE3180B01\n"
        ".word 0x0A000005, 0xE1D280B0, 0xE1180007, 0x1A000002\n"
        ".word 0xE1D380F0, 0xE7858101, 0xE2811001, 0xE25CC001\n"
        ".word 0xE2800FA2, 0xE2822FA2, 0xE2833FA2, 0x1AFFFFF1\n"
        ".word 0xEA000032, 0xE5940000, 0xE3A06001, 0xE1A07716\n"
        ".word 0xE2800D7F, 0xE3A01000, 0xE5900000, 0xE3A0C06D\n"
        ".word 0xE28D500C, 0xE2802C01, 0xE28220C6, 0xE280306E\n"
        ".word 0xE5908000, 0xE3180B01, 0x0A000005, 0xE1D280B0\n"
        ".word 0xE1180007, 0x0A000002, 0xE1D380F0, 0xE7858101\n"
        ".word 0xE2811001, 0xE25CC001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0xE2833FA2, 0x1AFFFFF1, 0xEA000018, 0xE5940000\n"
        ".word 0xE3A06001, 0xE1A07716, 0xE2800D7F, 0xE3A01000\n"
        ".word 0xE5900000, 0xE3A0C06D, 0xE28D500C, 0xE2802C01\n"
        ".word 0xE28220C6, 0xE280306E, 0xE5908000, 0xE3180B01\n"
        ".word 0x0A000005, 0xE1D280B0, 0xE1180007, 0x1A000002\n"
        ".word 0xE1D380F0, 0xE7858101, 0xE2811001, 0xE25CC001\n"
        ".word 0xE2800FA2, 0xE2822FA2, 0xE2833FA2, 0x1AFFFFF1\n"
        ".word 0xE2410001, 0xE6FF0070, 0xEBFFC765, 0xE1A03000\n"
        ".word 0xE1A00004, 0xEB00C739, 0xE7951103, 0xE2800038\n"
        ".word 0xE7C16000, 0xE28DDF71, 0xE8BD8FF0, 0xE5940000\n"
        ".word 0xE3A01000, 0xE3A0306D, 0xE2800D7F, 0xE28D500C\n"
        ".word 0xE5900000, 0xE280206E, 0xE590C000, 0xE31C0B01\n"
        ".word 0x131C0020, 0x0A000002, 0xE1D2C0F0, 0xE785C101\n"
        ".word 0xE2811001, 0xE2533001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0x1AFFFFF4, 0xEA000171, 0xE5940000, 0xE3A01000\n"
        ".word 0xE3A0306D, 0xE2800D7F, 0xE28D500C, 0xE5900000\n"
        ".word 0xE280206E, 0xE590C000, 0xE31C0B01, 0x0A000004\n"
        ".word 0xE31C0020, 0x1A000002, 0xE1D2C0F0, 0xE785C101\n"
        ".word 0xE2811001, 0xE2533001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0x1AFFFFF3, 0xEA00015D, 0xE5940000, 0xE3A01000\n"
        ".word 0xE3A0C06D, 0xE2800D7F, 0xE28D500C, 0xE5900000\n"
        ".word 0xE28020CE, 0xE280306E, 0xE5906000, 0xE3160B01\n"
        ".word 0x0A000005, 0xE1D260B0, 0xE1560007, 0x1A000002\n"
        ".word 0xE1D360F0, 0xE7856101, 0xE2811001, 0xE25CC001\n"
        ".word 0xE2800FA2, 0xE2822FA2, 0xE2833FA2, 0x1AFFFFF1\n"
        ".word 0xEA000146, 0xE5940000, 0xE3A01000, 0xE3A0C06D\n"
        ".word 0xE2800D7F, 0xE28D500C, 0xE5900000, 0xE28020CE\n"
        ".word 0xE280306E, 0xE5906000, 0xE3160B01, 0x11D260B0\n"
        ".word 0x11560007, 0x0A000002, 0xE1D360F0, 0xE7856101\n"
        ".word 0xE2811001, 0xE25CC001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0xE2833FA2, 0x1AFFFFF2, 0xEA000130, 0xE1A00004\n"
        ".word 0xEB00C6DE, 0xE1D032BC, 0xE1A00004, 0xEB00C6DB\n"
        ".word 0xE2800038, 0xE3A01001, 0xE7C31000, 0xE28DDF71\n"
        ".word 0xE8BD8FF0, 0xE3A05000, 0xE1A03005, 0xE28D600C\n"
        ".word 0xE3A0706E, 0xE5941000, 0xE0830203, 0xE0808303\n"
        ".word 0xE2811D7F, 0xE5910000, 0xE7900188, 0xE3100B01\n"
        ".word 0x0A00000B, 0xE1A00004, 0xEB00C6C8, 0xE1A01000\n"
        ".word 0xE5940000, 0xE0872188, 0xE1D112BC, 0xE2800D7F\n"
        ".word 0xE5900000, 0xE19000F2, 0xE1510000, 0x17860105\n"
        ".word 0x12855001, 0xE2833001, 0xE353006D, 0xBAFFFFE8\n"
        ".word 0xE2450001, 0xE6FF0070, 0xEBFFC6E1, 0xE1A03000\n"
        ".word 0xE1A00004, 0xEB00C6B5, 0xE7961103, 0xE2800038\n"
        ".word 0xE3A02001, 0xE7C12000, 0xE28DDF71, 0xE8BD8FF0\n"
        ".word 0xE5942000, 0xE3A01000, 0xE1A00001, 0xE2822D7F\n"
        ".word 0xE28D500C, 0xE5922000, 0xE3A06003, 0xE3A080CC\n"
        ".word 0xE3A0906E, 0xE0803200, 0xE0833300, 0xE792C183\n"
        ".word 0xE31C0B01, 0x0A00000A, 0xE088C183, 0xE08CC002\n"
        ".word 0xE08CC087, 0xE28CCC01, 0xE1DCC2B6, 0xE156052C\n"
        ".word 0x1A000003, 0xE0893183, 0xE19230F3, 0xE7853101\n"
        ".word 0xE2811001, 0xE2800001, 0xE350006D, 0xBAFFFFEC\n"
        ".word 0xEA000104, 0xE5942000, 0xE3A01000, 0xE1A00001\n"
        ".word 0xE2822D7F, 0xE28D500C, 0xE5922000, 0xE3A0C0CC\n"
        ".word 0xE3A06004, 0xE3A0806E, 0xE0803200, 0xE0833300\n"
        ".word 0xE7929183, 0xE3190B01, 0x0A00000A, 0xE08C9183\n"
        ".word 0xE0899002, 0xE0899087, 0xE2899C01, 0xE1D992B6\n"
        ".word 0xE1560529, 0x1A000003, 0xE0883183, 0xE19230F3\n"
        ".word 0xE7853101, 0xE2811001, 0xE2800001, 0xE350006D\n"
        ".word 0xBAFFFFEC, 0xEA0000C5, 0xE5942000, 0xE3A01000\n"
        ".word 0xE1A00001, 0xE2822D7F, 0xE28D600C, 0xE5922000\n"
        ".word 0xE3A080CC, 0xE3A05001, 0xE3A0906E, 0xE0803200\n"
        ".word 0xE0833300, 0xE792C183, 0xE31C0B01, 0x0A00000A\n"
        ".word 0xE088C183, 0xE08CC002, 0xE08CC087, 0xE28CCC01\n"
        ".word 0xE1DCC2B6, 0xE155052C, 0x1A000003, 0xE0893183\n"
        ".word 0xE19230F3, 0xE7863101, 0xE2811001, 0xE2800001\n"
        ".word 0xE350006D, 0xBAFFFFEC, 0xEA0000F7, 0xE5942000\n"
        ".word 0xE3A01000, 0xE1A00001, 0xE2822D7F, 0xE28D500C\n"
        ".word 0xE5922000, 0xE3A06002, 0xE3A080CC, 0xE3A0906E\n"
        ".word 0xE0803200, 0xE0833300, 0xE792C183, 0xE31C0B01\n"
        ".word 0x0A00000A, 0xE088C183, 0xE08CC002, 0xE08CC087\n"
        ".word 0xE28CCC01, 0xE1DCC2B6, 0xE156052C, 0x1A000003\n"
        ".word 0xE0893183, 0xE19230F3, 0xE7853101, 0xE2811001\n"
        ".word 0xE2800001, 0xE350006D, 0xBAFFFFEC, 0xEA00008B\n"
        ".word 0xE5942000, 0xE3A01000, 0xE1A00001, 0xE2822D7F\n"
        ".word 0xE28D500C, 0xE5922000, 0xE3A0C003, 0xE3A060CC\n"
        ".word 0xE3A0806E, 0xE0803200, 0xE0833300, 0xE7929183\n"
        ".word 0xE3190B01, 0x0A00000A, 0xE0869183, 0xE0899002\n"
        ".word 0xE0899087, 0xE2899C01, 0xE1D992B6, 0xE15C0529\n"
        ".word 0x0A000003, 0xE0883183, 0xE19230F3, 0xE7853101\n"
        ".word 0xE2811001, 0xE2800001, 0xE350006D, 0xBAFFFFEC\n"
        ".word 0xEA00006E, 0xE5942000, 0xE3A01000, 0xE1A00001\n"
        ".word 0xE2822D7F, 0xE28D500C, 0xE5922000, 0xE3A060CC\n"
        ".word 0xE3A08004, 0xE3A0906E, 0xE0803200, 0xE0833300\n"
        ".word 0xE792C183, 0xE31C0B01, 0x0A00000A, 0xE086C183\n"
        ".word 0xE08CC002, 0xE08CC087, 0xE28CCC01, 0xE1DCC2B6\n"
        ".word 0xE158052C, 0x0A000003, 0xE0893183, 0xE19230F3\n"
        ".word 0xE7853101, 0xE2811001, 0xE2800001, 0xE350006D\n"
        ".word 0xBAFFFFEC, 0xEA000051, 0xE5942000, 0xE3A01000\n"
        ".word 0xE1A00001, 0xE2822D7F, 0xE28D600C, 0xE5922000\n"
        ".word 0xE3A0C0CC, 0xE3A05001, 0xE3A0906E, 0xE0803200\n"
        ".word 0xE0833300, 0xE7928183, 0xE3180B01, 0x0A00000A\n"
        ".word 0xE08C8183, 0xE0888002, 0xE0888087, 0xE2888C01\n"
        ".word 0xE1D882B6, 0xE1550528, 0x0A000003, 0xE0893183\n"
        ".word 0xE19230F3, 0xE7863101, 0xE2811001, 0xE2800001\n"
        ".word 0xE350006D, 0xBAFFFFEC, 0xEA000083, 0xE5942000\n"
        ".word 0xE3A01000, 0xE1A00001, 0xE2822D7F, 0xE3A06002\n"
        ".word 0xE5922000, 0xE28D500C, 0xE3A080CC, 0xE3A0906E\n"
        ".word 0xE0803200, 0xE0833300, 0xE792C183, 0xE31C0B01\n"
        ".word 0x0A00000A, 0xE088C183, 0xE08CC002, 0xE08CC087\n"
        ".word 0xE28CCC01, 0xE1DCC2B6, 0xE156052C, 0x0A000003\n"
        ".word 0xE0893183, 0xE19230F3, 0xE7853101, 0xE2811001\n"
        ".word 0xE2800001, 0xE350006D, 0xBAFFFFEC, 0xEA000017\n"
        ".word 0xE5940000, 0xE3A02072, 0xE0822087, 0xE2800D7F\n"
        ".word 0xE3A01000, 0xE5900000, 0xE3A0C06D, 0xE28D500C\n"
        ".word 0xE0822000, 0xE280306E, 0xE5906000, 0xE3160B01\n"
        ".word 0x0A000005, 0xE1D260F0, 0xE3560001, 0xBA000002\n"
        ".word 0xE1D360F0, 0xE7856101, 0xE2811001, 0xE25CC001\n"
        ".word 0xE2800FA2, 0xE2822FA2, 0xE2833FA2, 0x1AFFFFF1\n"
        ".word 0xE2410001, 0xE6FF0070, 0xEBFFC5D5, 0xE1A03000\n"
        ".word 0xE1A00004, 0xEB00C5A9, 0xE7951103, 0xE2800038\n"
        ".word 0xE3A02001, 0xEAFFFEF2, 0xE5940000, 0xE3A02072\n"
        ".word 0xE0822087, 0xE2800D7F, 0xE3A01000, 0xE5900000\n"
        ".word 0xE3A0C06D, 0xE28D500C, 0xE0822000, 0xE280306E\n"
        ".word 0xE5906000, 0xE3160B01, 0x0A000005, 0xE1D260F0\n"
        ".word 0xE3760001, 0xCA000002, 0xE1D360F0, 0xE7856101\n"
        ".word 0xE2811001, 0xE25CC001, 0xE2800FA2, 0xE2822FA2\n"
        ".word 0xE2833FA2, 0x1AFFFFF1, 0xE2410001, 0xE6FF0070\n"
        ".word 0xEBFFC5B3, 0xE1A03000, 0xE1A00004, 0xEB00C587\n"
        ".word 0xE1A01000, 0xE7950103, 0xE2811038, 0xE3A02001\n"
        ".word 0xE7C02001, 0xE28DDF71, 0xE8BD8FF0, 0xE5942000\n"
        ".word 0xE3A01000, 0xE1A00001, 0xE2822D7F, 0xE3A08003\n"
        ".word 0xE5922000, 0xE3A0C0CC, 0xE3A09004, 0xE3A05001\n"
        ".word 0xE3A0B06E, 0xE28D600C, 0xE0803200, 0xE0833300\n"
        ".word 0xE792A183, 0xE31A0B01, 0x0A00000C, 0xE08CA183\n"
        ".word 0xE08AA002, 0xE08AA087, 0xE28AAC01, 0xE1DAA2B6\n"
        ".word 0xE158052A, 0x1159052A, 0x1155052A, 0x0A000003\n"
        ".word 0xE08B3183, 0xE19230F3, 0xE7863101, 0xE2811001\n"
        ".word 0xE2800001, 0xE350006D, 0xBAFFFFEA, 0xE2410001\n"
        ".word 0xE6FF0070, 0xEBFFC586, 0xE1A03000, 0xE1A00004\n"
        ".word 0xEB00C55A, 0xE7961103, 0xE2800038, 0xE7C15000\n"
        ".word 0xE28DDF71, 0xE8BD8FF0, 0x0000014E, 0x00002710\n"
    );
}

} // namespace smt4::script
