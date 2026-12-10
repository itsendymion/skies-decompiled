typedef unsigned char u8;
typedef unsigned int u32;

extern char menu_screen_table[];

/* Asks every registered field-menu node (157 slots at menu_screen_table + 0x10)
 * to close by setting its task state to 0x64.
 */
void field_menu_request_close_nodes(void) {
    u32 i;

    for (i = 0; i < 0x9d; i++) {
        char *ptr = *(char **)(menu_screen_table + 0x10 + i * 4);
        if (ptr != 0) {
            /* node state 0x64 -> 0xFF on its next update */
            *(u8 *)(ptr + 0x19) = 0x64;
        }
    }
}
