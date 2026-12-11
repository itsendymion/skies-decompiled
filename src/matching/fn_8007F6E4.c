typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct BattleCommandAttackHitReactionOneState {
    u32 state_00;
    char pad_04[2];
    s16 value_06;
    char pad_08[0x18];
} BattleCommandAttackHitReactionOneState;

typedef struct BattleCommandAttackHitReactionOneInner {
    char pad_00[4];
    u32 flags_04;
    char pad_08[0x34];
    s32 field_3C;
    s32 field_40;
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
    char pad_4C[4];
    s8 state_50;
} BattleCommandAttackHitReactionOneInner;

typedef struct BattleCommandAttackHitReactionOneOuter {
    char pad_00[0x24];
    BattleCommandAttackHitReactionOneInner *inner_24;
} BattleCommandAttackHitReactionOneOuter;

typedef struct BattleCommandAttackHitReactionOneRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleCommandAttackHitReactionOneRecord;

typedef struct BattleCommandAttackHitReactionOneSlot {
    char pad_00[9];
    u8 field_09;
    char pad_0A[6];
} BattleCommandAttackHitReactionOneSlot;

extern BattleCommandAttackHitReactionOneState battle_command_records[];
extern BattleCommandAttackHitReactionOneOuter *battle_piece_tasks[];
extern BattleCommandAttackHitReactionOneSlot battle_slots[];
extern BattleCommandAttackHitReactionOneRecord *battle_members[];

extern s32 battle_weapon_class_byte(s32 index);
extern s32 battle_slot_is_able(s8 index);
extern void battle_slot_apply_command_to_target(s16 index);

/* Kind 1 counterpart of battle_command_hit_reaction_one, class read via battle_weapon_class_byte. Live
   targets flagged 8, or an attacker flagged 0x200, give state_50 = 5.
   Others react (flag 0x20, state 4, battle_slot_apply_command_to_target), except targets flagged
   0x18, which get state 5 with cleared fields. */
void battle_command_attack_hit_reaction_one(s32 arg0, s32 index) {
    s32 value;

    if (battle_slot_is_able((s8)index) != 0 &&
        (battle_members[index]->flags_1C & 8) != 0) {
        battle_piece_tasks[index]->inner_24->state_50 = 5;
        return;
    }

    if (battle_slot_is_able((s8)arg0) != 0 &&
        (battle_members[arg0]->flags_1C & 0x200) != 0) {
        if (battle_piece_tasks[index] != 0) {
            battle_piece_tasks[index]->inner_24->state_50 = 5;
        }
        return;
    }

    if (battle_slot_is_able((s8)index) != 0) {
        if ((battle_members[index]->flags_1C & 0x40) != 0) {
            value = battle_weapon_class_byte(battle_command_records[arg0].value_06);
            switch (value) {
            case 3:
            case 5:
            case 7:
            case 9:
            case 11:
            case 12:
            case 14:
            case 26:
                battle_piece_tasks[index]->inner_24->state_50 = 5;
                return;
            case 4:
            case 8:
            case 10:
            case 13:
            case 62:
            case 68:
            case 69:
            case 70:
            case 71:
            case 72:
            case 73:
                break;
            }
        }

        battle_piece_tasks[index]->inner_24->flags_04 |= 0x20;
        battle_piece_tasks[index]->inner_24->state_50 = 4;
        if ((battle_members[index]->flags_1C & 0x18) == 0) {
            battle_slot_apply_command_to_target((s16)index);
            if (arg0 != index) {
                battle_slots[index].field_09 = 0;
            }
        } else {
            battle_piece_tasks[index]->inner_24->state_50 = 5;
            battle_piece_tasks[index]->inner_24->field_3C = 0;
            battle_piece_tasks[index]->inner_24->field_40 = 0;
            battle_piece_tasks[index]->inner_24->field_44 = -1;
            battle_piece_tasks[index]->inner_24->field_46 = -1;
            battle_piece_tasks[index]->inner_24->field_48 = -1;
            battle_piece_tasks[index]->inner_24->field_4A = -1;
        }
        return;
    }

    if (battle_members[index] != 0 && battle_piece_tasks[index] != 0) {
        value = battle_weapon_class_byte(battle_command_records[arg0].value_06);
        switch (value) {
        case 27:
        case 28:
        case 47:
            if ((battle_members[index]->flags_1C & 0x18) == 0) {
                battle_slot_apply_command_to_target((s16)index);
                if (arg0 != index) {
                    battle_slots[index].field_09 = 0;
                }
                break;
            }
            battle_piece_tasks[index]->inner_24->state_50 = 5;
            battle_piece_tasks[index]->inner_24->field_3C = 0;
            battle_piece_tasks[index]->inner_24->field_40 = 0;
            battle_piece_tasks[index]->inner_24->field_44 = -1;
            battle_piece_tasks[index]->inner_24->field_46 = -1;
            battle_piece_tasks[index]->inner_24->field_48 = -1;
            battle_piece_tasks[index]->inner_24->field_4A = -1;
            break;
        default:
            battle_piece_tasks[index]->inner_24->field_3C = 0;
            battle_piece_tasks[index]->inner_24->field_40 = 0;
            battle_piece_tasks[index]->inner_24->field_44 = -1;
            battle_piece_tasks[index]->inner_24->field_46 = -1;
            battle_piece_tasks[index]->inner_24->field_48 = -1;
            battle_piece_tasks[index]->inner_24->field_4A = -1;
            break;
        }
    }
}
