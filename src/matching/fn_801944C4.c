extern char menu_page_records[];

/* Returns the two-state mode word at menu_page_records + 0x70C. */
int field_menu_two_state_mode_word(void) {
    return *(int *)(menu_page_records + 0x70C);
}
