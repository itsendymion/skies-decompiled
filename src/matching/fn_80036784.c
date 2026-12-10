/* Empty `+0x24` hook of command 0x30007 "DAMAGE SET" in effect_commands_group3;
   the known table readers only use the `+0x28` handler. */
void battle_command_damage_set_hook(void) {
}
