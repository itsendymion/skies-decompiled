extern void ship_weighted_clock_pause(void);

void ship_clock_pause(void) {
    ship_weighted_clock_pause();
}
