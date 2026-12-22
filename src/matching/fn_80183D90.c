typedef unsigned char u8;
typedef unsigned int u32;

typedef struct PartyStatusInputRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u8 pad_10[4];
    int field_14;
    int field_18;
    u8 pad_1C[0x28];
    int field_44;
    int field_48;
} PartyStatusInputRecord;

typedef struct PartyStatusInputOwner {
    u8 pad_00[0x24];
    PartyStatusInputRecord **slot_24;
} PartyStatusInputOwner;

typedef struct PartyStatusInputEntry {
    u8 pad_00[0x24];
    u8 *payload_24;
} PartyStatusInputEntry;

typedef struct PartyStatusInputGlobal {
    u8 pad_00[0x10];
    PartyStatusInputEntry *entries[0x100];
} PartyStatusInputGlobal;

extern PartyStatusInputGlobal menu_screen_table;
extern PartyStatusInputOwner *field_menu_root;
extern void *menu_pad_index;

extern const float lbl_8034B1FC;
extern const float lbl_8034B200;
extern const float lbl_8034B204;

extern int menu_input_fires(void *manager, int input);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void field_menu_resolve_resource_slot(int slot);
extern void panel_record_finish_animation(void *record);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float first, float second);
extern int field_menu_ship_target_available(void);

int party_status_input(void)
{
    int i;
    int value;
    int index;
    PartyStatusInputRecord *record;
    u8 *ui_record;

    record = field_menu_root->slot_24[0];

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

    if (menu_input_fires(menu_pad_index, 7) != 0) {
        record->field_48 = record->field_44;
        record->field_44++;
        if (record->field_44 >= 5) {
            record->field_44 = 0;
        }
        record->field_18 = record->field_14;
        record->field_14++;
        if (record->field_14 >= 2) {
            record->field_14 = 0;
        }
        goto animate;
    }

    if (menu_input_fires(menu_pad_index, 6) != 0) {
        record->field_48 = record->field_44;
        record->field_44--;
        if (record->field_44 < 0) {
            record->field_44 = 4;
        }
        record->field_18 = record->field_14;
        record->field_14--;
        if (record->field_14 < 0) {
            record->field_14 = 1;
        }
        goto animate;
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
    record->field_04 = 5;
    field_menu_resolve_resource_slot(2);
    return 1;

dispatch:
    ui_record = menu_screen_table.entries[record->field_04]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    ui_record = menu_screen_table.entries[record->field_08]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x14, 0);
    goto done;

animate:
    for (i = 0;
         i < *(signed char *)((u8 *)&menu_screen_table + 0x0C);
         i++) {
        index = 6 + i * 5;
        value = i * 0x40 + 0x3D;
        ui_record = menu_screen_table.entries[record->field_48 + index]->payload_24 + 8;
        panel_record_finish_animation(ui_record);
        if (i == 0) {
            panel_record_start_two_axis(ui_record, 6, 4, lbl_8034B1FC, (float)value);
        } else {
            panel_record_start_two_axis(ui_record, 6, -1, lbl_8034B1FC, (float)value);
        }
        panel_record_set_animation_state(ui_record, 0x0A, 0);

        ui_record = menu_screen_table.entries[record->field_44 + index]->payload_24 + 8;
        panel_record_finish_animation(ui_record);
        panel_record_start_two_axis(ui_record, 6, -1, lbl_8034B200, (float)value);
        panel_record_set_animation_state(ui_record, 5, 0);
    }

    if (field_menu_ship_target_available() != 0) {
        index = record->field_18 + 0x6C;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_finish_animation(ui_record);
        panel_record_start_two_axis(ui_record, 6, -1, lbl_8034B1FC, lbl_8034B204);
        panel_record_set_animation_state(ui_record, 0x0A, 0);

        index = record->field_14 + 0x6C;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_finish_animation(ui_record);
        panel_record_start_two_axis(ui_record, 6, -1, lbl_8034B200, lbl_8034B204);
        panel_record_set_animation_state(ui_record, 5, 0);
    }

done:
    return 0;
}
