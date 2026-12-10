extern void fade_reset_to_black(void);

/*
 * Restarts the fade system (fade_reset_to_black: full black, new fade task).
 */
void fade_restart(void) {
    fade_reset_to_black();
}
