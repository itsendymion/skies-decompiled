typedef signed char s8;

typedef struct Fn80021728State {
    s8 index_00;
} Fn80021728State;

typedef struct Fn80021728Middle {
    char pad_00[0x4C];
    Fn80021728State *state_4C;
} Fn80021728Middle;

typedef struct Fn80021728Object {
    char pad_00[0x24];
    Fn80021728Middle *middle_24;
} Fn80021728Object;

extern Fn80021728Object *battle_character_tasks[];

int battle_character_id_exists(s8 index) {
    s8 i;

    for (i = 0; i < 14; i++) {
        Fn80021728Object *object = battle_character_tasks[i];

        if (object != 0 && object->middle_24->state_4C->index_00 == index) {
            return 1;
        }
    }

    return 0;
}
