typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusWindowDrawUiQuadContext {
    u32 words[10];
} StatusWindowDrawUiQuadContext;

typedef struct StatusWindowDrawUiQuadResource {
    void *entries;
    u32 count;
} StatusWindowDrawUiQuadResource;

typedef struct StatusWindowDrawUiQuadVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} StatusWindowDrawUiQuadVertex;

extern const f32 lbl_8034C474;
extern const f32 lbl_8034C480;
extern const f32 lbl_8034C484;
extern const f32 lbl_8034C488;
extern const f32 lbl_8034C48C;
extern const f32 lbl_8034C430;
extern double lbl_8034C438;
extern void *texture_name_prefixes[];

extern void draw_context_init_default(StatusWindowDrawUiQuadContext *context);
extern int draw_context_push(const StatusWindowDrawUiQuadContext *context);
extern void render_texture_select_list(void *resource);
extern int status_window_find_texture_by_prefix(void *table, const signed char *name);
extern void render_texture_bind_current_list(int index);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(StatusWindowDrawUiQuadVertex *vertices, int count, int mode);
extern void draw_context_pop(int mode);

#pragma fp_contract on
void status_window_draw_ui_quad(f32 depth, s16 x, s16 y, s16 alternate,
                 StatusWindowDrawUiQuadResource *resource, int index, u8 alpha)
{
    StatusWindowDrawUiQuadContext context;
    StatusWindowDrawUiQuadVertex vertices[4];
    f32 u0;
    f32 v0;
    s16 width;
    s16 height;
    u32 color;

    draw_context_init_default(&context);
    if (draw_context_push(&context) != 0) {
        render_texture_select_list(resource);
        {
            s16 resource_index = (s16)status_window_find_texture_by_prefix(resource, (const signed char *)texture_name_prefixes[1]);
            u32 count = resource->count;
            if (count <= (u16)resource_index) {
                resource_index = (s16)(count - 1);
            }
            render_texture_bind_current_list((s16)resource_index);
        }

        if (index != 0) {
            context.words[7] = 8;
            context.words[8] = 10;
        }

        if (alternate == 0) {
            u0 = lbl_8034C480;
            height = 24;
            v0 = lbl_8034C484;
            width = 16;
            y += 2;
        } else {
            v0 = lbl_8034C488;
            height = 21;
            u0 = lbl_8034C48C;
            width = 13;
            y += 5;
        }

        color = ((u32)alpha << 24) | 0x0014DCFA;
        depth = screen_depth_map_range(depth - lbl_8034C474);

        vertices[0].x = (f32)x;
        vertices[0].y = (f32)y;
        vertices[0].u = u0;
        vertices[0].v = v0;
        vertices[0].z = depth;
        vertices[0].color = color;

        vertices[1].x = (f32)x;
        vertices[1].y = (f32)(y + width);
        vertices[1].u = u0;
        vertices[1].v = (f32)(width * 4) * lbl_8034C430 + v0;
        vertices[1].z = depth;
        vertices[1].color = color;

        vertices[2].x = (f32)(x + height);
        vertices[2].y = (f32)y;
        vertices[2].u = (f32)(height * 4) * lbl_8034C430 + u0;
        vertices[2].v = v0;
        vertices[2].z = depth;
        vertices[2].color = color;

        vertices[3].x = (f32)(x + height);
        vertices[3].y = (f32)(y + width);
        vertices[3].u = (f32)(height * 4) * lbl_8034C430 + u0;
        vertices[3].v = (f32)(width * 4) * lbl_8034C430 + v0;
        vertices[3].z = depth;
        vertices[3].color = color;

        primitive_textured_strip_2d(vertices, 4, 1);
        draw_context_pop(0);
    }
}
#pragma fp_contract reset
