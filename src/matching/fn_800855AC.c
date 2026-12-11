typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePartySlotChooseTargetRecord {
    char pad_00[0x1C];
    u32 flags;
} BattlePartySlotChooseTargetRecord;

typedef struct BattlePartySlotChooseTargetStatus {
    int state;
    s8 value;
    char pad_05;
    short timer;
    char pad_08[0x18];
} BattlePartySlotChooseTargetStatus;

typedef struct BattlePartySlotChooseTargetState {
    char pad_00[0x14];
    s8 state;
} BattlePartySlotChooseTargetState;

typedef struct BattlePartySlotChooseTargetObject {
    char pad_00[0x24];
    BattlePartySlotChooseTargetState* state;
} BattlePartySlotChooseTargetObject;

extern BattlePartySlotChooseTargetRecord* battle_members[];
extern BattlePartySlotChooseTargetStatus battle_command_records[];
extern BattlePartySlotChooseTargetObject* battle_piece_tasks[];

extern int battle_board_pick_first_valid_candidate(int index, int mode);
extern int battle_slot_is_able(int index);
extern int battle_piece_validate_candidate(int index, int value);
extern int battle_piece_moves_twice(int index);

int battle_party_slot_choose_target(int index) {
    int result;
    s8 value;

    if ((battle_members[index]->flags & 0x800) != 0) {
        result = (s8)battle_board_pick_first_valid_candidate(index, 3);
        if (result == -1) {
            battle_command_records[index].timer = 1;
            return 0;
        }

        battle_command_records[index].value = result;
        return 2;
    }

    value = battle_command_records[index].value;
    if (value != -1 && value > 3 && battle_slot_is_able((u8)value) != 0) {
        if (battle_piece_validate_candidate(index, value) != 0) {
            if (battle_piece_moves_twice(index) == 0 &&
                battle_piece_tasks[index]->state->state <= 4) {
                return 1;
            }
        }

        battle_command_records[index].timer = 1;
        return 1;
    }

    result = (s8)battle_board_pick_first_valid_candidate(index, 2);
    if (result == -1) {
        battle_command_records[index].timer = 1;
        return 0;
    }

    battle_command_records[index].value = result;
    return 2;
}
