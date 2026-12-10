typedef struct Fn8022BD80Vector {
    float x;
    float y;
    float z;
} Fn8022BD80Vector;

extern float lbl_8034C6D4;
extern double fn_802629B0(double first, double second);

int camera_pitch_between_points(Fn8022BD80Vector *first, Fn8022BD80Vector *second) {
    return (int)(lbl_8034C6D4 *
                 (float)fn_802629B0(first->y - second->y,
                                    first->z - second->z));
}
