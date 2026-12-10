typedef float f32;

extern f32 lbl_8034A380;
extern f32 ship_battle_clock_rate;

/* Pauses the weighted-state clock: step ship_battle_clock_rate = 0.0f. */
void ship_weighted_clock_pause(void) {
    ship_battle_clock_rate = lbl_8034A380;
}
