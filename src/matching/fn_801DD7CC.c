typedef signed int s32;

extern s32 matrix_stack_depth;

/*
 * Empties the 0x40-byte record stack matrix_stack_entries (depth word).
 * Called by the system state reset game_reset_every_system.
 */
void matrix_stack_empty(void) {
    matrix_stack_depth = 0;
}
