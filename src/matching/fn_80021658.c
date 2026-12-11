typedef signed char s8;

typedef struct BattleCharacterFindByIdOrFirstState {
    s8 index_00;
} BattleCharacterFindByIdOrFirstState;

typedef struct BattleCharacterFindByIdOrFirstMiddle {
    char pad_00[0x4C];
    BattleCharacterFindByIdOrFirstState *state_4C;
} BattleCharacterFindByIdOrFirstMiddle;

typedef struct BattleCharacterFindByIdOrFirstObject {
    char pad_00[0x24];
    BattleCharacterFindByIdOrFirstMiddle *middle_24;
} BattleCharacterFindByIdOrFirstObject;

extern BattleCharacterFindByIdOrFirstObject *battle_character_tasks[];

static inline BattleCharacterFindByIdOrFirstObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterFindByIdOrFirstObject *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

BattleCharacterFindByIdOrFirstObject *battle_character_find_by_id_or_first(s8 index)
{
    BattleCharacterFindByIdOrFirstObject *object = find_object(index);

    object = object != 0 ? object : find_object(0);
    return object;
}
