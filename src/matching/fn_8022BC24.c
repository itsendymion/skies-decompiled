extern unsigned char live_camera[];
extern void render_matrix_rotate_yxz(int first, int second, int third, int fourth);

void camera_face_matrix_all(int first, int second, int third, int fourth) {
    second = *(int*)(live_camera + 0x1C) + second;
    third = *(int*)(live_camera + 0x20) + third;
    fourth = *(int*)(live_camera + 0x34) + fourth;
    render_matrix_rotate_yxz(first, second, third, fourth);
}
