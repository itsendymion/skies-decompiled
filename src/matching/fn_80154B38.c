extern void* ship_combo_queue;
extern void* arena_allocate_tracked(unsigned int size);
extern void* memset(void* destination, int value, unsigned int length);

/* Allocates and zeroes the 0x1D8-byte timed-entry queue state. */
void ship_timed_queue_allocate(void) {
    void* allocation = arena_allocate_tracked(0x1D8);
    ship_combo_queue = allocation;
    memset(allocation, 0, 0x1D8);
}
