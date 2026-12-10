typedef signed int s32;
typedef unsigned int u32;

/*
 * Swaps size / 4 words between two buffers (party_swap_with_stored_copy exchanges the
 * live party block with its saved copy). Runs at least once: size must be >= 4.
 */
void words_swap_blocks(u32* arg0, u32* arg1, s32 arg2) {
    u32 temp;
    s32 count = arg2 / 4;

    do {
        temp = *arg0;
        count--;
        *arg0 = *arg1;
        arg0++;
        *arg1 = temp;
        arg1++;
    } while (count != 0);
}
