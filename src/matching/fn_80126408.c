typedef float Matrix4x4[4][4];

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void ship_context_apply_position_rotation(Matrix4x4 matrix, void *transform);
extern void ship_record_build_transform(void *destination, Matrix4x4 matrix);

void matrix_transform_copy_to_object(void *transform, void *destination) {
    Matrix4x4 matrix;

    render_matrix_set_identity(matrix);
    ship_context_apply_position_rotation(matrix, transform);
    ship_record_build_transform(destination, matrix);
}
