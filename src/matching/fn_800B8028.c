typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RibbonSegmentTextureIndexVec3 {
    f32 x;
    f32 y;
    f32 z;
} RibbonSegmentTextureIndexVec3;

typedef struct RibbonSegmentTextureIndexVec2 {
    f32 x;
    f32 y;
} RibbonSegmentTextureIndexVec2;

typedef struct RibbonSegmentTextureIndexSegment {
    u8 pad_00[0x0C];
    RibbonSegmentTextureIndexVec3 outer_0C;
    RibbonSegmentTextureIndexVec3 inner_18;
    u8 pad_24[0x1C];
    u8 alpha_40;
    u8 pad_41[0x0B];
    s32 frame_4C;
    s16 texture_50;
    u8 pad_52[6];
    struct RibbonSegmentTextureIndexSegment *next_58;
} RibbonSegmentTextureIndexSegment;

typedef struct RibbonSegmentTextureIndexView {
    u8 pad_00[0x18];
    u32 flags_18;
    u8 pad_1C[0x30];
    u32 blend_4C;
    u32 shade_mode_50;
    u8 pad_54[4];
    u32 projected_58;
    u32 red_5C;
    u32 green_60;
    u32 blue_64;
    u8 pad_68[0x2C];
    s32 scroll_x_94;
    s32 scroll_y_98;
} RibbonSegmentTextureIndexView;

typedef struct RibbonSegmentTextureIndexCamera {
    u8 pad_00[0x10];
    RibbonSegmentTextureIndexView *view_10;
} RibbonSegmentTextureIndexCamera;

typedef struct RibbonSegmentTextureIndexTrail {
    u8 pad_000[0x2C];
    u32 value_2C;
    u8 pad_030[0xD0];
    void *texture_100;
    u8 pad_104[0x72];
    u16 texture_index_176;
    u8 pad_178[0x50];
    RibbonSegmentTextureIndexCamera *camera_1C8;
    u8 pad_1CC[0x3C];
    s16 scroll_x_208;
    s16 scroll_y_20A;
    u8 pad_20C[0x50];
    RibbonSegmentTextureIndexSegment *segments_25C;
} RibbonSegmentTextureIndexTrail;

typedef struct RibbonSegmentTextureIndexState {
    u8 pad_00[0x08];
    s16 index_08;
    s16 x_0A;
    s16 y_0C;
    s16 z_0E;
    s16 w_10;
    u16 mode_12;
    s32 color_scale_14;
    s32 color_mode_18;
    u8 color_a_1C[4];
    u8 color_b_20[4];
    s16 offset_x_24;
    s16 offset_y_26;
    void *texture_28;
} RibbonSegmentTextureIndexState;

typedef struct RibbonSegmentTextureIndexRecord {
    u32 words[9];
    u32 value_24;
} RibbonSegmentTextureIndexRecord;

extern void render_matrix_project_to_screen(void *matrix, RibbonSegmentTextureIndexVec3 *input, RibbonSegmentTextureIndexVec2 *output);
extern u32 effect_param_pairs_count(void *owner, u32 index);
extern void *effect_parameter_address(void *root, u32 index);
extern void *pair_table_first_word(void *table, s32 index, s32 count);
extern void draw_context_init_default(void *record);
extern void effect_blend_mode_apply(void *record, s32 mode, u8 *shade);
extern s32 draw_context_push(void *record);
extern void render_set_clamped_wrap(s32 value);
extern void render_set_texture_filter(s32 value);
extern void effect_quad_draw_projected(f32 depth, RibbonSegmentTextureIndexState *state, void *positions, u32 index, s32 flags);
extern void effect_quad_draw_world(RibbonSegmentTextureIndexState *state, void *positions, u32 index, s32 flags);
extern s32 draw_context_pop(void *destination);

/* Resolves the segment's animation frame to a texture index in table 0x26. */
static inline s16 fn_800B8028_frame_index(RibbonSegmentTextureIndexTrail *trail, RibbonSegmentTextureIndexSegment *segment)
{
    u32 count = effect_param_pairs_count(trail, 0x26);
    void *table = effect_parameter_address(trail, 0x26);

    return (s32)pair_table_first_word(table, segment->frame_4C, count);
}

