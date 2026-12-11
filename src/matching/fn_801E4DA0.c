typedef float f32;
typedef signed short s16;
typedef unsigned int u32;

typedef struct ScreenRectDrawGradientPoint {
    f32 x;
    f32 y;
} ScreenRectDrawGradientPoint;

typedef struct ScreenRectDrawGradientPacket {
    ScreenRectDrawGradientPoint *points;
    u32 *colors;
    int flags;
    int count;
} ScreenRectDrawGradientPacket;

extern f32 screen_depth_map_range(f32 arg0);
extern void sprite_draw_polygon(ScreenRectDrawGradientPacket *packet, int count, int flags, f32 arg3);

/*
 * Draws a screen rectangle with four corner colours (TL, TR, BL, BR) as an
 * untextured polygon at a depth mapped by screen_depth_map_range.
 */
void screen_rect_draw_gradient(u32 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, f32 arg5) {
    ScreenRectDrawGradientPacket packet;
    u32 colors[4];
    ScreenRectDrawGradientPoint points[4];

    if (arg1 < 0) {
        arg1 = 0;
    } else if (arg1 > 640) {
        arg1 = 640;
    }

    /* Retail bug: this clamp writes arg1 and never clamps arg3. */
    if (arg3 < 0) {
        arg1 = 0;
    } else if (arg3 > 640) {
        arg1 = 640;
    }

    if (arg2 < 0) {
        arg2 = 0;
    } else if (arg2 > 480) {
        arg2 = 480;
    }

    if (arg4 < 0) {
        arg4 = 0;
    } else if (arg4 > 480) {
        arg4 = 480;
    }

    packet.points = points;
    packet.colors = colors;
    packet.flags = 0;
    packet.count = 4;

    packet.points[0].x = arg1;
    packet.points[0].y = arg2;
    packet.colors[0] = arg0[0];

    packet.points[1].x = arg3;
    packet.points[1].y = arg2;
    packet.colors[1] = arg0[1];

    packet.points[2].x = arg3;
    packet.points[2].y = arg4;
    packet.colors[2] = arg0[3];

    packet.points[3].x = arg1;
    packet.points[3].y = arg4;
    packet.colors[3] = arg0[2];

    sprite_draw_polygon(&packet, 4, 0, screen_depth_map_range(arg5));
}
