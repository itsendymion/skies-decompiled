extern unsigned char battle_camera_globals[];
extern float lbl_803481B8;

void battle_camera_shake_set_angles(float *value)
{
    if (value[0] != lbl_803481B8) {
        *(float *)(battle_camera_globals + 0x7C) = value[0];
    }
    if (value[1] != lbl_803481B8) {
        *(float *)(battle_camera_globals + 0x80) = value[1];
    }
    if (value[2] != lbl_803481B8) {
        *(float *)(battle_camera_globals + 0x84) = value[2];
    }
}
