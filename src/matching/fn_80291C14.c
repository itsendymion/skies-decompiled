typedef unsigned int u32;
extern const void *matrix_stack_top;
extern void fn_802391E8(const void *matrix, const void *input, void *output, u32 count);

void render_matrix_transform_directions(const void *matrix, const void *input, void *output, u32 count)
{
    fn_802391E8(matrix != 0 ? matrix : matrix_stack_top, input, output, count);
}
