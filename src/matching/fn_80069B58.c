typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleActionRolledResultBothState {
    unsigned char pad_00[0x3C];
    s32 result;
    unsigned char pad_40[4];
    s16 value;
} BattleActionRolledResultBothState;

typedef struct BattleActionRolledResultBothObject {
    unsigned char pad_00[0x24];
    BattleActionRolledResultBothState *state;
} BattleActionRolledResultBothObject;

typedef struct BattleActionRolledResultBothSlot {
    unsigned char pad_00[6];
    s16 resource;
    unsigned char pad_08[0x18];
} BattleActionRolledResultBothSlot;

typedef struct BattleActionRolledResultBothData {
    unsigned char pad_00[0x1C];
    s8 mode;
    unsigned char pad_1D[3];
    unsigned char pad_20[0x64];
    s16 value_84;
} BattleActionRolledResultBothData;

typedef struct BattleActionRolledResultBothResource {
    unsigned char pad_00[0x1C];
    u8 mode;
    unsigned char pad_1D[7];
} BattleActionRolledResultBothResource;

extern BattleActionRolledResultBothSlot battle_command_records[];
extern BattleActionRolledResultBothObject *battle_piece_tasks[];
extern BattleActionRolledResultBothData *battle_members[];
extern BattleActionRolledResultBothResource enemy_moves[];

extern s32 battle_roll_scaled_amount(s32 angle, s8 mode, BattleActionRolledResultBothData *source,
                       BattleActionRolledResultBothData *target);

void battle_action_rolled_result_both(s16 source, s16 target, int unused2, s8 value)
{
    BattleActionRolledResultBothResource *resource;
    s32 result;

    resource = &enemy_moves[
        (s16)(battle_command_records[source].resource + 0x24)];
    result = battle_roll_scaled_amount(
        (s16)(battle_members[source]->value_84 * 2), resource->mode,
        battle_members[source], battle_members[target]);
    battle_piece_tasks[source]->state->result = result;
    battle_piece_tasks[target]->state->result = result;
    battle_piece_tasks[target]->state->value = value;
    (void)unused2;
}
