typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldPuzzleTargetPathStepObject {
    u8 pad_000[0x20];
    f32 x_020;
    f32 y_024;
    f32 z_028;
    u8 pad_02C[0x200];
    u16 frame_22C;
    u16 point_22E;
} FieldPuzzleTargetPathStepObject;

extern f32 cube_path_point[3];

void field_puzzle_target_path_step(FieldPuzzleTargetPathStepObject *object, s32 steps)
{
    f32 points[7][3] = {
        {1.0f, -1.0f, -1.0f}, {1.0f, 0.0f, -1.0f}, {1.0f, 1.0f, -1.0f},
        {-1.0f, 1.0f, -1.0f}, {-1.0f, -1.0f, 1.0f}, {-1.0f, -1.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
    };
    s32 next[7] = {1, 2, 3, 4, 5, 6, 0};
    f32 delta[3];
    s32 i;

    object->x_020 = cube_path_point[0];
    object->y_024 = cube_path_point[1];
    object->z_028 = cube_path_point[2];

    for (i = 0; i < 3; i++) {
        delta[i] = (points[next[object->point_22E]][i] - points[object->point_22E][i]) /
                   (f32)(steps * 30 + 30);
        cube_path_point[i] += delta[i];
        if (points[next[object->point_22E]][i] >= 0.0) {
            if (cube_path_point[i] >= points[next[object->point_22E]][i]) {
                cube_path_point[i] = points[next[object->point_22E]][i];
            }
        } else {
            if (cube_path_point[i] <= points[next[object->point_22E]][i]) {
                cube_path_point[i] = points[next[object->point_22E]][i];
            }
        }
    }

    object->frame_22C++;
    if (object->frame_22C > steps * 30 + 29) {
        object->frame_22C = 0;
        object->point_22E++;
        if (object->point_22E > 6) {
            object->point_22E = 0;
        }
    }
}
