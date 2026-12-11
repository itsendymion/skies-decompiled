typedef struct CameraPitchBetweenPointsVector {
    float x;
    float y;
    float z;
} CameraPitchBetweenPointsVector;

extern float lbl_8034C6D4;
extern double fn_802629B0(double first, double second);

int camera_pitch_between_points(CameraPitchBetweenPointsVector *first, CameraPitchBetweenPointsVector *second) {
    return (int)(lbl_8034C6D4 *
                 (float)fn_802629B0(first->y - second->y,
                                    first->z - second->z));
}