void ribbon_segment_texture_index(RibbonSegmentTextureIndexTrail *trail)
{
    RibbonSegmentTextureIndexVec3 corners[4];
    RibbonSegmentTextureIndexState state;
    RibbonSegmentTextureIndexRecord record;
    RibbonSegmentTextureIndexVec2 projected[4];
    u8 shade;
    RibbonSegmentTextureIndexSegment *segment;
    RibbonSegmentTextureIndexState *output;
    RibbonSegmentTextureIndexView *view;
    s16 scroll_dx;
    s16 scroll_dy;

    shade = 0;
    output = &state;
    for (segment = trail->segments_25C; segment != 0 && segment->next_58 != 0; segment = segment->next_58) {
        corners[0] = segment->outer_0C;
        corners[1] = segment->next_58->outer_0C;
        corners[2] = segment->next_58->inner_18;
        corners[3] = segment->inner_18;
        if (trail->camera_1C8->view_10->projected_58 == 1) {
            render_matrix_project_to_screen(0, &corners[0], &projected[0]);
            render_matrix_project_to_screen(0, &corners[1], &projected[1]);
            render_matrix_project_to_screen(0, &corners[2], &projected[2]);
            render_matrix_project_to_screen(0, &corners[3], &projected[3]);
        }
        if (trail->camera_1C8->view_10->blend_4C == 1 && trail->texture_100 != 0) {
            state.index_08 = fn_800B8028_frame_index(trail, segment);
            state.texture_28 = trail->texture_100;
        } else {
            state.texture_28 = 0;
        }
        state.color_a_1C[0] = segment->alpha_40;
        state.color_b_20[0] = segment->next_58->alpha_40;
        state.offset_x_24 = trail->scroll_x_208;
        state.offset_y_26 = trail->scroll_y_20A;
        state.mode_12 = 0;
        state.x_0A = segment->texture_50;
        state.y_0C = segment->next_58->texture_50;
        state.z_0E = 0;
        state.w_10 = 0xFF;
        if (state.x_0A > state.y_0C) {
            state.y_0C = 0xFF;
        }
        view = trail->camera_1C8->view_10;
        state.color_b_20[1] = state.color_a_1C[1] = view->red_5C;
        state.color_b_20[2] = state.color_a_1C[2] = view->green_60;
        state.color_b_20[3] = state.color_a_1C[3] = view->blue_64;
        if (state.color_a_1C[1] != 0 || state.color_a_1C[2] != 0 || state.color_a_1C[3] != 0) {
            state.color_mode_18 = 1;
        } else {
            state.color_mode_18 = 0;
        }
        draw_context_init_default(&record);
        effect_blend_mode_apply(&record, trail->camera_1C8->view_10->shade_mode_50, &shade);
        state.color_a_1C[0] = 0.003921569f * (state.color_a_1C[0] * shade);
        state.color_b_20[0] = 0.003921569f * (state.color_b_20[0] * shade);
        if (trail->camera_1C8->view_10->shade_mode_50 == 3) {
            state.color_scale_14 = 1;
        } else {
            state.color_scale_14 = 0;
        }
        record.value_24 = trail->value_2C;
        draw_context_push(&record);
        render_set_clamped_wrap(0);
        render_set_texture_filter(0x2000);
        view = trail->camera_1C8->view_10;
        if (view->projected_58 == 1) {
            if (view->flags_18 & 0x80000) {
                trail->texture_index_176 = view->flags_18;
                effect_quad_draw_projected(-1.99f, output, projected, trail->texture_index_176, 1);
            } else {
                effect_quad_draw_projected(-1.99f, output, projected, trail->texture_index_176, 0);
            }
        } else {
            if (view->flags_18 & 0x80000) {
                trail->texture_index_176 = view->flags_18;
                effect_quad_draw_world(output, corners, trail->texture_index_176, 1);
            } else {
                effect_quad_draw_world(output, corners, trail->texture_index_176, 0);
            }
        }
        draw_context_pop(0);
    }
    view = trail->camera_1C8->view_10;
    scroll_dx = view->scroll_x_94;
    scroll_dy = view->scroll_y_98;
    trail->scroll_x_208 += scroll_dx;
    trail->scroll_y_20A += scroll_dy;
    if (trail->scroll_x_208 < -0xFF) {
        trail->scroll_x_208 += 0x1FE;
    }
    if (trail->scroll_x_208 > 0xFF) {
        trail->scroll_x_208 -= 0x1FE;
    }
    if (trail->scroll_y_20A < -0xFF) {
        trail->scroll_y_20A += 0x1FE;
    }
    if (trail->scroll_y_20A > 0xFF) {
        trail->scroll_y_20A -= 0x1FE;
    }
}
