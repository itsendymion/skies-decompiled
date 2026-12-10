extern unsigned char menu_screen_table[];

/*
 * Sets the help/description text pointer: word 1 of the view block of node
 * 0x64 (menu_screen_table + 0x190 -> +0x24 -> +0xBC). Callers pass 0 to clear it.
 */
void field_menu_set_help_text(void *value) {
    unsigned char *node = *(unsigned char **)(menu_screen_table + 0x190);
    unsigned char *child = *(unsigned char **)(node + 0x24);
    void **slot = *(void ***)(child + 0xbc);

    slot[1] = value;
}
