extern unsigned int sprite_ring_index;
extern unsigned char* sprite_ring;

/*
 * Returns the next 0x20-byte record of the 2000-entry ring at
 * sprite_ring (index pre-incremented, wraps after 0x7CF).
 */
void* sprite_ring_next_record(void) {
    sprite_ring_index++;
    if (sprite_ring_index > 0x7CF) {
        sprite_ring_index = 0;
    }
    return sprite_ring + sprite_ring_index * 0x20;
}
