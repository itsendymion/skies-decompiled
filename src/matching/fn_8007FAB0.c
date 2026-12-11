typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct BattleSlotResolveCommandAgainstTargetState {
    u32 state_00;
    char pad_04[2];
    s16 value_06;
    char pad_08[0x18];
} BattleSlotResolveCommandAgainstTargetState;

typedef struct BattleSlotResolveCommandAgainstTargetInner {
    char pad_00[4];
    u32 flags_04;
    char pad_08[0x48];
    s8 state_50;
} BattleSlotResolveCommandAgainstTargetInner;

typedef struct BattleSlotResolveCommandAgainstTargetOuter {
    char pad_00[0x24];
    BattleSlotResolveCommandAgainstTargetInner *inner_24;
} BattleSlotResolveCommandAgainstTargetOuter;

typedef struct BattleSlotResolveCommandAgainstTargetRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleSlotResolveCommandAgainstTargetRecord;

typedef struct BattleSlotResolveCommandAgainstTargetSlot {
    char pad_00[9];
    u8 field_09;
    char pad_0A[6];
} BattleSlotResolveCommandAgainstTargetSlot;

extern BattleSlotResolveCommandAgainstTargetState battle_command_records[];
extern BattleSlotResolveCommandAgainstTargetOuter *battle_piece_tasks[];
extern BattleSlotResolveCommandAgainstTargetSlot battle_slots[];
extern BattleSlotResolveCommandAgainstTargetRecord *battle_members[];

extern s32 battle_weapon_class_byte(s32 index);
extern s32 battle_move_targeting_code(s32 index);
extern s32 battle_command_apply_hit_reactions(s32 arg0, s32 index, s32 type, s32 mode);
extern s32 battle_command_attack_apply_hit_reactions(s32 arg0, s32 index, s32 type, s32 mode);
extern void battle_slot_apply_command_to_target(s16 index);

/* Resolves slot arg0's executed command against target `index`
   (-1 = self if flag 0x400000, else done). Kind 2 with class 0x2F reacts
   all party members; kinds 2/3/5/8/12 use battle_command_apply_hit_reactions and kind 1
   battle_command_attack_apply_hit_reactions. Returns 1 when done, 0 while waiting. */
s32 battle_slot_resolve_command_against_target(s32 arg0, s32 index) {
    s32 result = 0;
    s32 state;
    s32 i;
    u8 type;

    /* The acting slot enters state_50 = 3. */
    battle_piece_tasks[arg0]->inner_24->state_50 = 3;

    if (index == -1) {
        if ((battle_members[arg0]->flags_1C & 0x00400000) != 0) {
            index = arg0;
        } else {
            return 1;
        }
    }

    state = battle_command_records[arg0].state_00;
    type = battle_move_targeting_code(arg0);

    switch (state) {
    case 2:
        if (battle_weapon_class_byte(battle_command_records[arg0].value_06) == 0x2F) {
            for (i = 0; i <= 3; i++) {
                if (battle_piece_tasks[i] != 0 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 3 &&
                    battle_piece_tasks[i]->inner_24->state_50 != 1) {
                    goto done;
                }
            }

            for (i = 0; i <= 3; i++) {
                if (battle_piece_tasks[i] != 0) {
                    battle_piece_tasks[i]->inner_24->flags_04 |= 0x20;
                    battle_piece_tasks[i]->inner_24->state_50 = 4;
                    battle_slot_apply_command_to_target((s16)i);
                    if (arg0 != i) {
                        battle_slots[i].field_09 = 0;
                    }
                }
            }
            result = 1;
        } else {
            result = battle_command_apply_hit_reactions(arg0, index, type, state);
        }
        break;

    case 3:
    case 5:
    case 8:
    case 12:
        result = battle_command_apply_hit_reactions(arg0, index, type, state);
        break;

    case 1:
        result = battle_command_attack_apply_hit_reactions(arg0, index, type, state);
        break;
    }

done:
    return result;
}
