typedef signed int s32;

extern s32 battle_two_pass_state[];

/* Resets the two-pass render state block battle_two_pass_state: disabled, counter 0,
   draw flags 1/1, per-pass size pairs (8, 6), selector fields 4/5. */
void battle_two_pass_reset(void) {
    s32 *state = battle_two_pass_state;

    /* Enable flag and pass counter. */
    state[0] = 0;
    state[1] = 0;
    /* Per-pass values returned by battle_two_pass_fill_sizes. */
    state[2] = 1;
    state[3] = 1;
    /* Per-pass render-context words 7/8. */
    state[4] = 8;
    state[5] = 6;
    state[6] = 8;
    state[7] = 6;
    /* Selector fields: material_set_blend_override((4 << 11) | (5 << 8)). */
    state[8] = 4;
    state[9] = 5;
}
