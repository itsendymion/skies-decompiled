typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawContinueMarkerVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} MessageWindowDrawContinueMarkerVertex;

typedef struct MessageWindowDrawContinueMarkerMarker {
    u16 flags_00;
    u8 pad_02[0x0E];
    s16 x_10;
    s16 y_12;
    u8 pad_14[4];
    u16 angle_18;
} MessageWindowDrawContinueMarkerMarker;

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern const f32 lbl_80349C94;
extern const f32 lbl_80349CBC;
extern const f32 lbl_80349CC0;
extern const f32 lbl_80349CC4;
extern const f32 lbl_80349CC8;
extern const f32 lbl_80349CCC;
extern const f32 lbl_80349CD4;
extern const f32 lbl_80349CD8;
extern const f32 lbl_80349CDC;

extern f32 screen_depth_map_range(f32 depth);
extern f32 angle_sine_16bit(s32 angle);
extern void render_set_blend_side(s32 stage, s32 mode);
extern void primitive_coloured_strip_2d(MessageWindowDrawContinueMarkerVertex *vertices, s32 count, s32 mode);

void message_window_draw_continue_marker(MessageWindowDrawContinueMarkerMarker *marker, f32 fade)
{
    MessageWindowDrawContinueMarkerVertex vertices[3];
    s32 mode;
    f32 z;
    f32 pulse;
    f32 x;
    f32 y;
    u32 alpha;
    u32 bright;
    u32 dim;
    u32 top;
    u32 bottom;

    mode = 1;
    if (lbl_80349C88 >= fade || !(marker->flags_00 & 0x8)) {
        return;
    }
    if (lbl_80349C8C == fade) {
        mode = 0;
    }
    z = screen_depth_map_range(lbl_80349CBC);
    marker->angle_18 += 0x1000;
    pulse = angle_sine_16bit(marker->angle_18);
    bright = (s32)(lbl_80349CC4 * pulse + lbl_80349CC0);
    alpha = (s32)(lbl_80349C94 * fade);
    top = (alpha << 24) | ((bright << 16) & 0xFF0000) | ((bright << 8) & 0xFF00) | (bright & 0xFF);
    x = lbl_80349CC8 + (f32)marker->x_10;
    y = lbl_80349CCC + (f32)marker->y_12;
    dim = (s32)(lbl_80349CDC * pulse + lbl_80349CD8);
    bottom = (alpha << 24) | ((dim & 0xFF) << 16) | ((dim & 0xFF) << 8) | (dim & 0xFF);
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[0].color = top;
    vertices[1].x = 12.0f + x;
    vertices[1].y = y;
    vertices[1].z = z;
    vertices[1].color = top;
    vertices[2].x = lbl_80349CD4 + x;
    vertices[2].y = 12.0f + y;
    vertices[2].z = z;
    vertices[2].color = bottom;
    render_set_blend_side(0, 8);
    render_set_blend_side(1, 6);
    primitive_coloured_strip_2d(vertices, 3, mode);
}
