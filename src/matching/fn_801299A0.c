typedef float f32;

extern f32 lbl_8034A380;
extern f32 lbl_8034A3A4;
extern f32 ship_battle_clock;
extern f32 ship_battle_previous_clock;

/* Resets the weighted-state clock to 0.0f and the previous clock to -1.0f. */
void ship_weighted_clock_reset(void) {
    f32 value_0 = lbl_8034A380;
    f32 value_1 = lbl_8034A3A4;
    ship_battle_clock = value_0;
    ship_battle_previous_clock = value_1;
}
