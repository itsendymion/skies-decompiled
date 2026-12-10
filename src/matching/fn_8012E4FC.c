extern unsigned char *ship_battle_list;

/* Copies the six row entry words to payload +0x0C..+0x20 of ship_battle_list;
 * null entries are not drawn. */
void ship_battle_list_copy_row_entries(int *arg0) {
    (*(int **)(ship_battle_list + 0x24))[3] = arg0[0];
    (*(int **)(ship_battle_list + 0x24))[4] = arg0[1];
    (*(int **)(ship_battle_list + 0x24))[5] = arg0[2];
    (*(int **)(ship_battle_list + 0x24))[6] = arg0[3];
    (*(int **)(ship_battle_list + 0x24))[7] = arg0[4];
    (*(int **)(ship_battle_list + 0x24))[8] = arg0[5];
}
