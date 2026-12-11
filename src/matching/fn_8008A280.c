typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleEnemySlotTargetForCommandRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleEnemySlotTargetForCommandRecord;

typedef struct BattleEnemySlotTargetForCommandState {
    int state_00;
    s8 value_04;
    char pad_05[0x1B];
} BattleEnemySlotTargetForCommandState;

extern BattleEnemySlotTargetForCommandRecord *battle_members[];
extern BattleEnemySlotTargetForCommandState battle_command_records[];

extern int battle_board_pick_first_candidate(int index, int flags);
extern int battle_move_targeting_code(int index);
extern int battle_slot_is_able(s8 index);
extern void debug_print_compiled_out(const char *format, ...);
extern char battle_enemy_target_error[];
extern char battle_enemy_target_error2[];

int battle_enemy_slot_target_for_command(int index)
{
    s8 value;
    int result;

    value = battle_command_records[index].value_04;
    if ((battle_members[index]->flags_1C & 0x800) != 0) {
        value = (s8)battle_board_pick_first_candidate(index, 3);
        if (value == -1) {
            for (;;) {
                debug_print_compiled_out(battle_enemy_target_error);
            }
        }

        battle_command_records[index].value_04 = value;
        return 2;
    }

    result = (u8)battle_move_targeting_code(index);
    if (result == 3 || (result >= 0x20 && result < 0x40)) {
        if (value != -1 && value > 3 && battle_slot_is_able(value) != 0) {
            return 1;
        }

        value = (s8)battle_board_pick_first_candidate(index, 2);
        if (value == -1) {
            battle_command_records[index].value_04 = (s8)index;
            return 2;
        }

        battle_command_records[index].value_04 = value;
        return 2;
    }

    if (result == 1 || (result >= 0x60 && result < 0xC8)) {
        if (value != -1 && value <= 3 && battle_slot_is_able(value) != 0) {
            battle_command_records[index].value_04 = value;
            return 1;
        }

        value = (s8)battle_board_pick_first_candidate(index, 1);
        if (value == -1) {
            for (;;) {
                debug_print_compiled_out(battle_enemy_target_error2);
            }
        }

        battle_command_records[index].value_04 = value;
        return 2;
    }

    return 1;
}
