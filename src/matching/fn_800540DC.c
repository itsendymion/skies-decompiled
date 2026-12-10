typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Fn800540DCState {
    u8 first_index_00;
    u8 pad_01[3];
    u8 second_index_04;
    u8 pad_05[0x157];
    f32 value_15C;
} Fn800540DCState;

typedef struct Fn800540DCInner {
    char pad_00[0x1C];
    Vec3f vector_1C;
    char pad_28[0x24];
    Fn800540DCState *state_4C;
} Fn800540DCInner;

typedef struct Fn800540DCObject {
    char pad_00[0x24];
    Fn800540DCInner *inner_24;
} Fn800540DCObject;

typedef struct Fn800540DCContext {
    char pad_00[0x24];
    Fn800540DCInner *inner_24;
} Fn800540DCContext;

typedef struct Fn800540DCTask {
    char pad_00[0x74];
    Fn800540DCContext *context_74;
} Fn800540DCTask;

typedef struct Fn800540DCAngles {
    s32 x;
    s32 y;
    s32 z;
} Fn800540DCAngles;

extern const f32 lbl_80348748;
extern Fn800540DCObject *battle_character_find_by_id_or_first(u8 index);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern void direction_angles_from_a_to_b(Fn800540DCAngles *context, Vec3f *previous,
                        Vec3f *current);
extern f32 angle_sine_16bit(s32 angle);

f32 battle_camera_height_offset(Fn800540DCTask *task)
{
    Fn800540DCInner *inner = task->context_74->inner_24;
    Fn800540DCAngles angles;
    Vec3f first;
    Vec3f second;
    f32 distance;
    f32 angle;
    Fn800540DCState *object_state;
    Fn800540DCState *state = inner->state_4C;

    {
        Fn800540DCObject *object = battle_character_find_by_id_or_first(state->first_index_00);
        object_state = object->inner_24->state_4C;

        battle_vector_copy(&object->inner_24->vector_1C, &first);
        first.y = object_state->value_15C;
    }

    if ((s8)state->second_index_04 == (s8)state->first_index_00) {
        second.z = lbl_80348748;
        second.y = lbl_80348748;
        second.x = lbl_80348748;
    } else {
        Fn800540DCObject *object = battle_character_find_by_id_or_first(state->second_index_04);

        object_state = object->inner_24->state_4C;
        battle_vector_copy(&object->inner_24->vector_1C, &second);
        second.y = object_state->value_15C;
    }

    if (first.y > second.y) {
        second.y = lbl_80348748;
        direction_angles_from_a_to_b(&angles, &second, &first);
        distance = battle_distance_3d(&first.x, &second.x);
        angle = angle_sine_16bit(angles.x);
        distance = angle * distance;
        return distance;
    }

    return lbl_80348748;
}
