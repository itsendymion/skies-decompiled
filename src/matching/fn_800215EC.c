typedef signed char s8;

typedef struct BattleCharacterFindByIdState {
    s8 index_00;
} BattleCharacterFindByIdState;

typedef struct BattleCharacterFindByIdMiddle {
    char pad_00[0x4C];
    BattleCharacterFindByIdState *state_4C;
} BattleCharacterFindByIdMiddle;

typedef struct BattleCharacterFindByIdObject {
    char pad_00[0x24];
    BattleCharacterFindByIdMiddle *middle_24;
} BattleCharacterFindByIdObject;

extern BattleCharacterFindByIdObject *battle_character_tasks[];

BattleCharacterFindByIdObject *battle_character_find_by_id(s8 index) {
    s8 i;

    for (i = 0; i < 14; i++) {
        BattleCharacterFindByIdObject *object = battle_character_tasks[i];

        if (object != 0 && object->middle_24->state_4C->index_00 == index) {
            return battle_character_tasks[i];
        }
    }

    return 0;
}
