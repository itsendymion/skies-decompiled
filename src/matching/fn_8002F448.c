typedef signed int s32;

extern s32 battle_two_pass_state[];

/* Advances the two-pass render counter (battle_two_pass_state[1]) while the mode is
   enabled (battle_two_pass_state[0]); called after battle_draw_fullscreen_fade's fade quad. */
void battle_two_pass_advance_counter(void) {
    s32 *state = battle_two_pass_state;

    if (state[0] != 0) {
        state[1]++;
    }
}
