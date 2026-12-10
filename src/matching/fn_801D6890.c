extern void* sprite_ring;
extern void arena_free_list2(void* object);

/* Frees the ring buffer sprite_ring and clears the pointer. */
void sprite_ring_free(void) {
    if (sprite_ring != 0) {
        arena_free_list2(sprite_ring);
        sprite_ring = 0;
    }
}
