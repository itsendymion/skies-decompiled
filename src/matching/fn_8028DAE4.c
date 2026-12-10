typedef signed int s32;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef float Point[3];
extern void geometry_bounds_of_eight_points(const Vec3 *, Vec3 *, Vec3 *);
extern s32 geometry_boxes_overlap_aligned(const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern s32 geometry_quads_intersect(const Vec3 *, const Vec3 *);
extern s32 geometry_quads_overlap_planes(const Vec3 *, const Vec3 *);
static inline void get_face(Vec3 *quad, const Point *points, const s32 *face)
{
    quad[0].x = points[face[0]][0];
    quad[0].y = points[face[0]][1];
    quad[0].z = points[face[0]][2];
    quad[1].x = points[face[1]][0];
    quad[1].y = points[face[1]][1];
    quad[1].z = points[face[1]][2];
    quad[2].x = points[face[2]][0];
    quad[2].y = points[face[2]][1];
    quad[2].z = points[face[2]][2];
    quad[3].x = points[face[3]][0];
    quad[3].y = points[face[3]][1];
    quad[3].z = points[face[3]][2];
}

s32 geometry_boxes_intersect(const Point *__restrict first, const Point *__restrict second)
{
    s32 i, j;
    s32 mask = 0;
    Vec3 minimumA, maximumA, minimumB, maximumB;
    geometry_bounds_of_eight_points((const Vec3 *)first, &minimumA, &maximumA);
    geometry_bounds_of_eight_points((const Vec3 *)second, &minimumB, &maximumB);
    if (geometry_boxes_overlap_aligned(&minimumA, &maximumA, &minimumB, &maximumB)) {
        s32 faces[6][4] = {
            {0,1,2,3}, {4,5,6,7}, {0,3,7,4},
            {2,1,5,6}, {0,4,5,1}, {3,2,6,7}
        };
        for (i = 0; i < 6; ++i) {
            Vec3 quadA[4];
            get_face(quadA, first, faces[i]);
            for (j = 0; j < 6; ++j) {
                Vec3 quadB[4];
                get_face(quadB, second, faces[j]);
                if (geometry_quads_intersect(quadA, quadB)) return 1;
                mask |= geometry_quads_overlap_planes(quadA, quadB);
                if (mask == 7) return 1;
            }
        }
        return 0;
    }
    return 0;
}
