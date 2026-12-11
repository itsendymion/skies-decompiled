typedef signed char s8;
typedef signed short s16;

typedef struct BattleActionHoldTargetState {
    unsigned char pad_00[0x3C];
    int resource_value;
    unsigned char pad_40[4];
    s16 value;
} BattleActionHoldTargetState;

typedef struct BattleActionHoldTargetObject {
    unsigned char pad_00[0x24];
    BattleActionHoldTargetState *state;
} BattleActionHoldTargetObject;

typedef struct BattleActionHoldTargetSlot {
    unsigned char pad_00[6];
    s16 resource;
    unsigned char pad_08[0x18];
} BattleActionHoldTargetSlot;

typedef struct BattleActionHoldTargetResource {
    unsigned char pad_00[0x18];
    s16 value;
    unsigned char pad_1A[0xA];
} BattleActionHoldTargetResource;

typedef struct BattleActionHoldTargetData {
    unsigned char pad_00[0x1C];
    int flags;
} BattleActionHoldTargetData;

extern BattleActionHoldTargetSlot battle_command_records[];
extern BattleActionHoldTargetObject *battle_piece_tasks[];
extern BattleActionHoldTargetData *battle_members[];
extern BattleActionHoldTargetResource enemy_moves[];

void battle_action_hold_target(s16 slot, s16 index, int unused2, s8 value)
{
    BattleActionHoldTargetResource *resource =
        &enemy_moves[(s16)(battle_command_records[slot].resource + 0x24)];

    battle_piece_tasks[slot]->state->value = value;
    battle_piece_tasks[slot]->state->resource_value = resource->value;
    battle_members[index]->flags |= 0x01000000;
    battle_members[index]->flags |= 0x00000400;
    battle_members[index]->flags |= 0x00040000;
    (void)unused2;
}
