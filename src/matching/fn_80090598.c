typedef signed int s32;
typedef float f32;

#pragma fp_contract on

extern f32 math_signed_sqrt(double value);

static inline f32 cell_offset(f32 position, s32 cell)
{
    f32 offset = position - (f32)cell;

    if (offset < 0.0f) {
        offset = -offset;
    }
    return offset;
}

static inline f32 wrapped_offset(f32 offset, f32 period)
{
    if (offset < period - offset) {
        return offset;
    }
    return period - offset;
}

f32 world_wrapped_distance_falloff(s32 column, s32 row, f32 x, f32 y)
{
    f32 dx;
    f32 dy;
    f32 distance;

    dx = cell_offset(x, column);
    dy = cell_offset(y, row);
    dx = wrapped_offset(dx, 16800.0f);
    dy = wrapped_offset(dy, 14400.0f);
    distance = math_signed_sqrt(dx * dx + dy * dy);
    distance = 1.0f + distance;
    return 1000000.0f / (distance * distance);
}
