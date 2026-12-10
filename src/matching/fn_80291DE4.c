extern void fn_80239488(const void *first, const void *second, void *output);
extern float fn_80239424(const void *vector);

void vector_cross_product(const void *first, const void *second, void *output)
{
    fn_80239488(first, second, output);
    fn_80239424(output);
}
