typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8017AFA0Record {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} Fn8017AFA0Record;

typedef struct Fn8017AFA0Owner {
    u8 pad_00[0x24];
    Fn8017AFA0Record **slot_24;
} Fn8017AFA0Owner;

typedef struct Fn8017AFA0Node {
    u8 pad_00[0x24];
    u8 *payload_24;
} Fn8017AFA0Node;

typedef struct Fn8017AFA0Global {
    u8 pad_00[0x10];
    Fn8017AFA0Node *entries[0x100];
} Fn8017AFA0Global;

extern Fn8017AFA0Global menu_screen_table;
extern Fn8017AFA0Owner *field_menu_root;
extern void *lbl_80347154;

extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void field_menu_resolve_resource_slot(int slot);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

int route_page_step_cursor(void)
{
    int index;
    u8 *ui_record;
    Fn8017AFA0Record *record = field_menu_root->slot_24[0];

    if (menu_input_fires(lbl_80347154, 5) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, 1,
                                       record->field_04, 0, 7);
        goto dispatch;
    }

    if (menu_input_fires(lbl_80347154, 4) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, -1,
                                       record->field_04, 0, 7);
        goto dispatch;
    }

    if (menu_input_fires(lbl_80347154, 2) != 0) {
        field_menu_resolve_resource_slot(2);
        return 1;
    }

    if (menu_input_fires(lbl_80347154, 1) != 0) {
        field_menu_resolve_resource_slot(5);
        return -1;
    }

    goto done;

dispatch:
    index = record->field_04 + 0x87;
    ui_record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    index = record->field_08 + 0x87;
    ui_record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_set_animation_state(ui_record, 0x14, 0);

done:
    return 0;
}
