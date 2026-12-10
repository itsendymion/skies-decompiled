extern int battle_two_pass_state[];

/* Enables the two-pass render mode (from battle_command_ext_chara_task, resource kind 157). */
void battle_two_pass_enable(void) {
    battle_two_pass_state[0] = 1;
}
