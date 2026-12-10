extern void *ship_camera_step_codes;
extern void *ship_camera_block;
extern void *ship_camera_manager;
extern void *ship_camera_selection;
extern void *ship_camera_table_entries;
extern void *ship_auto_camera_table;
extern void *ship_camera_slots;

extern void arena_free_list0_clone(void *);

/* Frees the seven blocks allocated by ship_camera_blocks_allocate/fn_80150DAC (segment end).
 * The globals are not cleared afterwards. */
void ship_camera_blocks_free(void) {
    void *last;

    arena_free_list0_clone(ship_camera_block);
    arena_free_list0_clone(ship_camera_manager);
    arena_free_list0_clone(ship_camera_selection);

    /* retail loads ship_camera_table_entries before the ship_camera_step_codes call */
    last = ship_camera_table_entries;
    arena_free_list0_clone(ship_camera_step_codes);
    arena_free_list0_clone(last);
    arena_free_list0_clone(ship_auto_camera_table);
    arena_free_list0_clone(ship_camera_slots);
}
