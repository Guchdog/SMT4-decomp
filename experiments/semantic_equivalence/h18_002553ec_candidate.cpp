#include <cstdint>
#include "types.h"

namespace {

struct BattleActionView {
    u8 pad_000[4];
    u8 kind;                // +0x04
    u8 flags;               // +0x05
    u8 pad_006[2];
    void* actor;            // +0x08
    BattleActionView* next; // +0x0C
    u8 pad_010[4];
    void* record;           // +0x14
    u32 field_18;           // +0x18
    u8 pad_01c[8];
    s16 field_24;           // +0x24
    u32 field_28;           // +0x28
    u8 pad_02c[4];
    f32 field_30;           // +0x30
    u8 pad_034[0x18];
    u32 field_4c;           // +0x4C
};

static_assert(offsetof(BattleActionView, kind) == 0x04);
static_assert(offsetof(BattleActionView, flags) == 0x05);
static_assert(offsetof(BattleActionView, actor) == 0x08);
static_assert(offsetof(BattleActionView, next) == 0x0C);
static_assert(offsetof(BattleActionView, record) == 0x14);
static_assert(offsetof(BattleActionView, field_18) == 0x18);
static_assert(offsetof(BattleActionView, field_24) == 0x24);
static_assert(offsetof(BattleActionView, field_28) == 0x28);
static_assert(offsetof(BattleActionView, field_30) == 0x30);
static_assert(offsetof(BattleActionView, field_4c) == 0x4C);

struct BattleActionManagerView {
    u8 pad_000[8];
    BattleActionView* head; // +0x08
};

static_assert(offsetof(BattleActionManagerView, head) == 0x08);

struct BattleActorRecordView {
    u8 pad_000[0x50];
    u32 flags_50;           // +0x50
    u8 pad_054[8];
    s32 offset_5c;          // +0x5C
    u8 pad_060[2];
    s16 id_62;              // +0x62
    u8 pad_064[0x94];
    u32 flags_f8;           // +0xF8
    u8 pad_fc[0x18];
};

static_assert(offsetof(BattleActorRecordView, flags_50) == 0x50);
static_assert(offsetof(BattleActorRecordView, offset_5c) == 0x5C);
static_assert(offsetof(BattleActorRecordView, id_62) == 0x62);
static_assert(offsetof(BattleActorRecordView, flags_f8) == 0xF8);
static_assert(sizeof(BattleActorRecordView) == 0x114);

struct BattleEffectRowView {
    u8 pad_000[0x0A];
    u16 field_0a;           // +0x0A
};

static_assert(sizeof(BattleEffectRowView) == 0x0C);
static_assert(offsetof(BattleEffectRowView, field_0a) == 0x0A);

struct ScriptSlotView {
    u8 pad_000[0x59C];
    u8 action_latched;      // +0x59C
};

static_assert(offsetof(ScriptSlotView, action_latched) == 0x59C);

constexpr u32 kBattleActionManagerSlot = 0x00434290u;
constexpr u32 kScriptVmContextSlot = 0x0043427Cu;
constexpr u32 kBattleGlobalSlot = 0x00435D18u;
constexpr u32 kBattleEffectRowsAddr = 0x00439960u;
constexpr u32 kBattleSortComparator = 0x0019D6B4u;

inline BattleActionManagerView* GetActionManager() {
    return *reinterpret_cast<BattleActionManagerView* const*>(kBattleActionManagerSlot);
}

inline void* GetScriptVmContext() {
    return *reinterpret_cast<void* const*>(kScriptVmContextSlot);
}

inline u8* GetBattleGlobal() {
    return *reinterpret_cast<u8* const*>(kBattleGlobalSlot);
}

} // namespace

extern "C" {
s32 script_vm_func_00255318(s32 id, s32 r1, s32 r2, s32 r3);
s32 script_vm_func_00255398(s32 id);
ScriptSlotView* script_vm_func_0027eb98(void* vm_ctx);
BattleActionView* btlActionReflect_func_00226b2c(BattleActionManagerView* manager,
                                                 s32 x, s32 y, void* actor,
                                                 s32 stack_word);
s32 battle_func_00226948(s32 position, void* actor, BattleActorRecordView* rec);
s32 battle_func_0022686c(s32 position, void* actor, BattleActorRecordView* rec,
                         s32 arg);
s32 battle_func_00226a60(s32 position, s32 zero, void* actor,
                         BattleActorRecordView* rec, s32 a, s32 b, s32 c,
                         u32 f_bits, s32 flag);
s32 battle_func_003bd310(void* value);
s32 battle_func_003de10c(s32 position, void* actor, BattleActorRecordView* rec,
                         s32 arg, s32 one_a, s32 one_b);
void* ui_func_00293c98();
s32 ui_func_00282b94(void* ui, s32 id);
s32 ui_func_0027dca0(void* ui, s32 id);
s32 ui_func_0027dd20(void* ui, BattleActorRecordView* rec);
s32 battle_func_002934d4(void* context);
s32 battle_func_00250800(s32 a, s32 b, u32 command, s32 d, s32 e, s32 f,
                         s32 g);
void camp_func_0029c0fc(s32 a, s32 b);
void camp_func_002b7f08(void* base, s32 count, s32 size, u32 comparator);
} // extern "C"

