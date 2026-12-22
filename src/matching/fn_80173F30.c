typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SearchSlotScreenStepNavigationRecord {
    int field_00;
    int field_04;
    int field_08;
    int field_0C;
    u8 pad_10[0x34];
    int field_44;
    int field_48;
    int field_4C;
    u8 pad_50[0x1C];
    int field_6C;
} SearchSlotScreenStepNavigationRecord;

typedef struct SearchSlotScreenStepNavigationUiHolder {
    u8 pad_00[0x24];
    u8 *payload_24;
} SearchSlotScreenStepNavigationUiHolder;

typedef struct SearchSlotScreenStepNavigationTask {
    u8 pad_00[0x24];
    u32 *state_24;
} SearchSlotScreenStepNavigationTask;

typedef struct SearchSlotScreenStepNavigationGlobal {
    u8 pad_00[0x10];
    SearchSlotScreenStepNavigationUiHolder *entries[0x67];
    SearchSlotScreenStepNavigationTask *task_1AC;
} SearchSlotScreenStepNavigationGlobal;

typedef struct SearchSlotScreenStepNavigationOwner {
    u8 pad_00[0x24];
    SearchSlotScreenStepNavigationRecord **slot_24;
} SearchSlotScreenStepNavigationOwner;

extern SearchSlotScreenStepNavigationGlobal menu_screen_table;
extern SearchSlotScreenStepNavigationOwner *field_menu_root;
extern void *menu_pad_index;
extern int search_slot_step_direction;

extern const float lbl_8034AE4C;
extern const float lbl_8034AE50;
extern const float lbl_8034AE68;

extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern int field_menu_list_node_8d_or_8f(void);
extern int field_menu_list_columns(void);
extern int field_menu_list_entry_found(int value, int limit, int mode);
extern void *field_menu_resolve_resource_slot(int slot);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

int search_slot_screen_step_navigation(void) {
    SearchSlotScreenStepNavigationRecord *record = field_menu_root->slot_24[0];

    *menu_screen_table.task_1AC->state_24 = 0;

    switch (record->field_6C) {
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            record->field_48 = record->field_44;
            record->field_44 = menu_mask_next_enabled(record->field_4C,
                                           search_slot_step_direction,
                                           record->field_44, 0, 0x10);
            {
                void *ui_record =
                    menu_screen_table.entries[field_menu_list_node_8d_or_8f()]->payload_24 + 8;
                panel_record_start_two_axis(ui_record, 6, 4, lbl_8034AE4C, lbl_8034AE50);
                panel_record_set_animation_state(ui_record, 0xF, 0);
            }
            record->field_6C = 4;
        } else if (menu_input_fires(menu_pad_index, 7) != 0 ||
                   menu_input_fires(menu_pad_index, 6) != 0) {
            field_menu_release_node_boxes();
            record->field_48 = record->field_44;
            record->field_44 = menu_mask_next_enabled(record->field_4C,
                                           search_slot_step_direction,
                                           record->field_44, 0, 0x10);
            {
                void *ui_record =
                    menu_screen_table.entries[field_menu_list_node_8d_or_8f()]->payload_24 + 8;
                panel_record_start_two_axis(ui_record, 6, 4, lbl_8034AE4C, lbl_8034AE50);
                panel_record_set_animation_state(ui_record, 0xF, 0);
            }
            record->field_6C = 4;
        }
        break;

    case 4:
        if (field_menu_any_node_box_busy() == 0) {
            record->field_6C = 6;
        } else if (menu_input_fires(menu_pad_index, 7) != 0 ||
                   menu_input_fires(menu_pad_index, 6) != 0) {
            field_menu_release_node_boxes();
            record->field_6C = 6;
        }
        break;

    case 6:
        *menu_screen_table.task_1AC->state_24 = 1;

        if (menu_input_fires(menu_pad_index, 5) != 0) {
            record->field_08 = record->field_04;
            record->field_04 = menu_mask_next_enabled(record->field_0C, 1,
                                           record->field_04, 0, 0x10);
            goto dispatch_zero;
        }

        if (menu_input_fires(menu_pad_index, 4) != 0) {
            record->field_08 = record->field_04;
            record->field_04 = menu_mask_next_enabled(record->field_0C, -1,
                                           record->field_04, 0, 0x10);
            goto dispatch_zero;
        }

        if (menu_input_fires(menu_pad_index, 7) != 0) {
            if ((record->field_44 & 1) == 1 || record->field_44 == 10) {
                search_slot_step_direction = 1;
                record->field_6C = 3;
                record = (SearchSlotScreenStepNavigationRecord *)
                    (menu_screen_table.entries[field_menu_list_node_8d_or_8f()]->payload_24 + 8);
                panel_record_start_two_axis(record, 6, 5, lbl_8034AE68, lbl_8034AE50);
                panel_record_set_animation_state(record, 0xF, 0);
                break;
            }

            record->field_48 = record->field_44;
            record->field_44 = menu_mask_next_enabled(record->field_4C, 1,
                                           record->field_44, 0, 0x10);
            if (record->field_48 != record->field_44) {
                field_menu_resolve_resource_slot(0);
            }
            break;
        }

        if (menu_input_fires(menu_pad_index, 6) != 0) {
            if ((record->field_44 & 1) == 0) {
                search_slot_step_direction = -1;
                record->field_6C = 3;
                record = (SearchSlotScreenStepNavigationRecord *)
                    (menu_screen_table.entries[field_menu_list_node_8d_or_8f()]->payload_24 + 8);
                panel_record_start_two_axis(record, 6, 5, lbl_8034AE68, lbl_8034AE50);
                panel_record_set_animation_state(record, 0xF, 0);
                break;
            }

            record->field_48 = record->field_44;
            record->field_44 = menu_mask_next_enabled(record->field_4C, -1,
                                           record->field_44, 0, 0x10);
            if (record->field_48 != record->field_44) {
                field_menu_resolve_resource_slot(0);
            }
            break;
        }

        if (menu_input_fires(menu_pad_index, 2) != 0) {
            if (field_menu_list_entry_found(record->field_44, record->field_04,
                            field_menu_list_columns()) != 0) {
                field_menu_resolve_resource_slot(2);
                return 1;
            }
            field_menu_resolve_resource_slot(3);
        } else if (menu_input_fires(menu_pad_index, 1) != 0) {
            return -1;
        }
        break;
    }

    goto done;

dispatch_zero:
    field_menu_resolve_resource_slot(0);

done:
    return 0;
}
