typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct State8006AC68 {
    char pad_00[0x3C];
    s32 position;
    char pad_40[4];
    s16 value;
    s16 pending;
    s16 lower;
    s16 upper;
} State8006AC68;

typedef struct Object8006AC68 {
    char pad_00[0x24];
    State8006AC68 *state;
} Object8006AC68;

typedef struct Source8006AC68 {
    char pad_00[0x14];
    s32 position;
    char pad_18[4];
    u32 flags;
} Source8006AC68;

extern Object8006AC68 *battle_piece_tasks[];
extern Source8006AC68 *battle_members[];

extern void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_status_roll_then_damage_61d0(s32 arg0, s16 index, s32 arg2, s32 value)
{
    s32 slot = index;
    Object8006AC68 **objects = battle_piece_tasks;
    Source8006AC68 **sources = battle_members;
    State8006AC68 *state = objects[slot]->state;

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
