typedef float f32;
typedef signed int s32;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#include "msl_sqrtf.h"

extern s32 geometry_triangles_overlap_2d(const Vec2 *first, const Vec2 *second);

/* Overlap test for two quads (four Vec3 corners each) in the three axis planes. In each plane every
   edge of `first` (closing edge 3->0 first) is tested against every edge of `second`: each edge is a
   line (slope/intercept, or a vertical line at `line_*` when the u coordinates agree within 0.025),
   the two lines are intersected unless parallel, and the crossing counts when it lies on both
   segments (distance sum within 0.025 of the segment length). A plane overlaps when an edge pair
   crosses or when geometry_triangles_overlap_2d reports one projected quad inside the other; the quads overlap when all
   three planes do. The xz test uses the function's own working set; the xy and yz tests each run in
   a block with their own copy of it. */
s32 geometry_quads_intersect(const Vec3 *__restrict first, const Vec3 *__restrict second)
{
    Vec2 flat_first[4];
    Vec2 flat_second[4];
    s32 hit_xy = 0;
    s32 hit_xz = 0;
    s32 hit_yz = 0;
    s32 inside_xy;
    s32 inside_xz;
    s32 inside_yz;
    s32 result;
    s32 i;
    s32 j;
    f32 prev_v;
    f32 cur_v;
    f32 other_u;
    f32 cur_u;
    f32 other_v;
    f32 prev_u;
    f32 next_v;
    f32 length_a;
    f32 next_u;

    /* xy plane */
    {
        f32 xy_slope_a;
        f32 xy_length_a;
        f32 xy_next_v;
        f32 xy_next_u;
        f32 xy_other_v;
        f32 xy_other_u;
        f32 xy_intercept_a;
        f32 xy_cross_u;
        f32 xy_cross_v;
        f32 xy_slope_b;
        f32 xy_intercept_b;
        f32 xy_line_b;
        f32 xy_d0;
        f32 xy_d1;
        f32 xy_d2;
        f32 xy_prev_u;
        f32 xy_prev_v;
        f32 xy_cur_u;
        f32 xy_cur_v;
        f32 xy_line_a;
        s32 xy_vertical_a;
        s32 xy_vertical_b;
        s32 xy_parallel;
        s32 xy_on_a;
        s32 xy_on_b;

        xy_prev_u = first[3].x;
        xy_prev_v = first[3].y;
        for (i = 0; i < 4; i++) {
            xy_cur_u = first[i].x;
            xy_cur_v = first[i].y;
            if (xy_prev_u < xy_cur_u - 0.025f || xy_prev_u > 0.025f + xy_cur_u) {
                xy_vertical_a = 0;
                xy_slope_a = (xy_cur_v - xy_prev_v) / (xy_cur_u - xy_prev_u);
                xy_intercept_a = xy_prev_v - xy_slope_a * xy_prev_u;
            } else {
                xy_line_a = xy_prev_u;
                xy_vertical_a = 1;
            }
            {
                f32 du2 = (xy_prev_u - xy_cur_u) * (xy_prev_u - xy_cur_u);
                f32 dv2 = (xy_prev_v - xy_cur_v) * (xy_prev_v - xy_cur_v);

                xy_length_a = du2 + dv2;
            }
            xy_other_u = second[3].x;
            xy_other_v = second[3].y;
            for (j = 0; j < 4; j++) {
                xy_next_u = second[j].x;
                xy_next_v = second[j].y;
                xy_parallel = 0;
                if (xy_other_u < xy_next_u - 0.025f || xy_other_u > 0.025f + xy_next_u) {
                    xy_vertical_b = 0;
                    xy_slope_b = (xy_next_v - xy_other_v) / (xy_next_u - xy_other_u);
                    xy_intercept_b = xy_other_v - xy_slope_b * xy_other_u;
                } else {
                    xy_line_b = xy_other_u;
                    xy_vertical_b = 1;
                }
                if (xy_vertical_a == 0 && xy_vertical_b == 0) {
                    if (xy_slope_a < xy_slope_b - 0.025f || xy_slope_a > 0.025f + xy_slope_b) {
                        xy_cross_u = (xy_intercept_b - xy_intercept_a) / (xy_slope_a - xy_slope_b);
                        xy_cross_v = xy_slope_a * xy_cross_u + xy_intercept_a;
                    } else {
                        xy_parallel = 1;
                    }
                } else if (xy_vertical_b == 0) {
                    xy_cross_u = xy_line_a;
                    xy_cross_v = xy_slope_b * xy_cross_u + xy_intercept_b;
                } else if (xy_vertical_a == 0) {
                    xy_cross_u = xy_line_b;
                    xy_cross_v = xy_slope_a * xy_line_b + xy_intercept_a;
                } else {
                    xy_parallel = 1;
                }
                if (xy_parallel == 0) {
                    xy_on_a = 0;
                    xy_on_b = 0;
                    xy_d0 = sqrtf((xy_prev_u - xy_cross_u) * (xy_prev_u - xy_cross_u) + (xy_prev_v - xy_cross_v) * (xy_prev_v - xy_cross_v));
                    xy_d1 = sqrtf((xy_cur_u - xy_cross_u) * (xy_cur_u - xy_cross_u) + (xy_cur_v - xy_cross_v) * (xy_cur_v - xy_cross_v));
                    xy_d2 = sqrtf(xy_length_a);
                    if (0.025f + xy_d2 >= xy_d0 + xy_d1 - 0.025f) {
                        xy_on_a = 1;
                    }
                    xy_d0 = sqrtf((xy_other_u - xy_cross_u) * (xy_other_u - xy_cross_u) + (xy_other_v - xy_cross_v) * (xy_other_v - xy_cross_v));
                    xy_d1 = sqrtf((xy_next_u - xy_cross_u) * (xy_next_u - xy_cross_u) + (xy_next_v - xy_cross_v) * (xy_next_v - xy_cross_v));
                    xy_d2 = sqrtf((xy_other_u - xy_next_u) * (xy_other_u - xy_next_u) + (xy_other_v - xy_next_v) * (xy_other_v - xy_next_v));
                    if (0.025f + xy_d2 >= xy_d0 + xy_d1 - 0.025f) {
                        xy_on_b = 1;
                    }
                    if (xy_on_a != 0 && xy_on_b != 0) {
                        hit_xy = 1;
                        break;
                    }
                }
                xy_other_u = xy_next_u;
                xy_other_v = xy_next_v;
            }
            if (hit_xy != 0) {
                break;
            }
            xy_prev_u = xy_cur_u;
            xy_prev_v = xy_cur_v;
        }
    }
    /* xz plane */
    {
        f32 slope_a;
        f32 intercept_a;
        f32 line_a;
        f32 d0;
        f32 d1;
        f32 d2;
        f32 cross_u;
        f32 cross_v;
        f32 slope_b;
        f32 intercept_b;
        f32 line_b;
        s32 vertical_a;
        s32 vertical_b;
        s32 parallel;
        s32 on_a;
        s32 on_b;

        prev_u = first[3].x;
        prev_v = first[3].z;
        for (i = 0; i < 4; i++) {
            cur_u = first[i].x;
            cur_v = first[i].z;
            if (prev_u < cur_u - 0.025f || prev_u > 0.025f + cur_u) {
                vertical_a = 0;
                slope_a = (cur_v - prev_v) / (cur_u - prev_u);
                intercept_a = prev_v - slope_a * prev_u;
            } else {
                line_a = prev_u;
                vertical_a = 1;
            }
            {
                f32 du2 = (prev_u - cur_u) * (prev_u - cur_u);
                f32 dv2 = (prev_v - cur_v) * (prev_v - cur_v);

                length_a = du2 + dv2;
            }
            other_u = second[3].x;
            other_v = second[3].z;
            for (j = 0; j < 4; j++) {
                next_u = second[j].x;
                next_v = second[j].z;
                parallel = 0;
                if (other_u < next_u - 0.025f || other_u > 0.025f + next_u) {
                    vertical_b = 0;
                    slope_b = (next_v - other_v) / (next_u - other_u);
                    intercept_b = other_v - slope_b * other_u;
                } else {
                    line_b = other_u;
                    vertical_b = 1;
                }
                if (vertical_a == 0 && vertical_b == 0) {
                    if (slope_a < slope_b - 0.025f || slope_a > 0.025f + slope_b) {
                        cross_u = (intercept_b - intercept_a) / (slope_a - slope_b);
                        cross_v = slope_a * cross_u + intercept_a;
                    } else {
                        parallel = 1;
                    }
                } else if (vertical_b == 0) {
                    cross_u = line_a;
                    cross_v = slope_b * cross_u + intercept_b;
                } else if (vertical_a == 0) {
                    cross_u = line_b;
                    cross_v = slope_a * line_b + intercept_a;
                } else {
                    parallel = 1;
                }
                if (parallel == 0) {
                    on_a = 0;
                    on_b = 0;
                    d0 = sqrtf((prev_u - cross_u) * (prev_u - cross_u) + (prev_v - cross_v) * (prev_v - cross_v));
                    d1 = sqrtf((cur_u - cross_u) * (cur_u - cross_u) + (cur_v - cross_v) * (cur_v - cross_v));
                    d2 = sqrtf(length_a);
                    if (0.025f + d2 >= d0 + d1 - 0.025f) {
                        on_a = 1;
                    }
                    d0 = sqrtf((other_u - cross_u) * (other_u - cross_u) + (other_v - cross_v) * (other_v - cross_v));
                    d1 = sqrtf((next_u - cross_u) * (next_u - cross_u) + (next_v - cross_v) * (next_v - cross_v));
                    d2 = sqrtf((other_u - next_u) * (other_u - next_u) + (other_v - next_v) * (other_v - next_v));
                    if (0.025f + d2 >= d0 + d1 - 0.025f) {
                        on_b = 1;
                    }
                    if (on_a != 0 && on_b != 0) {
                        hit_xz = 1;
                        break;
                    }
                }
                other_u = next_u;
                other_v = next_v;
            }
            if (hit_xz != 0) {
                break;
            }
            prev_u = cur_u;
            prev_v = cur_v;
        }
    }
    /* yz plane */
    {
        f32 yz_length_a;
        f32 yz_prev_u;
        f32 yz_prev_v;
        f32 yz_cur_u;
        f32 yz_cur_v;
        f32 yz_slope_a;
        f32 yz_intercept_a;
        f32 yz_line_a;
        f32 yz_other_u;
        f32 yz_other_v;
        f32 yz_next_u;
        f32 yz_next_v;
        f32 yz_d0;
        f32 yz_d1;
        f32 yz_d2;
        f32 yz_cross_u;
        f32 yz_cross_v;
        f32 yz_slope_b;
        f32 yz_intercept_b;
        f32 yz_line_b;
        s32 yz_vertical_a;
        s32 yz_vertical_b;
        s32 yz_parallel;
        s32 yz_on_a;
        s32 yz_on_b;

        yz_prev_u = first[3].y;
        yz_prev_v = first[3].z;
        for (i = 0; i < 4; i++) {
            yz_cur_u = first[i].y;
            yz_cur_v = first[i].z;
            if (yz_prev_u < yz_cur_u - 0.025f || yz_prev_u > 0.025f + yz_cur_u) {
                yz_vertical_a = 0;
                yz_slope_a = (yz_cur_v - yz_prev_v) / (yz_cur_u - yz_prev_u);
                yz_intercept_a = yz_prev_v - yz_slope_a * yz_prev_u;
            } else {
                yz_line_a = yz_prev_u;
                yz_vertical_a = 1;
            }
            {
                f32 du2 = (yz_prev_u - yz_cur_u) * (yz_prev_u - yz_cur_u);
                f32 dv2 = (yz_prev_v - yz_cur_v) * (yz_prev_v - yz_cur_v);

                yz_length_a = du2 + dv2;
            }
            yz_other_u = second[3].y;
            yz_other_v = second[3].z;
            for (j = 0; j < 4; j++) {
                yz_next_u = second[j].y;
                yz_next_v = second[j].z;
                yz_parallel = 0;
                if (yz_other_u < yz_next_u - 0.025f || yz_other_u > 0.025f + yz_next_u) {
                    yz_vertical_b = 0;
                    yz_slope_b = (yz_next_v - yz_other_v) / (yz_next_u - yz_other_u);
                    yz_intercept_b = yz_other_v - yz_slope_b * yz_other_u;
                } else {
                    yz_line_b = yz_other_u;
                    yz_vertical_b = 1;
                }
                if (yz_vertical_a == 0 && yz_vertical_b == 0) {
                    if (yz_slope_a < yz_slope_b - 0.025f || yz_slope_a > 0.025f + yz_slope_b) {
                        yz_cross_u = (yz_intercept_b - yz_intercept_a) / (yz_slope_a - yz_slope_b);
                        yz_cross_v = yz_slope_a * yz_cross_u + yz_intercept_a;
                    } else {
                        yz_parallel = 1;
                    }
                } else if (yz_vertical_b == 0) {
                    yz_cross_u = yz_line_a;
                    yz_cross_v = yz_slope_b * yz_cross_u + yz_intercept_b;
                } else if (yz_vertical_a == 0) {
                    yz_cross_u = yz_line_b;
                    yz_cross_v = yz_slope_a * yz_line_b + yz_intercept_a;
                } else {
                    yz_parallel = 1;
                }
                if (yz_parallel == 0) {
                    yz_on_a = 0;
                    yz_on_b = 0;
                    yz_d0 = sqrtf((yz_prev_u - yz_cross_u) * (yz_prev_u - yz_cross_u) + (yz_prev_v - yz_cross_v) * (yz_prev_v - yz_cross_v));
                    yz_d1 = sqrtf((yz_cur_u - yz_cross_u) * (yz_cur_u - yz_cross_u) + (yz_cur_v - yz_cross_v) * (yz_cur_v - yz_cross_v));
                    yz_d2 = sqrtf(yz_length_a);
                    if (0.025f + yz_d2 >= yz_d0 + yz_d1 - 0.025f) {
                        yz_on_a = 1;
                    }
                    yz_d0 = sqrtf((yz_other_u - yz_cross_u) * (yz_other_u - yz_cross_u) + (yz_other_v - yz_cross_v) * (yz_other_v - yz_cross_v));
                    yz_d1 = sqrtf((yz_next_u - yz_cross_u) * (yz_next_u - yz_cross_u) + (yz_next_v - yz_cross_v) * (yz_next_v - yz_cross_v));
                    yz_d2 = sqrtf((yz_other_u - yz_next_u) * (yz_other_u - yz_next_u) + (yz_other_v - yz_next_v) * (yz_other_v - yz_next_v));
                    if (0.025f + yz_d2 >= yz_d0 + yz_d1 - 0.025f) {
                        yz_on_b = 1;
                    }
                    if (yz_on_a != 0 && yz_on_b != 0) {
                        hit_yz = 1;
                        break;
                    }
                }
                yz_other_u = yz_next_u;
                yz_other_v = yz_next_v;
            }
            if (hit_yz != 0) {
                break;
            }
            yz_prev_u = yz_cur_u;
            yz_prev_v = yz_cur_v;
        }
    }

    /* containment in each plane */
    for (i = 0; i < 4; i++) {
        flat_first[i].x = first[i].x;
        flat_first[i].y = first[i].y;
        flat_second[i].x = second[i].x;
        flat_second[i].y = second[i].y;
    }
    inside_xy = geometry_triangles_overlap_2d(flat_first, flat_second);
    for (i = 0; i < 4; i++) {
        flat_first[i].x = first[i].x;
        flat_first[i].y = first[i].z;
        flat_second[i].x = second[i].x;
        flat_second[i].y = second[i].z;
    }
    inside_xz = geometry_triangles_overlap_2d(flat_first, flat_second);
    for (i = 0; i < 4; i++) {
        flat_first[i].x = first[i].y;
        flat_first[i].y = first[i].z;
        flat_second[i].x = second[i].y;
        flat_second[i].y = second[i].z;
    }
    inside_yz = geometry_triangles_overlap_2d(flat_first, flat_second);
    result = 0;
    if ((hit_xy != 0 || inside_xy != 0) && (hit_xz != 0 || inside_xz != 0) && (hit_yz != 0 || inside_yz != 0)) {
        result = 1;
    }
    return result;
}
