typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionReviveRollHalfHpState {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} BattleActionReviveRollHalfHpState;

typedef struct BattleActionReviveRollHalfHpObject {
    unsigned char pad_00[0x24];
    BattleActionReviveRollHalfHpState *state;
} BattleActionReviveRollHalfHpObject;

typedef struct BattleActionReviveRollHalfHpSource {
    unsigned char pad_00[0x18];
    s32 position;
    u32 flags;
} BattleActionReviveRollHalfHpSource;

typedef struct BattleActionReviveRollHalfHpFlag20 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} BattleActionReviveRollHalfHpFlag20;

typedef struct BattleActionReviveRollHalfHpFlag10 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} BattleActionReviveRollHalfHpFlag10;

extern BattleActionReviveRollHalfHpObject *battle_piece_tasks[];
extern BattleActionReviveRollHalfHpSource *battle_members[];
extern BattleActionReviveRollHalfHpFlag20 battle_command_records[];
extern BattleActionReviveRollHalfHpFlag10 battle_slots[];

extern void battle_action_status_roll(int arg0, s16 index, int arg2, s8 value);

void battle_action_revive_roll_half_hp(int arg0, s16 index, int arg2, s8 value)
{
    BattleActionReviveRollHalfHpState *state;

    battle_piece_tasks[index]->state->position = -1;

    if (!(battle_members[index]->flags & 0x2100)) {
        battle_piece_tasks[index]->state->value = -1;
        return;
    }

    battle_action_status_roll(arg0, index, arg2, value);
    state = battle_piece_tasks[index]->state;

    if (state->value != -1) {
        state->position = battle_members[index]->position / 2;
        battle_command_records[index].active = 1;
        battle_slots[index].active = 1;
    }
}
