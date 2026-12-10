extern char menu_page_records[];

/* Two-state mode query: 0x8F for mode 1, else 0x8D. */
int field_menu_list_node_8d_or_8f(void) {
    int result = 0x8d;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 0x8d;
        break;
    case 1:
        result = 0x8f;
        break;
    }

    return result;
}
