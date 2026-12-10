typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

s32 geometry_boxes_overlap_aligned(
    const Vec3 *minimumA, const Vec3 *maximumA,
    const Vec3 *minimumB, const Vec3 *maximumB)
{
    if (maximumA->x < minimumB->x) {
        return 0;
    }
    if (minimumA->x > maximumB->x) {
        return 0;
    }
    if (maximumA->y < minimumB->y) {
        return 0;
    }
    if (minimumA->y > maximumB->y) {
        return 0;
    }
    if (maximumA->z < minimumB->z) {
        return 0;
    }
    return !(minimumA->z > maximumB->z);
}
