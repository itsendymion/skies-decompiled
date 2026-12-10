extern char menu_page_records[];

/* Two-state mode query: 8 for mode 1, else 6. */
int field_menu_list_columns(void) {
    int result = 6;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 6;
        break;
    case 1:
        result = 8;
        break;
    }

    return result;
}
