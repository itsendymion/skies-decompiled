typedef signed int s32;
typedef float f32;

extern s32 motion_resolve_node(void *item, f32 *pos, s32 *angles, f32 *scale, f32 *rot);
extern void render_matrix_current_translate(f32 *pos);
extern void render_matrix_current_rotate_euler(s32 *angles, s32 repeat_z);
extern void render_matrix_current_rotate_quaternion(f32 *rot);
extern void render_matrix_current_scale(f32 *scale);

void motion_apply_node(void *item) {
    f32 pos[3];
    f32 scale[3];
    s32 angles[3];
    f32 rot[4];
    s32 kind;

    kind = motion_resolve_node(item, pos, angles, scale, rot);
    render_matrix_current_translate(pos);
    switch (kind) {
    case 0:
        render_matrix_current_rotate_euler(angles, 0);
        break;
    case 1:
        render_matrix_current_rotate_euler(angles, 1);
        break;
    default:
        render_matrix_current_rotate_quaternion(rot);
        break;
    }
    render_matrix_current_scale(scale);
}
