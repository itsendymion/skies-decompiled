typedef signed char s8;

typedef struct BattleCharacterFindByClassData {
    s8 index;
} BattleCharacterFindByClassData;

typedef struct BattleCharacterFindByClassInner {
    char pad_00[0x10];
    char *path_10;
    char pad_14[0x38];
    BattleCharacterFindByClassData *data_4C;
} BattleCharacterFindByClassInner;

typedef struct BattleCharacterFindByClassObject {
    char pad_00[0x24];
    BattleCharacterFindByClassInner *inner_24;
} BattleCharacterFindByClassObject;

extern BattleCharacterFindByClassObject *battle_character_tasks[12];
extern s8 battle_name_classify_six_pairs(char *path);

s8 battle_character_find_by_class(s8 value)
{
    s8 index;

    for (index = 0; index < 12; index++) {
        BattleCharacterFindByClassObject *object = battle_character_tasks[index];

        if (object != 0) {
            BattleCharacterFindByClassInner *inner = object->inner_24;

            if (value == battle_name_classify_six_pairs(inner->path_10 + 0xC)) {
                return inner->data_4C->index;
            }
        }
    }

    return -1;
}
