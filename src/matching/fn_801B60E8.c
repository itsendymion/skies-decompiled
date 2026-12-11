typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MenuDrawCursorTriangleVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} MenuDrawCursorTriangleVertex;

typedef struct MenuDrawCursorTriangleTriangle {
    MenuDrawCursorTriangleVertex vertices[3];
} MenuDrawCursorTriangleTriangle;

typedef struct MenuDrawCursorTrianglePosition {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
} MenuDrawCursorTrianglePosition;

typedef struct MenuDrawCursorTriangleObject {
    u8 pad_00[0x28];
    MenuDrawCursorTrianglePosition *position_28;
} MenuDrawCursorTriangleObject;


extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(MenuDrawCursorTriangleVertex *vertices, s32 count, s32 mode);

void menu_draw_cursor_triangle(MenuDrawCursorTriangleObject *object)
{
    MenuDrawCursorTriangleTriangle triangle = {
        {
            { 0.0f, 0.0f, 0.0f, 0xFF201008 },
            { 24.0f, 0.0f, 0.0f, 0xFF201008 },
            { 12.0f, 20.0f, 0.0f, 0xFF201008 },
        },
    };
    MenuDrawCursorTrianglePosition *position;
    f32 depth;
    s32 i;

    depth = screen_depth_map_range(-0.1f);
    position = object->position_28;
    for (i = 0; i < 3; i++) {
        MenuDrawCursorTriangleVertex *vertex = &triangle.vertices[i];

        vertex->x = vertex->x + 18.0f + 264.0f + position->x_04;
        vertex->y = vertex->y + 16.0f + 48.0f + position->y_08;
        vertex->z = depth;
    }
    primitive_coloured_strip_2d(triangle.vertices, 3, 0);
}
