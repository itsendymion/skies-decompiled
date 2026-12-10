typedef struct MatrixSource {
    unsigned char pad0[0xC];
    float x;
    unsigned char pad1[0xC];
    float y;
    unsigned char pad2[0xC];
    float z;
} MatrixSource;

extern MatrixSource* matrix_stack_top;

void render_matrix_get_translation(MatrixSource* source, float* output) {
    source = source != 0 ? source : matrix_stack_top;
    output[0] = source->x;
    output[1] = source->y;
    output[2] = source->z;
}
