typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePartySlotTargetForCommandRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattlePartySlotTargetForCommandRecord;

typedef struct BattlePartySlotTargetForCommandState {
    int state_00;
    s8 value_04;
    char pad_05[0x1B];
} BattlePartySlotTargetForCommandState;

extern BattlePartySlotTargetForCommandRecord *battle_members[];
extern BattlePartySlotTargetForCommandState battle_command_records[];

extern int battle_board_pick_first_candidate(int index, int flags);
extern int battle_move_targeting_code(int index);
extern int battle_slot_is_able(s8 index);
extern int battle_current_slot_command_resource_byte_discard(void);

int battle_party_slot_target_for_command(int index)
{
    int result;
    s8 value;

    if ((battle_members[index]->flags_1C & 0x800) != 0) {
        value = (s8)battle_board_pick_first_candidate(index, 3);
        if (value == -1) {
            return 0;
        }

        battle_command_records[index].value_04 = value;
        return 2;
    }

    result = (u8)battle_move_targeting_code(index);
    if (result == 3 || (result >= 0x20 && result < 0x40)) {
        value = battle_command_records[index].value_04;
        if (value != -1 && value > 3 && battle_slot_is_able(value) != 0) {
            return 1;
        }

        value = (s8)battle_board_pick_first_candidate(index, 2);
        if (value == -1) {
            return 0;
        }

        battle_command_records[index].value_04 = value;
        return 2;
    }

    if (result == 1 || (result >= 0x60 && result < 0xC8)) {
        value = battle_command_records[index].value_04;
        if (value != -1) {
            result = battle_current_slot_command_resource_byte_discard();
            if ((u8)(result - 0x1B) <= 1 || (s8)result == 0x2F) {
                return 1;
            }

            if (battle_slot_is_able(value) != 0) {
                return 1;
            }
        }

        battle_command_records[index].value_04 = (s8)index;
        return 2;
    }

    return 1;
}
