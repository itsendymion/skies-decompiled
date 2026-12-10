typedef unsigned int size_t;

extern void *arena_allocate_counted_flagged_list0(int heap, int size);
extern void *memset(void *dest, int value, size_t count);

/*
 * Allocates and zeroes a 0x54-byte emitter state from heap 1.
 */
void *ship_emitter_allocate(void) {
    void *state = arena_allocate_counted_flagged_list0(1, 0x54);

    memset(state, 0, 0x54);
    return state;
}
