typedef float f32;
typedef unsigned int u32;
typedef signed char s8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void render_matrix_push();
extern void light_bank1_to_view_space();
extern void light_bank2_to_view_space();
extern void render_matrix_set_identity();
extern void render_matrix_current_translate();
extern void matrix_rotation_angles_zyx();
extern void matrix_rotation_angles_yxz();
extern void render_matrix_pop();
extern void direction_to_rotation();

/* Derives three rotation words from the direction `to - from` (mode 1:
 * matrix method matrix_rotation_angles_zyx, mode 2: matrix_rotation_angles_yxz, otherwise direction_to_rotation)
 * and copies the mask-selected words into out[0..2]. */
void effect_rotation_from_points(Vec3f *from, Vec3f *to, u32 *out, s8 mode, u32 mask) {
    Vec3f delta;
    u32 result[3];
    u32 byte_mask;

    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;

    switch (mode) {
    case 1:
        goto mode1;
    case 2:
        goto mode2;
    case 0:
    default:
        goto mode_default;
    }

mode1:
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_current_translate(&delta);
    matrix_rotation_angles_zyx(0, &result);
    render_matrix_pop();
    goto done;

mode2:
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_current_translate(&delta);
    matrix_rotation_angles_yxz(0, &result);
    render_matrix_pop();
    goto done;

mode_default:
    direction_to_rotation(&delta, &result);

done:

    byte_mask = (unsigned char)mask;
    if (mask & 1) {
        out[0] = result[0];
    }

    if (byte_mask & 2) {
        out[1] = result[1];
    }

    if (byte_mask & 4) {
        out[2] = result[2];
    }
}
