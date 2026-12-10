typedef signed int s32;

extern s32 aram_transfer_done;

/* Completion callback of aram_cache_fill_step's cache transfers: raises the flag
 * that aram_cache_fill_step busy-waits on. */
void aram_cache_transfer_callback(void) {
    aram_transfer_done = 1;
}
