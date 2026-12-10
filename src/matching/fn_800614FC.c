typedef unsigned int u32;

/* Copy a 12-byte vector as three 32-bit words. */
void battle_vector_copy_words(u32 *src, u32 *dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
