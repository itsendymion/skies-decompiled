typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80018398Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80018398Vector;

typedef struct Fn80018398State {
    char pad_00[0xEC];
    u32 flags_EC;
} Fn80018398State;

typedef struct Fn80018398Middle {
    char pad_00[0x4C];
    Fn80018398State *state_4C;
} Fn80018398Middle;

typedef struct Fn80018398Object {
    char pad_00[0x24];
    Fn80018398Middle *middle_24;
} Fn80018398Object;

typedef struct Fn80018398Globals {
    char pad_00[0x14];
    s8 grid[9][9];
} Fn80018398Globals;

extern Fn80018398Globals battle_state;
extern Fn80018398Object *battle_character_find_by_id(s8 index);

int battle_grid_character_at(Fn80018398Vector *vector, s8 mode) {
    f32 offset = 67.5f;
    f32 scale = 15.0f;
    s16 x = (s16)((offset + vector->x) / scale);
    s16 z = (s16)((offset + vector->z) / scale);
    s8 index;
    Fn80018398Object *object;
    Fn80018398State *state;

    if (x < 0 || z < 0 || x >= 9 || z >= 9) {
        return -1;
    }

    index = battle_state.grid[x][z];
    if (index < 0) {
        return (u8)index;
    }

    object = battle_character_find_by_id(index);
    if (object == 0) {
        return (u8)battle_state.grid[x][z];
    }

    state = object->middle_24->state_4C;
    if (mode == 0) {
        if ((state->flags_EC & 0x00400000) != 0) {
            return -1;
        }
        return (u8)battle_state.grid[x][z];
    }

    return (u8)battle_state.grid[x][z];
}
