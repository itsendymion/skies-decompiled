extern void *matrix_stack_top;
extern void fn_802390B4(const void *matrix, const void *input, void *output);

void render_matrix_transform_point(const void *matrix, const void *input, void *output)
{
    matrix = matrix != 0 ? matrix : matrix_stack_top;
    fn_802390B4(matrix, input, output);
}
