typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8017A510Record {
    int field_00;
    int field_04;
    int field_08;
    int field_0C;
    u8 pad_10[0x34];
    int field_44;
    int field_48;
} Fn8017A510Record;

typedef struct Fn8017A510Owner {
    u8 pad_00[0x24];
    Fn8017A510Record **slot_24;
} Fn8017A510Owner;

typedef struct Fn8017A510Entry {
    u8 pad_00[0x10];
    void *value_10;
} Fn8017A510Entry;

extern Fn8017A510Owner *field_menu_root;
extern void *lbl_80347154;
extern Fn8017A510Entry settings_options[];

extern int menu_input_fires(void *manager, int input);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void field_menu_resolve_resource_slot(int slot);
extern void field_menu_set_help_text(void *value);

int settings_screen_step_cursor(void)
{
    Fn8017A510Record *record;

    record = field_menu_root->slot_24[0];

    if (menu_input_fires(lbl_80347154, 5) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, 1,
                                       record->field_04, 0, 7);
        goto dispatch_zero;
    }

    if (menu_input_fires(lbl_80347154, 4) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, -1,
                                       record->field_04, 0, 7);
        goto dispatch_zero;
    }

    if (menu_input_fires(lbl_80347154, 7) != 0) {
        record->field_48 = record->field_44;
        record->field_44 = 1;
        if (record->field_48 != record->field_44) {
            goto notify_zero;
        }
    } else if (menu_input_fires(lbl_80347154, 6) != 0) {
        record->field_48 = record->field_44;
        record->field_44 = 0;
        if (record->field_48 != record->field_44) {
            goto notify_zero;
        }
    } else if (menu_input_fires(lbl_80347154, 2) != 0) {
        field_menu_resolve_resource_slot(2);
        return 1;
    } else if (menu_input_fires(lbl_80347154, 1) != 0) {
        field_menu_resolve_resource_slot(5);
        return -1;
    }

    goto done;

dispatch_zero:
    field_menu_set_help_text(settings_options[record->field_04].value_10);
    field_menu_resolve_resource_slot(0);
    goto done;

notify_zero:
    field_menu_resolve_resource_slot(0);

done:
    return 0;
}
