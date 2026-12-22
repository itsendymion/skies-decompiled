extern unsigned char menu_resource_root[];
extern unsigned char menu_texture_list;
extern void texture_cache_register_list(void* object);

/*
 * Stores the texture table menu_texture_list in slot +0x10 of menu_resource_root and
 * registers its textures (texture_cache_register_list); menu_texture_table_release releases the slot.
 */
void menu_texture_table_set(void) {
    void* callback = &menu_texture_list;
    *(void**)(menu_resource_root + 0x10) = callback;
    texture_cache_register_list(callback);
}
