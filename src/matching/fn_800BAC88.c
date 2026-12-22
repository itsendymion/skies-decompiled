typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct BAC_Resource {
    u8 pad_00[4];
    u32 count_04;
} BAC_Resource;

typedef struct BAC_Owner {
    u8 pad_000[0x1c];
    f32 motion_1c;
    u8 pad_020[0x5c - 0x20];
    Vec3 result_5c;
    u8 pad_068[0xe4 - 0x68];
    void *resource_owner_e4;
    BAC_Resource *resource_e8;
    u8 pad_0ec[0x100 - 0xec];
    void *model_100;
    u8 pad_104[0x11c - 0x104];
    Vec3 speed_11c;
    Vec3 fallback_128;
    u8 pad_134[0x18c - 0x134];
    f32 resource_motion_18c;
    u8 pad_190[0x204 - 0x190];
    s16 sound_a_204;
    s16 sound_b_206;
    u8 pad_208[4];
    Vec3 field_20c;
    u8 pad_218[0x24c - 0x218];
    Vec3 field_24c;
} BAC_Owner;

typedef struct BAC_Frame {
    s32 flags;
    s32 count;
    void *table;
    s32 index;
    s32 current;
    s32 position;
    f32 distance;
    u8 pad_1c[0x28 - 0x1c];
    Vec3 input;
    Vec3 output;
    Vec3 work;
    Vec3 angles;
    u8 pad_58[0x64 - 0x58];
    s32 value_64;
    s32 value_68;
    s32 value_6c;
    u8 pad_70[0xb8 - 0x70];
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;
    u16 range_c4;
    u16 range_c6;
    s32 value_c8;
    s32 value_cc;
    s32 value_d0;
    s16 range_d4;
    s16 range_d6;
    Vec3 add_d8;
    s16 range_e4;
    s16 range_e6;
    Vec3 add_e8;
    s16 range_f4;
    s16 range_f6;
    s8 angle_gate_f8;
    u8 pad_f9;
    s16 range_fa;
    s16 range_fc;
    s16 range_fe;
    s16 range_100;
    s16 range_102;
    f32 step_104;
    f32 step_108;
    s16 range_10c;
    s16 range_10e;
} BAC_Frame;

typedef struct BAC_Constants {
    u8 pad_000[0xcc];
    Vec3 base_cc;
    Vec3 extra_d8;
    u8 pad_0e4[0xf0 - 0xe4];
    Vec3 resource_base_f0;
    Vec3 resource_angles_fc;
    Vec3 resource_extra_108;
} BAC_Constants;

extern BAC_Constants effect_children_vector_constants;
extern const f32 lbl_80348F7C;
extern const f32 lbl_80348F80;
extern const double lbl_80348FA0;
extern f32 camera_view[3];

extern void effect_object_resolve_placement(BAC_Owner *);
extern void point_push_from_origin(Vec3 *, Vec3 *, f32);
extern void motion_sample_first_node(void *, Vec3 *, Vec3 *, Vec3 *, f32);
extern u32 pair_table_second_word(void *, u32, u32);
extern void texcoord_clear_tree_flags(void *);
extern void texcoord_translate_tree_forward(void *, s16, s16, s32);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32);
extern void render_matrix_current_rotate_euler(void *, s32);
extern void render_matrix_transform_point(s32, Vec3 *, Vec3 *);
extern void render_matrix_pop(void);
extern void matrix_rotation_angles_yxz(s32, void *);

