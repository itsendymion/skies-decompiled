typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActionSummonAndDismissOthersState {
    unsigned char pad_00[2];
    s16 resource_value;
    unsigned char pad_04[0x40];
    s16 value;
} BattleActionSummonAndDismissOthersState;

typedef struct BattleActionSummonAndDismissOthersObject {
    unsigned char pad_00[0x18];
    u8 flags;
    unsigned char pad_19[0xB];
    BattleActionSummonAndDismissOthersState *state;
} BattleActionSummonAndDismissOthersObject;

typedef struct BattleActionSummonAndDismissOthersSlot {
    unsigned char pad_00[6];
    s16 resource;
    unsigned char pad_08[0x18];
} BattleActionSummonAndDismissOthersSlot;

typedef struct BattleActionSummonAndDismissOthersResource {
    unsigned char pad_00[0x18];
    s16 value;
    unsigned char pad_1A[0xA];
} BattleActionSummonAndDismissOthersResource;

typedef struct BattleActionSummonAndDismissOthersData {
    unsigned char pad_00[0x1C];
    u32 flags;
} BattleActionSummonAndDismissOthersData;

extern BattleActionSummonAndDismissOthersSlot battle_command_records[];
extern BattleActionSummonAndDismissOthersObject *battle_piece_tasks[];
extern s16 battle_slot_characters[];
extern BattleActionSummonAndDismissOthersData *battle_members[];
extern BattleActionSummonAndDismissOthersResource enemy_moves[];
extern s16 battle_turn_wait_bits;

extern void battle_summon_enemy(s16 source, s16 target, int arg2, s8 value);
extern int battle_slot_is_able(s8 index);
extern void battle_board_restore_footprint(int index);

void battle_action_summon_and_dismiss_others(s16 source, s16 target, int arg2, s8 value)
{
    int index;
    BattleActionSummonAndDismissOthersResource *resource;
    s16 resource_value;

    battle_summon_enemy(source, target, arg2, value);
    if (battle_piece_tasks[target]->state->value == -1) {
        return;
    }

    resource = &enemy_moves[(s16)(
        battle_command_records[source].resource + 0x24)];
    resource_value = resource->value;

    for (index = 4; index <= 11; index++) {
        if (battle_slot_is_able((s8)index) != 0 &&
            battle_piece_tasks[index]->state->resource_value != resource_value) {
            battle_slot_characters[index] = -3;
            battle_members[index]->flags |= 0x2000;

            if (source != index) {
                battle_board_restore_footprint(index);
                battle_piece_tasks[index]->flags |= 0x40;
                battle_piece_tasks[index] = 0;
                battle_turn_wait_bits &= ~(1 << index);
                battle_members[index]->flags |= 0x100;
            }
        }
    }
}
