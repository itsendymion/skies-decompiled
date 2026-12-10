extern unsigned char live_camera[];
extern void render_matrix_rotate_zyx(int first, int second, int third, int fourth);

/* X-axis billboard: add the camera x angle (+0x1C) to the x rotation, then
 * rotate the matrix with render_matrix_rotate_zyx(matrix, x, y, z). */
void camera_face_matrix_x(int first, int second, int third, int fourth) {
    second = *(int*)(live_camera + 0x1C) + second;
    render_matrix_rotate_zyx(first, second, third, fourth);
}
