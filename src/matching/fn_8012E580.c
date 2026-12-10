extern unsigned char *ship_battle_list;

/* Sets the battle list's flag_07 (payload +0x07); 1 suppresses sprites 12-14. */
void ship_battle_list_set_flag_07(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[7] = arg0;
}
