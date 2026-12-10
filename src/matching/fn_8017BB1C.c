typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8017BB1CEntry {
    u8 pad_00[0x18];
    s16 field_18;
    u8 pad_1A[0x08];
    s16 field_22;
} Fn8017BB1CEntry;

typedef struct Fn8017BB1CConfig {
    u8 pad_000[0x52C];
    int index_52C;
    u8 pad_530[0x1C];
    int mode_54C;
} Fn8017BB1CConfig;

extern u8 *menu_screen_table[];
extern Fn8017BB1CConfig menu_page_records;

extern int equipment_page_selected_id(void);
extern void field_menu_recompute_ship_stats(void);
extern void field_menu_resolve_resource_slot(int slot);

void equipment_page_store_selection(void)
{
    u8 *table;
    Fn8017BB1CEntry *entry;
    Fn8017BB1CConfig *config;
    int result;
    int mode;
    s16 current;

    table = menu_screen_table[1];
    config = (Fn8017BB1CConfig *)((u8 *)&menu_page_records + 0);
    result = equipment_page_selected_id();
    entry = (Fn8017BB1CEntry *)(table + (config->index_52C << 1));
    current = entry->field_22;
    mode = config->mode_54C;

    switch (mode) {
    case 0:
        entry->field_18 = (s16)result;
        field_menu_resolve_resource_slot(0x16);
        break;
    case 1:
        if (current == result) {
            entry->field_22 = -1;
            field_menu_resolve_resource_slot(2);
        } else {
            entry->field_22 = (s16)result;
            field_menu_resolve_resource_slot(0x16);
        }
        break;
    }

    field_menu_recompute_ship_stats();
}
