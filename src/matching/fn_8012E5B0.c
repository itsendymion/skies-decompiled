extern unsigned char *ship_battle_list;

/* Sets the battle list's kind (payload +0x02). */
void ship_battle_list_set_kind(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[2] = arg0;
}
