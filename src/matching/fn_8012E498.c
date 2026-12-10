extern unsigned char *ship_battle_list;

/* Copies the six row values to payload +0x24..+0x29 of ship_battle_list
 * (-2 prints a placeholder string, otherwise a number). */
void ship_battle_list_copy_row_values(unsigned char *arg0) {
    (*(unsigned char **)(ship_battle_list + 0x24))[0x24] = arg0[0];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x25] = arg0[1];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x26] = arg0[2];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x27] = arg0[3];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x28] = arg0[4];
    (*(unsigned char **)(ship_battle_list + 0x24))[0x29] = arg0[5];
}
