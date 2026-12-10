typedef unsigned short u16;
typedef unsigned char u8;

extern const float lbl_8034BEEC;
extern const float lbl_8034BEF0;
extern u8 angle_undefined_flags[];
extern double fn_802629B0(double x, double z);

int angle_yaw_of_xz(float x, float z)
{
    float angle;
    float scaled;

    if (lbl_8034BEEC == x && lbl_8034BEEC == z) {
        goto zero_angle;
    }

    angle = (float)fn_802629B0(x, z);
    scaled = lbl_8034BEF0 * angle;
    *(unsigned int *)(angle_undefined_flags + 4) = 0;
    return (u16)((int)scaled + 0x8000);

zero_angle:
    *(unsigned int *)(angle_undefined_flags + 4) = 1;
    return 0;
}
