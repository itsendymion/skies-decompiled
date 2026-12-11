typedef signed char s8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct BattleCommandAttackApplyHitReactionsInner {
    char pad_00[0x1C];
    s32 field_1C;
    char pad_20[0x1C];
    s32 field_3C;
    s32 field_40;
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
    char pad_4C[4];
    s8 state_50;
} BattleCommandAttackApplyHitReactionsInner;

typedef struct BattleCommandAttackApplyHitReactionsOuter {
    char pad_00[0x24];
    BattleCommandAttackApplyHitReactionsInner *inner_24;
} BattleCommandAttackApplyHitReactionsOuter;

typedef struct BattleCommandAttackApplyHitReactionsRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleCommandAttackApplyHitReactionsRecord;

extern BattleCommandAttackApplyHitReactionsOuter *battle_piece_tasks[];
extern BattleCommandAttackApplyHitReactionsRecord *battle_members[];

extern s32 battle_slot_is_able(s8 index);
extern void battle_command_attack_hit_reaction_one(s32 arg0, s32 index);
extern void battle_slot_apply_command_to_target(s16 index);
extern s32 flags_count_set_of_22(void);

/* Command kind 1 counterpart of battle_command_apply_hit_reactions: applies battle_command_attack_hit_reaction_one to the
   targets chosen by `type`. Types 0 and 5 call battle_slot_apply_command_to_target directly
   (type 5 on the attacker unless flagged 0x18). Returns 0 while a target
   is not idle. */
s32 battle_command_attack_apply_hit_reactions(s32 arg0, s32 index, s32 type, s32 mode) {
    s32 result = 0;
    s32 i;
    s32 flags;

    switch (type) {
    case 1:
    case 3:
        if (battle_piece_tasks[index]->inner_24->state_50 != 3 &&
            battle_piece_tasks[index]->inner_24->state_50 != 1) {
            break;
        }
        result = 1;
        battle_command_attack_hit_reaction_one(arg0, index);
        break;

    case 0:
        result = 1;
        battle_slot_apply_command_to_target((s16)index);
        break;

    case 5:
        if ((battle_members[arg0]->flags_1C & 0x18) == 0) {
            battle_slot_apply_command_to_target((s16)arg0);
        } else {
            battle_piece_tasks[arg0]->inner_24->field_3C = 0;
            battle_piece_tasks[arg0]->inner_24->field_40 = 0;
            battle_piece_tasks[arg0]->inner_24->field_44 = -1;
            battle_piece_tasks[arg0]->inner_24->field_46 = -1;
            battle_piece_tasks[arg0]->inner_24->field_48 = -1;
            battle_piece_tasks[arg0]->inner_24->field_4A = -1;
        }
        result = 1;
        break;

    case 2:
        for (i = 0; i <= 3; i++) {
            if (battle_slot_is_able((s8)i) != 0 &&
                battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                battle_piece_tasks[i]->inner_24->state_50 != 1) {
                goto done;
            }
        }
        for (i = 0; i <= 3; i++) {
            battle_command_attack_hit_reaction_one(arg0, i);
        }
        result = 1;
        break;

    case 4:
        for (i = 4; i <= 11; i++) {
            if (battle_slot_is_able((s8)i) != 0 &&
                battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                battle_piece_tasks[i]->inner_24->state_50 != 1) {
                goto done;
            }
        }
        for (i = 4; i <= 11; i++) {
            battle_command_attack_hit_reaction_one(arg0, i);
        }
        result = 1;
        break;

    case 6:
        if (mode == 8) {
            flags = flags_count_set_of_22();
            if (flags & 0xFF00) {
                for (i = 0; i <= 3; i++) {
                    if (battle_slot_is_able((s8)i) != 0 &&
                        battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                        battle_piece_tasks[i]->inner_24->state_50 != 1) {
                        goto done;
                    }
                }
                for (i = 0; i <= 3; i++) {
                    battle_command_attack_hit_reaction_one(arg0, i);
                }
            }

            if (flags & 0xFF) {
                for (i = 4; i <= 11; i++) {
                    if (battle_slot_is_able((s8)i) != 0 &&
                        battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                        battle_piece_tasks[i]->inner_24->state_50 != 1) {
                        goto done;
                    }
                }
                for (i = 4; i <= 11; i++) {
                    battle_command_attack_hit_reaction_one(arg0, i);
                }
            }
            result = 1;
        } else {
            for (i = 0; i <= 11; i++) {
                if (battle_slot_is_able((s8)i) != 0 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 1) {
                    goto done;
                }
            }
            for (i = 0; i <= 11; i++) {
                battle_command_attack_hit_reaction_one(arg0, i);
            }
            result = 1;
        }
        break;

    default:
        if (type >= 0x20 && type < 0x60) {
            for (i = 4; i <= 11; i++) {
                if (battle_slot_is_able((s8)i) != 0 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 1) {
                    goto done;
                }
            }
            for (i = 4; i <= 11; i++) {
                battle_command_attack_hit_reaction_one(arg0, i);
            }
            result = 1;
        } else if (type >= 0x60) {
            for (i = 0; i <= 3; i++) {
                if (battle_slot_is_able((s8)i) != 0 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 1) {
                    goto done;
                }
            }
            for (i = 0; i <= 3; i++) {
                battle_command_attack_hit_reaction_one(arg0, i);
            }
            result = 1;
        } else {
            result = 1;
        }
        break;
    }

done:
    return result;
}
