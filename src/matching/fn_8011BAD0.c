extern int fade_wipe_node;
extern int fade_wipe_drawing;

/* Boot-time clear of the fade-wipe renderer state (active task pointer and
   active flag); called from game_boot. */
void fade_wipe_clear_globals(void) {
    fade_wipe_node = 0;
    fade_wipe_drawing = 0;
}
