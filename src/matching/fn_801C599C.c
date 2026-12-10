typedef float f32;

typedef struct Fn801C599CVector {
    f32 x;
    f32 y;
    f32 z;
} Fn801C599CVector;

extern const f32 lbl_8034BBE0;
extern f32 vector_length(Fn801C599CVector *value);

f32 points_distance_xz(const Fn801C599CVector *left,
                const Fn801C599CVector *right) {
    f32 result = lbl_8034BBE0;

    if (left != 0 && right != 0) {
        Fn801C599CVector difference;

        difference.x = left->x - right->x;
        difference.y = result;
        difference.z = left->z - right->z;
        result = vector_length(&difference);
    }

    return result;
}
