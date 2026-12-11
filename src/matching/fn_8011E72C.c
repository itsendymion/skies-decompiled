typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct StreakQuadUpdateVec2 {
    f32 x;
    f32 y;
} StreakQuadUpdateVec2;

typedef struct StreakQuadUpdateVec3 {
    f32 x;
    f32 y;
    f32 z;
} StreakQuadUpdateVec3;

typedef struct StreakQuadUpdateVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} StreakQuadUpdateVertex;

typedef struct StreakQuadUpdateQuad {
    StreakQuadUpdateVertex vertices[4];
} StreakQuadUpdateQuad;

typedef struct StreakQuadUpdateData {
    u32 flags;
    StreakQuadUpdateVec2 target_04;
    s32 size_0C;
    s32 size_10;
    s32 size_14;
    char pad_18[0x0C];
    s32 count_24;
    s32 count_28;
    s32 count_2C;
    f32 spread_30;
    f32 spread_34;
    f32 spacing_38;
    f32 scale_3C;
    char pad_40[0x0C];
    s32 angle_4C;
    f32 fraction_50;
    s16 mode_54;
    s16 operation_56;
    f32 curve_58[8];
    StreakQuadUpdateVec2 curve_out_78;
    void *owner_80;
    char pad_84[4];
    StreakQuadUpdateQuad *quads_88;
    char shadow_8C[0x4C];
} StreakQuadUpdateData;

typedef struct StreakQuadUpdateRenderState {
    char pad_00[4];
    char pad_04[0x15];
    unsigned char kind_19;
} StreakQuadUpdateRenderState;

typedef struct StreakQuadUpdateRender {
    char pad_00[4];
    StreakQuadUpdateRenderState *state_04;
} StreakQuadUpdateRender;

typedef struct StreakQuadUpdateView {
    char pad_00[0x38];
    StreakQuadUpdateVec3 position_38;
    char pad_44[0x70];
    StreakQuadUpdateVec3 offset_B4;
    char pad_C0[0x118];
    StreakQuadUpdateRender *render_1D8;
} StreakQuadUpdateView;

typedef struct StreakQuadUpdateSub {
    char pad_00[0x1A0];
    s32 value_1A0;
} StreakQuadUpdateSub;

typedef struct StreakQuadUpdateInner {
    char pad_00[0x1D8];
    StreakQuadUpdateSub *sub_1D8;
    char pad_1DC[0x80];
    StreakQuadUpdateData *data_25C;
} StreakQuadUpdateInner;

typedef struct StreakQuadUpdateContext {
    u32 words[7];
    s32 mode;
    s32 operation;
    u32 other;
} StreakQuadUpdateContext;

typedef struct StreakQuadUpdateMatrix {
    f32 m[4][4];
} StreakQuadUpdateMatrix;

extern StreakQuadUpdateView *actor_script_target(StreakQuadUpdateInner *inner);
extern void render_matrix_copy_current_out(StreakQuadUpdateMatrix *matrix);
extern void render_matrix_transform_direction(StreakQuadUpdateMatrix *matrix, const StreakQuadUpdateVec3 *source,
                        StreakQuadUpdateVec3 *destination);
extern void render_matrix_get_translation(StreakQuadUpdateMatrix *matrix, StreakQuadUpdateVec3 *output);
extern void render_matrix_project_to_screen(StreakQuadUpdateMatrix *matrix, const StreakQuadUpdateVec3 *input,
                        StreakQuadUpdateVec2 *output);
extern void render_setup_empty_stub(void *value);
extern s32 streak_strip_rebuild(f32 depth, f32 x, f32 y, StreakQuadUpdateData *data);
extern double fn_802629B0(f32 y, f32 x);
extern void bspline_point_2d(f32 t, f32 *points, s32 count, s32 degree, StreakQuadUpdateVec2 *output);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern void streak_quad_queue(void *source, void *owner);
extern void draw_context_init_default(StreakQuadUpdateContext *context);
extern s32 draw_context_push(StreakQuadUpdateContext *context);
extern void draw_context_pop(s32 value);

static inline void fn_8011E72C_rotate(StreakQuadUpdateVertex *vertex, f32 cx, f32 cy, f32 x,
                                      f32 y, s32 angle)
{
    f32 s = angle_sine_16bit(angle);
    f32 c = angle_cosine_16bit(angle);
    f32 dx = x - cx;
    f32 dy = y - cy;

    vertex->x = cx + (dx * c - dy * s);
    vertex->y = cy + (dx * s + dy * c);
}

