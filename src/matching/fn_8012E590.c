extern unsigned char *ship_battle_list;

/* Sets the battle list's selected tab (payload +0x06), which positions the
 * header cursor. */
void ship_battle_list_set_selected_tab(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[6] = arg0;
}
