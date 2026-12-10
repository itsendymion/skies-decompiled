typedef signed short s16;
typedef signed int s32;

extern void render_matrix_rotate_yxz(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_all(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_x(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_y(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_z(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_rotate_matrix_with_angles(s32 matrix, s32 x, s32 y, s32 z);

void matrix_rotate_by_mode_masked(s32 matrix, s16 selector, s32 x, s32 y, s32 z) {
    switch (selector) {
    case 0:
        render_matrix_rotate_yxz(matrix, x, y, z);
        break;
    case 1:
        x = 0;
        y = 0;
        z = 0;
        camera_face_matrix_all(matrix, x, y, z);
        break;
    case 2:
        x = 0;
        camera_face_matrix_x(matrix, x, y, z);
        break;
    case 3:
        y = 0;
        camera_face_matrix_y(matrix, x, y, z);
        break;
    case 4:
        z = 0;
        camera_face_matrix_z(matrix, x, y, z);
        break;
    case 5:
        x = 0;
        y = 0;
        camera_rotate_matrix_with_angles(matrix, x, y, z);
        break;
    }
}
