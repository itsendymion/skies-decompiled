typedef float f32;

extern f32 lbl_8034A398;
extern f32 ship_battle_clock_rate;

/* Runs the weighted-state clock: step ship_battle_clock_rate = 1.0f. */
void ship_weighted_clock_run(void) {
    ship_battle_clock_rate = lbl_8034A398;
}
