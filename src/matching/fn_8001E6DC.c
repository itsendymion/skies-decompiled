typedef signed char s8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCharacterCopyPositionState {
    s8 index_00;
    char pad_01[0x13B];
    Vec3f position_13C;
} BattleCharacterCopyPositionState;

typedef struct BattleCharacterCopyPositionMiddle {
    char pad_00[0x4C];
    BattleCharacterCopyPositionState *state_4C;
} BattleCharacterCopyPositionMiddle;

typedef struct BattleCharacterCopyPositionObject {
    char pad_00[0x24];
    BattleCharacterCopyPositionMiddle *middle_24;
} BattleCharacterCopyPositionObject;

extern BattleCharacterCopyPositionObject *battle_character_tasks[];
extern const f32 lbl_803482D0;
extern void battle_vector_copy(const Vec3f *source, Vec3f *destination);

static inline BattleCharacterCopyPositionObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterCopyPositionObject *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void battle_character_copy_position(Vec3f *destination, s8 index)
{
    BattleCharacterCopyPositionObject *object;

    object = find_object(index);
    object = object != 0 ? object : find_object(0);

    if (object == 0) {
        destination->x = lbl_803482D0;
        destination->y = lbl_803482D0;
        destination->z = lbl_803482D0;
    } else {
        battle_vector_copy(&object->middle_24->state_4C->position_13C,
                    destination);
    }
}
