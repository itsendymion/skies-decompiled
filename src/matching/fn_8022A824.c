typedef unsigned int size_t;

extern unsigned char aram_cache_directory[];

extern void* memcpy(void* dest, const void* src, size_t n);

/* Soft-reset path of game_boot: save the resource-cache directory to
 * the fixed main-RAM scratch at 0x80800000 before the static clear. */
void aram_cache_save_directory(void) {
    memcpy((void*)0x80800000, aram_cache_directory, 0x204);
}
