typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

extern void screen_rect_draw_gradient(u32 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, f32 arg5);

/* Draws a single-colour rectangle through screen_rect_draw_gradient. */
void screen_rect_draw_flat(u32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, f32 arg5) {
    u32 colors[4];

    colors[3] = arg0;
    colors[2] = arg0;
    colors[1] = arg0;
    colors[0] = arg0;

    screen_rect_draw_gradient(colors, arg1, arg2, arg3, arg4, arg5);
}
