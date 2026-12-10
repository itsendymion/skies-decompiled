typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801B60E8Vertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Fn801B60E8Vertex;

typedef struct Fn801B60E8Triangle {
    Fn801B60E8Vertex vertices[3];
} Fn801B60E8Triangle;

typedef struct Fn801B60E8Position {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
} Fn801B60E8Position;

typedef struct Fn801B60E8Object {
    u8 pad_00[0x28];
    Fn801B60E8Position *position_28;
} Fn801B60E8Object;


extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(Fn801B60E8Vertex *vertices, s32 count, s32 mode);

void menu_draw_cursor_triangle(Fn801B60E8Object *object)
{
    Fn801B60E8Triangle triangle = {
        {
            { 0.0f, 0.0f, 0.0f, 0xFF201008 },
            { 24.0f, 0.0f, 0.0f, 0xFF201008 },
            { 12.0f, 20.0f, 0.0f, 0xFF201008 },
        },
    };
    Fn801B60E8Position *position;
    f32 depth;
    s32 i;

    depth = screen_depth_map_range(-0.1f);
    position = object->position_28;
    for (i = 0; i < 3; i++) {
        Fn801B60E8Vertex *vertex = &triangle.vertices[i];

        vertex->x = vertex->x + 18.0f + 264.0f + position->x_04;
        vertex->y = vertex->y + 16.0f + 48.0f + position->y_08;
        vertex->z = depth;
    }
    primitive_coloured_strip_2d(triangle.vertices, 3, 0);
}
