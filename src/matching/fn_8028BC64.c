typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

extern s32 geometry_triangles_overlap_2d(const Vec2 *first, const Vec2 *second);

/* Tests two quads (four Vec3 corners each) for overlap in the three axis planes:
   bit 4 = xy, bit 2 = xz, bit 1 = yz, each through the 2D quad test geometry_triangles_overlap_2d. */
u32 geometry_quads_overlap_planes(const Vec3 *__restrict first, const Vec3 *__restrict second) {
    Vec2 first_plane[4];
    Vec2 second_plane[4];
    u32 result = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        first_plane[i].x = first[i].x;
        first_plane[i].y = first[i].y;
        second_plane[i].x = second[i].x;
        second_plane[i].y = second[i].y;
    }
    if (geometry_triangles_overlap_2d(first_plane, second_plane) != 0) {
        result |= 4;
    }

    for (i = 0; i < 4; i++) {
        first_plane[i].x = first[i].x;
        first_plane[i].y = first[i].z;
        second_plane[i].x = second[i].x;
        second_plane[i].y = second[i].z;
    }
    if (geometry_triangles_overlap_2d(first_plane, second_plane) != 0) {
        result |= 2;
    }

    for (i = 0; i < 4; i++) {
        first_plane[i].x = first[i].y;
        first_plane[i].y = first[i].z;
        second_plane[i].x = second[i].y;
        second_plane[i].y = second[i].z;
    }
    if (geometry_triangles_overlap_2d(first_plane, second_plane) != 0) {
        result |= 1;
    }
    return result;
}
