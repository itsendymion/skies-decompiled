typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleCharacterPickRandomByClassState {
    u8 index_00;
    char pad_01[0xEB];
    u32 flags_EC;
} BattleCharacterPickRandomByClassState;

typedef struct BattleCharacterPickRandomByClassInner {
    char pad_00[0x10];
    char *path_10;
    char pad_14[0x38];
    BattleCharacterPickRandomByClassState *state_4C;
} BattleCharacterPickRandomByClassInner;

typedef struct BattleCharacterPickRandomByClassObject {
    char pad_00[0x24];
    BattleCharacterPickRandomByClassInner *inner_24;
} BattleCharacterPickRandomByClassObject;

extern BattleCharacterPickRandomByClassObject *battle_character_tasks[12];
extern s8 battle_name_classify_six_pairs(const char *value);
extern int game_rand(void);
extern BattleCharacterPickRandomByClassObject *battle_character_find_by_id_or_first(int index);

int battle_character_pick_random_by_class(int mode_arg)
{
    int mode = (u16)mode_arg;
    s8 category;
    int result = -1;
    category = 0;

    while ((s8)result < 0) {
        int object_index = category;
        BattleCharacterPickRandomByClassInner *inner;
        s8 index;
        BattleCharacterPickRandomByClassObject **entries = battle_character_tasks;

        for (index = 0; index < 12; index++) {
            BattleCharacterPickRandomByClassObject *object = *entries;

            if (object != 0) {
                inner = object->inner_24;

                if (object_index == battle_name_classify_six_pairs(inner->path_10 + 0xC)) {
                    object_index = inner->state_4C->index_00;
                    goto object_found;
                }
            }

            entries++;
        }

        object_index = -1;

    object_found:
        if ((s8)object_index >= 0 && game_rand() % 4 == 0) {
            if (mode != 1) {
                result = object_index;
            } else {
                BattleCharacterPickRandomByClassObject *object = battle_character_find_by_id_or_first(object_index);

                if ((object->inner_24->state_4C->flags_EC & 0x100) == 0) {
                    result = object_index;
                }
            }
        }

        category++;
        if (category == 6) {
            category = 0;
        }
    }

    return result;
}
