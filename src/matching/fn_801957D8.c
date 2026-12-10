extern unsigned char menu_screen_table[];

/*
 * Writes value to byte +3 of the view blocks of nodes 0x6C and 0x6D
 * (menu_screen_table + 0x1B0 / + 0x1B4 -> +0x24 -> +0xBC).
 */
void field_menu_set_status_panel_selection(unsigned char value) {
    void* first = *(void**)(menu_screen_table + 0x1B0);
    void* middle = *(void**)((unsigned char*)first + 0x24);
    unsigned char* target = *(unsigned char**)((unsigned char*)middle + 0xBC);
    target[3] = value;

    first = *(void**)(menu_screen_table + 0x1B4);
    middle = *(void**)((unsigned char*)first + 0x24);
    target = *(unsigned char**)((unsigned char*)middle + 0xBC);
    target[3] = value;
}
