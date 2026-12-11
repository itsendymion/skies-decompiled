typedef signed int s32;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraOffsetEyeState {
    char pad_00[0x3C];
    f32 y_scale;
    s32 y_angle;
    f32 x_scale;
    s32 x_angle;
} CameraOffsetEyeState;

typedef struct Rotation {
    s32 x;
    s32 y;
    s32 z;
} Rotation;

extern const f32 lbl_8034C6E0;
extern const f32 lbl_8034C6E4;

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(Matrix4x4 matrix, const Vec3f *source,
                        Vec3f *destination);
extern f32 angle_cosine_16bit(s32 angle);

#pragma fp_contract on
void camera_offset_eye(Vec3f *output, const CameraOffsetEyeState *state,
                const Rotation *rotation) {
    Matrix4x4 matrix;
    Vec3f source;
    Vec3f transformed;
    f32 scale;

    if (lbl_8034C6E0 != state->y_scale ||
        lbl_8034C6E0 != state->x_scale) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, rotation->x, rotation->y, rotation->z);

        source.z = lbl_8034C6E0;
        if (lbl_8034C6E0 != state->y_scale) {
            source.x = lbl_8034C6E0;
            source.y = lbl_8034C6E4;
            render_matrix_transform_direction(matrix, &source, &transformed);
            scale = state->y_scale * angle_cosine_16bit(state->y_angle);
            output->x += transformed.x * scale;
            output->y += transformed.y * scale;
            output->z += transformed.z * scale;
        }

        if (lbl_8034C6E0 != state->x_scale) {
            source.x = lbl_8034C6E4;
            source.y = lbl_8034C6E0;
            render_matrix_transform_direction(matrix, &source, &transformed);
            scale = state->x_scale * angle_cosine_16bit(state->x_angle);
            output->x += transformed.x * scale;
            output->y += transformed.y * scale;
            output->z += transformed.z * scale;
        }
    }
}

#pragma fp_contract reset
