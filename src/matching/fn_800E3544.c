extern short ship_map_shown;
extern int minimap_dirty;

/* Clears ship_map_shown and the dirty flag minimap_dirty (set by minimap_destination_set);
   part of the field teardown field_mode_teardown. */
void minimap_clear_dirty_flags(void) {
    ship_map_shown = 0;
    minimap_dirty = 0;
}
