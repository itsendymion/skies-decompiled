typedef signed char s8;
typedef unsigned int u32;

typedef struct BattleCharacterCopyRotationState {
    s8 index_00;
} BattleCharacterCopyRotationState;

typedef struct BattleCharacterCopyRotationInner {
    char pad_00[0x28];
    u32 vector_28[3];
    char pad_34[0x18];
    BattleCharacterCopyRotationState *state_4C;
} BattleCharacterCopyRotationInner;

typedef struct BattleCharacterCopyRotationObject {
    char pad_00[0x24];
    BattleCharacterCopyRotationInner *inner_24;
} BattleCharacterCopyRotationObject;

extern BattleCharacterCopyRotationObject *battle_character_tasks[];
extern void battle_vector_copy_words(u32 *source, u32 *destination);

static inline BattleCharacterCopyRotationObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterCopyRotationObject *object = battle_character_tasks[index];

        if (object != 0 && object->inner_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void battle_character_copy_rotation(u32 *output, s8 index)
{
    BattleCharacterCopyRotationObject *object = find_object(index);

    object = object != 0 ? object : find_object(0);
    if (object == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
    }

    battle_vector_copy_words(object->inner_24->vector_28, output);
}
