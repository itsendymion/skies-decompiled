extern void* field_menu_opener;
extern void task_release(void* object);

/* Releases the menu system root task field_menu_opener and clears it. */
void field_menu_release_root_task(void) {
    task_release(field_menu_opener);
    field_menu_opener = 0;
}
