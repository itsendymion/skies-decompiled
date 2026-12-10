typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct State8006A114 {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} State8006A114;

typedef struct Object8006A114 {
    unsigned char pad_00[0x24];
    State8006A114 *state;
} Object8006A114;

typedef struct Source8006A114 {
    unsigned char pad_00[0x18];
    s32 position;
    u32 flags;
} Source8006A114;

typedef struct Flag20_8006A114 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} Flag20_8006A114;

typedef struct Flag10_8006A114 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} Flag10_8006A114;

extern Object8006A114 *battle_piece_tasks[];
extern Source8006A114 *battle_members[];
extern Flag20_8006A114 battle_command_records[];
extern Flag10_8006A114 battle_slots[];

extern void battle_action_status_roll(int arg0, s16 index, int arg2, s8 value);

void battle_action_revive_roll_half_hp(int arg0, s16 index, int arg2, s8 value)
{
    State8006A114 *state;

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
