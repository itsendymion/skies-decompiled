typedef signed short s16;
typedef unsigned short u16;

void fn_8027C758(u16 *step_out, u16 *current, u16 target) {
    s16 step = ((s16)target - (s16)*current) / 160;

    *step_out = step;
    *current = *current + (s16)*step_out * 160;
}
