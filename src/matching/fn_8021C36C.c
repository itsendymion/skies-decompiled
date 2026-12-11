typedef float f32;
typedef signed short s16;
typedef unsigned int u32;

typedef struct StatusWindowDrawGradientRectPoint {
    f32 x;
    f32 y;
} StatusWindowDrawGradientRectPoint;

typedef struct StatusWindowDrawGradientRectPacket {
    StatusWindowDrawGradientRectPoint *points;
    u32 *colors;
    int flags;
    int count;
} StatusWindowDrawGradientRectPacket;

extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_polygon(StatusWindowDrawGradientRectPacket *packet, int count, int flags, f32 depth);

void status_window_draw_gradient_rect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 *colors, f32 depth)
{
    StatusWindowDrawGradientRectPacket packet;
    u32 color_values[4];
    StatusWindowDrawGradientRectPoint points[4];

    packet.points = points;
    packet.colors = color_values;
    packet.flags = 0;
    packet.count = 4;

    packet.points[0].x = arg0;
    packet.points[0].y = arg1;
    packet.colors[0] = colors[0];
    packet.points[1].x = arg2;
    packet.points[1].y = arg1;
    packet.colors[1] = colors[1];
    packet.points[2].x = arg2;
    packet.points[2].y = arg3;
    packet.colors[2] = colors[2];
    packet.points[3].x = arg0;
    packet.points[3].y = arg3;
    packet.colors[3] = colors[3];

    sprite_draw_polygon(&packet, 4, 0, screen_depth_map_range(depth));
}
