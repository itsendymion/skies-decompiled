typedef unsigned char u8;

extern u8 menu_resource_root[];
extern void texture_cache_release_list(void *resource, int mode);

void menu_texture_table_release(void) {
    void **slot = (void **)(menu_resource_root + 0x10);

    if (*slot != 0) {
        texture_cache_release_list(*slot, 1);
        *slot = 0;
    }
}
