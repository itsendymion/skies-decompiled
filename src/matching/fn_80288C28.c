typedef float f32;
typedef unsigned int u32;

extern f32 cull_sphere_own_distances[];
extern u32 cull_sphere_own_range;

void cull_set_near_far(u32 value, f32 x, f32 y) {
    cull_sphere_own_range = value;
    if (x > -1.0f) {
        x = -1.0f;
    }
    if (y > -1.0f) {
        y = -1.0f;
    }
    cull_sphere_own_distances[1] = -x;
    cull_sphere_own_distances[0] = -y;
}
