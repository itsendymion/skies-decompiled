typedef unsigned char u8;

extern u8 lbl_803082D0[];
extern void texture_cache_release_list(void *resource, int mode);

void menu_texture_table_release(void) {
    void **slot = (void **)(lbl_803082D0 + 0x10);

    if (*slot != 0) {
        texture_cache_release_list(*slot, 1);
        *slot = 0;
    }
}
