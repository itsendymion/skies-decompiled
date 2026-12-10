typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Segment {
    Vec3 points[2];
    f32 radius;
} Segment;

/* Segment parameter clamped to [0, 1]. */
static inline f32 clamp_unit(f32 value)
{
    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > 1.0f) {
        value = 1.0f;
    }
    return value;
}

#pragma fp_contract on
/* Capsule/capsule overlap: whether the closest distance between two segments
   is within the summed radii. With non-parallel directions the closest points
   of the two lines decide when both parameters fall inside [0, 1]; parallel
   segments compare their projected overlap. Otherwise the test falls back to
   the four end points, each projected onto the other segment: the two start
   points reuse the start-to-start offset and its direction dots, the two end
   points form their own offset vector. */
int geometry_capsules_intersect(const Segment *first, const Segment *second)
{
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 aa;
    f32 bb;
    f32 ab;
    f32 denominator;
    f32 radius;
    f32 br;
    f32 ar;
    f32 u;

    const Vec3 *first_end = first->points;
    const Vec3 *first_start = first_end++;
    const Vec3 *second_end = second->points;
    const Vec3 *second_start = second_end++;

    ax = first_end->x - first_start->x;
    ay = first_end->y - first_start->y;
    az = first_end->z - first_start->z;
    radius = first->radius + second->radius;
    aa = ax * ax + ay * ay + az * az;
    bx = second_end->x - second_start->x;
    by = second_end->y - second_start->y;
    bz = second_end->z - second_start->z;
    bb = bx * bx + by * by + bz * bz;
    rx = second_start->x - first_start->x;
    ry = second_start->y - first_start->y;
    rz = second_start->z - first_start->z;
    ab = ax * bx + ay * by + az * bz;
    radius *= radius;
    ar = ax * rx + ay * ry + az * rz;
    br = bx * rx + by * ry + bz * rz;
    denominator = aa * bb - ab * ab;
    if (denominator > 1e-7f) {
        f32 s = (bb * ar - ab * br) / denominator;
        f32 t = (ab * ar - aa * br) / denominator;

        if (s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f) {
            f32 dx = rx + (t * bx - s * ax);
            f32 dy = ry + (t * by - s * ay);
            f32 dz = rz + (t * bz - s * az);
            return dx * dx + dy * dy + dz * dz <= radius;
        }
    } else {
        f32 t = ar / aa;
        f32 k = ab / aa;

        if ((k >= 0.0f && t >= -k && t <= 1.0f) ||
            (k < 0.0f && t >= 0.0f && t <= 1.0f + k)) {
            f32 dx = rx - t * ax;
            f32 dy = ry - t * ay;
            f32 dz = rz - t * az;
            if (dx * dx + dy * dy + dz * dz <= radius) {
                return 1;
            }
            return 0;
        }
    }

    /* first segment's start point against the second segment */
    u = -br / bb;
    u = clamp_unit(u);
    {
        f32 dx = u * bx + rx;
        f32 dy = u * by + ry;
        f32 dz = u * bz + rz;
        if (dx * dx + dy * dy + dz * dz <= radius) {
            return 1;
        }
    }
    {
        /* first segment's end point against the second segment */
        f32 t;
        f32 vx;
        f32 vz;
        f32 vy;

        vx = first_end->x;
        vx -= second_start->x;
        vy = first_end->y;
        vy -= second_start->y;
        vz = first_end->z;
        vz -= second_start->z;
        t = (vx * bx + vy * by + vz * bz) / bb;
        t = clamp_unit(t);
        vx -= t * bx;
        vy -= t * by;
        vz -= t * bz;
        if (vx * vx + vy * vy + vz * vz <= radius) {
            return 1;
        }
    }
    /* second segment's start point against the first segment */
    u = ar / aa;
    u = clamp_unit(u);
    {
        f32 dx = u * ax - rx;
        f32 dy = u * ay - ry;
        f32 dz = u * az - rz;
        if (dx * dx + dy * dy + dz * dz <= radius) {
            return 1;
        }
    }
    {
        /* second segment's end point against the first segment */
        f32 t;
        f32 vx;
        f32 vz;
        f32 vy;

        vx = second_end->x;
        vx -= first_start->x;
        vy = second_end->y;
        vy -= first_start->y;
        vz = second_end->z;
        vz -= first_start->z;
        t = (vx * ax + vy * ay + vz * az) / aa;
        t = clamp_unit(t);
        vx -= t * ax;
        vy -= t * ay;
        vz -= t * az;
        return vx * vx + vy * vy + vz * vz <= radius;
    }
}

#pragma fp_contract reset
