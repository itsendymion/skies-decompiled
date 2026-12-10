extern char menu_page_records[];

/* Two-state mode query: 0x90 for mode 1, else 0x8E. */
int field_menu_list_node_8e_or_90(void) {
    int result = 0x8e;
    int state = *(int*)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        result = 0x8e;
        break;
    case 1:
        result = 0x90;
        break;
    }

    return result;
}
