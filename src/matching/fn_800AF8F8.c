typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    float x, y, z, u, v;
    u32 color;
} Vertex;
typedef struct {
    int mode;
    Vertex *entries;
    u16 count, a, b, limit;
    u32 sequence;
    float scale, depth;
} Transition;
typedef struct {
    u32 unknown;
    u32 format;
    char pad8[8];
    u32 width, height;
    char pad18[8];
    void *pixels;
} Image;
typedef struct {
    char pad0[12];
    Image *image;
} ImageLink;
typedef struct {
    char pad0[8];
    ImageLink *link;
} Resource;
typedef struct {
    u32 flags;
    char pad4[0x30];
    void *buffer;
    u32 id;
    char pad3c[12];
    Resource *resource;
} Render;
extern Transition screen_transition_grid;
extern Render screen_transition_render;
extern void draw_context_push(void *);
extern void draw_context_pop(void *);
extern float math_signed_sqrt(float);
extern void render_texture_bind_by_key(u32);
extern void primitive_textured_strip_2d(Vertex *, int, int);
extern int render_texture_select_list(void *);
extern void render_texture_invalidate_entry(int);
extern void fn_8024E020(void);
extern void fn_8024E938(u16, u16, u16, u16);
extern void fn_8024EA04(u16, u16, u32, int);
extern void fn_8024F2F0(void *, int);
extern void capture_copy_frame(void);
extern void screen_transition_release(void);
void screen_transition_swirl(void) {
    Vertex quad[4];
    float depth = screen_transition_grid.depth;
    Transition *state;
    u32 sequence;
    quad[0].x = quad[1].x = 0.0f;
    quad[2].x = quad[3].x = 640.0f;
    quad[0].y = quad[2].y = 0.0f;
    quad[1].y = quad[3].y = 480.0f;
    quad[0].z = quad[1].z = quad[2].z = quad[3].z = depth;
    quad[0].u = quad[1].u = 0.0f;
    quad[2].u = quad[3].u = 0.625f;
    quad[0].v = quad[2].v = 0.0f;
    quad[1].v = quad[3].v = 0.9375f;
    draw_context_push((char *)&screen_transition_render + 4);
    state = &screen_transition_grid;
    sequence = state->sequence;
    if (sequence != 0) {
        switch (state->mode) {
        case 4:
        case 5: {
            float amount = state->scale - 1.0f;
            float x = 320.0f * amount;
            float y = 240.0f * amount;
            quad[0].x = quad[1].x = -x;
            quad[2].x = quad[3].x = 640.0f + x;
            quad[0].y = quad[2].y = -y;
            quad[1].y = quad[3].y = 480.0f + y;
            break;
        }
        }
        quad[0].color = quad[1].color = quad[2].color = quad[3].color =
            ((u32)(int)(255.0f * math_signed_sqrt((float)(screen_transition_grid.limit - sequence) /
                                             (1.0f + (float)screen_transition_grid.limit)))
             << 24) |
            0xFFFFFFu;
        if (screen_transition_render.buffer != 0) {
            if (screen_transition_render.flags & 0x10) {
                render_texture_bind_by_key(screen_transition_render.id);
                primitive_textured_strip_2d(quad, 4, 1);
                screen_transition_render.flags &= ~0x10u;
            } else {
                render_texture_bind_by_key(0x1869E);
                primitive_textured_strip_2d(quad, 4, 1);
                screen_transition_render.flags |= 0x10;
            }
        } else {
            render_texture_bind_by_key(0x1869E);
            primitive_textured_strip_2d(quad, 4, 1);
        }
    }
    if (screen_transition_render.flags & 0x10) {
        Resource **resource = &screen_transition_render.resource;
        render_texture_select_list(resource);
        render_texture_invalidate_entry(0);
        fn_8024E020();
        fn_8024E938(0, 0, 1024, 512);
        fn_8024EA04((u16)(*resource)->link->image->width,
                    (u16)(*resource)->link->image->height,
                    (*resource)->link->image->format, 0);
        fn_8024F2F0((*resource)->link->image->pixels, 1);
    } else
        capture_copy_frame();
    quad[0].x = quad[1].x = 0.0f;
    quad[2].x = quad[3].x = 640.0f;
    quad[0].y = quad[2].y = 0.0f;
    quad[1].y = quad[3].y = 480.0f;
    quad[0].z = quad[1].z = quad[2].z = quad[3].z = depth;
    quad[0].color = quad[1].color = quad[2].color = quad[3].color = 0xFFFFFFFFu;
    if (screen_transition_render.buffer != 0) {
        if (screen_transition_render.flags & 0x10) {
            render_texture_bind_by_key(0x1869E);
            primitive_textured_strip_2d(quad, 4, 0);
        } else {
            render_texture_bind_by_key(0x1869E);
            primitive_textured_strip_2d(quad, 4, 0);
        }
    } else {
        render_texture_bind_by_key(0x1869E);
        primitive_textured_strip_2d(quad, 4, 0);
    }
    if ((state->sequence = state->sequence + 1) >= screen_transition_grid.limit)
        screen_transition_release();
    draw_context_pop(0);
}
