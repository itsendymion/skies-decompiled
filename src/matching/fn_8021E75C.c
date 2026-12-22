typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusWindowDrawItemIconResource {
    void *entries_00;
    u32 count_04;
} StatusWindowDrawItemIconResource;

typedef struct StatusWindowDrawItemIconSource {
    u32 color_00;
    u8 pad_04[0x16];
    s16 index_1A;
} StatusWindowDrawItemIconSource;

typedef struct StatusWindowDrawItemIconContext {
    u32 words[10];
} StatusWindowDrawItemIconContext;

typedef struct StatusWindowDrawItemIconPacket {
    f32 x;
    f32 y;
    f32 depth;
    f32 u;
    f32 v;
    u32 color;
} StatusWindowDrawItemIconPacket;

extern const char status_window_draw_item_icon_format[];
extern const double lbl_8034C438;

extern void draw_context_init_default(StatusWindowDrawItemIconContext *context);
extern int draw_context_push(const StatusWindowDrawItemIconContext *context);
extern void draw_context_pop(int mode);
extern void fn_8025CB24(char *destination, const char *format, ...);
extern void render_texture_select_list(void *resource);
extern int status_window_find_texture_by_prefix(void *resource, const signed char *name);
extern void render_texture_bind_current_list(int index);
extern f32 screen_depth_map_range(f32 depth);
extern void primitive_textured_strip_2d(StatusWindowDrawItemIconPacket *packet, int count, int mode);

void status_window_draw_item_icon(s16 x0, s16 y0, s16 x1, s16 y1,
                 StatusWindowDrawItemIconResource *resource, f32 depth,
                 StatusWindowDrawItemIconSource *source, int alternate)
{
    StatusWindowDrawItemIconContext context;
    char name[0x10];
    StatusWindowDrawItemIconPacket packets[4];
    int i;

    draw_context_init_default(&context);
    if (alternate != 0) {
        context.words[7] = 8;
        context.words[8] = 10;
    }

    fn_8025CB24(name, status_window_draw_item_icon_format, source->index_1A);
    render_texture_select_list(resource);
    {
        s16 index = status_window_find_texture_by_prefix(resource, (const signed char *)name);
        u32 count = resource->count_04;
        if (count <= (u16)index) {
            index = count - 1;
        }
        render_texture_bind_current_list((s16)index);
    }
    depth = screen_depth_map_range(depth);

    for (i = 0; i < 4; i++) {
        if (i < 2) {
            packets[i].x = (f32)x0;
            packets[i].u = 0.0f;
        } else {
            packets[i].x = (f32)x1;
            packets[i].u = 1.0f;
        }
        if (i % 2) {
            packets[i].y = (f32)y1;
            packets[i].v = 1.0f;
        } else {
            packets[i].y = (f32)y0;
            packets[i].v = 0.0f;
        }
        packets[i].depth = depth;
        packets[i].color = source->color_00;
    }

    if (draw_context_push(&context) != 0) {
        primitive_textured_strip_2d(packets, 4, 1);
        draw_context_pop(0);
    }
}
