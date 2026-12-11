typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusWindowDrawNumberStripContext {
    u32 words[10];
} StatusWindowDrawNumberStripContext;

typedef struct StatusWindowDrawNumberStripResource {
    void *entries;
    u32 count;
} StatusWindowDrawNumberStripResource;

typedef struct StatusWindowDrawNumberStripVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} StatusWindowDrawNumberStripVertex;

extern const f32 lbl_8034C428;
extern const f32 lbl_8034C42C;
extern const f32 lbl_8034C430;

extern void draw_context_init_default(StatusWindowDrawNumberStripContext *context);
extern int draw_context_push(const StatusWindowDrawNumberStripContext *context);
extern void render_texture_select_list(void *resource);
extern void render_texture_bind_current_list(int index);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(StatusWindowDrawNumberStripVertex *vertices, int count, int mode);
extern void draw_context_pop(int mode);

void status_window_draw_number_strip(s16 x, s16 y, StatusWindowDrawNumberStripResource *resource, s16 index, int alternate, u8 alpha, f32 depth)
{
    StatusWindowDrawNumberStripContext context;
    StatusWindowDrawNumberStripVertex vertices[4];
    s32 i;
    StatusWindowDrawNumberStripVertex *vertex;
    u32 color;
    f32 bottom;

    draw_context_init_default(&context);
    if (alternate != 0) {
        context.words[7] = 8;
        context.words[8] = 10;
    }
    if (resource != 0) {
        render_texture_select_list(resource);
        {
            s16 resource_index = index;
            u32 count = resource->count;
            if (count <= (u16)index) {
                resource_index = (s16)(count - 1);
            }
            render_texture_bind_current_list((s16)resource_index);
        }
    } else {
        return;
    }
    if (draw_context_push(&context) == 0) {
        return;
    }
    color = ((u32)alpha << 24) | 0x00FFFFFF;
    depth = screen_depth_map_range(depth);
    vertex = vertices;
    bottom = lbl_8034C428 + (f32)y;
    for (i = 0; i < 2; i++) {
        f32 v_top;
        x += i * 0x40;
        vertex[0].z = depth;
        vertex[0].color = color;
        vertex[1].z = depth;
        vertex[1].color = color;
        vertex[2].z = depth;
        vertex[2].color = color;
        vertex[3].z = depth;
        vertex[3].color = color;
        vertex[0].x = (f32)x;
        vertex[0].y = (f32)y;
        vertex[0].u = lbl_8034C42C;
        v_top = lbl_8034C430 * (f32)((i + 2) * 0x40);
        vertex[0].v = v_top;
        vertex[1].x = (f32)x;
        vertex[1].y = bottom;
        vertex[1].u = lbl_8034C42C;
        vertex[1].v = lbl_8034C430 * (f32)((i + 3) * 0x40 - 1);
        vertex[2].x = (f32)x + (f32)(0x40 / (i + 1));
        vertex[2].y = vertex[0].y;
        vertex[2].u = lbl_8034C430 * (f32)(0x100 / (i + 1) - 1);
        vertex[2].v = v_top;
        vertex[3].x = vertex[2].x;
        vertex[3].y = vertex[1].y;
        vertex[3].u = vertex[2].u;
        vertex[3].v = vertex[1].v;
        primitive_textured_strip_2d(vertex, 4, 1);
    }
    draw_context_pop(0);
}