static inline BattleActionView* NewAction(s32 position, void* actor, s32 stack_word) {
    return btlActionReflect_func_00226b2c(GetActionManager(), position, 0, actor, stack_word);
}

extern "C" s32 h18_002553ec_candidate(
    s32 base, void* actor, BattleActorRecordView* attack, u32 a3,
    s32 arg4, s32 arg5, s32 arg6, s32 arg7,
    s32 arg8, s32 arg9, s32 arg10, s32 arg11,
    s32 arg12, s32 arg13, s32 arg14, s32 arg15,
    s32 arg16, s32 arg17, s32 arg18, s32 arg19,
    s32 arg20, s32 arg21, s32 arg22, u32 arg23_bits,
    s32 arg24) {
    (void)arg6;
    (void)arg10;

    s32 success = 0;
    const s32 attack_flags = (attack->flags_50 & 0x10u) >> 4;
    u8* ui = static_cast<u8*>(ui_func_00293c98());
    const BattleEffectRowView* rows =
        reinterpret_cast<const BattleEffectRowView*>(kBattleEffectRowsAddr) +
        static_cast<u32>(arg12);
    const s32 effect_arg = ui_func_00282b94(ui, attack->id_62);
    s32 allow_emit = 1;

    BattleActorRecordView* unit_table =
        *reinterpret_cast<BattleActorRecordView**>(ui + 0x1E98);

    if (attack->id_62 >= 0x6D) {
        success = 1;
        goto final_entry;
    }

    if (arg14 == 0) {
        script_vm_func_00255318(attack->id_62, 0, 1, 0);
    }

    if (arg11 == 1) {
        battle_func_003de10c(base + arg15, actor, attack, arg12, 1, 1);
        goto post_notify;
    }

    if (arg9 != 0) {
        const s32 position = base + arg20;
        BattleActionView* action = NewAction(static_cast<s16>(position + 1), actor, position + 1);
        action->kind = 0x13;
        action->record = attack;
        action->field_4c = static_cast<u32>(arg9);

        action = NewAction(static_cast<s16>(position + 1), actor, position + 1);
        action->kind = 8;
        action->record = attack;
        action->field_28 = static_cast<u32>(arg9);

        action = NewAction(static_cast<s16>(position), actor, 1);
        action->kind = 0x1D;
        action->record = attack;
        action->field_28 = 1;
        action->field_4c = static_cast<u32>(arg9);

        if (battle_func_003bd310(reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(arg9))) == 0) {
            allow_emit = 0;
        }
    }

    if (attack_flags != 0) {
        s32 eligible = 0;
        for (s32 i = 0; i < 0x6D; ++i) {
            BattleActorRecordView* unit = unit_table + i;
            if ((unit->flags_50 & 1u) == 0 || (unit->flags_50 & 2u) == 0 ||
                (unit->flags_50 & 0x10u) == 0) {
                continue;
            }
            if ((unit->flags_f8 & 2u) != 0) {
                continue;
            }
            ++eligible;
        }

        const s32 raw = *reinterpret_cast<s16*>(ui + 0x1E84);
        const s32 product = raw * 0x6667;
        s32 threshold = static_cast<s8>((product >> 18) - (product >> 31));
        if (threshold < 3) {
            threshold = 3;
        }
        const s32 scaled = static_cast<s32>(
            static_cast<f32>(raw + threshold) *
            static_cast<f32>(arg7) / static_cast<f32>(arg8));
        s32 clamped = static_cast<s8>(scaled);
        if (clamped < threshold) {
            clamped = threshold;
        }
        const s32 remaining = eligible - clamped;
        eligible = (remaining > 0) ? static_cast<s8>(remaining) : 0;

        if (eligible > 0) {
            ScriptSlotView* slot = script_vm_func_0027eb98(GetScriptVmContext());
            slot->action_latched = 1;

            if (arg12 == 0) {
                u8* global = GetBattleGlobal() + 0x3000;
                *reinterpret_cast<u32*>(global + 0x28) |= 0x8000u;
            }

            BattleActorRecordView* candidates[0x36];
            s32 count = 0;
            for (s32 i = 4; i < 0x36; ++i) {
                BattleActorRecordView* unit = unit_table + i;
                if ((unit->flags_50 & 1u) == 0 ||
                    (unit->flags_50 & 0x10u) == 0 ||
                    (unit->flags_50 & 2u) == 0) {
                    continue;
                }
                if ((unit->flags_f8 & 2u) != 0 ||
                    (unit->flags_f8 & 4u) != 0) {
                    continue;
                }
                if (unit->id_62 == attack->id_62) {
                    continue;
                }
                candidates[count++] = unit;
            }

            camp_func_002b7f08(candidates, static_cast<s8>(count), 4,
                               kBattleSortComparator);

            for (s32 i = 0; i < eligible && i < 0x32; ++i) {
                candidates[i]->flags_f8 |= 4u;
            }
        }
    }

    if (attack_flags != 0) {
        u8* speed_block = ui + 0x2F00;
        u8* counter = ui + 0x2C00 + 0x304;
        for (s32 i = 4; i < 0x36; ++i) {
            BattleActorRecordView* unit = unit_table + i;
            if ((unit->flags_50 & 1u) == 0 ||
                (unit->flags_50 & 0x10u) == 0 ||
                (unit->flags_50 & 2u) == 0) {
                continue;
            }
            if ((unit->flags_f8 & 2u) != 0) {
                continue;
            }
            if (unit->id_62 == attack->id_62 ||
                (unit->flags_f8 & 4u) == 0) {
                continue;
            }

            *counter = static_cast<u8>(speed_block[4] + 1);
            const s32 position = base + arg15;

            if (arg12 == 0 || arg12 == 1) {
                unit->flags_f8 |= 2u;
                BattleActionView* action = NewAction(
                    static_cast<s16>(unit->offset_5c + position), actor, 0);
                action->kind = 0x13;
                action->record = unit;
                action->field_4c = 0;

                battle_func_00226948(unit->offset_5c + position, actor, unit);

                action = NewAction(
                    static_cast<s16>(attack->offset_5c + base + 5), actor, 0);
                action->kind = 0x1B;
            } else if (static_cast<u32>(arg12) <= 14u) {
                unit->flags_f8 |= 2u;
                BattleActionView* action = NewAction(
                    static_cast<s16>(unit->offset_5c + position), actor, 0);
                action->kind = 0x13;
                action->record = unit;
                action->field_4c = 0;

                if (arg12 == 9) {
                    battle_func_0022686c(unit->offset_5c + position, actor,
                                         unit, arg12);
                } else {
                    const s32 position_field = unit->offset_5c + position;
                    if ((unit->flags_50 & 1u) != 0) {
                        BattleActionManagerView* manager = GetActionManager();
                        BattleActionView* node = manager->head;
                        bool found = false;
                        while (node != nullptr) {
                            if (node->kind == 0x25 &&
                                node->actor == actor &&
                                node->record == unit) {
                                found = true;
                                break;
                            }
                            node = node->next;
                        }
                        if (!found) {
                            action = NewAction(static_cast<s16>(position_field), actor, 0);
                            void* ui2 = ui_func_00293c98();
                            const s32 table = ui_func_0027dca0(ui2, unit->id_62);
                            void* ui3 = ui_func_00293c98();
                            s32 lane = ui_func_0027dd20(ui3, unit);
                            if (lane < 0) {
                                lane = 0;
                            }
                            action->kind = 0x25;
                            action->record = unit;
                            action->field_28 = static_cast<u32>(arg12);
                            const s32 row = table + (lane << 2);
                            action->field_24 = *reinterpret_cast<const s16*>(
                                static_cast<std::uintptr_t>(row + 0xC));
                        }
                    }
                }

                const u16 extra = rows->field_0a;
                action = NewAction(
                    static_cast<s16>(unit->offset_5c + extra + position),
                    actor, 0);
                action->kind = 0x17;
                action->field_28 = static_cast<u32>(arg12);
            }
        }
    }

