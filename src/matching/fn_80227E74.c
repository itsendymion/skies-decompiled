typedef signed int s32;

extern s32 texture_serial;

/* Returns the next serial id from texture_serial (post-increment). */
s32 texture_cache_next_serial(void) {
    return texture_serial++;
}
