typedef float f32;
typedef signed int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CullTestBoundingSphereUnk {
    char pad0[0x8];
    Vec3f pos;
    f32 radius;
} CullTestBoundingSphereUnk;

extern s32 cull_sphere_own_range;
extern f32 cull_sphere_own_distances[];
extern f32 view_frustum[];
extern f32 projection_state[];

extern void render_matrix_transform_point(s32 arg0, Vec3f* in, Vec3f* out);

s32 cull_test_bounding_sphere(CullTestBoundingSphereUnk* arg0) {
    Vec3f transformed;
    f32 depth;
    f32 radius;
    f32 x;
    f32 scale;

    render_matrix_transform_point(0, &arg0->pos, &transformed);
    transformed.z = -transformed.z;
    radius = arg0->radius;

    if (cull_sphere_own_range != 0) {
        if ((transformed.z + radius) <= cull_sphere_own_distances[1]) {
            return 1;
        }
        if ((transformed.z - radius) > cull_sphere_own_distances[0]) {
            return 1;
        }
    } else {
        if ((transformed.z + radius) <= view_frustum[1]) {
            return 1;
        }
        if ((transformed.z - radius) > view_frustum[0]) {
            return 1;
        }
    }

    depth = transformed.z + radius;
    x = transformed.x;
    scale = projection_state[0];

    if ((scale * (x - radius)) > (view_frustum[2] * depth)) {
        return 1;
    }
    if ((scale * (x + radius)) < (view_frustum[3] * depth)) {
        return 1;
    }

    scale = -projection_state[1];

    if ((scale * (-transformed.y - radius)) > (view_frustum[4] * depth)) {
        return 1;
    }

    return (scale * (-transformed.y + radius)) < (view_frustum[5] * depth);
}
