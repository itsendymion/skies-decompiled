typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct RoutePath RoutePath;

struct RoutePath {
    u8 pad_00[0x4];
    s32 count_04;
};

typedef struct RouteObject RouteObject;

struct RouteObject {
    u8 pad_000[0x44];
    s32 rotation_44[3];
    u8 pad_050[0x64];
    Vec3f position_B4;
    u8 pad_C0[0x28];
    RoutePath *path_E8;
    u8 pad_EC[0xA0];
    f32 phase_18C;
    u8 pad_190[0x80];
    s32 field_210;
    u8 pad_214[0x3C];
    f32 phase_offset_250;
    f32 phase_step_254;
    f32 phase_period_258;
    u8 pad_25C[0x8];
};

extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3f *vector);
extern void motion_drive_targets_from_path(RoutePath *path, Vec3f *current, f32 frame,
                        Vec3f *next);
extern void render_matrix_rotate_y(s32 matrix, s32 angle);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_transform_point(s32 matrix, Vec3f *input, Vec3f *output);

void path_follower_place_facing_ahead(RouteObject *object)
{
    Vec3f current;
    Vec3f output;
    f32 frame;
    f32 period;
    s32 whole;
    RoutePath *path;

    frame = object->phase_step_254;
    whole = (s32)(frame / object->phase_period_258);
    if (whole != 0) {
        frame -= object->phase_period_258 * (f32)whole;
    }
    object->phase_18C = frame;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    motion_drive_targets_from_path(object->path_E8, &current, object->phase_18C, 0);
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, -(whole << 13));
    render_matrix_transform_point(0, &current, &object->position_B4);

    frame = object->phase_step_254 + object->phase_offset_250;
    if (0.0f > object->phase_offset_250 && 0.0f > frame) {
        frame += (f32)object->field_210;
    }
    period = object->phase_period_258;
    path = object->path_E8;
    whole = (s32)(frame / period);
    if (whole != 0) {
        frame -= period * (f32)whole;
    }
    motion_drive_targets_from_path(path, &current, frame, 0);
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, -(whole << 13));
    render_matrix_transform_point(0, &current, &output);
    render_matrix_pop();

    output.x -= object->position_B4.x;
    output.y = 0.0f;
    output.z -= object->position_B4.z;
    angle_pitch_and_yaw_of_vector(object->rotation_44, &output);

    object->rotation_44[1] = (-object->rotation_44[1]) & 0xFFFF;
}
