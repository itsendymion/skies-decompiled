extern unsigned char *ship_battle_list;

/* Sets the battle list's highlighted row (payload +0x09, -1 = none). */
void ship_battle_list_set_highlighted_row(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[9] = arg0;
}
