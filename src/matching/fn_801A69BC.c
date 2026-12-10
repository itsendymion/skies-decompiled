extern void menu_resource_root_release(void* object);

/* Releases the save-menu shared resource set (menu_resource_root_release; argument unused). */
void save_menu_release_shared_resources(void* object) {
    menu_resource_root_release(object);
}
