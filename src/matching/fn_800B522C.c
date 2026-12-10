typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ProjectedQuad {
    Vec2 first;
    Vec2 second;
    Vec2 third;
    Vec2 fourth;
} ProjectedQuad;

typedef struct WorldQuad {
    Vec3 first;
    Vec3 second;
    Vec3 third;
    Vec3 fourth;
} WorldQuad;

typedef struct RenderContext {
    u32 words[10];
} RenderContext;

typedef struct TrailSettings {
    u8 pad_00[0x4c];
    u32 use_resource_4c;
    u32 blend_mode_50;
    u8 pad_54[4];
    u32 project_58;
    u8 pad_5c[0x7c - 0x5c];
    u32 color_mode_7c;
    u32 opacity_80;
    u8 pad_84[0xd0 - 0x84];
    u32 angle_step_0_d0;
    u32 angle_step_1_d4;
} TrailSettings;

typedef struct TrailContainer {
    u8 pad_00[0x10];
    TrailSettings *settings_10;
} TrailContainer;

typedef struct TrailNode TrailNode;

struct TrailNode {
    u8 pad_00[0x0c];
    Vec3 first_0c;
    Vec3 second_18;
    Vec3 first_24;
    Vec3 second_30;
    u32 flags_3c;
    u8 primary_40[4];
    u8 pad_44;
    u8 alternate_45[3];
    u8 pad_48[4];
    s32 resource_index_4c;
    s16 sequence_50;
    u8 pad_52[2];
    s16 edge_54;
    s16 edge_56;
    TrailNode *next_58;
};

typedef struct TrailOwner {
    u8 pad_000[0x1c];
    f32 color_scale_01c;
    u8 pad_020[0x2c - 0x20];
    u32 render_value_02c;
    u8 pad_030[0x100 - 0x30];
    void *resource_100;
    u8 pad_104[0x176 - 0x104];
    u16 draw_id_176;
    u8 pad_178[0x1c8 - 0x178];
    TrailContainer *container_1c8;
    u8 pad_1cc[0x208 - 0x1cc];
    s16 angle_208;
    s16 angle_20a;
    u8 pad_20c[0x25c - 0x20c];
    TrailNode *nodes_25c;
} TrailOwner;

typedef struct TrailPacket {
    u32 unused_00;
    u32 unused_04;
    u16 resource_08;
    s16 sequence_0a;
    s16 next_sequence_0c;
    s16 edge_0e;
    s16 next_edge_10;
    s16 pass_12;
    s32 mode_14;
    s32 use_color_18;
    u8 colors_1c[8];
    s16 angles_24[2];
    void *resource_28;
} TrailPacket;

extern const f32 lbl_80348E70;
extern const f32 lbl_80348E88;
extern const f32 lbl_80348E9C;
extern const f32 lbl_80348ED8;
extern const f32 lbl_80348F3C;
extern const f32 lbl_80348F40;

extern void draw_context_init_default(RenderContext *context);
extern void effect_blend_mode_apply(RenderContext *context, s32 mode, u8 *value);
extern void render_set_clamped_wrap(s32 mode);
extern void render_set_texture_filter(s32 mode);
extern void render_set_depth_test(s32 a, s32 b, s32 c);
extern void render_matrix_project_to_screen(void *matrix, const Vec3 *input, Vec2 *output);
extern u32 effect_param_pairs_count(TrailOwner *owner, u32 index);
extern void *effect_parameter_address(TrailOwner *owner, u32 index);
extern void *pair_table_first_word(void *table, s32 index, s32 count);
extern s32 draw_context_push(const RenderContext *context);
extern void effect_quad_draw_projected(f32 scale, TrailPacket *packet, Vec2 *corners,
                        s32 draw_id, s32 mode);
extern void effect_quad_draw_world(TrailPacket *packet, Vec3 *corners, u32 draw_id,
                        s32 mode);
extern void draw_context_pop(s32 mode);

