extern unsigned char menu_screen_table[];
extern void panel_record_finish_animation(void *inner);

void field_menu_release_node_boxes(void) {
    int i;

    for (i = 0; i < 0x9d; i++) {
        unsigned char *node =
            *(unsigned char **)(menu_screen_table + 0x10 + i * 4);

        if (node != 0) {
            unsigned char *payload = *(unsigned char **)(node + 0x24);
            panel_record_finish_animation(payload + 8);
        }
    }
}