void putmodel_ex_step_pose(BAC_Owner *owner, BAC_Frame *frame)
{
    BAC_Constants *constants = &effect_children_vector_constants;
    Vec3 base = constants->base_cc;
    Vec3 extra = constants->extra_d8;
    Vec3 local_a;
    Vec3 local_b;
    Vec3 local_c;
    Vec3 resource_extra;
    Vec3 transformed;
    f32 zero;
    s32 sound_mode;

    if ((frame->flags & 1) == 0 || (frame->flags & 2) != 0) {
        effect_object_resolve_placement(owner);
        frame->input = owner->field_24c;
        frame->output = owner->field_20c;
    }

    frame->work = frame->input;
    local_a.x = camera_view[0];
    local_a.y = camera_view[1];
    local_a.z = camera_view[2];
    zero = lbl_80348F80;
    if (frame->distance != zero) {
        point_push_from_origin(&frame->work, &local_a, -frame->distance);
    }

    if ((frame->flags & 4) != 0 && owner->resource_e8 != 0) {
        local_b = constants->resource_base_f0;
        local_c = constants->resource_angles_fc;
        resource_extra = constants->resource_extra_108;
        motion_sample_first_node(owner->resource_e8, &local_b, &local_c, &resource_extra,
                    owner->resource_motion_18c);
        base = local_b;
        extra = resource_extra;
    }

    if ((frame->flags & 8) != 0 && frame->index >= frame->range_c4) {
        if (frame->index < frame->range_c6 || frame->range_c6 == 0) {
            s32 step = frame->index - frame->range_c4 + 1;

            base.x += frame->delta_x * (f32)step;
            base.y += frame->delta_y * (f32)step;
            base.z += frame->delta_z * (f32)step;
        } else if (frame->index >= frame->range_c6 && frame->range_c6 != 0) {
            s32 step = frame->range_c6 - frame->range_c4 + 1;

            base.x += frame->delta_x * (f32)step;
            base.y += frame->delta_y * (f32)step;
            base.z += frame->delta_z * (f32)step;
        }
    }

    if ((frame->flags & 0x20) != 0 && frame->index >= frame->range_e4 &&
        frame->index < frame->range_e4 + frame->range_e6) {
        owner->speed_11c.x += frame->add_d8.x;
        owner->speed_11c.y += frame->add_d8.y;
        owner->speed_11c.z += frame->add_d8.z;
    }
    if ((frame->flags & 0x40) != 0 && frame->index >= frame->range_f4 &&
        frame->index < frame->range_f4 + frame->range_f6) {
        owner->speed_11c.x += frame->add_e8.x;
        owner->speed_11c.y += frame->add_e8.y;
        owner->speed_11c.z += frame->add_e8.z;
    }
    if ((frame->flags & 0x20) != 0 || (frame->flags & 0x40) != 0) {
        if (owner->speed_11c.x < 0.0f) owner->speed_11c.x = 0.0f;
        if (owner->speed_11c.y < 0.0f) owner->speed_11c.y = 0.0f;
        if (owner->speed_11c.z < 0.0f) owner->speed_11c.z = 0.0f;
    }

    if ((frame->flags & 0x80) == 0) {
        if (frame->index >= frame->range_fc) {
            if (frame->index < frame->range_fc + frame->range_100) {
                owner->motion_1c = lbl_80348F7C + frame->step_104 *
                    (f32)(frame->index - frame->range_fc + 1);
            } else {
                owner->motion_1c = 0.0f;
                frame->flags |= 0x80;
            }
        } else {
            owner->motion_1c = lbl_80348F7C;
        }
    } else if (frame->range_fe > 1 && frame->index > frame->range_fe) {
        owner->motion_1c = frame->step_108 * (f32)(frame->index - frame->range_fe);
    }
    if (owner->motion_1c < -1.0f) owner->motion_1c = -1.0f;

    if (owner->model_100 != 0 && frame->current >= 0) {
        if (frame->current == 0 && frame->position < frame->count) {
            frame->position++;
            if (frame->position == frame->count && (frame->flags & 2) != 0)
                frame->position = 0;
            if (frame->position < frame->count)
                frame->current = pair_table_second_word(frame->table, frame->position,
                                              frame->count) - 1;
        } else if (frame->position != frame->count) {
            frame->current--;
        }
        if (frame->position == frame->count && frame->position > 0)
            frame->position = frame->count - 1;
    }

    if ((frame->flags & 0x10) != 0 && frame->index >= frame->range_d4 &&
        (frame->index < frame->range_d6 || frame->range_d6 == 0)) {
        frame->value_6c += frame->value_d0;
        if (frame->angle_gate_f8 == 0) {
            frame->value_64 += frame->value_c8;
            frame->value_68 += frame->value_cc;
        }
    }

    sound_mode = -1;
    if ((frame->flags & 4) == 0) {
        if (owner->sound_a_204 != 0 && owner->sound_b_206 != 0)
            sound_mode = 2;
        else if (owner->sound_a_204 != 0)
            sound_mode = 0;
        else if (owner->sound_b_206 != 0)
            sound_mode = 1;
        if (sound_mode != -1) {
            texcoord_clear_tree_flags(owner->resource_owner_e4);
            texcoord_translate_tree_forward(owner->resource_owner_e4, owner->sound_a_204,
                        owner->sound_b_206, sound_mode);
        }
    }

    if ((frame->flags & 0x100) != 0 && (frame->flags & 0x1000) == 0 &&
        frame->index >= frame->range_10c) {
        if (frame->index >= frame->range_10e)
            frame->flags &= ~0x2000;
        else
            frame->flags |= 0x2000;
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_rotate_euler(&frame->output, 0);
    render_matrix_transform_point(0, &base, &transformed);
    frame->work.x += transformed.x;
    frame->work.y += transformed.y;
    frame->work.z += transformed.z;
    owner->fallback_128 = base;
    render_matrix_pop();
    render_matrix_current_rotate_euler(&frame->value_64, 0);
    matrix_rotation_angles_yxz(0, &frame->angles);
    owner->result_5c = extra;
    render_matrix_pop();
}
