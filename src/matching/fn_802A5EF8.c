typedef unsigned int u32;

extern const void *matrix_stack_top;
extern void fn_80239108(const void *matrix, const void *input, void *output, u32 count);

void vertex_transform_packed_points(u32 count, void *output, const void *input)
{
    fn_80239108(matrix_stack_top, input, output, count);
}
