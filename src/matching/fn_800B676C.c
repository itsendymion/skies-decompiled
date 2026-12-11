typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef union Color {
    u8 bytes[4];
    u32 word;
} Color;

typedef struct Node Node;
struct Node {
    Vec3 position;
    f32 width_0c;
    Node *next_10;
};

typedef struct Settings {
    s32 count_00;
    u8 pad_04[0x10];
    u32 flags_14;
    u8 pad_18[0x74 - 0x18];
    u32 color_mode_74;
    u32 color0_r_78;
    u32 color0_g_7c;
    u32 color0_b_80;
    f32 outline_84;
    u32 color1_r_88;
    u32 color1_g_8c;
    u32 color1_b_90;
    u8 pad_94[8];
    void *textured_9c;
    u32 texture_index_a0;
    u8 pad_a4[0x1c];
    void *perspective_c0;
} Settings;

typedef struct Manager {
    u8 pad_00[0x10];
    Settings *settings_10;
} Manager;

typedef struct Owner {
    u8 pad_000[0x2c];
    u32 context_value_2c;
    u8 pad_030[0xd0];
    void *resource_100;
    u8 pad_104[0x72];
    u16 flags_176;
    u8 pad_178[0x50];
    Manager *manager_1c8;
    u8 pad_1cc[0x90];
    Node *nodes_25c;
} Owner;

typedef struct RenderState {
    u8 pad_00[8];
    s16 texture_index_08;
    s16 tex_s0_0a;
    s16 tex_s1_0c;
    s16 tex_t0_0e;
    s16 tex_t1_10;
    u16 color_mode_12;
    s32 scale_color_14;
    s32 color_mode_18;
    Color color0_1c;
    Color color1_20;
    s16 coord_s_24;
    s16 coord_t_26;
    void *resource_28;
} RenderState;

typedef struct RouteState {
    s32 route_00;
    s32 course_04;
} RouteState;

typedef struct CameraState {
    u8 pad_00[0x18];
    f32 scale_18;
} CameraState;

typedef struct GeometryScratch {
    Vec3 translation;
    Vec3 transformed;
    Vec2 a;
    Vec2 b;
} GeometryScratch;

typedef struct ProjectionPair {
    Vec2 a;
    Vec2 b;
} ProjectionPair;

typedef enum RouteRibbonDrawBool {
    BOOL_800B676C_FALSE,
    BOOL_800B676C_TRUE
} RouteRibbonDrawBool;

static inline s32 is_special_course(s32 course)
{
    return course >= 500 && course < 600;
}

static inline RouteRibbonDrawBool normalize_special(s32 value)
{
    return value != 0;
}

extern u8 party_route[];
extern CameraState camera_projection;
extern const f32 lbl_80348E70;
extern const f64 lbl_80348E78;
extern const f32 lbl_80348E88;
extern const f32 lbl_80348E8C;
extern const f32 lbl_80348E90;
extern const f64 lbl_80348EA0;
extern const f32 lbl_80348ED8;
extern const f32 lbl_80348EF4;
extern const f32 lbl_80348F4C;
extern const f64 lbl_80348F50;
extern const f32 lbl_80348F58;

extern void draw_context_init_default(void *context);
extern void effect_blend_mode_apply(void *context, s32 mode, u8 *alpha);
extern s32 draw_context_push(void *context);
extern void draw_context_pop(s32 mode);
extern void render_matrix_project_to_screen(void *matrix, const Vec3 *input, Vec2 *output);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_transform_direction(void *matrix, const Vec3 *input, Vec3 *output);
extern void render_matrix_get_translation(void *matrix, Vec3 *output);
extern f64 fn_802629F0(f64 value, f64 power);
extern f32 math_signed_sqrt(f64 value);
extern void effect_quad_draw_projected(RenderState *state, Vec2 *points, f32 depth,
                        s32 flags, s32 side);

