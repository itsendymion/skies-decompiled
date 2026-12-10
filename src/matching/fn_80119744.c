typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn80119744Animation {
    void *tracks_00;
    u32 frame_count_04;
    u16 channel_mask_08;
    u16 flags_0A;
} Fn80119744Animation;

typedef struct Fn80119744TrackSet {
    void *position_00;
    void *rotation_04;
} Fn80119744TrackSet;

typedef struct Fn80119744Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80119744Vector;

typedef struct Fn80119744Output {
    Fn80119744Vector position;
    s32 rotation[3];
} Fn80119744Output;

typedef struct Fn80119744Transform {
    unsigned char pad_00[0x44];
    s32 rotation_x_44;
    s32 rotation_y_48;
    s32 rotation_z_4C;
    f32 scale_x_50;
    f32 scale_y_54;
    f32 scale_z_58;
} Fn80119744Transform;

typedef f32 Fn80119744Matrix[4][4];

extern const f32 lbl_80349E18;

extern void motion_sampler_select(Fn80119744Animation *animation, f32 frame);
extern void motion_sampler_position_channel(Fn80119744Vector *output, s32 flag);
extern void motion_sampler_rotation_channel(s32 *output, s32 flag);
extern void render_matrix_set_identity(Fn80119744Matrix matrix);
extern void render_matrix_rotate_zyx(Fn80119744Matrix matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(Fn80119744Matrix matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_direction(Fn80119744Matrix matrix,
                        const Fn80119744Vector *input,
                        Fn80119744Vector *output);

void follower_sample_offset(Fn80119744Output *output,
                 Fn80119744Transform *transform,
                 Fn80119744Animation *animation,
                 f32 frame) {
    Fn80119744TrackSet *tracks;

    if (animation == 0) {
        output->position.x = lbl_80349E18;
        output->position.y = lbl_80349E18;
        output->position.z = lbl_80349E18;
        output->rotation[0] = 0;
        output->rotation[1] = 0;
        output->rotation[2] = 0;
        return;
    }

    motion_sampler_select(animation, frame);
    tracks = (Fn80119744TrackSet *)animation->tracks_00;
    if (tracks->position_00 != 0) {
        Fn80119744Vector position;
        Fn80119744Matrix matrix;

        motion_sampler_position_channel(&position, 1);
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, transform->rotation_x_44,
                    transform->rotation_y_48, transform->rotation_z_4C);
        render_matrix_scale(matrix, transform->scale_x_50,
                    transform->scale_y_54, transform->scale_z_58);
        render_matrix_transform_direction(matrix, &position, &output->position);
    } else {
        output->position.x = lbl_80349E18;
        output->position.y = lbl_80349E18;
        output->position.z = lbl_80349E18;
    }

    if (tracks->rotation_04 != 0) {
        motion_sampler_rotation_channel(output->rotation, 1);
    } else {
        output->rotation[0] = 0;
        output->rotation[1] = 0;
        output->rotation[2] = 0;
    }
}
