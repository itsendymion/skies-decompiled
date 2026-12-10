extern unsigned char *ship_battle_list;

/* Requests shutdown of the ship_battle_list battle list task (state 2). */
void ship_battle_list_request_shutdown(void) {
    ship_battle_list[0x19] = 2;
}
