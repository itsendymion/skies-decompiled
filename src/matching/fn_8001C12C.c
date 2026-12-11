typedef signed char s8;
typedef signed short s16;

typedef struct BattleSideWithCharactersLeftData {
    char pad_00[0x06];
    s16 state_06;
} BattleSideWithCharactersLeftData;

typedef struct BattleSideWithCharactersLeftInner {
    char pad_00[0x10];
    char *path_10;
    char pad_14[0x38];
    BattleSideWithCharactersLeftData *data_4C;
} BattleSideWithCharactersLeftInner;

typedef struct BattleSideWithCharactersLeftObject {
    char pad_00[0x24];
    BattleSideWithCharactersLeftInner *inner_24;
} BattleSideWithCharactersLeftObject;

extern BattleSideWithCharactersLeftObject *battle_character_tasks[12];
extern s8 battle_name_classify_six_pairs(char *path);

int battle_side_with_characters_left(void) {
    BattleSideWithCharactersLeftData *data;
    s8 index;
    s8 negative_count = 0;
    s8 nonnegative_count = 0;

    for (index = 0; index < 12; index++) {
        BattleSideWithCharactersLeftObject *object = battle_character_tasks[index];

        if (object != 0) {
            BattleSideWithCharactersLeftInner *inner = object->inner_24;
            data = inner->data_4C;

            if (battle_name_classify_six_pairs(inner->path_10 + 0xC) < 0) {
                if (data->state_06 != 0xE) {
                    negative_count++;
                }
            } else if (data->state_06 != 0xE) {
                nonnegative_count++;
            }
        }
    }

    if (negative_count == 0) {
        return 1;
    }

    if (nonnegative_count != 0) {
        return 0;
    }

    return 2;
}