static inline void project_quad(WorldQuad *corners, ProjectedQuad *projected)
{
    render_matrix_project_to_screen(0, &corners->first, &projected->first);
    render_matrix_project_to_screen(0, &corners->second, &projected->second);
    render_matrix_project_to_screen(0, &corners->third, &projected->third);
    render_matrix_project_to_screen(0, &corners->fourth, &projected->fourth);
}

/*
 * Settings are fetched through an inline accessor: the inlined result is
 * coloured like a call-result local, ranking above the six hoisted
 * corner/projection address temporaries (retail settings r30, addresses
 * r29..r24). A plain initialiser ranks it below them (r24).
 */
static inline const TrailSettings *trail_settings(TrailOwner *owner)
{
    return owner->container_1c8->settings_10;
}

void trail_effect_draw(TrailOwner *owner)
{
    u8 blend_alpha = 0;
    const TrailSettings *settings = trail_settings(owner);
    WorldQuad corners;
    ProjectedQuad projected;
    TrailPacket packet;
    RenderContext context;
    TrailNode *node;
    TrailPacket *packet_ptr = &packet;
    s16 angle_step_0;
    s16 angle_step_1;
    f32 opacity;

    draw_context_init_default(&context);

    opacity = (f32)settings->opacity_80 / lbl_80348F3C;
    node = owner->nodes_25c;
    if (opacity <= lbl_80348E88) {
        opacity = lbl_80348ED8;
    } else if (opacity > lbl_80348E70) {
        opacity = lbl_80348E70;
    }

    effect_blend_mode_apply(&context, settings->blend_mode_50, &blend_alpha);
    if (settings->blend_mode_50 == 3) {
        packet_ptr->mode_14 = 1;
    } else {
        packet_ptr->mode_14 = 0;
    }
    context.words[9] = owner->render_value_02c;

    render_set_clamped_wrap(0);
    render_set_texture_filter(0x2000);
    render_set_depth_test(1, 3, 0);

    while (node != 0 && node->next_58 != 0) {
        if ((node->flags_3c & 1) != 0) {
            corners.first = node->first_24;
            corners.second = node->next_58->first_24;
            corners.third = node->next_58->second_30;
            corners.fourth = node->second_30;
            packet_ptr->edge_0e = node->edge_54;
            packet_ptr->next_edge_10 = node->edge_56;
        } else {
            corners.first = node->first_0c;
            corners.second = node->next_58->first_0c;
            corners.third = node->next_58->second_18;
            corners.fourth = node->second_18;
            packet_ptr->edge_0e = 0;
            packet_ptr->next_edge_10 = 0xff;
        }

        if (settings->project_58 == 1) {
            project_quad(&corners, &projected);
        }

        if (settings->use_resource_4c == 1 && owner->resource_100 != 0) {
            packet_ptr->resource_08 =
                (u16)(u32)pair_table_first_word(effect_parameter_address(owner, 0x3d),
                                     node->resource_index_4c,
                                     effect_param_pairs_count(owner, 0x3d));
            packet_ptr->resource_28 = owner->resource_100;
        } else {
            packet_ptr->resource_28 = 0;
        }

        packet_ptr->colors_1c[0] =
            (u8)((f32)node->primary_40[0] *
                 (lbl_80348E70 + owner->color_scale_01c));
        packet_ptr->colors_1c[4] =
            (u8)((f32)node->next_58->primary_40[0] *
                 (lbl_80348E70 + owner->color_scale_01c));
        packet_ptr->angles_24[0] = owner->angle_208;
        packet_ptr->angles_24[1] = owner->angle_20a;
        packet_ptr->sequence_0a = node->sequence_50;
        packet_ptr->next_sequence_0c = node->next_58->sequence_50;
        if (packet_ptr->sequence_0a > packet_ptr->next_sequence_0c) {
            packet_ptr->next_sequence_0c = 0xff;
        }

        packet_ptr->colors_1c[1] = node->primary_40[1];
        packet_ptr->colors_1c[2] = node->primary_40[2];
        packet_ptr->colors_1c[3] = node->primary_40[3];
        packet_ptr->colors_1c[5] = node->next_58->primary_40[1];
        packet_ptr->colors_1c[6] = node->next_58->primary_40[2];
        packet_ptr->colors_1c[7] = node->next_58->primary_40[3];
        packet_ptr->use_color_18 = 1;
        packet_ptr->pass_12 = 0;
        packet_ptr->colors_1c[0] =
            (u8)((f32)((s32)packet_ptr->colors_1c[0] * blend_alpha) /
                 lbl_80348E9C);
        packet_ptr->colors_1c[4] =
            (u8)((f32)((s32)packet_ptr->colors_1c[4] * blend_alpha) /
                 lbl_80348E9C);

        draw_context_push(&context);
        if (settings->project_58 == 1) {
            effect_quad_draw_projected(lbl_80348F40, packet_ptr, &projected.first,
                        owner->draw_id_176, 0);
        } else {
            effect_quad_draw_world(packet_ptr, &corners.first, owner->draw_id_176, 0);
        }

        if ((node->flags_3c & 1) != 0) {
            packet_ptr->colors_1c[0] = (u8)((f32)packet_ptr->colors_1c[0] * opacity);
            packet_ptr->colors_1c[4] = (u8)((f32)packet_ptr->colors_1c[4] * opacity);

            if (settings->color_mode_7c == 1 ||
                settings->color_mode_7c == 2) {
                packet_ptr->colors_1c[1] = node->alternate_45[0];
                packet_ptr->colors_1c[2] = node->alternate_45[1];
                packet_ptr->colors_1c[3] = node->alternate_45[2];
                packet_ptr->colors_1c[5] = node->next_58->alternate_45[0];
                packet_ptr->colors_1c[6] = node->next_58->alternate_45[1];
                packet_ptr->colors_1c[7] = node->next_58->alternate_45[2];
            }

            packet_ptr->pass_12 = 1;
            corners.first = node->first_0c;
            corners.second = node->next_58->first_0c;
            corners.third = node->next_58->first_24;
            corners.fourth = node->first_24;
            packet_ptr->edge_0e = 0;
            packet_ptr->next_edge_10 = node->edge_54;

            if (settings->project_58 == 1) {
                project_quad(&corners, &projected);
            }
            if (settings->project_58 == 1) {
                effect_quad_draw_projected(lbl_80348F40, packet_ptr, &projected.first,
                            owner->draw_id_176, 0);
            } else {
                effect_quad_draw_world(packet_ptr, &corners.first, owner->draw_id_176, 0);
            }

            corners.first = node->second_18;
            corners.second = node->next_58->second_18;
            corners.third = node->next_58->second_30;
            corners.fourth = node->second_30;
            packet_ptr->edge_0e = 0xff;
            packet_ptr->next_edge_10 = node->edge_56;

            if (settings->project_58 == 1) {
                project_quad(&corners, &projected);
            }
            if (settings->project_58 == 1) {
                effect_quad_draw_projected(lbl_80348F40, packet_ptr, &projected.first,
                            owner->draw_id_176, 0);
            } else {
                effect_quad_draw_world(packet_ptr, &corners.first, owner->draw_id_176, 0);
            }
        }

        draw_context_pop(0);
        node = node->next_58;
    }

    render_set_depth_test(1, 3, 1);

    angle_step_0 = (s16)settings->angle_step_0_d0;
    angle_step_1 = (s16)settings->angle_step_1_d4;
    owner->angle_208 += angle_step_0;
    owner->angle_20a += angle_step_1;
    if (owner->angle_208 < -0xff) {
        owner->angle_208 += 0x1fe;
    }
    if (owner->angle_208 > 0xff) {
        owner->angle_208 -= 0x1fe;
    }
    if (owner->angle_20a < -0xff) {
        owner->angle_20a += 0x1fe;
    }
    if (owner->angle_20a > 0xff) {
        owner->angle_20a -= 0x1fe;
    }
}
