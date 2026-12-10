typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct State8006A078 {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} State8006A078;

typedef struct Object8006A078 {
    unsigned char pad_00[0x24];
    State8006A078 *state;
} Object8006A078;

typedef struct Source8006A078 {
    unsigned char pad_00[0x18];
    s32 position;
    u32 flags;
} Source8006A078;

typedef struct Flag20_8006A078 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} Flag20_8006A078;

typedef struct Flag10_8006A078 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} Flag10_8006A078;

extern Object8006A078 *battle_piece_tasks[];
extern Source8006A078 *battle_members[];
extern Flag20_8006A078 battle_command_records[];
extern Flag10_8006A078 battle_slots[];

void battle_action_revive_full_hp(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->state->position = -1;

    if (!(battle_members[index]->flags & 0x2100)) {
        battle_piece_tasks[index]->state->value = -1;
        return;
    }

    battle_piece_tasks[index]->state->value = value;
    battle_piece_tasks[index]->state->position = battle_members[index]->position;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
