typedef int s32;
typedef unsigned char u8;

extern u8* ship_hit_cells;

u8* arena_allocate_tracked(s32 size);
void* memset(void* ptr, s32 value, unsigned int size);

/* Allocates and zeroes the 0x406-byte hit-collision cell buffer:
 * [0] presence, [1..3] cached cell, [4..5] per-side selectors,
 * then four kind bytes per cell of a 32x4x2 grid. */
void ship_hit_cells_allocate(void) {
    u8* state = arena_allocate_tracked(0x406);

    memset(state, 0, 0x406);
    ship_hit_cells = state;
}
