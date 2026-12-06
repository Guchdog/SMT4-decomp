#include "script/script_blocks.h"

namespace {

using smt4::script::ScriptActor;
using smt4::script::ScriptActorState;
using smt4::script::ScriptBattleContext;
using smt4::script::ScriptBattleWork;
using smt4::script::ScriptCommandInput;
using smt4::script::ScriptCommandRow;
using smt4::script::ScriptSlot;
using smt4::script::script_vm_func_0027eb98;

constexpr s32 kActorCount = 0x6D;
constexpr u32 kActorSelected = 0x400u;

}  // namespace

extern "C" {

u16 camp_func_002475e4(u16* out, ScriptBattleWork* work, ScriptCommandInput* input);
void battle_func_003d0e18(ScriptBattleContext* ctx,
                          ScriptCommandInput* input,
                          s32 value,
                          s32* out_flag,
                          s32* out_result);
ScriptCommandRow* camp_func_002b4854(s32 unit_id);
s32 script_vm_func_003c8608();
void script_vm_func_003d11f8(ScriptBattleContext* ctx, s32 flag);
s32 script_vm_func_0023ec3c(u32 count_minus_one);
void* ui_func_00293c98();
void script_vm_func_003d038c(ScriptBattleContext* ctx, s32 mode);
void script_vm_func_003cf3d4(ScriptBattleContext* ctx);
void script_vm_func_00229b2c(ScriptBattleContext* ctx);
void script_vm_func_003cfa28(ScriptBattleContext* ctx);

void h18_0024c828_candidate(void* ctx_raw, s32 mode, s32 param) {
    auto* ctx = static_cast<ScriptBattleContext*>(ctx_raw);
    s32 out_flag = 0;
    s32 out_result = 0;

    ScriptSlot* slot = script_vm_func_0027eb98(ctx);
    ScriptActorState* state = slot->actor;

    switch (state->command_id) {
    case 1: {
        const u32 flags = script_vm_func_0027eb98(ctx)->input->flags;
#ifdef MUTANT_INVERT_CASE1_POLARITY
        out_flag = (flags & 0x10u) != 0 ? 1 : 0;
#else
        out_flag = (flags & 0x10u) == 0 ? 1 : 0;
#endif
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        u16 result = 0;
        camp_func_002475e4(&result, ctx->work, current->input);
        out_result = result != 0 ? 1 : 0;
        break;
    }
    case 2:
    case 3: {
        const s16 unit_id = script_vm_func_0027eb98(ctx)->actor->unit_id;
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        battle_func_003d0e18(ctx, current->input, unit_id, &out_flag, &out_result);
        break;
    }
    case 8: {
        const s16 unit_id = script_vm_func_0027eb98(ctx)->actor->unit_id;
        ScriptCommandRow* row = camp_func_002b4854(unit_id);
        if (row->target_count != 0) {
            ScriptSlot* current = script_vm_func_0027eb98(ctx);
            battle_func_003d0e18(ctx, current->input, row->target_count, &out_flag, &out_result);
        } else {
            ScriptSlot* current = script_vm_func_0027eb98(ctx);
            const u32 flags = current->input->flags;
            out_flag = (flags & 0x10u) != 0 ? 1 : 0;
            out_result = (row->flags & 0x80u) != 0 ? 1 : 0;
        }
        break;
    }
    case 11: {
        ScriptSlot* current = script_vm_func_0027eb98(ctx);
        out_flag = (current->input->flags & 0x10u) != 0 ? 1 : 0;
        out_result = 0;
        break;
    }
    default:
        break;
    }

    const s32 polarity = out_flag;
    ScriptActor* actors = ctx->work->actors;
    for (s32 i = 0; i < kActorCount; ++i) {
        ScriptActor& actor = actors[i];
        if (actor.slot < 0) {
            continue;
        }
        const u32 flags = actor.flags;
        if ((flags & 1u) == 0 || (flags & 0x40u) != 0) {
            continue;
        }
        if (polarity == 1) {
            if ((flags & 0x10u) != 0) {
                actor.flags = flags | kActorSelected;
            }
        } else if ((flags & 0x10u) == 0) {
            if ((flags & 0x20u) == 0 || script_vm_func_003c8608() != 0) {
                actor.flags = flags | kActorSelected;
            }
        }
    }

#ifdef MUTANT_SKIP_EARLY_OUT_RESULT_2
    if (out_result == 1) {
#else
    if (out_result == 1 || out_result == 2) {
#endif
        script_vm_func_003d11f8(ctx, out_flag);
        return;
    }

    s32 candidates[kActorCount];
    s32 count = 0;

    switch (mode) {
    case 0:
        return;

    case 1: {
        const s32 roll = script_vm_func_0023ec3c(0x63);
        s32 selected = 0;
        for (s32 i = 0; i < kActorCount; ++i) {
            if ((actors[i].flags & kActorSelected) != 0) {
                ++selected;
            }
        }
        if (selected >= 3) {
            if (roll < 0x1E) {
                script_vm_func_003d038c(ctx, 3);
            } else if (roll < 0x41) {
                script_vm_func_003d038c(ctx, 2);
            } else {
                script_vm_func_003cfa28(ctx);
            }
        } else {
            u8* ui = static_cast<u8*>(ui_func_00293c98());
            const u16 panel = *reinterpret_cast<u16*>(ui + 0x1FC4);
            if (panel != 2) {
                script_vm_func_003cf3d4(ctx);
#ifdef MUTANT_MODE1_WRONG_PANEL_THRESHOLD
            } else if (roll < 0x1E) {
#else
            } else if (roll < 0x28) {
#endif
                script_vm_func_003d038c(ctx, 2);
            } else {
                script_vm_func_003cfa28(ctx);
            }
        }
        return;
    }

    case 2:
        script_vm_func_003cf3d4(ctx);
        return;

    case 3:
        script_vm_func_00229b2c(ctx);
        return;

    case 4:
        script_vm_func_003cfa28(ctx);
        return;

    case 5: {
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
            script_vm_func_003cf3d4(ctx);
            return;
        }
        slot = script_vm_func_0027eb98(ctx);
        slot->selected[candidates[count - 1]] = 1;
        return;
    }

    case 6: {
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
            script_vm_func_003cf3d4(ctx);
            return;
        }
        slot = script_vm_func_0027eb98(ctx);
        slot->selected[candidates[count - 1]] = 1;
        return;
    }

    case 7:
    case 9: {
        const u16 mask = static_cast<u16>(1u << param);
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && (actor.party_mask & mask) != 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 8:
    case 10: {
        const u16 mask = static_cast<u16>(1u << param);
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && (actor.party_mask & mask) == 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;
    }

    case 11:
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && (actor.flags & 0x20u) != 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 12:
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && (actor.flags & 0x20u) == 0) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 13:
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.target_id == static_cast<u16>(param)) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 14:
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 &&
                actor.target_id != static_cast<u16>(param)) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 15: {
        const u16 index = script_vm_func_0027eb98(ctx)->actor_index;
        ScriptSlot* target = script_vm_func_0027eb98(ctx);
        target->selected[index] = 1;
        return;
    }

    case 16: {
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
        const u16 wanted = mode == 17 ? 3 : mode == 18 ? 4 : mode == 19 ? 1 : 2;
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
        const u16 unwanted = mode == 21 ? 3 : mode == 22 ? 4 : mode == 23 ? 1 : 2;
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
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && actor.group[param] >= 1) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 26:
        for (s32 i = 0; i < kActorCount; ++i) {
            ScriptActor& actor = actors[i];
            if ((actor.flags & kActorSelected) != 0 && actor.group[param] <= -1) {
                candidates[count++] = actor.slot;
            }
        }
        break;

    case 27:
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

    const s32 index =
        script_vm_func_0023ec3c(static_cast<u32>(count - 1) & 0xFFFFu);
    slot = script_vm_func_0027eb98(ctx);
    slot->selected[candidates[index]] = 1;
}

}  // extern "C"
