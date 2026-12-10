typedef signed int s32;
typedef float f32;

extern const f32 lbl_80349F0C;
extern const f32 lbl_80349F20;

extern f32 bspline_basis(f32 t, s32 index, s32 last, s32 order, s32 first);

void bspline_value_1d(f32 *points, s32 count, s32 order, f32 *out, f32 t)
{
    f32 position;
    f32 sum;
    s32 index;
    s32 last;
    s32 first;
    s32 i;
    f32 *cursor;

    first = order;
    if (count > 3) {
        position = (f32)(count - 2) * t;
        if (t <= lbl_80349F0C) {
            *out = points[0];
        } else if (t >= lbl_80349F20) {
            index = count - 1;
            *out = points[index];
        } else {
            sum = lbl_80349F0C;
            cursor = points;
            last = count - 1;
            for (i = 0; i <= last; i++, cursor++) {
                sum += *cursor * bspline_basis(position, i, count - 1, order, first);
            }
            *out = sum;
        }
    }
}
