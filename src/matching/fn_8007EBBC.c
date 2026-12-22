typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef int s32;

typedef struct BattleCommandApplyHitReactionsInner {
    char pad_00[0x50];
    s8 state_50;
} BattleCommandApplyHitReactionsInner;

typedef struct BattleCommandApplyHitReactionsOuter {
    char pad_00[0x24];
    BattleCommandApplyHitReactionsInner *inner_24;
} BattleCommandApplyHitReactionsOuter;

typedef struct BattleCommandApplyHitReactionsState {
    char pad_00[0x6];
    s16 value_06;
    char pad_08[0x18];
} BattleCommandApplyHitReactionsState;

typedef struct BattleCommandApplyHitReactionsRecord {
    char pad_00[0x9];
    u8 field_09;
    char pad_0A[0x6];
} BattleCommandApplyHitReactionsRecord;

extern BattleCommandApplyHitReactionsState battle_command_records[];
extern BattleCommandApplyHitReactionsOuter *battle_piece_tasks[];
extern BattleCommandApplyHitReactionsRecord battle_slots[];

extern s32 battle_slot_is_able(s8 index);
extern void battle_command_hit_reaction_one(s32 arg0, s32 index);
extern s32 flags_count_set_of_22(void);

/* Applies a command's hit reaction (battle_command_hit_reaction_one) to its targets for
   command kinds 2/3/5/8/12. `type` is the battle_move_targeting_code code: 0/5 the target
   at once, 1/3 the target once idle, 2/0x60+ the party, 4/0x20..0x5F the
   enemies, 6 all.
   Returns 0 while a target is not yet idle (state_50 1 or 3), else 1. */
s32 battle_command_apply_hit_reactions(s32 arg0, s32 index, s32 type, s32 mode) {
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
        /* Command id 0x53 leaves the target in state 5 and sets slot byte +9. */
        if (battle_command_records[arg0].value_06 == 0x53) {
            battle_command_hit_reaction_one(arg0, index);
            battle_piece_tasks[index]->inner_24->state_50 = 5;
            battle_slots[index].field_09 = 1;
        } else {
            battle_command_hit_reaction_one(arg0, index);
        }
        break;

    case 0:
        result = 1;
        battle_command_hit_reaction_one(arg0, index);
        break;

    case 5:
        battle_command_hit_reaction_one(arg0, index);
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
            battle_command_hit_reaction_one(arg0, i);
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
            battle_command_hit_reaction_one(arg0, i);
        }
        result = 1;
        break;

    case 6:
        /* Kind 8: flags_count_set_of_22 counts entries, 0x100 per nonzero flag_group_classes
           byte and 1 per zero byte; each nonzero half selects one group. */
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
                    battle_command_hit_reaction_one(arg0, i);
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
                    battle_command_hit_reaction_one(arg0, i);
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
                battle_command_hit_reaction_one(arg0, i);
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
                battle_command_hit_reaction_one(arg0, i);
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
                battle_command_hit_reaction_one(arg0, i);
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
