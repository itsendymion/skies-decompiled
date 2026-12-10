extern void *matrix_stack_top;
extern void *memcpy(void *destination, const void *source, unsigned int length);

void render_copy_current_matrix_out(void *destination) {
    memcpy(destination, matrix_stack_top, 0x30);
}
