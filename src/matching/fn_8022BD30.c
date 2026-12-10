typedef struct Fn8022BD30Vector {
    float x;
    float y;
    float z;
} Fn8022BD30Vector;

extern float lbl_8034C6D4;
extern double fn_802629B0(double first, double second);

int camera_yaw_between_points(Fn8022BD30Vector *first, Fn8022BD30Vector *second) {
    return (int)(lbl_8034C6D4 *
                 (float)fn_802629B0(first->z - second->z,
                                    first->x - second->x));
}
