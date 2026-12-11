typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawFadingRectVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} MessageWindowDrawFadingRectVertex;

extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(MessageWindowDrawFadingRectVertex *vertices, int count, int mode);

void message_window_draw_fading_rect(u32 color, f32 x, f32 y, f32 width, f32 height, f32 depth) {
    MessageWindowDrawFadingRectVertex vertices[4];
    f32 z;
    f32 x1;
    f32 y1;
    u32 color_a;

    z = screen_depth_map_range(depth);
    y1 = y + height;
    color_a = color & 0x00FFFFFF;
    x1 = x + width;

    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[0].color = color_a;

    vertices[1].x = x;
    vertices[1].y = y1;
    vertices[1].z = z;
    vertices[1].color = color;

    vertices[2].x = x1;
    vertices[2].y = y;
    vertices[2].z = z;
    vertices[2].color = color_a;

    vertices[3].x = x1;
    vertices[3].y = y1;
    vertices[3].z = z;
    vertices[3].color = color;

    primitive_coloured_strip_2d(vertices, 4, 1);
}
