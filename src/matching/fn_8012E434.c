extern unsigned char *ship_battle_list;

/* Copies the six row icon ids to payload +0x2A..+0x2F of ship_battle_list. */
void ship_battle_list_copy_row_icons(unsigned char *arg0) {
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2A] = arg0[0];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2B] = arg0[1];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2C] = arg0[2];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2D] = arg0[3];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2E] = arg0[4];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x2F] = arg0[5];
}
