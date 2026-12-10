extern unsigned char *ship_battle_list;

/* Sets the battle list's row-enable bitmask (payload +0x30); ship_battle_list_draw_rows
 * tints enabled rows bright. */
void ship_battle_list_set_row_mask(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[0x30] = arg0;
}
