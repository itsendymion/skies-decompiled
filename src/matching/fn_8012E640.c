extern unsigned char *ship_battle_list;

void ship_battle_list_load_resources(void);
void ship_battle_list_draw_commands(void);
void ship_battle_list_draw_rows(void);
void ship_list_cursor_pair_draw(void);

/* Battle list task callback: init loads resources and payload defaults
 * (ship_battle_list_load_resources); state 1 draws the sprites, rows and header cursor while
 * the list is not hidden; state 2 -> 0xFF -> finished flag 0x40. */
void ship_battle_list_task(unsigned char *arg0) {
    int state = arg0[0x19];

    switch (state) {
    case 0:
    case 0xfe:
        ship_battle_list_load_resources();
        arg0[0x19] = 1;
        break;
    case 1:
        /* Payload byte 0: hidden flag. */
        if (*(signed char *)(*(unsigned char **)(ship_battle_list + 0x24)) == 0) {
            ship_battle_list_draw_commands();
            ship_battle_list_draw_rows();
            ship_list_cursor_pair_draw();
        }
        break;
    case 2:
        arg0[0x19] = 0xff;
        break;
    case 0xff:
        arg0[0x18] |= 0x40;
        break;
    }
}
