typedef unsigned int u32;
extern u32 render_matrix_depth;
extern u32 render_matrix_capacity;
extern u32 matrix_stack_base;
extern u32 matrix_stack_top;
extern unsigned char identity_matrix[];
extern void fn_80238B2C(void *src, void *dst);
void render_matrix_stack_setup(u32 base, u32 capacity) {
    u32 aligned = (base + 0x1F) & ~0x1F;
    matrix_stack_top = aligned;
    matrix_stack_base = aligned;
    render_matrix_capacity = capacity;
    render_matrix_depth = 1;
    fn_80238B2C(identity_matrix, (void *)aligned);
}
