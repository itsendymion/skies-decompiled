typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec2 { f32 x, y; } Vec2;
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Mtx44 { f32 m[4][4]; } Mtx44;
typedef struct RenderContext { u32 words[10]; } RenderContext;
typedef struct Vertex { f32 x, y, z; u32 color; } Vertex;


typedef struct TrailData {
    u32 flags_00;
    u16 width_04;
    u16 point_count_06;
    s16 context_07_08;
    s16 context_08_0a;
    u8 start_a_0c, start_r_0d, start_g_0e, start_b_0f;
    u8 end_a_10, end_r_11, end_g_12, end_b_13;
    f32 depth_14;
    Vec3 *position_18;
    Vec2 current_1c;
    Vec2 *points_24;
    Vec3 *world_points_28;
    f32 previous_length_2c;
} TrailData;

typedef struct QuadStrip {
    Vec2 *points;
    u32 *colors;
} QuadStrip;

typedef struct Task { u8 pad_00[0x19]; u8 state_19; } Task;

typedef struct ActiveSub {
    u8 pad_000[4];
    Task *task_004;
    u8 pad_008[0x1a0 - 8];
    s32 mode_1a0;
} ActiveSub;

typedef struct Active {
    u8 pad_000[0x38];
    Vec3 position_038;
    u8 pad_044[0xb4 - 0x44];
    Vec3 velocity_0b4;
    u8 pad_0c0[0x1d8 - 0xc0];
    ActiveSub *sub_1d8;
} Active;

typedef struct Owner {
    u8 pad_000[0x17a];
    u16 value_17a;
    u8 pad_17c[0x1dc - 0x17c];
    s32 value_1dc;
    u8 pad_1e0[0x25c - 0x1e0];
    TrailData *data_25c;
} Owner;

extern f32 view_frustum[10];
extern f32 projection_state[12];

extern Active *actor_script_target(Owner *owner);
extern void arena_free_list0(void *resource);
extern void *actor_find_by_id(u16 id);
extern void pose_link_end(void *model);
extern void render_matrix_copy_current_out(Mtx44 *matrix);
extern void render_matrix_transform_direction(Mtx44 *matrix, const Vec3 *input, Vec3 *output);
extern void render_matrix_get_translation(Mtx44 *matrix, Vec3 *output);
extern void render_matrix_project_to_screen(void *camera, const Vec3 *input, Vec2 *output);
extern f32 math_signed_sqrt(f64 value);
extern void draw_context_init_default(RenderContext *context);
extern void draw_context_push(RenderContext *context);
extern s32 draw_context_pop(s32 mode);
extern f32 screen_depth_map_range(f32 depth);
extern s32 fn_8025A1A4(f32 value);
extern void primitive_coloured_strip_2d(Vertex *vertices, s32 count, s32 mode);

