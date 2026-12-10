typedef unsigned int u32;
typedef struct Vertex {
    float x, y, z, u, v;
    u32 color;
} Vertex;
typedef struct Context {
    u32 words[10];
} Context;
typedef struct Capture {
    u32 flags, status;
    int state;
    short width, height;
    float fields_10[2];
    float depth;
    u32 field_1C, color;
    void *buffer, *previous;
    int resource;
    u32 registration[3];
    void *list;
    int count;
    unsigned char descriptor[0x44];
    int mode;
} Capture;
typedef struct Task {
    unsigned char fields_00[0x24];
    Capture *data;
} Task;
extern void *arena_allocate_counted_list0(int, int);
extern void arena_free_list0(void *);
extern int texture_cache_next_serial(void);
extern void render_texture_fill_descriptor(void *, void *, int, int, int);
extern void render_texture_fill_name(void *, void *, int, u32);
extern int texture_cache_create_empty(int, int, int, int);
extern void render_texture_select_list(void *);
extern void render_texture_invalidate_entry(int);
extern void fn_8024E020(void);
extern void screen_fx1_capture(Capture *);
extern void render_texture_twiddle_16bit(void *, void *, int);
extern void render_texture_upload_texels(int, void *, int);
extern void draw_context_init_default(Context *);
extern void draw_context_push(Context *);
extern int draw_context_pop(int);
extern void render_set_texture_filter(int);
extern void render_texture_bind_by_key(int);
extern void primitive_textured_strip_2d(Vertex *, int, int);

void screen_fx1_draw_capture(Task *task)
{
    Vertex vertices[4];
    Context context;
    Capture *data = task->data;
    if ((data->status & 1) == 0) {
        if ((data->buffer = arena_allocate_counted_list0(1, data->height * data->width * 2)) == 0)
            return;
        if ((data->flags & 1) != 0) {
            if ((data->previous = arena_allocate_counted_list0(1, data->height * data->width * 2)) == 0) {
                if (data->buffer != 0) {
                    arena_free_list0(data->buffer);
                    data->buffer = 0;
                }
                return;
            }
        }
        data->resource = texture_cache_next_serial();
        render_texture_fill_descriptor(data->descriptor, data->buffer, 5, data->width, data->height);
        render_texture_fill_name(data->registration, data->descriptor, data->resource, 0x40800000);
        data->registration[2] = texture_cache_create_empty(data->resource, 5, data->width, data->height);
        data->list = data->registration;
        data->count = 1;
        data->status |= 1;
    } else {
        render_texture_select_list(&data->list);
        render_texture_invalidate_entry(0);
        fn_8024E020();
        screen_fx1_capture(data);
        if ((data->flags & 1) != 0) {
            render_texture_twiddle_16bit(data->previous, data->buffer, data->width);
            render_texture_upload_texels(0, data->buffer, 0);
        } else {
            render_texture_upload_texels(0, data->buffer, 0);
        }
        draw_context_init_default(&context);
        if ((data->flags & 2) != 0) {
            context.words[7] = 8;
            context.words[8] = 10;
            draw_context_push(&context);
        }
        if ((data->flags & 4) != 0)
            render_set_texture_filter(0x2000);
        else
            render_set_texture_filter(0);
        vertices[0].x = vertices[1].x = 0.0f;
        vertices[2].x = vertices[3].x = 640.0f;
        vertices[0].y = vertices[2].y = 0.0f;
        vertices[1].y = vertices[3].y = 480.0f;
        vertices[0].z = vertices[1].z = vertices[2].z = vertices[3].z = data->depth;
        vertices[0].u = vertices[1].u = 0.0f;
        vertices[2].u = vertices[3].u = 1.0f;
        vertices[0].v = vertices[2].v = 0.0f;
        vertices[1].v = vertices[3].v = 1.0f;
        vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = data->color;
        render_texture_bind_by_key(data->resource);
        primitive_textured_strip_2d(vertices, 4, data->mode);
        if ((data->flags & 2) != 0)
            draw_context_pop(0);
        if ((data->flags & 4) == 0)
            render_set_texture_filter(0x2000);
    }
}
