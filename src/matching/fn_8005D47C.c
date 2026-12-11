typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCameraMode0PlaceFromParamsVec3f {
    f32 x;
    f32 y;
    f32 z;
} BattleCameraMode0PlaceFromParamsVec3f;

typedef struct BattleCameraMode0PlaceFromParamsState {
    char pad_00[0x10];
    u32 flags_10;
    s16 threshold_14;
    char pad_16[0x06];
    BattleCameraMode0PlaceFromParamsVec3f vector_1C;
    BattleCameraMode0PlaceFromParamsVec3f vector_28;
    BattleCameraMode0PlaceFromParamsVec3f vector_34;
    BattleCameraMode0PlaceFromParamsVec3f vector_40;
    BattleCameraMode0PlaceFromParamsVec3f vector_4C;
    BattleCameraMode0PlaceFromParamsVec3f vector_58;
    char pad_64[0x04];
    BattleCameraMode0PlaceFromParamsVec3f vector_68;
} BattleCameraMode0PlaceFromParamsState;

typedef struct BattleCameraMode0PlaceFromParamsObject {
    char pad_00[0x20];
    BattleCameraMode0PlaceFromParamsVec3f vector_20;
    BattleCameraMode0PlaceFromParamsVec3f vector_2C;
    BattleCameraMode0PlaceFromParamsVec3f vector_38;
    char pad_44[0x2C];
    s16 field_70;
    s16 state_72;
    s8 mode_74;
    char pad_75[0x03];
    void *transform_78;
    void *constraint_7C;
    char pad_80[0x34];
    BattleCameraMode0PlaceFromParamsState *state_B4;
} BattleCameraMode0PlaceFromParamsObject;

extern void battle_camera_install_body(int selector, BattleCameraMode0PlaceFromParamsObject *object);
extern int game_rand(void);
extern void battle_vector_copy(const BattleCameraMode0PlaceFromParamsVec3f *source, BattleCameraMode0PlaceFromParamsVec3f *destination);
extern void battle_object_local_to_world(const BattleCameraMode0PlaceFromParamsVec3f *source, BattleCameraMode0PlaceFromParamsVec3f *destination,
                        void *transform);
extern void battle_point_transform_optional(const BattleCameraMode0PlaceFromParamsVec3f *source, BattleCameraMode0PlaceFromParamsVec3f *destination,
                        void *constraint);
extern void direction_angles_from_a_to_b(BattleCameraMode0PlaceFromParamsVec3f *context, const BattleCameraMode0PlaceFromParamsVec3f *previous,
                        const BattleCameraMode0PlaceFromParamsVec3f *current);

void battle_camera_mode0_place_from_params(BattleCameraMode0PlaceFromParamsObject *arg0)
{
    BattleCameraMode0PlaceFromParamsState *state;
    u32 flags;
    const BattleCameraMode0PlaceFromParamsVec3f *previous;
    const BattleCameraMode0PlaceFromParamsVec3f *current;
    BattleCameraMode0PlaceFromParamsObject *object = arg0;

    switch (object->state_72) {
    case 0:
        if (object->field_70 < object->state_B4->threshold_14) {
            return;
        }
        battle_camera_install_body(1, object);
        object->state_72 = 1;
        if ((object->state_B4->flags_10 & 0x2000) != 0) {
            object->mode_74 = game_rand() % 3;
        }
        /* fall through */
    case 1:
        state = object->state_B4;
        flags = state->flags_10;
        if ((flags & 0x2000) != 0) {
            switch (object->mode_74) {
            case 0:
                previous = &state->vector_1C;
                current = &state->vector_28;
                break;
            case 1:
                previous = &state->vector_34;
                current = &state->vector_40;
                break;
            case 2:
                previous = &state->vector_4C;
                current = &state->vector_58;
                break;
            }
        } else {
            previous = &state->vector_1C;
            current = &state->vector_28;
        }

        if ((flags & 0x10000) != 0) {
            battle_vector_copy(previous, &object->vector_20);
            battle_vector_copy(current, &object->vector_38);
        } else {
            battle_object_local_to_world(previous, &object->vector_20, object->transform_78);
            if ((object->state_B4->flags_10 & 0x80000) != 0 &&
                object->constraint_7C != 0) {
                battle_point_transform_optional(&object->state_B4->vector_68, &object->vector_38,
                             object->constraint_7C);
            } else {
                battle_object_local_to_world(current, &object->vector_38, object->transform_78);
            }
        }

        direction_angles_from_a_to_b(&object->vector_2C, &object->vector_38, &object->vector_20);
        break;
    default:
        break;
    }
}
