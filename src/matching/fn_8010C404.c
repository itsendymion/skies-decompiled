typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawSelectionBarVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} MessageWindowDrawSelectionBarVertex;

typedef struct MessageWindowDrawSelectionBarObject {
    u8 pad_00[0x10];
    s16 x_10;
    s16 y_12;
    u8 pad_14[8];
    s16 row_1C;
    u8 pad_1E[0x14];
    s16 offset_32;
} MessageWindowDrawSelectionBarObject;

extern void render_set_blend_side(s32 arg0, s32 arg1);
extern u32 fn_8025A1A4(f32 value);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_coloured_strip_2d(MessageWindowDrawSelectionBarVertex *vertices, s32 count, s32 mode);

/* Whole-body inline wrapper: the retail FPR colouring of the x1 / 24 + y temporaries only
 * appears when the body is inlined into the exported function. */
static inline void fn_8010C404_body(f32 alpha, MessageWindowDrawSelectionBarObject *object)
{
    MessageWindowDrawSelectionBarVertex vertices[4];
    u32 color;
    u32 red;
    u32 white;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    f32 depth;
    f32 y;
    f32 x1;

    render_set_blend_side(0, 8);
    render_set_blend_side(1, 8);
    if (0.0f == alpha) {
        color = 0;
    } else {
        red = fn_8025A1A4(255.0f * alpha);
        white = fn_8025A1A4(64.0f * alpha);
        r = red > 0xFF ? 0xFF : red;
        g = white > 0xFF ? 0xFF : white;
        b = white > 0xFF ? 0xFF : white;
        a = white > 0xFF ? 0xFF : white;
        color = (r << 24) | (g << 16) | (b << 8) | a;
    }
    depth = screen_depth_map_range(-1.021f);
    vertices[0].x = (f32)object->x_10;
    y = (f32)(object->y_12 + object->offset_32 + object->row_1C * 0x18);
    vertices[0].y = y;
    vertices[0].z = depth;
    vertices[0].color = color;
    vertices[1].x = (f32)object->x_10;
    vertices[1].y = 24.0f + y;
    vertices[1].z = depth;
    vertices[1].color = color;
    x1 = (f32)(object->x_10 + 0x240);
    vertices[2].x = x1;
    vertices[2].y = y;
    vertices[2].z = depth;
    vertices[2].color = color;
    vertices[3].x = x1;
    vertices[3].y = 24.0f + y;
    vertices[3].z = depth;
    vertices[3].color = color;
    primitive_coloured_strip_2d(vertices, 4, 1);
}

void message_window_draw_selection_bar(f32 alpha, MessageWindowDrawSelectionBarObject *object)
{
    fn_8010C404_body(alpha, object);
}
