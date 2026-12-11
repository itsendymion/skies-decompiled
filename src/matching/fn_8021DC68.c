typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusWindowDrawGaugeContext {
    u32 words[10];
} StatusWindowDrawGaugeContext;

typedef struct StatusWindowDrawGaugeResource {
    void *entries;
    u32 count;
} StatusWindowDrawGaugeResource;

typedef struct StatusWindowDrawGaugeVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} StatusWindowDrawGaugeVertex;

typedef struct StatusWindowDrawGaugeGauge {
    u8 pad_000[0x10];
    f32 x;
    f32 y;
    u8 pad_018[0x154];
    f32 fill;
    f32 depth;
    u8 pad_174[4];
    u8 alpha;
} StatusWindowDrawGaugeGauge;

extern void *texture_name_prefixes[];
extern const f32 lbl_8034C428;
extern const f32 lbl_8034C42C;
extern const f32 lbl_8034C444;
extern const f32 lbl_8034C474;
extern const f32 lbl_8034C49C;
extern const f32 lbl_8034C4A0;
extern const f32 lbl_8034C4A4;
extern const f32 lbl_8034C4A8;
extern const f32 lbl_8034C4AC;
extern const f32 lbl_8034C4B0;
extern const f32 lbl_8034C4B4;
extern const f32 lbl_8034C4B8;
extern const f32 lbl_8034C4BC;
extern const f32 lbl_8034C4C0;
extern const f32 lbl_8034C4C4;
extern const f32 lbl_8034C4C8;
extern const f32 lbl_8034C4CC;
extern const f32 lbl_8034C4D0;
extern const f32 lbl_8034C4D4;
extern const f32 lbl_8034C4D8;
extern const f32 lbl_8034C4DC;
extern const f32 lbl_8034C4E0;
extern const f32 lbl_8034C4E4;
extern const f32 lbl_8034C4E8;
extern const f32 lbl_8034C4EC;
extern const f32 lbl_8034C4F0;
extern const f32 lbl_8034C4F4;
extern const f32 lbl_8034C4F8;
extern const f32 lbl_8034C4FC;
extern const f32 lbl_8034C500;
extern const f32 lbl_8034C504;
extern const f32 lbl_8034C508;
extern const f32 lbl_8034C50C;
extern const f32 lbl_8034C510;
extern const f32 lbl_8034C514;
extern const f32 lbl_8034C518;

extern void draw_context_init_default(StatusWindowDrawGaugeContext *context);
extern int draw_context_push(const StatusWindowDrawGaugeContext *context);
extern void draw_context_pop(int mode);
extern void render_texture_select_list(void *resource);
extern int status_window_find_texture_by_prefix(void *table, const signed char *name);
extern void render_texture_bind_current_list(int index);
extern double fn_802623AC(double value);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(StatusWindowDrawGaugeVertex *vertices, int count, int mode);

