extern char lbl_802B69D4[];
extern void menu_resource_root_load(void* descriptor);

/* Loads the save-menu shared resources from "/field/save_hrs.mll". */
void save_menu_load_shared_resources(void) {
    menu_resource_root_load(lbl_802B69D4);
}
