typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusWindowDrawNumberContext {
    u32 words[10];
} StatusWindowDrawNumberContext;

typedef struct StatusWindowDrawNumberResource {
    void *entries;
    u32 count;
} StatusWindowDrawNumberResource;

typedef struct StatusWindowDrawNumberVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} StatusWindowDrawNumberVertex;

extern const u32 status_number_colors[4];
extern const f32 lbl_8034C428;
extern const f32 lbl_8034C490;
extern const f32 lbl_8034C494;
extern const f32 lbl_8034C498;
extern void *texture_name_prefixes[];

extern void draw_context_init_default(StatusWindowDrawNumberContext *context);
extern int draw_context_push(const StatusWindowDrawNumberContext *context);
extern void render_texture_select_list(void *resource);
extern int status_window_find_texture_by_prefix(void *table, const signed char *name);
extern void render_texture_bind_current_list(int index);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(StatusWindowDrawNumberVertex *vertices, int count, int mode);
extern void draw_context_pop(int mode);

#pragma fp_contract on
void status_window_draw_number(StatusWindowDrawNumberResource *resource, f32 depth, s16 x,
                 s16 y, int value, s16 digits, s16 palette, u8 alpha)
{
    StatusWindowDrawNumberContext context;
    StatusWindowDrawNumberVertex vertices[4];
    u32 colors[4];
    int i;
    s16 exponent;
    int divisor;
    int digit;
    int row;
    int column;
    int j;
    int quotient;
    int vertex;
    f32 u0;
    f32 v0;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u32 color;

    colors[0] = status_number_colors[0];
    colors[1] = status_number_colors[1];
    colors[2] = status_number_colors[2];
    colors[3] = status_number_colors[3];
    divisor = 1;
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

        color = (u32)alpha << 24;
        if (palette >= 1 && palette <= 3) {
            color |= colors[palette];
        } else {
            color |= colors[0];
        }
        depth = screen_depth_map_range(depth);

        exponent = digits - 1;
        for (i = 0; i < digits; i++, divisor = 1) {
            for (j = 0; j < exponent; j++) {
                divisor *= 10;
            }
            quotient = value / divisor;
            digit = (s16)quotient;
            row = digit / 4;
            column = digit % 4;

            u0 = (f32)(column * 0x38) * (1.0f / 255.0f);
            v0 = (f32)(row * 0x44) * (1.0f / 255.0f);
            x0 = (f32)(x + i * 13);
            y0 = (f32)y;

            x1 = lbl_8034C490 + x0;
            y1 = lbl_8034C428 + y0;
            value -= quotient * divisor;
            for (vertex = 0; vertex < 4; vertex++) {
                if (vertex < 2) {
                    vertices[vertex].x = x0;
                    vertices[vertex].u = u0;
                } else {
                    vertices[vertex].x = x1;
                    vertices[vertex].u = lbl_8034C494 + u0;
                }
                if (vertex % 2 != 0) {
                    vertices[vertex].y = y1;
                    vertices[vertex].v = lbl_8034C498 + v0;
                } else {
                    vertices[vertex].y = y0;
                    vertices[vertex].v = v0;
                }
                vertices[vertex].z = depth;
                vertices[vertex].color = color;
            }

            primitive_textured_strip_2d(vertices, 4, 1);
            exponent--;
        }
        draw_context_pop(0);
    }
}
#pragma fp_contract reset
