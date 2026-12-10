typedef signed int s32;
typedef float f32;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

#include "msl_sqrtf.h"

extern double __fabs(double value);

/* Coefficients needed to normalize the point's distance from line ab. */
static inline f32 project_to_line(const Vec2 *a, const Vec2 *b, const Vec2 *c, f32 *normal_squared)
{
    f32 la, lb, lc;
    double width;
    double absolute;
    f32 distance;

    width = __fabs(a->x - b->x);
    if ((f32)width < 0.025f) {
        la = 1.0f;
        lb = 0.0f;
        lc = -a->x;
    } else {
        la = b->y - a->y;
        lb = -(b->x - a->x);
        lc = -a->x * la - a->y * lb;
    }
    absolute = __fabs(lc + (la * c->x + lb * c->y));
    distance = (f32)absolute;
    *normal_squared = la * la + lb * lb;
    return distance;
}

/* Area = half the base length times the perpendicular height. */
static inline f32 triangle_area(const Vec2 *a, const Vec2 *b, const Vec2 *c)
{
    f32 normal_squared;
    f32 distance;
    f32 height;
    f32 area;
    f32 xx, yy, length;

    distance = project_to_line(a, b, c, &normal_squared);
    height = distance / sqrtf(normal_squared);
    xx = (a->x - b->x) * (a->x - b->x);
    yy = (a->y - b->y) * (a->y - b->y);
    length = xx + yy;
    area = 0.5f * (height * sqrtf(length));
    return area;
}

#pragma fp_contract on
s32 geometry_triangles_overlap_2d(const Vec2 *a, const Vec2 *b)
{
    const Vec2 *inner;
    const Vec2 *outer;
    f32 area_a;
    f32 area_b;
    f32 outer_area;
    s32 i;

    area_a = triangle_area(&a[0], &a[1], &a[2]) + triangle_area(&a[0], &a[2], &a[3]);
    area_b = triangle_area(&b[0], &b[1], &b[2]) + triangle_area(&b[0], &b[2], &b[3]);
    if (area_a < area_b) {
        outer_area = area_b;
        inner = a;
        outer = b;
    } else {
        outer_area = area_a;
        inner = b;
        outer = a;
    }
    for (i = 0; i < 4; i++) {
        const Vec2 *p = &inner[i];

        if (triangle_area(p, &outer[3], &outer[0]) +
                (triangle_area(p, &outer[2], &outer[3]) +
                 (triangle_area(p, &outer[0], &outer[1]) + triangle_area(p, &outer[1], &outer[2]))) <
            1.025f * outer_area) {
            return 1;
        }
    }
    return 0;
}
#pragma fp_contract reset
