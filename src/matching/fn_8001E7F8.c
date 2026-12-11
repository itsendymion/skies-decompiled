typedef signed char s8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct BattleCharacterLocalPositionToWorldState {
    s8 index_00;
} BattleCharacterLocalPositionToWorldState;

typedef struct BattleCharacterLocalPositionToWorldMiddle {
    char pad_00[0x1C];
    Vec3f position_1C;
    char pad_28[0x24];
    BattleCharacterLocalPositionToWorldState *state_4C;
} BattleCharacterLocalPositionToWorldMiddle;

typedef struct BattleCharacterLocalPositionToWorldObject {
    char pad_00[0x24];
    BattleCharacterLocalPositionToWorldMiddle *middle_24;
} BattleCharacterLocalPositionToWorldObject;

extern BattleCharacterLocalPositionToWorldObject *battle_character_tasks[];
extern float lbl_803482D0;
extern void battle_vector_copy(Vec3f *input, Vec3f *output);

static inline BattleCharacterLocalPositionToWorldObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterLocalPositionToWorldObject *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void battle_character_local_position_to_world(Vec3f *output, s8 index)
{
    BattleCharacterLocalPositionToWorldObject *object = find_object(index);

    object = object != 0 ? object : find_object(0);
    if (object == 0) {
        float zero = lbl_803482D0;

        output->x = zero;
        output->y = zero;
        output->z = zero;
    } else {
        battle_vector_copy(&object->middle_24->position_1C, output);
    }
}
