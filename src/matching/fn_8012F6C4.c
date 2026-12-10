extern unsigned char *ship_party_panel;

/* Sets party slot `index`'s value word (payload +0x14 + 4 * index), drawn
 * as a number by ship_party_slot_marker_draw. */
void ship_party_slot_set_value(char index, void *value) {
    unsigned char *inner = *(unsigned char **)(ship_party_panel + 0x24);

    inner += index << 2;
    *(void **)(inner + 0x14) = value;
}
