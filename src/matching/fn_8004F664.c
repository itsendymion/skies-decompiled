typedef signed char s8;
typedef signed short s16;
typedef float f32;

void vec3_interpolation_deltas(
    void *context,
    f32 *result,
    f32 *value,
    f32 *source,
    s16 count,
    s8 mode
) {
    f32 *base;
    s8 i;

    if (context != 0) {
        switch (mode) {
        case 0:
        default:
            base = (f32 *)((char *)context + 0x3C);
            break;
        case 1:
            base = (f32 *)((char *)context + 0x30);
            break;
        case 2:
            base = (f32 *)((char *)context + 0x0C);
            break;
        case 4:
            base = value;
            break;
        }
    }

    if (context != 0) {
        for (i = 0; i < 3; i++) {
            result[i] = (source[i] - base[i]) / count;
            if (mode < 3) {
                value[i] = base[i];
            } else {
                value[i] += result[i];
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            result[i] = source[i] / count;
            if (mode < 3) {
                value[i] = result[i];
            } else {
                value[i] += result[i];
            }
        }
    }
}
