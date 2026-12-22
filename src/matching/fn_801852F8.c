typedef unsigned char u8;
typedef unsigned int u32;

typedef struct FormationScreenInputRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} FormationScreenInputRecord;

typedef struct FormationScreenInputOwner {
    u8 pad_00[0x24];
    FormationScreenInputRecord **slot_24;
} FormationScreenInputOwner;

typedef struct FormationScreenInputEntry {
    u8 pad_00[0x24];
    u8 *payload_24;
} FormationScreenInputEntry;

typedef struct FormationScreenInputGlobal {
    u8 pad_00[0x10];
    FormationScreenInputEntry *entries[0x100];
} FormationScreenInputGlobal;

extern FormationScreenInputGlobal menu_screen_table;
extern FormationScreenInputOwner *field_menu_root;
extern void *menu_pad_index;
extern int formation_mode_changed;

extern void formation_screen_follow_mode_change(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int input);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void field_menu_resolve_resource_slot(int slot);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

int formation_screen_input(void)
{
    int index;
    u8 *ui_record;
    FormationScreenInputRecord *record = field_menu_root->slot_24[0];

    formation_screen_follow_mode_change();
    if (formation_mode_changed == 1) {
        if (field_menu_any_node_box_busy() == 0) {
            formation_mode_changed = 0;
        }
        goto done;
    }

    if (menu_input_fires(menu_pad_index, 5) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, 1,
                                       record->field_04, 0, 7);
        goto dispatch;
    }

    if (menu_input_fires(menu_pad_index, 4) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, -1,
                                       record->field_04, 0, 7);
        goto dispatch;
    }

    if (menu_input_fires(menu_pad_index, 2) != 0) {
        field_menu_resolve_resource_slot(2);
        return 1;
    }

    if (menu_input_fires(menu_pad_index, 1) != 0) {
        return -1;
    }

    if (menu_input_fires(menu_pad_index, 0x11) == 0 &&
        menu_input_fires(menu_pad_index, 0x10) == 0) {
        goto done;
    }

    record->field_08 = record->field_04;
    record->field_04 = 4;
    field_menu_resolve_resource_slot(2);
    return 1;

dispatch:
    index = record->field_04 + 0x1A;
    ui_record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    index = record->field_08 + 0x1A;
    ui_record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x14, 0);

done:
    return 0;
}