void route_ribbon_draw(Owner *owner)
{
    u8 alpha;
    ProjectionPair projected;
    Vec3 transformed;
    Vec3 translation;
    Vec2 inner_quad[4];
    Vec2 outline_quad[4];
    RenderState render;
    u32 context[10];
    f32 matrix[16];
    Settings *settings;
    s32 color0_r;
    s32 color0_g;
    s32 color0_b;
    s32 color1_r;
    s32 color1_g;
    s32 color1_b;
    Vec2 *b_ptr;
    Node *node;
    RenderState *render_ptr;
    s32 first;
    s32 has_secondary;
    s32 has_texture;
    RouteState *route;
    u32 saved_flags;
    f32 outline;
    f64 outline_abs;
    f32 dy_squared;
    f32 start_y;
    f32 start_x;
    f32 prior_inner_minus_x;
    f32 prior_inner_minus_y;
    f32 prior_inner_plus_x;
    f32 prior_inner_plus_y;
    f32 prior_outer_minus_x;
    f32 prior_outer_minus_y;
    f32 prior_outer_plus_x;
    f32 prior_outer_plus_y;

    alpha = 0;
    render_ptr = &render;
    first = 1;
    node = owner->nodes_25c;
    has_secondary = 0;
    settings = owner->manager_1c8->settings_10;
    has_texture = 0;
    saved_flags = 0;
    outline_abs = __fabs(settings->outline_84);
    outline = (f32)outline_abs;
    draw_context_init_default(context);
    effect_blend_mode_apply(context, settings->color_mode_74, &alpha);
    if (settings->color_mode_74 == 3) {
        render.scale_color_14 = 1;
    } else {
        render.scale_color_14 = 0;
    }

    color0_r = settings->color0_r_78;
    color0_g = settings->color0_g_7c;
    color0_b = settings->color0_b_80;
    if (color0_r != 0 || color0_g != 0 || color0_b != 0) {
        render.color_mode_18 = 1;
    } else {
        render.color_mode_18 = 0;
    }

    if (settings->textured_9c != 0) {
        has_texture = 1;
        render.texture_index_08 = (s16)settings->texture_index_a0;
    }

    render.coord_t_26 = 0;
    render.coord_s_24 = 0;
    render.tex_s0_0a = 0;
    render.tex_s1_0c = 0xff;
    render.tex_t0_0e = 0;
    render.tex_t1_10 = 0xff;
    render.color_mode_12 = 0;

    color1_r = settings->color1_r_88;
    color1_g = settings->color1_g_8c;
    color1_b = settings->color1_b_90;
    if ((color1_r != 0 || color1_g != 0 || color1_b != 0) &&
        render.color_mode_18 != 0) {
        has_secondary = 1;
    }

    context[9] = owner->context_value_2c;
    draw_context_push(context);

    {
        RouteRibbonDrawBool special = BOOL_800B676C_FALSE;

        render.resource_28 = 0;
        route = (RouteState *)party_route;
        special = normalize_special(is_special_course(route->course_04));
        if (special != BOOL_800B676C_FALSE) {
            saved_flags = owner->flags_176;
            if (((RouteState *)party_route)->route_00 == 0x219 ||
                ((RouteState *)party_route)->route_00 == 0x1fa ||
                ((owner->manager_1c8->settings_10->count_00 > 4
                      ? owner->manager_1c8->settings_10->flags_14
                      : 0) & 4) != 0) {
                owner->flags_176 |= 0x5000;
            } else {
                owner->flags_176 |= 0x1000;
            }
        }
    }

    b_ptr = &projected.b;
    while (node != 0 && node->next_10 != 0) {
        f32 depth;
        f32 perspective;
        f32 dx_squared;
        f32 length;
        f32 expanded;
        f32 x_normal;
        f32 inner_x;
        f32 inner_y;
        f32 outer_y;
        f32 outer_x;
        f32 node_width;
        f32 y_normal;
        s32 clipped = 0;
        s32 alpha_value;

        render_matrix_project_to_screen(0, &node->position, &projected.a);
        render_matrix_project_to_screen(0, &node->next_10->position, b_ptr);
        render_matrix_copy_current_out(matrix);
        render_matrix_transform_direction(matrix, &node->position, &transformed);
        render_matrix_get_translation(matrix, &translation);

        depth = lbl_80348EF4 * (transformed.z + translation.z);
        if (depth < lbl_80348E88) {
            clipped = 1;
        }
        if (!(depth < lbl_80348E88)) {
            depth *= lbl_80348EF4;
        }

        if (settings->perspective_c0 != 0 && depth < lbl_80348E88) {
            f32 depth_scale = lbl_80348EF4 / depth;
            perspective = lbl_80348F4C * (depth_scale * camera_projection.scale_18);
        } else {
            perspective = lbl_80348E70;
        }

        {
            f32 x;
            f32 y;
            if ((x = projected.a.x) < lbl_80348E8C && x > lbl_80348E88 &&
                (y = projected.a.y) < lbl_80348E90 && y > lbl_80348E88) {
            } else if ((x = projected.b.x) < lbl_80348E8C && x > lbl_80348E88 &&
                       (y = projected.b.y) < lbl_80348E90 && y > lbl_80348E88) {
            } else {
                clipped = 1;
            }
        }

        dy_squared = (f32)fn_802629F0(projected.b.y - projected.a.y,
                                      lbl_80348F50);
        dx_squared = (f32)fn_802629F0(projected.b.x - projected.a.x,
                                      lbl_80348F50);
        length = math_signed_sqrt(dx_squared + dy_squared);
        x_normal = perspective * ((projected.b.y - (start_y = projected.a.y)) / length);
        y_normal = perspective * ((projected.b.x - (start_x = projected.a.x)) / length);
        node_width = node->width_0c;
        expanded = node_width + outline;
        inner_x = node_width * x_normal;
        inner_y = node_width * y_normal;
        outer_x = x_normal * expanded;
        outer_y = y_normal * expanded;

        if (first != 0) {
            inner_quad[0].x = start_x - inner_x;
            inner_quad[0].y = start_y + inner_y;
            inner_quad[1].x = start_x + inner_x;
            inner_quad[1].y = start_y - inner_y;
        } else {
            inner_quad[0].x = prior_inner_minus_x;
            inner_quad[0].y = prior_inner_minus_y;
            inner_quad[1].x = prior_inner_plus_x;
            inner_quad[1].y = prior_inner_plus_y;
        }

        prior_inner_minus_x = projected.b.x - inner_x;
        prior_inner_minus_y = projected.b.y + inner_y;
        prior_inner_plus_x = projected.b.x + inner_x;
        prior_inner_plus_y = projected.b.y - inner_y;
        inner_quad[3].x = prior_inner_minus_x;
        inner_quad[3].y = prior_inner_minus_y;
        inner_quad[2].x = prior_inner_plus_x;
        inner_quad[2].y = prior_inner_plus_y;

        render.color0_1c.bytes[0] = 0xff;
        if (render.color_mode_18 != 0) {
            render.color1_20.bytes[1] = (u8)color0_r;
            render.color0_1c.bytes[1] = (u8)color0_r;
            render.color1_20.bytes[2] = (u8)color0_g;
            render.color0_1c.bytes[2] = (u8)color0_g;
            render.color1_20.bytes[3] = (u8)color0_b;
            render.color0_1c.bytes[3] = (u8)color0_b;
        }
        if (has_texture != 0) {
            render.resource_28 = owner->resource_100;
        }

        alpha_value = (u8)(lbl_80348F58 *
                           (f32)(render.color0_1c.bytes[0] * alpha));
        render.color1_20.bytes[0] = (u8)alpha_value;
        render.color0_1c.bytes[0] = (u8)alpha_value;
        if (clipped == 0) {
            effect_quad_draw_projected(render_ptr, inner_quad, depth, owner->flags_176, 0);
        }

        {
            u8 old_alpha = render.color0_1c.bytes[0];
            render.color1_20.bytes[0] = 0;
            render.resource_28 = 0;
            render.color0_1c.bytes[0] =
                (u8)(lbl_80348ED8 * (f32)old_alpha);
        }
        if (has_secondary != 0) {
            render.color1_20.bytes[1] = (u8)color1_r;
            render.color0_1c.bytes[1] = (u8)color1_r;
            render.color1_20.bytes[2] = (u8)color1_g;
            render.color0_1c.bytes[2] = (u8)color1_g;
            render.color1_20.bytes[3] = (u8)color1_b;
            render.color0_1c.bytes[3] = (u8)color1_b;
        }

        if (lbl_80348E88 != outline) {
            outline_quad[0].x = inner_quad[0].x;
            outline_quad[0].y = inner_quad[0].y;
            outline_quad[3].x = inner_quad[3].x;
            outline_quad[3].y = inner_quad[3].y;
            if (first != 0) {
                outline_quad[1].x = projected.a.x - outer_x;
                outline_quad[1].y = projected.a.y + outer_y;
            } else {
                outline_quad[1].x = prior_outer_minus_x;
                outline_quad[1].y = prior_outer_minus_y;
            }
            prior_outer_minus_x = projected.b.x - outer_x;
            prior_outer_minus_y = projected.b.y + outer_y;
            outline_quad[2].x = prior_outer_minus_x;
            outline_quad[2].y = prior_outer_minus_y;
            if (clipped == 0) {
                effect_quad_draw_projected(render_ptr, outline_quad, depth,
                            owner->flags_176, 1);
            }

            outline_quad[0].x = inner_quad[1].x;
            outline_quad[0].y = inner_quad[1].y;
            outline_quad[3].x = inner_quad[2].x;
            outline_quad[3].y = inner_quad[2].y;
            if (first != 0) {
                outline_quad[1].x = projected.a.x + outer_x;
                outline_quad[1].y = projected.a.y - outer_y;
            } else {
                outline_quad[1].x = prior_outer_plus_x;
                outline_quad[1].y = prior_outer_plus_y;
            }
            prior_outer_plus_x = projected.b.x + outer_x;
            prior_outer_plus_y = projected.b.y - outer_y;
            outline_quad[2].x = prior_outer_plus_x;
            outline_quad[2].y = prior_outer_plus_y;
            if (clipped == 0) {
                effect_quad_draw_projected(render_ptr, outline_quad, depth,
                            owner->flags_176, 1);
            }
        }

        if (first != 0) {
            first = 0;
        }
        node = node->next_10;
    }

    {
        s32 restore = 0;

        if (route->course_04 >= 500 && route->course_04 < 600) {
            restore = 1;
        }
        restore = restore != 0;
        if (restore != 0) {
            owner->flags_176 = (u16)saved_flags;
        }
    }
    draw_context_pop(0);
}
