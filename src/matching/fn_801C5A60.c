typedef float f32;

typedef struct MatrixTransformPointCheckedVector {
    f32 x;
    f32 y;
    f32 z;
} MatrixTransformPointCheckedVector;

extern void render_matrix_transform_point(void *object, MatrixTransformPointCheckedVector *value,
                        void *context);

void matrix_transform_point_checked(void *object, const MatrixTransformPointCheckedVector *value, void *context) {
    MatrixTransformPointCheckedVector copy;

    if (object != 0 && value != 0 && context != 0) {
        copy.x = value->x;
        copy.y = value->y;
        copy.z = value->z;
        render_matrix_transform_point(object, &copy, context);
    }
}
