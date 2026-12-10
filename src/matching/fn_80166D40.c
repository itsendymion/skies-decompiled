typedef signed short s16;
typedef signed int s32;

extern s32 __abs(s32 value);

/* Largest per-axis angle difference between two s32 rotation triples, in
 * 12-degree steps (0x10000 / 30 = 2184); returns 1 when either is missing. */
s32 rotation_max_difference_steps(s32 *rotation, s32 *target)
{
    s32 result = 1;
    s16 max;
    s16 delta;
    s32 axis;

    if (rotation != 0 && target != 0) {
        max = 0;
        for (axis = 0; axis < 3; axis++) {
            delta = __abs((s16)(target[axis] - rotation[axis]));
            max = (max > delta) ? max : delta;
        }
        result = max / 2184;
    }
    return result;
}