#pragma fp_contract on
void status_window_draw_gauge(StatusWindowDrawGaugeGauge *gauge, StatusWindowDrawGaugeResource *resource)
{
    StatusWindowDrawGaugeContext context;
    StatusWindowDrawGaugeVertex vertices[4];
    u32 bar_color;
    s16 bar_x;
    s16 bar_y;
    s16 cover_y;
    s16 cover_x;
    int cover_bottom;
    StatusWindowDrawGaugeVertex *cover_vertex;
    int cover_i;

    draw_context_init_default(&context);
    render_texture_select_list(resource);
    {
        s16 resource_index = (s16)status_window_find_texture_by_prefix(resource, (const signed char *)texture_name_prefixes[0]);
        u32 count = resource->count;
        if (count <= (u16)resource_index) {
            resource_index = (s16)(count - 1);
        }
        render_texture_bind_current_list((s16)resource_index);
    }

    /* Frame. */
    {
        u32 color;
        s16 x;
        s16 y;
        int right;
        int bottom;
        f32 depth;
        int i;
        StatusWindowDrawGaugeVertex *vertex;

        x = (s16)gauge->x;
        y = (s16)gauge->y;
        color = ((u32)(int)(f32)fn_802623AC((f32)gauge->alpha / lbl_8034C444 * lbl_8034C49C) << 24) |
                0x00C8C8C8;
        depth = screen_depth_map_range(gauge->depth - lbl_8034C4A0);
        right = x + 96;
        bottom = y + 8;
        for (i = 0, vertex = vertices; i < 4; i++, vertex++) {
            if (i < 2) {
                vertex->x = (f32)x;
                vertex->u = lbl_8034C4A4;
            } else {
                vertex->x = (f32)right;
                vertex->u = lbl_8034C4A8;
            }
            if (i % 2) {
                vertex->y = (f32)bottom;
                vertex->v = lbl_8034C4AC;
            } else {
                vertex->y = (f32)y;
                vertex->v = lbl_8034C4A4;
            }
            vertex->z = depth;
            vertex->color = color;
        }
        if (draw_context_push(&context) != 0) {
            primitive_textured_strip_2d(vertices, 4, 1);
            draw_context_pop(0);
        }
    }

    /* Fill bar. */
    draw_context_init_default(&context);
    {
        s16 bar_right;
        u32 alpha;
        f32 depth;
        f32 fill;
        f32 phase;
        f32 green;
        StatusWindowDrawGaugeVertex *vertex;
        int i;

        fill = gauge->fill;
        bar_x = (s16)(lbl_8034C428 + gauge->x);
        bar_y = (s16)gauge->y;
        bar_right = bar_x + (int)(f32)fn_802623AC(lbl_8034C4B0 * fill);
        if (fill > lbl_8034C42C && bar_right == bar_x) {
            bar_right = bar_x + 1;
        }
        alpha = (int)(f32)fn_802623AC((f32)gauge->alpha / lbl_8034C444 * lbl_8034C444);
        if (fill > lbl_8034C4B4) {
            phase = lbl_8034C474 * (lbl_8034C4B8 - fill);
            fill = lbl_8034C4C0 + (f32)fn_802623AC(lbl_8034C4BC * phase);
            green = lbl_8034C4C8 - (f32)fn_802623AC(lbl_8034C4C4 * phase);
        } else {
            phase = lbl_8034C4B8 - lbl_8034C474 * fill;
            fill = lbl_8034C4D0 + (f32)fn_802623AC(lbl_8034C4CC * phase);
            green = lbl_8034C49C - (f32)fn_802623AC(lbl_8034C4D4 * phase);
        }
        bar_color = (alpha << 24) | ((u32)(u8)(int)fill << 16) | ((u32)(u8)(int)green << 8) | 0x20;
        depth = screen_depth_map_range(gauge->depth - lbl_8034C4D8);
        for (i = 0, vertex = vertices; i < 4; i++, vertex++) {
            if (i < 2) {
                vertex->x = (f32)bar_x;
                vertex->u = lbl_8034C4DC;
            } else {
                vertex->x = (f32)bar_right;
                vertex->u = lbl_8034C4E0;
            }
            if (i % 2) {
                vertex->y = (f32)(bar_y + 5);
                vertex->v = lbl_8034C4E4;
            } else {
                vertex->y = (f32)bar_y;
                vertex->v = lbl_8034C4E8;
            }
            vertex->z = depth;
            vertex->color = bar_color;
        }
        context.words[7] = 8;
        context.words[8] = 10;
        if (draw_context_push(&context) != 0) {
            primitive_textured_strip_2d(vertices, 4, 1);
            draw_context_pop(0);
        }
    }

    /* Cover and markers. */
    draw_context_init_default(&context);
    if (draw_context_push(&context) != 0) {
        {
            f32 right;

            cover_x = (s16)gauge->x;
            cover_y = (s16)gauge->y;
            right = lbl_8034C428 + (f32)cover_x;
            cover_bottom = cover_y + 8;
            for (cover_i = 0, cover_vertex = vertices; cover_i < 4; cover_i++, cover_vertex++) {
                if (cover_i < 2) {
                    cover_vertex->x = (f32)cover_x;
                    cover_vertex->u = lbl_8034C42C;
                } else {
                    cover_vertex->x = right;
                    cover_vertex->u = lbl_8034C4EC;
                }
                if (cover_i % 2) {
                    cover_vertex->y = (f32)cover_bottom;
                    cover_vertex->v = lbl_8034C4F0;
                } else {
                    cover_vertex->y = (f32)cover_y;
                    cover_vertex->v = lbl_8034C42C;
                }
                cover_vertex->z = screen_depth_map_range(gauge->depth - lbl_8034C474);
                cover_vertex->color = ((u32)gauge->alpha << 24) | 0x00FFFFFF;
            }
            primitive_textured_strip_2d(vertices, 4, 1);
        }
        {
            s16 x;
            s16 y;

            x = (s16)(lbl_8034C428 + gauge->x);
            y = (s16)(lbl_8034C4F4 + gauge->y);
            vertices[0].x = (f32)x;
            vertices[0].y = (f32)y;
            vertices[0].u = lbl_8034C4EC;
            vertices[0].v = lbl_8034C4F8;
            vertices[0].z = screen_depth_map_range(gauge->depth - lbl_8034C4FC);
            vertices[1].x = (f32)x;
            vertices[1].y = (f32)(y + 3);
            vertices[1].u = vertices[0].u;
            vertices[1].v = lbl_8034C4F0;
            vertices[1].z = screen_depth_map_range(gauge->depth - lbl_8034C4FC);
            vertices[2].x = (f32)(x + 3);
            vertices[2].y = (f32)y;
            vertices[2].u = lbl_8034C4E4;
            vertices[2].v = vertices[0].v;
            vertices[2].z = screen_depth_map_range(gauge->depth - lbl_8034C4FC);
            vertices[3].x = vertices[2].x;
            vertices[3].y = vertices[1].y;
            vertices[3].u = vertices[2].u;
            vertices[3].v = vertices[1].u;
            vertices[3].z = screen_depth_map_range(gauge->depth - lbl_8034C4FC);
            primitive_textured_strip_2d(vertices, 4, 1);
        }
        {
            s16 x;
            s16 y;

            x = (s16)(lbl_8034C500 + gauge->x);
            y = (s16)(lbl_8034C4F4 + gauge->y);
            vertices[0].x = (f32)x;
            vertices[0].y = (f32)y;
            vertices[0].u = lbl_8034C504;
            vertices[0].v = lbl_8034C4F8;
            vertices[0].z = screen_depth_map_range(gauge->depth - lbl_8034C508);
            vertices[1].x = vertices[0].x;
            vertices[1].y = (f32)(y + 3);
            vertices[1].u = vertices[0].u;
            vertices[1].z = screen_depth_map_range(gauge->depth - lbl_8034C508);
            vertices[2].x = (f32)(x + 69);
            vertices[2].y = vertices[0].y;
            vertices[2].u = lbl_8034C50C;
            vertices[2].v = vertices[0].u;
            vertices[2].z = screen_depth_map_range(gauge->depth - lbl_8034C508);
            vertices[3].x = vertices[2].x;
            vertices[3].y = vertices[1].y;
            vertices[3].u = vertices[2].u;
            vertices[3].v = vertices[1].v;
            vertices[3].z = screen_depth_map_range(gauge->depth - lbl_8034C508);
            primitive_textured_strip_2d(vertices, 4, 1);
        }
        {
            s16 x;
            s16 y;

            x = (s16)(lbl_8034C510 + gauge->x);
            y = (s16)(lbl_8034C4F4 + gauge->y);
            vertices[0].x = (f32)x;
            vertices[0].y = (f32)y;
            vertices[0].u = lbl_8034C514;
            vertices[0].v = lbl_8034C4F8;
            vertices[0].z = screen_depth_map_range(gauge->depth - lbl_8034C518);
            vertices[1].x = vertices[0].x;
            vertices[1].y = (f32)(y + 3);
            vertices[1].u = vertices[0].u;
            vertices[1].v = lbl_8034C4F0;
            vertices[1].z = screen_depth_map_range(gauge->depth - lbl_8034C518);
            vertices[2].x = (f32)(x + 8);
            vertices[2].y = vertices[0].y;
            vertices[2].u = lbl_8034C4B8;
            vertices[2].v = vertices[0].v;
            vertices[2].z = screen_depth_map_range(gauge->depth - lbl_8034C518);
            vertices[3].x = vertices[2].x;
            vertices[3].y = vertices[1].y;
            vertices[3].u = vertices[2].u;
            vertices[3].v = vertices[1].v;
            vertices[3].z = screen_depth_map_range(gauge->depth - lbl_8034C518);
            primitive_textured_strip_2d(vertices, 4, 1);
        }
    }
    draw_context_pop(0);
}
#pragma fp_contract reset
