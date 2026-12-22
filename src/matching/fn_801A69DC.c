extern char save_menu_load_shared_resources_path[];
extern void menu_resource_root_load(void* descriptor);

/* Loads the save-menu shared resources from "/field/save_hrs.mll". */
void save_menu_load_shared_resources(void) {
    menu_resource_root_load(save_menu_load_shared_resources_path);
}
