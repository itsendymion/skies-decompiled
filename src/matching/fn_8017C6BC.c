typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct EquipmentPageResetSelectionQueryItem {
    u8 state_00;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u16 value_06;
    u8 field_08;
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u32 value_0C;
    u32 value_10;
} EquipmentPageResetSelectionQueryItem;

typedef struct EquipmentPageResetSelectionQueryEntry {
    int field_00;
    int field_04;
    u8 field_08;
    s8 result_09;
    u8 field_0A;
    u8 field_0B;
    u32 field_0C;
    EquipmentPageResetSelectionQueryItem items[6];
} EquipmentPageResetSelectionQueryEntry;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern u32 equipment_changes_shown;
extern const float lbl_8034B09C;
extern const float lbl_8034B0A0;

extern void inventory_query_run(EquipmentPageResetSelectionQueryEntry *entry, s8 arg1, int arg2,
                        int arg3, int mode);
extern int inventory_query_row_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void menu_record_set_five_flags(u32 *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);
extern void field_menu_set_help_text(void *value);

void equipment_page_reset_selection(void)
{
    EquipmentPageResetSelectionQueryEntry entry;
    u8 *config;
    u8 *state;
    int selector;
    int i;
    int count;

    config = menu_page_records;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    *(float *)(*(u8 **)(menu_screen_table[0x54] + 0x24) + 0x74) = lbl_8034B09C;
    *(float *)(*(u8 **)(menu_screen_table[0x55] + 0x24) + 0x74) = lbl_8034B09C;
    *(float *)(*(u8 **)(menu_screen_table[0x56] + 0x24) + 0x74) = lbl_8034B09C;
    *(float *)(*(u8 **)(menu_screen_table[0x57] + 0x24) + 0x74) = lbl_8034B09C;
    *(float *)(*(u8 **)(menu_screen_table[0x58] + 0x24) + 0x74) = lbl_8034B09C;
    *(float *)(*(u8 **)(menu_screen_table[0x59] + 0x24) + 0x74) = lbl_8034B09C;

    *(u32 *)(state + 0x04) = 0;
    *(float *)(*(u8 **)(menu_screen_table[0x58] + 0x24) + 0x74) += lbl_8034B0A0;
    *(float *)(*(u8 **)(menu_screen_table[0x58] + 0x24) + 0x74) += lbl_8034B0A0;

    *(u32 *)(state + 0x24) = *(u32 *)(config + 0x204);
    selector = *(int *)(config + 0x52C);
    inventory_query_run(&entry, (s8)selector, *(int *)(config + 0x54C) + 6,
                *(int *)(state + 0x44), 4);

    *(u32 *)(state + 0x44) = 0;
    *(u32 *)(state + 0x4C) = 0;
    for (i = 0; i < entry.result_09; i++) {
        *(u32 *)(state + 0x4C) |= 1 << i;
    }

    *(u32 *)(state + 0x04) = 0;
    *(u32 *)(state + 0x0C) = 0;
    count = inventory_query_row_count((s8)selector,
                        (s8)(*(int *)(config + 0x54C) + 6), 4,
                        (s8)*(int *)(state + 0x44));
    for (i = 0; i < count; i++) {
        *(u32 *)(state + 0x0C) |= 1 << i;
    }

    menu_record_set_five_flags((u32 *)state, 1, 0, 0, 0, 1);
    equipment_changes_shown = 0;
    field_menu_set_help_text(0);
}
