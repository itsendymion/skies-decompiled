typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct EquipmentPageCompareInputRecord {
    int field_00;
    int field_04;
    int field_08;
    int field_0C;
    u8 pad_10[0x34];
    int field_44;
    int field_48;
    int field_4C;
} EquipmentPageCompareInputRecord;

typedef struct EquipmentPageCompareInputOwner {
    u8 pad_00[0x24];
    EquipmentPageCompareInputRecord **slot_24;
} EquipmentPageCompareInputOwner;

typedef struct EquipmentPageCompareInputPayload {
    u32 enabled_00;
} EquipmentPageCompareInputPayload;

typedef struct EquipmentPageCompareInputNode {
    u8 pad_00[0x24];
    EquipmentPageCompareInputPayload *payload_24;
} EquipmentPageCompareInputNode;

typedef struct EquipmentPageCompareInputConfig {
    u8 pad_000[0x52C];
    u32 member_52C;
    u8 pad_530[0x1C];
    u32 category_54C;
} EquipmentPageCompareInputConfig;

extern EquipmentPageCompareInputOwner *field_menu_root;
extern void *menu_pad_index;
extern EquipmentPageCompareInputNode *menu_screen_table[];
/* Menu configuration block, viewed through EquipmentPageCompareInputConfig. */
extern u8 menu_page_records[];

extern int inventory_query_row_count(s8 selector, s8 row, int mode, s8 column);
extern int equipment_page_selected_id(void);
extern void *item_description_text(s16 index);
extern void field_menu_set_help_text(void *value);
extern int menu_input_fires(void *manager, int input);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void equipment_page_compare_hook_stub(void);
extern void field_menu_resolve_resource_slot(int slot);
extern void equipment_page_store_selection(void);

/* Page input handler (sibling of settings_screen_step_cursor): enables node 0x69 when
   inventory_query_row_count reports entries for the configured member/category and the
   record's page (otherwise disables it and clears the record's cursor), and
   passes the equipment_page_selected_id selection (or null) to field_menu_set_help_text. Inputs 5/4 step
   the cursor, notifying on change; 7/6 step the page, clearing the cursor on
   change; input 2 runs equipment_page_store_selection when entries exist; input 1 returns -1. */
int equipment_page_compare_input(void)
{
    EquipmentPageCompareInputConfig *config;
    EquipmentPageCompareInputRecord *record;
    int count;
    int index;

    config = (EquipmentPageCompareInputConfig *)menu_page_records;
    record = field_menu_root->slot_24[0];
    count = inventory_query_row_count((s8)config->member_52C, (s8)(config->category_54C + 6),
                        4, (s8)record->field_44);
    if (count <= 0) {
        menu_screen_table[0x69]->payload_24->enabled_00 = 0;
        record->field_04 = 0;
    } else {
        menu_screen_table[0x69]->payload_24->enabled_00 = 1;
    }
    index = equipment_page_selected_id();
    if (index != -1) {
        field_menu_set_help_text(item_description_text(index));
    } else {
        field_menu_set_help_text(0);
    }

    if (menu_input_fires(menu_pad_index, 5) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, 1,
                                       record->field_04, 0, 7);
        if (record->field_08 != record->field_04) {
            goto notify_zero;
        }
        goto done;
    }

    if (menu_input_fires(menu_pad_index, 4) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, -1,
                                       record->field_04, 0, 7);
        if (record->field_08 != record->field_04) {
            goto notify_zero;
        }
        goto done;
    }

    if (menu_input_fires(menu_pad_index, 7) != 0) {
        record->field_48 = record->field_44;
        record->field_44 = menu_mask_next_enabled(record->field_4C, 1,
                                       record->field_44, 0, 7);
        if (record->field_48 != record->field_44) {
            goto reset_zero;
        }
        goto notify_zero;
    }

    if (menu_input_fires(menu_pad_index, 6) != 0) {
        record->field_48 = record->field_44;
        record->field_44 = menu_mask_next_enabled(record->field_4C, -1,
                                       record->field_44, 0, 7);
        if (record->field_48 != record->field_44) {
            goto reset_zero;
        }
        goto notify_zero;
    }

    if (menu_input_fires(menu_pad_index, 2) != 0) {
        if (count <= 0) {
            goto done;
        }
        goto confirm;
    }

    if (menu_input_fires(menu_pad_index, 1) != 0) {
        field_menu_resolve_resource_slot(5);
        return -1;
    }
    goto done;

notify_zero:
    equipment_page_compare_hook_stub();
    field_menu_resolve_resource_slot(0);
    goto done;

reset_zero:
    record->field_04 = 0;
    equipment_page_compare_hook_stub();
    field_menu_resolve_resource_slot(0);
    goto done;

confirm:
    equipment_page_store_selection();

done:
    return 0;
}
