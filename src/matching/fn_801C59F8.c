typedef float f32;

typedef struct PointsDistanceVector {
    f32 x;
    f32 y;
    f32 z;
} PointsDistanceVector;

extern const f32 lbl_8034BBE0;
extern f32 vector_length(PointsDistanceVector *value);

f32 points_distance(const PointsDistanceVector *left,
                const PointsDistanceVector *right) {
    f32 result = lbl_8034BBE0;

    if (left != 0 && right != 0) {
        PointsDistanceVector difference;

        difference.x = left->x - right->x;
        difference.y = left->y - right->y;
        difference.z = left->z - right->z;
        result = vector_length(&difference);
    }

    return result;
}
