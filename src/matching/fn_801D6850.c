typedef unsigned long size_t;

extern void *sprite_ring;
extern int sprite_ring_index;

extern void *arena_allocate_list2(size_t size);

void sprite_ring_allocate(void) {
    if (sprite_ring == 0) {
        sprite_ring = arena_allocate_list2(0xFA00);
    }
    sprite_ring_index = -1;
}
