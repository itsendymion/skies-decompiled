typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;

extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);

void party_status_set_targets(void)
{
    u8 *state;
    s8 count;
    int i;
    u32 mask;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    count = *(s8 *)(menu_screen_table + 0x0C);
    mask = 0;
    for (i = 0; i < count; i++) {
        mask |= 1u << i;
    }
    *(u32 *)(state + 0x0C) = mask;

    if (field_menu_ship_target_available() != 0) {
        *(u32 *)(state + 0x0C) |= 0x10;
    }
    if (party_status_always_true() == 1) {
        *(u32 *)(state + 0x0C) |= 0x20;
    }

    *(u32 *)(state + 0x4C) = 0x1F;
    *(u32 *)(state + 0x1C) = 0x1F;
    menu_record_set_five_flags((u32 *)state, 1, 0, 0, 0, 1);
}
