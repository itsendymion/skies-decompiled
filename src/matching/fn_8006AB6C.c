typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct State8006AB6C {
    unsigned char pad_00[0x46];
    s16 value;
} State8006AB6C;

typedef struct Object8006AB6C {
    unsigned char pad_00[0x24];
    State8006AB6C *state;
} Object8006AB6C;

typedef struct Source8006AB6C {
    unsigned char pad_00[0x1C];
    u32 flags;
    unsigned char pad_20[0x22];
    s16 linkedValue;
} Source8006AB6C;

typedef struct Status8006AB6C {
    unsigned char pad_00[8];
    s8 value;
    unsigned char pad_09[7];
} Status8006AB6C;

extern Object8006AB6C *battle_piece_tasks[];
extern Source8006AB6C *battle_members[];
extern Status8006AB6C battle_slots[];

extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_linked_effect_or_damage(s32 arg0, s16 index, s32 arg2, s8 value)
{
    Source8006AB6C *source;
    s32 slot = index;
    Object8006AB6C **objects = battle_piece_tasks;
    Source8006AB6C **sources = battle_members;
    State8006AB6C *state = objects[slot]->state;
    source = sources[slot];

    if (source->linkedValue != 0 && !(source->flags & 0x40)) {
        state->value = value;
        battle_slots[slot].value = 5;
    } else {
        value = 0;
        battle_action_damage(arg0, index, arg2, value);
        state->value = -1;
    }
}
