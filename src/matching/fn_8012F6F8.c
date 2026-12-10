extern unsigned char *ship_party_panel;

/* Sets party slot `index`'s hidden flag (payload +0x02 + index). */
void ship_party_slot_set_hidden(char index, unsigned char value) {
    unsigned char *inner = *(unsigned char **)(ship_party_panel + 0x24);

    inner[index + 2] = value;
}
