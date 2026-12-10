typedef signed short s16;

extern int game_rand(void);
extern float lbl_80348188;

/* Randomised threshold check: a d100 roll (>= 90 -> 100, < 10 -> 0) scales
   arg0 * arg2 / 10 / arg1. Returns 1 when the result exceeds arg3. */
int battle_randomised_threshold_check(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 threshold;
    int scaled;

    threshold = arg3;
    arg3 = (s16)(game_rand() % 100);
    if (arg3 >= 90) {
        arg3 = 100;
    }
    if (arg3 < 10) {
        arg3 = 0;
    }

    /* Guards the division. */
    if (arg1 == 0) {
        arg1 = 1;
    }

    scaled = (s16)(((float)arg2 / lbl_80348188) * (float)(arg0 * arg3) / (float)arg1);
    if (scaled > threshold) {
        return 1;
    }
    return 0;
}
