extern char menu_page_records[];

/* Two-state mode query: 0x10 for every mode (retail keeps the switch). */
int field_menu_list_mode_const_10(void) {
    int result = 0x10;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 0x10;
        break;
    case 1:
        result = 0x10;
        break;
    }

    return result;
}
