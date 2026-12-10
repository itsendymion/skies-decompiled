typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

#pragma fp_contract on

extern f32 motion_link_blend;
extern s32 motion_has_visibility;
extern u16 motion_node_visibility;
extern f32 lbl_8034D258;

extern void motion_select_dispatch_record(s32 mode);
extern s32 motion_resolve_node(void *item, f32 *pos, s32 *angles, f32 *scale, f32 *rot);
extern void quaternion_from_euler(s32 *angles, f32 *out);
extern void quaternion_from_euler_other_order(s32 *angles, f32 *out);
extern void vector_blend(f32 *a, f32 *b, f32 *out, f32 t);
extern void render_matrix_current_translate(f32 *src);
extern void render_matrix_current_rotate_quaternion(f32 *src);
extern void render_matrix_current_scale(f32 *src);

void motion_apply_node_linked(void *item) {
    f32 pos_out[3];
    f32 scale_out[3];
    f32 rot_out[4];
    f32 rot1[4];
    s32 angles1[3];
    f32 scale1[3];
    f32 pos1[3];
    f32 rot0[4];
    s32 angles0[3];
    f32 scale0[3];
    f32 pos0[3];
    f32 inverse_blend;
    f32 blend;
    u16 saved_flags;
    s32 kind1;
    s32 kind0;

    blend = motion_link_blend;
    inverse_blend = lbl_8034D258 - blend;

    motion_select_dispatch_record(1);
    kind1 = motion_resolve_node(item, pos1, angles1, scale1, rot1);
    if (motion_has_visibility != 0) {
        saved_flags = motion_node_visibility;
    }

    motion_select_dispatch_record(0);
    kind0 = motion_resolve_node(item, pos0, angles0, scale0, rot0);
    if (motion_has_visibility != 0) {
        if (blend < lbl_8034D258) {
            motion_node_visibility = saved_flags;
        }
    }

    if (kind0 != 2) {
        if (kind0 == 0) {
            quaternion_from_euler(angles0, rot0);
        } else {
            quaternion_from_euler_other_order(angles0, rot0);
        }
    }

    if (kind1 != 2) {
        if (kind1 == 0) {
            quaternion_from_euler(angles1, rot1);
        } else {
            quaternion_from_euler_other_order(angles1, rot1);
        }
    }

    pos_out[0] = (pos0[0] * inverse_blend) + (pos1[0] * blend);
    pos_out[1] = (pos0[1] * inverse_blend) + (pos1[1] * blend);
    pos_out[2] = (pos0[2] * inverse_blend) + (pos1[2] * blend);
    scale_out[0] = (scale0[0] * inverse_blend) + (scale1[0] * blend);
    scale_out[1] = (scale0[1] * inverse_blend) + (scale1[1] * blend);
    scale_out[2] = (scale0[2] * inverse_blend) + (scale1[2] * blend);

    vector_blend(rot0, rot1, rot_out, blend);
    render_matrix_current_translate(pos_out);
    render_matrix_current_rotate_quaternion(rot_out);
    render_matrix_current_scale(scale_out);
}

#pragma fp_contract reset
