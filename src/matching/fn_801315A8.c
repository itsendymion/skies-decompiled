extern unsigned char *ship_choice_grid;

/* Copy four choice kinds into the grid panel payload +0xA9..+0xAC
   (-1 = no choice). */
void ship_choice_grid_copy_kinds(unsigned char *arg0) {
    (*(unsigned char **)(ship_choice_grid + 0x24))[0xA9] = arg0[0];
    (*(unsigned char **)(ship_choice_grid + 0x24))[0xAA] = arg0[1];
    (*(unsigned char **)(ship_choice_grid + 0x24))[0xAB] = arg0[2];
    (*(unsigned char **)(ship_choice_grid + 0x24))[0xAC] = arg0[3];
}
