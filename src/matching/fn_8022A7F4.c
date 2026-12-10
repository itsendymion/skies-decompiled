typedef unsigned int size_t;

extern unsigned char aram_cache_directory[];

extern void* memcpy(void* dest, const void* src, size_t n);

/* Soft-reset path of game_boot: restore the 0x204-byte resource-cache
 * directory from the fixed main-RAM scratch at 0x80800000 after
 * boot_clear_static_data_band has cleared the static band. */
void aram_cache_restore_directory(void) {
    memcpy(aram_cache_directory, (const void*)0x80800000, 0x204);
}