s32 streak_quad_update(StreakQuadUpdateInner *inner)
{
    s32 i;
    StreakQuadUpdateData *data;
    StreakQuadUpdateVec2 *target;
    StreakQuadUpdateQuad *quads;
    StreakQuadUpdateQuad *quad;
    StreakQuadUpdateView *view;
    s32 j;
    s32 curve;
    void *owner;
    f32 left;
    f32 top;
    f32 depth;
    f32 bottom;
    f32 x;
    f32 y;
    f32 scale;
    f32 cx;
    f32 cy;
    f32 size;
    f32 right;
    f32 t;
    StreakQuadUpdateVec2 screen;
    StreakQuadUpdateVec3 position;
    StreakQuadUpdateVec3 offset;
    StreakQuadUpdateVec3 transformed;
    StreakQuadUpdateMatrix matrix;
    StreakQuadUpdateContext context;

    data = inner->data_25C;
    target = &data->target_04;
    quads = data->quads_88;
    scale = 0.5f * data->scale_3C;
    view = actor_script_target(inner);
    if (view->render_1D8->state_04->kind_19 != 2) {
        return 0;
    }
    if ((data->flags & 0x10000) == 0) {
        data->flags |= 0x10000u;
        return 0;
    }
    position.x = view->position_38.x + view->offset_B4.x;
    position.y = view->position_38.y + view->offset_B4.y;
    position.z = view->position_38.z + view->offset_B4.z;
    render_matrix_copy_current_out(&matrix);
    render_matrix_transform_direction(&matrix, &position, &transformed);
    render_matrix_get_translation(&matrix, &offset);
    depth = transformed.z + offset.z - 1.0f;
    if (!(depth <= 0.0f)) {
        return 0;
    }
    render_matrix_project_to_screen(0, &position, &screen);
    x = screen.x;
    y = screen.y;
    if ((data->flags & 0x10) != 0 &&
        (x < 0.0f || x > 640.0f || y < 0.0f || y > 480.0f)) {
        return 0;
    }
    render_setup_empty_stub(target);
    if ((data->flags & 2) != 0) {
        target->x = 640.0f - x;
        target->y = 480.0f - y;
    } else if ((data->flags & 4) != 0) {
        target->x = (f32)(((320 - (s32)x) >> 1) + 320);
        target->y = (f32)(((240 - (s32)y) >> 1) + 240);
    } else if ((data->flags & 8) != 0) {
        target->x = (f32)(((320 - (s32)x) >> 2) + 320);
        target->y = (f32)(((240 - (s32)y) >> 2) + 240);
    }
    if (streak_strip_rebuild(depth, x, y, data) == 0) {
        return 0;
    }
    if ((data->flags & 0x40) != 0) {
        data->angle_4C = (s32)(10430.381f * (f32)fn_802629B0(y - target->y, x - target->x));
        if ((data->flags & 0x80) != 0) {
            data->angle_4C = 0x10000 - data->angle_4C;
        }
    }

    for (i = 0; i < data->count_24 + data->count_28; i++) {
        quad = quads++;
        if (i < data->count_24) {
            if (data->count_24 == 1) {
                t = data->fraction_50;
            } else {
                t = (f32)i / (f32)(data->count_24 - 1);
            }
            curve = data->flags & 0x400;
            if (curve == 0 || (data->flags & 0x800) == 0) {
                size = scale * (t * ((f32)data->size_10 - (f32)data->size_0C) + (f32)data->size_0C);
            }
            if (curve != 0) {
                bspline_point_2d(t, data->curve_58, 4, 3, &data->curve_out_78);
                t = 0.01f * data->curve_out_78.y;
            }
            if ((data->flags & 0x800) != 0) {
                size = scale * (t * ((f32)data->size_10 - (f32)data->size_0C) + (f32)data->size_0C);
            }
            cx = (target->x - x) * (t * data->spread_30) + x;
            cy = (target->y - y) * (t * data->spread_30) + y;
        } else {
            j = i - data->count_24;
            if (data->count_28 == 1) {
                t = 1.0f - data->fraction_50;
            } else {
                t = (f32)j / (f32)(data->count_28 - 1);
            }
            curve = data->flags & 0x400;
            if (curve == 0 || (data->flags & 0x800) == 0) {
                size = scale * (t * ((f32)data->size_14 - (f32)data->size_10) + (f32)data->size_10);
            }
            if (curve != 0) {
                bspline_point_2d(1.0f - t, data->curve_58, 4, 3, &data->curve_out_78);
                t = 1.0f - 0.01f * data->curve_out_78.y;
                if ((data->flags & 0x800) != 0) {
                    size = scale * (t * ((f32)data->size_14 - (f32)data->size_10) + (f32)data->size_10);
                }
                cx = (target->x - x) * (data->spread_34 + t) + x;
                cy = (target->y - y) * (data->spread_34 + t) + y;
            } else {
                cx = (target->x - x) * ((1.0f + data->spacing_38) * (f32)j + data->spread_34) + x;
                cy = (target->y - y) * ((1.0f + data->spacing_38) * (f32)j + data->spread_34) + y;
            }
        }
        left = cx - size;
        top = cy - size;
        bottom = cy + size;
        right = cx + size;
        if ((data->flags & 0x40) != 0) {
            render_setup_empty_stub(quad);
            fn_8011E72C_rotate(&quad->vertices[0], cx, cy, left, top, data->angle_4C);
            fn_8011E72C_rotate(&quad->vertices[1], cx, cy, left, bottom, data->angle_4C);
            render_setup_empty_stub(&quad->vertices[2]);
            fn_8011E72C_rotate(&quad->vertices[2], cx, cy, right, top, data->angle_4C);
            fn_8011E72C_rotate(&quad->vertices[3], cx, cy, right, bottom, data->angle_4C);
        } else {
            quad->vertices[0].x = quad->vertices[1].x = left;
            quad->vertices[2].x = quad->vertices[3].x = right;
            quad->vertices[0].y = quad->vertices[2].y = top;
            quad->vertices[1].y = quad->vertices[3].y = bottom;
        }
    }

    if (inner->sub_1D8->value_1A0 == 0) {
        if ((data->flags & 0x20100) == 0x20100) {
            streak_quad_queue(data->shadow_8C, 0);
        }
        if ((data->flags & 1) != 0) {
            draw_context_init_default(&context);
            context.mode = data->mode_54;
            context.operation = data->operation_56;
            draw_context_push(&context);
        }
        owner = data->owner_80;
        quad = data->quads_88;
        for (j = 0; j < data->count_2C; j++) {
            streak_quad_queue(quad++, owner);
        }
        if ((data->flags & 1) != 0) {
            draw_context_pop(0);
        }
    }
    data->flags &= ~0x20000u;
    return 1;
}
