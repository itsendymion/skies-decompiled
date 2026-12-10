extern unsigned char *ship_battle_list;

/* Sets the battle list's flag_31 (payload +0x31); ship_battle_list_draw_commands draws
 * sprites 12-14 when it is 1. */
void ship_battle_list_set_flag_31(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[0x31] = arg0;
}
