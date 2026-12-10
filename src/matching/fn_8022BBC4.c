extern unsigned char live_camera[];
extern void render_matrix_rotate_zyx(int first, int second, int third, int fourth);

/* Y-axis billboard: add the camera y angle (+0x20) to the y rotation, then
 * rotate the matrix with render_matrix_rotate_zyx(matrix, x, y, z). */
void camera_face_matrix_y(int first, int second, int third, int fourth) {
    third = *(int*)(live_camera + 0x20) + third;
    render_matrix_rotate_zyx(first, second, third, fourth);
}
