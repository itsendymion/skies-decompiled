typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleGridCharacterAtVector {
    f32 x;
    f32 y;
    f32 z;
} BattleGridCharacterAtVector;

typedef struct BattleGridCharacterAtState {
    char pad_00[0xEC];
    u32 flags_EC;
} BattleGridCharacterAtState;

typedef struct BattleGridCharacterAtMiddle {
    char pad_00[0x4C];
    BattleGridCharacterAtState *state_4C;
} BattleGridCharacterAtMiddle;

typedef struct BattleGridCharacterAtObject {
    char pad_00[0x24];
    BattleGridCharacterAtMiddle *middle_24;
} BattleGridCharacterAtObject;

typedef struct BattleGridCharacterAtGlobals {
    char pad_00[0x14];
    s8 grid[9][9];
} BattleGridCharacterAtGlobals;

extern BattleGridCharacterAtGlobals battle_state;
extern BattleGridCharacterAtObject *battle_character_find_by_id(s8 index);

int battle_grid_character_at(BattleGridCharacterAtVector *vector, s8 mode) {
    f32 offset = 67.5f;
    f32 scale = 15.0f;
    s16 x = (s16)((offset + vector->x) / scale);
    s16 z = (s16)((offset + vector->z) / scale);
    s8 index;
    BattleGridCharacterAtObject *object;
    BattleGridCharacterAtState *state;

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
