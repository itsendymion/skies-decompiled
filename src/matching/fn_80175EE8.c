typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Shared selection-screen record and query layouts. */

typedef struct SelectionScreenNavigateRecord {
    u32 field_00;
    int field_04;
    int field_08;
    u32 field_0C;
    u32 field_10;
    int field_14;
    int field_18;
    int field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3C;
    u32 field_40;
    int field_44;
    int field_48;
    int field_4C;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5C;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    int field_6C;
} SelectionScreenNavigateRecord;

typedef struct SelectionScreenNavigateOwner {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    SelectionScreenNavigateRecord **slot_24;
} SelectionScreenNavigateOwner;

typedef struct SelectionScreenNavigateConfig {
    u32 fields_00_78[31];
    int field_7C;
    u32 fields_80_3C0[209];
    int field_3C4;
} SelectionScreenNavigateConfig;

typedef struct SelectionScreenNavigateUiNode {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    int *payload_24;
} SelectionScreenNavigateUiNode;

typedef struct SelectionScreenNavigateUiGlobal {
    u32 fields_000_198[103];
    SelectionScreenNavigateUiNode *node_19C;
} SelectionScreenNavigateUiGlobal;

typedef struct SelectionScreenNavigateQueryRow {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u16 field_06;
    u8 field_08;
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u32 field_0C;
    void *value_10;
} SelectionScreenNavigateQueryRow;

typedef struct SelectionScreenNavigateQuery {
    int field_00;
    int field_04;
    u8 field_08;
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u32 field_0C;
    SelectionScreenNavigateQueryRow rows[6];
} SelectionScreenNavigateQuery;

extern SelectionScreenNavigateConfig menu_page_records;
extern s8 game_progress[];
extern SelectionScreenNavigateUiGlobal menu_screen_table;
extern SelectionScreenNavigateOwner *field_menu_root;
extern void *menu_pad_index;
extern int equipment_changes_shown;

extern int inventory_query_row_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern int inventory_query_page_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void inventory_query_run(SelectionScreenNavigateQuery *entry, s8 selector, int value,
                        int flags, int mode);
extern void menu_record_set_five_flags(void *record, int arg1, int arg2, int arg3, int arg4,
                        int arg5);
extern void field_menu_set_help_text(void *value);
extern void field_menu_apply_query_row_to_stats(void);
extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum,
                       int maximum);
extern void *field_menu_resolve_resource_slot(int slot);
extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern void selection_screen_commit_row(void);

int selection_screen_navigate(void)
{
    const s8 *selectors;
    SelectionScreenNavigateConfig *config;
    int selector;
    SelectionScreenNavigateRecord *record;
    int count;
    int value_count;
    SelectionScreenNavigateQuery entry;

    config = &menu_page_records;
    record = field_menu_root->slot_24[0];
    selectors = game_progress + 0x328;
    selector = selectors[config->field_7C];
    count = inventory_query_row_count(selector, (s8)(config->field_3C4 + 1), 3,
                        (s8)record->field_44);
    value_count = inventory_query_page_count(selector, (s8)(config->field_3C4 + 1), 3,
                              (s8)record->field_44);

    if (count <= 0) {
        menu_screen_table.node_19C->payload_24[0] = 0;
        record->field_04 = 0;
    } else {
        menu_screen_table.node_19C->payload_24[0] = 1;
    }

    inventory_query_run(
        &entry,
        (s8)selectors[config->field_7C], config->field_3C4 + 1,
        record->field_44, 3);
    field_menu_set_help_text(entry.rows[record->field_04].value_10);

    if (count <= 0) {
        if (menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_resolve_resource_slot(5);
            return -1;
        }
        goto done;
    }

    switch (record->field_6C) {
    case 1:
        record->field_6C = 1;
        menu_record_set_five_flags(record, 1, 0, 0, 0, 1);

        if (menu_input_fires(menu_pad_index, 5) != 0) {
            record->field_08 = record->field_04;
            record->field_04 = record->field_04 + 1;
            if (record->field_04 >= count) {
                record->field_04 = 0;
            }
            if (record->field_08 != record->field_04) {
                goto dispatch_index;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 4) != 0) {
            record->field_08 = record->field_04;
            record->field_04 = record->field_04 - 1;
            if (record->field_04 < 0) {
                record->field_04 = count - 1;
            }
            if (record->field_08 != record->field_04) {
                goto dispatch_index;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 7) != 0) {
            record->field_48 = record->field_44;
            record->field_44 = record->field_44 + 1;
            if (record->field_44 >= value_count) {
                record->field_44 = 0;
            }
            if (record->field_48 != record->field_44) {
                goto dispatch_secondary;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 6) != 0) {
            record->field_48 = record->field_44;
            record->field_44 = record->field_44 - 1;
            if (record->field_44 < 0) {
                record->field_44 = value_count - 1;
            }
            if (record->field_48 != record->field_44) {
                goto dispatch_secondary;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 2) != 0) {
            if (config->field_3C4 == 0) {
                equipment_changes_shown = 1;
            } else {
                equipment_changes_shown = 0;
            }
            goto dispatch_state;
        }

        if (menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_resolve_resource_slot(5);
            return -1;
        }
        goto done;

    case 0:
        record->field_6C = 0;
        menu_record_set_five_flags(record, 0, 1, 0, 0, 0);

        if (menu_input_fires(menu_pad_index, 7) != 0) {
            record->field_18 = record->field_14;
            record->field_14 = menu_mask_next_enabled(record->field_1C, 1,
                                           record->field_14, 0, 7);
            if (record->field_18 != record->field_14) {
                goto dispatch_index;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 6) != 0) {
            record->field_18 = record->field_14;
            record->field_14 = menu_mask_next_enabled(record->field_1C, -1,
                                           record->field_14, 0, 7);
            if (record->field_18 != record->field_14) {
                goto dispatch_index;
            }
            goto done;
        }

        if (menu_input_fires(menu_pad_index, 2) != 0) {
            equipment_changes_shown = 1;
            goto dispatch_state;
        }

        if (menu_input_fires(menu_pad_index, 1) != 0) {
            equipment_changes_shown = 0;
            goto dispatch_state;
        }
        goto done;

    case 6:
        if (field_menu_any_node_box_busy() == 0) {
            if (equipment_changes_shown == 1) {
                record->field_6C = 0;
            } else {
                record->field_6C = 1;
            }
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            if (equipment_changes_shown == 1) {
                record->field_6C = 0;
            } else {
                record->field_6C = 1;
            }
        }
        goto done;
    }

    goto done;

dispatch_index:
    field_menu_apply_query_row_to_stats();
    field_menu_resolve_resource_slot(0);
    goto done;

dispatch_secondary:
    record->field_04 = 0;
    field_menu_apply_query_row_to_stats();
    field_menu_resolve_resource_slot(0);
    goto done;

dispatch_state:
    selection_screen_commit_row();
    goto done;

done:
    return 0;
}
