typedef unsigned int u32;

extern u32 ship_menu_published_second;
extern u32 ship_menu_published_first;
extern u32 ship_menu_selection_second;
extern u32 ship_menu_selection_first;

void ship_state_pair_publish(u32 first, u32 second) {
    ship_menu_selection_first = first;
    ship_menu_selection_second = second;
    ship_menu_published_first = first;
    ship_menu_published_second = second;
}
