typedef float f32;

typedef struct Sphere {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} Sphere;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

void geometry_bounds_of_sphere(const Sphere *sphere, Vec3f *minimum, Vec3f *maximum) {
    minimum->x = sphere->x - sphere->radius;
    minimum->y = sphere->y - sphere->radius;
    minimum->z = sphere->z - sphere->radius;

    maximum->x = sphere->x + sphere->radius;
    maximum->y = sphere->y + sphere->radius;
    maximum->z = sphere->z + sphere->radius;
}
