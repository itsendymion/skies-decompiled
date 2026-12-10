typedef float f32;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8021C4D4Point {
    f32 x;
    f32 y;
} Fn8021C4D4Point;

typedef struct Fn8021C4D4Packet {
    Fn8021C4D4Point *points;
    u32 *colors;
    int flags;
    int count;
} Fn8021C4D4Packet;

extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_polygon(Fn8021C4D4Packet *packet, int count, int flags, f32 depth);

void status_window_draw_flat_rect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 color, f32 depth)
{
    Fn8021C4D4Packet packet;
    u32 colors[4];
    Fn8021C4D4Point points[4];

    packet.points = points;
    packet.colors = colors;
    packet.flags = 0;
    packet.count = 4;

    packet.points[0].x = arg0;
    packet.points[0].y = arg1;
    packet.colors[0] = color;

    packet.points[1].x = arg2;
    packet.points[1].y = arg1;
    packet.colors[1] = color;

    packet.points[2].x = arg2;
    packet.points[2].y = arg3;
    packet.colors[2] = color;

    packet.points[3].x = arg0;
    packet.points[3].y = arg3;
    packet.colors[3] = color;

    sprite_draw_polygon(&packet, 4, 0, screen_depth_map_range(depth));
}
