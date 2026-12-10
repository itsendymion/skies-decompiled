extern void shop_screen_create_task(void* object, int first, void* value, int third);

/* Creates the shared menu root in mode 0 with the caller's value. */
void menu_root_create_mode0(void* object, void* value) {
    shop_screen_create_task(object, 0, value, 0);
}
