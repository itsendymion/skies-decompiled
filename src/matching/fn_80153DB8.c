extern unsigned char *ship_hit_cells;

/* Writes side `arg0`'s selector byte in the hit-collision buffer. */
void ship_hit_cells_set_selector(int arg0, int arg1) {
    ship_hit_cells[arg0 + 4] = arg1;
}
