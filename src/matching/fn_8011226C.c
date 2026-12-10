typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8011226CVector {
    f32 x;
    f32 y;
    f32 z;
} Fn8011226CVector;

typedef struct Fn8011226CState {
    u8 pad_000[0x38];
    Fn8011226CVector position_038;
    s32 rotation_044;
    s32 rotation_048;
    s32 rotation_04C;
    u8 pad_050[0x64];
    f32 field_0B4;
    f32 field_0B8;
    f32 field_0BC;
    s32 rotation_0C0;
    s32 rotation_0C4;
    s32 rotation_0C8;
    u8 pad_0CC[0xA0];
    s16 field_16C;
    u8 pad_16E[0x4A];
    void *field_1B8;
} Fn8011226CState;

typedef struct Fn8011226CAnimation {
    u8 pad_00[4];
    u32 frame_count_04;
} Fn8011226CAnimation;

typedef struct Fn8011226COutput {
    Fn8011226CVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} Fn8011226COutput;

typedef struct Fn8011226CSnapshot {
    Fn8011226CVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} Fn8011226CSnapshot;

typedef struct Fn8011226CInner {
    s32 type_00;
    u8 pad_04[0x20];
    s32 value_24;
} Fn8011226CInner;

typedef struct Fn8011226CMiddle {
    u8 pad_00[0x10];
    Fn8011226CInner *field_10;
} Fn8011226CMiddle;

typedef struct Fn8011226CContainer {
    u8 pad_000[0x1C8];
    Fn8011226CMiddle *field_1C8;
} Fn8011226CContainer;

typedef struct Fn8011226CRoot {
    u8 pad_00[4];
    Fn8011226CContainer *field_04;
} Fn8011226CRoot;

extern const f32 lbl_80349D44;
extern u8 player_floor_probe_offsets[];
extern Fn8011226CRoot *climb_end_volume;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, const f32 *translation, void *position);
extern void follower_sample_offset(Fn8011226COutput *output,
                        Fn8011226CState *state,
                        Fn8011226CAnimation *animation,
                        f32 frame);
extern void ground_floor_named_mesh(void *position, void *owner, s32 max, u16 value);
extern s32 floor_probe_sample_points(s32 mode, void *position, void *data, void *owner);

s32 ship_motion_ground_test(Fn8011226CState *state, Fn8011226CAnimation *animation) {
    Fn8011226CSnapshot position_snapshot;
    Fn8011226CSnapshot saved_position;
    Fn8011226COutput output;
    f32 matrix[4][4];
    f32 zero[3];
    f32 frame;

    words_copy_block(&position_snapshot, &state->position_038, 0x24);
    if (state->field_16C == 1) {
        render_matrix_set_identity(matrix);
        render_matrix_translate(matrix, state->position_038.x,
                    state->position_038.y, state->position_038.z);
        render_matrix_rotate_zyx(matrix, state->rotation_044,
                    state->rotation_048, state->rotation_04C);
        render_matrix_translate(matrix, state->field_0B4,
                    state->field_0B8, state->field_0BC);
        render_matrix_rotate_zyx(matrix, state->rotation_0C0,
                    state->rotation_0C4, state->rotation_0C8);
        zero[0] = lbl_80349D44;
        zero[1] = lbl_80349D44;
        zero[2] = lbl_80349D44;
        render_matrix_transform_point(matrix, zero, &state->position_038);
    }

    words_copy_block(&saved_position, &state->position_038, 0x24);
    frame = lbl_80349D44;
    while (frame < (f32)animation->frame_count_04) {
        follower_sample_offset(&output, state, animation, frame);
        state->position_038.x = saved_position.position.x + output.position.x;
        state->position_038.y = saved_position.position.y + output.position.y;
        state->position_038.z = saved_position.position.z + output.position.z;
        state->rotation_044 = saved_position.rotation[0] + output.rotation[0];
        state->rotation_048 = saved_position.rotation[1] + output.rotation[1];
        state->rotation_04C = saved_position.rotation[2] + output.rotation[2];
        frame += 1.0f;
    }

    ground_floor_named_mesh(&state->position_038, state->field_1B8,
                0xFFFF,
                (u16)((climb_end_volume->field_04->field_1C8->field_10->type_00 > 8)
                          ? climb_end_volume->field_04->field_1C8->field_10->value_24
                          : 0));
    {
        s32 value;

        value = floor_probe_sample_points(3, &state->position_038,
                            player_floor_probe_offsets, state->field_1B8) == 0;
        words_copy_block(&state->position_038, &position_snapshot, 0x24);
        return value;
    }
}
