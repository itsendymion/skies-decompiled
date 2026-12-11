typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct BattleCommandHitReactionOneState {
    u32 state_00;
    char pad_04[2];
    s16 value_06;
    char pad_08[0x18];
} BattleCommandHitReactionOneState;

typedef struct BattleCommandHitReactionOneInner {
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
} BattleCommandHitReactionOneInner;

typedef struct BattleCommandHitReactionOneOuter {
    char pad_00[0x24];
    BattleCommandHitReactionOneInner *inner_24;
} BattleCommandHitReactionOneOuter;

typedef struct BattleCommandHitReactionOneRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleCommandHitReactionOneRecord;

typedef struct BattleCommandHitReactionOneSlot {
    char pad_00[9];
    u8 field_09;
    char pad_0A[6];
} BattleCommandHitReactionOneSlot;

extern BattleCommandHitReactionOneState battle_command_records[];
extern BattleCommandHitReactionOneOuter *battle_piece_tasks[];
extern BattleCommandHitReactionOneSlot battle_slots[];
extern BattleCommandHitReactionOneRecord *battle_members[];

extern s32 battle_resource_class_byte(s32 index);
extern s32 battle_item_class_byte(s32 index);
extern s32 battle_weapon_class_byte(s32 index);
extern s32 battle_slot_is_able(s8 index);
extern void battle_slot_apply_command_to_target(s16 index);

/* Applies the hit reaction of attacker arg0's command to slot `index`.
   The effect class comes from the command kind's table (kind 3/8: 0).
   Live targets flagged 0x40 ignore listed classes (state_50 = 5); other
   live ones react (flag 0x20, state 4, battle_slot_apply_command_to_target). */
void battle_command_hit_reaction_one(s32 arg0, s32 index) {
    s32 value;

    /* `value` is only set for kinds 2, 3, 5, 8 and 12, the kinds
       battle_slot_resolve_command_against_target routes here. */
    switch (battle_command_records[arg0].state_00) {
    case 3:
    case 8:
        value = 0;
        break;
    case 5:
        value = battle_item_class_byte(battle_command_records[arg0].value_06);
        break;
    case 12:
        /* Kind 12 indexes the table with the slot, then with the result
           (battle_slot_command_resource_byte uses value_06 instead). */
        value = battle_resource_class_byte(battle_resource_class_byte(arg0));
        break;
    case 2:
        value = battle_weapon_class_byte(battle_command_records[arg0].value_06);
        break;
    }

    if (battle_slot_is_able((s8)index) != 0) {
        if ((battle_members[index]->flags_1C & 0x40) != 0) {
            switch (value) {
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 26:
            case 62:
            case 68:
            case 69:
            case 70:
            case 71:
            case 72:
            case 73:
                battle_piece_tasks[index]->inner_24->state_50 = 5;
                return;
            }
        }

        battle_piece_tasks[index]->inner_24->flags_04 |= 0x20;
        battle_piece_tasks[index]->inner_24->state_50 = 4;
        battle_slot_apply_command_to_target((s16)index);
        if (arg0 != index) {
            battle_slots[index].field_09 = 0;
        }
        return;
    }

    /* Inactive but present target: classes 27/28/39/47 still react;
       others clear the target fields 0x3C..0x4A. */
    if (battle_members[index] != 0 && battle_piece_tasks[index] != 0) {
        switch (value) {
        case 27:
        case 28:
        case 39:
        case 47:
            battle_slot_apply_command_to_target((s16)index);
            if (arg0 != index) {
                battle_slots[index].field_09 = 0;
            }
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
