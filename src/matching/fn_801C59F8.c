typedef float f32;

typedef struct Fn801C59F8Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn801C59F8Vector;

extern const f32 lbl_8034BBE0;
extern f32 vector_length(Fn801C59F8Vector *value);

f32 points_distance(const Fn801C59F8Vector *left,
                const Fn801C59F8Vector *right) {
    f32 result = lbl_8034BBE0;

    if (left != 0 && right != 0) {
        Fn801C59F8Vector difference;

        difference.x = left->x - right->x;
        difference.y = left->y - right->y;
        difference.z = left->z - right->z;
        result = vector_length(&difference);
    }

    return result;
}
