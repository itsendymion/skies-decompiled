extern void menu_draw_state_allocate_layers(void* object, int first, int second, int third);

/* Installs a node's three state channels with zero counts. */
void menu_node_install_state_channels(void* object) {
    menu_draw_state_allocate_layers(object, 0, 0, 0);
}
