extern unsigned char *ship_party_panel;

/* Sets party slot `index`'s category (payload +0x0A + index, -1 = none). */
void ship_party_slot_set_category(char index, unsigned char value) {
    unsigned char *inner = *(unsigned char **)(ship_party_panel + 0x24);

    inner[index + 0xA] = value;
}
