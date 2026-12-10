extern char menu_page_records[];

/* Two-state mode query: 0x88 for mode 1, else 0x87. */
int field_menu_list_node_87_or_88(void) {
    int result = 0x87;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 0x87;
        break;
    case 1:
        result = 0x88;
        break;
    }

    return result;
}
