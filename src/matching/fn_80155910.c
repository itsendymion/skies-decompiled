extern void* ship_associations;
extern void* arena_allocate_tracked(unsigned int size);
extern void* memset(void* destination, int value, unsigned int length);

/* Allocates and zeroes the 32-record (0x280-byte) association array. */
void ship_association_array_allocate(void) {
    void* allocation = arena_allocate_tracked(0x280);
    ship_associations = allocation;
    memset(allocation, 0, 0x280);
}