post_notify:
    script_vm_func_00255318(attack->id_62, 1, 1, 0);
    if (success != 0) {
        goto final_entry;
    }

    if (arg16 >= 0 && allow_emit != 0) {
        const s32 position = static_cast<s16>(arg16 + base);
        BattleActionView* action = NewAction(position, actor, position);
        action->kind = 0x12;
        action->record = attack;
        action->field_30 = 1.0f;
        action->field_4c = a3;
        action->field_24 = static_cast<s16>(arg22);

        if (attack_flags != 0) {
            for (s32 i = 4; i < 0x36; ++i) {
                BattleActorRecordView* unit = unit_table + i;
                if ((unit->flags_50 & 1u) == 0 ||
                    (unit->flags_50 & 0x10u) == 0 ||
                    (unit->flags_50 & 2u) == 0) {
                    continue;
                }
                if (unit->id_62 == attack->id_62) {
                    continue;
                }
                action = NewAction(position, actor, position);
                action->kind = 0x12;
                action->record = unit;
                action->field_30 = 1.0f;
                action->field_4c = a3;
                action->field_24 = static_cast<s16>(arg22);
            }
        }

        if (battle_func_002934d4(ui) != 0) {
            battle_func_00250800(0, 0, 0x010001A0u, 0, 1, 0, 0);
        }
    }

    if (arg17 >= 0 && effect_arg != 0 && arg19 >= 0) {
        BattleActionView* action = NewAction(
            static_cast<s16>(arg17 + base), actor, 0);
        action->kind = 6;
        action->field_18 = static_cast<u32>(effect_arg);
        action->field_28 = static_cast<u32>(arg19);
    }