static inline void add_velocity(Vec3 *a, const Vec3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void set_vertex(Vertex *vertex, const QuadStrip *strip, s32 index, f32 z)
{
    vertex->x = strip->points[index].x;
    vertex->y = strip->points[index].y;
    vertex->z = z;
    vertex->color = fn_8025A1A4((f32)strip->colors[index]);
}

static inline f32 view_depth(f32 z)
{
    return -(z / (view_frustum[1] + view_frustum[0])) * (view_frustum[1] + view_frustum[0]);
}

s32 light_locus_draw_trail(Owner *owner, s32 unused)
{
    RenderContext context;
    Mtx44 view;
    Mtx44 draw_view;
    Vertex vertices[4];
    Vec2 quad[4];
    Vec3 translation;
    Vec3 transformed;
    u32 colors[4];
    Vec3 offset;
    Vec3 projected;
    QuadStrip strip;
    s32 i;
    TrailData *data;
    u8 start_a, start_r, start_g, start_b;
    u8 end_a, end_r, end_g, end_b;
    ActiveSub *sub;
    Vec2 *second;
    Vec2 *first;
    Active *active;
    f32 start_width;
    f32 neg_width;
    f32 delta_g, delta_r, delta_b, delta_a;
    f32 width;
    f32 depth;

    active = actor_script_target(owner);
    sub = active->sub_1d8;
    data = owner->data_25c;
    if (sub->task_004->state_19 == 1) {
        if (data != 0 && (data->flags_00 & 0x100) != 0) {
            if (data->points_24 != 0) {
                arena_free_list0(data->points_24);
                data->points_24 = 0;
            }
            if (data->world_points_28 != 0) {
                arena_free_list0(data->world_points_28);
                data->world_points_28 = 0;
            }
            data->flags_00 &= 0xFFFFFEFF;
            pose_link_end(actor_find_by_id(owner->value_17a + owner->value_1dc));
        }
        return 0;
    }

    if ((data->flags_00 & 0x200) != 0) {
        data->flags_00 &= 0xFFFFFDFF;
        return 0;
    }
    if (data->point_count_06 == 0 || data->width_04 == 0) {
        return 0;
    }

    data->position_18 = &active->position_038;
    add_velocity(data->position_18, &active->velocity_0b4);

    render_matrix_copy_current_out(&view);
    render_matrix_transform_direction(&view, data->position_18, &transformed);
    render_matrix_get_translation(&view, &translation);
    transformed.x += translation.x;
    transformed.y += translation.y;
    transformed.z += translation.z;
    depth = transformed.z;
    if (depth < 0.0f) {
        return 0;
    }
    render_matrix_project_to_screen(0, data->position_18, &data->current_1c);

    if ((data->flags_00 & 0x400) == 0) {
        for (i = 0; i < data->point_count_06; i++) {
            data->points_24[i] = data->current_1c;
            data->world_points_28[i] = *data->position_18;
        }
        data->flags_00 |= 0x400;
    }

    for (i = data->point_count_06 - 1; i > 0; i--) {
        data->points_24[i] = data->points_24[i - 1];
        data->world_points_28[i] = data->world_points_28[i - 1];
    }
    data->points_24[0] = data->current_1c;
    data->world_points_28[0] = *data->position_18;

    if ((data->flags_00 & 0x10) != 0) {
        draw_context_init_default(&context);
        context.words[7] = data->context_07_08;
        context.words[8] = data->context_08_0a;
        draw_context_push(&context);
    }

    render_matrix_copy_current_out(&draw_view);
    strip.points = quad;
    strip.colors = colors;
    start_a = data->start_a_0c;
    start_r = data->start_r_0d;
    start_g = data->start_g_0e;
    start_b = data->start_b_0f;
    end_a = data->end_a_10;
    end_r = data->end_r_11;
    end_g = data->end_g_12;
    end_b = data->end_b_13;

    if ((data->flags_00 & 0x40) != 0) {
        depth = depth / (view_frustum[1] + view_frustum[0]) * (view_frustum[1] + view_frustum[0]);
        width = 0.1f * (projection_state[6] * ((f32)data->width_04 * (1.0f / depth)));
    } else {
        width = (f32)data->width_04;
    }

    neg_width = -width;
    delta_g = (f32)end_g - (f32)start_g;
    delta_r = (f32)end_r - (f32)start_r;
    delta_b = (f32)end_b - (f32)start_b;
    delta_a = (f32)end_a - (f32)start_a;

    for (i = 0; i < data->point_count_06 - 1; i++) {
        f32 length;
        f32 fraction;
        f32 normal_y;
        f32 normal_x;
        f32 end_width;
        f32 end_side_y;
        f32 end_side_x;
        f32 depth;
        u8 r, g, b, a;

        first = &data->points_24[i];
        second = &data->points_24[i + 1];
        {
            f32 dx = second->x - first->x;
            f32 dy = second->y - first->y;
            length = math_signed_sqrt(dx * dx + dy * dy);
        }
        normal_y = (second->y - first->y) / length;
        normal_x = (second->x - first->x) / length;

        if (i != 0 && 0.0f != data->previous_length_2c) {
            quad[0] = quad[3];
            quad[1] = quad[2];
            colors[0] = colors[3];
            colors[1] = colors[2];
        } else {
            f32 start_side_y;
            f32 start_side_x;

            start_width = width + neg_width * ((f32)i / (f32)data->point_count_06);
            start_side_y = normal_y * start_width;
            start_side_x = normal_x * start_width;
            quad[0].x = first->x + start_side_y;
            quad[0].y = first->y - start_side_x;
            quad[1].x = first->x - start_side_y;
            quad[1].y = first->y + start_side_x;
            fraction = (f32)(i + 1) / (f32)data->point_count_06;
            g = (f32)start_g + fraction * delta_g;
            r = (f32)start_r + fraction * delta_r;
            b = (f32)start_b + fraction * delta_b;
            a = (f32)start_a + fraction * delta_a;
            colors[0] = ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | a;
            colors[1] = colors[0];
        }

        data->previous_length_2c = length;
        end_width = width + neg_width * ((f32)(i + 1) / (f32)data->point_count_06);
        end_side_y = normal_y * end_width;
        end_side_x = normal_x * end_width;
        quad[2].x = second->x - end_side_y;
        quad[2].y = second->y + end_side_x;
        quad[3].x = second->x + end_side_y;
        quad[3].y = second->y - end_side_x;
        fraction = (f32)(i + 1) / (f32)data->point_count_06;
        g = (f32)start_g + fraction * delta_g;
        r = (f32)start_r + fraction * delta_r;
        b = (f32)start_b + fraction * delta_b;
        a = (f32)start_a + fraction * delta_a;
        colors[2] = ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | a;
        colors[3] = colors[2];

        if (sub->mode_1a0 != 1) {
            if ((data->flags_00 & 0x20) != 0) {
                render_matrix_transform_direction(&draw_view, &data->world_points_28[i], &projected);
                render_matrix_get_translation(&draw_view, &offset);
                projected.z += offset.z;
                depth = view_depth(projected.z);
            } else {
                depth = data->depth_14;
            }

            if ((data->flags_00 & 1) != 0) {
                s32 order[4] = { 0, 3, 1, 2 };

                depth = screen_depth_map_range(depth);
                set_vertex(&vertices[0], &strip, order[0], depth);
                set_vertex(&vertices[1], &strip, order[1], depth);
                set_vertex(&vertices[2], &strip, order[2], depth);
                set_vertex(&vertices[3], &strip, order[3], depth);
                primitive_coloured_strip_2d(vertices, 4, 1);
            }
        }
    }

    if ((data->flags_00 & 0x10) != 0) {
        draw_context_pop(0);
    }
    return 1;
}
