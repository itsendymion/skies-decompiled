typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;
extern const float lbl_8034B138;

extern int transition_screen_always_false(void);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);

void transition_screen_init_state(void)
{
    int i;
    u8 *state;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    *(u32 *)(state + 0x04) = 0;
    *(u32 *)(state + 0x08) = 0;
    if (transition_screen_always_false() == 1) {
        *(u32 *)(state + 0x0C) = 3;
    } else {
        *(u32 *)(state + 0x0C) = 1;
    }
    *(u32 *)(state + 0x2C) = 3;
    menu_record_set_five_flags((u32 *)state, 1, 0, 0, 0, 1);

    for (i = 0; i < 8; i++) {
        *(float *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 0x74) =
            lbl_8034B138;
    }
}
