extern unsigned char *ship_battle_list;

/* Sets the battle list's hidden flag (payload +0x00) when the task exists. */
void ship_battle_list_set_hidden(int arg0) {
    unsigned char *outer = ship_battle_list;
    if (outer != 0) {
        unsigned char *inner = *(unsigned char **)(outer + 0x24);
        inner[0] = arg0;
    }
}
