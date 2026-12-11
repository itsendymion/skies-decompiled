#pragma fp_contract on
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern f64 __fabs(f64 value);

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CameraFreeLookStepCamera {
    u8 pad_00[0x40];
    s32 rotation_40[3];
    u8 pad_4C[0x24];
    s32 yaw_70;
    s32 pitch_74;
    u8 pad_78[0x1C];
    Vec3 position_94;
    Vec3 up_A0;
} CameraFreeLookStepCamera;

typedef struct CameraFreeLookStepPad {
    u8 pad_00[0x14];
    s16 stick_x_14;
    s16 stick_y_16;
} CameraFreeLookStepPad;

typedef struct CameraFreeLookStepRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} CameraFreeLookStepRuntime;

extern s32 free_look_delta_mode;
extern f32 free_look_deltas[2];
extern s32 active_pad_index;
extern CameraFreeLookStepPad *pad_record_table[];
extern CameraFreeLookStepRuntime event_flag_bits;

extern void vector_cross_product(Vec3 *from, Vec3 *up, Vec3 *out);
extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_about_axis(Matrix4x4 matrix, Vec3 *axis, s32 angle);
extern void render_matrix_transform_direction(Matrix4x4 matrix, Vec3 *in, Vec3 *out);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *vector);

void camera_free_look_step(CameraFreeLookStepCamera *camera)
{
    Matrix4x4 matrix;
    Vec3 axis;
    f32 stick_x;
    f32 stick_y;
    s32 wrapped;

    if (free_look_delta_mode == -1) {
        camera->yaw_70 = (s32)((f32)camera->yaw_70 + free_look_deltas[0]);
        camera->pitch_74 = (s32)((f32)camera->pitch_74 + free_look_deltas[1]);
    } else {
        CameraFreeLookStepPad *pad = pad_record_table[active_pad_index];

        stick_x = 5.0f * (f32)pad->stick_x_14 / 128.0f;
        stick_y = 5.0f * (f32)pad->stick_y_16 / 128.0f;
        if (event_flag_bits.flags_88 & 8) {
            stick_y = -stick_y;
        }
        if (0.001f <= (f32)__fabs(stick_x) || 0.001f <= (f32)__fabs(stick_y)) {
            camera->yaw_70 = (s32)((f32)camera->yaw_70 - 16384.0f * stick_y / 128.0f);
            camera->pitch_74 = (s32)((f32)camera->pitch_74 - 16384.0f * stick_x / 128.0f);
            wrapped = ((camera->yaw_70 + 0x8000) & 0xFFFF) - 0x8000;
            if (wrapped < -0x3000) {
                camera->yaw_70 = 0xD000;
            } else if (wrapped > 0x3000) {
                camera->yaw_70 = 0x3000;
            }
        }
    }
    vector_cross_product(&camera->position_94, &camera->up_A0, &axis);
    render_matrix_set_identity(matrix);
    render_matrix_rotate_about_axis(matrix, &camera->up_A0, camera->pitch_74);
    render_matrix_rotate_about_axis(matrix, &axis, camera->yaw_70);
    render_matrix_transform_direction(matrix, &camera->position_94, &axis);
    angle_pitch_and_yaw_of_vector(camera->rotation_40, &axis);
}
