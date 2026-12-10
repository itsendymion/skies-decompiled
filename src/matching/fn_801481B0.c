extern void ship_weighted_clock_run(void);

/* Script command (script_op_ship_clock_resume): resets ship_battle_clock_rate to 1.0 via ship_weighted_clock_run. */
void ship_clock_resume(void) {
    ship_weighted_clock_run();
}
