typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 math_signed_sqrt(double value);

#pragma fp_contract on
/* Moves `point` along the ray from `origin` (or the world origin) so that its
 * distance grows by `distance`; a point at the origin is left unchanged. */
void point_push_from_origin(Vec3f *point, Vec3f *origin, f32 distance) {
    Vec3f base;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 length;
    f32 scale;

    if (origin != 0) {
        base = *origin;
        dx = point->x - base.x;
        dy = point->y - base.y;
        dz = point->z - base.z;
    } else {
        base.z = 0.0f;
        base.y = 0.0f;
        base.x = 0.0f;
        dx = point->x;
        dy = point->y;
        dz = point->z;
    }

    if (dx || dy || dz) {
        length = math_signed_sqrt((dx * dx) + (dy * dy) + (dz * dz));
        scale = (length + distance) / length;
        point->x = base.x + (dx * scale);
        point->y = base.y + (dy * scale);
        point->z = base.z + (dz * scale);
    }
}
#pragma fp_contract reset
