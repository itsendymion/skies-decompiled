extern void sprite_ring_free(void);

/* Free the 0x20-byte record ring sprite_ring (sprite_ring_free). */
void chunk_draw_free_ring(void) {
    sprite_ring_free();
}
