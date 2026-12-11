typedef signed char s8;

typedef struct BattleCharacterIdExistsState {
    s8 index_00;
} BattleCharacterIdExistsState;

typedef struct BattleCharacterIdExistsMiddle {
    char pad_00[0x4C];
    BattleCharacterIdExistsState *state_4C;
} BattleCharacterIdExistsMiddle;

typedef struct BattleCharacterIdExistsObject {
    char pad_00[0x24];
    BattleCharacterIdExistsMiddle *middle_24;
} BattleCharacterIdExistsObject;

extern BattleCharacterIdExistsObject *battle_character_tasks[];

int battle_character_id_exists(s8 index) {
    s8 i;

    for (i = 0; i < 14; i++) {
        BattleCharacterIdExistsObject *object = battle_character_tasks[i];

        if (object != 0 && object->middle_24->state_4C->index_00 == index) {
            return 1;
        }
    }

    return 0;
}
