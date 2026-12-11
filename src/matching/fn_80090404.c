typedef float f32;
typedef unsigned int u32;

typedef struct TexturedRectDraw2dVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} TexturedRectDraw2dVertex;

extern f32 screen_depth_map_range(f32 value);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_2d(TexturedRectDraw2dVertex *vertices, int count, int mode);

void textured_rect_draw_2d(void *resource, u32 color, f32 x, f32 y, f32 depth,
                 f32 width, f32 height, f32 u, f32 v, f32 du, f32 dv)
{
    TexturedRectDraw2dVertex vertices[4];

    vertices[0].x = x;
    vertices[0].y = y;
    vertices[1].x = x + width;
    vertices[1].y = y;
    vertices[2].x = x;
    vertices[2].y = y + height;
    vertices[3].x = x + width;
    vertices[3].y = y + height;

    depth = screen_depth_map_range(depth);

    vertices[3].z = depth;
    vertices[2].z = depth;
    vertices[1].z = depth;
    vertices[0].z = depth;

    vertices[0].u = u;
    vertices[0].v = v;
    vertices[1].u = u + du;
    vertices[1].v = v;
    vertices[2].u = u;
    vertices[2].v = v + dv;
    vertices[3].u = u + du;
    vertices[3].v = v + dv;

    vertices[3].color = color;
    vertices[2].color = color;
    vertices[1].color = color;
    vertices[0].color = color;

    render_texture_bind_by_key(resource);
    primitive_textured_strip_2d(vertices, 4, 1);
}
