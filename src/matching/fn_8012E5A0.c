extern unsigned char *ship_battle_list;

/* Sets the battle list's sprite bitmask (payload halfword +0x04). */
void ship_battle_list_set_sprite_mask(int arg0) {
    unsigned short *inner = *(unsigned short **)(ship_battle_list + 0x24);
    inner[2] = arg0;
}
