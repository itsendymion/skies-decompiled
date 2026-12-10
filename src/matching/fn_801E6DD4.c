typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801E6DD4Rotation {
    s32 x;
    s32 y;
    s32 z;
} Fn801E6DD4Rotation;

typedef struct Fn801E6DD4Selector {
    s16 value;
} Fn801E6DD4Selector;

extern void render_matrix_rotate_yxz(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_all(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_x(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_y(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_face_matrix_z(s32 matrix, s32 x, s32 y, s32 z);
extern void camera_rotate_matrix_with_angles(s32 matrix, s32 x, s32 y, s32 z);

void matrix_rotate_by_object_mode(s32 matrix, void *state) {
    Fn801E6DD4Rotation *rotation_044;
    Fn801E6DD4Rotation *rotation_0C0;
    Fn801E6DD4Selector *selector;

    rotation_044 = (Fn801E6DD4Rotation *)((u8 *)state + 0x44);
    rotation_0C0 = (Fn801E6DD4Rotation *)((u8 *)state + 0xC0);
    selector = (Fn801E6DD4Selector *)((u8 *)state + 0x16E);

    switch (selector->value) {
    case 0:
        render_matrix_rotate_yxz(matrix, rotation_0C0->x, rotation_0C0->y, rotation_0C0->z);
        break;
    case 1:
        camera_face_matrix_all(matrix, -rotation_044->x, -rotation_044->y, -rotation_044->z);
        break;
    case 2:
        camera_face_matrix_x(matrix, -rotation_044->x, rotation_0C0->y, rotation_0C0->z);
        break;
    case 3:
        camera_face_matrix_y(matrix, rotation_0C0->x, -rotation_044->y, rotation_0C0->z);
        break;
    case 4:
        camera_face_matrix_z(matrix, rotation_0C0->x, rotation_0C0->y, -rotation_044->z);
        break;
    case 5:
        camera_rotate_matrix_with_angles(matrix, -rotation_044->x, -rotation_044->y, rotation_0C0->z);
        break;
    }
}
