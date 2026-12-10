typedef signed int s32;
typedef float f32;

extern f32 fade_layer_current[];
extern f32 fade_layer_tweens[];

/* Starts the fade layer tween of float_18/float_20: starts from the
 * previous layer (fade_layer_current), targets value0/value1, over `steps`
 * frames (stepped by fade_layer_tween_step). */
void fade_layer_tween_start(s32 steps, f32 value0, f32 value1) {
    f32 start0 = fade_layer_current[6];
    f32 start1 = fade_layer_current[8];

    if (steps >= 1) {
        fade_layer_tweens[10] = start0;
        fade_layer_tweens[14] = start1;
        fade_layer_tweens[11] = value0;
        fade_layer_tweens[15] = value1;
        /* tween block +0x48: step count */
        *(s32 *)&fade_layer_tweens[18] = steps;
    }
}
