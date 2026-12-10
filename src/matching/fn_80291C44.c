extern void render_copy_current_matrix_out(void *destination);

/* Copies the current matrix-stack entry into `destination`. */
void render_matrix_copy_current_out(void *destination) {
    render_copy_current_matrix_out(destination);
}
