typedef unsigned short u16;

extern char menu_screen_table[];

/*
 * Returns the "Gold Found" value shown by sequence_panel_draw_item_page: a u16 reached
 * through menu node slot +0x278 (payload, inner record, +0x04, +0x18).
 */
u16 field_menu_gold_found(void) {
    char *ptr = *(char **)(menu_screen_table + 0x278);
    ptr = *(char **)(ptr + 0x24);
    ptr = *(char **)(ptr + 0xbc);
    ptr = *(char **)(ptr + 4);
    return *(u16 *)(ptr + 0x18);
}
