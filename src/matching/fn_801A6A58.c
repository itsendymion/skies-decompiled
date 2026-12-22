typedef signed int s32;
typedef unsigned char u8;

extern u8 save_help_messages[][2];

/* Maps a card status class (row 0-8) and screen column to a save-menu help
 * message index; out-of-range statuses give 0x29.
 */
u8 save_menu_help_message_index(s32 arg0, s32 arg1) {
    if (arg1 >= 0 && arg1 < 9) {
        u8* row = save_help_messages[arg1];
        return row[arg0];
    }
    return 0x29;
}
