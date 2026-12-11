typedef float f32;

typedef struct PointsDistanceXzVector {
    f32 x;
    f32 y;
    f32 z;
} PointsDistanceXzVector;

extern const f32 lbl_8034BBE0;
extern f32 vector_length(PointsDistanceXzVector *value);

f32 points_distance_xz(const PointsDistanceXzVector *left,
                const PointsDistanceXzVector *right) {
    f32 result = lbl_8034BBE0;

    if (left != 0 && right != 0) {
        PointsDistanceXzVector difference;

        difference.x = left->x - right->x;
        difference.y = result;
        difference.z = left->z - right->z;
        result = vector_length(&difference);
    }

    return result;
}
