typedef float f32;

typedef struct Fn802904E8Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn802904E8Vec3;

typedef struct Fn802904E8Capsule {
    Fn802904E8Vec3 start;
    Fn802904E8Vec3 end;
    f32 radius;
} Fn802904E8Capsule;

/* Axis-aligned bounds of a capsule: both end points are expanded by the
   radius and the per-axis minimum and maximum are written out. */
void geometry_bounds_of_capsule(const Fn802904E8Capsule *capsule, Fn802904E8Vec3 *lower, Fn802904E8Vec3 *upper)
{
    f32 start_low_x = capsule->start.x - capsule->radius;
    f32 start_low_y = capsule->start.y - capsule->radius;
    f32 start_low_z = capsule->start.z - capsule->radius;
    f32 end_low_x = capsule->end.x - capsule->radius;
    f32 end_low_y = capsule->end.y - capsule->radius;
    f32 end_low_z = capsule->end.z - capsule->radius;
    f32 start_high_x = capsule->start.x + capsule->radius;
    f32 start_high_y = capsule->start.y + capsule->radius;
    f32 start_high_z = capsule->start.z + capsule->radius;
    f32 end_high_x = capsule->end.x + capsule->radius;
    f32 end_high_y = capsule->end.y + capsule->radius;
    f32 end_high_z = capsule->end.z + capsule->radius;

    lower->x = start_low_x < end_low_x ? start_low_x : end_low_x;
    lower->y = start_low_y < end_low_y ? start_low_y : end_low_y;
    lower->z = start_low_z < end_low_z ? start_low_z : end_low_z;
    upper->x = start_high_x > end_high_x ? start_high_x : end_high_x;
    upper->y = start_high_y > end_high_y ? start_high_y : end_high_y;
    upper->z = start_high_z > end_high_z ? start_high_z : end_high_z;
}
