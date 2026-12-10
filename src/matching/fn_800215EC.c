typedef signed char s8;

typedef struct Fn800215ECState {
    s8 index_00;
} Fn800215ECState;

typedef struct Fn800215ECMiddle {
    char pad_00[0x4C];
    Fn800215ECState *state_4C;
} Fn800215ECMiddle;

typedef struct Fn800215ECObject {
    char pad_00[0x24];
    Fn800215ECMiddle *middle_24;
} Fn800215ECObject;

extern Fn800215ECObject *battle_character_tasks[];

Fn800215ECObject *battle_character_find_by_id(s8 index) {
    s8 i;

    for (i = 0; i < 14; i++) {
        Fn800215ECObject *object = battle_character_tasks[i];

        if (object != 0 && object->middle_24->state_4C->index_00 == index) {
            return battle_character_tasks[i];
        }
    }

    return 0;
}
