extern unsigned char *ship_party_panel;

/* Sets party slot `index`'s label text pointer (payload +0x34 + 4 * index). */
void ship_party_slot_set_label(char index, void *value) {
    unsigned char *inner = *(unsigned char **)(ship_party_panel + 0x24);

    inner += index << 2;
    *(void **)(inner + 0x34) = value;
}
