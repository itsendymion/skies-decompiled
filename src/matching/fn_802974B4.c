extern void* matrix_stack_top;
extern void* memcpy(void* destination, const void* source, unsigned int length);

void render_replace_current_matrix(const void* source) {
    memcpy(matrix_stack_top, source, 0x30);
}
