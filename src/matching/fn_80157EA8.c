typedef float f32;
typedef double f64;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct VecAngles {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} VecAngles;

typedef struct Matrix34 {
    f32 m[4][4];
} Matrix34;

typedef struct ShipRouteAnimationSampleAnim {
    char pad_00[4];
    u32 frame_count;
    u16 flags;
} ShipRouteAnimationSampleAnim;

typedef struct ShipRouteAnimationSampleTransform {
    char pad_00[0x44];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} ShipRouteAnimationSampleTransform;

typedef struct ShipRouteAnimationSampleState {
    char pad_000[0xE8];
    ShipRouteAnimationSampleAnim *anim;
    char pad_0EC[0xDC];
    ShipRouteAnimationSampleTransform *transform;
} ShipRouteAnimationSampleState;

extern const f32 lbl_8034A8F8;
extern const f32 lbl_8034A8FC;
extern const f64 lbl_8034A918;
extern void motion_sample_first_node(ShipRouteAnimationSampleAnim *anim, VecAngles *out, s32 *angles,
                        void *arg3, f64 frame);
extern void render_matrix_set_identity(Matrix34 *matrix);
extern void render_matrix_rotate_yxz(Matrix34 *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix34 *matrix, VecAngles *in, Vec3 *out);

s32 ship_route_animation_sample(VecAngles *out, ShipRouteAnimationSampleState *state, f64 frame) {
    Matrix34 matrix;
    Vec3 transformed;
    s32 flags = 0;

    if (state->anim != 0) {
        if (frame >= (f32)state->anim->frame_count) {
            frame = (f32)((f64)state->anim->frame_count - lbl_8034A918);
        } else if (frame < lbl_8034A8F8) {
            frame = lbl_8034A8F8;
        }
        motion_sample_first_node(state->anim, out, &out->angle_x, out + 1, frame);
        flags = state->anim->flags & 7;
    } else {
        f32 zero = lbl_8034A8F8;
        out->x = zero;
        out->y = zero;
        out->z = zero;
        out->angle_x = 0;
        out->angle_y = 0;
        out->angle_z = 0;
    }

    render_matrix_set_identity(&matrix);
    render_matrix_rotate_yxz(&matrix,
                 (s32)(lbl_8034A8FC * state->transform->rot_x),
                 (s32)(lbl_8034A8FC * state->transform->rot_y),
                 (s32)(lbl_8034A8FC * state->transform->rot_z));
    render_matrix_transform_point(&matrix, out, &transformed);
    {
        s32 angle;

        out->x = transformed.x + state->transform->pos_x;
        out->y = transformed.y + state->transform->pos_y;
        out->z = transformed.z + state->transform->pos_z;
        angle = out->angle_x;
        out->angle_x = angle + (s32)(lbl_8034A8FC * state->transform->rot_x);
        angle = out->angle_y;
        out->angle_y = angle + (s32)(lbl_8034A8FC * state->transform->rot_y);
        angle = out->angle_z;
        out->angle_z = angle + (s32)(lbl_8034A8FC * state->transform->rot_z);
    }
    return flags;
}
