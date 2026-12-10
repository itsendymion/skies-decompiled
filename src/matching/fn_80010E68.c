typedef signed short s16;
typedef signed char s8;
extern int game_rand(void);
extern const float lbl_803481A8, lbl_803481B0;

static inline s16 random_score(s16 amount, s16 divisor, s8 reduction) {
    s16 roll;
    int scaled;
    roll = (s16)(game_rand() % 100);
    if (roll >= 90) {
        scaled = 100;
    } else if (roll < 10) {
        scaled = 0;
    } else {
        if (divisor == 0) divisor = 1;
        scaled = (s16)((lbl_803481A8 - (float)reduction / lbl_803481B0) *
                       (float)(amount * roll) / (float)divisor);
    }
    return scaled;
}

int battle_roll_success_scaled(s16 amount, s16 divisor, s8 reduction, s8 threshold) {
    if (random_score(amount, divisor, reduction) < threshold) {
        return 0;
    }
    return 1;
}
