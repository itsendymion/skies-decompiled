/* Empty `+0x24` hook of command 0x30050 "SET PAUSE EX" in effect_commands_group3;
   the known table readers only use the `+0x28` handler. */
void battle_command_set_pause_ex_hook(void) {
}
