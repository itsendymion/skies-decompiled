typedef signed char s8;

typedef struct Fn80021658State {
    s8 index_00;
} Fn80021658State;

typedef struct Fn80021658Middle {
    char pad_00[0x4C];
    Fn80021658State *state_4C;
} Fn80021658Middle;

typedef struct Fn80021658Object {
    char pad_00[0x24];
    Fn80021658Middle *middle_24;
} Fn80021658Object;

extern Fn80021658Object *battle_character_tasks[];

static inline Fn80021658Object *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn80021658Object *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

Fn80021658Object *battle_character_find_by_id_or_first(s8 index)
{
    Fn80021658Object *object = find_object(index);

    object = object != 0 ? object : find_object(0);
    return object;
}
