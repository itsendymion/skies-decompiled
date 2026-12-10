extern unsigned char *ship_battle_list;

/* Sets the battle list's header-cursor flag (payload +0x32); ship_list_cursor_pair_draw
 * draws its cursor pair when it is 1. */
void ship_battle_list_set_header_cursor(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[0x32] = arg0;
}
