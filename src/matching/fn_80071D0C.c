typedef float f32;
typedef int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_80348A20;

extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_translate(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void render_matrix_transform_point(s32 arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);

/* Returns pos plus a scale-long offset along the direction given by pitch
   angles[0] and yaw angles[1], computed on the matrix stack. */
void position_offset_along_angles(Vec3f *out, Vec3f *pos, f32 scale, s32 *angles) {
    Vec3f input;
    Vec3f output;
    f32 x;
    f32 y;
    f32 z;
    f32 neg_scale;

    x = -angle_sine_16bit(angles[1]) * angle_cosine_16bit(angles[0]);
    y = angle_sine_16bit(angles[0]);
    z = -angle_cosine_16bit(angles[1]) * angle_cosine_16bit(angles[0]);

    neg_scale = -scale;
    x *= neg_scale;
    y *= neg_scale;
    z *= neg_scale;

    /* Push the matrix stack. */
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();

    /* Transform the origin (0.0f). */
    input.x = lbl_80348A20;
    input.y = lbl_80348A20;
    input.z = lbl_80348A20;

    /* Identity, then translate by pos and by the offset. */
    render_matrix_set_identity(0);
    render_matrix_translate(0, pos->x, pos->y, pos->z);
    render_matrix_translate(0, x, y, z);
    render_matrix_transform_point(0, &input, &output);

    out->x = output.x;
    out->y = output.y;
    out->z = output.z;

    /* Pop the matrix stack. */
    render_matrix_pop();
}
