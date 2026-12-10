typedef float f32;

extern const f32 lbl_8034D018;
extern const f32 lbl_8034D01C;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Segment {
    Vec3 start;
    Vec3 end;
    f32 radius;
} Segment;

int geometry_sphere_capsule_intersect(const Vec4 *sphere, const Segment *segment) {
    f32 dx = sphere->x - segment->start.x;
    f32 dy = sphere->y - segment->start.y;
    f32 dz = sphere->z - segment->start.z;
    f32 vx = segment->end.x - segment->start.x;
    f32 vy = segment->end.y - segment->start.y;
    f32 vz = segment->end.z - segment->start.z;
    f32 projection;
    f32 distance;

    projection = (dx * vx + dy * vy + dz * vz) /
                 (vx * vx + vy * vy + vz * vz);

    if (projection < lbl_8034D018) {
        distance = dx * dx + dy * dy + dz * dz;
    } else if (projection > lbl_8034D01C) {
        f32 ex = vy - dy;
        f32 ey = vx - dx;
        f32 ez = vz - dz;
        distance = ey * ey + ex * ex + ez * ez;
    } else {
        f32 rx = projection * vx - dx;
        f32 ry = projection * vy - dy;
        f32 rz = projection * vz - dz;
        distance = rx * rx + ry * ry + rz * rz;
    }

    {
        f32 radius = sphere->w + segment->radius;
        radius *= radius;
        return distance <= radius;
    }
}
