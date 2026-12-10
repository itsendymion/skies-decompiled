typedef signed char s8;

typedef struct Fn800176DCData {
    s8 index;
} Fn800176DCData;

typedef struct Fn800176DCInner {
    char pad_00[0x10];
    char *path_10;
    char pad_14[0x38];
    Fn800176DCData *data_4C;
} Fn800176DCInner;

typedef struct Fn800176DCObject {
    char pad_00[0x24];
    Fn800176DCInner *inner_24;
} Fn800176DCObject;

extern Fn800176DCObject *battle_character_tasks[12];
extern s8 battle_name_classify_six_pairs(char *path);

s8 battle_character_find_by_class(s8 value)
{
    s8 index;

    for (index = 0; index < 12; index++) {
        Fn800176DCObject *object = battle_character_tasks[index];

        if (object != 0) {
            Fn800176DCInner *inner = object->inner_24;

            if (value == battle_name_classify_six_pairs(inner->path_10 + 0xC)) {
                return inner->data_4C->index;
            }
        }
    }

    return -1;
}
