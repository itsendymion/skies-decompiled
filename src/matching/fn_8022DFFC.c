typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

extern s32 oscillation_step(const void *curve, u16 index, f32 *first,
                       f32 *second, f32 *third, f32 *fourth);

s32 oscillation_count_settle_steps(const void *curve) {
    f32 fourth;
    f32 first;
    f32 second;
    f32 third;
    s32 index = 0;

    for (;;) {
        if (oscillation_step(curve, (u16)index, &first, &second, &third, &fourth) ==
                0 &&
            (u16)index != 0) {
            break;
        }
        index++;
    }
    return index;
}
