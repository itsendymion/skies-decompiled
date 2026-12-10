extern int game_rand(void);

extern const float lbl_803488A8;
extern const float lbl_803488AC;
extern const float lbl_803488B0;

void battle_random_camera_angle(float* value) {
    *value = lbl_803488A8 * (float)(game_rand() % 6);

    if (lbl_803488AC == *value) {
        *value = lbl_803488B0;
    }
}
