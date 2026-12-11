typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionStatusRollThenDamage61d0State {
    char pad_00[0x3C];
    s32 position;
    char pad_40[4];
    s16 value;
    s16 pending;
    s16 lower;
    s16 upper;
} BattleActionStatusRollThenDamage61d0State;

typedef struct BattleActionStatusRollThenDamage61d0Object {
    char pad_00[0x24];
    BattleActionStatusRollThenDamage61d0State *state;
} BattleActionStatusRollThenDamage61d0Object;

typedef struct BattleActionStatusRollThenDamage61d0Source {
    char pad_00[0x14];
    s32 position;
    char pad_18[4];
    u32 flags;
} BattleActionStatusRollThenDamage61d0Source;

extern BattleActionStatusRollThenDamage61d0Object *battle_piece_tasks[];
extern BattleActionStatusRollThenDamage61d0Source *battle_members[];

extern void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_status_roll_then_damage_61d0(s32 arg0, s16 index, s32 arg2, s32 value)
{
    s32 slot = index;
    BattleActionStatusRollThenDamage61d0Object **objects = battle_piece_tasks;
    BattleActionStatusRollThenDamage61d0Source **sources = battle_members;
    BattleActionStatusRollThenDamage61d0State *state = objects[slot]->state;

    if (sources[slot]->flags & 0x61D0) {
        state->value = -1;
        state->position = -1;
        value = 0;
    } else {
        battle_action_status_roll(arg0, index, arg2, value);
        state->pending = state->value;
        if (state->value == -1) {
            value = 0;
        }
    }

    battle_action_damage(arg0, index, arg2, value);

    if (sources[slot]->position - objects[slot]->state->position <= 0) {
        state->value = 0;
        state->pending = -1;
        state->lower = -1;
        state->upper = -1;
    }
}
