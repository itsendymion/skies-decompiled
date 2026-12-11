typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawFilledRectVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} MessageWindowDrawFilledRectVertex;

extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(MessageWindowDrawFilledRectVertex *vertices, int count, int mode);

void message_window_draw_filled_rect(u32 color, f32 x, f32 y, f32 width, f32 height, f32 depth) {
    MessageWindowDrawFilledRectVertex vertices[4];
    f32 z;
    f32 x1;
    f32 y1;
    int mode;
    u32 fill_color;
    u32 alpha;

    fill_color = color;
    mode = 1;
    color &= 0xFF000000;
    alpha = color;
    if (alpha == 0) {
        return;
    }

    if (color == 0xFF000000) {
        mode = 0;
    }
    z = screen_depth_map_range(depth);
    y1 = y + height;
    x1 = x + width;

    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[0].color = fill_color;

    vertices[1].x = x;
    vertices[1].y = y1;
    vertices[1].z = z;
    vertices[1].color = fill_color;

    vertices[2].x = x1;
    vertices[2].y = y;
    vertices[2].z = z;
    vertices[2].color = fill_color;

    vertices[3].x = x1;
    vertices[3].y = y1;
    vertices[3].z = z;
    vertices[3].color = fill_color;

    primitive_coloured_strip_2d(vertices, 4, mode);
}
