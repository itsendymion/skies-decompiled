typedef signed int s32;
typedef float f32;

typedef struct BsplinePoint2dVec2f {
    f32 x;
    f32 y;
} BsplinePoint2dVec2f;

extern const f32 lbl_80349F0C;
extern const f32 lbl_80349F20;

extern f32 bspline_basis(s32 index, s32 degree, void *knots, void *weights, f32 position);

void bspline_point_2d(BsplinePoint2dVec2f *points, s32 count, void *knots, BsplinePoint2dVec2f *out, f32 t)
{
    f32 position;
    f32 sum_x;
    f32 sum_y;
    s32 index;
    s32 last;
    void *table;
    s32 i;
    BsplinePoint2dVec2f *cursor;

    table = knots;
    out->x = lbl_80349F0C;
    out->y = lbl_80349F0C;
    if (count > 3) {
        position = (f32)(count - 2) * t;
        if (t <= lbl_80349F0C) {
            *out = points[0];
        } else if (t >= lbl_80349F20) {
            index = count - 1;
            *out = points[index];
        } else {
            sum_x = lbl_80349F0C;
            cursor = points;
            sum_y = lbl_80349F0C;
            last = count - 1;
            for (i = 0; i <= last; i++, cursor++) {
                f32 weight = bspline_basis(i, count - 1, table, table, position);
                sum_x += cursor->x * weight;
                sum_y += cursor->y * weight;
            }
            out->x = sum_x;
            out->y = sum_y;
        }
    }
}
