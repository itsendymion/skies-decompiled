typedef unsigned char u8;

typedef struct FormationScreenOpenChoiceOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} FormationScreenOpenChoiceOwner;

extern u8 menu_screen_table[];
extern FormationScreenOpenChoiceOwner *field_menu_root;
extern int field_menu_screen;

extern void field_menu_select_screen_record(int index);

void formation_screen_open_choice(void)
{
    int state;

    state = *(int *)(field_menu_root->slot_24[0] + 4);
    switch (state) {
    case 4:
    case 5:
        *(int *)(menu_screen_table + 0x2F8) = 0;
        field_menu_screen = 1;
        field_menu_select_screen_record(1);
        break;
    case 0:
        *(int *)(menu_screen_table + 0x330) = 0;
        field_menu_screen = 0xF;
        field_menu_select_screen_record(0xF);
        break;
    case 1:
        *(int *)(menu_screen_table + 0x328) = 0;
        field_menu_screen = 0xD;
        field_menu_select_screen_record(0xD);
        break;
    case 2:
        *(int *)(menu_screen_table + 0x340) = 0;
        field_menu_screen = 0x13;
        field_menu_select_screen_record(0x13);
        break;
    case 3:
        *(int *)(menu_screen_table + 0x33C) = 0;
        field_menu_screen = 0x12;
        field_menu_select_screen_record(0x12);
        break;
    default:
        *(int *)(menu_screen_table + 0x300) = 0;
        field_menu_screen = 3;
        field_menu_select_screen_record(3);
        break;
    }
}
