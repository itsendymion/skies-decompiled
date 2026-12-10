typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_page_records[];
extern s8 game_progress[];
extern u8 menu_screen_table[];
extern u8 *field_menu_root;

extern int character_screen_magic_row_state(int index);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);

void character_screen_init_state(void)
{
    u8 *config;
    u8 *record;
    s8 count;
    u32 mask;
    int i;

    config = menu_page_records;
    record = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    *(u32 *)(record + 0x0C) =
        character_screen_magic_row_state(game_progress[*(int *)(config + 0x7C) + 0x328]);
    *(u32 *)(record + 0x4C) = 7;
    *(u32 *)(record + 0x24) = *(u32 *)(config + 0x7C);
    *(u32 *)(record + 0x28) = *(u32 *)(config + 0x7C);
    *(u32 *)(record + 0x2C) = 0;

    count = *(s8 *)(menu_screen_table + 0x0C);
    mask = 0;
    for (i = 0; i < count; i++) {
        mask |= 1u << i;
    }
    *(u32 *)(record + 0x2C) = mask;

    menu_record_set_five_flags((u32 *)record, 1, 0, 0, 1, 1);
}
