typedef signed int s32;

/*
 * Hexagonal cell numbering: cell 0 is the centre and ring r (r >= 1) holds cells
 * ring_first(r) .. ring_last(r), 6r cells numbered around the ring.
 */
static inline s32 fn_800AE4E0_ring_first(s32 ring)
{
    s32 i;
    s32 sum;

    if (ring == 0) {
        return 0;
    }
    sum = 1;
    for (i = 1; i < ring; i++) {
        sum += i * 6;
    }
    return sum;
}

static inline s32 fn_800AE4E0_ring_last(s32 ring)
{
    s32 i;
    s32 sum;

    if (ring == 0) {
        return 0;
    }
    sum = 0;
    for (i = 1; i <= ring; i++) {
        sum += i * 6;
    }
    return sum;
}

static inline s32 fn_800AE4E0_ring_next(s32 cell, s32 ring)
{
    return (cell == fn_800AE4E0_ring_last(ring)) ? fn_800AE4E0_ring_first(ring) : cell + 1;
}

static inline s32 fn_800AE4E0_ring_prev(s32 cell, s32 ring)
{
    return (cell == fn_800AE4E0_ring_first(ring)) ? fn_800AE4E0_ring_last(ring) : cell - 1;
}

/*
 * Writes the six neighbours of hex cell `cell` to neighbors[0..5] (a copy of storm_hex_cell_number in the radial_mesh_spread_task unit). Cell 0 yields 1..6. Otherwise the cell's ring
 * and its index along the ring select the inner-ring and outer-ring cells at the same angular position. A cell
 * on a corner of its ring (index * 6 divisible by the ring size) has one inner neighbour, its two ring neighbours
 * and three outer neighbours; an edge cell has two inner, two ring and two outer neighbours.
 */
void hex_cell_number(s32 cell, s32 *neighbors)
{
    s32 ring;
    s32 rest;
    s32 step;
    s32 index;
    s32 count;

    if (cell == 0) {
        neighbors[0] = 1;
        neighbors[1] = 2;
        neighbors[2] = 3;
        neighbors[3] = 4;
        neighbors[4] = 5;
        neighbors[5] = 6;
        return;
    }

    ring = 0;
    rest = cell;
    step = 6;
    while (rest > 0) {
        rest -= step;
        ring++;
        step += 6;
    }
    index = cell - fn_800AE4E0_ring_first(ring);
    count = ring * 6;
    if ((index * 6) % count != 0) {
        neighbors[0] = (index * ((ring - 1) * 6)) / count + fn_800AE4E0_ring_first(ring - 1);
        neighbors[1] = fn_800AE4E0_ring_next(neighbors[0], ring - 1);
        neighbors[2] = fn_800AE4E0_ring_next(cell, ring);
        neighbors[3] = fn_800AE4E0_ring_prev(cell, ring);
        neighbors[4] = (index * ((ring + 1) * 6)) / count + fn_800AE4E0_ring_first(ring + 1);
        neighbors[5] = fn_800AE4E0_ring_next(neighbors[4], ring + 1);
    } else {
        neighbors[0] = (index * ((ring - 1) * 6)) / count + fn_800AE4E0_ring_first(ring - 1);
        neighbors[1] = fn_800AE4E0_ring_next(cell, ring);
        neighbors[2] = fn_800AE4E0_ring_prev(cell, ring);
        neighbors[3] = (index * ((ring + 1) * 6)) / count + fn_800AE4E0_ring_first(ring + 1);
        neighbors[4] = fn_800AE4E0_ring_next(neighbors[3], ring + 1);
        neighbors[5] = fn_800AE4E0_ring_prev(neighbors[3], ring + 1);
    }
}
