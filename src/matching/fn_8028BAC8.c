extern void render_matrix_set_identity(int value);

void render_camera_clear_view_slot(void) {
    render_matrix_set_identity(0);
}
