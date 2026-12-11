typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraHighestOfCandidatesState {
    char pad_00[0x15C];
    f32 value_15C;
} BattleCameraHighestOfCandidatesState;

typedef struct BattleCameraHighestOfCandidatesMiddle {
    char pad_00[0x1C];
    Vec3f vector_1C;
    char pad_28[0x24];
    BattleCameraHighestOfCandidatesState *state_4C;
} BattleCameraHighestOfCandidatesMiddle;

typedef struct BattleCameraHighestOfCandidatesObject {
    char pad_00[0x24];
    BattleCameraHighestOfCandidatesMiddle *middle_24;
} BattleCameraHighestOfCandidatesObject;

extern BattleCameraHighestOfCandidatesObject *battle_character_find_by_id_or_first(s8 index);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);

f32 battle_camera_highest_of_candidates(BattleCameraHighestOfCandidatesObject *object, s8 *indices, Vec3f *output)
{
    BattleCameraHighestOfCandidatesMiddle *middle = object->middle_24;
    BattleCameraHighestOfCandidatesState *state = middle->state_4C;
    f32 value;
    f32 maximum = state->value_15C;
    s16 i;

    battle_vector_copy(&middle->vector_1C, output);
    output->y = maximum;

    i = 0;
    while (i < 8) {
        BattleCameraHighestOfCandidatesObject *candidate;

        if (indices[i] < 0) {
            break;
        }

        candidate = battle_character_find_by_id_or_first(indices[i]);
        if (candidate != 0) {
            BattleCameraHighestOfCandidatesState *candidate_state = candidate->middle_24->state_4C;

            value = candidate_state->value_15C;
            if (maximum < value) {
                maximum = value;
                battle_vector_copy(&candidate->middle_24->vector_1C, output);
                output->y = value;
            }
        }

        i++;
    }

    return maximum;
}
