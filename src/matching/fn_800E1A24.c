extern int minimap_registered_count;
extern int minimap_hidden;
extern void *pad_record_table[];

typedef struct ControllerRow {
    char pad0[0x8];
    unsigned int flags_8;
} ControllerRow;

/* Called from the field runtime machine's state 8: when enabled
   (minimap_registered_count), inverts minimap_hidden on pad 0's 0x1000 press bit
   (START in the Dolphin PAD layout). */
void minimap_toggle_on_start(void) {
    ControllerRow *row;

    if (minimap_registered_count == 0) {
        return;
    }

    /* Pad record 0; +0x08 holds the pressed-button bits. */
    row = pad_record_table[0];
    if ((row->flags_8 & 0x1000) == 0) {
        return;
    }

    minimap_hidden = ~minimap_hidden;
}