final_entry:
    {
        const s32 position = base + arg18 + arg14;
        const s32 bank = static_cast<s16>(position);
        const s32 neg_sl = -arg4;
        const s32 neg_arg5 = -arg5;
        const s32 flag = (arg13 != 0) ? 1 : 0;
        BattleActionView* action = nullptr;

        if (arg4 < 0) {
            if (arg5 < 0) {
                goto after_positions;
            }
            if (success == 0 && arg16 >= 0 && arg24 != 0) {
                battle_func_00226a60(position, 0, actor, attack, arg5, 0, 1,
                                     arg23_bits, flag);
                action = NewAction(bank, actor, arg5);
                action->kind = 0x32;
            }
            goto second_action;
        }

        if (arg5 < 0) {
            if (success == 0 && arg16 >= 0 && arg24 != 0) {
                battle_func_00226a60(position, 0, actor, attack, arg4, 0, 0,
                                     arg23_bits, flag);
                action = NewAction(bank, actor, arg4);
                action->kind = 0x32;
            }
            action = NewAction(bank, actor, arg4);
            action->kind = 0x1C;
            action->record = attack;
            action->field_28 = 0;
            action->field_4c = static_cast<u32>(neg_sl);
            goto after_positions;
        }

        if (success == 0 && arg16 >= 0 && arg24 != 0) {
            battle_func_00226a60(position, 0, actor, attack, arg4, arg5, 4,
                                 arg23_bits, flag);
            action = NewAction(bank, actor, arg4);
            action->kind = 0x32;
        }
        action = NewAction(bank, actor, 0);
        action->kind = 0x1C;
        action->record = attack;
        action->field_28 = 0;
        action->field_4c = static_cast<u32>(neg_sl);

    second_action:
        action = NewAction(bank, actor, 0);
        action->kind = 0x1C;
        action->record = attack;
        action->field_28 = 1;
        action->field_4c = static_cast<u32>(neg_arg5);

    after_positions:
        (void)action;
    }

    if (arg13 == 1 && success == 0 && a3 != 0) {
        const s32 bank = static_cast<s16>(base + arg18 + arg14);
        if (a3 == 1) {
            BattleActionView* action = NewAction(bank, actor, 0);
            action->kind = 7;
            action->record = attack;
            action->field_28 = 2;
            action->field_24 = static_cast<s16>(
                script_vm_func_00255398(attack->id_62) - 1);
            action->flags |= 4u;
        } else if (a3 == 2) {
            BattleActionView* action = NewAction(bank, actor, 0);
            action->kind = 7;
            action->record = attack;
            action->field_28 = 1;
            action->field_24 = static_cast<s16>(
                script_vm_func_00255398(attack->id_62) - 1);
            action->flags |= 4u;
        }
    }

    if (arg21 != 0 && arg4 >= 0 && effect_arg != 0) {
        const u32 flags = *reinterpret_cast<const u32*>(
            static_cast<std::uintptr_t>(effect_arg));
        if ((flags & 0x10u) != 0) {
            camp_func_0029c0fc(6, arg4);
        } else if ((flags & 0x0Au) != 0) {
            camp_func_0029c0fc(7, arg4);
        }
    }

    return 1;
}
