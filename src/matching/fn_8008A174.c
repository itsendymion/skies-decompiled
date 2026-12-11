typedef signed char s8;
typedef unsigned int u32;

typedef struct BattleEnemySlotChooseTargetRecord {
    char pad_00[0x1C];
    u32 flags;
} BattleEnemySlotChooseTargetRecord;

typedef struct BattleEnemySlotChooseTargetState {
    int state;
    s8 value;
    char pad_05[0x1B];
} BattleEnemySlotChooseTargetState;

extern BattleEnemySlotChooseTargetRecord* battle_members[];
extern BattleEnemySlotChooseTargetState battle_command_records[];

extern int battle_board_pick_first_valid_candidate(int index, int mode);
extern int battle_piece_validate_candidate(int index, int value);

int battle_enemy_slot_choose_target(int index) {
    int result;
    int value;

    if ((battle_members[index]->flags & 0x800) != 0) {
        result = battle_board_pick_first_valid_candidate(index, 3);
        if (result == -1) {
            battle_command_records[index].value = result;
            return 0;
        }

        battle_command_records[index].value = result;
        return 2;
    }

    value = battle_command_records[index].value;
    if (value != -1 && value <= 3 && battle_piece_validate_candidate(index, value) != 0) {
        battle_command_records[index].value = value;
        return 2;
    }

    result = battle_board_pick_first_valid_candidate(index, 1);
    if (result == -1) {
        battle_command_records[index].value = -1;
        return 0;
    }

    battle_command_records[index].value = result;
    return 2;
}
