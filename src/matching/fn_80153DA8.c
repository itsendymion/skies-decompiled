extern unsigned char *ship_hit_cells;

/* Returns side `arg0`'s selector byte from the hit-collision buffer. */
int ship_hit_cells_get_selector(int arg0) {
    return ship_hit_cells[arg0 + 4];
}
