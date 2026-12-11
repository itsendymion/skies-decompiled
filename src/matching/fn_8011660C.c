typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct PlayerStickMovePitchedObj {
    u8 pad_00[0x38];
    Vec3f pos_38;
    u8 pad_44[0x4];
    s32 angle_48;
    u8 pad_4c[0x10];
    Vec3f velocity_5c;
    u8 pad_68[0x9C];
    Vec3f field_104;
    u8 pad_110[0x78];
    u32 mode_188;
} PlayerStickMovePitchedObj;

typedef struct PlayerStickMovePitchedController {
    u8 pad_00[0x14];
    s16 field_14;
    s16 field_16;
} PlayerStickMovePitchedController;

typedef struct PlayerStickMovePitchedFlags {
    u8 pad_00[0x84];
    u32 flags_84;
} PlayerStickMovePitchedFlags;

typedef struct PlayerStickMovePitchedGlobals {
    u8 pad_00[0x20];
    u32 field_20;
} PlayerStickMovePitchedGlobals;

extern PlayerStickMovePitchedController *pad_record_table[];
extern PlayerStickMovePitchedFlags event_flag_bits;
extern PlayerStickMovePitchedGlobals live_camera;
extern f32 player_stick_speed_scale;
extern f32 lbl_80349E18;
extern f32 lbl_80349E1C;
extern f32 lbl_80349E20;
extern f32 lbl_80349E24;
extern f32 lbl_80349E28;

extern void stick_vector_smooth(Vec3f *arg0, Vec3f *arg1);
extern f32 vector_length(Vec3f *arg0);
extern double fn_802629B0(f32 arg0, f32 arg1);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, s32 arg1, u32 arg2, s32 arg3);
extern void render_matrix_transform_point(void *matrix, Vec3f *arg1, Vec3f *arg2);
extern s32 words_blocks_equal(Vec3f *arg0, Vec3f *arg1, s32 size);
extern s32 camera_yaw_between_points(Vec3f *arg0, Vec3f *arg1);

f32 player_stick_move_pitched(PlayerStickMovePitchedObj *arg0, Vec3f *arg1) {
    u8 matrix[0x40];
    Vec3f transformed;
    Vec3f delta;
    PlayerStickMovePitchedController *controller;
    f32 distance;
    f32 angle;
    f32 result;
    f32 y_delta;
    s32 controller_x;
    s32 rotation;

    if (arg0->mode_188 == 1) {
        return lbl_80349E18;
    }

    controller = pad_record_table[0];
    delta.z = (f32)controller->field_16 * lbl_80349E1C;
    controller_x = controller->field_14;
    if ((event_flag_bits.flags_84 & 0x10000000) != 0) {
        controller_x = -controller_x;
    }
    delta.x = (f32)controller_x * lbl_80349E1C;
    delta.y = lbl_80349E18;

    stick_vector_smooth(&delta, &transformed);
    transformed.x *= player_stick_speed_scale;
    transformed.y *= player_stick_speed_scale;
    transformed.z *= player_stick_speed_scale;
    result = vector_length(&transformed);

    y_delta = arg1->y - arg0->pos_38.y;
    if (y_delta < lbl_80349E18) {
        angle = y_delta * lbl_80349E20;
    } else {
        angle = y_delta * lbl_80349E24;
    }

    delta.x = arg1->x - arg0->pos_38.x;
    delta.y = lbl_80349E18;
    delta.z = arg1->z - arg0->pos_38.z;
    distance = vector_length(&delta);
    angle = (f32)fn_802629B0(angle, distance);

    render_matrix_set_identity(matrix);
    rotation = (s32)(lbl_80349E28 * angle);
    render_matrix_rotate_zyx(matrix, -rotation, live_camera.field_20, 0);
    render_matrix_transform_point(matrix, &transformed, &delta);

    arg0->pos_38.x += delta.x;
    arg0->pos_38.y += delta.y;
    arg0->pos_38.z += delta.z;
    arg0->velocity_5c.x = delta.x;
    arg0->velocity_5c.y = delta.y;
    arg0->velocity_5c.z = delta.z;

    if (words_blocks_equal(&arg0->pos_38, &arg0->field_104, 0x24) != 1) {
        arg0->pos_38.x = -arg0->pos_38.x;
        arg0->field_104.x = -arg0->field_104.x;
        arg0->angle_48 = camera_yaw_between_points(&arg0->field_104, &arg0->pos_38) + 0x4000;
        arg0->pos_38.x = -arg0->pos_38.x;
        arg0->field_104.x = -arg0->field_104.x;
    }

    return result;
}
