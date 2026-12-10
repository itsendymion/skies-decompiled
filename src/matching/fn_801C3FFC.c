extern unsigned char lbl_803082D0[];
extern unsigned char menu_texture_list;
extern void texture_cache_register_list(void* object);

/*
 * Stores the texture table menu_texture_list in slot +0x10 of lbl_803082D0 and
 * registers its textures (texture_cache_register_list); menu_texture_table_release releases the slot.
 */
void menu_texture_table_set(void) {
    void* callback = &menu_texture_list;
    *(void**)(lbl_803082D0 + 0x10) = callback;
    texture_cache_register_list(callback);
}
