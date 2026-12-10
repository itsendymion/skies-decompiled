extern char menu_page_records[];

/* Two-state mode query (menu_page_records + 0x70C): 1 for mode 1, else 0. */
int field_menu_list_mode_is_1(void) {
    int result = 0;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    }

    return result;
}
