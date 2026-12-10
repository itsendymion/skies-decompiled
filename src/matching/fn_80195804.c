typedef unsigned char u8;

extern u8 menu_screen_table[];

void field_menu_set_party_panel_selection(u8 value)
{
    void *first = *(void **)(menu_screen_table + 0x9C);
    void *middle = *(void **)((u8 *)first + 0x24);
    u8 *target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xA0);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xA4);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xA8);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xAC);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xB0);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xB4);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xB8);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xBC);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xC0);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xC4);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xC8);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xCC);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xD0);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;

    first = *(void **)(menu_screen_table + 0xD4);
    middle = *(void **)((u8 *)first + 0x24);
    target = *(u8 **)((u8 *)middle + 0xBC);
    target[3] = value;
}
