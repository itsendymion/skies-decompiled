typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraFarthestPairOfCandidatesState {
    u8 index_00;
} BattleCameraFarthestPairOfCandidatesState;

typedef struct BattleCameraFarthestPairOfCandidatesInner {
    char pad_00[0x4C];
    BattleCameraFarthestPairOfCandidatesState *state_4C;
} BattleCameraFarthestPairOfCandidatesInner;

typedef struct BattleCameraFarthestPairOfCandidatesObject {
    char pad_00[0x24];
    BattleCameraFarthestPairOfCandidatesInner *inner_24;
} BattleCameraFarthestPairOfCandidatesObject;

extern const f32 lbl_80348748;
extern void battle_pair_distance_transform(u8 first_index, u8 second_index,
                        Vec3f *first_output, Vec3f *second_output);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);

f32 battle_camera_farthest_pair_of_candidates(BattleCameraFarthestPairOfCandidatesObject *object, s8 *indices,
                Vec3f *first_output, Vec3f *second_output)
{
    BattleCameraFarthestPairOfCandidatesInner *inner = object->inner_24;
    s16 i;
    BattleCameraFarthestPairOfCandidatesState *state = inner->state_4C;
    f32 maximum = lbl_80348748;
    Vec3f first;
    Vec3f second;

    i = 0;
    while (i < 8) {
        if (indices[i] < 0) {
            break;
        }

        battle_pair_distance_transform(state->index_00, indices[i], &first, &second);
        {
            f32 distance = battle_distance_3d(&first.x, &second.x);
            if (distance > maximum) {
                maximum = distance;
                battle_vector_copy(&first, first_output);
                battle_vector_copy(&second, second_output);
            }
        }
        i++;
    }

    return maximum;
}
