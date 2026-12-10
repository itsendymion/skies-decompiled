typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 fade_layer_current[];
extern u8 fade_layer_tweens[];

/* Starts the fade layer colour tween from the previous layer's packed
 * colour (fade_layer_current + 0x10) to `color` over `steps` frames. The block
 * keeps channels at +0x08/+0x0C/+0x10 (bits 16/8/0), targets 0x18..0x20. */
void fade_layer_colour_tween_start(u32 color, s32 steps) {
    u32 current;
    u32 current0;
    u32 current1;
    u32 current2;
    u32 color0;
    u32 color1;
    u32 color2;

    current = *(u32 *)(fade_layer_current + 0x10);
    if (steps >= 1) {
        current0 = current & 0xFF;
        current1 = (current >> 0x08) & 0xFF;
        current2 = (current >> 0x10) & 0xFF;
        color0 = color & 0xFF;
        color1 = (color >> 0x08) & 0xFF;
        color2 = (color >> 0x10) & 0xFF;
        *(f32 *)(fade_layer_tweens + 0x10) = (f32)current0;
        *(f32 *)(fade_layer_tweens + 0x0C) = (f32)current1;
        *(f32 *)(fade_layer_tweens + 0x08) = (f32)current2;
        *(f32 *)(fade_layer_tweens + 0x20) = (f32)color0;
        *(f32 *)(fade_layer_tweens + 0x1C) = (f32)color1;
        *(f32 *)(fade_layer_tweens + 0x18) = (f32)color2;
        /* colour step count */
        *(s32 *)(fade_layer_tweens + 0x24) = steps;
    }
}
