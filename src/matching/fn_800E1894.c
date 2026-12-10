typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct VectorPair {
    Vec3 transform_input;
    Vec3 angle_input;
} VectorPair;

typedef struct DirectionSource {
    char pad_00[0x38];
    Vec3 direction;
} DirectionSource;

extern void vector_add_in_place(Vec3 *out, Vec3 *in);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern s32 angle_pitch_of_vector(const Vec3 *vector);
extern double __fabs(double value);

s32 directions_within_35_degrees(VectorPair *vector, DirectionSource *source) {
    Vec3 transformed;
    Vec3 input;
    Vec3 transformed_copy;
    Vec3 input_copy;
    s32 angle;
    s32 other_angle;
    s32 difference;
    s32 absolute;

    transformed.x = source->direction.x;
    transformed.y = source->direction.y;
    transformed.z = source->direction.z;
    input.x = vector->transform_input.x;
    input.y = vector->transform_input.y;
    input.z = vector->transform_input.z;
    vector_add_in_place(&transformed, &input);

    transformed_copy.x = transformed.x;
    transformed_copy.y = transformed.y;
    transformed_copy.z = transformed.z;
    input_copy.x = vector->angle_input.x;
    input_copy.y = vector->angle_input.y;
    input_copy.z = vector->angle_input.z;

    angle = angle_yaw_of_xz(transformed.x, transformed.z);
    other_angle = angle_yaw_of_xz(input_copy.x, input_copy.z);
    difference = other_angle - angle;
    absolute = (s32)(f32)__fabs((f32)difference);
    if (absolute < 0 || absolute > 0x18E4) {
        if ((0xFFFF - 0x18E4) > absolute || absolute > 0xFFFF) {
            return 0;
        }
    }

    angle = angle_pitch_of_vector(&transformed_copy);
    other_angle = angle_pitch_of_vector(&input_copy);
    difference = other_angle - angle;
    absolute = (s32)(f32)__fabs((f32)difference);
    if (absolute < 0) {
        goto vertical_wrap;
    }
    if (absolute <= 0x18E4) {
        goto vertical_success;
    }
vertical_wrap:
    if ((0xFFFF - 0x18E4) > absolute || absolute > 0xFFFF) {
        goto vertical_failure;
    }
vertical_success:
    return 1;
vertical_failure:
    return 0;
}
