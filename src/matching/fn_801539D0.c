extern unsigned char *ship_hit_cells;
extern void arena_free_list0_clone(void *handle);

/* Frees the hit-collision cell buffer and clears its pointer. */
void ship_hit_cells_free(void) {
    if (ship_hit_cells != 0) {
        arena_free_list0_clone(ship_hit_cells);
        ship_hit_cells = 0;
    }
}
