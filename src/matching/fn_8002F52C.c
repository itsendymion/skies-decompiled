extern void *battle_two_pass_state[];

/* Returns the two-pass render enable flag battle_two_pass_state[0]. */
void *battle_two_pass_enabled(void) {
    return battle_two_pass_state[0];
}
