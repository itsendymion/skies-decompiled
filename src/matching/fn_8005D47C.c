typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8005D47CVec3f {
    f32 x;
    f32 y;
    f32 z;
} Fn8005D47CVec3f;

typedef struct Fn8005D47CState {
    char pad_00[0x10];
    u32 flags_10;
    s16 threshold_14;
    char pad_16[0x06];
    Fn8005D47CVec3f vector_1C;
    Fn8005D47CVec3f vector_28;
    Fn8005D47CVec3f vector_34;
    Fn8005D47CVec3f vector_40;
    Fn8005D47CVec3f vector_4C;
    Fn8005D47CVec3f vector_58;
    char pad_64[0x04];
    Fn8005D47CVec3f vector_68;
} Fn8005D47CState;

typedef struct Fn8005D47CObject {
    char pad_00[0x20];
    Fn8005D47CVec3f vector_20;
    Fn8005D47CVec3f vector_2C;
    Fn8005D47CVec3f vector_38;
    char pad_44[0x2C];
    s16 field_70;
    s16 state_72;
    s8 mode_74;
    char pad_75[0x03];
    void *transform_78;
    void *constraint_7C;
    char pad_80[0x34];
    Fn8005D47CState *state_B4;
} Fn8005D47CObject;

extern void battle_camera_install_body(int selector, Fn8005D47CObject *object);
extern int game_rand(void);
extern void battle_vector_copy(const Fn8005D47CVec3f *source, Fn8005D47CVec3f *destination);
extern void battle_object_local_to_world(const Fn8005D47CVec3f *source, Fn8005D47CVec3f *destination,
                        void *transform);
extern void battle_point_transform_optional(const Fn8005D47CVec3f *source, Fn8005D47CVec3f *destination,
                        void *constraint);
extern void direction_angles_from_a_to_b(Fn8005D47CVec3f *context, const Fn8005D47CVec3f *previous,
                        const Fn8005D47CVec3f *current);

void battle_camera_mode0_place_from_params(Fn8005D47CObject *arg0)
{
    Fn8005D47CState *state;
    u32 flags;
    const Fn8005D47CVec3f *previous;
    const Fn8005D47CVec3f *current;
    Fn8005D47CObject *object = arg0;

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
