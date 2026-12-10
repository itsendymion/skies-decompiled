typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern const float lbl_8034B0D8;

extern void menu_record_set_five_flags(u32 *flags, signed char arg1, signed char arg2,
                        signed char arg3, signed char arg4, signed char arg5);
extern void field_menu_set_help_text(void *value);

void two_tab_list_reset_state(void)
{
    u8 *config;
    u8 *record;
    u8 *node;
    int mode;
    int i;

    config = menu_page_records;
    record = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    mode = *(int *)(config + 0x204);

    switch (mode) {
    case 0:
        *(u32 *)(record + 0x0C) = 0x1F;
        *(u32 *)(record + 0x04) = 0;
        break;
    case 1:
        *(u32 *)(record + 0x0C) = 7;
        *(u32 *)(record + 0x04) = 0;
        break;
    }

    *(u32 *)(record + 0x2C) = 3;
    *(u32 *)(record + 0x24) = *(u32 *)(config + 0x204);
    menu_record_set_five_flags((u32 *)record, 1, 0, 0, 0, 1);
    field_menu_set_help_text(0);

    for (i = 0; i < 8; i++) {
        node = *(u8 **)(menu_screen_table + 0x1F8 + i * 4);
        *(float *)(*(u8 **)(node + 0x24) + 0x74) = lbl_8034B0D8;
    }
}
