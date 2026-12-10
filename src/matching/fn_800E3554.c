extern int minimap_slots[];
extern short ship_map_shown;
extern int minimap_dirty;
extern int minimap_registered_count;

/* Zeroes the 10-word block minimap_slots and the globals ship_map_shown,
   minimap_dirty and minimap_registered_count; called from route initialisation
   (field_mode_setup). */
void field_owner_table_reset(void) {
    int *cursor = minimap_slots;

    cursor[0] = 0;
    cursor[1] = 0;
    cursor[2] = 0;
    cursor[3] = 0;
    cursor[4] = 0;
    cursor[5] = 0;
    cursor[6] = 0;
    cursor[7] = 0;
    cursor[8] = 0;
    ship_map_shown = 0;
    minimap_dirty = 0;
    minimap_registered_count = 0;
    cursor[9] = 0;
}
