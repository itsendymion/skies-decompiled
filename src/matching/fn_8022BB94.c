extern unsigned char live_camera[];
extern void render_matrix_rotate_zyx(int first, int second, int third, int fourth);

/* Z-axis billboard: add the camera z angle (+0x34) to the z rotation, then
 * rotate the matrix with render_matrix_rotate_zyx(matrix, x, y, z). */
void camera_face_matrix_z(int first, int second, int third, int fourth) {
    fourth = *(int*)(live_camera + 0x34) + fourth;
    render_matrix_rotate_zyx(first, second, third, fourth);
}
