typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleSlotCommandResourceByteState {
    s32 state;
    s8 selector;
    s8 pad_05;
    s16 value_06;
    char pad_08[0x18];
} BattleSlotCommandResourceByteState;

extern BattleSlotCommandResourceByteState battle_command_records[];
extern s8 acting_battle_slot;
extern u8 magic_records[];
extern u8 enemy_moves[];
extern u8 item_records[];

s32 battle_slot_command_resource_byte(s16 index) {
    if (index == battle_command_records[(s8)acting_battle_slot].selector &&
        battle_command_records[(s8)acting_battle_slot].state == 3) {
        return 0;
    }

    switch (battle_command_records[index].state) {
    case 3:
        return 0;

    case 1:
    case 2:
    case 8: {
        s16 value = battle_command_records[index].value_06;

        if (index < 4) {
            return (s8)magic_records[value * 0x30 + 0x15];
        }
        return (s8)enemy_moves[value * 0x24 + 0x16];
    }

    case 5:
        return (s8)item_records[battle_command_records[index].value_06 * 0x24 - 0x21AE];

    case 12:
        return (s8)enemy_moves[battle_command_records[index].value_06 * 0x24 + 0x526];

    default:
        return 0;
    }
}
