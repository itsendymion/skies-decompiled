typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ConfirmScreenStepSelectionRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} ConfirmScreenStepSelectionRecord;

typedef struct ConfirmScreenStepSelectionOwner {
    u8 pad_00[0x24];
    ConfirmScreenStepSelectionRecord **slot_24;
} ConfirmScreenStepSelectionOwner;

typedef struct ConfirmScreenStepSelectionPayload {
    u32 state_00;
} ConfirmScreenStepSelectionPayload;

typedef struct ConfirmScreenStepSelectionTask {
    u8 pad_00[0x24];
    ConfirmScreenStepSelectionPayload *payload_24;
} ConfirmScreenStepSelectionTask;

typedef struct ConfirmScreenStepSelectionGlobal {
    u8 pad_000[0x1A8];
    ConfirmScreenStepSelectionTask *task_1A8;
} ConfirmScreenStepSelectionGlobal;

extern ConfirmScreenStepSelectionGlobal menu_screen_table;
extern ConfirmScreenStepSelectionOwner *field_menu_root;
extern void *menu_pad_index;

extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void *field_menu_resolve_resource_slot(int slot);

int confirm_screen_step_selection(void) {
    ConfirmScreenStepSelectionRecord *record = field_menu_root->slot_24[0];

    menu_screen_table.task_1A8->payload_24->state_00 = 1;

    if (menu_input_fires(menu_pad_index, 5) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, 1, record->field_04, 0, 0x18);
        goto dispatch_zero;
    }

    if (menu_input_fires(menu_pad_index, 4) != 0) {
        record->field_08 = record->field_04;
        record->field_04 = menu_mask_next_enabled(record->field_0C, -1, record->field_04, 0, 0x18);
        goto dispatch_zero;
    }

    if (menu_input_fires(menu_pad_index, 2) != 0) {
        field_menu_resolve_resource_slot(2);
        return 1;
    }

    if (menu_input_fires(menu_pad_index, 1) != 0) {
        field_menu_resolve_resource_slot(5);
        return -1;
    }

    goto done;

dispatch_zero:
    field_menu_resolve_resource_slot(0);

done:
    return 0;
}
