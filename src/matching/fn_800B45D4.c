typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct MatrixWords {
    u32 word[16];
} MatrixWords;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec4f {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vec4f;

typedef union Color4 {
    struct {
        u8 first;
        u8 second;
        u8 third;
        u8 fourth;
    } channel;
    u32 packed;
} Color4;

typedef struct ColorPair {
    Color4 first;
    Color4 second;
} ColorPair;

typedef struct Rotation3 {
    s32 x;
    s32 y;
    s32 z;
} Rotation3;

typedef struct Node Node;

struct Node {
    u32 flags_00;
    MatrixWords transform_04;
    f32 value_44;
    u8 pad_48[0x6C - 0x48];
    s32 pending_rotation_6C;
    s32 field_70;
    Node *parent_74;
    Node *child_78;
    Node *next_7C;
};

typedef struct Config {
    u8 pad_00[0x48];
    f32 height_48;
    s32 segment_count_4C;
    s32 requested_levels_50;
    s32 color_54;
    s32 color_58;
    s32 color_5C;
    s32 color_60;
    s32 color_64;
    s32 color_68;
    s32 color_6C;
    s32 color_70;
    s32 field_74;
    u32 field_78;
    s32 depth_7C;
    u32 flag_80;
    s32 field_84;
    f32 position_x_88;
    f32 position_y_8C;
    f32 position_z_90;
    s32 field_94;
    s32 value_98;
    s32 value_9C;
    s32 value_A0;
    s32 field_A4;
    s32 limit_A8;
    s32 field_AC;
    s32 divisor_B0;
    s32 field_B4;
    s32 divisor_B8;
    s32 field_BC;
    s32 count_C0;
    s32 flag_C4;
    s32 flag_C8;
    u32 flag_CC;
    f32 scale_D0;
    u32 angle_D4;
    f32 scale_D8;
} Config;

typedef struct ResourceHolder {
    u8 pad_00[0x10];
    Config *config_10;
} ResourceHolder;

typedef struct PreviousOutput {
    u32 flags_00;
    u8 pad_04[0x78 - 0x04];
    s32 field_78;
} PreviousOutput;

typedef struct Owner {
    u8 pad_000[0x1C8];
    ResourceHolder *holder_1C8;
    u8 pad_1CC[0x200 - 0x1CC];
    s16 color_200;
    s16 color_202;
    u8 pad_204[0x268 - 0x204];
    PreviousOutput *previous_268;
} Owner;

typedef struct RenderContext {
    u8 fields_00[0x20];
    s32 mode_20;
    u32 field_24;
} RenderContext;

typedef struct Output {
    u32 flags_00;
    u8 pad_04[0x1C - 0x04];
    f32 height_1C;
    f32 transformed_height_20;
    u8 pad_24[0x28 - 0x24];
    f32 inverse_28;
    f32 inverse_2C;
    f32 position_x_30;
    f32 position_y_34;
    f32 position_z_38;
    f32 scale_3C;
    s32 angle_40;
    f32 scale_44;
    f32 rate_48;
    f32 color_as_float_4C;
    s32 value_50;
    s32 value_54;
    s32 value_58;
    s16 frame_5C;
    s16 end_frame_5E;
    s16 node_count_60;
    s16 field_62;
    s16 segment_count_64;
    s16 level_count_66;
    u16 field_68;
    u8 flag_6A;
    u8 flag_6B;
    s16 depth_6C;
    s8 field_6E;
    s8 state_6F;
    s8 field_70;
    s8 field_71;
    s8 field_72;
    s8 field_73;
    s16 count_74;
    s16 limit_76;
    u8 pad_78[0x7C - 0x78];
    s32 field_7C;
    Vec4f vector_80;
    Vec4f vector_90;
    Vec4f vector_A0;
    Vec4f vector_B0;
    Vec4f vector_C0;
    Vec4f vector_D0;
    RenderContext context_E0;
    Node *head_108;
    Node *first_ring_10C;
    Node *current_ring_110;
} Output;

extern const MatrixWords radial_ring_transform;
extern const f32 lbl_80348E70;
extern const f32 lbl_80348E88;
extern const f32 lbl_80348EE0;
extern const f32 lbl_80348F28;
extern const f32 lbl_80348F2C;
extern const f32 lbl_80348F30;
extern const f32 lbl_80348F34;

extern void draw_context_init_default(void *context);
extern void *arena_allocate_counted_list0(s32 count, u32 size);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern f32 angle_cosine_16bit(s32 angle);
extern void angle_sine_16bit(s32 angle);
extern void render_matrix_transform_point(void *matrix, const void *input, void *output);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_rotate_x(void *matrix, s32 angle);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_copy(const void *source, void *destination);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern void render_matrix_current_rotate_euler(Rotation3 *rotation, s32 repeat_z);

void radial_ring_mesh_build(Owner *owner, Output *output) {
    Vec3f source;
    Rotation3 rotation;
    ColorPair colors;
    Config *config;
    PreviousOutput *previous_output;
    Node *last;
    s32 ring_width;
    s32 accumulated_angle;
    Node *current;
    Node *previous;
    Node *base;
    Node *first_child;
    s32 step_angle;
    s32 run_index;
    s32 level;
    s32 total_nodes;
    s32 base_index;
    s32 node_index;
    s32 found_child;
    Node *anchor;
    s32 ring_index;
    s32 run_length;
    s32 requested_levels;
    s32 secondary_angle;
    s32 level_count;
    u8 primary_color;
    u8 secondary_color;
    f32 vertical_offset;
    f32 reciprocal;
    f32 inverse_value_2C;
    f32 inverse_value_28;
    f32 level_count_value;

    config = owner->holder_1C8->config_10;
    output->flags_00 = 0;
    previous_output = owner->previous_268;
    if (previous_output != 0) {
        previous_output->field_78 = -1;
        previous_output->flags_00 |= 0x200;
    }

    output->height_1C = config->height_48;
    output->segment_count_64 = config->segment_count_4C;
    requested_levels = config->requested_levels_50;
    if (requested_levels > output->segment_count_64) {
        requested_levels = output->segment_count_64;
    }
    output->segment_count_64 *= 2;

    colors.first.channel.second = config->color_54;
    colors.first.channel.third = config->color_58;
    colors.first.channel.fourth = config->color_5C;
    colors.second.channel.second = config->color_60;
    colors.second.channel.third = config->color_64;
    colors.second.channel.fourth = config->color_68;
    primary_color = config->color_6C;
    colors.first.channel.first = colors.second.channel.first = primary_color;
    secondary_color = config->color_70;
    output->field_68 = config->field_74;
    output->color_as_float_4C = primary_color;
    draw_context_init_default(&output->context_E0);
    if (config->field_78 != 0) {
        output->context_E0.mode_20 = 10;
    } else {
        output->context_E0.mode_20 = 6;
    }
    output->depth_6C = config->depth_7C;
    if (config->flag_80 != 0) {
        output->flags_00 |= 1;
    }
    output->field_73 = config->field_84;
    output->position_x_30 = config->position_x_88;
    output->position_y_34 = config->position_y_8C;
    output->position_z_38 = config->position_z_90;
    output->field_6E = config->field_94;
    output->value_50 = config->value_98;
    output->value_54 = config->value_9C;
    output->value_58 = config->value_A0;
    output->field_71 = config->field_A4;
    output->limit_76 = config->limit_A8;
    output->field_7C = config->field_AC;
    if (config->divisor_B0 == 0) {
        inverse_value_2C = lbl_80348E70;
    } else {
        inverse_value_2C = lbl_80348E70 / (f32)config->divisor_B0;
    }
    output->inverse_2C = inverse_value_2C;
    output->field_72 = config->field_B4;
    if (config->divisor_B8 == 0) {
        inverse_value_28 = lbl_80348E70;
    } else {
        inverse_value_28 = lbl_80348E70 / (f32)config->divisor_B8;
    }
    output->inverse_28 = inverse_value_28;
    output->field_70 = config->field_BC;
    output->count_74 = config->count_C0;
    output->flag_6A = config->flag_C4;
    output->flag_6B = config->flag_C8;
    if (config->flag_CC != 0) {
        output->flags_00 |= 0x40;
    }
    output->scale_3C = config->scale_D0;
    output->angle_40 = (s32)(lbl_80348F28 * (f32)config->angle_D4);
    output->scale_44 = config->scale_D8;

    if (output->flag_6A != 0) output->flags_00 |= 0x10;
    if (output->flag_6B != 0) output->flags_00 |= 0x20;
    if (output->angle_40 != 0) output->flags_00 |= 4;
    if (output->scale_3C != lbl_80348E88) output->flags_00 |= 8;
    if (output->scale_44 != lbl_80348E88) output->flags_00 |= 2;
    if (output->value_50 != 0 || output->value_54 != 0 ||
        output->value_58 != 0) {
        output->flags_00 |= 0x100;
    }
    if (output->position_x_30 != lbl_80348E88 ||
        output->position_y_34 != lbl_80348E88 ||
        output->position_z_38 != lbl_80348E88) {
        output->flags_00 |= 0x80;
    }

    output->frame_5C = 0;
    output->position_x_30 -= output->position_y_34;
    output->rate_48 = lbl_80348EE0 / (f32)output->field_68;
    owner->color_200 = primary_color;
    owner->color_202 = secondary_color;

    reciprocal = lbl_80348E70 / (f32)output->segment_count_64;
    step_angle = (s32)(10430.37835 * (f64)(lbl_80348F2C * reciprocal));
    secondary_angle =
        (s32)(10430.37835 * (f64)(lbl_80348F30 * reciprocal));

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();

    source.z = 0.0f;
    source.x = 0.0f;
    source.y = output->height_1C;
    rotation.y = 0;
    rotation.x = 0;
    rotation.z = secondary_angle;
    output->transformed_height_20 =
        output->height_1C * angle_cosine_16bit(secondary_angle);
    render_matrix_current_rotate_euler(&rotation, 1);
    render_matrix_transform_point(0, &source, &output->vector_80);
    render_matrix_pop();

    rotation.y = 0x2AAA;
    rotation.z = 0;
    level = 1;
    if (requested_levels > output->segment_count_64) {
        level_count_value = lbl_80348F34 * (f32)output->segment_count_64 +
                            lbl_80348E70;
    } else {
        level_count_value = (f32)requested_levels;
    }
    level_count = (s32)level_count_value;
    output->level_count_66 = level_count;
    render_matrix_current_rotate_euler(&rotation, 1);
    render_matrix_transform_point(0, &output->vector_80, &output->vector_90);
    render_matrix_transform_point(0, &output->vector_90, &output->vector_B0);
    render_matrix_transform_point(0, &output->vector_B0, &output->vector_D0);
    render_matrix_transform_point(0, &output->vector_D0, &output->vector_C0);
    render_matrix_transform_point(0, &output->vector_C0, &output->vector_A0);

    output->vector_D0.color = colors.second.packed;
    output->vector_B0.color = colors.second.packed;
    output->vector_A0.color = colors.second.packed;
    output->vector_C0.color = colors.first.packed;
    output->vector_90.color = colors.first.packed;
    output->vector_80.color = colors.first.packed;
    vertical_offset = output->vector_80.y;
    output->vector_D0.y = 0.0f;
    output->vector_C0.y = 0.0f;
    output->vector_B0.y = 0.0f;
    output->vector_A0.y = 0.0f;
    output->vector_90.y = 0.0f;
    output->vector_80.y = 0.0f;
    render_matrix_pop();

    current = arena_allocate_counted_list0(1, 0x80);
    current->transform_04 = radial_ring_transform;
    current->value_44 = 0.0f;
    base = current;
    last = base;
    accumulated_angle = step_angle;
    total_nodes = 1;
    ring_width = 6;
    output->head_108 = last;

    while (level < level_count) {
        total_nodes += ring_width;
        base_index = 0;
        node_index = 0;
        ring_index = 0;
        while (ring_index < ring_width) {
            previous = current;
            current = arena_allocate_counted_list0(1, 0x80);
            if (ring_index == 0) {
                base->child_78 = current;
                first_child = current;
                current->parent_74 = base;
            } else {
                previous->next_7C = current;
            }
            ring_index++;
            current->value_44 = base->value_44;
        }

        last->next_7C = first_child;
        previous = current;
        last = current;
        current = first_child;
        rotation.x = 0;
        rotation.y = 0x2AAA;
        found_child = 0;
        render_matrix_copy(0, &base->transform_04);

        while (base->child_78 == 0 || base->child_78 == 0 ||
               found_child == 0) {
            if (base->child_78 != 0) {
                anchor = base;
                found_child = 1;
            }
            run_length = 1;
            if (level != 1) {
                if ((base_index % (level - 1)) == 0) {
                    run_length = 2;
                }
            } else {
                run_length = 6;
            }

            run_index = 0;
            while (run_index < run_length) {
                if ((node_index % level) > 1 && (level % 2) == 0) {
                    render_matrix_push();
                    light_bank1_to_view_space();
                    light_bank2_to_view_space();
                    if (base->next_7C == first_child) {
                        render_matrix_copy(&current->transform_04,
                                    &anchor->transform_04);
                    } else {
                        render_matrix_copy(&current->transform_04,
                                    &base->next_7C->transform_04);
                    }
                    render_matrix_rotate_y(&current->transform_04, -0x2AAA);
                    render_matrix_rotate_x(&current->transform_04, step_angle);
                    render_matrix_rotate_y(&current->transform_04, 0x2AAA);
                    render_matrix_pop();
                    current->pending_rotation_6C = 0x2AAA;
                } else {
                    render_matrix_copy_current_out(&current->transform_04);
                    render_matrix_rotate_x(&current->transform_04, step_angle);
                }
                previous = current;
                current = current->next_7C;
                node_index++;
                render_matrix_current_rotate_euler(&rotation, 1);
                run_index++;
            }

            if (current == 0) {
                break;
            }
            base = base->next_7C;
            render_matrix_copy(0, &base->transform_04);
            base_index++;
        }

        accumulated_angle += step_angle;
        base = first_child;
        ring_width += 6;
        level++;
        angle_sine_16bit(accumulated_angle);
    }

    output->first_ring_10C = first_child;
    current = arena_allocate_counted_list0(1, 0x80);
    current->parent_74 = output->first_ring_10C;
    output->first_ring_10C->child_78 = current;
    previous->next_7C = current;
    output->node_count_60 = total_nodes;
    if (output->count_74 == 0) output->count_74 = total_nodes;
    if (output->limit_76 == 0) output->limit_76 = total_nodes;

    current = output->head_108;
    while (current != 0) {
        render_matrix_translate(&current->transform_04, 0.0f, vertical_offset, 0.0f);
        current = current->next_7C;
    }
    render_matrix_pop();

    current = output->head_108;
    while (current != 0) {
        if (current->pending_rotation_6C != 0) {
            render_matrix_rotate_y(&current->transform_04,
                        current->pending_rotation_6C);
            current->pending_rotation_6C = 0;
        }
        current = current->next_7C;
    }
}
