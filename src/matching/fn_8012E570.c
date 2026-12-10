extern unsigned char *ship_battle_list;

/* Sets battle list payload byte +0x08 (no accepted reader found). */
void ship_battle_list_set_byte_08(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_battle_list + 0x24);
    inner[8] = arg0;
}
