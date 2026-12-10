extern void *matrix_stack_top;
extern void fn_80239108(const void *matrix, const void *input, void *output, unsigned int count);

void render_matrix_transform_points(const void *matrix, const void *input, void *output, unsigned int count)
{
    matrix = matrix != 0 ? matrix : matrix_stack_top;
    fn_80239108(matrix, input, output, count);
}
