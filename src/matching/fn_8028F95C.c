typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Sphere {
    Vec3f center;
    f32 radius;
} Sphere;

int geometry_spheres_intersect(const Sphere *first, const Sphere *second) {
    Vec3f difference;
    f32 radius;

    difference.x = second->center.x - first->center.x;
    difference.y = second->center.y - first->center.y;
    difference.z = second->center.z - first->center.z;
    radius = first->radius + second->radius;

    return difference.x * difference.x + difference.y * difference.y +
               difference.z * difference.z <=
           radius * radius;
}
