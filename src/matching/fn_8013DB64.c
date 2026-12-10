extern void ship_item_list_mode_find_usable(int first, int second);

/* Pick the first usable inventory list mode, ship_item_list_mode_find_usable(0, 1). Its retail
   caller ship_command_menu_item reads the result from r3. */
void ship_item_list_mode_first_usable(void) {
    ship_item_list_mode_find_usable(0, 1);
}
